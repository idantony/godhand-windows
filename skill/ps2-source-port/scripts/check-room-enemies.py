"""Require consecutive live enemy observations for every visit to selected rooms."""
import argparse
import json
from pathlib import Path
from runpy import run_path


records = run_path(str(Path(__file__).with_name("check-room-window.py")))["records"]


def manifest(rows):
    if not isinstance(rows, list) or not rows:
        raise ValueError("expected a nonempty list of actor requirements")
    want = {}
    for row in rows:
        if not isinstance(row, list) or len(row) != 5 or any(
                type(x) is not int or x < 0 for x in row):
            raise ValueError(f"bad enemy row {row}")
        room, stamp, kind, dependency, minimum = row
        group = want.setdefault(room, {})
        if stamp in group or not minimum:
            raise ValueError(f"duplicate stamp or zero minimum {row}")
        group[stamp] = (kind, dependency, minimum)
    return want


def check(lines, want):
    """Use one physical handle and epoch throughout each live streak."""
    pending = {}
    results = []
    visited = set()
    room = None
    streaks = {}

    def sampled():
        for line in lines:
            if line.startswith(b"NATIVE_ENEMY_STATE "):
                actor = json.loads(line.split(b" ", 1)[1])
                here, stamp = actor["room"], actor["stamp"]
                if stamp in want.get(here, {}):
                    keys = ("room", "stamp", "tick", "kind", "dependency",
                            "hp", "handle", "room_epoch")
                    if any(type(actor[k]) is not int or actor[k] < 0 for k in keys):
                        raise ValueError("invalid enemy observation")
                    if not actor["handle"] or stamp in pending:
                        raise ValueError(f"missing handle or duplicate stamp {stamp}")
                    pending[stamp] = actor
            yield line

    for tick, number, pc, row in records(sampled(), "QA_NATIVE_STATE"):
        if pc or row["phase"]:
            raise ValueError(f"stop at tick {tick}")
        if number != room:
            room = number
            streaks.clear()
            if room in want:
                visited.add(room)
                for stamp, (_, _, minimum) in want[room].items():
                    result = dict(room=room, tick=tick, stamp=stamp, minimum=minimum, best=0)
                    results.append(result)
                    streaks[stamp] = [None, 0, result]
        handles = set()
        for stamp, actor in pending.items():
            if actor["room"] != room or actor["tick"] != tick or actor["handle"] in handles:
                raise ValueError(f"unmatched or repeated handle at tick {tick}")
            handles.add(actor["handle"])
            if (actor["kind"], actor["dependency"]) != want[room][stamp][:2]:
                raise ValueError(f"wrong actor for stamp {stamp} at tick {tick}")
        for stamp, progress in streaks.items():
            actor = pending.get(stamp)
            if row["state"] != 4 or not actor or not actor["hp"]:
                progress[:2] = [None, 0]
                continue
            key = (actor["room_epoch"], actor["handle"])
            length = progress[1] + 1 if progress[0] == key else 1
            progress[:2] = [key, length]
            progress[2]["best"] = max(length, progress[2]["best"])
        pending.clear()
    if pending or set(want) != visited:
        raise ValueError("orphan observation or missing room")
    for result in results:
        if result["best"] < result["minimum"]:
            raise ValueError(f"short live streak {result}")
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("requirements", type=Path, help="JSON rows [room, stamp, kind, dependency, ticks]")
    parser.add_argument("logs", type=Path, nargs="+")
    args = parser.parse_args()
    try:
        want = manifest(json.loads(args.requirements.read_bytes()))
        for path in args.logs:
            with path.open("rb") as stream:
                print(json.dumps(dict(log=str(path), visits=check(stream, want))))
    except (ValueError, KeyError, TypeError, OSError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
