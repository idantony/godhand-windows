import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[2] / 'tools' / 'compare-r100-west-samples.py'
SPEC = importlib.util.spec_from_file_location('west_compare', SCRIPT)
M = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(M)

def gate(tick):
    return dict(tick=tick, sample_phase='post_tick', counter=0, flagged=0, alive=0,
                at10_flags=0, defeated=0, scenario=0, battle_stage=0, spawn_index=0,
                tail_stage=0, frontier=0, doors=[],
                h03_collision={'known': 1, 'triangle_count': 0, 'disabled_count': 0})

class ComparisonTests(unittest.TestCase):

    def test_empty_logs_and_unknown_known_bits(self):
        empty = self.read([])
        self.assertFalse(M.compare(empty, empty)['equal'])
        self.assertEqual(M.compare(empty, empty, 9)['records'][0]['status'], 'absent')
        row = gate(1)
        row['h03_collision']['known'] = 0
        samples = self.read([(M.GATE, row)])
        self.assertFalse(M.compare(samples, samples)['equal'])
        self.assertIn('unknown', M.compare(samples, samples)['records'][0]['statuses'])

    def test_measurement_types_and_required_actor_fields(self):
        for value in (True, -1, 1.0, '0'):
            row = gate(1)
            row['counter'] = value
            with self.subTest(value=value), self.assertRaises(ValueError):
                self.read([(M.GATE, row)])
        actor = dict(tick=1, sample_phase='post_tick', slot=0, stamp=0)
        with self.assertRaises(ValueError):
            self.read([(M.GATE, gate(1)), (M.ACTOR, actor)])

    def test_unknown_door_geometry_and_empty_door_coverage(self):
        row = gate(1)
        row['doors'] = [dict(name='gate00', handle=0, state=0, flags5a0=0, flags5b8=0, flags620=0, yaw_bits=0, target_yaw_bits=0, geometry_known=0, geometry_complete=0, box_present=0)]
        samples = self.read([(M.GATE, row)])
        self.assertIn('unknown', M.compare(samples, samples)['records'][0]['statuses'])
        empty_doors = self.read([(M.GATE, gate(1))])
        result = M.compare(empty_doors, empty_doors)
        self.assertTrue(result['equal'])
        self.assertEqual(result['records'][0]['door_coverage'], {'left': [], 'right': []})

    def read(self, rows):
        with tempfile.TemporaryDirectory() as folder:
            p = Path(folder) / 'log'
            p.write_text(''.join((tag + ' ' + json.dumps(row) + '\n' for (tag, row) in rows)), encoding='utf-8')
            return M.load(p)

    def test_equal_sparse_gaps_and_requested_absence(self):
        x = self.read([(M.GATE, gate(1)), (M.GATE, gate(33))])
        self.assertTrue(M.compare(x, x)['equal'])
        self.assertEqual(M.compare(x, x, 2)['records'][0]['status'], 'absent')

    def test_legacy_rejected(self):
        row = gate(1)
        del row['sample_phase']
        with self.assertRaisesRegex(ValueError, 'legacy'):
            self.read([(M.GATE, row)])

    def test_null_zero_and_both_unknown(self):
        a = self.read([(M.GATE, gate(1))])
        row = gate(1)
        row['counter'] = None
        b = self.read([(M.GATE, row)])
        self.assertEqual(M.compare(a, b)['records'][0]['issues'][0]['status'], 'unknown')
        self.assertFalse(M.compare(b, b)['equal'])

    def test_absent_actor_and_real_difference(self):
        actor = dict(tick=1, sample_phase='post_tick', slot=0, stamp=0, hp=0, kind=514, state=0, flag614=0, position=[0, 0, 0])
        a = self.read([(M.GATE, gate(1)), (M.ACTOR, actor)])
        b = self.read([(M.GATE, gate(1))])
        self.assertEqual(M.compare(a, b)['records'][0]['issues'][0]['status'], 'absent')
        changed = dict(actor, hp=1)
        b = self.read([(M.GATE, gate(1)), (M.ACTOR, changed)])
        self.assertEqual(M.compare(a, b)['records'][0]['issues'][0]['status'], 'different')

    def test_identity_not_ordinal_and_adjacency(self):
        a = dict(tick=1, sample_phase='post_tick', slot=0, stamp=1, hp=0, kind=514, state=0, flag614=0, position=[0, 0, 0])
        b = dict(a, slot=1, stamp=2)
        x = self.read([(M.GATE, gate(1)), (M.ACTOR, a), (M.ACTOR, b)])
        y = self.read([(M.GATE, gate(1)), (M.ACTOR, b), (M.ACTOR, a)])
        self.assertTrue(M.compare(x, y)['equal'])
        with self.assertRaisesRegex(ValueError, 'adjacent'):
            self.read([(M.GATE, gate(1)), (M.ACTOR, dict(a, tick=2))])

    def test_union_missing_sample_and_field(self):
        a = self.read([(M.GATE, gate(1))])
        b = self.read([(M.GATE, gate(2))])
        self.assertEqual([r['status'] for r in M.compare(a, b)['records']], ['absent', 'absent'])
        self.assertEqual(M.fields({'x': 0}, {})[0]['status'], 'absent')
        self.assertEqual(M.fields(0, False)[0]['status'], 'different')
if __name__ == '__main__':
    unittest.main()
