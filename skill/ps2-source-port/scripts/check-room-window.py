"""Verify a contiguous terminal room run in a CPU replay with per-tick JSON records."""

import argparse
import json
from pathlib import Path


def number(value):
    return int(value, 0)


def inspect(lines, room, last, minimum, state=4, tag="QA_NATIVE_STATE", via=()):
    prefix = tag.encode("ascii") + b" "
    previous = start = prior_rng = None
    changes = 0
    route = []
    for line in lines:
        if not line.startswith(prefix):
            continue
        row = json.loads(line[len(prefix):])
        tick, current = row["tick"], row["room"]
        if any(type(v) is not int or v < 0 for v in (tick, current, row["phase"], row["state"])):
            raise ValueError("bad tick, room, phase or state")
        if previous is not None and tick != previous + 1:
            raise ValueError(f"tick {tick} follows {previous}")
        previous = tick
        if not route or route[-1] != current:
            route.append(current)
        pc = row["frontier"]
        if isinstance(pc, str):
            pc = int(pc, 16)
        if type(pc) is not int or pc or row["phase"]:
            raise ValueError(f"stopped at tick {tick} in room {current:#x}")
        if current != room or row["state"] != state:
            start = prior_rng = None
            changes = 0
            continue
        if start is None:
            start = tick
        rng = row.get("rng")
        if prior_rng is not None and rng is not None and rng != prior_rng:
            changes += 1
        prior_rng = rng
    if previous != last or start is None:
        raise ValueError(f"expected room {room:#x}, state {state} at tick {last}, last tick {previous}")
    if via and route[-len(via):] != list(via):
        raise ValueError("unexpected room sequence")
    count = last - start + 1
    if minimum < 1 or count < minimum:
        raise ValueError(f"observed {count} ticks, required {minimum}")
    return dict(first=start, last=last, ticks=count, room=hex(room), state=state,
                rng_changes=changes, route=[hex(n) for n in route])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--room", type=number, required=True)
    parser.add_argument("--last", type=number, required=True)
    parser.add_argument("--minimum", type=number, required=True)
    parser.add_argument("--state", type=number, default=4)
    parser.add_argument("--tag", default="QA_NATIVE_STATE")
    parser.add_argument("--via", type=number, nargs="+", default=(), help="Expected final room sequence")
    args = parser.parse_args()
    try:
        with args.log.open("rb") as stream:
            result = inspect(stream, args.room, args.last, args.minimum, args.state, args.tag, args.via)
    except (OSError, KeyError, TypeError, ValueError) as exc:
        parser.error(str(exc))
    print(json.dumps(result))


if __name__ == "__main__":
    main()
