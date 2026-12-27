"""Compare two continuous windows of native replay observations.

By default compare all QA_NATIVE_STATE fields except the mapped tick.
The native-input adapter projects Windows NATIVE_INPUT onto the common
schema. Presentation counters and other device-only fields need their
own checks. Exit codes are 0 for a match, 2 for field differences and
1 for invalid or incomplete evidence.
"""
import argparse
import gzip
import zlib
import json
import math
from pathlib import Path
import re

TAG = {"qa": b"QA_NATIVE_STATE", "native-input": b"NATIVE_INPUT"}
WIDTHS = {"rng": 2, "player": 6, "xyz": 3, "title": 6, "card": 5, "input": 8}
REQUIRED = {"tick", "phase", "room", "state", "scene", "frontier", *WIDTHS}
MISSING = {"missing": True}


def number(value):
    return int(value, 0)


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError("duplicate JSON key " + key)
        result[key] = value
    return result


def finite_float(value):
    result = float(value)
    if not math.isfinite(result):
        raise ValueError("non-finite JSON number " + value)
    return result


def no_constant(value):
    raise ValueError("non-finite JSON number " + value)


def canonical(row, format):
    if not isinstance(row, dict):
        raise ValueError("expected a JSON object")
    if format == "native-input":
        player, title, card, pad = (row[k] for k in ("player", "title", "card", "input"))
        if not all(isinstance(v, dict) for v in (player, title, card, pad)):
            raise ValueError("native-input component is not an object")
        if not isinstance(player["state"], list) or len(player["state"]) != 3:
            raise ValueError("native player state must have three values")
        if not isinstance(pad["axes"], list) or len(pad["axes"]) != 4:
            raise ValueError("native input must have four axes")
        row = dict(tick=row["tick"], phase=row["host_phase"], room=row["room"],
                   state=row["game_state"], scene=row["scene_serial"], frontier=row["frontier"],
                   rng=row["rng"], player=[player["hp"], player["updates"], player["state_entry"], *player["state"]],
                   xyz=player["position_bits"], title=[title[k] for k in ("mode", "phase", "subphase", "timer", "selection", "level")],
                   card=[card[k] for k in ("phase", "subphase", "load_mode", "load_phase", "present_mask")],
                   input=[pad["held"], pad["pressed"], pad["released"], pad["focused"], *pad["axes"]])
    missing = REQUIRED - row.keys()
    if missing:
        raise ValueError("missing fields: " + ",".join(sorted(missing)))
    for key in ("tick", "phase", "room", "state", "scene"):
        if type(row[key]) is not int or row[key] < 0:
            raise ValueError("invalid integer " + key)
    if not isinstance(row["frontier"], str) or not re.fullmatch(r"[0-9a-fA-F]{8}", row["frontier"]):
        raise ValueError("frontier must be eight hexadecimal digits")
    for key, width in WIDTHS.items():
        value = row[key]
        if not isinstance(value, list) or len(value) != width or any(type(v) is not int for v in value):
            raise ValueError("invalid " + key + " vector")
    if not 0 <= row["rng"][0] <= 625 or not 0 <= row["rng"][1] <= 0xffffffff:
        raise ValueError("invalid RNG observation")
    if any(v < 0 for k in WIDTHS if k != "input" for v in row[k]):
        raise ValueError("negative state observation")
    return row


def enemy_row(line, first, length, epochs, handles):
    """Relabel process-local identities in order of first observation."""
    if not line.startswith(b"NATIVE_ENEMY_STATE "):
        raise ValueError("damaged enemy prefix")
    row = json.loads(line.split(b" ", 1)[1], object_pairs_hook=unique_object,
                     parse_constant=no_constant, parse_float=finite_float)
    required = ("tick", "room", "room_epoch", "handle", "kind", "dependency", "stamp", "hp", "yaw_bits")
    if not isinstance(row, dict) or any(type(row.get(key)) is not int for key in required):
        raise ValueError("missing or malformed enemy field")
    for key in ("state", "position_bits"):
        value = row.get(key)
        if not isinstance(value, list) or len(value) != 3 or any(type(x) is not int for x in value):
            raise ValueError("invalid enemy " + key)
    epoch, handle = row["room_epoch"], row["handle"]
    if row["tick"] < 0 or epoch < 0 or handle <= 0:
        raise ValueError("invalid enemy tick or identity")
    if not first <= row["tick"] < first + length:
        return row
    row["room_epoch"] = epochs.setdefault(epoch, len(epochs))
    row["handle"] = handles.setdefault((epoch, handle), len(handles))
    return row


def window_rows(stream, first, length, format, label, enemies=False):
    """Validate all tagged records, including the tail, retaining one row only.

    Gaps outside the selected window are allowed; duplicate/backward ticks and
    malformed tagged records anywhere in the log invalidate its integrity.
    """
    expected, previous, line_number = first, None, 0
    tag = TAG[format]
    pending, epochs, handles = [], {}, {}
    seen = set()
    while True:
        line = stream.readline(1024 * 1024 + 1)
        if not line:
            break
        line_number += 1
        if len(line) > 1024 * 1024:
            raise ValueError(f"{label}:{line_number}: line exceeds 1 MiB")
        if line_number == 1:
            line = line.removeprefix(b"\xef\xbb\xbf")
        if enemies and line.startswith(b"NATIVE_ENEMY_STATE"):
            try:
                actor = enemy_row(line, first, length, epochs, handles)
                tick = actor.pop("tick")
                if first <= tick < first + length:
                    if tick != expected or actor["handle"] in seen:
                        raise ValueError("misaligned or duplicate enemy")
                    seen.add(actor["handle"])
                    pending.append(actor)
            except (ValueError, TypeError, UnicodeError) as error:
                raise ValueError(f"{label}:{line_number}: {error}") from error
            continue
        if not line.startswith(tag):
            continue
        try:
            if not line.startswith(tag + b" "):
                raise ValueError("damaged observation prefix")
            row = canonical(json.loads(line[len(tag) + 1:], object_pairs_hook=unique_object,
                                       parse_constant=no_constant, parse_float=finite_float), format)
            tick = row["tick"]
            if previous is not None and tick <= previous:
                raise ValueError(f"duplicate/backward tick {tick} after {previous}")
            previous = tick
            if first <= tick < first + length:
                if tick != expected:
                    raise ValueError(f"missing tick {expected}, next observed {tick}")
                expected += 1
                if enemies:
                    if "enemies" in row or any(actor["room"] != row["room"] for actor in pending):
                        raise ValueError("mismatched enemy room or duplicate roster")
                    row["enemies"], pending = pending, []
                    seen.clear()
                yield row
            elif tick >= first + length and expected != first + length:
                raise ValueError(f"missing tick {expected}, next observed {tick}")
        except (ValueError, KeyError, TypeError, UnicodeError) as error:
            raise ValueError(f"{label}:{line_number}: {error}") from error
    if expected != first + length:
        raise ValueError(f"{label}: EOF before required tick {expected}")


def leaves(value, path=""):
    if isinstance(value, dict):
        if not value:
            yield path, (dict, {})
        for key in sorted(value):
            yield from leaves(value[key], path + "." + key if path else key)
    elif isinstance(value, list):
        yield path + ".length", (int, len(value))
        for i, item in enumerate(value):
            yield from leaves(item, f"{path}[{i}]")
    else:
        yield path, (type(value), value)


def selected(row, *, ignore_player_counter, card, input, scene_origin, player_origin=None):
    row = dict(row)
    row.pop("tick")
    if ignore_player_counter or player_origin is not None:
        row["player"] = list(row["player"])
        row["player"][1] = 0 if ignore_player_counter else row["player"][1] - player_origin
    for key, mode in (("card", card), ("input", input)):
        if mode == "ignore":
            row.pop(key)
    if scene_origin is not None:
        row["scene"] -= scene_origin
    return dict(leaves(row))


def compare(reference, fixture, reference_first, fixture_first, length, *, reference_format="qa",
            fixture_format="qa", ignore_player_counter=False, card="compare", input="compare", relative_scene=False,
            enemies=False, relative_player_counter=False):
    if any(type(x) is not int or x < 0 for x in (reference_first, fixture_first)) or type(length) is not int or length < 1:
        raise ValueError("nonnegative starts and a positive length are required")
    if reference_format not in TAG or fixture_format not in TAG or card not in ("compare", "ignore") or input not in ("compare", "ignore"):
        raise ValueError("invalid format or comparison mode")
    if enemies and (reference_format != "qa" or fixture_format != "qa"):
        raise ValueError("enemy observations require two QA traces")
    if ignore_player_counter and relative_player_counter:
        raise ValueError("choose one player counter comparison mode")
    options = dict(ignore_player_counter=ignore_player_counter, card=card, input=input,
                   relative_scene=relative_scene, reference_format=reference_format, fixture_format=fixture_format)
    result = dict(status="invalid", length=length, compared_ticks=0, options=options,
                  field_first_differences={}, integrity_errors=[])
    if enemies:
        options["enemies"] = True
        result["enemy_records"] = [0, 0]
    rows = [window_rows(reference, reference_first, length, reference_format, "reference", enemies),
            window_rows(fixture, fixture_first, length, fixture_format, "fixture", enemies)]
    prefix, origins = 0, [None, None]
    player_origins = [None, None]
    try:
        for offset in range(length):
            pair = [next(rows[0]), next(rows[1])]
            if enemies:
                for i, observation in enumerate(pair):
                    result["enemy_records"][i] += len(observation["enemies"])
            if offset == 0 and relative_scene:
                origins = [x["scene"] for x in pair]
            if offset == 0 and relative_player_counter:
                player_origins = [x["player"][1] for x in pair]
                options["relative_player_counter"] = True
                result["player_counter_origins"] = player_origins
            values = [selected(x, ignore_player_counter=ignore_player_counter, card=card, input=input,
                               scene_origin=origins[i], player_origin=player_origins[i]) for i, x in enumerate(pair)]
            different = False
            for field in sorted(values[0].keys() | values[1].keys()):
                left, right = values[0].get(field), values[1].get(field)
                if left != right:
                    different = True
                    result["field_first_differences"].setdefault(field, dict(
                        offset=offset, reference_tick=pair[0]["tick"], fixture_tick=pair[1]["tick"],
                        reference=MISSING if left is None else left[1], fixture=MISSING if right is None else right[1]))
            result["compared_ticks"] += 1
            if not different and prefix == offset:
                prefix += 1
        # Do not return a success until both entire input streams are checked.
        for iterator in rows:
            if next(iterator, None) is not None:
                raise ValueError("extra selected observation")
        if enemies and not all(result["enemy_records"]):
            raise ValueError("missing enemy observations in selected window")
        result["status"] = "different" if result["field_first_differences"] else "matched"
    except (ValueError, StopIteration) as error:
        result["integrity_errors"].append(str(error) or "incomplete selected window")
    result["matched_prefix"] = dict(length=prefix, reference_first=reference_first, fixture_first=fixture_first,
                                    reference_last=reference_first + prefix - 1 if prefix else None,
                                    fixture_last=fixture_first + prefix - 1 if prefix else None)
    result["projection"] = "QA_NATIVE_STATE fields; native-input-only fields are not compared"
    if enemies:
        result["projection"] += ". Includes ordered NATIVE_ENEMY_STATE rows with relabeled identities."
    return result


def open_log(path):
    """Read archived and live logs through the same bounded window reader."""
    return gzip.open(path, "rb") if path.suffix.lower() == ".gz" else path.open("rb")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("fixture", type=Path)
    parser.add_argument("--reference-first", type=number, required=True)
    parser.add_argument("--fixture-first", type=number, required=True)
    parser.add_argument("--length", type=number, required=True, help="tick count, inclusive of each first tick")
    parser.add_argument("--reference-format", choices=TAG, default="qa")
    parser.add_argument("--fixture-format", choices=TAG, default="qa")
    counts = parser.add_mutually_exclusive_group()
    counts.add_argument("--relative-player-counter", action="store_true",
                        help="subtract each first player update count and check subsequent increments")
    counts.add_argument("--ignore-player-counter", action="store_true", help="ignore only cumulative player[1] while still checking HP and state")
    parser.add_argument("--card", choices=("compare", "ignore"), default="compare")
    parser.add_argument("--input", choices=("compare", "ignore"), default="compare")
    parser.add_argument("--relative-scene", action="store_true", help="compare scene serial increments from each first observation")
    parser.add_argument("--enemies", action="store_true",
                        help="compare ordered QA enemy samples with local handles and epochs relabeled")
    args = parser.parse_args(argv)
    try:
        with open_log(args.reference) as ref, open_log(args.fixture) as fixture:
            result = compare(ref, fixture, args.reference_first, args.fixture_first, args.length,
                             reference_format=args.reference_format, fixture_format=args.fixture_format,
                             ignore_player_counter=args.ignore_player_counter, card=args.card, input=args.input,
                             relative_scene=args.relative_scene, enemies=args.enemies,
                             relative_player_counter=args.relative_player_counter)
    except (ValueError, OSError, EOFError, zlib.error) as error:
        result = dict(status="invalid", integrity_errors=[str(error)])
    result.update(reference=str(args.reference), fixture=str(args.fixture))
    print(json.dumps(result, ensure_ascii=False, indent=2, allow_nan=False))
    return {"matched": 0, "different": 2, "invalid": 1}[result["status"]]


if __name__ == "__main__":
    raise SystemExit(main())
