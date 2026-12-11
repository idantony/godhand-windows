import importlib.util
from pathlib import Path
import struct
import unittest

spec = importlib.util.spec_from_file_location('t1', Path(__file__).resolve().parents[2]/'tools/motion_t1_evidence.py')
tool = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tool)


class Image:
    def __init__(self, words):
        self.data = struct.pack('<'+'I'*len(words), *words)
        self.segments = [(0x1000, len(self.data), 0, len(self.data))]

    def read(self, va, length):
        if not 0 <= va-0x1000 <= len(self.data)-length:
            raise ValueError('bounds')
        return self.data[va-0x1000:va-0x1000+length]


JAL = (3 << 26) | (0x2a8578 >> 2)
ZERO = (9 << 26) | (9 << 16)
ONE = ZERO | 1


class T1EvidenceTests(unittest.TestCase):
    def calls(self, words, start=0x1000, end=None, entries=()):
        return tool.inventory(Image(words), [(start, end or 0x1000+4*len(words))], entries)['calls']

    def test_delay_slot_overwrites_before_value_and_inverts_guest_boolean(self):
        calls = self.calls([ONE, JAL, ZERO, JAL, ONE])
        self.assertEqual([(c['t1_before_delay'],c['t1_at_call'],c['release_previous']) for c in calls],
                         [(1,0,True),(None,1,False)])
        self.assertTrue(all(c['delay_writes_t1'] for c in calls))

    def test_callee_uses_only_the_low_halfword(self):
        upper = (15 << 26) | (9 << 16) | 1
        low_bit = (13 << 26) | (9 << 21) | (9 << 16) | 1
        calls = self.calls([upper, JAL, 0, upper, JAL, low_bit])
        self.assertEqual([(c['t1_at_call'], c['release_previous']) for c in calls],
                         [(0x10000, True), (0x10001, False)])

    def test_local_zero_nonzero_and_load_clobber(self):
        self.assertEqual(self.calls([ONE,JAL,0])[0]['release_previous'], False)
        load = (35 << 26) | (29 << 21) | (9 << 16)
        self.assertIsNone(self.calls([ZERO,load,JAL,0])[0]['release_previous'])
        move_unknown = (4 << 21) | (9 << 11) | 0x2d
        self.assertIsNone(self.calls([ZERO,move_unknown,JAL,0])[0]['release_previous'])

    def test_no_linear_propagation_across_branch_or_call(self):
        branch = (4 << 26) | 2
        for words in ([ZERO,branch,ONE,JAL,0], [ZERO,(3<<26)|(0x3000>>2),0,JAL,0]):
            self.assertIsNone(self.calls(words)[0]['release_previous'])

    def test_external_incoming_target_and_explicit_entry_reset(self):
        # Incoming jump is outside requested range, directly into its JAL.
        jump = (2 << 26) | (0x1010 >> 2)
        words = [jump,0,ZERO,0,JAL,0]
        self.assertIsNone(self.calls(words, start=0x1008)[0]['release_previous'])
        self.assertIsNone(self.calls([ZERO,JAL,0], entries=(0x1004,))[0]['release_previous'])

    def test_missing_or_control_delay_slot_unknown(self):
        self.assertIsNone(self.calls([ZERO,JAL])[0]['release_previous'])
        self.assertIsNone(self.calls([ZERO,JAL,(2<<26)|(0x2000>>2)])[0]['release_previous'])

    def test_multiple_ranges_do_not_share_values(self):
        result = tool.inventory(Image([ZERO,0,JAL,0]), [(0x1000,0x1008),(0x1008,0x1010)])
        self.assertIsNone(result['calls'][0]['release_previous'])
        text = str(result)
        self.assertNotIn('instruction_word',text)
        self.assertNotIn('bytes',result)

    def test_unmodeled_mmi_clobber_and_syscall_do_not_preserve_t1(self):
        for instruction in ((28<<26)|(9<<11),(9<<11)|24,12):
            self.assertIsNone(self.calls([ZERO,instruction,0,JAL,0])[0]['release_previous'])


if __name__ == '__main__':
    unittest.main()
