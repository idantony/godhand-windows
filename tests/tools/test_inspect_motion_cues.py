import hashlib
import importlib.util
from pathlib import Path
import struct
import sys
import tempfile
import unittest

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
SPEC = importlib.util.spec_from_file_location("inspect_motion_cues", TOOLS / "inspect-motion-cues.py")
CUES = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CUES)


class MotionCuesTests(unittest.TestCase):
    def test_keeps_record_order_and_original_bank_bits(self):
        data = bytearray(88)
        struct.pack_into("<II", data, 0, 8, 16)
        data[16:20] = b"SEQ\0"
        struct.pack_into("<HH", data, 28, 32, 2)
        data[42] = 1
        struct.pack_into("<HHHBxB", data, 48, 39, 3, 0, 1, 0x11)
        struct.pack_into("<HHHBxB", data, 60, 17, 10, 2, 0, 1)
        rows = CUES.sound_records(data, 0)["records"]
        self.assertEqual([(r["frame"], r["program_before_remap"], r["raw_bank"]) for r in rows],
                         [(39, 259, 0x11), (17, 10, 1)])
        with self.assertRaises(ValueError):
            CUES.sound_records(data[:71], 0)
        data[42] = 2
        self.assertEqual(CUES.sound_records(data, 0)["status"], "no-stored-format-one-records")
        data[16:20] = b"abcd"
        self.assertEqual(CUES.sound_records(data, 0)["status"], "no-sequence")

    def test_asset_extent_and_digest_are_checked(self):
        with tempfile.TemporaryDirectory() as tmp:
            iso = Path(tmp) / "fixture.bin"
            iso.write_bytes(b"01234567")
            entry = {"path": "clip", "iso_offset": 2, "size": 3,
                     "sha256": hashlib.sha256(b"234").hexdigest()}
            index = {"source_iso": {"path": str(iso), "size": 8}, "entries": [entry]}
            self.assertEqual(CUES.read_resource(index, "clip"), b"234")
            iso.write_bytes(b"01x34567")
            with self.assertRaisesRegex(ValueError, "indexed hash"):
                CUES.read_resource(index, "clip")
            entry["iso_offset"] = 7
            with self.assertRaises(ValueError):
                CUES.read_resource(index, "clip")
