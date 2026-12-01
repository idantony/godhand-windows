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

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
SPEC = importlib.util.spec_from_file_location("ordinary_save_reload", TOOLS / "check-ordinary-save-reload.py")
CHECK = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CHECK)
SLOT = "BASLUS-21503GODHD000"
RECORD = f"{SLOT}/{SLOT}"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def save_record(room=0x104):
    data = bytearray(0xB400)
    struct.pack_into("<I", data, 0, 0x3DCCCCCD)
    struct.pack_into("<H", data, 0xC, room)
    struct.pack_into("<HH", data, 0x2C, room, 0x101)
    checksum = 0x9BE6FA3B72AFDA1D
    for offset in range(0, 0xB108, 8):
        checksum ^= struct.unpack_from("<Q", data, offset)[0]
    struct.pack_into("<Q", data, 0xB110, checksum)
    return bytes(data)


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

    def validate(self):
        return CHECK.validate(self.root / "write/process.json", self.root / "read/process.json",
                              self.profile, RECORD, 0x104)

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
        self.assertEqual(result["read_target_presents"], 2)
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
            row["scene_presents"] = 4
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

    def add_alternate_slot(self, room):
        name = "BASLUS-21503GODHD001"
        key = f"{name}/{name}"
        folder = self.profile / name
        folder.mkdir()
        data = save_record(room)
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

    def test_empty_slot_first_save_is_outside_overwrite_contract(self):
        del self.processes["write"]["profile_before"][RECORD]
        self.processes["write"]["route_outcome"]["record_before"] = None
        self.sync("write")
        with self.assertRaisesRegex(ValueError, "requires an existing specified record"):
            self.validate()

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


if __name__ == "__main__":
    unittest.main()
