"""Check independent per-visit object counts against a private placement manifest."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
from runpy import run_path


records = run_path(str(Path(__file__).with_name("check-room-window.py")))["records"]
actor = re.compile(rb"LAB_KIND id=(\d+) kind=([0-9a-fA-F]+) actual=([0-9a-fA-F]+) v=([0-9a-fA-F]+)")


def manifest(rows):
    """Each row is [room, kind, minimum distinct handles], all integers."""
    if not rows or not isinstance(rows, list):
        raise ValueError("need an array of placement counts")
    want = {}
    for row in rows:
        if not isinstance(row, list) or len(row) != 3 or any(
                type(x) is not int or x < 0 for x in row):
            raise ValueError(f"bad placement row {row}")
        room, kind, count = row
        counts = want.setdefault(room, Counter())
        if not count or kind in counts:
            raise ValueError(f"zero count or repeated placement row {row}")
        counts[kind] = count
    return want


def check(lines, want):
    """LAB_KIND is emitted inside a room visit. Handles may recur after a transfer."""
    visits = []
    room = None
    current = None
    seen = set()

    def sampled():
        for line in lines:
            if current is not None and line.startswith(b"LAB_KIND "):
                match = actor.fullmatch(line.rstrip(b"\r\n"))
                if not match:
                    raise ValueError(f"malformed actor in room {room:X}")
                handle = int(match[1])
                kind, actual, vt = (int(x, 16) for x in match.groups()[1:])
                if kind in want[room] or actual in want[room] or handle in current:
                    if not handle or not vt or kind != actual:
                        raise ValueError(f"bad identity in room {room:X}, handle {handle}")
                    if current.setdefault(handle, (kind, vt)) != (kind, vt):
                        raise ValueError(f"changed identity in room {room:X}, handle {handle}")
            yield line

    for tick, number, pc, row in records(sampled(), "QA_NATIVE_STATE"):
        if pc or row["phase"]:
            raise ValueError(f"stop at tick {tick}")
        if number != room:
            room = number
            current = None
            if room in want:
                seen.add(room)
                current = {}
                visits.append((room, tick, current))
    if set(want) != seen:
        raise ValueError(f"missing rooms {sorted(set(want) - seen)}")
    result = []
    for room, tick, objects in visits:
        observed = Counter(kind for kind, vt in objects.values())
        missing = want[room] - observed
        if missing:
            raise ValueError(f"room {room:X} at tick {tick} lacks {dict(missing)}")
        result.append(dict(room=room, tick=tick, required=sum(want[room].values()),
                           observed=len(objects)))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("counts", type=Path, help="JSON array of [room, kind, minimum]")
    parser.add_argument("logs", type=Path, nargs="+")
    args = parser.parse_args()
    try:
        want = manifest(json.loads(args.counts.read_bytes()))
        for log in args.logs:
            with log.open("rb") as stream:
                print(json.dumps(dict(log=str(log), visits=check(stream, want))))
    except (KeyError, OSError, ValueError, TypeError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
