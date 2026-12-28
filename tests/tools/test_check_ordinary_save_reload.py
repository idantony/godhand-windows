import copy
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
SPEC = importlib.util.spec_from_file_location("ordinary_save_reload", TOOLS / "check-ordinary-save-reload.py")
CHECK = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CHECK)
SLOT = "BASLUS-21503GODHD000"
RECORD = f"{SLOT}/{SLOT}"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def seal_record(data):
    checksum = 0x9BE6FA3B72AFDA1D
    for offset in range(0, 0xB108, 8):
        checksum ^= struct.unpack_from("<Q", data, offset)[0]
    struct.pack_into("<Q", data, 0xB110, checksum)
    return bytes(data)


def save_record(room=0x104, *, clock=bytes(8), combo_layout=None):
    data = bytearray(0xB400)
    struct.pack_into("<I", data, 0, 0x3DCCCCCD)
    struct.pack_into("<H", data, 0xC, room)
    struct.pack_into("<HH", data, 0x2C, room, 0x101)
    data[0x12:0x1A] = clock
    if combo_layout is not None:
        if combo_layout not in ("normal", "alternate"):
            raise ValueError("unknown test combo layout")
        for index, skill in enumerate((0, 29, 37, 84, 85, 52)):
            struct.pack_into("<I", data, 0x20 + 0x1B0 + index * 0x24, skill)
            struct.pack_into("<i", data, 0x20 + 0x1D0 + index * 0x24, 1 if index else 4)
        struct.pack_into(
            "<4I", data, 0x20 + 0x1B0, *((0, 4, 10, 13) if combo_layout == "normal" else (0, 4, 13, 39))
        )
    return seal_record(data)


class DefaultComboTests(unittest.TestCase):
    def test_untouched_padding_is_not_a_skill_level(self):
        data = bytearray(save_record(combo_layout="normal"))
        data[0x20 + 0x1B0 + 30 : 0x20 + 0x1B0 + 32] = b"ab"
        self.assertEqual(CHECK.record_info(seal_record(data))["combos"]["kind"], "default")

    def test_layouts_empty_custom_and_checksum_are_read_only(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "record"
            for layout in ("normal", "alternate"):
                data = save_record(combo_layout=layout)
                path.write_bytes(data)
                info = CHECK.check_input_record(path, 0x104, require_default_combos=True)
                self.assertEqual(info["combos"], dict(limits=[4, 1, 1, 1, 1, 1], kind="default"))
                self.assertEqual(path.read_bytes(), data)
            path.write_bytes(save_record())
            self.assertEqual(CHECK.check_input_record(path, 0x104)["combos"]["kind"], "empty")
            with self.assertRaisesRegex(ValueError, "default combos"):
                CHECK.check_input_record(path, 0x104, require_default_combos=True)
            for offset in (0x20 + 0x1B4, 0x20 + 0x1B0 + 5 * 0x24 + 20, 0x20 + 0x1B0 + 24, 0x20 + 0x1D0):
                data = bytearray(save_record(combo_layout="normal"))
                struct.pack_into("<I", data, offset, 999)
                payload = seal_record(data)
                path.write_bytes(payload)
                self.assertEqual(CHECK.check_input_record(path, 0x104)["combos"]["kind"], "custom")
                with self.assertRaisesRegex(ValueError, "default combos"):
                    CHECK.check_input_record(path, 0x104, require_default_combos=True)
                self.assertEqual(path.read_bytes(), payload)
            data = bytearray(save_record(combo_layout="normal"))
            data[0x20 + 0x1B4] ^= 1
            path.write_bytes(data)
            with self.assertRaisesRegex(ValueError, "checksum mismatch"):
                CHECK.check_input_record(path, 0x104, require_default_combos=True)

    def test_cli_flag_checks_defaults_and_keeps_summary_compact(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "record"
            path.write_bytes(save_record(combo_layout="alternate"))
            command = [
                sys.executable,
                "-B",
                str(TOOLS / "check-ordinary-save-reload.py"),
                "check-record",
                str(path),
                "--room",
                "0x104",
                "--require-default-combos",
            ]
            result = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(
                json.loads(result.stdout)["combos"], dict(limits=[4, 1, 1, 1, 1, 1], kind="default")
            )
            path.write_bytes(save_record())
            self.assertEqual(subprocess.run(command, capture_output=True).returncode, 1)


class InputSaveRecordTests(unittest.TestCase):
    def test_room_and_digest_before_launch(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "record"
            payload = save_record(0x102)
            path.write_bytes(payload)
            result = CHECK.check_input_record(path, 0x102, digest(payload).upper())
            self.assertEqual(result["source_room"], 0x101)
            self.assertEqual(result["sha256"], digest(payload))
            with self.assertRaisesRegex(ValueError, "save target is 0x102, expected 0x104"):
                CHECK.check_input_record(path, 0x104)
            with self.assertRaisesRegex(ValueError, "SHA-256 mismatch"):
                CHECK.check_input_record(path, 0x102, "0" * 64)
            path.write_bytes(payload + b"x")
            with self.assertRaisesRegex(ValueError, "record size"):
                CHECK.check_input_record(path, 0x102)


class OrdinarySaveReloadTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="save-reload-")
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name) / "便携卡"
        self.root.mkdir()
        self.exe = self.root / "game.exe"
        self.exe.write_bytes(b"test executable fingerprint only")
        self.profile = self.root / "saves/slot0"
        (self.profile / SLOT).mkdir(parents=True)
        self.record = self.profile / RECORD
        self.record.write_bytes(save_record())
        (self.profile / SLOT / "icon.sys").write_bytes(b"unchanged icon")
        after = {RECORD: digest(self.record.read_bytes()), f"{SLOT}/icon.sys": digest(b"unchanged icon")}
        before = dict(after, **{RECORD: digest(b"previous record")})
        self.processes = {}
        self.rows = {}
        self.terminals = {}
        for role, pid in (("write", 10), ("read", 20)):
            folder = self.root / role
            folder.mkdir()
            self.rows[role] = [dict(tick=tick, room=0x104 if role == "read" and tick >= 2 else 0x101,
                                    game_state=4, frontier="00000000", scene_presents=tick,
                                    input=dict(synthetic=False), card={}, save_map={})
                               for tick in range(1, 5)]
            self.terminals[role] = dict(host_phase=0, host_error=0, subsystem_error=0,
                                       renderer_error=0, world_gpu_error=0, effect_post_error=0,
                                       window_error=4, exit_code=0, frontier="00000000", hidden=False,
                                       muted=False, prefix_mode=False, synthetic_input=False,
                                       scene_frames_presented=4, ticks=4, game_state=4,
                                       room="0104" if role == "read" else "0101")
            outcome = (dict(status="save-verified", record_before=before[RECORD],
                            record_after=after[RECORD], save_requested_tick=1, verified_tick=2,
                            map_return_tick=4) if role == "write" else
                       dict(status="reload-room-observed", room=0x104, first_room_tick=2, closed_tick=4))
            self.processes[role] = dict(argv=[str(self.exe)], pid=pid, returncode=0,
                                       normal_close_posted=True, resource_root=str(self.root),
                                       exe_sha256=digest(self.exe.read_bytes()), trace_rows=4,
                                       profile_before=copy.deepcopy(before if role == "write" else after),
                                       profile_after=copy.deepcopy(after), route_outcome=outcome)
        if getattr(self, "cold_reload_fixture", True):
            self.rows["read"] = []
            # Complete startup/title/load handoff; UI snapshots are after each update.
            for tick in range(1, 11):
                phase = min(max(tick - 2, 0), 5)
                room = 0x20 if tick <= 8 else 0x104
                title_live = int(2 <= tick <= 6)
                self.rows["read"].append(dict(tick=tick, room=room,
                    next_room=0x104 if phase >= 3 else 0,
                    game_state=0 if tick == 1 else 3 if tick == 9 else 4,
                    frontier="00000000", scene_presents=tick, input=dict(synthetic=False),
                    title=dict(live=title_live, mode=3 if title_live else 0, phase=2 if title_live else 0),
                    card=dict(load_mode=int(phase > 0), load_phase=phase, present_mask=1), save_map={}))
            # Two gameplay observations after the room's initialization.
            self.rows["read"][8]["game_state"] = 4
            self.terminals["read"].update(ticks=10, scene_frames_presented=10)
            self.processes["read"].update(trace_rows=10)
            self.processes["read"]["route_outcome"].update(first_room_tick=9, closed_tick=10)
        else:
            for row in self.rows["read"]:
                row["card"] = dict(load_mode=1, load_phase=5, present_mask=1)
        self.rows["write"][0]["save_map"] = dict(active=1, phase=5, selected=0)
        self.rows["write"][1]["card"] = dict(load_mode=0, phase=14, subphase=1, present_mask=1)
        self.rows["write"][3]["save_map"] = dict(active=1, phase=5, selected=0)
        self.sync("write")
        self.sync("read")

    def sync(self, role):
        folder = self.root / role
        stdout = (json.dumps(self.terminals[role]) + "\n").encode()
        stderr = "".join("NATIVE_INPUT " + json.dumps(row) + "\n" for row in self.rows[role]).encode()
        (folder / "stdout.log").write_bytes(stdout)
        (folder / "stderr.log").write_bytes(stderr)
        process = self.processes[role]
        process.update({"stdout.log_sha256": digest(stdout), "stderr.log_sha256": digest(stderr)})
        (folder / "process.json").write_text(json.dumps(process), encoding="utf-8")

    def validate(self, **kwargs):
        return CHECK.validate(self.root / "write/process.json", self.root / "read/process.json",
                              self.profile, RECORD, 0x104, **kwargs)

    def test_default_requirement_checks_actual_selected_record(self):
        self.add_alternate_slot(0x102, combo_layout="normal")
        self.assertEqual(self.validate()["record"]["combos"]["kind"],"empty")
        with self.assertRaisesRegex(ValueError,"default combos"):
            self.validate(require_default_combos=True)
        for layout in ("normal","alternate"):
            self.replace_record(save_record(combo_layout=layout))
            self.assertEqual(self.validate(require_default_combos=True)["record"]["combos"]["kind"],"default")

    def replace_record(self, data):
        self.record.write_bytes(data)
        after = digest(data)
        self.processes["write"]["profile_after"][RECORD] = after
        self.processes["write"]["route_outcome"]["record_after"] = after
        for name in ("profile_before", "profile_after"):
            self.processes["read"][name][RECORD] = after
        self.sync("write")
        self.sync("read")

    def test_valid_unicode_profile_normal_closed_window_and_real_presents(self):
        result = self.validate()
        self.assertEqual(result["status"], "passed")
        self.assertEqual(result["read_target_presents"], 1)
        self.assertEqual(result["write_volume"]["status"], "not-recorded")
        self.assertEqual(result["read_volume"]["status"], "not-recorded")
        self.assertEqual(result["record"]["target_room"], 0x104)

    def test_requires_restart_and_no_application_arguments(self):
        for changes, message in (({"pid": 10}, "different PIDs"),
                                 ({"argv": [str(self.exe), "--qa-load"]}, "no arguments"),
                                 ({"normal_close_posted": False}, "normal close"),
                                 ({"watchdog_close": True}, "watchdog"),
                                 ({"returncode": 4}, "exit0")):
            original = copy.deepcopy(self.processes["read"])
            with self.subTest(changes=changes):
                self.processes["read"].update(changes)
                self.sync("read")
                with self.assertRaisesRegex(ValueError, message):
                    self.validate()
            self.processes["read"] = original

    def test_log_and_executable_disk_tampering_are_rejected(self):
        (self.root / "read/stderr.log").write_text("tampered")
        with self.assertRaisesRegex(ValueError, "SHA256 mismatch"):
            self.validate()
        self.sync("read")
        self.exe.write_bytes(b"replaced executable")
        with self.assertRaisesRegex(ValueError, "SHA256 mismatch"):
            self.validate()

    def test_missing_fingerprint_is_not_silently_reconstructed(self):
        del self.processes["write"]["stderr.log_sha256"]
        self.sync("write")
        path = self.root / "write/process.json"
        process = json.loads(path.read_text())
        del process["stderr.log_sha256"]
        path.write_text(json.dumps(process))
        with self.assertRaisesRegex(ValueError, "missing write.stderr.log_sha256"):
            self.validate()

    def test_only_specified_record_may_change(self):
        self.processes["write"]["profile_after"][f"{SLOT}/icon.sys"] = digest(b"changed")
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "only specified record"):
            self.validate()

    def test_read_must_preserve_card_and_match_write_after(self):
        self.processes["read"]["profile_after"][RECORD] = digest(b"changed on read")
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "read modified"):
            self.validate()
        self.processes["read"]["profile_before"][RECORD] = digest(b"other card")
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "read-before"):
            self.validate()

    def test_final_card_disk_files_are_checked(self):
        (self.profile / SLOT / "extra.bin").write_bytes(b"unexpected")
        with self.assertRaisesRegex(ValueError, "final disk profile"):
            self.validate()

    def test_original_record_size_version_checksum_and_target_room(self):
        for data, message in ((b"short", "record size"),
                              (bytes(0xB400), "record version"),
                              (save_record()[:100] + b"X" + save_record()[101:], "checksum"),
                              (save_record(0x102), "target room")):
            with self.subTest(message=message):
                self.replace_record(data)
                with self.assertRaisesRegex(ValueError, message):
                    self.validate()

    def test_real_card_verification_and_selected_save_are_required(self):
        self.rows["write"][1]["card"]["phase"] = 8
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "card verification"):
            self.validate()
        self.rows["write"][1]["card"]["phase"] = 14
        self.rows["write"][0]["save_map"]["selected"] = 1
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "selected Save"):
            self.validate()

    def test_target_room_requires_present_progress_not_just_terminal_claim(self):
        for row in self.rows["read"]:
            row["scene_presents"] = self.terminals["read"]["scene_frames_presented"]
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "increasing real presents"):
            self.validate()

    def test_reaching_room_without_actual_card_load_is_not_a_reload(self):
        for row in self.rows["read"]:
            row["card"]["load_mode"] = 0
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "completed actual card load"):
            self.validate()

    def test_missing_or_faulting_native_evidence_is_rejected(self):
        self.terminals["read"]["effect_post_error"] = 1
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "effect_post_error"):
            self.validate()
        self.terminals["read"]["effect_post_error"] = 0
        self.rows["read"][2]["frontier"] = "002CE588"
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "trace has a frontier"):
            self.validate()

    def test_presence_of_other_slot_does_not_prove_specified_slot(self):
        for role in ("write", "read"):
            with self.subTest(role=role):
                rows = copy.deepcopy(self.rows[role])
                for row in self.rows[role]:
                    if row.get("card"):
                        row["card"]["present_mask"] = 2
                self.sync(role)
                with self.assertRaisesRegex(ValueError, "specified slot"):
                    self.validate()
                self.rows[role] = rows
                self.sync(role)

    def add_alternate_slot(self, room, *, combo_layout=None):
        name = "BASLUS-21503GODHD001"
        key = f"{name}/{name}"
        folder = self.profile / name
        folder.mkdir()
        data = save_record(room, combo_layout=combo_layout)
        (folder / name).write_bytes(data)
        for role in ("write", "read"):
            for manifest in ("profile_before", "profile_after"):
                self.processes[role][manifest][key] = digest(data)
            for row in self.rows[role]:
                if row.get("card"):
                    row["card"]["present_mask"] |= 2
            self.sync(role)

    def test_same_target_in_other_valid_slot_is_ambiguous_without_cursor(self):
        self.add_alternate_slot(0x104)
        with self.assertRaisesRegex(ValueError, "ambiguous reload.*same room"):
            self.validate()

    def test_other_slot_with_distinct_target_does_not_make_reload_ambiguous(self):
        self.add_alternate_slot(0x102)
        result = self.validate()
        self.assertEqual(result["specified_slot"], 0)
        self.assertEqual(result["alternate_records"][0]["target_room"], 0x102)

    def test_existing_gameplay_with_stale_load_complete_is_not_cold_start(self):
        for row in self.rows["read"]:
            row.update(room=0x104, next_room=0x104, game_state=4, title=dict(live=0))
            row["card"] = dict(load_mode=1, load_phase=5, present_mask=1)
        self.processes["read"]["route_outcome"]["first_room_tick"] = 1
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "cold startup"):
            self.validate()

    def test_cold_load_requires_title_menu_and_ordered_load_phases(self):
        original = copy.deepcopy(self.rows["read"])
        self.rows["read"][1]["title"]["live"] = 0
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "actual title Load Game menu"):
            self.validate()
        self.rows["read"] = original
        self.rows["read"][5]["card"]["load_phase"] = 3
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "ordered title load phases"):
            self.validate()

    def test_wrong_selected_destination_cannot_be_hidden_by_later_target_room(self):
        self.rows["read"][4]["next_room"] = 0x102
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "different load destination"):
            self.validate()

    def test_loading_another_room_then_visiting_target_is_not_a_reload(self):
        self.rows["read"][7].update(room=0x102, game_state=3)
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "directly from title"):
            self.validate()

    def test_title_load_reset_or_live_title_in_target_is_rejected(self):
        original = copy.deepcopy(self.rows["read"])
        self.rows["read"][7]["card"]["load_mode"] = 0
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "load was reset"):
            self.validate()
        self.rows["read"] = original
        self.rows["read"][8]["title"]["live"] = 1
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "still owns a live title"):
            self.validate()

    def test_empty_slot_first_save_is_outside_overwrite_contract(self):
        del self.processes["write"]["profile_before"][RECORD]
        self.processes["write"]["route_outcome"]["record_before"] = None
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "requires an existing specified record"):
            self.validate()

    def prepare_created_slot(self):
        icon = self.profile / SLOT / "godh0.ico"
        icon.write_bytes(b"model icon")
        write, read = self.processes["write"], self.processes["read"]
        write["profile_before"] = {}
        write["profile_after"][f"{SLOT}/godh0.ico"] = digest(icon.read_bytes())
        write["route_outcome"].update(new_record=str(self.record), verified_tick=3)
        read["profile_before"] = dict(write["profile_after"])
        read["profile_after"] = dict(write["profile_after"])
        self.rows["write"][2]["card"] = dict(self.rows["write"][1]["card"])
        self.rows["write"][1]["card"].update(subphase=0, present_mask=0)
        self.sync("write")
        self.sync("read")

    def validate_created_slot(self):
        return CHECK.validate(self.root / "write/process.json", self.root / "read/process.json",
                              self.profile, RECORD, 0x104, new_slot=True)

    def test_new_slot_on_empty_card_requires_actual_registration_and_three_files(self):
        self.prepare_created_slot()
        result = self.validate_created_slot()
        self.assertEqual(result["slot_registered_tick"], 3)
        self.assertEqual(result["record_sha256"], digest(self.record.read_bytes()))
        self.assertEqual(len(result["changed_files"]), 3)
        self.rows["write"][1]["card"]["present_mask"] = 1
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "transition setting"):
            self.validate_created_slot()

    def test_new_slot_rejects_existing_record_and_missing_icon(self):
        self.prepare_created_slot()
        write = self.processes["write"]
        write["profile_before"][RECORD] = write["profile_after"][RECORD]
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "empty specified slot"):
            self.validate_created_slot()
        write["profile_before"] = {}
        del write["profile_after"][f"{SLOT}/icon.sys"]
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "both icons"):
            self.validate_created_slot()

    def test_new_slot_rejects_changes_to_another_slot(self):
        self.prepare_created_slot()
        self.processes["write"]["profile_before"]["other/data"] = digest(b"other record")
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "create only"):
            self.validate_created_slot()

    def test_cli_writes_fresh_proof_and_refuses_overwrite(self):
        help_run = subprocess.run([sys.executable, "-B", str(TOOLS / "check-ordinary-save-reload.py"),
                                   "--help"], capture_output=True, text=True)
        self.assertEqual(help_run.returncode, 0)
        self.assertIn("OVERWRITE", help_run.stdout)
        self.assertIn("empty slot", help_run.stdout)
        output = self.root / "proof.json"
        command = [sys.executable, "-B", str(TOOLS / "check-ordinary-save-reload.py"),
                   "--write", str(self.root / "write/process.json"),
                   "--read", str(self.root / "read/process.json"), "--profile", str(self.profile),
                   "--record", RECORD, "--room", "0x104", "--output", str(output)]
        first = subprocess.run(command, capture_output=True, text=True)
        self.assertEqual(first.returncode, 0, first.stderr)
        self.assertEqual(json.loads(output.read_text())["status"], "passed")
        second = subprocess.run(command, capture_output=True, text=True)
        self.assertEqual(second.returncode, 1)


class OrdinarySingleRunTests(unittest.TestCase):
    def sync(self, role):
        OrdinarySaveReloadTests.sync(self, role)
        records = getattr(self, "volume_records", [])
        if records and role == "read":
            path = self.root / role / "stderr.log"
            data = path.read_bytes() + "".join("NATIVE_TEST_SESSION_VOLUME " + json.dumps(row) + "\n"
                                              for row in records).encode()
            path.write_bytes(data)
            self.processes[role]["stderr.log_sha256"] = digest(data)
            (self.root / role / "process.json").write_text(json.dumps(self.processes[role]))

    def setUp(self):
        self.cold_reload_fixture = False  # check-run has no paired reload-route claim.
        OrdinarySaveReloadTests.setUp(self)
        self.process = self.processes["read"]
        self.process.update(cwd=str(self.root), profile_existed_before=True, hwnd=50,
                            visible=True, child_token_is_elevated=0, desktop="test-desktop",
                            environment_overrides={"GODHAND_TRACE_NATIVE_INPUT": "1"})
        for row in self.rows["read"]:
            row["input"].update(focused=1, connected=1, analog_valid=1,
                                held=0, pressed=0, released=0, axes=[0, 0, 0, 0])
        self.process["events"] = [dict(message=256, key=87, trace_tick=1),
                                  dict(message=257, key=87, trace_tick=2)]
        checks = []
        for event in self.process["events"]:
            checks.append(dict(reason="keyboard-post", pid=20, hwnd=50,
                               **{"class": "GodHandNativeWindowHost"}, visible=True,
                               desktop="test-desktop", phase=self.rows["read"][event["trace_tick"]-1], **event))
        checks.append(dict(reason="route-close", pid=20, hwnd=50,
                           **{"class": "GodHandNativeWindowHost"}, visible=True,
                           desktop="test-desktop", trace_tick=4, phase=self.rows["read"][-1]))
        self.process["window_owner_checks"] = checks
        self.build = self.root / "build"
        self.build.mkdir()
        self.report = dict(target="native", status="built", executable_sha256=digest(self.exe.read_bytes()),
                           steps=[dict(name="compile-cxx-main", returncode=0, command=["compiler", "main.cpp"])])
        self.receipt = dict(target="native", returncode=0, report_fresh=True,
                            executable_sha256=self.report["executable_sha256"], archived_executable=str(self.exe))
        self.sync_build()
        self.sync("read")

    def sync_build(self):
        path = self.build / "build-report.json"
        path.write_text(json.dumps(self.report))
        self.receipt["report_sha256"] = digest(path.read_bytes())
        (self.build / "receipt.json").write_text(json.dumps(self.receipt))

    def validate(self, **kwargs):
        return CHECK.validate_run(self.root / "read/process.json", self.build / "receipt.json",
                                  self.profile, 4, **kwargs)

    def test_normal_run_reuses_process_checks_with_existing_profile(self):
        result = self.validate()
        self.assertEqual(result["ticks"], 4)
        self.assertEqual(result["posted_events"], 2)
        self.assertFalse(result["profile"]["created_empty_directory"])

    def test_absent_empty_profile_and_created_empty_directory_are_distinguished(self):
        self.record.unlink()
        (self.profile / SLOT / "icon.sys").unlink()
        (self.profile / SLOT).rmdir()
        self.process.update(profile_before={}, profile_after={}, profile_existed_before=False)
        self.sync("read")
        self.assertTrue(self.validate()["profile"]["created_empty_directory"])
        self.profile.rmdir()
        self.assertFalse(self.validate()["profile"]["exists_now"])

    def test_rejects_unplanned_close_wrong_owner_and_unmatched_post(self):
        original = copy.deepcopy(self.process)
        for mutate, reason in (
            (lambda p: p["window_owner_checks"][-1].update(trace_tick=3, phase=self.rows["read"][2]), "planned owned-window close"),
            (lambda p: p["window_owner_checks"][0].update(pid=999), "ownership"),
            (lambda p: p["events"][0].update(key=68), "key release|posted keys"),
            (lambda p: p["events"].pop(), "posted keys|remain held"),
            (lambda p: p.update(environment_overrides={"GODHAND_QA": "1"}), "environment"),
            (lambda p: p.update(cwd=str(self.build)), "resource/profile"),
        ):
            with self.subTest(reason=reason):
                self.process.clear();self.process.update(copy.deepcopy(original))
                mutate(self.process);self.sync("read")
                with self.assertRaisesRegex(ValueError, reason):
                    self.validate()
        self.process.clear();self.process.update(original)

    def test_build_must_be_native_nonqa_and_hash_bound(self):
        self.report["steps"][0]["command"].append("-DGH_NATIVE_STARTUP_QA")
        self.sync_build()
        with self.assertRaisesRegex(ValueError, "QA compile"):
            self.validate()
        self.report["steps"][0]["command"].pop()
        self.sync_build()
        self.receipt.pop("report_sha256")
        (self.build / "receipt.json").write_text(json.dumps(self.receipt))
        with self.assertRaisesRegex(ValueError, "build-report SHA256"):
            self.validate()

    def test_actual_received_input_and_recorded_timeline_reference(self):
        reference = self.root / "reference"
        reference.mkdir()
        for name in ("stdout.log", "stderr.log", "process.json"):
            (reference / name).write_bytes((self.root / "read" / name).read_bytes())
        self.assertIsNotNone(self.validate(reference=reference / "process.json")["reference"])
        self.rows["read"][1]["input"]["axes"][0] = 123
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "received input"):
            self.validate(reference=reference / "process.json")
        result = self.validate(reference=reference / "process.json", reference_from_tick=3)
        self.assertEqual(result["input_comparison"]["first_input_difference_anywhere"], 2)
        self.assertEqual(result["input_comparison"]["compared_ticks"], 2)

    def test_profile_disk_change_and_protected_save_change_fail(self):
        self.record.write_bytes(b"changed")
        with self.assertRaisesRegex(ValueError, "profile changed on disk"):
            self.validate()
        self.record.write_bytes(save_record())
        protected = self.root / "user-saves"
        protected.mkdir()
        saved = protected / "record"
        saved.write_bytes(b"keep")
        snapshot = self.root / "preservation.json"
        snapshot.write_text(json.dumps(dict(user_saves_before={str(protected):
            dict(existed=True, files={"record": digest(b"keep")})})))
        self.assertEqual(len(self.validate(preservation=snapshot)["protected_user_profiles"]), 1)
        saved.write_bytes(b"changed")
        with self.assertRaisesRegex(ValueError, "protected user profile changed"):
            self.validate(preservation=snapshot)

    def test_read_only_enemy_observer_is_explicit_and_does_not_relax_other_checks(self):
        self.process["environment_overrides"]["GODHAND_TRACE_NATIVE_ENEMIES"] = "1"
        self.sync("read")
        self.validate()
        self.process["environment_overrides"]["GODHAND_TRACE_NATIVE_ENEMIES"] = "yes"
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "environment"):
            self.validate()

    def test_test_volume_requires_actual_readback_not_an_environment_claim(self):
        self.process["environment_overrides"]["GODHAND_TEST_VOLUME_PERCENT"] = "10"
        self.sync("read")
        self.assertEqual(self.validate()["test_volume"]["status"], "not-recorded")
        self.volume_records = [dict(status="applied", requested_percent=10, session_gain=0.10000000149,
                                    pid=20, backend="xaudio2", matched_sessions=2, readback_count=2,
                                    min_session_gain=0.10000000149, max_session_gain=0.10000000149, muted_sessions=0)]
        self.sync("read")
        self.assertEqual(self.validate()["test_volume"]["status"], "verified-readback")
        valid = copy.deepcopy(self.volume_records[0])
        for changed in (dict(status="error"), dict(pid=99), dict(backend="unknown"), dict(requested_percent=100),
                        dict(session_gain=1), dict(session_gain=True), dict(min_session_gain=float("nan")),
                        dict(readback_count=1), dict(muted_sessions=3), dict(max_session_gain=0.5)):
            with self.subTest(changed=changed):
                self.volume_records = [dict(valid, **changed)]
                self.sync("read")
                with self.assertRaisesRegex(ValueError, "test (session volume|volume)"):
                    self.validate()

    def test_actual_readback_distinguishes_windows_mute_from_app_muted(self):
        self.process["environment_overrides"]["GODHAND_TEST_VOLUME_PERCENT"] = "10"
        actual = dict(status="applied", requested_percent=10, session_gain=0.10000000149,
                      pid=20, backend="movie", matched_sessions=2, readback_count=2,
                      min_session_gain=0.10000000149, max_session_gain=0.10000000149)
        for muted, state in ((0, "unmuted"), (1, "mixed"), (2, "all-muted")):
            with self.subTest(muted=muted):
                self.volume_records = [dict(actual, muted_sessions=muted)]
                self.sync("read")
                result = self.validate()
                self.assertEqual(result["test_volume"]["status"], "verified-readback")
                self.assertEqual(result["test_volume"]["session_mute_state"], state)
                self.assertEqual(result["test_volume"]["unmuted_readback_observations"], 2-muted)
                if muted == 2:
                    with self.assertRaisesRegex(ValueError, "no actual unmuted session"):
                        self.validate(require_unmuted_session=True)
                else:
                    self.validate(require_unmuted_session=True)
        # --muted in the ordinary program is still rejected independently.
        self.terminals["read"]["muted"] = True
        self.sync("read")
        with self.assertRaisesRegex(ValueError, "ordinary visible, unmuted"):
            self.validate()

    def capture_fixture(self):
        self.capture_dir = self.root / "capture"
        self.capture_dir.mkdir()
        (self.capture_dir / "request.txt").write_bytes(b"1\r\n")
        self.pixels = self.capture_dir / "backbuffer-1.rgba"
        self.pixels.write_bytes(bytes(range(16)))
        self.capture_meta = dict(status="captured", source="swapchain-backbuffer-before-present",
            token=1, present_serial=10, width=2, height=2, format="RGBA8", bytes=16)
        (self.capture_dir / "backbuffer-1.json").write_text(json.dumps(self.capture_meta))
        self.process["environment_overrides"]["GODHAND_WINDOW_CAPTURE_DIR"] = str(self.capture_dir)
        self.process["backbuffer_capture"] = dict(metadata=self.capture_meta.copy(),
            rgba_sha256=digest(self.pixels.read_bytes()), path=str(self.pixels))
        self.process["capture_request_hex"] = "310d0a"
        self.rows["read"].append(dict(copy.deepcopy(self.rows["read"][-1]), tick=5, scene_presents=5))
        self.terminals["read"].update(ticks=5, scene_frames_presented=5)
        self.capture_sync()

    def capture_sync(self, *, prefix="GAME INITIALIZE START\nGAME START\n", extra_stdout=""):
        self.sync("read")
        folder = self.root / "read"
        capture = {key: self.capture_meta[key] for key in ("status", "source", "token", "present_serial", "width", "height")}
        text = (folder / "stderr.log").read_text()
        marker = "NATIVE_INPUT " + json.dumps(self.rows["read"][4]) + "\n"
        text = text.replace(marker, "NATIVE_WINDOW_CAPTURE " + json.dumps(capture) + "\n" + marker)
        (folder / "stderr.log").write_text(text)
        (folder / "stdout.log").write_text(prefix + json.dumps(self.terminals["read"]) + "\n" + extra_stdout)
        self.process["stdout.log_sha256"] = digest((folder / "stdout.log").read_bytes())
        self.process["stderr.log_sha256"] = digest((folder / "stderr.log").read_bytes())
        (folder / "process.json").write_text(json.dumps(self.process))

    def lifecycle_capture_fixture(self):
        self.capture_fixture()
        self.process.update(trace_rows=5, route_trace_rows=4, close_reason='route-owned-WM_CLOSE',
            route_outcome=dict(last_tick=4, status='recorded-contact'),
            ordinary_window_lifecycle=dict(schema=1, route_tick=4, close_observed_tick=5,
                terminal_ticks=5, route_status='recorded-contact'))
        for row in self.rows['read']:
            row['input'].update(digital=0, wire=[128]*4)
        for item in self.process['window_owner_checks']:
            if item['reason'] == 'route-close': item['trace_tick'] = 5
            item['phase'] = copy.deepcopy(self.rows['read'][item['trace_tick']-1])
        self.capture_sync()

    def test_explicit_lifecycle_uses_route_for_capture_and_actual_later_close(self):
        self.lifecycle_capture_fixture()
        manifest = self.root / 'read/process.json'
        before = manifest.read_bytes()
        result = CHECK.validate_run(manifest, self.build/'receipt.json', self.profile, 5,
                                    capture_dir=self.capture_dir)
        self.assertEqual(result['backbuffer_capture']['observation_ticks'], [4, 5])
        self.assertEqual(result['capture_tail']['driver_observed_ticks'], 5)
        self.assertEqual(result['capture_tail']['extra_ticks'], 0)
        self.assertEqual(result['capture_tail']['ordinary_window_lifecycle']['route_tick'], 4)
        self.assertEqual(manifest.read_bytes(), before)

    def test_invalid_explicit_lifecycle_never_falls_back_to_legacy_capture(self):
        self.lifecycle_capture_fixture()
        baseline = copy.deepcopy(self.process)
        changes = [lambda p: p.update(ordinary_window_lifecycle=None),
            lambda p: p['ordinary_window_lifecycle'].update(schema=2),
            lambda p: p['ordinary_window_lifecycle'].update(close_observed_tick=4),
            lambda p: p['ordinary_window_lifecycle'].update(route_status='invented-success'),
            lambda p: p.update(lifecycle_error='post-capture-row-unavailable')]
        for change in changes:
            with self.subTest(change=change):
                self.process.clear(); self.process.update(copy.deepcopy(baseline)); change(self.process)
                self.capture_sync()
                with self.assertRaises((ValueError, KeyError)):
                    CHECK.validate_run(self.root/'read/process.json', self.build/'receipt.json',
                                       self.profile, 5, capture_dir=self.capture_dir)

    def test_explicit_lifecycle_rejects_wrong_expected_close_boundary(self):
        self.lifecycle_capture_fixture()
        for close_tick in (False, True, 0, -1, 4, 6, '5', None):
            with self.subTest(close_tick=close_tick), self.assertRaises((ValueError, TypeError)):
                CHECK.validate_run(self.root/'read/process.json', self.build/'receipt.json',
                                   self.profile, close_tick, capture_dir=self.capture_dir)

    def test_explicit_lifecycle_retains_owned_close_and_capture_proof_checks(self):
        self.lifecycle_capture_fixture()
        baseline = copy.deepcopy(self.process)
        changes = [lambda p: p['window_owner_checks'][-1].update(pid=999),
            lambda p: p.update(forced_cleanup=True),
            lambda p: p['backbuffer_capture'].update(rgba_sha256='0'*64)]
        for change in changes:
            with self.subTest(change=change):
                self.process.clear(); self.process.update(copy.deepcopy(baseline)); change(self.process)
                self.capture_sync()
                with self.assertRaises(ValueError):
                    CHECK.validate_run(self.root/'read/process.json', self.build/'receipt.json',
                                       self.profile, 5, capture_dir=self.capture_dir)

    def test_explicit_capture_accepts_known_stdout_and_preserves_real_tail(self):
        self.capture_fixture()
        result = self.validate(capture_dir=self.capture_dir)
        self.assertEqual(result["ticks"], 5)
        self.assertEqual(result["capture_tail"]["driver_observed_ticks"], 4)
        self.assertEqual(result["capture_tail"]["extra_ticks"], 1)
        self.assertEqual(result["capture_tail"]["rows"], self.rows["read"][4:])
        self.assertEqual(result["backbuffer_capture"]["observation_ticks"], [4, 5])
        self.assertEqual(result["backbuffer_capture"]["rgba_sha256"], digest(self.pixels.read_bytes()))
        self.assertEqual(result["stdout_startup_lines"], ["GAME INITIALIZE START", "GAME START"])
        self.capture_sync(prefix="")
        self.assertEqual(self.validate(capture_dir=self.capture_dir)["stdout_startup_lines"], [])
        with self.assertRaises(ValueError):
            self.validate()  # No capture opt-in retains the original strict contract.

    def test_capture_rejects_unknown_stdout_duplicate_terminal_or_truncation(self):
        self.capture_fixture()
        for prefix, extra in (("unknown startup\n", ""), ("GAME START\n", ""), ("", "{}\n")):
            self.capture_sync(prefix=prefix, extra_stdout=extra)
            with self.assertRaisesRegex(ValueError, "known startup lines and one terminal JSON"):
                self.validate(capture_dir=self.capture_dir)

    def test_capture_rejects_new_input_in_tail_and_wrong_close_tick(self):
        self.capture_fixture()
        self.rows["read"][-1]["input"]["pressed"] = 64
        self.capture_sync()
        with self.assertRaisesRegex(ValueError, "tail has new input"):
            self.validate(capture_dir=self.capture_dir)
        self.rows["read"][-1]["input"]["pressed"] = 0
        self.capture_sync()
        with self.assertRaisesRegex(ValueError, "driver-observed last tick"):
            CHECK.validate_run(self.root / "read/process.json", self.build / "receipt.json", self.profile, 5,
                               capture_dir=self.capture_dir)

    def test_capture_rejects_truncated_terminal_excess_tail_and_wrong_environment(self):
        self.capture_fixture()
        folder = self.root / "read"
        stdout = folder / "stdout.log"
        stdout.write_bytes(stdout.read_bytes().rstrip(b"\n"))
        self.process["stdout.log_sha256"] = digest(stdout.read_bytes())
        (folder / "process.json").write_text(json.dumps(self.process))
        with self.assertRaisesRegex(ValueError, "stdout is truncated"):
            self.validate(capture_dir=self.capture_dir)
        self.capture_sync()
        self.process["environment_overrides"]["GODHAND_WINDOW_CAPTURE_DIR"] = str(self.root / "other")
        self.capture_sync()
        with self.assertRaisesRegex(ValueError, "capture environment directory"):
            self.validate(capture_dir=self.capture_dir)
        self.process["environment_overrides"]["GODHAND_WINDOW_CAPTURE_DIR"] = str(self.capture_dir)
        self.rows["read"].append(dict(copy.deepcopy(self.rows["read"][-1]), tick=6, scene_presents=6))
        self.terminals["read"].update(ticks=6, scene_frames_presented=6)
        self.capture_sync()
        with self.assertRaisesRegex(ValueError, "trace/terminal tick count"):
            self.validate(capture_dir=self.capture_dir)

    def test_capture_reference_compares_only_observed_prefix_and_retains_tail(self):
        self.capture_fixture()
        result = self.validate(capture_dir=self.capture_dir, reference=self.root / "read/process.json")
        self.assertEqual(result["input_comparison"]["compared_ticks"], 4)
        self.assertEqual(result["input_comparison"]["reference_tail"]["extra_ticks"], 1)

    def test_capture_rejects_wrong_source_dimensions_hash_and_request(self):
        self.capture_fixture()
        original = self.capture_meta.copy()
        for changes, message in ((dict(source="PrintWindow"), "provenance"),
                                 (dict(width=3), "dimensions/byte size")):
            self.capture_meta.update(changes)
            self.process["backbuffer_capture"]["metadata"] = self.capture_meta.copy()
            (self.capture_dir / "backbuffer-1.json").write_text(json.dumps(self.capture_meta))
            self.capture_sync()
            with self.assertRaisesRegex(ValueError, message):
                self.validate(capture_dir=self.capture_dir)
            self.capture_meta = original.copy()
        self.process["backbuffer_capture"]["metadata"] = original.copy()
        (self.capture_dir / "backbuffer-1.json").write_text(json.dumps(original))
        self.capture_sync()
        self.pixels.write_bytes(b"changed same len")
        with self.assertRaisesRegex(ValueError, "SHA256 mismatch"):
            self.validate(capture_dir=self.capture_dir)
        self.pixels.write_bytes(bytes(range(16)))
        (self.capture_dir / "request.txt").write_bytes(b"1\n2\n")
        with self.assertRaisesRegex(ValueError, "request token"):
            self.validate(capture_dir=self.capture_dir)

    def test_new_profile_file_during_validation_is_not_missed(self):
        original = CHECK.proof.Inputs.recheck
        def concurrent_file(inputs):
            original(inputs)
            (self.profile / "extra").write_bytes(b"new")
        with patch.object(CHECK.proof.Inputs, "recheck", concurrent_file):
            with self.assertRaisesRegex(ValueError, "profile changed on disk"):
                self.validate()

    def test_cli_writes_only_a_fresh_offline_proof(self):
        output = self.root / "ordinary.json"
        command = [sys.executable, "-B", str(TOOLS / "check-ordinary-save-reload.py"), "check-run",
                   "--process", str(self.root / "read/process.json"), "--receipt", str(self.build / "receipt.json"),
                   "--profile", str(self.profile), "--expected-close-tick", "4", "--output", str(output)]
        self.assertEqual(subprocess.run(command, capture_output=True).returncode, 0)
        self.assertEqual(subprocess.run(command, capture_output=True).returncode, 1)


if __name__ == "__main__":
    unittest.main()
