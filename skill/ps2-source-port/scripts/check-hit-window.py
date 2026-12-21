"""Verify enemy HP and reaction around a known contact in assisted CPU logs.

A calibrated hit tick excludes earlier setup writes. A clean result verifies the
observed edge only. It cannot establish the origin of the input or damage.
"""
import argparse
import json
from pathlib import Path


def window(lines, room, stamp, tick, hp, damage, reactions=(1, 2), action=None):
    """Observe the same enemy one tick before, at and one tick after contact."""
    if tick < 1 or hp < 1 or damage < 0:
        raise ValueError("invalid contact tick, initial HP or damage")
    rows = []
    for line in lines:
        if not line.startswith(b"NATIVE_ENEMY_STATE "):
            continue
        row = json.loads(line.partition(b" ")[2])
        if row["room"] != room or row["stamp"] != stamp or abs(row["tick"] - tick) > 1:
            continue
        keys = ("room", "stamp", "room_epoch", "handle", "kind", "dependency", "hp", "tick")
        if (any(type(row[k]) is not int or row[k] < 0 for k in keys) or not row["handle"] or
                not isinstance(row["state"], list) or len(row["state"]) != 3 or
                any(type(x) is not int or not 0 <= x < 256 for x in row["state"])):
            raise ValueError("invalid sample")
        rows.append(row)
    if [r["tick"] for r in rows] != [tick - 1, tick, tick + 1]:
        raise ValueError("expected three consecutive unique samples")
    if any(len({r[k] for r in rows}) != 1 for k in ("room_epoch", "handle", "kind", "dependency")):
        raise ValueError("enemy replaced or room reloaded")
    remaining = max(0, hp - damage)
    if [r["hp"] for r in rows] != [hp, remaining, remaining]:
        raise ValueError("initial HP, contact debit or follow-up HP differs")
    states = [r["state"] for r in rows]
    if damage:
        target = reactions[int(remaining == 0)]
        if states[0][0] == target or states[1][0] != target or states[2][0] != target:
            raise ValueError("no matching reaction transition")
    elif any(s[0] != states[0][0] for s in states[1:]):
        raise ValueError("unexpected reaction in no-hit control")
    if action is not None:
        # Subactions can change without changing the main mode or final HP.
        # The samples prove the transition only, not why HP stayed constant.
        if states[0][:2] == list(action) or any(s[:2] != list(action) for s in states[1:]):
            raise ValueError("no matching action transition")
    return dict(tick=tick, kind=rows[0]["kind"], dependency=rows[0]["dependency"],
                before=hp, after=remaining, states=states)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for flag in ("room", "stamp", "damage"):
        parser.add_argument("--" + flag, type=lambda s: int(s, 0), required=True)
    parser.add_argument("--reactions", type=int, nargs=2, default=(1, 2), metavar=("HURT", "DEAD"))
    parser.add_argument("--case", nargs=3, action="append", required=True, metavar=("TICK", "HP", "LOG"))
    parser.add_argument("--action", type=lambda s: int(s, 0), nargs=2, metavar=("MODE", "ACTION"),
                        help="require this new mode and action at contact and on the next tick")
    args = parser.parse_args()
    result = []
    for tick, hp, path in args.case:
        with Path(path).open("rb") as lines:
            row = window(lines, args.room, args.stamp, int(tick), int(hp), args.damage, args.reactions, args.action)
        result.append(row)
    if len({(r["kind"], r["dependency"]) for r in result}) != 1:
        parser.error("different enemy types or dependencies across cases")
    print(json.dumps(result))


if __name__ == "__main__":
    main()
