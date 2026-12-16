import json
from pathlib import Path
import runpy
import tempfile
import unittest


code = runpy.run_path(str(Path(__file__).resolve().parents[2] / 'tools/group-r100-replay-inputs.py'))
group = code['group']
digest = code['digest']


class TestReplayInputGroups(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def case(self, name, *, second=0, third=0, retry='retry', sound='waits',
             exe='build', ok=True, move=2):
        p = self.root / name
        p.mkdir()
        tape = ','.join(code['FIELDS']) + '\n'
        for tick, m, b in ((10, 1, 0), (11, 1, second), (12, move, third)):
            tape += f'{tick},{m},{b},0,0,0,0,1,0,0\n'
        (p / 'pad-tape.csv').write_text(tape)
        (p / 'retry-pad.txt').write_text(retry)
        (p / 'sound-exit-waits.txt').write_text(sound)
        launch = dict(driver_sha256='driver', static_inputs={}, game_over_retry=True,
                      sound_exit_extend=True, test_volume_percent=10, executable_sha256=exe,
                      retry_pad_sha256=digest(p / 'retry-pad.txt'), tape_sha256=digest(p / 'pad-tape.csv'),
                      sound_exit_schedule_sha256=digest(p / 'sound-exit-waits.txt'))
        (p / 'launch.json').write_text(json.dumps(launch))
        check = dict(launch_sha256=digest(p / 'launch.json'), timed_out=False, cleanup_complete=True,
                     input_identity_unchanged=True, absent_card_remained_absent=True,
                     strict_prefix_matched=True, selected_prefix_matched=ok)
        (p / 'verification.json').write_text(json.dumps(check))
        return p

    def test_keep_repeated_rows_and_first_future_change(self):
        a, b, c = self.case('a'), self.case('b', third=1), self.case('c', second=1)
        first, other = group([a, b, c], 1)['groups']
        self.assertEqual(first, dict(samples=2, cases=[str(a), str(b)], first_different_move=2))
        self.assertEqual(other['cases'], [str(c)])
        self.assertEqual(len(group([a, b, c], 2)['groups']), 3)

    def test_different_retry_media_or_build(self):
        paths = [self.case('a'), self.case('b', retry='other'), self.case('c', sound='other'),
                 self.case('d', exe='other')]
        self.assertEqual(len(group(paths, 1)['groups']), 4)

    def test_invalid_plans(self):
        clean = self.case('clean')
        changed = self.case('changed')
        (changed / 'retry-pad.txt').write_text('changed')
        for cases in ([], [changed], [self.case('bad', ok=False)], [clean, clean],
                      [self.case('gap', move=3)], [self.case('short', move=1)]):
            with self.assertRaises(ValueError):
                group(cases, 2)
