"""Offline proof of ordinary existing-slot OVERWRITE, quit and separate-process reload.

This checks overwriting an existing record, not first save into an empty slot.
Other valid slots targeting the same room are rejected: present_mask proves
presence, not which record was selected; this receipt schema has no slot cursor.

No launch, build or disc reads. Receipts are trusted unsigned local evidence.
"""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path, PurePosixPath
import re
import stat
import struct
import sys

spec = importlib.util.spec_from_file_location(
    "ordinary_save_proof", Path(__file__).with_name("record-native-milestone.py"))
proof = importlib.util.module_from_spec(spec)
spec.loader.exec_module(proof)
require = proof.require


def manifest(value, label):
    require(isinstance(value, dict) and value, f"missing/nonempty {label}")
    result = {}
    for name, digest in value.items():
        require(isinstance(name, str), f"invalid path in {label}")
        name = name.replace("\\", "/")
        require(not PurePosixPath(name).is_absolute() and bool(name) and
                all(part and part not in (".", "..") and ":" not in part for part in name.split("/")),
                f"unsafe path in {label}: {name}")
        require(name not in result, f"duplicate normalized path in {label}: {name}")
        require(isinstance(digest, str) and re.fullmatch(r"[0-9a-fA-F]{64}", digest),
                f"invalid SHA256 in {label}: {name}")
        result[name] = digest.lower()
    return result


def regular(path):
    metadata = path.lstat()
    require(not stat.S_ISLNK(metadata.st_mode) and
            not getattr(metadata, "st_file_attributes", 0) & 0x400,
            f"linked/reparse input: {path}")
    return metadata


def disk_manifest(root, inputs):
    require(stat.S_ISDIR(regular(root).st_mode), f"profile is not a directory: {root}")
    result = {}
    def visit(directory):
        for path in sorted(directory.iterdir()):
            metadata = regular(path)
            if stat.S_ISDIR(metadata.st_mode):
                visit(path)
            else:
                require(stat.S_ISREG(metadata.st_mode), f"nonregular profile file: {path}")
                result[path.relative_to(root).as_posix()] = inputs.checked(path)
    visit(root)
    return result


def record_info(data):
    # Reused from the tested private check-save-profile.py byte audit.
    require(len(data) == 0xB400, "record size must be 0xB400")
    calculated = 0x9BE6FA3B72AFDA1D
    for offset in range(0, 0xB108, 8):
        calculated ^= struct.unpack_from("<Q", data, offset)[0]
    stored = struct.unpack_from("<Q", data, 0xB110)[0]
    version, mode = struct.unpack_from("<II", data)
    require(version == 0x3DCCCCCD, "record version must be 0x3DCCCCCD")
    require(calculated == stored, "record checksum mismatch")
    return dict(bytes=len(data), version_bits=f"{version:08x}", mode=mode,
                checksum=f"{stored:016x}", header_room=struct.unpack_from("<H", data, 0xC)[0],
                target_room=struct.unpack_from("<H", data, 0x2C)[0],
                source_room=struct.unpack_from("<H", data, 0x2E)[0])


def check_input_record(path, room, expected_sha256=None):
    """Check a selected slot before spending time launching a recorded route."""
    with path.open("rb") as stream:
        data = stream.read(0xB401)
    info = record_info(data)
    target = info["target_room"]
    require(target == room, f"save target is 0x{target:03X}, expected 0x{room:03X}")
    digest = hashlib.sha256(data).hexdigest()
    if expected_sha256 is not None:
        require(re.fullmatch("[a-fA-F0-9]{64}", expected_sha256), "expected a full SHA-256")
        require(digest == expected_sha256.lower(), f"save SHA-256 mismatch: actual {digest}")
    return dict(status="verified-input-record", sha256=digest, **info)


def trace_rows(path):
    rows = []
    for number, line in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        require(not line.startswith(("QA_SCENE_ERROR ", "QA_AUDIO_FRONTIER ")),
                f"failure diagnostic in {path}:{number}")
        if not line.startswith("NATIVE_INPUT "):
            continue
        try:
            row = json.loads(line[len("NATIVE_INPUT "):])
            require(isinstance(row, dict), "trace observation must be an object")
            require(type(row.get("tick")) is int and row["tick"] == len(rows) + 1,
                    "trace ticks must start at1 and be contiguous")
            require(proof.address(row.get("frontier")) == "00000000", "trace has a frontier")
        except (ValueError, TypeError) as error:
            raise proof.ProofError(f"{path}:{number}: {error}") from error
        rows.append(row)
    require(rows, f"missing NATIVE_INPUT records: {path}")
    presents = [row.get("scene_presents") for row in rows]
    require(all(type(value) is int and value >= 0 for value in presents) and
            presents == sorted(presents), f"missing/regressing scene presents: {path}")
    return rows


def process_evidence(path, inputs, role):
    process, fact = inputs.report(path)
    argv = process.get("argv")
    require(isinstance(argv, list) and len(argv) == 1 and isinstance(argv[0], str),
            f"{role}.argv must contain only ordinary executable (no arguments)")
    require(type(process.get("pid")) is int and process["pid"] > 0, f"missing {role}.pid")
    require(type(process.get("returncode")) is int and process["returncode"] == 0 and
            process.get("normal_close_posted") is True,
            f"{role} must report normal close and exit0")
    require(not any(process.get(key) for key in ("forced_cleanup", "watchdog_close")),
            f"{role} used forced/watchdog cleanup")
    require(isinstance(process.get("resource_root"), str) and process["resource_root"],
            f"missing {role}.resource_root")
    exe = Path(argv[0]).resolve()
    require(isinstance(process.get("exe_sha256"), str), f"missing {role}.exe_sha256")
    inputs.checked(exe, process["exe_sha256"])
    stdout, stderr = path.parent / "stdout.log", path.parent / "stderr.log"
    for name, log in (("stdout.log", stdout), ("stderr.log", stderr)):
        require(name + "_sha256" in process, f"missing {role}.{name}_sha256")
        inputs.checked(log, process[name + "_sha256"])
    terminal, _ = inputs.report(stdout)
    for key in ("host_phase", "host_error", "subsystem_error", "renderer_error",
                "world_gpu_error", "effect_post_error", "exit_code"):
        require(type(terminal.get(key)) is int and terminal[key] == 0,
                f"{role} terminal missing/nonzero {key}")
    require(type(terminal.get("window_error")) is int and terminal["window_error"] in (0, 4),
            f"{role} terminal window_error must be OK or normal CLOSED")
    require(proof.address(terminal.get("frontier")) == "00000000", f"{role} terminal frontier")
    require(all(terminal.get(key) is False for key in
                ("hidden", "muted", "prefix_mode", "synthetic_input")),
            f"{role} must be ordinary visible, unmuted, nonsynthetic execution")
    require(type(terminal.get("scene_frames_presented")) is int and
            terminal["scene_frames_presented"] > 0, f"{role} needs real scene presents")
    rows = trace_rows(stderr)
    require(process.get("trace_rows") == len(rows) == terminal.get("ticks"),
            f"{role} trace/terminal tick count mismatch or missing trace_rows")
    require(rows[-1].get("scene_presents") == terminal["scene_frames_presented"],
            f"{role} terminal/trace presents mismatch")
    require(all(isinstance(row.get("input"), dict) and
                row["input"].get("synthetic") is False for row in rows),
            f"{role} trace contains missing/synthetic input")
    before = manifest(process.get("profile_before"), role + ".profile_before")
    after = manifest(process.get("profile_after"), role + ".profile_after")
    outcome = process.get("route_outcome")
    require(isinstance(outcome, dict), f"missing {role}.route_outcome")
    return dict(process=process, fact=fact, terminal=terminal,
                rows=rows, before=before, after=after, outcome=outcome, exe=exe)


def validate(write_path, read_path, profile, record, room):
    inputs = proof.Inputs()
    record = record.replace("\\", "/")
    match = re.fullmatch(r"(BASLUS-21503GODHD([0-9]{3}))/\1", record)
    require(match is not None and int(match[2]) < 20, "record must name one original slot0..19 record")
    require(type(room) is int and 0 <= room <= 0xFFFF, "room must be a uint16")
    slot = int(match[2])
    slot_bit = 1 << slot
    write = process_evidence(write_path.resolve(), inputs, "write")
    read = process_evidence(read_path.resolve(), inputs, "read")
    wp, rp = write["process"], read["process"]
    require(wp["pid"] != rp["pid"], "write/read require different PIDs")
    require(write["exe"] == read["exe"] and wp["exe_sha256"] == rp["exe_sha256"],
            "write/read executable path or SHA256 differs")
    profile = profile.absolute()
    for role, process in (("write", wp), ("read", rp)):
        expected = Path(process["resource_root"]).absolute() / "saves" / "slot0"
        require(profile == expected, f"{role} resource_root does not identify final profile")
    require(record in write["before"] and record in write["after"],
            "overwrite verification requires an existing specified record")
    changed = sorted(name for name in write["before"].keys() | write["after"].keys()
                     if write["before"].get(name) != write["after"].get(name))
    require(changed == [record], f"write must change only specified record: {changed}")
    require(read["before"] == write["after"], "read-before differs from write-after")
    require(read["before"] == read["after"], "read modified the card")
    require(disk_manifest(profile, inputs) == read["after"], "final disk profile SHA256 mismatch")
    saved = record_info((profile / record).read_bytes())
    require(saved["header_room"] == saved["target_room"] == room,
            "record header/target room differs from required room")
    alternate_records = []
    for name in sorted(read["after"]):
        other = re.fullmatch(r"(BASLUS-21503GODHD([0-9]{3}))/\1", name)
        if name == record or other is None or int(other[2]) >= 20:
            continue
        data = (profile / name).read_bytes()
        # The existing header scanner rejects a non-.1 version before selection.
        if len(data) >= 4 and struct.unpack_from("<I", data)[0] != 0x3DCCCCCD:
            continue
        try:
            info = record_info(data)
        except ValueError as error:
            raise proof.ProofError(f"cannot establish alternate slot loadability: {name}: {error}") from error
        alternate_records.append(dict(record=name, target_room=info["target_room"]))
        require(info["target_room"] != room,
                f"ambiguous reload: alternate record {name} targets the same room; "
                "present_mask cannot prove selected slot and no slot cursor evidence is available")
    outcome = write["outcome"]
    require(outcome.get("status") == "save-verified", "write outcome is not save-verified")
    require(outcome.get("record_before") == write["before"].get(record) and
            outcome.get("record_after") == write["after"].get(record), "write outcome record SHA mismatch")
    requested, verified, returned = (outcome.get(key) for key in
                                   ("save_requested_tick", "verified_tick", "map_return_tick"))
    require(all(type(tick) is int for tick in (requested, verified, returned)) and
            0 < requested < verified < returned <= len(write["rows"]),
            "missing/out-of-order write request/verification/map-return ticks")
    checked = write["rows"][verified - 1].get("card", {})
    require(checked.get("load_mode") == 0 and checked.get("phase") == 14 and
            checked.get("subphase") == 1 and
            type(checked.get("present_mask")) is int and checked["present_mask"] & slot_bit,
            "write verified_tick lacks actual card verification state for specified slot")
    returned_map = write["rows"][returned - 1].get("save_map", {})
    require(returned_map.get("active") == 1 and returned_map.get("phase") == 5,
            "write map_return_tick lacks returned save menu")
    require(read["outcome"].get("status") == "reload-room-observed" and
            read["outcome"].get("room") == room, "read outcome does not identify target room")
    target = [row for row in read["rows"] if row.get("room") == room and row.get("game_state") == 4]
    require(len(target) >= 2 and all(type(row.get("scene_presents")) is int for row in target) and
            target[-1]["scene_presents"] > target[0]["scene_presents"],
            "read needs increasing real presents in target game_state4")
    require(any(row.get("card", {}).get("load_mode") == 1 and
                row["card"].get("load_phase") == 5 and
                type(row["card"].get("present_mask")) is int and
                row["card"]["present_mask"] & slot_bit for row in target),
            "read target trace lacks completed actual card load for specified slot")
    require(read["terminal"].get("game_state") == 4 and
            read["terminal"].get("room") == f"{room:04X}" and target[-1] == read["rows"][-1],
            "read terminal/last trace not in target gameplay room")
    first_tick = read["outcome"].get("first_room_tick")
    closed_tick = read["outcome"].get("closed_tick")
    require(type(first_tick) is int and first_tick == target[0]["tick"] and
            type(closed_tick) is int and closed_tick == target[-1]["tick"],
            "read outcome first_room_tick/closed_tick differ from actual trace")
    requested_map = write["rows"][requested - 1].get("save_map", {})
    require(requested_map.get("active") == 1 and requested_map.get("phase") == 5 and
            requested_map.get("selected") == 0,
            "write save_requested_tick lacks actual selected Save option")
    inputs.recheck()
    return dict(status="passed", scope="ordinary existing-slot overwrite/normal quit/separate-process reload only",
                specified_slot=slot, alternate_records=alternate_records,
                exe_sha256=wp["exe_sha256"], write_pid=wp["pid"], read_pid=rp["pid"],
                profile=str(profile), changed_files=changed, record=saved,
                read_target_first_tick=target[0]["tick"], read_target_last_tick=target[-1]["tick"],
                read_target_presents=target[-1]["scene_presents"] - target[0]["scene_presents"],
                write_process=write["fact"], read_process=read["fact"],
                inputs_sha256={str(path): digest for path, digest in inputs.files.items()},
                limitations=["Trusted unsigned local receipts; PID reuse and wall-clock order cannot be independently excluded without timestamps.",
                             "No fresh-user progression, pixel screenshot or full-room playability claim."])


def main():
    if sys.argv[1:2] == ["check-record"]:
        parser = argparse.ArgumentParser(prog=Path(__file__).name + " check-record",
                                         description=check_input_record.__doc__)
        parser.add_argument("slot_file", type=Path)
        parser.add_argument("--room", type=lambda value: int(value, 0), required=True)
        parser.add_argument("--sha256", help="require the exact previously verified slot record")
        args = parser.parse_args(sys.argv[2:])
        try:
            print(json.dumps(check_input_record(args.slot_file, args.room, args.sha256)))
        except (ValueError, OSError) as error:
            print(json.dumps(dict(status="failed", error=str(error))), file=sys.stderr)
            return 1
        return 0
    parser = argparse.ArgumentParser(description=__doc__,
                                     epilog="Use check-record SLOT_FILE --room ROOM to verify a replay input before launch.")
    parser.add_argument("--write", type=Path, required=True, help="write process.json")
    parser.add_argument("--read", type=Path, required=True, help="restart/read process.json")
    parser.add_argument("--profile", type=Path, required=True, help="actual final saves/slot0 directory")
    parser.add_argument("--record", required=True, help="existing record to overwrite; relative original slot path (empty-slot first save is out of scope)")
    parser.add_argument("--room", type=lambda value: int(value, 0), required=True)
    parser.add_argument("--output", type=Path, help="write a fresh JSON proof; never overwrite")
    args = parser.parse_args()
    try:
        result = validate(args.write, args.read, args.profile, args.record, args.room)
        text = json.dumps(result, indent=2) + "\n"
        if args.output:
            with args.output.open("x", encoding="utf-8") as stream:
                stream.write(text)
        print(text, end="")
        return 0
    except (OSError, ValueError, KeyError, TypeError) as error:
        print(json.dumps(dict(status="failed", error=str(error))), file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
