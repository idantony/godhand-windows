"""Export an ordinary Windows recording with an unchanged memory card."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import sys


# Input masks at the native keyboard/XInput adapter, before game-side mapping.
# Trigger inputs have their own pressure fields in the CPU tape format.
BUTTONS = (
    (0x0040, 0x1000), (0x0020, 0x2000), (0x0080, 0x4000), (0x0010, 0x8000),
    (0x1000, 0x0001), (0x4000, 0x0002), (0x8000, 0x0004), (0x2000, 0x0008),
    (0x0800, 0x0010), (0x0100, 0x0020), (0x0200, 0x0040), (0x0400, 0x0080),
    (0x0004, 0x0100), (0x0008, 0x0200),
)


def sample(controls):
    if (controls["synthetic"] is not False or type(controls["analog_valid"]) is not int or
            controls["analog_valid"] != 1 or any(type(controls[key]) is not int or
            controls[key] not in (0, 1) for key in ("focused", "connected"))):
        raise ValueError("expected an ordinary window input and valid port state")
    if "wire" not in controls or "digital" not in controls:
        raise ValueError("this recording predates capture of pre-mapping input")
    digital, wire = controls["digital"], controls["wire"]
    if (type(digital) is not int or not 0 <= digital <= 65535 or
            not isinstance(wire, list) or len(wire) != 4 or
            any(type(v) is not int or not 0 <= v <= 255 for v in wire)):
        raise ValueError("invalid digital or analog wire sample")
    if not (controls["focused"] and controls["connected"]) and (digital or wire != [128]*4):
        raise ValueError("inactive input supplied an active wire or digital word")
    rx, ry, lx, ly = [(v - 128) * 256 for v in wire]
    # Select one XInput value for each observed byte. The Y axis is inverted.
    buttons = sum(mask for bit, mask in BUTTONS if digital & bit)
    return [buttons, lx, min(32767, -ly), rx, min(32767, -ry),
            255 if digital & 1 else 0, 255 if digital & 2 else 0, 1]


def cpu_state(row):
    player, controls, title, card = (row[k] for k in ("player", "input", "title", "card"))
    return dict(tick=row["tick"], phase=row["host_phase"], room=row["room"],
                state=row["game_state"], scene=row["scene_serial"], frontier=row["frontier"],
                rng=row["rng"], player=[player["hp"], player["updates"], player["state_entry"],
                                        *player["state"]], xyz=player["position_bits"],
                title=[title[k] for k in ("live", "mode", "phase", "subphase", "timer", "selection")],
                card=[card[k] for k in ("phase", "subphase", "load_mode", "load_phase", "present_mask")],
                input=[controls[k] for k in ("held", "pressed", "released", "analog_valid")] + controls["axes"])


def checked_bytes(path, expected):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f"recorded SHA-256 differs for {path}")
    return data


def owned_close_tail(process, terminal, rows):
    """Reuse ordinary acceptance's ownership and neutral-tail checks, without
    inventing a driver observation of the final update after WM_CLOSE."""
    if process.get("backbuffer_capture"):
        raise ValueError("capture-time updates require an explicit ordinary lifecycle receipt")
    observed = process.get("trace_rows")
    if (type(observed) is not int or observed <= 0 or len(rows) != observed + 1 or
            type(process.get("returncode")) is not int or process["returncode"] != 0 or
            process.get("normal_close_posted") is not True or
            process.get("close_reason") != "route-owned-WM_CLOSE" or
            terminal.get("window_error") != 4 or terminal.get("frontier") != "00000000" or
            rows[-1].get("host_phase") != 0 or
            any(type(terminal.get(key)) is not int or terminal[key] != 0 for key in
                ("host_phase", "host_error", "subsystem_error", "renderer_error",
                 "world_gpu_error", "effect_post_error", "exit_code"))):
        raise ValueError("extra window input requires one observed normal owned-close tail")
    # The checker is independently importable by path, like other project tools.
    # Its existing dependencies are local tools too; do not retain a sys.path change.
    original_path = sys.path[:]
    try:
        sys.path.insert(0, str(Path(__file__).resolve().parent))
        spec = importlib.util.spec_from_file_location(
            "ordinary_close_evidence", Path(__file__).with_name("check-ordinary-save-reload.py"))
        checker = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(checker)
    finally:
        sys.path[:] = original_path
    checker.check_owned_events(dict(process=process, rows=rows[:observed]), observed)
    result = checker.check_capture_tail(dict(process=process, rows=rows), observed)
    for row in rows[observed - 1:]:
        pad = row["input"]
        if pad["digital"] != 0 or pad["wire"] != [128] * 4 or any(
                pad[key] != 0 for key in ("held", "pressed", "released")) or pad["axes"] != [0] * 4:
            raise ValueError("owned-close observation and tail must have neutral physical input")
    return {key: value for key, value in result.items() if key != "rows"}


def export(process_path, destination, *, require_muted=False):
    manifest = process_path.read_bytes()
    process = json.loads(manifest)
    card = process["profile_before"]
    if (len(process["argv"]) != 1 or not isinstance(card, dict) or
            type(process["profile_existed_before"]) is not bool or
            (card and not process["profile_existed_before"]) or process["profile_after"] != card or
            any(not isinstance(digest, str) or not re.fullmatch(r"[0-9a-f]{64}", digest)
                for digest in card.values()) or
            process.get("forced_cleanup") or process.get("watchdog_close")):
        raise ValueError("expected a zero-argument recording with an unchanged card")
    exe = Path(process["argv"][0])
    checked_bytes(exe, process["exe_sha256"])
    terminal = json.loads(checked_bytes(process_path.with_name("stdout.log"), process["stdout.log_sha256"]))
    # A private desktop isolates input, not audio. An environment request
    # alone cannot prove an older build actually ran muted. Keep historical
    # receipts byte-compatible when no test mute was requested.
    overrides = process.get("environment_overrides", {})
    if not isinstance(overrides, dict):
        raise ValueError("invalid window environment overrides")
    if require_muted or "GODHAND_TEST_MUTED" in overrides:
        if (overrides.get("GODHAND_TEST_MUTED") != "1" or process.get("muted") is not True or
                terminal.get("muted") is not True):
            raise ValueError("zero-argument test mute was not requested and confirmed")
    stderr = checked_bytes(process_path.with_name("stderr.log"), process["stderr.log_sha256"])
    if (terminal["synthetic_input"] is not False or terminal["hidden"] is not False or
            terminal["prefix_mode"] is not False or terminal["exit_code"] != process["returncode"] or
            terminal["exit_code"] not in (0, 4)):
        raise ValueError("not an ordinary window recording with a completed exit or native frontier")
    tape, reference, ports = [], [], []
    # Exact-count recordings retain the original streaming memory behavior.
    rows = [] if process.get("ordinary_window_lifecycle") or process.get("trace_rows") != terminal["ticks"] else None
    last = None
    for line in stderr.splitlines():
        if line.startswith(b"NATIVE_INPUT "):
            row = json.loads(line[len(b"NATIVE_INPUT "):])
            tick = len(tape)
            if type(row["tick"]) is not int or row["tick"] != tick + 1 or tick >= 100000:
                raise ValueError("ordinary input ticks must be continuous from 1, up to 100000")
            try:
                values = sample(row["input"])
                state = cpu_state(row)
            except (KeyError, ValueError) as error:
                raise ValueError(f"ordinary input tick {tick + 1}: {error}") from error
            values = " ".join(str(v) for v in [tick, *values])
            tape.append(values)
            ports.append(f"{tick} {row['input']['focused']} {row['input']['connected']}")
            reference.extend(("QA_R200_APPLIED " + values, "QA_NATIVE_STATE " + json.dumps(state)))
            if rows is not None:
                rows.append(row)
            last = row
    if (last is None or len(tape) != terminal["ticks"] or
            last["frontier"] != terminal["frontier"] or
            last["scene_presents"] != terminal["scene_frames_presented"]):
        raise ValueError("window trace disagrees with the terminal report")
    if type(process.get("trace_rows")) is not int or process["trace_rows"] <= 0:
        raise ValueError("invalid driver-observed trace row count")
    tail = None
    if len(tape) != process["trace_rows"]:
        tail = owned_close_tail(process, terminal, rows)
    lifecycle_record = None
    if process.get("ordinary_window_lifecycle"):
        spec = importlib.util.spec_from_file_location("ordinary_window_report", Path(__file__).with_name("ordinary_window_report.py"))
        lifecycle = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(lifecycle)
        lifecycle_record = lifecycle.validate(process, terminal, rows, process_path.parent)
    destination.mkdir(parents=True, exist_ok=False)
    record = dict(source_process=str(process_path.resolve()), process_sha256=hashlib.sha256(manifest).hexdigest(),
                  executable_sha256=process["exe_sha256"], stderr_sha256=process["stderr.log_sha256"],
                  stdout_sha256=process["stdout.log_sha256"], ticks=len(tape),
                  source_frontier=last["frontier"], source_presented_frames=last["scene_presents"],
                  scope="XInput-equivalent samples derived from the observed digital word and raw wire bytes; "
                        "reference states observed in the Windows process. CPU execution is a separate check.")
    if tail is not None:
        record["driver_observed_ticks"] = process["trace_rows"]
        record["normal_close_tail"] = tail
    if lifecycle_record is not None:
        record["ordinary_window_lifecycle"] = lifecycle_record
    if card:
        record["card_files"] = card
    for filename, lines in (("input.txt", tape), ("window-port.txt", ports), ("comparison-reference.log", reference)):
        content = ("\n".join(lines) + "\n").encode("ascii")
        (destination / filename).write_bytes(content)
        record[filename + "_sha256"] = hashlib.sha256(content).hexdigest()
    (destination / "source.json").write_text(json.dumps(record, indent=2) + "\n", encoding="utf-8")
    return record


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--process", type=Path, required=True)
    parser.add_argument("--destination", type=Path, required=True)
    parser.add_argument("--require-muted", action="store_true",
                        help="require the zero-argument test mute request and both mute reports")
    args = parser.parse_args()
    try:
        receipt = export(args.process, args.destination, require_muted=args.require_muted)
    except (KeyError, TypeError, ValueError, OSError) as error:
        parser.exit(1, f"{error}\n")
    print(f'{receipt["ticks"]} samples exported from the ordinary window.')
