"""Synthetic instruction and ELF fixtures only; no original game material."""
import runpy
import struct
import unittest
from pathlib import Path

TOOL = runpy.run_path(str(Path(__file__).resolve().parents[1] / 'scripts' / 'group-mips-routines.py'))
extract, groups, summarize = (TOOL[x] for x in ('extract', 'groups', 'summarize'))


def jal(target=0x2000):
    return (3 << 26) | (target >> 2)


def routine(load=4, constant=7):
    return [0x27bdffe0, 0xafbf0010, 0x8c820000 | load, 0x24050000 | constant,
            jal(), 0, 0x10400003, 0, jal(0x3000), 0,
            0x8fbf0010, 0x03e00008, 0x27bd0020]


def elf(words, flags=5):
    body = struct.pack('<%dI' % len(words), *words)
    header = b'\x7fELF\x01\x01\x01' + bytes(9)
    header += struct.pack('<HHIIIIIHHHHHH', 2, 8, 1, 0x1000, 52, 0, 0, 52, 32, 1, 0, 0, 0)
    return header + struct.pack('<8I', 1, 84, 0x1000, 0, len(body), len(body), flags, 4) + body


class Shapes(unittest.TestCase):
    def test_true_shapes_and_parameter_report(self):
        data = elf(routine() + routine(8, 9))
        found = groups(data)
        self.assertEqual(len(found), 1)
        report = summarize(found[0])
        self.assertEqual(report['starts'], ['0x00001000', '0x00001034'])
        self.assertEqual(report['words'], 13)
        self.assertEqual(report['jal_targets'], ['0x00002000', '0x00003000'])
        self.assertEqual([x['word_index'] for x in report['differences']], [2, 3])
        self.assertEqual(report['differences'][0]['parameters'], ['0x0004', '0x0008'])
        self.assertEqual(len(groups(data, 0x1034)), 1)
        self.assertEqual(groups(data, 0x9000), [])

    def test_false_shapes_remain_distinct(self):
        for index, replacement in [(4, jal(0x2100)), (6, 0x14400003),
                                   (2, 0x8c830004), (1, 0xafbf0014),
                                   (10, 0x8fbf0014), (5, 0x24050009),
                                   (12, 0x27bd0030), (3, 0x24060007)]:
            with self.subTest(index=index):
                other = routine()
                other[index] = replacement
                self.assertEqual(groups(elf(routine() + other)), [])

    def test_branch_offset_not_normalized(self):
        other = routine()
        other[6] = 0x10400004  # Different internal target and exact branch shape.
        self.assertIsNotNone(extract(other, 0, 0x1000))
        self.assertEqual(groups(elf(routine() + other)), [])

    def test_boundary_and_control_refusals(self):
        variants = []
        for index, word in [(6, 0x10407fff), (6, 0x1040fff8),
                            (6, 0x10400000), (8, 0x08000800),
                            (8, 0x74000800), (8, 0x0080f809), (8, 0x00800008),
                            (5, jal()), (6, 0x04110002), (8, 0x42000018),
                            (8, 0x27bdfff0), (12, jal())]:
            body = routine()
            body[index] = word
            variants.append(body)
        variants += [routine()[:-1], routine()[:11], routine()[:8] + [0]*640]
        for body in variants:
            self.assertIsNone(extract(body, 0, 0x1000))
        self.assertIsNone(extract(routine(), 0, 0x1000, 12))
        with self.assertRaises(ValueError):
            extract(routine(), 0, 0x1000, 641)

    def test_indirect_calls_must_match_and_are_reported(self):
        first = routine()
        first[6] = 0x00c0f809  # jalr ra,a2
        other = first.copy()
        other[2] += 4
        data = elf(first + other)
        self.assertEqual(groups(data), [])
        hit, = groups(data, allow_jalr=True)
        self.assertEqual(summarize(hit)['unresolved_jalr_offsets'], [24])
        for at, value in [(6, 0x00e0f809), (6, 0x00c00009), (6, 0x00c00008),
                          (7, 0x24050003), (7, jal())]:
            edited = other.copy()
            edited[at] = value
            self.assertEqual(groups(elf(first + edited), allow_jalr=True), [])
        first[8] = 0
        self.assertIsNone(extract(first, 0, 0x1000, allow_jalr=True))

    def test_minimum_calls_and_words(self):
        body = routine()
        body[8] = 0
        self.assertIsNone(extract(body, 0, 0x1000))
        body = [0x27bdffe0, jal(), 0, jal(), 0, 0x03e00008, 0x27bd0020]
        self.assertIsNone(extract(body, 0, 0x1000))

    def test_load_and_constant_in_delay_slot_remain_exact(self):
        base = routine()
        base[5] = 0x8c820004
        other = base.copy()
        other[5] = 0x8c820008
        self.assertEqual(groups(elf(base + other)), [])
        base[7] = 0x24060001
        other = base.copy()
        other[7] = 0x24060002
        self.assertEqual(groups(elf(base + other)), [])

    def test_absolute_call_region_and_bounded_output(self):
        low = extract(routine(), 0, 0x1000)
        high = extract(routine(), 0, 0x10001000)
        self.assertNotEqual(low['key'], high['key'])
        found = groups(elf(routine() + routine(8, 9)))
        result = summarize(found[0], sites=1, differences=1)
        self.assertEqual(result['omitted_starts'], 1)
        self.assertEqual(result['omitted_difference_positions'], 1)

    def test_elf_validation_is_reused(self):
        for data in [b'', elf(routine(), flags=4), elf(routine())[:100]]:
            with self.assertRaises(ValueError):
                groups(data)
        with self.assertRaises(ValueError):
            groups(elf(routine()), 0x1001)


if __name__ == '__main__':
    unittest.main()
