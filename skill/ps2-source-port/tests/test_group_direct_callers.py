import runpy
import struct
import unittest
from pathlib import Path

tool = runpy.run_path(str(Path(__file__).resolve().parents[1] / 'scripts' / 'group-direct-callers.py'))
callers = tool['callers']


def elf(words, flags=5, memory=None):
    body = struct.pack('<{}I'.format(len(words)), *words)
    header = b'\x7fELF\x01\x01\x01'+bytes(9)
    header += struct.pack('<HHIIIIIHHHHHH', 2, 8, 1, 0x1000, 52, 0, 0, 52, 32, 1, 0, 0, 0)
    return header+struct.pack('<8I', 1, 84, 0x1000, 0, len(body),
                              len(body) if memory is None else memory, flags, 4)+body


def jal(target=0x2000):
    return (3 << 26) | (target >> 2)


class DirectCallers(unittest.TestCase):
    def test_constants_delay_slot_and_return_branch(self):
        data = elf([0x3c050100, jal(), 0x00003021, 0x10400002, 0])
        site, = callers(data, {0x2000})
        self.assertEqual(site['a1'], (0x01000000, 0x1000))
        self.assertEqual(site['a2'], (0, 0x1008))
        self.assertEqual(site['return_test'], 'v0==0')
        self.assertEqual(site['branch_pc'], 0x100c)

    def test_lui_ori_and_unknown_source(self):
        data = elf([0x3c051234, 0x34a5abcd, 0x02003021, jal(), 0])
        site, = callers(data, {0x2000})
        self.assertEqual(site['a1'][0], 0x1234abcd)
        self.assertIsNone(site['a2'][0])

    def test_overwrite_and_control_barrier(self):
        for words in ([0x3c050100, 0x8e050010, jal(), 0],
                      [0x3c050100, 0x10000001, 0, jal(), 0],
                      [0x3c050100, 0x70000000, jal(), 0]):
            with self.subTest(words=words):
                site, = callers(elf(words), {0x2000})
                self.assertIsNone(site['a1'][0])

    def test_multiple_targets_nonexec_and_jalr(self):
        data = elf([jal(), 0, jal(0x3000), 0, 0x0320f809, 0])
        self.assertEqual([s['target'] for s in callers(data, {0x2000, 0x3000})], [0x2000, 0x3000])
        with self.assertRaises(ValueError):
            callers(elf([jal(), 0], flags=4), {0x2000})

    def test_missing_delay_does_not_use_bss(self):
        site, = callers(elf([jal()], memory=32), {0x2000})
        self.assertIn('missing JAL delay slot', site['notes'])
        self.assertIsNone(site['a2'][0])

    def test_nonexec_segment_is_ignored_and_segments_do_not_share_facts(self):
        header = bytearray(elf([0])[:52])
        struct.pack_into('<H', header, 44, 2)
        body = struct.pack('<4I', 0x3c050100, jal(), jal(), 0)
        headers = struct.pack('<8I', 1, 116, 0x1000, 0, 8, 8, 5, 4)
        headers += struct.pack('<8I', 1, 124, 0x2000, 0, 8, 8, 4, 4)
        site, = callers(bytes(header)+headers+body, {0x2000})
        self.assertEqual(site['pc'], 0x1004)
        self.assertIn('missing JAL delay slot', site['notes'])
        self.assertIsNone(site['a1'][0])

    def test_v0_replaced_is_not_return_branch(self):
        site, = callers(elf([jal(), 0, 0x00001021, 0x14400001, 0]), {0x2000})
        self.assertEqual(site['return_test'], 'unknown/unobserved')
        site, = callers(elf([jal(), 0, 0x14400001]), {0x2000})
        self.assertEqual(site['return_test'], 'v0!=0')
        self.assertIn('missing return-branch delay slot', site['notes'])

    def test_prior_call_and_link_register_do_not_leak_constants(self):
        site, = callers(elf([jal(0x3000), 0x24050001, jal(), 0]), {0x2000})
        self.assertEqual(site['a1'], (None, None))
        site, = callers(elf([0x241f002a, jal(), 0x03e03021]), {0x2000})
        self.assertEqual(site['a2'], (None, None))

    def test_malformed_input(self):
        for data in (b'', elf([0])[:60], elf([0], memory=0)):
            with self.assertRaises(ValueError):
                callers(data, {0x2000})
        for targets, back in (({0x2001}, 8), ({0x2000}, 0), ({0x100000000}, 8)):
            with self.assertRaises(ValueError):
                callers(elf([0]), targets, back)


if __name__ == '__main__':
    unittest.main()
