"""Check two native hit observations against their pre-contact actor and input history."""
import argparse
from collections import deque
import json
from pathlib import Path

ACTOR = b"NATIVE_ENEMY_STATE "
GAME = b"QA_NATIVE_STATE "
STOP = b"QA_ENEMY_STOP "


def fields(row, names):
    values = []
    for key in names.split():
        v = row.get(key)
        if type(v) is not int:
            raise ValueError(f"missing or malformed integer {key}")
        values.append(v)
    return tuple(values)


def vector(row, name, size):
    v = row.get(name)
    if not isinstance(v, list) or len(v) != size or any(type(i) is not int for i in v):
        raise ValueError(f"malformed {name}")
    return tuple(v)


def observe(lines, room, stamp, before, power, window):
    """Only count a real debit. A setup change in HP is outside the comparison."""
    frames = deque(maxlen=window)
    actor = stop = previous = None
    for line in lines:
        if line.startswith(ACTOR):
            row = json.loads(line[len(ACTOR):])
            if fields(row, "room stamp") == (room, stamp):
                if actor is not None:
                    raise ValueError("ambiguous placement within one tick")
                actor = row
        elif line.startswith(STOP):
            row = json.loads(line[len(STOP):])
            if fields(row, "room stamp") == (room, stamp):
                stop = row
        elif line.startswith(GAME):
            state = json.loads(line[len(GAME):])
            tick, current, phase = fields(state, "tick room phase")
            if current != room or previous != tick - 1:
                frames.clear()
            previous = tick
            if current == room and actor is not None and fields(actor, "tick")[0] != tick:
                raise ValueError("enemy and game ticks disagree")
            if current == room and len(frames) == window:
                last = frames[-1]
                if stop is not None:
                    ctx = stop.get("death_context")
                    if not isinstance(ctx, dict) or fields(ctx, "saved_hp retained_power") != (before, power):
                        raise ValueError("stop does not confirm the requested damage")
                    if phase != 1 or state.get("frontier") != stop.get("pc"):
                        raise ValueError("stop does not belong to this frame")
                    dep, hp, action = fields(stop, "runtime_dependency hp state")
                    if dep != last[1][1] or action != (1 if before > power else 2):
                        raise ValueError("unexpected stopped actor or reaction")
                    evidence = "interrupted update"
                elif actor is not None and phase == 0:
                    if fields(actor, "room_epoch handle") != last[0]:
                        frames.clear()
                    hp = fields(actor, "hp")[0]
                    action = vector(actor, "state", 3)[0]
                    if fields(actor, "kind dependency") != last[1]:
                        frames.clear()
                    evidence = "completed update"
                else:
                    frames.clear()
                if frames and hp == max(0, before - power) and action == (1 if hp else 2):
                    return dict(tick=tick, before=before, after=hp, evidence=evidence,
                                context=[f[1:] for f in frames])
            if current == room and actor is not None and phase == 0 and fields(actor, "hp")[0] == before:
                identity = fields(actor, "room_epoch handle")
                if frames and frames[-1][0] != identity:
                    frames.clear()
                frames.append((identity, fields(actor, "kind dependency"), vector(actor, "state", 3),
                               vector(actor, "position_bits", 3), fields(actor, "yaw_bits"),
                               vector(state, "input", 8), vector(state, "xyz", 3),
                               vector(state, "rng", 2), vector(state, "player", 6)[2:]))
            else:
                frames.clear()
            actor = stop = None
    raise ValueError("no matching contact with uninterrupted pre-hit history")


def compare(normal, low, room, stamp, hp, low_hp, power, window):
    if not (hp > power >= low_hp > 0 and 1 <= window <= 300 and room >= 0 and stamp >= 0):
        raise ValueError("need normal HP > damage >= low HP > 0 and a window of 1 to 300 ticks")
    a = observe(normal, room, stamp, hp, power, window)
    b = observe(low, room, stamp, low_hp, power, window)
    first, second = a.pop("context"), b.pop("context")
    if first != second:
        raise ValueError("pre-hit actor, motion, pose, player, input or RNG differs")
    return dict(room=room, stamp=stamp, matching_prior_ticks=window, normal=a, low=b)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("normal", type=Path)
    parser.add_argument("low", type=Path)
    for name in ("room", "stamp", "hp", "power"):
        parser.add_argument("--" + name, type=lambda s: int(s, 0), required=True)
    parser.add_argument("--low-hp", type=int, default=1)
    parser.add_argument("--window", type=int, default=8)
    a = parser.parse_args()
    try:
        with a.normal.open("rb") as normal, a.low.open("rb") as low:
            result = compare(normal, low, a.room, a.stamp, a.hp, a.low_hp, a.power, a.window)
        print(json.dumps(result, indent=2))
    except (OSError, ValueError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
