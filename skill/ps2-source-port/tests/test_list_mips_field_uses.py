import importlib.util
from pathlib import Path
import struct
import unittest

SCRIPT = Path(__file__).resolve().parents[1] / 'scripts/list-mips-field-uses.py'
spec = importlib.util.spec_from_file_location('field_uses', SCRIPT)
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)


def elf(words, second=None):
    data = bytearray(0x200 + len(words) * 4)
    data[:7] = b'\x7fELF\x01\x01\x01'
    struct.pack_into('<HHIIIIIHHHHHH', data, 16, 2, 8, 1, 0, 52, 0, 0, 52, 32,
                     2 if second else 1, 0, 0, 0)
    struct.pack_into('<8I', data, 52, 1, 0x200, 0x1000, 0, len(words)*4, len(words)*4, 5, 4)
    if second:
        struct.pack_into('<8I', data, 84, *second)
    for i, word in enumerate(words):
        struct.pack_into('<I', data, 0x200 + i*4, word)
    return bytes(data)


def ins(op, base, disp):
    return op << 26 | base << 21 | 2 << 16 | (disp & 65535)


class FieldUses(unittest.TestCase):
    def test_file_gap_and_inaccessible_mapping(self):
        # Spanning two adjacent mapped words is valid. A gap or an unmapped
        # word in the requested range cannot silently disappear from results.
        for start, flags in [(0x1008, 5), (0x1004, 4)]:
            data = elf([0], (1, 0x200, start, 0, 4, 4, flags, 4))
            with self.assertRaisesRegex(ValueError, 'unmapped'):
                m.inventory(data, 0x1000, start + 4)
        data = elf([ins(35, 3, 8)], (1, 0x200, 0x1004, 0, 4, 4, 5, 4))
        self.assertEqual(m.inventory(data, 0x1000, 0x1008)[8, 3, 'read'],
                         [(0x1000, 'lw'), (0x1004, 'lw')])

    def test_sign_base_direction_and_nonmemory(self):
        data = elf([ins(35, 17, -4), ins(43, 17, -4), ins(35, 18, -4),
                    ins(9, 17, -4), ins(47, 17, -4), ins(51, 17, -4), ins(35, 17, 4)])
        g = m.inventory(data, 0x1000, 0x101c, {-4})
        self.assertEqual(set(g), {(-4,17,'read'), (-4,17,'write'), (-4,18,'read')})
        self.assertEqual(g[-4,17,'read'], [(0x1000,'lw')])
        self.assertEqual(sum(map(len,g.values())), 3)

    def test_end_exclusive_and_signed_extremes(self):
        data = elf([ins(30, 1, -32768), ins(31, 1, 32767)])
        self.assertEqual(set(m.inventory(data, 0x1000, 0x1004)), {(-32768,1,'read')})
        self.assertEqual(set(m.inventory(data, 0x1004, 0x1008)), {(32767,1,'write')})

    def test_bad_ranges_and_filter(self):
        data = elf([0,0])
        for start,end in [(-4,0x1004),(0x1000,0x1000),(0x1004,0x1000),
                          (0x1001,0x1004),(0x1000,0x1005),(0x1000,0x100000004),
                          (0xffc,0x1004),(0x1000,0x100c)]:
            with self.subTest(start=start,end=end), self.assertRaises(ValueError):
                m.inventory(data,start,end)
        with self.assertRaises(ValueError):
            m.inventory(data,0x1000,0x1004,{65535})

    def test_ambiguous_mapping_and_format(self):
        data = elf([0,0], (1,0x200,0x1004,0,4,4,5,4))
        with self.assertRaisesRegex(ValueError,'overlapping'):
            m.inventory(data,0x1000,0x1004)
        for at,value in [(4,2),(5,2),(18,3)]:
            bad=bytearray(elf([0]));bad[at]=value
            with self.assertRaises(ValueError):
                m.inventory(bad,0x1000,0x1004)
        bad=bytearray(elf([0]));struct.pack_into('<I',bad,52+16,8)
        with self.assertRaises(ValueError):
            m.inventory(bad,0x1000,0x1004)


if __name__ == '__main__':
    unittest.main()
