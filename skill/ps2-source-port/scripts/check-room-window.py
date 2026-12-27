"""Verify a contiguous terminal room run in a CPU replay with per-tick JSON records."""

import argparse
import gzip
import hashlib
import json
from pathlib import Path


def number(value):
    return int(value, 0)


def replay_lines(path):
    """Verify the original bytes of an archived log during the same scan."""
    if path.suffix != ".gz":
        with path.open("rb") as stream:
            yield from stream
        return
    receipt = json.loads(path.with_name("stderr-archive.json").read_bytes())
    digest = hashlib.sha256()
    size = 0
    with gzip.open(path, "rb") as stream:
        for line in stream:
            size += len(line)
            digest.update(line)
            yield line
    if size != receipt["original_bytes"] or digest.hexdigest() != receipt["sha256"]:
        raise ValueError("archived replay does not match stderr-archive.json")


def records(lines, tag):
    prefix = tag.encode("ascii") + b" "
    previous = None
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
        pc = row["frontier"]
        if isinstance(pc, str):
            pc = int(pc, 16)
        if type(pc) is not int or pc < 0:
            raise ValueError(f"bad frontier at tick {tick}")
        yield tick, current, pc, row


def inspect(lines, room, last, minimum, state=4, tag="QA_NATIVE_STATE", via=()):
    start = prior_rng = None
    previous = None
    changes = 0
    route = []
    for tick, current, pc, row in records(lines, tag):
        previous = tick
        if not route or route[-1] != current:
            route.append(current)
        if pc or row["phase"]:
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


def check_handoffs(lines, via, last, frontier, tag="QA_NATIVE_STATE", minimum=1,
                   preload_rooms=(), final_updates=None):
    """Check every transfer, then a specific loading stop or a live final room."""
    if minimum < 1:
        raise ValueError("the update minimum must be positive")
    live = final_updates is not None
    if len(via) < 2 or (live and (final_updates < 1 or frontier is not None)):
        raise ValueError("specify a route and exactly one valid endpoint")
    if not live and (not frontier or frontier < 0):
        raise ValueError("a loading stop needs a nonzero frontier")
    end_tick = None
    visits = []
    stopped = False
    for tick, room, pc, row in records(lines, tag):
        end_tick = tick
        if stopped:
            raise ValueError("extra record after loading stop")
        if not visits or visits[-1]["room"] != room:
            visits.append(dict(room=room, first=tick, states=[], updates=0))
        visit = visits[-1]
        states = visit["states"]
        state = row["state"]
        if not states or states[-1] != state:
            states.append(state)
        if pc or row["phase"]:
            if live or tick != last or room != via[-1] or pc != frontier or not row["phase"]:
                raise ValueError(f"unexpected stop at tick {tick} in room {room:#x}")
            stopped = True
        elif state == 4:
            visit["updates"] += 1
    chain = visits[-len(via):]
    if end_tick != last or stopped == live or [v["room"] for v in chain] != list(via):
        raise ValueError("incorrect endpoint or room order")
    if set(preload_rooms) - set(via):
        raise ValueError("each preload room must occur on the route")
    for visit in chain[:-1]:
        expected = [2, 3, 4, 5] if visit["room"] in preload_rooms else [3, 4, 5]
        if visit["states"] != expected or visit["updates"] < minimum:
            raise ValueError(f"incomplete handoff in room {visit['room']:#x}")
    start = [2, 3] if via[-1] in preload_rooms else [3]
    if live:
        if chain[-1]["states"] != start + [4] or chain[-1]["updates"] < final_updates:
            raise ValueError("missing or incomplete final room updates")
        return dict(visits=chain, last=last, final_updates=chain[-1]["updates"])
    if chain[-1]["states"] != start:
        raise ValueError("the final room must stop during loading")
    return dict(visits=chain, last=last, loading_frontier=hex(frontier))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--room", type=number, required=True)
    parser.add_argument("--last", type=number, required=True)
    parser.add_argument("--minimum", type=number, required=True)
    parser.add_argument("--state", type=number, default=4)
    parser.add_argument("--tag", default="QA_NATIVE_STATE")
    parser.add_argument("--via", type=number, nargs="+", default=(), help="Expected final room sequence")
    endpoint = parser.add_mutually_exclusive_group()
    endpoint.add_argument("--final-updates", type=number,
                          help="Require this many live updates after the final handoff")
    endpoint.add_argument("--loading-stop", type=number,
                        help="Check state 3/4/5 handoffs ending at this loading frontier")
    parser.add_argument("--preload-room", type=number, action="append", default=[],
                        help="Require state 2 before loading each visit to this room, including the destination")
    args = parser.parse_args()
    handoffs = args.loading_stop is not None or args.final_updates is not None
    if args.preload_room and not handoffs:
        parser.error("--preload-room requires --loading-stop or --final-updates")
    try:
        stream = replay_lines(args.log)
        if handoffs:
            if not args.via or args.via[-1] != args.room or args.state != 4:
                parser.error("use --via ending at --room and the default state")
            result = check_handoffs(stream, args.via, args.last, args.loading_stop, args.tag, args.minimum,
                                    args.preload_room, args.final_updates)
        else:
            result = inspect(stream, args.room, args.last, args.minimum, args.state, args.tag, args.via)
    except (OSError, EOFError, KeyError, TypeError, ValueError) as exc:
        parser.error(str(exc))
    print(json.dumps(result))


if __name__ == "__main__":
    main()
