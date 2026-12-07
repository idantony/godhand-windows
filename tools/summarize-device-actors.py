"""Summarize recorded device actor submissions; never run the game or inspect pixels."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys

TAG = b"QA_ACTOR_SUBMISSION "
RAW_OFFSETS = ("24C", "1704", "250", "16D0")
TRACE_CAP = 4096
UINT32_MAX = (1 << 32) - 1
UINT64_MAX = (1 << 64) - 1
HEX8 = re.compile(r"[0-9A-Fa-f]{8}\Z")
SHA256 = re.compile(r"[0-9a-fA-F]{64}\Z")

def hash_bytes(data):
    return hashlib.sha256(data).hexdigest()


def reject_constant(value):
    raise ValueError("nonfinite JSON constant: " + value)


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError("duplicate JSON key: " + key)
        result[key] = value
    return result


def parse_json(data):
    return json.loads(data, object_pairs_hook=unique_object,
                      parse_constant=reject_constant)


def input_json(path):
    fact = {"path": str(path), "status": "missing", "sha256": None}
    try:
        raw = path.read_bytes()
    except FileNotFoundError:
        return fact, None
    except OSError as error:
        fact["status"] = "unreadable"
        fact["error"] = str(error)
        return fact, None
    fact["sha256"] = hashlib.sha256(raw).hexdigest()
    try:
        value = parse_json(raw.decode("utf-8-sig"))
        if not isinstance(value, dict):
            raise ValueError("expected a JSON object")
    except (UnicodeError, ValueError) as error:
        fact["status"] = "malformed"
        fact["error"] = str(error)
        return fact, None
    fact["status"] = "present"
    return fact, value


def strict_int(value):
    return type(value) is int


def int_fact(obj, key):
    if not isinstance(obj, dict) or key not in obj:
        return {"status": "missing", "value": None}
    value = obj[key]
    if not strict_int(value):
        return {"status": "invalid_type", "recorded_type": type(value).__name__,
                "value": None}
    return {"status": "recorded", "value": value}


def bool_fact(obj, key):
    if not isinstance(obj, dict) or key not in obj:
        return {"status": "missing", "value": None}
    value = obj[key]
    if type(value) is not bool:
        return {"status": "invalid_type", "recorded_type": type(value).__name__,
                "value": None}
    return {"status": "recorded", "value": value}


def int_list_fact(value):
    if not isinstance(value, list):
        return {"status": "missing" if value is None else "invalid_type",
                "values": None}
    values = []
    invalid = 0
    for item in value:
        if strict_int(item):
            values.append(item)
        else:
            invalid += 1
    return {"status": "recorded" if invalid == 0 else "partial_invalid",
            "values": values, "invalid_items": invalid}


def parse_selector(value, present):
    if not present or value is None or value == "":
        return {"status": "missing", "reason": "launch has no actor_draw_trace selector"}
    if not isinstance(value, str):
        return {"status": "malformed", "reason": "selector must be a decimal colon tuple"}
    parts = value.split(":")
    if len(parts) != 4 or any(not re.fullmatch(r"[0-9]+", part) for part in parts):
        return {"status": "malformed", "reason": "expected first:last:handleA:handleB"}
    numbers = [int(part, 10) for part in parts]
    first, last, handle_a, handle_b = numbers
    if first > UINT64_MAX or last > UINT64_MAX:
        return {"status": "malformed", "reason": "scene exceeds uint64"}
    if handle_a > UINT32_MAX or handle_b > UINT32_MAX:
        return {"status": "malformed", "reason": "handle exceeds uint32"}
    if first == 0 or last < first or last - first >= 64 or handle_a == 0 or handle_b == 0:
        return {"status": "malformed", "reason": "selector violates header bounds"}
    return {"status": "enabled", "first_scene": first, "last_scene": last,
            "handles": [handle_a, handle_b], "scene_span": last - first + 1}


def new_group(scene, handle, kind):
    return {
        "scene": scene, "handle": handle, "kind": kind,
        "submission_records": 0, "draw_succeeded_true": 0,
        "draw_succeeded_false": 0, "first_tick": None, "last_tick": None,
        "raw_fields": {
            offset: {"values": set(), "missing": 0, "malformed": 0}
            for offset in RAW_OFFSETS
        },
    }


def summarize_fields(group):
    output = {}
    for offset in RAW_OFFSETS:
        item = group["raw_fields"][offset]
        values = sorted(item["values"])
        # The count is tracked separately from distinct values.
        observed = item.get("observed", 0)
        missing = item["missing"]
        malformed = item["malformed"]
        stable = len(values) == 1 if observed else None
        if not observed:
            status = "unavailable" if missing else "unknown"
        elif len(values) > 1:
            status = "varies"
        elif missing or malformed:
            status = "stable_among_observed_incomplete"
        else:
            status = "stable"
        output[offset] = {
            "status": status,
            "stable_among_observed": stable,
            "complete_for_successful_records": (
                observed + missing + malformed == group["draw_succeeded_true"]
                and missing == 0 and malformed == 0
            ),
            "observed_records": observed,
            "missing_records": missing,
            "malformed_records": malformed,
            "distinct_values": values,
        }
    statuses = [item["status"] for item in output.values()]
    if "varies" in statuses:
        overall = "varies"
    elif all(status == "stable" for status in statuses):
        overall = "stable"
    elif all(status == "unavailable" for status in statuses):
        overall = "unavailable"
    elif any(status != "unknown" for status in statuses):
        overall = "partial_or_unavailable"
    else:
        overall = "unknown"
    return output, overall


def scan_log(path, selector):
    fact = {"path": str(path), "status": "missing", "sha256": None}
    if not path.is_file():
        return fact, {"tagged_records": 0, "valid_records": 0,
                      "malformed_records": 0, "out_of_contract_records": 0,
                      "groups": [], "max_ordinal": None,
                      "ordinal_sequence": "not_observed",
                      "record_limit_status": "unknown"}
    digest = hashlib.sha256()
    tagged = malformed = out_of_contract = 0
    ordinals = []
    groups = {}
    with path.open("rb") as stream:
        for line_number, raw in enumerate(stream, 1):
            digest.update(raw)
            if not raw.startswith(TAG):
                continue
            tagged += 1
            if selector.get("status") != "enabled":
                continue
            try:
                text = raw.decode("utf-8").rstrip("\r\n")
                payload = text[len(TAG.decode("ascii")):]
                row = parse_json(payload)
                if not isinstance(row, dict):
                    raise ValueError("expected a JSON object")
            except (UnicodeError, ValueError):
                malformed += 1
                continue

            fields = ("tick", "scene", "ordinal", "handle", "kind")
            if any(not strict_int(row.get(name)) for name in fields):
                malformed += 1
                continue
            tick, scene, ordinal, handle, kind = (row[name] for name in fields)
            if type(row.get("draw_succeeded")) is not bool:
                malformed += 1
                continue
            if (tick < 0 or tick > UINT64_MAX or scene < selector["first_scene"]
                    or scene > selector["last_scene"] or ordinal < 1
                    or ordinal > TRACE_CAP or handle not in selector["handles"]
                    or kind < 0 or kind > UINT32_MAX):
                out_of_contract += 1
                continue

            ordinals.append(ordinal)
            key = (scene, handle, kind)
            group = groups.setdefault(key, new_group(scene, handle, kind))
            group["submission_records"] += 1
            group["draw_succeeded_true" if row["draw_succeeded"]
                  else "draw_succeeded_false"] += 1
            group["first_tick"] = tick if group["first_tick"] is None else min(group["first_tick"], tick)
            group["last_tick"] = tick if group["last_tick"] is None else max(group["last_tick"], tick)

            raw_fields = row.get("raw_fields")
            if not row["draw_succeeded"]:
                continue
            for offset in RAW_OFFSETS:
                state = group["raw_fields"][offset]
                if not isinstance(raw_fields, dict) or offset not in raw_fields:
                    state["malformed"] += 1
                    continue
                value = raw_fields[offset]
                if value is None:
                    state["missing"] += 1
                elif isinstance(value, str) and HEX8.fullmatch(value):
                    state["values"].add(value.upper())
                    state["observed"] = state.get("observed", 0) + 1
                else:
                    state["malformed"] += 1

    fact["status"] = "present"
    fact["sha256"] = digest.hexdigest()
    if ordinals and ordinals == list(range(1, len(ordinals) + 1)):
        sequence = "contiguous_from_1"
    elif ordinals:
        sequence = "noncontiguous_or_truncated"
    else:
        sequence = "not_observed"
    max_ordinal = max(ordinals) if ordinals else None
    if max_ordinal == TRACE_CAP:
        limit_status = "last_allowed_ordinal_seen; truncation_possible_not_proven"
    else:
        limit_status = "limit_not_indicated_by_observed_ordinals"
    summaries = []
    for key in sorted(groups):
        group = groups[key]
        fields, stable = summarize_fields(group)
        summaries.append({
            "scene": group["scene"], "handle": group["handle"], "kind": group["kind"],
            "submission_records": group["submission_records"],
            "draw_succeeded_true": group["draw_succeeded_true"],
            "draw_succeeded_false": group["draw_succeeded_false"],
            "tick_range": [group["first_tick"], group["last_tick"]],
            "raw_fields_within_scene": fields,
            "within_scene_stability": stable,
        })
    return fact, {
        "tagged_records": tagged,
        "valid_records": len(ordinals),
        "malformed_records": malformed,
        "out_of_contract_records": out_of_contract,
        "groups": summaries,
        "max_ordinal": max_ordinal,
        "ordinal_sequence": sequence,
        "record_limit_status": limit_status,
    }


def proof_scalar(proof, key):
    return int_fact(proof, key)


def capture_layer(value):
    if not isinstance(value, dict):
        return {"status": "missing_or_invalid", "path": None, "sha256": None}
    path = value.get("path")
    digest = value.get("sha256")
    valid_hash = isinstance(digest, str) and bool(SHA256.fullmatch(digest))
    return {
        "status": "recorded" if isinstance(path, str) and valid_hash else "missing_or_malformed",
        "path": path if isinstance(path, str) else None,
        "sha256": digest.lower() if valid_hash else None,
    }


def capture_summary(verification):
    captures = verification.get("captures")
    if isinstance(captures, list):
        rows = []
        for row in captures:
            if not isinstance(row, dict):
                rows.append({"status": "malformed", "scene_serial": None,
                             "presented": None, "composite": capture_layer(None),
                             "world": capture_layer(None)})
                continue
            scene = int_fact(row, "scene_serial")
            presented = bool_fact(row, "presented")
            rows.append({
                "status": "recorded",
                "scene_serial": scene,
                "presented": presented,
                "composite": capture_layer(row.get("composite")),
                "world": capture_layer(row.get("world")),
            })
        return {"status": "recorded", "source_schema": "captures",
                "records": rows, "capture_file_contents_read": False}
    if captures is not None:
        return {"status": "invalid_type", "source_schema": "captures",
                "records": None, "capture_file_contents_read": False}

    # Older replay receipts record parallel scene lists and a name-to-hash map.
    scenes = verification.get("capture_scenes")
    presented = verification.get("captured_presentations")
    files = verification.get("capture_files")
    if not isinstance(scenes, list) or not isinstance(presented, list) or not isinstance(files, dict):
        return {"status": "missing_or_invalid", "source_schema": "legacy_fields",
                "records": None, "capture_file_contents_read": False}
    if any(not strict_int(scene) for scene in scenes) or any(not strict_int(scene) for scene in presented):
        return {"status": "malformed", "source_schema": "legacy_fields",
                "records": None, "capture_file_contents_read": False}
    rows = []
    first = scenes[0] if scenes else None
    for scene in scenes:
        stem = "screen" if scene == first else "screen.scene-{}".format(scene)
        composite_name = stem + ".rgba"
        world_name = composite_name + ".world.rgba"
        rows.append({
            "status": "recorded",
            "scene_serial": {"status": "recorded", "value": scene},
            "presented": {"status": "recorded", "value": scene in presented},
            "composite": capture_layer({"path": composite_name,
                                        "sha256": files.get(composite_name)}),
            "world": capture_layer({"path": world_name,
                                    "sha256": files.get(world_name)}),
        })
    return {"status": "recorded", "source_schema": "legacy_fields",
            "records": rows, "capture_file_contents_read": False}


def proof_summary(verification):
    if verification is None:
        return {"status": "unknown", "reason": "verification.json missing or malformed"}
    cap = verification.get("tick_cap")
    if isinstance(cap, dict):
        cap_status = "recorded"
        cap_fields = {key: int_fact(cap, key) for key in
                      ("tick", "cap", "scene_presents", "mc_presents",
                       "scene_presents_before_display", "exit")}
        cap_fields["drained"] = bool_fact(cap, "drained")
        cap_fields["terminal_scene_presented"] = bool_fact(cap, "terminal_scene_presented")
    elif cap is None:
        cap_status, cap_fields = "missing", None
    else:
        cap_status, cap_fields = "invalid_type", None
    errors = verification.get("renderer_errors")
    if isinstance(errors, dict):
        error_summary = {}
        for key, value in sorted(errors.items()):
            if strict_int(value):
                error_summary[key] = {"status": "recorded", "value": value}
            else:
                error_summary[key] = {"status": "invalid_type",
                                      "recorded_type": type(value).__name__,
                                      "value": None}
        errors_status = "recorded"
    elif errors is None:
        error_summary, errors_status = None, "missing"
    else:
        error_summary, errors_status = None, "invalid_type"

    return {
        "status": verification.get("status") if isinstance(verification.get("status"), str) else "unknown",
        "raw_samples": proof_scalar(verification, "raw_samples"),
        "compared_gameplay_states": proof_scalar(verification, "compared_gameplay_states"),
        "scene_frames_presented": proof_scalar(verification, "scene_frames_presented"),
        "tick_cap": {"status": cap_status, "fields": cap_fields},
        "renderer_errors": {"status": errors_status, "fields": error_summary},
        "capture": capture_summary(verification),
        "capture_scenes": int_list_fact(verification.get("capture_scenes")),
        "captured_presentations": int_list_fact(verification.get("captured_presentations")),
    }


def identity_summary(launch):
    if launch is None:
        return {
            "source": {"status": "unknown"},
            "executable": {"status": "unknown", "actual_hash_checked": False},
        }
    argv = launch.get("argv")
    exe_path = argv[0] if isinstance(argv, list) and argv and isinstance(argv[0], str) else None
    exe_hash = launch.get("exe_sha256")
    exe_hash_valid = isinstance(exe_hash, str) and bool(SHA256.fullmatch(exe_hash))
    source_path = launch.get("source_snapshot")
    source_hash = launch.get("source_snapshot_sha256")
    source_hash_valid = isinstance(source_hash, str) and bool(SHA256.fullmatch(source_hash))
    source_counts = launch.get("source_input_counts")
    if isinstance(source_counts, dict):
        counts = {key: ({"status": "recorded", "value": value}
                        if strict_int(value) and value >= 0
                        else {"status": "invalid_type", "value": None})
                  for key, value in sorted(source_counts.items())}
    else:
        counts = None
    return {
        "source": {
            "status": "recorded" if source_path and source_hash_valid else "unknown_or_malformed",
            "snapshot_path": source_path if isinstance(source_path, str) else None,
            "snapshot_sha256": source_hash if source_hash_valid else None,
            "comparison": launch.get("source_comparison") if isinstance(launch.get("source_comparison"), str) else None,
            "input_counts": counts,
        },
        "executable": {
            "status": "recorded" if exe_path and exe_hash_valid else "unknown_or_malformed",
            "path": exe_path,
            "recorded_sha256": exe_hash if exe_hash_valid else None,
            "actual_sha256": None,
            "actual_hash_checked": False,
        },
    }


def summarize(case):
    case = Path(case).resolve()
    if not case.is_dir():
        raise ValueError("case must be an existing directory")
    verification_fact, verification = input_json(case / "verification.json")
    launch_fact, launch = input_json(case / "launch.json")
    selector = parse_selector(
        launch.get("actor_draw_trace") if launch else None,
        launch is not None and "actor_draw_trace" in launch,
    )
    log_fact, log = scan_log(case / "stderr.log", selector)
    expected = verification.get("trace_sha256") if verification else None
    if verification is None:
        integrity = {"status": "unknown_proof_missing_or_malformed",
                     "recorded_sha256": None, "input_sha256": log_fact["sha256"]}
    elif expected is None:
        integrity = {"status": "unknown_proof_hash_missing",
                     "recorded_sha256": None, "input_sha256": log_fact["sha256"]}
    elif not isinstance(expected, str) or not SHA256.fullmatch(expected):
        integrity = {"status": "malformed_proof_hash",
                     "recorded_sha256": None, "input_sha256": log_fact["sha256"]}
    elif log_fact["sha256"] is None:
        integrity = {"status": "unknown_stderr_missing",
                     "recorded_sha256": expected, "input_sha256": None}
    elif expected.lower() == log_fact["sha256"]:
        integrity = {"status": "matched",
                     "recorded_sha256": expected.lower(), "input_sha256": log_fact["sha256"]}
    else:
        integrity = {"status": "mismatch",
                     "recorded_sha256": expected.lower(), "input_sha256": log_fact["sha256"]}

    if selector["status"] == "missing":
        trace_status, reason = "unknown", "No actor_draw_trace selector was recorded."
    elif selector["status"] == "malformed":
        trace_status, reason = "malformed", selector["reason"]
    elif log_fact["status"] == "missing":
        trace_status, reason = "unknown", "stderr.log is missing."
    elif log["tagged_records"] == 0:
        trace_status, reason = "unknown", "Trace was configured but no QA_ACTOR_SUBMISSION rows were found."
    elif log["malformed_records"] or log["out_of_contract_records"]:
        trace_status, reason = "observed_with_malformed_or_out_of_contract_rows", None
    else:
        trace_status, reason = "observed", None

    successes = None
    if selector["status"] == "enabled":
        successes = sum(group["draw_succeeded_true"] for group in log["groups"])
    result = {
        "schema_version": 1,
        "summary_kind": "recorded-evidence-summary-only",
        "case": str(case),
        "inputs": {
            "verification.json": verification_fact,
            "launch.json": launch_fact,
            "stderr.log": log_fact,
        },
        "identity": identity_summary(launch),
        "proof": proof_summary(verification),
        "proof_integrity": {
            "stderr_trace_sha256": integrity,
            "interpretation": "Recorded hash comparison only; does not authenticate the executable or image pixels.",
        },
        "actor_draw_trace": {
            "status": trace_status,
            "reason": reason,
            "selector": selector,
            "tagged_records": log["tagged_records"],
            "valid_records": log["valid_records"],
            "malformed_records": log["malformed_records"],
            "out_of_contract_records": log["out_of_contract_records"],
            "recorded_draw_succeeded_true": successes,
            "ordinal_sequence": log["ordinal_sequence"],
            "max_ordinal": log["max_ordinal"],
            "record_limit": TRACE_CAP,
            "record_limit_status": log["record_limit_status"],
            "groups": log["groups"] if selector["status"] == "enabled" else [],
            "stability_scope": "Per scene/handle/kind group, comparing only recorded raw fields from rows with draw_succeeded=true.",
        },
        "claims": {
            "recorded_draw_success_only": True,
            "pixel_attribution": False,
            "complete_model": False,
            "audible_playback": False,
            "gameplay_acceptance": False,
        },
        "scope": "Reads only verification.json, launch.json, and stderr.log. Summarizes recorded observations; never runs, repairs, or accepts gameplay.",
    }
    return result


def write_fresh(path, result):
    path = Path(path)
    text = json.dumps(result, indent=2, sort_keys=True, allow_nan=False) + "\n"
    with path.open("x", encoding="utf-8", newline="\n") as stream:
        stream.write(text)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("case", type=Path)
    parser.add_argument("--output", type=Path, help="fresh JSON output; refuses overwrite")
    args = parser.parse_args(argv)
    try:
        result = summarize(args.case)
        if args.output:
            write_fresh(args.output, result)
            trace = result["actor_draw_trace"]
            print("{}: trace={}, records={}, successful_draws={}, proof_hash={}".format(
                result["case"], trace["status"], trace["valid_records"],
                trace["recorded_draw_succeeded_true"],
                result["proof_integrity"]["stderr_trace_sha256"]["status"]))
        else:
            print(json.dumps(result, indent=2, sort_keys=True, allow_nan=False))
        return 0
    except (OSError, ValueError, TypeError) as error:
        print(str(error), file=sys.stderr)
        return 65


if __name__ == "__main__":
    raise SystemExit(main())
