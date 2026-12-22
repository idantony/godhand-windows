"""Triage private room replays. A time limit alone cannot prove an encounter."""
import argparse
import json
from collections import Counter
from pathlib import Path
import re

MASK = re.compile(rb"LAB_DEFEATED room=([\da-fA-F]{1,4}) count=(\d+) mask=([\da-fA-F]{1,16})")


def next_mask(stamps, count, mask, blocked):
    """Convert an actor stamp to a placement index using the author's order."""
    if (type(stamps) is not list or len(stamps) != count or not 0 <= count <= 64 or
            any(type(n) is not int or not 0 <= n <= 255 for n in stamps)):
        raise ValueError("expected one byte-sized stamp per original placement")
    if type(blocked) is not int or stamps.count(blocked) != 1:
        return None
    row = stamps.index(blocked)
    if mask & (1 << row):
        return None
    changed = mask | (1 << row)
    return dict(index=row, low=changed & 0xffffffff, high=changed >> 32)


def inspect_room(directory, placement_stamps=None):
    receipt = json.loads((directory / "receipt.json").read_bytes())
    # The receipt may contain only a clipped preview of stdout.
    output = (directory / "stdout.log").read_bytes()
    result = json.loads(output.strip().splitlines()[-1])
    frontier = int(result["frontier"], 16)
    if not 0 <= frontier <= 0xffffffff or type(result["ticks"]) is not int:
        raise ValueError("invalid frontier or tick count")
    seen = set()
    room = stop = blocked = seed = seed_room = None
    mismatch = cleanup = False
    updates = last = premarked = 0
    first = None
    terminal = int(result["room"], 16) if "room" in result else None
    placement_count = mask = 0
    source = runtime = ai = stop_room = None
    audio = None
    with (directory / "stderr.log").open("rb") as log:
        for line in log:
            if line.startswith(b"LAB_R") and b"_RNG " in line:
                marker = re.fullmatch(rb"LAB_R([\da-fA-F]{1,4})_RNG (\d+)", line.rstrip())
                if not marker or seed is not None or int(marker[2]) > 0xffffffff:
                    raise ValueError("missing, invalid or repeated room seed")
                seed_room, seed = int(marker[1], 16), int(marker[2])
            elif line.startswith(b"LAB_DEFEATED ") and room is None:
                match = MASK.fullmatch(line.rstrip())
                if not match:
                    raise ValueError("malformed placement mask")
                room = int(match[1], 16)
                placement_count = int(match[2])
                mask = int(match[3], 16) & ((1 << min(64, placement_count)) - 1)
                premarked = bin(mask).count("1")
            elif line.startswith(b"NATIVE_ENEMY_STATE "):
                actor = json.loads(line.partition(b" ")[2])
                if actor["room"] != room:
                    continue
                if type(actor["stamp"]) is not int or type(actor["tick"]) is not int:
                    raise ValueError("invalid actor")
                seen.add(actor["stamp"])
                updates += 1
                if first is None:
                    first = actor["tick"]
                last = actor["tick"]
            elif line.startswith(b"PRIVATE_SIDE_READY_MISMATCH "):
                mismatch = True
            elif line.startswith(b"CPU replay host cleanup "):
                cleanup = line.rstrip() == b"CPU replay host cleanup complete"
            elif line.startswith(b"QA_SE_PCM ") and stop is None:
                values = dict(re.findall(rb"\b(room|stamp|request|selected|where|finite_stage)=([^\s]+)", line))
                if all(k in values for k in (b"room", b"stamp", b"selected", b"where")):
                    audio = {k.decode("ascii"): v.decode("ascii") for k, v in values.items()}
            elif stop is None and line.startswith(b"QA_") and b"_STOP " in line:
                tag, _, payload = line.partition(b" ")
                if tag.endswith(b"_STOP"):
                    event = json.loads(payload)
                    if frontier and int(event.get("pc", "0"), 16) == frontier:
                        stop = tag.decode("ascii")
                        blocked = event.get("stamp")
                        stop_room = event.get("room")
                        source = event.get("dependency")
                        runtime = event.get("runtime_dependency")
                        ai = event.get("ai_pc")
    if room is None:
        raise ValueError("no target placement mask")
    if frontier:
        status = f"{frontier:08X}"
    elif receipt["code"] != 3 or not cleanup or result["ticks"] <= 0:
        status = "incomplete"
    else:
        status = "cap-with-updates" if seen else "cap-no-updates"
    key = f"R{room:03X}"
    if (not audio or frontier not in (0x2cbf78, 0x35fc) or
            int(audio["room"], 16) != terminal or
            (blocked is not None and int(audio["stamp"]) != blocked)):
        audio = None
    if seed is not None and seed_room != room:
        raise ValueError("seed belongs to a different room")
    retry = None
    if (placement_stamps and key in placement_stamps and frontier and
            room == stop_room == terminal and stop in ("QA_ENEMY_STOP", "QA_EMS_SPAWN_STOP")):
        retry = next_mask(placement_stamps[key], placement_count, mask, blocked)
    return dict(case=directory.name, room=key, status=status,
                terminal_room=None if terminal is None else f"R{terminal:03X}",
                dependency=source, runtime_dependency=runtime, ai_pc=ai,
                audio=audio, suggested_mask=retry,
                ticks=result["ticks"], stop=stop, blocked_stamp=blocked,
                seed=seed, placement_count=placement_count, mask=mask,
                masked=premarked, active_stamps=sorted(seen), updates=updates,
                first_update=first, last_update=last if updates else None,
                changed_ready_state=mismatch, cleanup=cleanup)


def compare_seeds(before, after, ticks):
    """Compare matched interventions. Keep the seed of each failure for replay."""
    if type(ticks) is not int or ticks <= 0:
        raise ValueError("a positive --ticks cap is required")

    def index(rows):
        keyed = {}
        for row in rows:
            key = row["seed"]
            if key is None or key in keyed:
                raise ValueError("each run needs a unique room seed")
            keyed[key] = row
        return keyed

    old, new = index(before), index(after)
    if not old or old.keys() != new.keys():
        raise ValueError("seed sets must be identical and nonempty")
    controls = {(v["room"], v["placement_count"], v["mask"]) for v in before + after}
    if len(controls) != 1:
        raise ValueError("room, placement count or mask changed")

    def reached(row):
        return (row["status"] == "cap-with-updates" and row["ticks"] == ticks
                and row["cleanup"] and row["updates"] > 0)

    groups = {name: [] for name in ("recovered", "regressed", "still_blocked",
                                    "both_at_cap", "lost_coverage")}
    for seed in sorted(old):
        a, b = old[seed], new[seed]
        if reached(b) and not set(a["active_stamps"]).issubset(b["active_stamps"]):
            group = "lost_coverage"
        elif reached(a):
            group = "both_at_cap" if reached(b) else "regressed"
        else:
            group = "recovered" if reached(b) else "still_blocked"
        groups[group].append(seed)
    return groups


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folders", type=Path, nargs="+")
    parser.add_argument("--stamps", type=Path, help="private JSON mapping room names to ordered EMS stamps")
    parser.add_argument("--before", type=Path, nargs="+", help="baseline folders with matching seeds")
    parser.add_argument("--ticks", type=int, help="expected cap when comparing seed sets")
    args = parser.parse_args()
    try:
        stamps = json.loads(args.stamps.read_bytes()) if args.stamps else {}
        if not isinstance(stamps, dict):
            raise ValueError("expected a room-to-stamps mapping")
        rows = [inspect_room(folder, stamps) for folder in args.folders]
        comparison = None
        if args.before:
            baseline = [inspect_room(folder, stamps) for folder in args.before]
            comparison = compare_seeds(baseline, rows, args.ticks)
        elif args.ticks is not None:
            raise ValueError("--ticks requires --before")
    except (OSError, KeyError, ValueError, IndexError, TypeError, AttributeError) as exc:
        parser.error(str(exc))
    counts = Counter(row["status"] for row in rows)
    report = {"groups": dict(counts.most_common()), "probes": rows}
    if comparison is not None:
        report.update(comparison=comparison, baseline=baseline)
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    main()
