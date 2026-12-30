"""Synthetic ELF checks; no game image is needed."""
from pathlib import Path
import runpy
import struct
import unittest
SCRIPTS = Path(__file__).resolve().parents[1] / "scripts"
group = runpy.run_path(str(SCRIPTS / "nested-dispatch.py"))["group"]
HELPER = runpy.run_path(str(SCRIPTS / "group-dispatch-targets.py"))


def image():
    data = bytearray(0x200)
    data[:6] = b"\x7fELF\x01\x01"
    struct.pack_into("<H", data, 18, 8)
    struct.pack_into("<I", data, 28, 52)
    struct.pack_into("<HH", data, 42, 32, 2)
    struct.pack_into("<8I", data, 52, 1, 0x100, 0x1000, 0, 0x40, 0x80, 5, 4)
    struct.pack_into("<8I", data, 84, 1, 0x180, 0x2000, 0, 0x20, 0x40, 4, 4)
    struct.pack_into("<4I", data, 0x180, 0x1000, 0x1004, 0x1000, 0x1000)
    struct.pack_into("<4I", data, 0x190, 0x1008, 0x1008, 0x100c, 0x100c)
    return data


class Tests(unittest.TestCase):
    def test_independent_bounds_and_both_default_sides(self):
        self.assertEqual(group(image(), HELPER, (0, 7),
                              (0x2000, 4, 2, 0x1000), (0x2010, 4, 1, 0x1010), 0x1000),
                         {0x1008: [(1, 2)], 0x100c: [(4, 4)],
                          0x1010: [(0, 0), (5, 7)]})

    def test_signed_low_inputs_never_index_from_end(self):
        self.assertEqual(group(image(), HELPER, (-2, 1),
                              (0x2000, 4, 0, 0x1000), (0x2010, 4, 0, 0x1010), 0x1000),
                         {0x1008: [(0, 0)], 0x1010: [(-2, -1)]})

    def test_reject_unmapped_bss_and_unused_invalid_rows(self):
        for primary, secondary in [
            ((0x2020, 1, 0, 0x1000), (0x2010, 4, 0, 0x1010)),
            ((0x2000, 4, 0, 0x1040), (0x2010, 4, 0, 0x1010)),
        ]:
            with self.assertRaises(ValueError):
                group(image(), HELPER, (0, 0), primary, secondary, 0x1000)
        data = image()
        struct.pack_into("<I", data, 0x19c, 0x1040)
        with self.assertRaises(ValueError):
            group(data, HELPER, (0, 0), (0x2000, 4, 0, 0x1000),
                  (0x2010, 4, 0, 0x1010), 0x1000)

    def test_full_domain_costs_only_the_table_runs(self):
        self.assertEqual(group(image(), HELPER, (0, 0xffffffff),
                               (0x2000, 4, 2, 0x1000), (0x2010, 4, 1, 0x1010), 0x1000),
                         {0x1008: [(1, 2)], 0x100c: [(4, 4)],
                          0x1010: [(0, 0), (5, 0xffffffff)]})

    def test_disjoint_tables_and_selected_holes(self):
        self.assertEqual(group(image(), HELPER, (0, 17),
                               (0x2000, 4, 5, 0x1014), (0x2010, 4, 10, 0x1010), 0x1000),
                         {0x1010: [(5, 5), (7, 8)]})
        with self.assertRaises(ValueError):
            group(image(), HELPER, (4, 1), (0x2000, 4, 5, 0x1014),
                  (0x2010, 4, 10, 0x1010), 0x1000)


if __name__ == "__main__":
    unittest.main()
