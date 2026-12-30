"""Synthetic templates only; no original executable bytes."""
import runpy
import struct
import unittest
from pathlib import Path

T = runpy.run_path(str(Path(__file__).resolve().parents[1] / 'scripts' / 'group-mips-leaf-templates.py'))
search, parse_offsets = T['search'], T['parse_offsets']
SLOTS = (0x10, 0x24, 0x34, 0x44)


def body(immediate=0x123):
    result = [0x00801021]*24
    for i, offset in enumerate(SLOTS):
        result[offset//4] = (0x94820000 if i % 2 == 0 else 0xa4820000) | immediate
    result[22:24] = [0x03e00008, 0]
    return result


def elf(words, flags=5):
    raw = struct.pack('<%dI' % len(words), *words)
    header = b'\x7fELF\x01\x01\x01'+bytes(9)
    header += struct.pack('<HHIIIIIHHHHHH',2,8,1,0x1000,52,0,0,52,32,1,0,0,0)
    return header+struct.pack('<8I',1,84,0x1000,0,len(raw),len(raw),flags,4)+raw


class LeafTemplates(unittest.TestCase):
    def test_same_shape_equal_parameters_and_output_bound(self):
        data = elf(body()+body(0x456)+body(0x789))
        result = search(data,0x1000,24,SLOTS,2)
        self.assertEqual(result['count'],3)
        self.assertEqual(result['matches'],[dict(pc='0x00001000',immediate='0x0123'),
                                            dict(pc='0x00001060',immediate='0x0456')])
        self.assertEqual(result['omitted'],1)

    def test_every_other_instruction_bit_is_exact(self):
        for index,value in [(0,0x00801821),(4,0x94a30456),(9,0xac820456),
                            (22,0x00800008),(23,0x24020001),(5,0x10400002)]:
            with self.subTest(index=index):
                bad=body(0x456);bad[index]=value
                self.assertEqual(search(elf(body()+bad),0x1000,24,SLOTS)['count'],1)
        bad=body(0x456);bad[17]=0xa4820457
        self.assertEqual(search(elf(body()+bad),0x1000,24,SLOTS)['count'],1)

    def test_reference_contract_and_malformed_inputs(self):
        for slots in [(),(0x10,0x10),(-4,),(1,),(96,)]:
            with self.assertRaises(ValueError):search(elf(body()),0x1000,24,slots)
        for reference,words,limit in [(0x1001,24,12),(0x0ffc,24,12),(0x1004,24,12),
                                      (0x1000,0,12),(0x1000,641,12),(0xfffffffc,24,12),
                                      (0x1000,24,0),(0x1000,24,129)]:
            with self.assertRaises(ValueError):search(elf(body()),reference,words,SLOTS,limit)
        for value in ['', '0x10,', '0x10,,0x24', 'wat', '0x10,16']:
            with self.assertRaises(ValueError):parse_offsets(value)
        self.assertEqual(parse_offsets('0x10,0x24,0x34,0x44'),SLOTS)
        bad=body();bad[4]=0x8c820123
        with self.assertRaises(ValueError):search(elf(bad),0x1000,24,SLOTS)
        bad=body();bad[9]=0xa4820124
        with self.assertRaises(ValueError):search(elf(bad),0x1000,24,SLOTS)

    def test_executable_and_truncated_boundaries(self):
        for data in [b'',elf(body(),4),elf(body())[:-1]]:
            with self.assertRaises(ValueError):search(data,0x1000,24,SLOTS)
        self.assertEqual(search(elf(body()+body()[:23]),0x1000,24,SLOTS)['count'],1)

    def test_all_halfword_slots_and_signed_load(self):
        words=[0x8482ffff,0xa482ffff]
        self.assertEqual(search(elf(words+words),0x1000,2,(0,4))['count'],2)


if __name__ == '__main__':
    unittest.main()
