"""Compare the delay from one enemy's lethal hit to another's actions."""
import argparse
import json
from pathlib import Path


def relay(lines, room, leader, partner, actions):
    """Require continuous identities from the pre-hit sample to the last action."""
    if leader == partner or not actions:
        raise ValueError("use two different stamps and at least one action")
    actors = {}
    prev = None
    death = None
    offsets = []
    for line in lines:
        if not line.startswith(b"NATIVE_ENEMY_STATE "):
            continue
        row = json.loads(line.split(b" ", 1)[1])
        if row["room"] != room or row["stamp"] not in (leader, partner):
            continue
        key = row["tick"], row["room_epoch"]
        ident = row["handle"], row["kind"], row["dependency"]
        state = row["state"]
        if (any(type(x) is not int or x < 0 for x in (*key, *ident, row["hp"])) or
                not row["handle"] or not isinstance(state, list) or len(state) != 3 or
                any(type(x) is not int or not 0 <= x <= 255 for x in state)):
            raise ValueError("invalid enemy state")
        stamp = row["stamp"]
        if stamp in actors or (actors and next(iter(actors.values()))[0] != key):
            raise ValueError("duplicate, missing or mixed observations")
        actors[stamp] = key, ident, row["hp"], tuple(state)
        if len(actors) < 2:
            continue
        (_, first, hp, _), (_, second, other_hp, current) = actors[leader], actors[partner]
        actors.clear()
        tick, epoch = key
        if first[0] == second[0] or not other_hp:
            raise ValueError("partner must be separate and alive")
        if prev and (tick != prev[0] + 1 or (epoch, first, second) != prev[1:4]):
            raise ValueError("missed tick, reload or replaced actor")
        if not hp and death is None:
            if not prev or not prev[4] or prev[5] == actions[0]:
                raise ValueError("no live baseline before relay")
            death = tick
        if death is not None:
            if hp:
                raise ValueError("leader revived during relay")
            if current != prev[5] and current == actions[len(offsets)]:
                offsets.append(tick - death)
                if len(offsets) == len(actions):
                    return death, offsets
        prev = tick, epoch, first, second, hp, current
    raise ValueError("relay incomplete")


def compare(samples):
    if len(set(t for t, _ in samples)) < 2:
        raise ValueError("vary the lethal hit tick")
    if any(offsets != samples[0][1] for _, offsets in samples):
        raise ValueError("relative action timing differs")
    return samples


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("room", type=lambda x: int(x, 0))
    parser.add_argument("leader", type=int)
    parser.add_argument("partner", type=int)
    parser.add_argument("--action", action="append", nargs=3, type=int, required=True)
    parser.add_argument("logs", type=Path, nargs="+")
    args = parser.parse_args()
    results = []
    for path in args.logs:
        with path.open("rb") as log:
            results.append(relay(log, args.room, args.leader, args.partner, list(map(tuple, args.action))))
    print(json.dumps(compare(results)))
