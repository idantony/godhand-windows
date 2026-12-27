import contextlib
import io
import json
from pathlib import Path
import runpy
import struct
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[1]
TOOL = runpy.run_path(str(ROOT / "scripts" / "inspect-motion-row.py"))
inspect = TOOL["inspect"]
inspect_file = TOOL["inspect_file"]


def fixture(frames=101, tracks=83, track_flags=0, intervals=2, base=0):
    """Synthetic metadata only; no original motion or sequence asset bytes."""
    data = bytearray(0x900)
    struct.pack_into("<III", data, 0x20, base + 0x100, base + 0x600, base + 0x680)
    struct.pack_into("<4sHBB", data, 0x100, b"mtb3", frames, tracks, track_flags)
    for se, count in ((0x600, intervals), (0x680, 0)):
        data[se:se + 4] = b"SEQ\0"
        struct.pack_into("<HH", data, se + 0x10, 32, count)
        data[se + 0x1b] = 1
    return data


class MotionRowTests(unittest.TestCase):
    def test_real_field_offsets_prevent_83_frame_regression(self):
        for frames in (101, 91):
            got = inspect(fixture(frames=frames), row=0x20)
            self.assertEqual(got["frames"], frames)
            self.assertEqual(got["track_count"], 83)
            self.assertEqual(got["interval_count"], 2)
            self.assertNotEqual(got["frames"], got["track_count"])
        got = inspect(fixture(frames=0x1234, tracks=7, track_flags=0xab), row=0x20)
        self.assertEqual((got["frames"], got["track_count"], got["track_flags"]), (0x1234, 7, 0xab))

    def test_alternate_sequence_word_and_zero_intervals(self):
        got = inspect(fixture(), row=0x20, sequence_word=8)
        self.assertEqual((got["sequence_offset"], got["interval_count"]), (0x680, 0))
        data = fixture(intervals=0)
        struct.pack_into("<H", data, 0x610, 0xffff)
        self.assertEqual(inspect(data, row=0x20)["interval_count"], 0)

    def test_exact_pair_reverse_all_matches_and_bounded_table(self):
        data = fixture()
        struct.pack_into("<II", data, 0x40, 0x100, 0x600)
        self.assertEqual(inspect(data, motion=0x100, sequence=0x600)["rows"], [0x20, 0x40])
        self.assertEqual(inspect(data, motion=0x100, sequence=0x600,
                                 table_offset=0x40, table_size=8)["rows"], [0x40])
        self.assertEqual(inspect(data, motion=0x100, sequence=0x680, sequence_word=8)["rows"], [0x20])
        with self.assertRaises(ValueError):
            inspect(data, motion=0x100, sequence=0x684)
        with self.assertRaises(ValueError):
            inspect(data, motion=0x100, sequence=0x600, table_offset=0x40, table_size=7)
        data[0x20:0x2c] = bytes(12)
        data[0x40:0x48] = bytes(8)
        struct.pack_into("<II", data, 0x21, 0x100, 0x600)
        with self.assertRaises(ValueError):
            inspect(data, motion=0x100, sequence=0x600)

    def test_explicit_address_base_no_guest_address_guessing(self):
        got = inspect(fixture(base=0x100000), row=0x20, address_base=0x100000)
        self.assertEqual((got["motion_address"], got["motion_offset"]), (0x100100, 0x100))
        with self.assertRaises(ValueError):
            inspect(fixture(base=0x100000), row=0x20)

    def test_mot_header_and_track_table_rejections(self):
        for offset, replacement in ((0x100, b"MOT\0"), (0x104, b"\0\0"),
                                    (0x106, b"\0"), (0x106, b"\xff")):
            with self.subTest(offset=offset, replacement=replacement):
                data = fixture()
                data[offset:offset + len(replacement)] = replacement
                with self.assertRaises(ValueError):
                    inspect(data, row=0x20)
        with self.assertRaises(ValueError):
            inspect(fixture()[:0x106], row=0x20)

    def test_sequence_header_and_interval_bounds(self):
        for offset, replacement in ((0x600, b"BAD!"), (0x610, struct.pack("<H", 31)),
                                    (0x610, struct.pack("<H", 0x300)),
                                    (0x612, struct.pack("<H", 0xffff))):
            with self.subTest(offset=offset):
                data = fixture()
                data[offset:offset + len(replacement)] = replacement
                with self.assertRaises(ValueError):
                    inspect(data, row=0x20)
        with self.assertRaises(ValueError):
            inspect(fixture()[:0x61f], row=0x20)

    def test_query_rejections(self):
        for query in ({}, {"row": -4}, {"row": 0x21}, {"row": 0x900},
                      {"row": 0x20, "sequence_word": 12},
                      {"row": 0x20, "motion": 0x100}, {"motion": 0x100},
                      {"motion": -1, "sequence": 0x600},
                      {"motion": 0x100, "sequence": 0x600, "table_offset": 1},
                      {"motion": 0x100, "sequence": 0x600, "table_size": -1}):
            with self.subTest(query=query), self.assertRaises(ValueError):
                inspect(fixture(), **query)

    def test_readonly_container_slice_and_numeric_cli(self):
        # Stay under the test directory, including when this is staged in q.
        with tempfile.TemporaryDirectory(dir=ROOT) as tmp:
            path = Path(tmp) / "synthetic.bin"
            original = b"prefix" + fixture() + b"suffix"
            path.write_bytes(original)
            got = inspect_file(path, offset=6, size=0x900, row=0x20)
            self.assertEqual((got["view_offset"], got["view_size"], got["frames"]), (6, 0x900, 101))
            for offset, size in ((-1, 0x900), (6, 0x100), (6, 0), (6, 0x1000)):
                with self.subTest(offset=offset, size=size), self.assertRaises(ValueError):
                    inspect_file(path, offset, size, row=0x20)
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                self.assertEqual(TOOL["main"]([str(path), "--offset", "6", "--size", "0x900",
                                                "--row", "0x20"]), 0)
            record = json.loads(output.getvalue())
            self.assertTrue(all(isinstance(v, int) or
                                isinstance(v, list) and all(isinstance(x, int) for x in v)
                                for v in record.values()))
            self.assertEqual(path.read_bytes(), original)


if __name__ == "__main__":
    unittest.main()
