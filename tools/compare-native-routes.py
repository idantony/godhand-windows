"""Offline diagnostic only; does not authenticate replay evidence."""

import argparse
import gzip
import itertools
import json
from pathlib import Path


def unique(pairs):
    result = {}
    for k, v in pairs:
        if k in result:
            raise ValueError("duplicate JSON key: " + k)
        result[k] = v
    return result


def frames(path, *, start_tick=1, end_tick=None):
    current = None
    enemies = {}
    last = start_tick - 1
    opener = gzip.open if Path(path).suffix.lower() == ".gz" else open
    with opener(path, "rb") as stream:
        for number, raw in enumerate(stream, 1):
            if not raw.endswith(b"\n"):
                raise ValueError(f"{path}:{number}: truncated line")
            tag, _, payload = raw.partition(b" ")
            if tag not in (b"QA_NATIVE_STATE", b"NATIVE_ENEMY_STATE"):
                continue
            row = json.loads(payload, object_pairs_hook=unique)
            if not isinstance(row, dict):
                raise ValueError(f"{path}:{number}: expected JSON object")
            tick = row.get("tick")
            if type(tick) is not int or tick < 1:
                raise ValueError(f"{path}:{number}: invalid tick")
            if tick < start_tick:
                if current is not None or enemies or last >= start_tick:
                    raise ValueError(f"{path}:{number}: reversed tick before window start")
                continue
            if end_tick is not None and tick > end_tick:
                if current is not None:
                    yield current, enemies
                current, enemies = None, {}
                break
            if current is not None and tick > current["tick"]:
                yield current, enemies
                current, enemies = None, {}
            if tag == b"QA_NATIVE_STATE":
                if current is not None or tick != last + 1:
                    raise ValueError(
                        f"{path}:{number}: duplicate, reversed or gapped state tick {tick}; expected {last+1}"
                    )
                for key, size in (("rng", 2), ("player", 6), ("input", 8)):
                    value = row.get(key)
                    if (
                        not isinstance(value, list)
                        or len(value) != size
                        or any(type(x) is not int for x in value)
                    ):
                        raise ValueError(f"{path}:{number}: missing/invalid {key}")
                if type(row.get("room")) is not int:
                    raise ValueError(f"{path}:{number}: missing/invalid room")
                if any(e["tick"] != tick for e in enemies.values()):
                    raise ValueError(f"{path}:{number}: enemy/state tick mismatch")
                current, last = row, tick
            else:
                if tick < last or (current is not None and tick != current["tick"]):
                    raise ValueError(f"{path}:{number}: reversed enemy tick")
                identity = tuple(row.get(k) for k in ("room", "room_epoch", "handle", "stamp"))
                if any(type(x) is not int for x in identity) or identity in enemies:
                    raise ValueError(f"{path}:{number}: invalid/duplicate enemy identity")
                if type(row.get("hp")) is not int:
                    raise ValueError(f"{path}:{number}: missing/invalid enemy HP")
                enemies[identity] = row
        if current is not None:
            yield current, enemies
        elif enemies:
            raise ValueError(f"{path}: enemy observations without state")
    if last < start_tick:
        raise ValueError(f"{path}: no state observations")


def diff(a, b):
    return {
        k: {"left": a.get(k), "right": b.get(k)}
        for k in sorted(a.keys() | b.keys())
        if a.get(k) != b.get(k) or (k in a) != (k in b)
    }


def changed_enemies(a, b):
    return [
        {"identity": list(key), "fields": diff(a.get(key, {}), b.get(key, {}))}
        for key in sorted(a.keys() | b.keys())
        if a.get(key) != b.get(key)
    ]


def enemy_hits(previous, current):
    return [
        dict(identity=list(key), previous=previous[key]["hp"], current=row["hp"])
        for key, row in sorted(current.items())
        if key in previous and previous[key]["hp"] != row["hp"]
    ]


def selected_frames(path, start, length, relative, anchor):
    count = 0
    for state, enemies in frames(path, start_tick=start, end_tick=start + length - 1):
        if not anchor:
            anchor["tick"] = state["tick"]
            anchor["scene"] = state.get("scene")
            anchor["player_counter"] = state["player"][1]
            anchor["room_epoch"] = None
        state = dict(state)
        state["player"] = list(state["player"])
        if relative.get("tick"):
            state["tick"] -= anchor["tick"]
        if relative.get("scene"):
            if type(state.get("scene")) is not int:
                raise ValueError(f"{path}: relative scene requires integer samples")
            state["scene"] -= anchor["scene"]
        if relative.get("player_counter"):
            state["player"][1] -= anchor["player_counter"]
        normalized = {}
        # A single epoch base per log, never a new base at a room change.
        for row in [state] + list(enemies.values()):
            if relative.get("room_epoch") and "room_epoch" in row:
                if type(row["room_epoch"]) is not int:
                    raise ValueError(f"{path}: room_epoch must be an integer")
                if anchor["room_epoch"] is None:
                    anchor["room_epoch"] = row["room_epoch"]
                # Enemy rows are copied below; the state itself is already a copy.
                if row is state:
                    row["room_epoch"] -= anchor["room_epoch"]
        for row in enemies.values():
            row = dict(row)
            if relative.get("tick"):
                row["tick"] -= anchor["tick"]
            if relative.get("room_epoch"):
                row["room_epoch"] -= anchor["room_epoch"]
            identity = tuple(row[k] for k in ("room", "room_epoch", "handle", "stamp"))
            normalized[identity] = row
        count += 1
        yield state, normalized
    if count != length:
        raise ValueError(f"{path}: requested {length} consecutive samples at {start}, observed {count}")


def compare(left, right, *, left_start=None, right_start=None, length=None,
            relative_tick=False, relative_scene=False, relative_player_counter=False,
            relative_room_epoch=False):
    window = any(value is not None for value in (left_start, right_start, length))
    relative = dict(tick=relative_tick, scene=relative_scene, player_counter=relative_player_counter,
                    room_epoch=relative_room_epoch)
    if window:
        if any(type(value) is not int or value < 1 for value in (left_start, right_start, length)):
            raise ValueError("window requires positive left_start, right_start and length")
    elif any(relative.values()):
        raise ValueError("relative fields require an explicit two-start, equal-length window")
    anchors = [{}, {}]
    streams = (selected_frames(left, left_start, length, relative, anchors[0]),
               selected_frames(right, right_start, length, relative, anchors[1])) if window else (frames(left), frames(right))

    first = dict.fromkeys(("state", "rng", "player_hp", "room", "input"))
    first["enemies"] = None
    previous = [None, None]
    enemies = [{}, {}]
    count = 0
    lengths = [0, 0]
    observed_enemy_rows = [0, 0]
    for pair in itertools.zip_longest(*streams):
        for i, frame in enumerate(pair):
            if frame is not None:
                lengths[i] = frame[0]["tick"]
                observed_enemy_rows[i] += len(frame[1])
        if None in pair:
            continue
        (a, ae), (b, be) = pair
        count += 1
        if first["enemies"] is None and ae != be:
            first["enemies"] = dict(tick=a["tick"], differences=changed_enemies(ae, be))
        for name, av, bv in (
            ("state", a, b),
            ("rng", a["rng"], b["rng"]),
            ("player_hp", a["player"][0], b["player"][0]),
            ("room", a["room"], b["room"]),
            ("input", a["input"], b["input"]),
        ):
            if first[name] is None and av != bv:
                first[name] = {"tick": a["tick"], "left": av, "right": bv}
                if name == "state":
                    first[name]["fields"] = diff(a, b)
                    first[name]["hp_transition"] = [
                        {"previous": p, "current": s["player"][0]} for p, s in zip(previous, (a, b))
                    ]
                    first[name]["enemy_differences"] = changed_enemies(ae, be)
                    first[name]["enemy_hp_changes"] = [
                        enemy_hits(old, new) for old, new in zip(enemies, (ae, be))
                    ]
                    first[name]["enemy_scope"] = (
                        "Observed rows only; missing rows are not proof of absence."
                    )
        previous = [a["player"][0], b["player"][0]]
        enemies = [ae, be]
    result = {
        "scope": "Diagnostic only; no receipt/hash authentication or proof of complete execution. input is recorded QA_NATIVE_STATE.input.",
        "compared_ticks": count,
        "observed_enemy_rows": observed_enemy_rows,
        "last_ticks": lengths,
        "unequal_trace_lengths": lengths[0] != lengths[1],
        "first_differences": first,
    }
    if window:
        # Both generators have required the exact same sample count.
        result["unequal_trace_lengths"] = False
        result["window"] = dict(left_start=left_start, right_start=right_start, length=length,
                                relative_fields=[key for key, value in relative.items() if value],
                                first_samples=anchors,
                                epoch_policy="one fixed first-observed offset per log; no per-room remapping")
    result["matched"] = not result["unequal_trace_lengths"] and all(v is None for v in first.values())
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("left")
    parser.add_argument("right")
    parser.add_argument("--left-start", type=int)
    parser.add_argument("--right-start", type=int)
    parser.add_argument("--length", type=int, help="Require exactly this many consecutive samples on both sides")
    parser.add_argument("--relative-tick", action="store_true")
    parser.add_argument("--relative-scene", action="store_true")
    parser.add_argument("--relative-player-counter", action="store_true", help="Normalize player[1] to each first sample")
    parser.add_argument("--relative-room-epoch", action="store_true", help="Use one fixed epoch offset per log")
    parser.add_argument("--require-match", action="store_true", help="Exit 1 for differences and 2 for invalid input")
    args = parser.parse_args()
    try:
        result = compare(args.left, args.right, left_start=args.left_start, right_start=args.right_start,
                         length=args.length, relative_tick=args.relative_tick, relative_scene=args.relative_scene,
                         relative_player_counter=args.relative_player_counter, relative_room_epoch=args.relative_room_epoch)
    except (ValueError, OSError, TypeError, EOFError) as error:
        print(json.dumps({"status": "rejected", "error": str(error)}))
        return 2
    print(json.dumps(result, indent=2))
    return int(args.require_match and not result["matched"])


if __name__ == "__main__":
    raise SystemExit(main())
