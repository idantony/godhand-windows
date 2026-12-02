import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location("display_field_schedule", Path(__file__).resolve().parents[2] / "tools/display_field_schedule.py")
FIELD = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(FIELD)
# Actual provider observations in warm-display-field-dec03/accepted/field-device.log.
DONOR = '\n'.join('NATIVE_DISPLAY_FIELD ' + json.dumps(r) for r in (
    dict(status=0, source='dwm-desktop-native-mapping', before=2, after=5, parity=1,
         qpc_before_vblank=1560192310446, qpc_vblank=1560192477110, rate_numerator=10000000, rate_denominator=55556),
    dict(status=0, source='dwm-desktop-native-mapping', before=6, after=8, parity=0,
         qpc_before_vblank=1560192477110, qpc_vblank=1560192643776, rate_numerator=10000000, rate_denominator=55556)))


class FieldTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.donor = self.root / 'donor.log'
        self.donor.write_text(DONOR)

    def test_both_real_phases_readback_and_exact_context(self):
        for phase in (0, 1):
            tape = self.root / f'{phase}.txt'
            FIELD.extract(self.donor, tape, 10801, 1, phase)
            command = ['probe', 'iso', 'codec', 'card', '10802']
            meta = FIELD.prepare(False, tape, self.root, command)
            sample = dict(meta['display_refresh']['planned'][0], source=2, status=0, mode='recorded-dwm')
            latch = dict(sample, native_parity=phase, work214=phase)
            end = dict(mode='recorded-dwm', consumed=1, planned=1, source_log_sha256=meta['display_refresh']['source_log_sha256'])
            def write():
                (self.root / 'stderr.log').write_text('\n'.join(prefix + json.dumps(row) for prefix, row in (
                    ('QA_DISPLAY_REFRESH_SAMPLE ', sample), ('NATIVE_DISPLAY_FIELD_LATCH ', latch), ('QA_DISPLAY_REFRESH_END ', end))))
            write()
            self.assertEqual(FIELD.verify(self.root, meta)['display_refresh']['status'], 'matched')
            latch['work214'] ^= 1
            write()
            with self.assertRaisesRegex(ValueError, 'readback'):
                FIELD.verify(self.root, meta)
            latch['work214'] = phase
            sample['tick'] += 1
            write()
            with self.assertRaises(ValueError):
                FIELD.verify(self.root, meta)

    def test_no_implicit_inheritance_and_mutual_exclusion(self):
        command = ['probe', 'iso', 'codec', 'card', '10', '--raw-r200-tape', 'pad', '--qa-refresh-native']
        self.assertEqual(FIELD.prepare(False, None, self.root, command), {})
        self.assertNotIn('--qa-refresh-native', command)
        meta = FIELD.prepare(True, None, self.root, command)
        self.assertEqual(command[-1], '--qa-refresh-native')
        self.assertIn('new local', meta['display_refresh']['origin'])
        with self.assertRaises(ValueError):
            FIELD.prepare(True, self.donor, self.root, command)

    def test_unknown_origin_or_stalled_counters_not_promoted(self):
        self.donor.write_text(DONOR.replace('dwm-desktop-native-mapping', 'historical-pad'))
        with self.assertRaisesRegex(ValueError, 'No actual'):
            FIELD.extract(self.donor, self.root / 'bad.txt', 10801, 1, 0)
        self.donor.write_text(DONOR.replace('"after": 8', '"after": 6'))
        with self.assertRaisesRegex(ValueError, 'No actual'):
            FIELD.extract(self.donor, self.root / 'bad.txt', 10801, 1, 0)

    def test_missing_consumption_cannot_verify(self):
        tape = self.root / 'sample.txt'
        FIELD.extract(self.donor, tape, 10801, 1, 0)
        meta = FIELD.prepare(False, tape, self.root, [])
        end = dict(mode='recorded-dwm', consumed=0, planned=1, source_log_sha256=meta['display_refresh']['source_log_sha256'])
        (self.root / 'stderr.log').write_text('QA_DISPLAY_REFRESH_END ' + json.dumps(end))
        with self.assertRaisesRegex(ValueError, 'unconsumed'):
            FIELD.verify(self.root, meta)
