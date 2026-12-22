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
    room = stop = blocked = None
    mismatch = cleanup = False
    updates = last = premarked = 0
    first = None
    terminal = int(result["room"], 16) if "room" in result else None
    placement_count = mask = 0
    source = runtime = ai = stop_room = None
    audio = None
    with (directory / "stderr.log").open("rb") as log:
        for line in log:
            if line.startswith(b"LAB_DEFEATED ") and room is None:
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
    retry = None
    if (placement_stamps and key in placement_stamps and frontier and
            room == stop_room == terminal and stop in ("QA_ENEMY_STOP", "QA_EMS_SPAWN_STOP")):
        retry = next_mask(placement_stamps[key], placement_count, mask, blocked)
    return dict(case=directory.name, room=key, status=status,
                terminal_room=None if terminal is None else f"R{terminal:03X}",
                dependency=source, runtime_dependency=runtime, ai_pc=ai,
                audio=audio, suggested_mask=retry,
                ticks=result["ticks"], stop=stop, blocked_stamp=blocked,
                masked=premarked, active_stamps=sorted(seen), updates=updates,
                first_update=first, last_update=last if updates else None,
                changed_ready_state=mismatch, cleanup=cleanup)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folders", type=Path, nargs="+")
    parser.add_argument("--stamps", type=Path, help="private JSON mapping room names to ordered EMS stamps")
    args = parser.parse_args()
    try:
        stamps = json.loads(args.stamps.read_bytes()) if args.stamps else {}
        if not isinstance(stamps, dict):
            raise ValueError("expected a room-to-stamps mapping")
        rows = [inspect_room(folder, stamps) for folder in args.folders]
    except (OSError, KeyError, ValueError, IndexError, TypeError, AttributeError) as exc:
        parser.error(str(exc))
    counts = Counter(row["status"] for row in rows)
    print(json.dumps({"groups": dict(counts.most_common()), "probes": rows}, indent=2))


if __name__ == "__main__":
    main()
