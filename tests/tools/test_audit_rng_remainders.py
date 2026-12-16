from pathlib import Path
import runpy
import struct
import tempfile
import unittest


audit = runpy.run_path(str(Path(__file__).resolve().parents[2] /
                      'tools/audit-rng-remainders.py'))
scan = audit['scan']


def find(*ops):
    return list(scan(struct.pack('<' + 'I' * len(ops), *ops), 0x1000, 0x4000))


class TestDivisionAudit(unittest.TestCase):
    call = (3 << 26) | (0x4000 >> 2)
    set_three = (9 << 26) | (3 << 16) | 3
    divu = (2 << 21) | (3 << 16) | 27
    mfhi = (5 << 11) | 16

    def test_unsigned_and_signed(self):
        for signed in (False, True):
            row, = find(self.call, 0, self.set_three, self.divu - signed, 0, self.mfhi)
            self.assertEqual(row, dict(call=0x1000, division=0x100c, signed=signed, dividend=2,
                                       divisor=3, immediate=3, remainder=0x1014, direct_return=True))

    def test_do_not_certify_unrelated_division_or_later_remainder(self):
        self.assertFalse(find(self.call, 0, self.call + 1, 0, self.divu, self.mfhi))
        row, = find(self.call, 0, self.set_three - (1 << 16), self.divu, self.mfhi)
        self.assertFalse(row['direct_return'])
        row, = find(self.call, 0, self.divu + (1 << 21), self.mfhi)
        self.assertFalse(row['direct_return'])
        row, = find(self.call, 0, self.divu, self.divu, self.mfhi)
        self.assertIsNone(row['remainder'])

    def test_delay_slot_constant_is_only_preserved_for_saved_registers(self):
        row, = find(self.call, self.set_three, self.divu, self.mfhi)
        self.assertIsNone(row['immediate'])
        row, = find(self.call, self.set_three + (13 << 16), self.divu + (13 << 16), self.mfhi)
        self.assertEqual(row['immediate'], 3)

    def test_source_disagreement_is_an_error(self):
        rows = find(self.call, 0, self.set_three, self.divu, self.mfhi)
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'example.c'
            good = 'draw % 3u /* 00100C DIVU */'
            path.write_text(good)
            self.assertEqual(len(audit['check_annotations'](rows, [path])), 1)
            for bad in ('3', '5u', '3u /* 001010 DIVU */'):
                path.write_text(good.replace('3u', bad))
                with self.assertRaises(ValueError):
                    audit['check_annotations'](rows, [path])
