"""Check exact player and retry checkpoints in one pass over a private CPU log.

Each expected tick uses both the player and retry streams. This checks
observations only. State edits and input controls need separate disclosure.
"""
import argparse
import json
from pathlib import Path


def check(lines, room, checkpoints):
    expected = {}
    for tick, hp, first, second, phase, continues, ready in checkpoints:
        if tick < 0 or tick in expected or hp < 0 or continues < 0 or ready not in (0, 1):
            raise ValueError(f"invalid or duplicate checkpoint at {tick}")
        expected[tick] = ([hp, first, second, phase], [continues, ready])
    if not expected:
        raise ValueError("no checkpoints")
    prefixes = (b"QA_NATIVE_STATE", b"QA_REPLAY_RESOURCES")
    pending = {(tick, stream) for tick in expected for stream in prefixes}
    previous = {}
    for line in lines:
        if not line.startswith((b"QA_NATIVE_STATE ", b"QA_REPLAY_RESOURCES ")):
            continue
        stream, _, data = line.partition(b" ")
        row = json.loads(data)
        tick = row["tick"]
        if type(tick) is not int or tick <= previous.get(stream, -1):
            raise ValueError(f"duplicate or reversed tick in {stream!r}")
        previous[stream] = tick
        if tick not in expected:
            continue
        if stream == prefixes[0]:
            player = row["player"]
            if row["room"] != room or not isinstance(player, list) or len(player) < 6:
                raise ValueError(f"wrong room or incomplete player at {tick}")
            actual = [player[0], *player[3:6]]
            wanted = expected[tick][0]
        else:
            actual = [row["continue_count"], row["retry_ready"]]
            wanted = expected[tick][1]
        if not all(type(value) is int for value in actual) or actual != wanted:
            raise ValueError(f"{tick} {stream!r} observed {actual}, expected {wanted}")
        pending.remove((tick, stream))
    if pending:
        raise ValueError(f"missing records {sorted(pending)}")
    return sorted(expected)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--room", required=True, type=lambda s: int(s, 0))
    parser.add_argument("--at", action="append", type=int, nargs=7, required=True,
                        metavar=("TICK", "HP", "STATE", "ACTION", "PHASE", "CONTINUES", "READY"))
    args = parser.parse_args()
    try:
        with args.log.open("rb") as stream:
            ticks = check(stream, args.room, args.at)
    except (OSError, KeyError, ValueError, TypeError) as exc:
        parser.error(str(exc))
    print(json.dumps({"room": args.room, "ticks": ticks}))


if __name__ == "__main__":
    main()
