import importlib.util
import json
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location('r102_room_observation', Path(__file__).resolve().parents[2] / 'tools/r102_room_observation.py')
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


def row(tick=1, completed=True):
    return dict(tick=tick, room=0x102, completed=completed, room_known=completed,
                epoch=2 if completed else None, defeats=0 if completed else None,
                dead2=False if completed else None, dead16=False if completed else None,
                door_bit29=False if completed else None, area15_known=False, area15_inside=None)


def feed(observer, record, phase=0, frontier='00000000', state_tick=None):
    observer.feed(module.TAG + json.dumps(record))
    observer.feed('QA_NATIVE_STATE ' + json.dumps(dict(tick=record['tick'] if state_tick is None else state_tick,
                                                     room=record['room'], phase=phase, frontier=frontier)))


class ObservationTest(unittest.TestCase):
    def test_true_zero_and_independent_area_unknown(self):
        o = module.prepare([1, 2], 2, [])
        feed(o, row())
        r = row(2); r.update(area15_known=True, area15_inside=False)
        feed(o, r)
        result = module.finalize(o, 2)['r102_room_observation']
        self.assertEqual(result['last']['defeats'], 0)
        self.assertIs(result['last']['dead16'], False)
        self.assertEqual(result['unknown']['area15_inside'], 1)

    def test_partial_null_is_not_zero(self):
        o = module.prepare([1, 4], 4, [])
        feed(o, row(1, False), phase=1, frontier='00208F34')
        self.assertIsNone(module.finalize(o, 1)['r102_room_observation']['last']['defeats'])
        with self.assertRaises(ValueError):
            r = row(1, False); r['defeats'] = 0
            feed(module.prepare([1, 4], 4, []), r, phase=1, frontier='00208F34')

    def test_gap_offset_and_missing_tail(self):
        with self.assertRaises(ValueError):
            feed(module.prepare([1, 3], 3, []), row(2))
        o = module.prepare([1, 3], 3, []); feed(o, row())
        with self.assertRaises(ValueError):
            feed(o, row(3))
        o = module.prepare([1, 3], 3, []); feed(o, row())
        with self.assertRaises(ValueError):
            module.finalize(o, 3)

    def test_native_alignment_partial_and_boolean_types(self):
        with self.assertRaises(ValueError):
            feed(module.prepare([1, 1], 1, []), row(), state_tick=2)
        with self.assertRaises(ValueError):
            feed(module.prepare([1, 1], 1, []), row(), phase=1, frontier='00208F34')
        with self.assertRaises(ValueError):
            r = row(); r['dead2'] = 0
            feed(module.prepare([1, 1], 1, []), r)

    def test_disabled_and_cap(self):
        o = module.prepare(None, 1, []); o.feed('QA_R102_ROOM_POST invalid')
        self.assertEqual(module.finalize(o), {})
        o = module.prepare([1, 1], 1, []); feed(o, row())
        self.assertEqual(module.finalize(o, 1)['r102_room_observation']['count'], 1)

    def test_owner_and_completed_are_independent(self):
        command = ['probe']
        o = module.prepare([1, 1], 3, command)
        self.assertEqual(command, ['probe', '--observe-r102-room', '1', '1'])
        self.assertEqual(o.request, {'first_tick': 1, 'last_tick': 1})
        r = row(); r.update(completed=False, dead2=None)
        with self.assertRaises(ValueError):
            feed(o, r, phase=1, frontier='00208F34')
        with self.assertRaises(ValueError):
            r = row(); r['epoch'] = 0
            feed(module.prepare([1, 1], 1, []), r)
        # Complete scheduler ticks do not imply a current R102 owner.
        r = row(1, False); r.update(completed=True, room=0x103)
        o = module.prepare([1, 1], 1, []); feed(o, r)
        self.assertIsNone(module.finalize(o, 1)['r102_room_observation']['last']['defeats'])
        with self.assertRaises(ValueError):
            r = row(); r.update(area15_known=False, area15_inside=False)
            feed(module.prepare([1, 1], 1, []), r)

    def test_limits_early_stop_and_streaming_counts(self):
        with self.assertRaises(ValueError):
            module.prepare([1, 3], 2, [])
        o = module.prepare([2, 4], 4, [])
        o.feed('QA_NATIVE_STATE ' + json.dumps(dict(tick=1, room=0x102, phase=0, frontier='00000000')))
        self.assertEqual(module.finalize(o, 1)['r102_room_observation']['count'], 0)
        o = module.prepare([1, 4], 4, [])
        feed(o, row())
        feed(o, row(2, False), phase=1, frontier='00208F34')
        result = module.finalize(o, 2)['r102_room_observation']
        self.assertEqual(result['count'], 2)
        self.assertEqual(result['changes']['ticks'], 1)
        self.assertEqual(result['unknown']['defeats'], 1)
        self.assertFalse(hasattr(o, 'rows'))
        with self.assertRaises(ValueError):
            module.finalize(o, 1)
        o = module.prepare([1, 1], 1, []); feed(o, row())
        o.feed('QA_NATIVE_STATE ' + json.dumps(dict(tick=2, room=0x102, phase=0, frontier='00000000')))
        with self.assertRaises(ValueError):
            module.finalize(o, 2)


if __name__ == '__main__':
    unittest.main()
