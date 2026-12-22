"""Synthetic bundles only. Never open a disc for unit tests."""
import runpy
import struct
import unittest
from pathlib import Path

scripts = Path(__file__).resolve().parents[1] / "scripts"
find_tables = runpy.run_path(str(scripts / "locate-effect-bank.py"))["find_tables"]


def bundle(rows=1, span=0x800):
    buf = bytearray(64 + span + 32)
    struct.pack_into("<4I", buf, 0, 3, 32, 64, 64 + span)
    buf[16:28] = b"TBL\0TBL\0EMD\0"
    buf[64+span:72+span] = b"EMD\0\1\0\0\0"
    struct.pack_into("<3I", buf, 64, 2, 0, 32)
    struct.pack_into("<4sI", buf, 96, b"EST\0", rows)
    return buf


class TestEffectBank(unittest.TestCase):
    def test_runtime_span_disambiguates(self):
        a, b = bundle(), bundle(2, 0x900)
        asset = a + b
        result = find_tables(b"pre" + asset + b, 3, len(asset), 2, 0x900, 2, 2)
        self.assertEqual((result["status"], result["tables"]), ("unique", 2))
        self.assertEqual(result["matches"][0]["first_row"], len(a) + 112)
        self.assertEqual(result["matches"][0]["occurrence"], 1)
        self.assertEqual(find_tables(asset, 0, len(asset), 2)["status"], "ambiguous")
        self.assertEqual(find_tables(asset, 0, len(asset), 2, 0x800, 2)["status"], "missing")

    def test_missing_slot_and_overlap(self):
        data = bundle()
        self.assertEqual(find_tables(data, 0, len(data), 1)["status"], "missing")
        struct.pack_into("<I", data, 68, 48)
        self.assertEqual(find_tables(data, 0, len(data), 2)["status"], "missing")

    def test_truncated_or_malformed(self):
        for data in (bundle(200), bundle()[:-22], bundle()[:27]):
            self.assertEqual(find_tables(data, 0, len(data), 2)["status"], "missing")
        for start, length, member in [(-1, 1, 1), (0, 3, 1), (0, 1, 0)]:
            with self.assertRaises(ValueError):
                find_tables(b"ab", start, length, member)
