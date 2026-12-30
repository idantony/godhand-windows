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


class GuardedCallers(unittest.TestCase):
    def candidate(self, words, producer=0x3000):
        return [s for s in callers(elf(words), {0x2000}, guarded_by=producer) if s['guard']]

    def test_conditions_operand_order_and_likely(self):
        for op in (4, 5, 20, 21):
            for rs, rt in ((2, 0), (0, 2)):
                branch = (op << 26) | (rs << 21) | (rt << 16) | 3
                words = [jal(0x3000), 0x0200202d, branch, 0x24050001, jal(), 0, 0]
                site, = self.candidate(words)
                self.assertEqual(site['pc'], 0x1010)
                self.assertEqual(site['guard'], dict(condition='v0!=0' if op in (4, 20) else 'v0==0',
                                 likely=op in (20, 21), producer_pc=0x1000, branch_pc=0x1008))

    def test_unknown_and_nonadjacent_sequences_do_not_count(self):
        good = [jal(0x3000), 0, 0x10400003, 0, jal(), 0, 0]
        for index, word in ((0, jal(0x4000)), (1, jal()), (1, 0x4c000000),
                            (1, 0x241f0000), (2, 0x10600003), (2, 0x10400002),
                            (2, 0x18400003), (3, 0x10000001), (3, 0x70000000),
                            (5, 0x03e00008)):
            words = good.copy(); words[index] = word
            with self.subTest(index=index, word=word):
                self.assertFalse(self.candidate(words))
        self.assertFalse(self.candidate([*good[:2], 0, *good[2:]]))
        self.assertFalse(self.candidate(good[:6]))  # skip target must be file backed
        self.assertFalse(self.candidate(good[:5]))  # missing consumer delay
        self.assertFalse(self.candidate([0x10000001, *good]))  # producer in a delay slot
        with self.assertRaises(ValueError):
            self.candidate(good, 0x3001)

    def test_opt_in_preserves_original_inventory(self):
        words = [jal(0x3000), 0, 0x10400003, 0, jal(), 0, 0]
        old = callers(elf(words), {0x2000})
        new = callers(elf(words), {0x2000}, guarded_by=0x3000)
        self.assertEqual(old, [{k: v for k, v in item.items() if k not in ('guard', 'guard_tail')} for item in new])


class GuardTailCallers(unittest.TestCase):
    def sites(self, words):
        return callers(elf(words), {0x2000}, guarded_by=0x3000)

    def pattern(self, split=False, op=4):
        # Skip to word10; the post-consumer unconditional branch goes10 or12.
        words = [jal(0x3000), 0, (op << 26) | (2 << 21) | 7, 0, jal(), 0,
                 0x10000000 | (5 if split else 3), 0] + [0] * 6
        return words

    def test_join_split_and_likely_are_separate_from_immediate(self):
        for split in (False, True):
            for op in (4, 5, 20, 21):
                site, = self.sites(self.pattern(split, op))
                self.assertIsNone(site['guard'])
                tail = site['guard_tail']
                self.assertEqual(tail['kind'], 'split' if split else 'join')
                self.assertEqual(tail['likely'], op in (20, 21))
                self.assertEqual(tail['condition'], 'v0!=0' if op in (4, 20) else 'v0==0')
                self.assertEqual(tail['skip_pc'], 0x1028)
                self.assertEqual(tail['destination_pc'], 0x1030 if split else 0x1028)

    def test_one_extra_instruction_is_not_a_join_proof(self):
        words = [jal(0x3000), 0, 0x10400004, 0, jal(), 0, 0x24050001, 0]
        site, = self.sites(words)
        self.assertIsNone(site['guard'])
        self.assertEqual(site['guard_tail']['kind'], 'extra')
        self.assertEqual(site['guard_tail']['destination_pc'], 0x101c)

    def test_unknown_delays_outside_targets_and_other_branches_excluded(self):
        good = self.pattern()
        for index, word in ((6, 0x10007fff), (2, 0x10407fff), (6, 0x10200003),
                            (7, jal(0x4000)), (7, 0x4c000000), (3, 0x4c000000),
                            (2, 0x10400004)):
            words = good.copy(); words[index] = word
            with self.subTest(index=index, word=word):
                site, = self.sites(words)
                self.assertIsNone(site['guard_tail'])
        site, = self.sites(good[:10])
        self.assertIsNone(site['guard_tail'])  # target in memory beyond file is unknown
        immediate = [jal(0x3000), 0, 0x10400003, 0, jal(), 0, 0]
        site, = self.sites(immediate)
        self.assertIsNotNone(site['guard'])
        self.assertIsNone(site['guard_tail'])


if __name__ == '__main__':
    unittest.main()
