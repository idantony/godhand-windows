"""Offline diagnostic only; does not authenticate replay evidence."""

import argparse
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


def frames(path):
    current = None
    enemies = {}
    last = 0
    with Path(path).open("rb") as stream:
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
    if not last:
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


def compare(left, right):
    first = dict.fromkeys(("state", "rng", "player_hp", "room", "input"))
    first["enemies"] = None
    previous = [None, None]
    enemies = [{}, {}]
    count = 0
    lengths = [0, 0]
    for pair in itertools.zip_longest(frames(left), frames(right)):
        for i, frame in enumerate(pair):
            if frame is not None:
                lengths[i] = frame[0]["tick"]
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
    return {
        "scope": "Diagnostic only; no receipt/hash authentication or proof of complete execution. input is recorded QA_NATIVE_STATE.input.",
        "compared_ticks": count,
        "last_ticks": lengths,
        "unequal_trace_lengths": lengths[0] != lengths[1],
        "first_differences": first,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("left")
    parser.add_argument("right")
    args = parser.parse_args()
    try:
        result = compare(args.left, args.right)
    except (ValueError, OSError, TypeError) as error:
        print(json.dumps({"status": "rejected", "error": str(error)}))
        return 2
    print(json.dumps(result, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
