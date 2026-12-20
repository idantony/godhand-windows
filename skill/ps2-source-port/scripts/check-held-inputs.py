"""Find active raw controls at repeated player updates before replay conversion.

Read a tagged JSON state log and a whitespace-separated controller tape.
The first tape column is the source tick. A match only checks for ambiguous
held updates. Confirm actual reads and replay the full route independently.
"""
import argparse
from itertools import groupby
import json
from pathlib import Path


def field(row, path):
    for key in path.split("."):
        row = row[int(key)] if isinstance(row, list) else row[key]
    if type(row) is not int:
        raise ValueError(f"Expected integer at {path}")
    return row


def interval(rows, first, end, name):
    tick = first
    for index, value in rows:
        if index < first and tick == first:
            continue
        if index != tick:
            raise ValueError(f"{name} expected tick {tick}, found {index}")
        yield index, value
        tick += 1
        if tick == end:
            return
    raise ValueError(f"Missing {name} tick {tick}")


def states(stream, tag, clock, counter):
    prefix = (tag + " ").encode("ascii")
    for line in stream:
        if line.startswith(prefix):
            row = json.loads(line[len(prefix):])
            yield field(row, clock), (row.get("room"), field(row, counter))


def controls(stream, neutral):
    for line in stream:
        tick, *values = map(int, line.split())
        if len(values) != len(neutral):
            raise ValueError(f"Wrong controller width at {tick}")
        yield tick, tuple(values) != neutral


def inspect(log, tape, first, until, *, tag="QA_NATIVE_STATE", clock="tick",
            counter="player.1", neutral=(0, 0, 0, 0, 0, 0, 0, 1), offset=0):
    if first < 0 or until <= first or not neutral:
        raise ValueError("Provide a nonempty input interval and neutral controller row")
    # Include the terminal snapshot to establish the observation boundary.
    observed = interval(states(log, tag, clock, counter), first, until + 1, "state")
    raw = interval(controls(tape, neutral), first, until, "control")
    spans = []
    for (room, move), samples in groupby(observed, key=lambda row: row[1]):
        start = None
        active = []
        for tick, _ in samples:
            if tick == until:
                break
            if start is None:
                start = tick
            end = tick
            _, pressed = next(raw)
            if pressed:
                active.append(tick + offset)
        if start is not None and end > start:
            spans.append(dict(room=room, update=move, first=start + offset,
                              last=end + offset, active=active))
    return dict(first=first + offset, until=until + offset, holds=spans,
                needs_reader_evidence=any(s["active"] for s in spans))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("tape", type=Path)
    parser.add_argument("--first", type=int, required=True)
    parser.add_argument("--until", type=int, required=True, help="terminal snapshot tick, excluded from input")
    parser.add_argument("--tag", default="QA_NATIVE_STATE")
    parser.add_argument("--clock", default="tick")
    parser.add_argument("--counter", default="player.1")
    parser.add_argument("--neutral", default="0 0 0 0 0 0 0 1", help="quoted raw values following the tick")
    parser.add_argument("--offset", type=int, default=0, help="display tick offset only")
    args = parser.parse_args()
    try:
        with args.log.open("rb") as log, args.tape.open("rb") as tape:
            result = inspect(log, tape, args.first, args.until, tag=args.tag, clock=args.clock,
                             counter=args.counter, neutral=tuple(map(int, args.neutral.split())),
                             offset=args.offset)
    except (ValueError, OSError, KeyError, TypeError, IndexError, AttributeError) as exc:
        parser.error(str(exc))
    print(json.dumps(result, separators=(",", ":")))
    return int(result["needs_reader_evidence"])


if __name__ == "__main__":
    raise SystemExit(main())
