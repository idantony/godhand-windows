import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
SPEC = importlib.util.spec_from_file_location("inspect_motion_cues", TOOLS / "inspect-motion-cues.py")
CUES = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CUES)


def bundle():
    # A shared motion, two SEQ words, and an unused directory slot.
    data = bytearray(224)
    struct.pack_into("<5I", data, 0, 4, 40, 64, 144, 0)
    data[20:32] = b"MOT\0SEQ\0SEQ\0"
    struct.pack_into("<4sHBB", data, 40, b"mtb3", 60, 1, 0)
    for sequence, frame, index in ((64, 0, 0x1e), (144, 1, 0x22)):
        data[sequence:sequence + 4] = b"SEQ\0"
        struct.pack_into("<HH", data, sequence + 12, 32, 1)
        struct.pack_into("<HH", data, sequence + 20, 44, 1)
        data[sequence + 26] = data[sequence + 28] = 1
        struct.pack_into("<HHH", data, sequence + 32, 9, 3, 0)
        struct.pack_into("<iH6B", data, sequence + 44, -1, frame, 99, 0x58, index, 255, 7, 42)
    return data


class MotionCuesTests(unittest.TestCase):
    @staticmethod
    def literal_bundle():
        data = bytearray(192)
        struct.pack_into("<4I", data, 0, 3, 32, 64, 128)
        data[16:28] = b"MOT\0SEQ\0SEQ\0"
        struct.pack_into("<4sHBB", data, 32, b"mtb3", 60, 1, 0)
        raw = [bytes.fromhex("100014010000cdab0080adde"),
               bytes.fromhex("070004000000009901112233")]
        for sequence, offset in ((64, 0x20), (128, 0x28)):
            data[sequence:sequence + 4] = b"SEQ\0"
            struct.pack_into("<HH", data, sequence + 12, offset, 2)
            data[sequence + 26] = 1
            data[sequence + offset:sequence + offset + 24] = b"".join(raw)
        return data, raw

    def test_compare_relocated_and_different_records(self):
        a, _ = self.literal_bundle()
        b = bytearray(a)
        b[104:128] = a[96:120]
        b[96:104] = bytes(8)
        struct.pack_into("<H", b, 64 + 12, 40)
        # A relocation is immaterial. An otherwise undecoded final byte
        # of the second SEQ's second sound record is still significant.
        b[191] ^= 1
        with patch.object(CUES, "read_resource", side_effect=[a, b]) as read:
            result = CUES.compare_cues({}, ["a", "b"], [(4, None)], verify_disc=True)
        self.assertEqual([c.kwargs["verify_disc"] for c in read.call_args_list], [True, False])
        self.assertEqual(result["matching"], 1)
        self.assertEqual(result["pairs"][0]["shared"]["sound"], 2)
        self.assertEqual(result["pairs"][1]["different_from_first"], {"sound": ["b"]})
        json.dumps(result)

    def test_compare_missing_column_and_effect(self):
        a = bundle()
        b = bytearray(a)
        b[28:32] = b"ALT\0"
        c = bytearray(a)
        c[64 + 44 + 8] ^= 1
        with patch.object(CUES, "read_resource", side_effect=[a, b, c]):
            result = CUES.compare_cues({}, ["a", "b", "c"], [(4, None)])
        self.assertEqual(result["matching"], 0)
        self.assertEqual(result["pairs"][0]["different_from_first"], {"effects": ["c"]})
        self.assertEqual(result["pairs"][1]["missing"], ["b"])

    def test_compare_rejects_unsupported_and_duplicate_inputs(self):
        a = bundle()
        with self.assertRaises(ValueError):
            CUES.compare_cues({}, ["a", "a"], [(4, None)])
        with self.assertRaises(ValueError):
            CUES.cue_signatures(a, [(4, 8), (4, 8)])
        a[64 + 26] = 9
        with self.assertRaises(ValueError):
            CUES.cue_signatures(a, [(4, None)])

    def test_sound_literal_optin_keeps_default_and_every_original_byte(self):
        data, raw = self.literal_bundle()
        before = bytes(data)
        plain = CUES.sound_records(data, 4)
        self.assertNotIn("sound_table", plain)
        self.assertNotIn("literal_hex", plain["records"][0])
        rows = CUES.cue_rows(data, [(4, None)], both_sequences=True, sound_literals=True)
        self.assertEqual([r["sound_table"]["offset"] for r in rows], [0x20, 0x28])
        self.assertEqual([r["sound_table"]["sequence_end"] for r in rows], [128, 192])
        for row, sequence, offset in zip(rows, (64, 128), (0x20, 0x28)):
            self.assertEqual(row["sound_table"]["directory_offset"], sequence + 12)
            self.assertEqual(row["sound_table"]["data_offset"], sequence + offset)
            self.assertEqual(row["sound_table"]["record_size"], 12)
            self.assertEqual(row["sound_table"]["offset_hex"], hex(offset))
            for i, record in enumerate(row["records"]):
                self.assertEqual(record["record_index"], i)
                self.assertEqual(record["record_offset"], sequence + offset + 12 * i)
                self.assertEqual(record["sequence_relative_offset"], offset + 12 * i)
                self.assertEqual(record["literal_hex"], raw[i].hex())
                self.assertEqual(record["literal_words"], list(struct.unpack("<3I", raw[i])))
        self.assertEqual(bytes(data), before)
        self.assertEqual(CUES.sound_records(data, 4), plain)

    def test_sound_literal_bounds_include_member_and_other_tables(self):
        for offset, count in ((0x1c, 2), (0x22, 2), (0xffff, 2), (0x28, 3)):
            data, _ = self.literal_bundle()
            struct.pack_into("<HH", data, 128 + 12, offset, count)
            with self.subTest(offset=offset, count=count), self.assertRaises(ValueError):
                CUES.cue_rows(data, [(4, 12)], sound_literals=True)
        data, _ = self.literal_bundle()
        # In the file, but outside this SEQ and inside the next member.
        struct.pack_into("<HH", data, 64 + 12, 0x40, 2)
        with self.assertRaises(ValueError):
            CUES.cue_rows(data, [(4, 8)], sound_literals=True)
        data, _ = self.literal_bundle()
        struct.pack_into("<HH", data, 64 + 8, 0x20, 1)
        data[64 + 25] = 1
        with self.assertRaisesRegex(ValueError, "table offset"):
            CUES.cue_rows(data, [(4, 8)], sound_literals=True)
        for size in (80, 191):
            data, _ = self.literal_bundle()
            with self.subTest(size=size), self.assertRaises(ValueError):
                CUES.cue_rows(data[:size], [(4, None)], both_sequences=True, sound_literals=True)

    def test_sound_literals_empty_and_unknown_format_do_not_invent_records(self):
        data, _ = self.literal_bundle()
        struct.pack_into("<HH", data, 64 + 12, 0x20, 0)
        row, = CUES.cue_rows(data, [(4, 8)], sound_literals=True)
        self.assertEqual(row["records"], [])
        self.assertEqual(row["sound_table"]["offset"], 0x20)
        data[64 + 26] = 2
        struct.pack_into("<HH", data, 64 + 12, 0xffff, 0xffff)
        row, = CUES.cue_rows(data, [(4, 8)], sound_literals=True)
        self.assertEqual(row["status"], "no-stored-format-one-records")
        self.assertEqual(row["records"], [])

    def test_sound_literals_cli_is_explicit_and_reports_both_directories(self):
        data, raw = self.literal_bundle()
        with tempfile.TemporaryDirectory() as tmp:
            iso = Path(tmp) / "fixture.bin"
            iso.write_bytes(data)
            index = Path(tmp) / "index.json"
            entry = dict(path="clip", iso_offset=0, size=len(data), sha256=hashlib.sha256(data).hexdigest())
            index.write_text(json.dumps(dict(source_iso=dict(path=str(iso), size=len(data)), entries=[entry])))
            out = Path(tmp) / "out.json"
            argv = ["inspect-motion-cues.py", "--asset", "clip", "--index", str(index),
                    "--row", "4", "--both-sequences", "--sound-literals", "--output", str(out)]
            with patch.object(sys, "argv", argv):
                CUES.main()
            rows = json.loads(out.read_text())["rows"]
            self.assertEqual([r["sound_table"]["offset"] for r in rows], [32, 40])
            self.assertEqual(rows[1]["records"][0]["literal_hex"], raw[0].hex())
            self.assertEqual(iso.read_bytes(), bytes(data))

    def test_effects_keep_zero_frame_and_use_the_selected_sequence(self):
        data = bundle()
        rows = CUES.cue_rows(data, [(4, None)], effects=True, both_sequences=True)
        self.assertEqual([r["sequence_row"] for r in rows], [8, 12])
        self.assertEqual([r["records"][0]["frame"] for r in rows], [9, 9])
        self.assertEqual(rows[0]["effects"]["records"], [
            dict(frame=0, bank=0x58, index=0x1e, mode=-1, part=255, flags=7, record_offset=108)])
        self.assertEqual(rows[1]["effects"]["records"][0]["frame"], 1)
        self.assertEqual(rows[1]["effects"]["records"][0]["index"], 0x22)
        self.assertEqual(CUES.cue_rows(data, [(4, 12)], effects=True), rows[1:])
        self.assertEqual(CUES.cue_rows(data, [(4, None)], effects=True), rows[:1])
        with self.assertRaisesRegex(ValueError, "explicit"):
            CUES.cue_rows(data, [(4, 12)], both_sequences=True)
        for sound in CUES.cue_rows(data, [(4, None)], both_sequences=True):
            self.assertNotIn("effects", sound)
        self.assertEqual(CUES.cue_rows(data, [(4, None)]), [CUES.sound_records(data, 4)])

    def test_effect_format_is_independent_of_sound_and_empty_tables(self):
        data = bundle()
        data[64 + 26] = 2
        data[144 + 28] = 2
        struct.pack_into("<HH", data, 144 + 20, 65535, 1)
        a, b = CUES.cue_rows(data, [(4, None)], effects=True, both_sequences=True)
        self.assertEqual(a["status"], "no-stored-format-one-records")
        self.assertEqual(a["effects"]["records"][0]["frame"], 0)
        self.assertEqual(b["effects"], dict(format=2, count=1, records=[],
                                           status="no-stored-format-one-records"))
        self.assertEqual(b["status"], "decoded")
        struct.pack_into("<HH", data, 64 + 20, 44, 0)
        empty, = CUES.cue_rows(data, [(4, None)], effects=True)
        self.assertEqual(empty["effects"], dict(format=1, count=0, status="empty", records=[]))

    def test_effect_count_is_not_the_runtime_queue_size(self):
        data = bundle()
        data.extend(bytes(9 * 12))
        struct.pack_into("<HH", data, 144 + 20, 44, 9)
        for i in range(9):
            struct.pack_into("<H", data, 144 + 44 + 12 * i + 4, 300 - i)
        row, = CUES.cue_rows(data, [(4, 12)], effects=True)
        self.assertEqual([r["frame"] for r in row["effects"]["records"]], list(range(300, 291, -1)))

    def test_invalid_directory_member_header_or_table_never_decodes(self):
        for row, seq in ((0, None), (8, None), (4, 4), (4, 16), (4, 7), (4, -4), (4, 8.0)):
            with self.subTest(row=row, seq=seq), self.assertRaises(ValueError):
                CUES.cue_rows(bundle(), [(row, seq)], effects=True)
        for at, raw in ((8, bytes(4)), (12, struct.pack("<I", 50)), (12, struct.pack("<I", 225)),
                        (20, b"SEQ\0"), (28, b"MOT\0"), (40, b"mtb2"), (44, bytes(2)),
                        (46, b"\x02"), (64, b"bad\0"), (84, b"\0\0"), (84, b"\x20\0"),
                        (84, b"\x2d\0"), (84, b"\x48\0"), (86, b"\xff\xff")):
            data = bundle()
            data[at:at + len(raw)] = raw
            with self.subTest(at=at, raw=raw), self.assertRaises(ValueError):
                CUES.cue_rows(data, [(4, None)], effects=True, both_sequences=True)
        for size in (3, 34, 160, 199):
            with self.subTest(size=size), self.assertRaises(ValueError):
                CUES.cue_rows(bundle()[:size], [(4, None)], effects=True, both_sequences=True)

    def test_both_sequence_cli_writes_only_a_new_report(self):
        with tempfile.TemporaryDirectory() as tmp:
            iso = Path(tmp) / "fixture.bin"
            data = bundle()
            iso.write_bytes(data)
            index = Path(tmp) / "index.json"
            entry = dict(path="clip", iso_offset=0, size=len(data), sha256=hashlib.sha256(data).hexdigest())
            index.write_text(json.dumps(dict(source_iso=dict(path=str(iso), size=len(data)), entries=[entry])))
            out = Path(tmp) / "out.json"
            argv = ["inspect-motion-cues.py", "--asset", "clip", "--index", str(index), "--row", "0x4",
                    "--both-sequences", "--effects", "--output", str(out)]
            with patch.object(sys, "argv", argv):
                CUES.main()
                original = out.read_bytes()
                self.assertEqual(len(json.loads(original)["rows"]), 2)
                with self.assertRaises(SystemExit), patch.object(sys, "stderr"):
                    CUES.main()
                self.assertEqual(out.read_bytes(), original)

    def test_shared_motion_keeps_the_selected_sequence_word(self):
        data = bytearray(144)
        struct.pack_into("<III", data, 0, 16, 32, 96)
        for sequence, frame, program in ((32, 7, 0x8d), (96, 13, 0xaa)):
            data[sequence:sequence + 4] = b"SEQ\0"
            struct.pack_into("<HH", data, sequence + 12, 32, 1)
            data[sequence + 26] = 1
            struct.pack_into("<HHH", data, sequence + 32, frame, program, 0)
        ordinary = CUES.sound_records(data, 0)
        alternate = CUES.sound_records(data, 0, 8)
        self.assertEqual((ordinary["motion"], alternate["motion"]), (16, 16))
        self.assertEqual((ordinary["sequence"], alternate["sequence"]), (32, 96))
        self.assertEqual([(r["frame"], r["sound"]) for r in alternate["records"]], [(13, 0xaa)])
        self.assertNotIn("sequence_row", ordinary)
        self.assertEqual(alternate["sequence_row"], 8)
        with self.assertRaises(ValueError):
            CUES.sound_records(data, 0, 142)
        struct.pack_into("<I", data, 8, len(data))
        with self.assertRaises(ValueError):
            CUES.sound_records(data, 0, 8)

    def test_row_syntax_preserves_default_and_rejects_incomplete_pairs(self):
        self.assertEqual(CUES.parse_row("0x138"), (0x138, None))
        self.assertEqual(CUES.parse_row("0x138:0x140"), (0x138, 0x140))
        for value in ("0x138:", ":0x140", "0x138:0x140:0x144"):
            with self.assertRaises(CUES.argparse.ArgumentTypeError):
                CUES.parse_row(value)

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

    def test_timeline_sweeps_closed_overlapping_masks_without_losing_a_shared_bit(self):
        data = bundle()
        # Unsorted, overlapping bit 1 and a last endpoint past the last MOT sample.
        struct.pack_into("<HH", data, 64 + 16, 56, 3)
        data[64 + 27] = 1
        struct.pack_into("<12H", data, 64 + 56, 5, 7, 3, 0xabcd, 3, 5, 1, 0, 7, 61, 4, 0)
        struct.pack_into("<HH", data, 144 + 8, 56, 1)
        data[144 + 25] = data[144 + 27] = 1
        struct.pack_into("<HHf", data, 144 + 56, 1, 9, 1.5)
        a, b = CUES.cue_rows(data, [(4, None)], timeline=True)
        self.assertEqual((a["frames"], a["tracks"], a["motion_flags"]), (60, 1, 0))
        self.assertEqual(a["intervals"]["records"][0]["unused"], 0xabcd)
        self.assertEqual(a["intervals"]["records"][-1]["last"], 61)
        spans = a["intervals"]["spans"]
        self.assertEqual([(s["first"], s["last"], s["flags"]) for s in spans],
                         [(0, 2, 0), (3, 4, 1), (5, 6, 3), (7, 7, 7), (8, 59, 4)])
        self.assertIsNone(spans[0]["before"])
        self.assertIsNone(spans[-1]["after"])
        self.assertEqual((spans[3]["before"], spans[3]["middle"], spans[3]["after"]), (6, 7, 8))
        self.assertEqual(b["intervals"]["spans"], [dict(first=0, last=59, flags=0, flags_hex="0x0",
                                                          before=None, middle=29, after=None)])
        self.assertEqual(b["speed"]["records"], [dict(first=1, stop_exclusive=9, multiplier=1.5, record_offset=200)])
        self.assertEqual((a["records"][0]["frame"], a["effects"]["records"][0]["frame"]), (9, 0))
        self.assertEqual(CUES.cue_rows(data, [(4, 12)], timeline=True), [b])

    def test_timeline_handles_full_length_same_bit_adjacency_and_non_format_one(self):
        spans = CUES.flag_spans(65535, [dict(first=0, last=2, flags=1), dict(first=3, last=65535, flags=1),
                                      dict(first=65535, last=65535, flags=2)])
        self.assertEqual(len(spans), 1)
        self.assertEqual((spans[0]["first"], spans[0]["last"], spans[0]["flags"]), (0, 65534, 1))
        data = bundle()
        data[64 + 27] = 2
        struct.pack_into("<HH", data, 64 + 16, 0xffff, 3)
        row, = CUES.cue_rows(data, [(4, 8)], timeline=True)
        self.assertEqual(row["intervals"]["status"], "no-stored-format-one-records")
        self.assertNotIn("spans", row["intervals"])

    def test_timeline_rejects_truncated_overlapping_or_reversed_tables_and_nonfinite_speed(self):
        for offset, count in ((60, 3), (32, 1), (12, 1), (56, 1)):
            data = bundle()
            data[64 + 27] = 1
            struct.pack_into("<HH", data, 64 + 16, offset, count)
            struct.pack_into("<4H", data, 64 + 56, 7, 6, 0x10, 0)
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                CUES.cue_rows(data, [(4, None)], timeline=True)
        data = bundle()
        data[64 + 25] = 1
        struct.pack_into("<HH", data, 64 + 8, 56, 1)
        struct.pack_into("<HHf", data, 64 + 56, 1, 2, float("inf"))
        with self.assertRaisesRegex(ValueError, "speed"):
            CUES.cue_rows(data, [(4, None)], timeline=True)

    def test_timeline_reverse_lookup_requires_exact_tagged_members_and_stays_in_group(self):
        data = bundle()
        data.extend(data[64:144])
        struct.pack_into("<I", data, 16, 224)
        data[32:36] = b"SEQ\0"
        rows = CUES.cue_rows(data, [], mot=40)
        self.assertEqual([row["sequence_row"] for row in rows], [8, 12, 16])
        self.assertEqual(CUES.cue_rows(data, [], seq=224), rows[-1:])
        self.assertEqual(CUES.cue_rows(data, [], mot=40, seq=144), rows[1:2])
        for kwargs in (dict(mot=41), dict(seq=40), dict(mot=64), dict(mot=40, seq=145)):
            with self.subTest(kwargs=kwargs), self.assertRaisesRegex(ValueError, "no matching"):
                CUES.cue_rows(data, [], **kwargs)
        with self.assertRaisesRegex(ValueError, "excludes"):
            CUES.cue_rows(data, [(4, None)], mot=40)
        with self.assertRaisesRegex(ValueError, "non-integer"):
            CUES.cue_rows(data, [], seq=224.0)
        data[28:32] = b"MD\0\0"
        with self.assertRaisesRegex(ValueError, "no matching"):
            CUES.cue_rows(data, [], seq=224)

    def test_recorded_binding_requires_issued_pair_and_distinguishes_cursor(self):
        ctx = dict(bound=1, complete=1, sequence_valid=1, resource_same=1, call_complete=1,
                   call_same_owner=1, motion_offset=40, call_motion=40, sequence_offset=144,
                   call_candidate=144, resource_extent=224, sequence_flags=0,
                   last_sample_bits=0x41180000, sample430=0x41200000)
        stop = dict(pc="0020A178", stamp=2, death_context=ctx)
        observation = dict(status="observed", line=19, value=stop)
        report = dict(schema_version=1, log=dict(sha256="a" * 64), observations=dict(QA_ENEMY_STOP=observation))
        data = bundle()
        struct.pack_into("<HH", data, 144+16, 56, 1)
        data[144+27] = 1
        struct.pack_into("<4H", data, 144+56, 10, 13, 0x800, 0)
        binding = CUES.recorded_binding(report, len(data))
        row, = CUES.cue_rows(data, [], mot=binding["motion"], seq=binding["sequence"])
        CUES.annotate_sample(row, binding)
        self.assertEqual(row["sequence_row"], 12)
        self.assertEqual(row["last_sample"]["time"], 9.5)
        self.assertTrue(row["last_sample"]["matches_observed"])
        self.assertFalse(row["cursor"]["matches_observed"])
        self.assertEqual(row["cursor"]["authored_flags"], 0x800)
        for key, value in (("call_same_owner", 0), ("resource_extent", 225), ("call_candidate", 64),
                           ("motion_offset", True), ("last_sample_bits", 0x7fc00000), ("sample430", -1),
                           ("sequence_flags", True)):
            with self.subTest(field=key), patch.dict(ctx, {key: value}), self.assertRaises(ValueError):
                CUES.recorded_binding(report, len(data))
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            asset, index = root / "asset.bin", root / "index.json"
            asset.write_bytes(data)
            entry = dict(path="clip", iso_offset=0, size=len(data), sha256=hashlib.sha256(data).hexdigest())
            index.write_text(json.dumps(dict(source_iso=dict(path=str(asset), size=len(data)), entries=[entry])))
            source, output = root / "frontier.json", root / "motion.json"
            source.write_text(json.dumps(report))
            argv = ["inspect-motion-cues.py", "--asset", "clip", "--index", str(index),
                    "--frontier", str(source), "--output", str(output)]
            with patch.object(sys, "argv", argv):
                CUES.main()
            actual = json.loads(output.read_bytes())
            self.assertEqual(actual["recorded_binding"], binding)
            self.assertEqual(actual["rows"], [row])
        with patch.dict(observation, status="malformed"), self.assertRaises(ValueError):
            CUES.recorded_binding(report, len(data))

    def test_hex_rows_and_reverse_cli_validate_whole_disc_outside_selected_asset(self):
        with tempfile.TemporaryDirectory() as tmp:
            iso, index = Path(tmp) / "fixture.bin", Path(tmp) / "index.json"
            data = bundle()
            iso.write_bytes(data + b"tail")
            digest = hashlib.sha256(iso.read_bytes()).hexdigest()
            entry = dict(path="clip", iso_offset=0, size=len(data), sha256=hashlib.sha256(data).hexdigest())
            metadata = dict(source_iso=dict(path=str(iso), size=iso.stat().st_size, sha256=digest), entries=[entry])
            index.write_text(json.dumps(metadata))
            argv = ["inspect-motion-cues.py", "--asset", "clip", "--index", str(index), "--verify-disc"]
            for i, options in enumerate((["--rows", "4"], ["--mot", "28", "--seq", "90"])):
                out = Path(tmp) / f"out{i}.json"
                with patch.object(sys, "argv", argv + options + ["--output", str(out)]):
                    CUES.main()
                result = json.loads(out.read_bytes())
                self.assertEqual(result["verified_disc_sha256"], digest)
                self.assertEqual([row["sequence"] for row in result["rows"]], [64, 144][i:])
            iso.write_bytes(data + b"swap")
            self.assertEqual(CUES.read_resource(metadata, "clip"), data)
            with self.assertRaisesRegex(ValueError, "disc SHA-256"):
                CUES.read_resource(metadata, "clip", verify_disc=True)
            self.assertEqual(CUES.hexadecimal("1B8"), 0x1b8)
            for bad in ("-1", "XX"):
                with self.assertRaises(CUES.argparse.ArgumentTypeError):
                    CUES.hexadecimal(bad)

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
            entry["iso_offset"] = False
            with self.assertRaisesRegex(ValueError, "non-integer"):
                CUES.read_resource(index, "clip")
