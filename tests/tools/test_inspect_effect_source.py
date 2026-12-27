import importlib.util
from pathlib import Path
import struct
import sys
import unittest
sys.dont_write_bytecode=True
TOOLS=Path(__file__).resolve().parents[2]/"tools"
sys.path.insert(0,str(TOOLS))
spec=importlib.util.spec_from_file_location("effect_source",TOOLS/"inspect-effect-source.py")
module=importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)

def source():
    raw=bytearray(0x380)
    def put(offset,value):struct.pack_into("<I",raw,offset,value)
    put(16,0x10);put(20,0x40);put(0x24,1);put(0x30,0x10);put(0x60,0x20)
    struct.pack_into("<H",raw,0x40,7)
    put(0x80,0x545345);put(0x84,1)
    raw[0x90+0xBE]=255;raw[0x90+0x133]=6;raw[0x90+0x290]=2
    return raw

def event_source():
    table = 0x60 + 0x18
    first = table + 12
    second = first + 16 + 0x2F0
    raw = bytearray(second + 16 + 0x2F0)
    struct.pack_into("<I", raw, 0x1C, 0x60)
    struct.pack_into("<III", raw, 0x60, 2, 0x14, 0x18)
    raw[0x6C:0x74] = b"TBL\0TBL\0"
    struct.pack_into("<III", raw, table, 2, first - table, second - table)
    for est in (first, second):
        struct.pack_into("<II", raw, est, 0x545345, 1)
    row = second + 16
    struct.pack_into("<I", raw, row + 0x2A0, 0x06000003)
    raw[row + 0xBE] = 3
    raw[row + 0x133] = 0x1A
    return raw, first, row


class SourceBounds(unittest.TestCase):
    def test_event_summary_tracks_occurrences_and_the_exact_record_span(self):
        raw = bytearray(0xC0)
        raw[1:3] = bytes((3, 2))
        struct.pack_into("<I", raw, 8, 0x60)
        raw[0x60:0x70] = struct.pack("<4sB3x4sB3x", b"em00", 0, b"em00", 1)
        struct.pack_into("<I", raw, 0x50, 0x70)
        struct.pack_into("<4sI", raw, 0x70, b"SEQ\0", 1)
        raw[0x80:0x8C] = bytes(range(12))
        summary = module.event_summary(raw)
        self.assertEqual(summary["camera_count"], 3)
        self.assertEqual(summary["actors"], [
            dict(row=0, source="em00", occurrence=0), dict(row=1, source="em00", occurrence=1)])
        self.assertEqual(summary["sequences"][0],
                         dict(component=3, present=True, count=1, stride=12, fnv1a32="4A509959"))
        self.assertFalse(summary["sequences"][1]["present"])
        raw[0x8C] = 1
        self.assertEqual(module.event_summary(raw), summary)
        raw[0x8B] ^= 1
        self.assertNotEqual(module.event_summary(raw), summary)

    def test_event_summary_checks_next_section_even_when_file_has_space(self):
        raw = bytearray(0x200)
        struct.pack_into("<II", raw, 0x18, 0x60, 0x90)
        struct.pack_into("<4sI", raw, 0x60, b"SEQ\0", 1)
        with self.assertRaises(ValueError):
            module.event_summary(raw)
        struct.pack_into("<I", raw, 0x1C, 0x9C)
        self.assertEqual(module.event_summary(raw)["sequences"][1]["count"], 1)
        raw[0x60] = 0
        with self.assertRaises(ValueError):
            module.event_summary(raw)

    def test_event_summary_rejects_incomplete_directory_or_actor_table(self):
        with self.assertRaises(ValueError):
            module.event_summary(bytes(0x5B))
        raw = bytearray(0xA0)
        raw[2] = 2
        struct.pack_into("<II", raw, 8, 0x60, 0x68)
        with self.assertRaises(ValueError):
            module.event_summary(raw)
        for offset in (0, 0x58, len(raw)):
            struct.pack_into("<I", raw, 8, offset)
            with self.assertRaises(ValueError):
                module.event_summary(raw)

    def test_fnv1a64_standard_vectors(self):
        self.assertEqual(module.fnv1a64(b""), "CBF29CE484222325")
        self.assertEqual(module.fnv1a64(b"hello"), "A430D84680AABD0B")

    def test_optional_row_hash_uses_existing_one_based_directory(self):
        raw, first, second_row = event_source()
        struct.pack_into("<8I", raw, 0, 7, 0, 0, 0, 0, 0, 0, 0x60)
        report = {"rows": module.core_est_reports(raw, [2, 1], None, bank=0x58)}
        self.assertTrue(all("source_fnv1a64" not in row for row in report["rows"]))
        module.add_row_fnv1a64(raw, report)
        self.assertEqual([row["row_offset"] for row in report["rows"]], [second_row, first + 16])
        self.assertEqual(report["rows"][0]["source_fnv1a64"],
                         module.fnv1a64(raw[second_row:second_row + 0x2F0]))
        old_hash = report["rows"][0]["source_fnv1a64"]
        raw[second_row + 0x2EF] ^= 1
        single = module.core_est_reports(raw, [2], 0, bank=0x58)[0]
        module.add_row_fnv1a64(raw, single)
        self.assertNotEqual(single["source_fnv1a64"], old_hash)
        self.assertEqual(report["rows"][1]["source_fnv1a64"],
                         module.fnv1a64(raw[first + 16:first + 16 + 0x2F0]))
        with self.assertRaisesRegex(ValueError, "span outside"):
            module.add_row_fnv1a64(raw, {"row_offset": len(raw) - 0x2EF})

    def test_core_part_five_uses_second_table(self):
        raw, _, _ = event_source()
        struct.pack_into("<6I",raw,0,5,0,0,0,0,0x60)
        rows=module.core_est_reports(raw,[1,2],None)
        self.assertEqual([(r["bank"],r["index"],r["row"]) for r in rows],[(0,1,0),(0,2,0)])
        struct.pack_into("<I",raw,20,len(raw))
        with self.assertRaisesRegex(ValueError,"bundle outside"):
            module.core_est_reports(raw,[1],0)

    def test_core58_reads_part_seven_and_rejects_wrong_directory(self):
        raw, _, _ = event_source()
        struct.pack_into("<8I", raw, 0, 7, 0, 0, 0, 0, 0, 0, 0x60)
        rows = module.core_est_reports(raw, [1, 2], None, bank=0x58)
        self.assertEqual([(r["bank"], r["index"]) for r in rows], [(0x58, 1), (0x58, 2)])
        with self.assertRaisesRegex(ValueError, "bundle outside"):
            module.core_est_reports(raw, [1], 0)
        with self.assertRaisesRegex(ValueError, "unknown core bank"):
            module.core_est_reports(raw, [1], 0, bank=0x57)
        struct.pack_into("<I", raw, 0, 6)
        with self.assertRaisesRegex(ValueError, "part directory"):
            module.core_est_reports(raw, [1], 0, bank=0x58)

    def test_known_typed_row(self):
        report=module.est_row(source(),7,0)
        self.assertEqual((report["esp_type"],report["part"],report["scale_mode"]),(6,-1,2))
        self.assertEqual(report["vectors"]["direction"],[0,0,0])
    def test_sprite_byte_halfword_fields(self):
        raw=source();base=0x90
        raw[base+0x129]=5;raw[base+0x12A]=254;raw[base+0x12C]=4;raw[base+0x12D]=2
        struct.pack_into("<h",raw,base+0x28C,-1)
        sprite=module.est_row(raw,7,0)["sprite_parameters"]
        self.assertEqual((sprite["blend129"],sprite["class12a"],sprite["texture_bank28c"]),(5,-2,-1))
        self.assertEqual((sprite["columns12c"],sprite["rows12d"]),(4,2))
    def test_group_missing(self):
        with self.assertRaises(ValueError):module.est_row(source(),8,0)
    def test_row_bounds(self):
        for row in (-1,1):
            with self.assertRaises(ValueError):module.est_row(source(),7,row)
    def test_est_outside(self):
        raw=source();struct.pack_into("<I",raw,0x60,0xFFFFFF00)
        with self.assertRaises(ValueError):module.est_row(raw,7,0)
    def test_huge_count(self):
        raw=source();struct.pack_into("<I",raw,0x24,0xFFFFFFFF)
        with self.assertRaises(ValueError):module.est_row(raw,7,0)
    def test_bad_bundle_directory(self):
        with self.assertRaises(ValueError):module.bundle_entry(bytes(16),"SSD")

    def test_event_uses_second_table_and_one_based_index(self):
        raw, _, row = event_source()
        report = module.event_est_row(raw, 2, 0)
        self.assertEqual((report["bank"], report["index"], report["row_offset"]), (6, 2, row))
        self.assertEqual((report["actor_kind"], report["actor_code"], report["part"], report["esp_type"]),
                         (0x600, 3, 3, 0x1A))
        with self.assertRaises(ValueError):
            module.event_est_row(raw, 0, 0)

    def test_event_est_cannot_read_into_next_source(self):
        raw, first, _ = event_source()
        struct.pack_into("<I", raw, first + 4, 2)
        with self.assertRaisesRegex(ValueError, "rows exceed"):
            module.event_est_row(raw, 1, 1)

    def test_event_group_batch_keeps_requested_order(self):
        raw, _, _ = event_source()
        reports = module.event_est_reports(raw, [2, 1], None)
        self.assertEqual([(row["index"], row["row"], row["esp_type"]) for row in reports],
                         [(2, 0, 0x1A), (1, 0, 0)])

    def test_event_group_batch_reports_empty_directory_slots(self):
        raw, _, _ = event_source()
        struct.pack_into("<I", raw, 0x60 + 0x18 + 4, 0)
        missing = []
        reports = module.event_est_reports(raw, [1, 2], None, missing)
        self.assertEqual((missing, [row["index"] for row in reports]), ([1], [2]))
        with self.assertRaises(ValueError):
            module.event_est_row(raw, 1, 0)

if __name__=="__main__":unittest.main()
