import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

spec = importlib.util.spec_from_file_location('combat', Path(__file__).with_name('summarize-cpu-combat.py'))
combat = importlib.util.module_from_spec(spec)
spec.loader.exec_module(combat)


class SummaryTests(unittest.TestCase):
    def test_epoch_reuse_gap_and_absence_are_observations(self):
        with tempfile.TemporaryDirectory() as directory:
            case = Path(directory)
            lines = []
            for tick, epoch, hp, count in [(1, 3, 10, 1), (2, 3, 0, 1), (3, 3, None, 0),
                                           (5, 3, 8, 1), (6, 4, 20, 1)]:
                if hp is not None:
                    lines.append('NATIVE_ENEMY_STATE ' + json.dumps(dict(tick=tick, room=258, room_epoch=epoch, handle=7, stamp=2, hp=hp)))
                lines.append('NATIVE_ENEMY_ROSTER ' + json.dumps(dict(tick=tick, room=258, room_epoch=epoch, status=0, count=count)))
                lines.append('QA_NATIVE_STATE ' + json.dumps(dict(tick=tick, room=258, player=[100], frontier='00000000')))
            (case / 'stderr.log').write_text('\n'.join(lines))
            result = combat.summarize(case)
            events = result['room_epochs'][0]['events']
            self.assertEqual([e['hp'] for e in events if e['observation'] == 'enemy_hp'], [10, 0, 8])
            self.assertEqual([e['tick'] for e in events if e['observation'] == 'absence_observed'], [3])
            self.assertFalse(any(e['observation'] == 'appearance_observed' for e in events))
            self.assertIsNone(result['room_epochs'][1]['events'][0]['previous_hp'])
            self.assertIsNone(result['cap_reached'])

    def test_missing_incomplete_and_malformed_do_not_infer_absence(self):
        with tempfile.TemporaryDirectory() as directory:
            case = Path(directory)
            (case / 'stderr.log').write_text('\n'.join([
                'NATIVE_ENEMY_STATE {"tick":1,"room":258,"room_epoch":3,"handle":7,"stamp":2,"hp":10}',
                'NATIVE_ENEMY_ROSTER {"tick":1,"room":258,"room_epoch":3,"status":0,"count":1}',
                'NATIVE_ENEMY_ROSTER {"tick":2,"room":258,"room_epoch":3,"status":1,"count":0}',
                'QA_NATIVE_STATE {broken',
            ]))
            result = combat.summarize(case)
            self.assertEqual(result['malformed_records'], 1)
            self.assertFalse(any(e['observation'] == 'absence_observed'
                                 for g in result['room_epochs'] for e in g['events']))
            self.assertIsNone(result['terminal']['tick'])


if __name__ == '__main__':
    unittest.main()
