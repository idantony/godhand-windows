"""Count assisted pre-defeats separately from native enemy HP transitions."""
import argparse
import json
import re
from collections import Counter
from pathlib import Path

MASK = re.compile(rb"LAB_DEFEATED room=([0-9a-fA-F]{1,4}) count=([0-9]{1,5}) mask=([0-9a-fA-F]{1,16})")
ACTOR = b"NATIVE_ENEMY_STATE "
JUMP = re.compile(rb"LAB_JMP room=([0-9a-fA-F]{1,4}) jump=(\d+) t=(\d+)(?: .*)?")
DOOR = re.compile(rb"LAB_4 door callback ret=(-?\d+) pc=([a-fA-F0-9]{1,8})")
FINISH = re.compile(rb"LAB_FINISH_LIVE room=([0-9a-fA-F]{1,4}) frames=(\d+) hp=(\d+) state=([a-fA-F0-9]{1,8})")


def audit(lines):
    rows = Counter()
    placements = Counter()
    observed = {}
    samples = Counter()
    seen = set()
    previous = {}
    hits = []
    jumps = []
    forced = []
    pending = None
    for line_number, line in enumerate(lines, 1):
        if line.startswith(b"LAB_DEFEATED "):
            match = MASK.fullmatch(line.rstrip())
            if not match:
                raise ValueError(f"invalid encounter mask on line {line_number}")
            room, count, mask = match.groups()
            room = int(room, 16)
            mask = int(mask, 16)
            placements[room] += int(count)
            for bit in range(min(int(count), 64)):
                if (mask >> bit) & 1:
                    rows[room] += 1
                    seen.add((room, bit))
        elif line.startswith(b"LAB_JMP "):
            match = JUMP.fullmatch(line.rstrip())
            if not match:
                raise ValueError(f"invalid door attempt on line {line_number}")
            room, jump, delay = match.groups()
            pending = dict(room=f"R{int(room, 16):03X}", jump=int(jump), delay=int(delay),
                           result=None, pc=None)
            jumps.append(pending)
        elif line.startswith(b"LAB_4 door callback"):
            match = DOOR.fullmatch(line.rstrip())
            if not match or pending is None:
                raise ValueError(f"unpaired or invalid door callback on line {line_number}")
            pending.update(result=int(match[1]), pc=f"{int(match[2], 16):08X}")
            pending = None
        elif line.startswith(b"LAB_FINISH_LIVE "):
            match = FINISH.fullmatch(line.rstrip())
            if not match:
                raise ValueError(f"invalid assisted finish on line {line_number}")
            forced.append(dict(room=f"R{int(match[1], 16):03X}", frames=int(match[2]),
                               hp=int(match[3]), state=f"{int(match[4], 16):08X}"))
        elif line.startswith(ACTOR):
            record = json.loads(line[len(ACTOR):])
            keys = ("tick", "room", "room_epoch", "handle", "stamp", "dependency", "hp")
            if not isinstance(record, dict) or any(type(record.get(k)) is not int for k in keys):
                raise ValueError(f"invalid enemy state on line {line_number}")
            tick, room, epoch, handle, stamp, dep, hp = (record[k] for k in keys)
            key = (room, epoch, handle, stamp, dep)
            observed.setdefault(room, set()).add(stamp)
            samples[room] += 1
            if key in previous:
                last, old_hp = previous[key]
                if tick <= last:
                    raise ValueError(f"out-of-order enemy on line {line_number}")
                if tick == last + 1 and old_hp > 0 and hp == 0:
                    hits.append(dict(room=f"R{room:03X}", tick=tick, stamp=stamp, dependency=dep))
            previous[key] = (tick, hp)
    if not previous and not seen and not jumps and not forced:
        raise ValueError("no enemy or pre-defeat records")
    coverage = {}
    for room in sorted(placements.keys() | observed.keys()):
        stamps = sorted(observed.get(room, ()))
        coverage[f"R{room:03X}"] = dict(placements=placements.get(room), masked=rows[room],
                                       samples=samples[room], stamps=stamps)
    return dict(masked_rows=sum(rows.values()), distinct_room_rows=len(seen),
                masked_by_room={f"R{k:03X}": v for k, v in rows.most_common()},
                forced_live_finishes=forced, door_attempts=len(jumps),
                failed_or_unanswered_doors=[row for row in jumps if row["result"] != 0],
                observed_by_room=coverage,
                unmasked_without_samples=[name for name, data in coverage.items()
                                          if data["placements"] and data["masked"] == 0
                                          and not data["samples"]],
                consecutive_zero_hp=len(hits), transitions=hits)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path, help="One native replay log with enemy observations")
    args = parser.parse_args()
    try:
        with args.log.open("rb") as stream:
            print(json.dumps(audit(stream), indent=2))
    except (OSError, ValueError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
