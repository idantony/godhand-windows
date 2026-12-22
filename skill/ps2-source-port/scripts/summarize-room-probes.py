"""Triage private room replays. A time limit alone cannot prove an encounter."""
import argparse
import json
from collections import Counter
from pathlib import Path
import re

MASK = re.compile(rb"LAB_DEFEATED room=([\da-fA-F]{1,4}) count=(\d+) mask=([\da-fA-F]{1,16})")


def inspect_room(directory):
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
    with (directory / "stderr.log").open("rb") as log:
        for line in log:
            if line.startswith(b"LAB_DEFEATED ") and room is None:
                match = MASK.fullmatch(line.rstrip())
                if not match:
                    raise ValueError("malformed placement mask")
                room = int(match[1], 16)
                n = min(64, int(match[2]))
                premarked = bin(int(match[3], 16) & ((1 << n) - 1)).count("1")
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
            elif stop is None and line.startswith(b"QA_") and b"_STOP " in line:
                tag, _, payload = line.partition(b" ")
                if tag.endswith(b"_STOP"):
                    event = json.loads(payload)
                    if frontier and int(event.get("pc", "0"), 16) == frontier:
                        stop = tag.decode("ascii")
                        blocked = event.get("stamp")
    if room is None:
        raise ValueError("no target placement mask")
    if frontier:
        status = f"{frontier:08X}"
    elif receipt["code"] != 3 or not cleanup or result["ticks"] <= 0:
        status = "incomplete"
    else:
        status = "cap-with-updates" if seen else "cap-no-updates"
    return dict(case=directory.name, room=f"R{room:03X}", status=status,
                ticks=result["ticks"], stop=stop, blocked_stamp=blocked,
                masked=premarked, active_stamps=sorted(seen), updates=updates,
                first_update=first, last_update=last if updates else None,
                changed_ready_state=mismatch, cleanup=cleanup)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folders", type=Path, nargs="+")
    args = parser.parse_args()
    try:
        rows = [inspect_room(folder) for folder in args.folders]
    except (OSError, KeyError, ValueError, IndexError, TypeError, AttributeError) as exc:
        parser.error(str(exc))
    counts = Counter(row["status"] for row in rows)
    print(json.dumps({"groups": dict(counts.most_common()), "probes": rows}, indent=2))


if __name__ == "__main__":
    main()
