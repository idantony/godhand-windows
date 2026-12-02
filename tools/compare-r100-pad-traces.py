"""Compare native R100 replay state at the same original player update."""

import argparse
import json
from pathlib import Path


PREFIX = "QA_R100_PAD_STATE "
NATIVE_FIELDS = ("pad", "hp", "state", "position_bits")
FIELDS = ("pad", "hp", "state", "position_bits", "yaw_bits", "scenario", "dead", "target", "skill")


def samples(path):
    result = {}
    previous = -1
    with path.open(encoding="utf-8-sig") as trace:
        for number, line in enumerate(trace, 1):
            if not line.startswith(PREFIX):
                continue
            try:
                row = json.loads(line[len(PREFIX):])
                move = row["move"]
                if type(move) is not int or move <= previous:
                    raise ValueError("expected increasing player updates")
                for field in (*FIELDS, "tick", "scene"):
                    if field not in row:
                        raise ValueError(f"missing {field}")
                for field in ("tick", "scene"):
                    if type(row[field]) is not int:
                        raise ValueError(f"expected integer {field}")
            except (KeyError, TypeError, ValueError) as error:
                raise ValueError(f"{path}:{number}: {error}") from error
            result[move] = row
            previous = move
    if not result:
        raise ValueError(f"No R100 pad state rows in {path}")
    return result


def native_samples(path, room, game_state, tag="QA_NATIVE_STATE"):
    """Keep the first selected snapshot of each exact completed-update counter.

    Update zero is the initial snapshot, not a completed update. Reject gaps,
    counter rollback and room re-entry rather than silently rebasing a run.
    """
    result = {}
    previous_tick = -1
    entered = departed = False
    with path.open(encoding="utf-8-sig") as trace:
        for number, line in enumerate(trace, 1):
            if not line.startswith(tag + " "):
                continue
            try:
                row = json.loads(line[len(tag) + 1:])
                tick, current_room = row["tick"], row["room"]
                state = row["state" if tag == "QA_NATIVE_STATE" else "game_state"]
                if any(type(v) is not int or v < 0 for v in (tick, current_room, state)):
                    raise ValueError("expected nonnegative integer tick/room/game state")
                if tick <= previous_tick:
                    raise ValueError("expected increasing raw ticks")
                previous_tick = tick
                if current_room != room:
                    departed |= entered
                    continue
                if departed:
                    raise ValueError("selected room re-entry is ambiguous; split the trace into one visit")
                entered = True
                if state != game_state:
                    continue
                if tag == "QA_NATIVE_STATE":
                    player, pad, xyz, scene = row["player"], row["input"], row["xyz"], row["scene"]
                    if not isinstance(player, list) or len(player) != 6:
                        raise ValueError("expected six player fields")
                    hp, move, entry = player[:3]
                    if any(type(v) is not int for v in player):
                        raise ValueError("expected integer player fields")
                else:
                    player, inputs = row["player"], row["input"]
                    hp, move, entry = player["hp"], player["updates"], player["state_entry"]
                    xyz, scene = player["position_bits"], row["scene_serial"]
                    axes = inputs["axes"]
                    if not isinstance(axes, list) or len(axes) != 4:
                        raise ValueError("expected four input axes")
                    valid = inputs["analog_valid"]
                    if type(valid) not in (int, bool) or valid not in (0, 1):
                        raise ValueError("invalid analog_valid")
                    pad = [inputs[k] for k in ("held", "pressed", "released")] + [int(valid), *axes]
                if any(type(v) is not int or v < 0 for v in (hp, move, entry, scene)):
                    raise ValueError("expected nonnegative integer player/scene fields")
                if not isinstance(pad, list) or len(pad) != 8 or any(type(v) is not int for v in pad):
                    raise ValueError("expected eight integer input fields")
                if not isinstance(xyz, list) or len(xyz) != 3 or any(type(v) is not int for v in xyz):
                    raise ValueError("expected three integer position bits")
                if result:
                    previous = next(reversed(result))
                    if move < previous:
                        raise ValueError("player update counter decreased")
                    if move == previous:
                        continue
                    if move != previous + 1:
                        raise ValueError("missing player update; exact alignment unavailable")
                result[move] = {"move": move, "tick": tick, "scene": scene, "line": number,
                                "pad": pad, "hp": hp, "state": entry, "position_bits": xyz}
            except (KeyError, TypeError, ValueError) as error:
                raise ValueError(f"{path}:{number}: {error}") from error
    if not result:
        raise ValueError(f"No {tag} samples for room {room} game state {game_state} in {path}")
    return result


def compare(left, right, fields=FIELDS):
    shared = sorted(left.keys() & right.keys())
    if not shared:
        raise ValueError("The runs have no player updates in common")
    first = {}
    offsets = {}
    for move in shared:
        a, b = left[move], right[move]
        for field in ("tick", "scene"):
            delta = b[field] - a[field]
            offset = offsets.setdefault(field, {"initial": delta, "first_change": None})
            if offset["first_change"] is None and delta != offset["initial"]:
                offset["first_change"] = {"move": move, "offset": delta}
        for field in fields:
            if field not in first and a[field] != b[field]:
                first[field] = {
                    "move": move,
                    "left": {"tick": a["tick"], "scene": a["scene"], "value": a[field]},
                    "right": {"tick": b["tick"], "scene": b["scene"], "value": b[field]},
                }
    result = {
        "shared_updates": len(shared),
        "first_shared_update": shared[0],
        "last_shared_update": shared[-1],
        "left_samples": len(left),
        "right_samples": len(right),
        "right_covers_left_prefix": list(right)[:len(left)] == list(left),
        "first_missing_left_update": next((move for move in left if move not in right), None),
        "timeline_offsets": offsets,
        "first_difference_by_field": first,
    }
    if fields != FIELDS:
        result["first_difference"] = next(
            (dict(field=field, **first[field]) for move in shared for field in fields
             if field in first and first[field]["move"] == move), None)
    return result


def replay_observation(left, right, reference_terminal, replay_terminal, comparison):
    """Summarize already decoded evidence without inferring progress from a PC.

    The sample boundary is the last recorded R100 Move, which can precede the
    terminal stop. Extension alone does not establish a reproduced prefix.
    Missing actor metadata in older terminal reports stays unknown.
    """
    keys = ('ticks', 'frontier', 'actor_stamp', 'actor_dependency')
    reference = {key: reference_terminal.get(key) for key in keys}
    replay = {key: replay_terminal.get(key) for key in keys}
    actor_keys = ('actor_stamp', 'actor_dependency')
    complete = all(endpoint[key] is not None for endpoint in (reference, replay)
                   for key in ('frontier', *actor_keys))
    same_pc_other_actor = None
    if complete:
        same_pc_other_actor = (reference['frontier'] == replay['frontier'] and
                              any(reference[key] != replay[key] for key in actor_keys))
    boundary = max(left)
    first = next((right[move] for move in sorted(right) if move > boundary), None)
    def sample(row):
        return {key: row[key] for key in ('move', 'tick', 'scene', 'hp')}
    return dict(reference_terminal=reference, replay_terminal=replay,
                same_frontier_different_actor=same_pc_other_actor,
                reference_last_sample=sample(left[boundary]),
                first_sample_beyond_reference=sample(first) if first else None,
                reference_sample_prefix_reproduced=(comparison['right_covers_left_prefix'] and
                                                    not comparison['first_difference_by_field']),
                scene_offset=comparison['timeline_offsets']['scene'],
                boundary_rule='First recorded Move greater than reference last Move; not terminal-PC equivalence or victory')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("left", type=Path)
    parser.add_argument("right", type=Path)
    parser.add_argument("--require-baseline", action="store_true",
                        help="Exit 2 if right does not reproduce all left gameplay samples as its prefix.")
    parser.add_argument("--native-room", type=lambda v: int(v, 0),
                        help="compare exact update-counter samples from native JSON observations in this room")
    parser.add_argument("--native-state", type=int, default=4, help="native game state filter (default: 4)")
    for side in ("left", "right"):
        parser.add_argument("--" + side + "-native-tag", choices=("QA_NATIVE_STATE", "NATIVE_INPUT"),
                            default=None)
    args = parser.parse_args()
    if args.native_room is None and (args.left_native_tag or args.right_native_tag):
        parser.error("native tag options require --native-room")
    left_tag = args.left_native_tag or "QA_NATIVE_STATE"
    right_tag = args.right_native_tag or "QA_NATIVE_STATE"
    try:
        if args.native_room is None:
            result = compare(samples(args.left), samples(args.right))
        else:
            result = compare(native_samples(args.left, args.native_room, args.native_state, left_tag),
                             native_samples(args.right, args.native_room, args.native_state, right_tag),
                             NATIVE_FIELDS)
            result["native_sampling"] = {
                "room": args.native_room, "game_state": args.native_state,
                "left_tag": left_tag, "right_tag": right_tag,
                "rule": "First selected snapshot per exact player update counter; zero is initial snapshot; no rebasing",
                "pad_fields": ["held", "pressed", "released", "analog_valid", "lx", "ly", "rx", "ry"],
                "state_field": "player state_entry (QA player[2])",
                "not_compared": ["player internal state bytes", "RNG", "yaw", "scenario", "target", "skill"],
                "state_bytes_available": {"left": left_tag == "QA_NATIVE_STATE", "right": right_tag == "QA_NATIVE_STATE"},
            }
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, indent=2))
    if args.require_baseline and (
        not result["right_covers_left_prefix"] or result["first_difference_by_field"]
    ):
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
