"""Offline proof of an ordinary save, quit and separate-process reload.

The default verifies an existing-slot OVERWRITE. Use --new-slot for a first
save into an empty slot, including its two newly written icon files.
Other valid slots targeting the same room are rejected: present_mask proves
presence, not which record was selected; this receipt schema has no slot cursor.

The optional check-run subcommand reuses the same process evidence for a
single ordinary zero-argument run, including an initially empty profile.
No launch, build or disc reads. Receipts are trusted unsigned local evidence.
"""
import argparse
import hashlib
import importlib.util
import json
import math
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


def manifest(value, label, *, allow_empty=False):
    require(isinstance(value, dict) and (value or allow_empty), f"missing/nonempty {label}")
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


def combo_info(data):
    """Match the six starting technique sets written by 1FB980."""
    # Each set stores six IDs, six level bytes, two padding bytes and a limit.
    rows = [struct.unpack_from("<6I6B2xi", data, 0x20 + 0x1B0 + i * 0x24) for i in range(6)]
    skills = [row[:6] for row in rows]
    limits = [row[-1] for row in rows]
    leveled = any(any(row[6:12]) for row in rows)
    openings = ((0, 4, 10, 13, 0, 0), (0, 4, 13, 39, 0, 0))
    singles = [(skill, 0, 0, 0, 0, 0) for skill in (29, 37, 84, 85, 52)]
    kind = "custom"
    if not leveled:
        if limits == [4, 1, 1, 1, 1, 1] and skills[0] in openings and skills[1:] == singles:
            kind = "default"
        elif not any(limits) and not any(any(row) for row in skills):
            kind = "empty"
    return dict(limits=limits, kind=kind)


def require_combo_defaults(info):
    require(info["combos"]["kind"] == "default", "selected record does not have original default combos")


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
                source_room=struct.unpack_from("<H", data, 0x2E)[0], combos=combo_info(data))


def check_input_record(path, room, expected_sha256=None, *, require_default_combos=False):
    """Check a selected slot before spending time launching a recorded route."""
    with path.open("rb") as stream:
        data = stream.read(0xB401)
    info = record_info(data)
    if require_default_combos:
        require_combo_defaults(info)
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


def test_volume_evidence(path, process):
    """Only actual per-session GetMasterVolume readbacks prove test gain."""
    environment = process.get("environment_overrides", {})
    requested = environment.get("GODHAND_TEST_VOLUME_PERCENT") if isinstance(environment, dict) else None
    require(requested in (None, "10"), "unsupported test-volume environment value")
    records = []
    for number, line in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        if not line.startswith("NATIVE_TEST_SESSION_VOLUME "):
            continue
        try:
            row = json.loads(line.split(" ", 1)[1])
        except ValueError as error:
            raise proof.ProofError(f"invalid test-volume record at line {number}") from error
        require(isinstance(row, dict) and row.get("status") == "applied", "test session volume error/missing applied status")
        require(type(row.get("pid")) is int and row["pid"] == process["pid"] and
                type(row.get("requested_percent")) is int and row["requested_percent"] == 10 and
                row.get("backend") in ("xaudio2", "adx", "movie"), "test volume owner/request/backend mismatch")
        require(type(row.get("matched_sessions")) is int and row["matched_sessions"] > 0 and
                type(row.get("readback_count")) is int and row["readback_count"] == row["matched_sessions"] and
                type(row.get("muted_sessions")) is int and 0 <= row["muted_sessions"] <= row["matched_sessions"],
                "test volume lacks complete valid session readbacks")
        for key in ("session_gain", "min_session_gain", "max_session_gain"):
            value = row.get(key)
            require(type(value) in (int, float) and math.isfinite(value) and 0 <= value <= 1 and
                    abs(value - 0.1) <= 0.000001, "test volume actual gain is not10percent")
        require(row["min_session_gain"] <= row["session_gain"] <= row["max_session_gain"],
                "test volume readback range mismatch")
        records.append(row)
    # GetMute reflects Windows session state, independently of the program's
    # --muted flag. A preserved muted session still has a valid gain readback.
    unmuted = sum(row["readback_count"] - row["muted_sessions"] for row in records)
    muted = sum(row["muted_sessions"] for row in records)
    mute_state = "not-recorded" if not records else "mixed" if muted and unmuted else "all-muted" if muted else "unmuted"
    return dict(status="verified-readback" if records else "not-recorded",
                requested_environment_percent=10 if requested else None,
                session_mute_state=mute_state, unmuted_readback_observations=unmuted,
                mute_scope="Recorded session observations; initial and endpoint mute state are not inferred.",
                records=records)


def capture_terminal(path):
    require(path.read_bytes().endswith(b"\n"), "capture terminal stdout is truncated")
    text = path.read_text(encoding="utf-8-sig")
    startup = "GAME INITIALIZE START\nGAME START\n"
    prefix = []
    if text.startswith(startup):
        text = text[len(startup):]
        prefix = startup.splitlines()
    require(text.endswith("\n"), "capture terminal stdout is truncated")
    def unique(pairs):
        result = {}
        for key, value in pairs:
            require(key not in result, "duplicate terminal JSON field")
            result[key] = value
        return result
    try:
        terminal = json.loads(text, object_pairs_hook=unique)
    except ValueError as error:
        raise proof.ProofError("capture stdout requires only known startup lines and one terminal JSON") from error
    require(isinstance(terminal, dict), "capture terminal JSON must be an object")
    return terminal, prefix


def process_evidence(path, inputs, role, *, allow_empty_profile=False, capture_mode=False):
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
    terminal, startup_lines = capture_terminal(stdout) if capture_mode else (inputs.report(stdout)[0], [])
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
    observed = process.get("trace_rows")
    require(len(rows) == terminal.get("ticks") and type(observed) is int and
            ((0 < observed <= len(rows) <= observed + 1) if capture_mode else observed == len(rows)),
            f"{role} trace/terminal tick count mismatch or missing trace_rows")
    require(rows[-1].get("scene_presents") == terminal["scene_frames_presented"],
            f"{role} terminal/trace presents mismatch")
    require(all(isinstance(row.get("input"), dict) and
                row["input"].get("synthetic") is False for row in rows),
            f"{role} trace contains missing/synthetic input")
    volume = test_volume_evidence(stderr, process)
    before = manifest(process.get("profile_before"), role + ".profile_before", allow_empty=allow_empty_profile)
    after = manifest(process.get("profile_after"), role + ".profile_after", allow_empty=allow_empty_profile)
    outcome = process.get("route_outcome")
    require(isinstance(outcome, dict), f"missing {role}.route_outcome")
    return dict(process=process, fact=fact, terminal=terminal,
                rows=rows, before=before, after=after, outcome=outcome, exe=exe, volume=volume,
                stdout_startup_lines=startup_lines)


def check_created_slot(write, record, changed):
    directory = record.split("/")[0] + "/"
    require(not any(name.startswith(directory) for name in write["before"]),
            "new-slot verification requires an empty specified slot")
    expected = {record, directory + "icon.sys", directory + "godh0.ico"}
    require(set(changed) == expected and expected <= write["after"].keys(),
            "new-slot write must create only the specified record and both icons")


def check_slot_registered(rows, requested, verified, bit):
    for index in range(requested, verified):
        previous = rows[index - 1].get("card", {})
        current = rows[index].get("card", {})
        mask = previous.get("present_mask")
        if (previous.get("load_mode") == current.get("load_mode") == 0 and
                previous.get("phase") == current.get("phase") == 14 and
                previous.get("subphase") == 0 and current.get("subphase") == 1 and
                type(mask) is int and not (mask & bit) and
                type(current.get("present_mask")) is int and current["present_mask"] == (mask | bit)):
            return rows[index]["tick"]
    raise proof.ProofError("new-slot write lacks a verification transition setting the specified slot bit")


def validate(write_path, read_path, profile, record, room, *, new_slot=False, require_default_combos=False):
    inputs = proof.Inputs()
    record = record.replace("\\", "/")
    match = re.fullmatch(r"(BASLUS-21503GODHD([0-9]{3}))/\1", record)
    require(match is not None and int(match[2]) < 20, "record must name one original slot0..19 record")
    require(type(room) is int and 0 <= room <= 0xFFFF, "room must be a uint16")
    slot = int(match[2])
    slot_bit = 1 << slot
    write = process_evidence(write_path.resolve(), inputs, "write", allow_empty_profile=new_slot)
    read = process_evidence(read_path.resolve(), inputs, "read")
    wp, rp = write["process"], read["process"]
    require(wp["pid"] != rp["pid"], "write/read require different PIDs")
    require(write["exe"] == read["exe"] and wp["exe_sha256"] == rp["exe_sha256"],
            "write/read executable path or SHA256 differs")
    profile = profile.absolute()
    for role, process in (("write", wp), ("read", rp)):
        expected = Path(process["resource_root"]).absolute() / "saves" / "slot0"
        require(profile == expected, f"{role} resource_root does not identify final profile")
    changed = sorted(name for name in write["before"].keys() | write["after"].keys()
                     if write["before"].get(name) != write["after"].get(name))
    if new_slot:
        check_created_slot(write, record, changed)
    else:
        require(record in write["before"] and record in write["after"],
                "overwrite verification requires an existing specified record")
        require(changed == [record], f"write must change only specified record: {changed}")
    require(read["before"] == write["after"], "read-before differs from write-after")
    require(read["before"] == read["after"], "read modified the card")
    require(disk_manifest(profile, inputs) == read["after"], "final disk profile SHA256 mismatch")
    saved = record_info((profile / record).read_bytes())
    if require_default_combos:
        require_combo_defaults(saved)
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
    if new_slot:
        # Older ordinary drivers put the starting slot's hashes in record_before/after.
        # The disk-checked manifest identifies the newly created record.
        if "new_record" in outcome:
            require(Path(outcome["new_record"]) == profile / record, "write outcome names a different new slot")
    else:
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
    registered_tick = check_slot_registered(write["rows"], requested, verified, slot_bit) if new_slot else None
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
    # A stale load_phase5 in an already-running room is not a cold reload.
    # Require the observed title load itself, then its direct room handoff.
    read_rows = read["rows"]
    initial = read_rows[0]
    require(initial.get("room") == 0x20 and initial.get("game_state") == 0 and
            initial.get("title", {}).get("live") == 0 and
            initial.get("card", {}).get("load_mode") == 0 and
            initial.get("card", {}).get("load_phase") == 0,
            "read must begin at cold startup, not an existing gameplay/load-complete state")
    starts = [i for i, row in enumerate(read_rows) if row.get("card", {}).get("load_mode") == 1]
    require(starts, "read lacks a title load start")
    load_start = starts[0]
    require(any(row.get("room") == 0x20 and row.get("game_state") == 4 and
                row.get("title", {}).get("live") == 1 and
                row["title"].get("mode") == 3 and row["title"].get("phase") == 2
                for row in read_rows[:load_start]), "read lacks the actual title Load Game menu before loading")
    phases = []
    selected_tick = completed_tick = None
    for row in read_rows[load_start:]:
        card = row.get("card", {})
        phase = card.get("load_phase")
        require(card.get("load_mode") == 1 and type(phase) is int and 1 <= phase <= 5,
                "read title load was reset or has an invalid phase")
        if not phases or phases[-1] != phase:
            phases.append(phase)
        if phase >= 3:
            require(row.get("next_room") == room,
                    "read selected a different load destination before target-room entry")
            if selected_tick is None:
                selected_tick = row["tick"]
        if phase == 5 and completed_tick is None:
            completed_tick = row["tick"]
    require(phases == [1, 2, 3, 4, 5], "read lacks ordered title load phases1 through5")
    require(selected_tick is not None and completed_tick is not None,
            "read lacks actual selected/completed title load")
    first_room = next((i for i, row in enumerate(read_rows) if row.get("room") != 0x20), None)
    require(first_room is not None and read_rows[first_room].get("room") == room and
            selected_tick < completed_tick < read_rows[first_room]["tick"] and
            all(row.get("room") == 0x20 for row in read_rows[:first_room]) and
            all(row.get("room") == room for row in read_rows[first_room:]),
            "read must load directly from title into the target room without another room")
    require(all(row.get("title", {}).get("live") == 0 for row in read_rows[first_room:]),
            "read target room still owns a live title menu")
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
    operation = "new-slot creation" if new_slot else "existing-slot overwrite"
    return dict(status="passed", scope=f"ordinary {operation}/normal quit/separate-process reload only",
                operation=operation, slot_registered_tick=registered_tick, record_sha256=read["after"][record],
                specified_slot=slot, alternate_records=alternate_records,
                exe_sha256=wp["exe_sha256"], write_pid=wp["pid"], read_pid=rp["pid"],
                write_volume=write["volume"], read_volume=read["volume"],
                profile=str(profile), changed_files=changed, record=saved,
                read_target_first_tick=target[0]["tick"], read_target_last_tick=target[-1]["tick"],
                read_target_presents=target[-1]["scene_presents"] - target[0]["scene_presents"],
                write_process=write["fact"], read_process=read["fact"],
                inputs_sha256={str(path): digest for path, digest in inputs.files.items()},
                limitations=["Trusted unsigned local receipts; PID reuse and wall-clock order cannot be independently excluded without timestamps.",
                             "No fresh-user progression, pixel screenshot or full-room playability claim."])


def check_unchanged_directory(path, expected, existed, inputs, label, *, allow_created_empty=False):
    require(type(existed) is bool, f"missing {label} existence witness")
    try:
        metadata = regular(path)
    except FileNotFoundError:
        actual_exists, actual = False, {}
    else:
        require(stat.S_ISDIR(metadata.st_mode), f"{label} is not a directory")
        actual_exists, actual = True, disk_manifest(path, inputs)
    created_empty = allow_created_empty and not existed and actual_exists and not expected and not actual
    require((actual_exists == existed or created_empty) and actual == expected, f"{label} changed on disk")
    return dict(path=str(path), existed_before=existed, exists_now=actual_exists,
                created_empty_directory=created_empty, files=actual)


def check_owned_events(run, close_tick):
    process, rows = run["process"], run["rows"]
    require(type(close_tick) is int and close_tick > 0 and close_tick == rows[-1]["tick"],
            "planned close tick differs from actual terminal tick")
    require(type(process.get("hwnd")) is int and process["hwnd"] > 0 and
            process.get("visible") is True and type(process.get("child_token_is_elevated")) is int and
            process["child_token_is_elevated"] == 0, "missing visible non-elevated window witness")
    require(isinstance(process.get("desktop"), str) and process["desktop"], "missing desktop witness")
    checks, events = process.get("window_owner_checks"), process.get("events")
    require(isinstance(checks, list) and checks and isinstance(events, list) and events,
            "missing owned-window or posted-input evidence")
    posted, close = [], []
    by_tick = {row["tick"]: row for row in rows}
    for check in checks:
        require(isinstance(check, dict) and check.get("pid") == process["pid"] and
                type(check.get("pid")) is int and check.get("hwnd") == process["hwnd"] and
                type(check.get("hwnd")) is int and check.get("class") == "GodHandNativeWindowHost" and
                check.get("visible") is True and check.get("desktop") == process["desktop"],
                "window ownership witness mismatch")
        tick = check.get("trace_tick")
        if tick is None:
            require(check.get("reason") == "keyboard-post" and check.get("message") == 7 and
                    check.get("key") == 0 and check.get("phase") is None, "unanchored window event")
            continue
        require(type(tick) is int and tick in by_tick and check.get("phase") == by_tick[tick],
                "window event does not match its actual trace observation")
        if check.get("reason") == "route-close":
            close.append(tick)
        else:
            require(check.get("reason") == "keyboard-post" and check.get("message") in (256, 257) and
                    type(check.get("key")) is int and 1 <= check["key"] <= 254,
                    "unsupported window event")
            posted.append({key: check[key] for key in ("message", "key", "trace_tick")})
    require(close == [close_tick], "missing/duplicate planned owned-window close")
    actual, held, previous_tick = [], set(), 0
    for event in events:
        require(isinstance(event, dict) and type(event.get("trace_tick")) is int and
                previous_tick <= event["trace_tick"] < close_tick and event["trace_tick"] in by_tick and
                type(event.get("message")) is int and event["message"] in (256, 257) and
                type(event.get("key")) is int and 1 <= event["key"] <= 254,
                "invalid posted-input event")
        previous_tick = event["trace_tick"]
        if event["message"] == 256:
            held.add(event["key"])
        else:
            require(event["key"] in held, "key release has no recorded key press")
            held.remove(event["key"])
        actual.append({key: event[key] for key in ("message", "key", "trace_tick")})
    require(actual == posted, "posted keys lack matching owned-window observations")
    require(not held, "recorded keys remain held at close")
    return actual


def check_capture_tail(run, close_tick):
    if 'ordinary_window_lifecycle' in run['process']:
        spec = importlib.util.spec_from_file_location('ordinary_run_lifecycle', Path(__file__).with_name('ordinary_window_report.py'))
        lifecycle = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(lifecycle)
        witness = lifecycle.validate(run['process'], run['terminal'], run['rows'], Path(run['fact']['path']).parent)
        require(witness['close_observed_tick'] == close_tick, 'explicit lifecycle close tick differs')
        result = check_neutral_capture_tail(run, close_tick)
        result['ordinary_window_lifecycle'] = witness
        return result
    return check_neutral_capture_tail(run, close_tick)


def check_neutral_capture_tail(run, close_tick):
    """Check only observed neutral tail rows; lifecycle validation calls this directly."""
    process, rows = run['process'], run['rows']
    require(process['trace_rows'] == close_tick, "capture close tick differs from driver-observed last tick")
    tail = rows[close_tick:]
    for row in tail:
        pad = row['input']
        require(all(pad.get(key) == 0 for key in ('held', 'pressed', 'released')) and
                pad.get('axes') == [0, 0, 0, 0] and
                all(pad.get(key) == rows[close_tick-1]['input'].get(key)
                    for key in ('focused', 'connected', 'analog_valid')),
                "capture tail has new input or port-state changes")
    return dict(driver_observed_ticks=close_tick, terminal_ticks=len(rows), extra_ticks=len(tail),
                rows=tail, scope="actual neutral tail observations; no extra driver action or input-match claim")


def check_backbuffer_capture(run, directory, inputs):
    directory = directory.absolute()
    require(stat.S_ISDIR(regular(directory).st_mode), "capture path is not a regular directory")
    process = run['process']
    env = process['environment_overrides']
    require(isinstance(env.get('GODHAND_WINDOW_CAPTURE_DIR'), str) and
            Path(env['GODHAND_WINDOW_CAPTURE_DIR']).resolve() == directory.resolve(), "capture environment directory mismatch")
    request = directory / 'request.txt'
    regular(request); inputs.checked(request)
    data = request.read_bytes()
    match = re.fullmatch(rb'([0-9]+)\r?\n', data)
    require(match is not None and len(data) < 32 and 0 < int(match[1]) < 1 << 64, "invalid capture request token")
    token = int(match[1])
    metadata_path, raw = directory / f'backbuffer-{token}.json', directory / f'backbuffer-{token}.rgba'
    require({p.name for p in directory.iterdir()} == {request.name, metadata_path.name, raw.name},
            "capture directory has missing or unexpected files")
    regular(metadata_path); regular(raw)
    metadata, fact = inputs.report(metadata_path)
    require(metadata.get('status') == 'captured' and metadata.get('source') == 'swapchain-backbuffer-before-present' and
            type(metadata.get('token')) is int and metadata['token'] == token and metadata.get('format') == 'RGBA8' and
            type(metadata.get('present_serial')) is int and 0 < metadata['present_serial'] < 1 << 64,
            "invalid backbuffer provenance")
    width, height = metadata.get('width'), metadata.get('height')
    require(all(type(v) is int and 0 < v <= 4096 for v in (width, height)) and
            type(metadata.get('bytes')) is int and metadata['bytes'] == width*height*4 == raw.stat().st_size,
            "backbuffer original dimensions/byte size mismatch")
    capture = process.get('backbuffer_capture')
    require(isinstance(capture, dict) and capture.get('metadata') == metadata and
            isinstance(capture.get('path'), str) and Path(capture['path']).resolve() == raw.resolve() and
            isinstance(capture.get('rgba_sha256'), str), "process backbuffer receipt mismatch")
    digest = inputs.checked(raw, capture['rgba_sha256'])
    if 'capture_request_hex' in process:
        require(process['capture_request_hex'] == data.hex(), "capture request bytes differ from receipt")
    records, before, after, pending = [], None, None, False
    trace = Path(run['fact']['path']).parent / 'stderr.log'
    for line in trace.read_text(encoding='utf-8-sig').splitlines(keepends=True):
        if line.startswith('NATIVE_INPUT '):
            row = json.loads(line.split(' ', 1)[1])
            if pending:
                after, pending = row, False
            before = row
        elif line.startswith('NATIVE_WINDOW_CAPTURE'):
            require(line.startswith('NATIVE_WINDOW_CAPTURE ') and line.endswith('\n'),
                    'malformed/truncated capture trace')
            record = json.loads(line.split(' ', 1)[1])
            require(all(type(record.get(key)) is type(metadata[key]) and record[key] == metadata[key] for key in
                        ('status', 'source', 'token', 'present_serial', 'width', 'height')),
                    "capture trace does not match its backbuffer receipt")
            require(before is not None, "capture has no preceding actual input observation")
            records.append((record, before))
            pending = True
    require(len(records) == 1 and after is not None and after['tick'] == records[0][1]['tick'] + 1,
            "capture needs one successful record bracketed by actual consecutive observations")
    require(records[0][1]['tick'] >= process['trace_rows'], "capture occurred before the driver close observation")
    return dict(metadata=metadata, metadata_receipt=fact, rgba_sha256=digest,
                raw_path=str(raw), request_hex=data.hex(), observation_ticks=[records[0][1]['tick'], after['tick']],
                scope="actual backbuffer before Present; no desktop scanout or gameplay-outcome claim")


def validate_run(process_path, receipt_path, profile, close_tick, reference=None, preservation=None, reference_from_tick=1, require_unmuted_session=False, capture_dir=None):
    """Read-only, ordinary single-run proof; no gameplay or physical-HID inference."""
    inputs = proof.Inputs()
    run = process_evidence(process_path, inputs, "run", allow_empty_profile=True, capture_mode=capture_dir is not None)
    process, terminal = run["process"], run["terminal"]
    if require_unmuted_session:
        require(run["volume"]["unmuted_readback_observations"] > 0,
                "no actual unmuted session readback for separate sound acceptance")
    resource = Path(process["resource_root"]).resolve()
    require(Path(process.get("cwd", "")).resolve() == resource == run["exe"].parent and
            profile.absolute() == resource / "saves" / "slot0", "ordinary default resource/profile path mismatch")
    environment = process.get("environment_overrides")
    require(isinstance(environment, dict) and environment.get("GODHAND_TRACE_NATIVE_INPUT") == "1" and
            set(environment) <= ({"GODHAND_TRACE_NATIVE_INPUT", "GODHAND_TEST_VOLUME_PERCENT", "GODHAND_TRACE_NATIVE_ENEMIES"} |
                                 ({"GODHAND_WINDOW_CAPTURE_DIR"} if capture_dir is not None else set())) and
            environment.get("GODHAND_TEST_VOLUME_PERCENT") in (None, "10") and
            environment.get("GODHAND_TRACE_NATIVE_ENEMIES") in (None, "1"),
            "ordinary receipt has unknown/missing environment overrides")
    require(run["before"] == run["after"], "portable save profile changed during run")
    profile_fact = check_unchanged_directory(profile, run["after"],
        process.get("profile_existed_before"), inputs, "portable profile", allow_created_empty=True)
    for row in run["rows"]:
        observed = row["input"]
        require(all(type(observed.get(key)) is int and observed[key] in (0, 1)
                    for key in ("focused", "connected", "analog_valid")) and
                all(type(observed.get(key)) is int and 0 <= observed[key] <= 0xffffffff
                    for key in ("held", "pressed", "released")) and
                isinstance(observed.get("axes"), list) and len(observed["axes"]) == 4 and
                all(type(axis) is int and -32768 <= axis <= 32767 for axis in observed["axes"]),
                "missing/invalid actually received input fields")
    capture_tail = check_capture_tail(run, close_tick) if capture_dir is not None else None
    owned_run = dict(run, rows=run['rows'][:close_tick]) if capture_dir is not None else run
    events = check_owned_events(owned_run, close_tick)
    capture_run = run
    if capture_tail and 'ordinary_window_lifecycle' in capture_tail:
        # The existing capture guard needs the route decision boundary, while
        # actual owned-close checks above retain the later observed close tick.
        capture_run = dict(run, process=dict(process, trace_rows=capture_tail['ordinary_window_lifecycle']['route_tick']))
    capture = check_backbuffer_capture(capture_run, capture_dir, inputs) if capture_dir is not None else None
    receipt, receipt_fact = inputs.report(receipt_path)
    require(receipt.get("target") == "native" and receipt.get("returncode") == 0 and
            type(receipt.get("returncode")) is int and receipt.get("report_fresh") is True,
            "receipt is not a successful ordinary native build")
    report_path = receipt_path.parent / "build-report.json"
    require(isinstance(receipt.get("report_sha256"), str), "missing build-report SHA256")
    inputs.checked(report_path, receipt["report_sha256"])
    report, _ = inputs.report(report_path)
    require(report.get("target") == "native" and report.get("status") == "built" and
            report.get("executable_sha256") == receipt.get("executable_sha256") == process["exe_sha256"],
            "ordinary build/executable fingerprint mismatch")
    proof.steps(report, "ordinary native")
    for step in report["steps"]:
        command = step.get("command")
        require(isinstance(command, list) and command and all(isinstance(arg, str) for arg in command),
                "missing native build command")
        require(not any("GH_NATIVE_STARTUP_QA" in arg or "GH_STARTUP_CPU_QA" in arg for arg in command),
                "QA compile define in ordinary native build")
    archived = receipt.get("archived_executable")
    require(isinstance(archived, str) and archived, "missing archived ordinary executable")
    inputs.checked(Path(archived), process["exe_sha256"])
    reference_fact, input_comparison = None, None
    require(reference is not None or reference_from_tick == 1, "comparison start requires --reference")
    require(type(reference_from_tick) is int and 1 <= reference_from_tick <= close_tick,
            "invalid explicit input comparison start tick")
    if reference:
        baseline = process_evidence(reference, inputs, "reference", allow_empty_profile=True,
                                    capture_mode=capture_dir is not None)
        baseline_tail = check_capture_tail(baseline, close_tick) if capture_dir is not None else None
        baseline_owned = dict(baseline, rows=baseline['rows'][:close_tick]) if capture_dir is not None else baseline
        expected_events = check_owned_events(baseline_owned, close_tick)
        require(len(owned_run["rows"]) == len(baseline_owned["rows"]), "reference trace length differs")
        differences = [a["tick"] for a, b in zip(owned_run["rows"], baseline_owned["rows"]) if a["input"] != b["input"]]
        compare_events = [event for event in events if event["trace_tick"] >= reference_from_tick]
        expected_events = [event for event in expected_events if event["trace_tick"] >= reference_from_tick]
        require(compare_events == expected_events, "posted-key timeline differs from reference in comparison window")
        first_window_difference = next((tick for tick in differences if tick >= reference_from_tick), None)
        require(first_window_difference is None,
                f"actual received input differs from reference at tick {first_window_difference}")
        input_comparison = dict(first_tick=reference_from_tick, last_tick=close_tick,
                                compared_ticks=close_tick-reference_from_tick+1,
                                first_input_difference_anywhere=differences[0] if differences else None)
        if capture_dir is not None:
            input_comparison.update(scope="driver-observed prefix only; capture tails not input-matched",
                                    reference_tail=baseline_tail)
        reference_fact = baseline["fact"]
    protected = []
    if preservation:
        snapshot, _ = inputs.report(preservation)
        roots = snapshot.get("user_saves_before")
        require(isinstance(roots, dict) and roots, "missing protected user-save snapshot")
        for name, state in roots.items():
            require(isinstance(name, str) and Path(name).is_absolute() and isinstance(state, dict),
                    "invalid protected user-save root")
            expected = manifest(state.get("files"), "protected profile", allow_empty=True)
            protected.append(check_unchanged_directory(Path(name), expected, state.get("existed"), inputs, "protected user profile"))
    inputs.recheck()
    # Re-inventory directory membership as well as already hashed files.
    check_unchanged_directory(profile, run["after"], process["profile_existed_before"],
                              inputs, "portable profile", allow_created_empty=True)
    for state in protected:
        check_unchanged_directory(Path(state["path"]), state["files"], state["existed_before"],
                                  inputs, "protected user profile")
    inputs.recheck()
    return dict(status="passed", scope="ordinary zero-argument native process/owned keyboard/normal close/unchanged portable save contents",
                ticks=terminal["ticks"], scene_frames_presented=terminal["scene_frames_presented"],
                posted_events=len(events), exe_sha256=process["exe_sha256"], process=run["fact"], test_volume=run["volume"], unmuted_session_required=require_unmuted_session,
                build_receipt=receipt_fact, profile=profile_fact, reference=reference_fact, input_comparison=input_comparison,
                protected_user_profiles=protected,
                **(dict(backbuffer_capture=capture, capture_tail=capture_tail, stdout_startup_lines=run['stdout_startup_lines'])
                   if capture_dir is not None else {}),
                inputs_sha256={str(path): digest for path, digest in inputs.files.items()},
                limitations=[("Trusted unsigned local receipts; backbuffer proof is not desktop scanout or OS/HID proof."
                              if capture_dir is not None else
                              "Trusted unsigned local receipts; no independent OS/HID or screenshot proof."),
                             "No gameplay outcome inferred; received input comparison requires --reference.",
                             "Only explicitly supplied profiles checked; user-save protection requires --preservation.",
                             "Missing actual test-session readbacks are not-recorded, never inferred from environment."])


def check_run_main(argv):
    parser = argparse.ArgumentParser(description=validate_run.__doc__)
    parser.add_argument("--process", type=Path, required=True)
    parser.add_argument("--receipt", type=Path, required=True)
    parser.add_argument("--profile", type=Path, required=True)
    parser.add_argument("--expected-close-tick", type=int, required=True)
    parser.add_argument("--reference", type=Path, help="ordinary process.json; compare exact posted and received input ticks")
    parser.add_argument("--reference-from-tick", type=int, default=1, help="explicit inclusive comparison start; default1, no shift/alignment")
    parser.add_argument("--preservation", type=Path, help="existing preservation.json with user_saves_before roots/existed/files")
    parser.add_argument("--require-unmuted-session", action="store_true", help="separate sound acceptance needs an actual unmuted session readback")
    parser.add_argument("--capture-dir", type=Path, help="explicit actual backbuffer receipt directory; permits one recorded neutral close tail")
    parser.add_argument("--output", type=Path, help="fresh offline proof, never overwrite")
    args = parser.parse_args(argv)
    try:
        result = validate_run(args.process, args.receipt, args.profile, args.expected_close_tick,
                              args.reference, args.preservation, args.reference_from_tick, args.require_unmuted_session, args.capture_dir)
        text = json.dumps(result, indent=2) + "\n"
        if args.output:
            with args.output.open("x", encoding="utf-8") as stream:
                stream.write(text)
        print(text, end="")
        return 0
    except (OSError, ValueError, KeyError, TypeError) as error:
        print(json.dumps(dict(status="failed", error=str(error))), file=sys.stderr)
        return 1


def main():
    if sys.argv[1:2] == ["check-run"]:
        return check_run_main(sys.argv[2:])
    if sys.argv[1:2] == ["check-record"]:
        parser = argparse.ArgumentParser(prog=Path(__file__).name + " check-record",
                                         description=check_input_record.__doc__)
        parser.add_argument("slot_file", type=Path)
        parser.add_argument("--room", type=lambda value: int(value, 0), required=True)
        parser.add_argument("--sha256", help="require the exact previously verified slot record")
        parser.add_argument("--require-default-combos", action="store_true", help="require either original New Game combo layout")
        args = parser.parse_args(sys.argv[2:])
        try:
            print(json.dumps(check_input_record(args.slot_file, args.room, args.sha256, require_default_combos=args.require_default_combos)))
        except (ValueError, OSError) as error:
            print(json.dumps(dict(status="failed", error=str(error))), file=sys.stderr)
            return 1
        return 0
    parser = argparse.ArgumentParser(description=__doc__,
                                     epilog="Use check-record SLOT_FILE --room ROOM to verify a replay input before launch.")
    parser.add_argument("--write", type=Path, required=True, help="write process.json")
    parser.add_argument("--read", type=Path, required=True, help="restart/read process.json")
    parser.add_argument("--profile", type=Path, required=True, help="actual final saves/slot0 directory")
    parser.add_argument("--record", required=True, help="relative original slot record path")
    parser.add_argument("--new-slot", action="store_true", help="verify creation in an empty slot")
    parser.add_argument("--require-default-combos", action="store_true", help="require original default combos in the selected actual saved record")
    parser.add_argument("--room", type=lambda value: int(value, 0), required=True)
    parser.add_argument("--output", type=Path, help="write a fresh JSON proof; never overwrite")
    args = parser.parse_args()
    try:
        result = validate(args.write, args.read, args.profile, args.record, args.room, new_slot=args.new_slot, require_default_combos=args.require_default_combos)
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
