import runpy
import struct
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


class GroupTargetsTests(unittest.TestCase):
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

    def test_invalid_count(self):
        for count in (0, -1):
            with self.subTest(count=count):
                with self.assertRaises(ValueError):
                    group_targets(elf(), 0x2000, count)


if __name__ == "__main__":
    unittest.main()