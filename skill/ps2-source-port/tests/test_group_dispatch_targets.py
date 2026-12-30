import runpy
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

script = Path(__file__).resolve().parent.parent / "scripts" / "group-dispatch-targets.py"
group_targets = runpy.run_path(str(script))["group_targets"]


def elf(targets=(0x1000, 0x1004, 0x1000)):
    image = bytearray(0x1A0)
    ident = b"\x7fELF" + bytes((1, 1, 1)) + bytes(9)
    struct.pack_into("<16sHHIIIIIHHHHHH", image, 0, ident, 2, 8, 1,
                     0x1000, 52, 0, 0, 52, 32, 2, 0, 0, 0)
    struct.pack_into("<8I", image, 52, 1, 0x100, 0x1000, 0x1000,
                     0x40, 0x60, 5, 4)
    struct.pack_into("<8I", image, 84, 1, 0x180, 0x2000, 0x2000,
                     0x20, 0x20, 4, 4)
    for i, target in enumerate(targets):
        struct.pack_into("<I", image, 0x180 + 4 * i, target)
    return bytes(image)


similar_handlers = runpy.run_path(str(script))["similar_handlers"]


group_parallel_targets = runpy.run_path(str(script))["group_parallel_targets"]


prefix_families = runpy.run_path(str(script))["prefix_families"]


class GroupTargetsTests(unittest.TestCase):
    def test_shared_prefix_preserves_later_choices_and_defaults(self):
        data = elf((0x1000, 0x1004, 0x1000, 0x1000, 0x1008, 0x100c, 0x1010, 0x1014))
        aligned = group_parallel_targets(data, [0x2000], 4, first=0x20, ranges=[
            (0x2010, 0x21, 1, 0x1008), (0x2018, 0x22, 2, 0x1010)])
        families = prefix_families(aligned, 2)
        self.assertEqual(families[0], ((0x1000, 0x1008), {(0x1010,): [0x20, 0x22], (0x1014,): [0x23]}))
        self.assertEqual(prefix_families(aligned, 2, 0x23), families[:1])
        with self.assertRaises(ValueError):
            prefix_families(aligned, 1, 0x24)
        for bad in (-1, 0, 3):
            with self.assertRaises(ValueError):
                prefix_families(aligned, bad)

    def test_family_cli_reports_only_the_requested_prefix(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "demo.elf"
            path.write_bytes(elf((0x1000, 0x1004, 0x1000, 0x1010, 0x1010, 0x1014)))
            args = [sys.executable, "-B", str(script), str(path), "0x2000", "3", "--first", "0",
                    "--with-table", "0x200c", "--family-of", "0"]
            result = subprocess.run(args, check=True, capture_output=True, text=True)
            self.assertIn("Prefix 0x00001000  2 selectors, 2 continuations", result.stdout)
            self.assertNotIn("Prefix 0x00001004", result.stdout)
            self.assertIn("0x00001014", result.stdout)
            self.assertNotEqual(subprocess.run(args + ["--prefix", "2"], capture_output=True).returncode, 0)

    def test_grouping_uses_each_direction_in_order(self):
        data = elf((0x1000, 0x1000, 0x1004, 0x1000, 0x1004, 0x1000, 0x1000, 0x1004))
        self.assertEqual(group_parallel_targets(data, [0x2000, 0x2010], 4, first=0x20), {
            (0x1000, 0x1004): [0x20, 0x23],
            (0x1000, 0x1000): [0x21],
            (0x1004, 0x1000): [0x22],
        })

    def test_paired_fields_and_invalid_second_column(self):
        data = elf((0x1000, 0x1004, 0x1000, 0x1004))
        self.assertEqual(group_parallel_targets(data, [0x2000, 0x2004], 2, stride=8),
                         {(0x1000, 0x1004): [1, 2]})
        for other in (0x2001, 0x201c, 0x200c):
            with self.assertRaises(ValueError):
                group_parallel_targets(data, [0x2000, other], 2)
        with self.assertRaises(ValueError):
            group_parallel_targets(data, [], 1)

    def test_strided_records_and_bounded_candidates(self):
        data = bytearray(elf((0x1000, 0xffff0000, 0x1010)))
        for i in range(2):
            struct.pack_into("<4I", data, 0x100 + 16*i, 0x24050007+i, 0x0c000456, 0x03e00008, 0)
        targets = group_targets(data, 0x2000, 2, first=8, stride=8)
        self.assertEqual(targets, {0x1000: [8], 0x1010: [9]})
        self.assertEqual(list(similar_handlers(data, targets, 4)), [([0x1000, 0x1010], 4, [0])])
        self.assertFalse(list(similar_handlers(data, targets, 3)))  # missing delay slot
        for offset in (0x114, 0x11c):
            variant = data.copy()
            variant[offset] ^= 1
            self.assertFalse(list(similar_handlers(variant, targets, 4)))
        for stride in (0, 2, 7, 32):
            with self.assertRaises(ValueError):
                group_targets(data, 0x2000, 2, stride=stride)

    def test_groups_and_indices(self):
        image = elf()
        self.assertEqual(group_targets(image, 0x2000, 3),
                         {0x1000: [1, 3], 0x1004: [2]})
        self.assertEqual(group_targets(image, 0x2000, 3, first=0),
                         {0x1000: [0, 2], 0x1004: [1]})

    def test_invalid_targets(self):
        for target in (0x3000, 0x1040, 0x2000, 0x1001):
            with self.subTest(target=hex(target)):
                with self.assertRaises(ValueError):
                    group_targets(elf((target,)), 0x2000, 1)

    def test_table_must_be_file_backed(self):
        for address, count in ((0x201C, 2), (0x1040, 1), (0x3000, 1)):
            with self.subTest(address=hex(address)):
                with self.assertRaises(ValueError):
                    group_targets(elf(), address, count)

    def test_invalid_elf(self):
        wrong_machine = bytearray(elf())
        struct.pack_into("<H", wrong_machine, 18, 3)
        for image in (b"not ELF", bytes(wrong_machine), elf()[:60]):
            with self.subTest(length=len(image)):
                with self.assertRaises(ValueError):
                    group_targets(image, 0x2000, 1)

    def test_independent_range_boundaries_and_defaults(self):
        data = elf((0x1000,) * 6 + (0x1004, 0x1008))
        self.assertEqual(group_parallel_targets(data, [0x2000], 6, first=0x20,
                         ranges=[(0x2018, 0x22, 2, 0x1010)]), {
            (0x1000, 0x1010): [0x20, 0x21, 0x24, 0x25],
            (0x1000, 0x1004): [0x22], (0x1000, 0x1008): [0x23],
        })

    def test_multiple_ranges_and_parallel_columns(self):
        data = elf((0x1000,) * 4 + (0x1004, 0x1008, 0x100c, 0x1010))
        self.assertEqual(group_parallel_targets(data, [0x2000, 0x2000], 4, first=0x20,
                         ranges=[(0x2010, 0x20, 2, 0x1014), (0x2018, 0x22, 2, 0x1018)]), {
            (0x1000, 0x1000, 0x1004, 0x1018): [0x20],
            (0x1000, 0x1000, 0x1008, 0x1018): [0x21],
            (0x1000, 0x1000, 0x1014, 0x100c): [0x22],
            (0x1000, 0x1000, 0x1014, 0x1010): [0x23],
        })

    def test_invalid_or_missing_defaults_even_when_not_selected(self):
        for default in (None, -4, 0x1001, 0x1040, 0x2000, 0x3000):
            with self.subTest(default=default):
                with self.assertRaises(ValueError):
                    group_parallel_targets(elf(), [0x2000], 1,
                                           ranges=[(0x2000, 1, 1, default)])
        with self.assertRaises(ValueError):
            group_parallel_targets(elf(), [0x2000], 1, ranges=[(0x2000, 1, 1)])

    def test_range_tables_and_selector_bounds_are_validated(self):
        for spec in ((0x2001, 1, 1, 0x1000), (0x201c, 1, 2, 0x1000),
                     (0x3000, 1, 1, 0x1000), (0x2000, -1, 1, 0x1000),
                     (0x2000, 0xffffffff, 2, 0x1000), (0x2000, 1, 0, 0x1000)):
            with self.subTest(spec=spec):
                with self.assertRaises(ValueError):
                    group_parallel_targets(elf(), [0x2000], 1, ranges=[spec])
        # Validate even overlay entries outside the requested selector domain.
        data = elf((0x1000, 0x3000))
        with self.assertRaises(ValueError):
            group_parallel_targets(data, [0x2000], 1, ranges=[(0x2004, 99, 1, 0x1000)])

    def test_cli_range_columns_and_missing_arguments(self):
        # Keep generated files inside this independent skill mirror.
        with tempfile.TemporaryDirectory(dir=script.parent.parent) as directory:
            path = Path(directory) / "synthetic.elf"
            path.write_bytes(elf((0x1000, 0x1004, 0x1000, 0x1000, 0x1008, 0x100c)))
            command = [sys.executable, "-B", str(script), str(path), "0x2000", "3", "--first", "0x20"]
            result = subprocess.run(command + ["--with-table", "0x2000", "--with-range",
                                    "0x2010", "0x21", "2", "0x1010"],
                                    capture_output=True, text=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn("3 selectors, 3 tables, 3 distinct target groups", result.stdout)
            self.assertIn("0x00001000 0x00001000 0x00001010", result.stdout)
            for options in (["--with-range", "0x2010", "0x21", "2"],
                            ["--with-range", "0x2010", "0x21", "2", "0x2000"],
                            ["--with-range", "0x2010", "0x21", "2", "0x1010", "--compare-words", "4"]):
                rejected = subprocess.run(command + options, capture_output=True, text=True)
                self.assertEqual(rejected.returncode, 2, rejected.stdout)

    def test_invalid_count(self):
        for count in (0, -1):
            with self.subTest(count=count):
                with self.assertRaises(ValueError):
                    group_targets(elf(), 0x2000, count)


class CallPathsTests(unittest.TestCase):
    @staticmethod
    def image(words):
        data = bytearray(elf())
        # Expand the executable file-backed segment up to the data segment.
        struct.pack_into("<II", data, 68, 0x80, 0x80)
        for pc, word in words.items():
            struct.pack_into("<I", data, 0x100 + pc - 0x1000, word)
        return bytes(data)

    @staticmethod
    def jump(pc, link=False):
        return ((3 if link else 2) << 26) | ((pc >> 2) & 0x03ffffff)

    def test_shared_paths_delay_slots_and_end(self):
        paths = runpy.run_path(str(script))["call_paths"]
        jal = lambda pc: self.jump(pc, True)
        j = self.jump
        data = self.image({
            0x1000: jal(0x12340), 0x1004: 0x24020001,
            0x1008: 0x10000005, 0x100c: 0,  # beq zero,zero -> 1020
            0x1010: 0x14000001,  # unreachable conditional branch
            0x1020: jal(0x12380), 0x1024: 0,
            0x1028: 0x03e00008, 0x102c: 0,
            0x1030: jal(0x12340), 0x1034: 0,
            0x1038: j(0x1020), 0x103c: 0,
            0x1040: jal(0x12340), 0x1044: 0,
            0x1048: j(0x1020), 0x104c: 0,
            0x1050: jal(0x12380), 0x1054: 0,
            0x1058: 0x03e00008, 0x105c: 0,
            0x1060: 0, 0x1064: 0,
        })
        families, unresolved = paths(data, iter([0x1040, 0x1000, 0x1030, 0x1000,
                                                  0x1050, 0x1060]), 0x1000, 0x1068)
        self.assertEqual(families, {(0x12340, 0x12380): [0x1000, 0x1030, 0x1040],
                                    (0x12380,): [0x1050], (): [0x1060]})
        self.assertEqual(unresolved, {})

    def test_unresolved_control_transfers_and_missing_slots(self):
        paths = runpy.run_path(str(script))["call_paths"]
        data = self.image({
            0x1000: 0x1000ffff, 0x1004: 0,  # unconditional loop
            0x1008: self.jump(0x2000), 0x100c: 0,
            0x1010: 0x14000001, 0x1014: 0,  # bne
            0x1018: 0x01000008, 0x101c: 0,  # jr t0
            0x1020: 0x0100f809, 0x1024: 0,  # jalr t0
            0x1028: 0x10200001, 0x102c: 0,  # beq at,zero
            0x1030: self.jump(0x12340, True),  # no delay slot before end
            0x107c: 0x03e00008,  # no file-backed delay slot
        })
        entries = [0x1000, 0x1008, 0x1010, 0x1018, 0x1020, 0x1028, 0x1030]
        families, unresolved = paths(data, entries, 0x1000, 0x1034)
        self.assertEqual(families, {})
        self.assertEqual(set(unresolved), set(entries))
        self.assertTrue(all(isinstance(reason, str) and reason for reason in unresolved.values()))
        families, unresolved = paths(data, [0x107c], 0x107c, 0x1080)
        self.assertEqual(families, {})
        self.assertTrue(unresolved[0x107c])


class ConvergentBranchesTests(CallPathsTests):
    def run_paths(self, words, end=0x1040, enabled=True):
        paths = runpy.run_path(str(script))["call_paths"]
        return paths(self.image(words), [0x1000], 0x1000, end,
                     convergent_branches=enabled)

    def diamond(self, other=0x12340):
        return {0x1000: 0x10200005, 0x1004: 0x24050001, # beq at,zero ->1018
                0x1008: self.jump(0x12340, True), 0x100c: 0x24050002,
                0x1010: self.jump(0x1030), 0x1014: 0,
                0x1018: self.jump(other, True), 0x101c: 0x24050003,
                0x1020: self.jump(0x1030), 0x1024: 0,
                0x1030: self.jump(0x12380, True), 0x1034: 0,
                0x1038: self.jump(0x1040), 0x103c: 0}

    def test_same_calls_different_constants_and_default_unchanged(self):
        words = self.diamond()
        self.assertEqual(self.run_paths(words), ({(0x12340, 0x12380): [0x1000]}, {}))
        words[0x1000] = 0x14200005 # ordinary BNE, same two-path requirement
        self.assertEqual(self.run_paths(words), ({(0x12340, 0x12380): [0x1000]}, {}))
        self.assertIn(0x1000, self.run_paths(words, enabled=False)[1])

    def test_different_calls_or_order_rejected(self):
        self.assertIn('divergent', self.run_paths(self.diamond(0x12344))[1][0x1000])
        words = self.diamond()
        words[0x1018] = self.jump(0x12380, True)
        words[0x1020] = self.jump(0x12340, True)
        self.assertIn(0x1000, self.run_paths(words)[1])

    def test_loop_unsafe_slot_likely_indirect_and_exit_rejected(self):
        for address, value in ((0x1010, self.jump(0x1000)),
                               (0x1004, self.jump(0x12340, True)),
                               (0x1000, 0x50200005), # BEQL unsupported
                               (0x1010, 0x00800008), # JR a0 unsupported
                               (0x1010, self.jump(0x1044)),
                               (0x1010, 0x03e00008)):
            words = self.diamond(); words[address] = value
            self.assertIn(0x1000, self.run_paths(words)[1])

    def test_missing_slot_and_branch_range_boundaries(self):
        # Slot at exclusive END is unavailable; direct branch to END is valid.
        self.assertIn(0x1000, self.run_paths({0x1000: 0x10200001}, end=0x1004)[1])
        self.assertEqual(self.run_paths({0x1000: 0x10200001, 0x1004: 0}, end=0x1008),
                         ({(): [0x1000]}, {}))
        self.assertIn(0x1000, self.run_paths({0x1000: 0x1020fffe, 0x1004: 0}, end=0x1008)[1])

    def test_depth_and_node_budget_are_bounded(self):
        # Both paths share the next node: exponential exploration is bounded.
        words = {pc: (0x10200001 if (pc-0x1000)%8 == 0 else 0)
                 for pc in range(0x1000, 0x1078, 4)}
        self.assertIn('limit', self.run_paths(words, end=0x1078)[1][0x1000])
        data = bytearray(elf()) + bytearray(0x400)
        struct.pack_into("<II", data, 68, 0x400, 0x400)
        for pc in range(0x1000, 0x1230, 8):
            struct.pack_into("<II", data, 0x100 + pc - 0x1000, 0x10200001, 0)
        paths = runpy.run_path(str(script))["call_paths"]
        self.assertIn('depth limit', paths(bytes(data), [0x1000], 0x1000, 0x1230,
                      convergent_branches=True)[1][0x1000])


if __name__ == "__main__":
    unittest.main()