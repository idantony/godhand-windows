import runpy
import struct
import unittest
from pathlib import Path

tool = runpy.run_path(str(Path(__file__).resolve().parents[1] / 'scripts' / 'inspect-switch-loads.py'))
Image, inspect, groups = tool['Image'], tool['inspect'], tool['groups']


def elf(words, filesz=None, memsz=None):
    payload = struct.pack('<{}I'.format(len(words)), *words)
    size = len(payload) if filesz is None else filesz
    header = b'\x7fELF\x01\x01\x01'+bytes(9)
    header += struct.pack('<HHIIIIIHHHHHH', 2, 8, 1, 0x1000, 52, 0, 0, 52, 32, 1, 0, 0, 0)
    ph = struct.pack('<8I', 1, 84, 0x1000, 0, size, size if memsz is None else memsz, 5, 4)
    return header+ph+payload


def lw(rt, rs, offset):
    return (35 << 26) | (rs << 21) | (rt << 16) | (offset & 0xffff)


class SwitchLoads(unittest.TestCase):
    def test_simple_pair_and_grouped_indices(self):
        image = Image(elf([0x1008, 0x1008, lw(2, 16, 0x600), lw(4, 2, 0x370),
                           0x03e00008, lw(5, 2, 0x374)]))
        self.assertEqual(dict(groups(image, 0x1000, 2, 0x205)), {0x1008: [0x205, 0x206]})
        result = inspect(image, 0x1008)
        self.assertIn('ptr+0x600/row+0x370/seq+0x374', result)
        self.assertIn('candidate', result)
        self.assertNotIn('; review:', result)

    def test_call_and_conditional_are_explicit_review(self):
        image = Image(elf([lw(2, 16, 0x600), lw(4, 2, 0x370),
                           0x10400002, lw(5, 2, 0x374), 0x0c001234, 0,
                           0x03e00008, 0]))
        result = inspect(image, 0x1000)
        self.assertIn('conditional branch', result)
        self.assertIn('external/indirect call', result)

    def test_truncated_delay_slot_and_non_file_backed_memory(self):
        image = Image(elf([lw(2, 16, 0x600), lw(4, 2, 0x370), 0x03e00008], memsz=64))
        self.assertIn('delay slot', inspect(image, 0x1000))
        with self.assertRaises(ValueError):
            image.read(0x100c, 4)

    def test_unknown_or_interleaved_instructions(self):
        image = Image(elf([lw(2, 16, -16), lw(4, 2, 0x370), 0x24420004,
                           lw(5, 2, 0x374), 0x03e00008, 0]))
        result = inspect(image, 0x1000)
        self.assertIn('other instruction', result)
        self.assertIn('ptr-0x10', result)

    def test_bad_headers_and_bounds(self):
        for data in (b'', elf([0])[:60], elf([0], filesz=8), elf([0], memsz=0),
                     b'\x7fELF\x02'+elf([0])[5:]):
            with self.subTest(size=len(data)), self.assertRaises(ValueError):
                Image(data)
        image = Image(elf([0]))
        for address, count in ((0x1001, 1), (0x1000, 65537), (0xffffffff, 1)):
            with self.assertRaises(ValueError):
                image.words(address, count)
        with self.assertRaises(ValueError):
            groups(image, 0x1000, 2, 0xffffffff)

    def test_overlapping_segments_are_ambiguous(self):
        data = bytearray(elf([0]))
        struct.pack_into('<H', data, 44, 2)
        segment = struct.pack('<8I', 1, 116, 0x1000, 0, 4, 4, 5, 4)
        data[52:84] = segment
        data[84:84] = segment
        image = Image(bytes(data))
        with self.assertRaises(ValueError):
            image.words(0x1000, 1)


if __name__ == '__main__':
    unittest.main()
