"""Export an ordinary Windows recording with an unchanged memory card."""
import argparse
import hashlib
import json
from pathlib import Path
import re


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


def export(process_path, destination):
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
    stderr = checked_bytes(process_path.with_name("stderr.log"), process["stderr.log_sha256"])
    if (terminal["synthetic_input"] is not False or terminal["hidden"] is not False or
            terminal["prefix_mode"] is not False or terminal["exit_code"] != process["returncode"] or
            terminal["exit_code"] not in (0, 4)):
        raise ValueError("not an ordinary window recording with a completed exit or native frontier")
    tape, reference, ports = [], [], []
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
            last = row
    if (last is None or len(tape) != terminal["ticks"] or len(tape) != process["trace_rows"] or
            last["frontier"] != terminal["frontier"] or
            last["scene_presents"] != terminal["scene_frames_presented"]):
        raise ValueError("window trace disagrees with the terminal report")
    destination.mkdir(parents=True, exist_ok=False)
    record = dict(source_process=str(process_path.resolve()), process_sha256=hashlib.sha256(manifest).hexdigest(),
                  executable_sha256=process["exe_sha256"], stderr_sha256=process["stderr.log_sha256"],
                  stdout_sha256=process["stdout.log_sha256"], ticks=len(tape),
                  source_frontier=last["frontier"], source_presented_frames=last["scene_presents"],
                  scope="XInput-equivalent samples derived from the observed digital word and raw wire bytes; "
                        "reference states observed in the Windows process. CPU execution is a separate check.")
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
    args = parser.parse_args()
    try:
        receipt = export(args.process, args.destination)
    except (KeyError, TypeError, ValueError, OSError) as error:
        parser.exit(1, f"{error}\n")
    print(f'{receipt["ticks"]} samples exported from the ordinary window.')
