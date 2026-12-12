import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('arena_summary', ROOT / 'tools/summarize-r103-arena.py')
arena = importlib.util.module_from_spec(spec)
spec.loader.exec_module(arena)


class ArenaSummaryTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.case = Path(self.temp.name)

    def write_case(self, records, verified=True):
        text = ''.join(tag + ' ' + (value if isinstance(value, str) else json.dumps(value)) + '\n' for tag, value in records)
        trace = text.encode()
        (self.case / 'stderr.log').write_bytes(trace)
        comparison = {'status': 'matched', 'from_tick': 1, 'through_tick': 2, 'matched': {'raw': 2, 'state': 2}, 'explicitly_ignored_fields': []}
        body = json.dumps(comparison).encode()
        (self.case / 'comparison.json').write_bytes(body)
        if verified:
            terminal = [v for t, v in records if t == 'QA_NATIVE_STATE'][-1]
            verification = {'status': 'verified-prefix', 'trace_sha256': hashlib.sha256(trace).hexdigest(),
                'comparison_sha256': hashlib.sha256(body).hexdigest(), 'terminal': terminal}
            (self.case / 'verification.json').write_text(json.dumps(verification))

    @staticmethod
    def state(tick, hp=1):
        return 'QA_NATIVE_STATE', {'tick': tick, 'room': 259, 'frontier': '00000000', 'player': [hp]}

    @staticmethod
    def roster(tick, epoch):
        return 'NATIVE_ENEMY_ROSTER', {'tick': tick, 'room': 259, 'room_epoch': epoch}

    @staticmethod
    def wave(epoch, event='dead_poll', dead=True, stamp=2, wave=-1):
        return 'QA_R103_WAVE_TRACE', {'room_epoch': epoch, 'event': event, 'dead': dead,
            'stamp': stamp, 'wave': wave, 'frame_clock': 7, 'six_registered': None, 'both_bosses_dead': None}

    @staticmethod
    def wheel(tick, mode=2, command=14, disabled=None):
        return 'QA_R103_ROULETTE', {'tick': tick, 'mode': mode, 'phase': 0, 'count': 2,
            'cursor': 0, 'highlight': 1, 'choices': [7, 14], 'disabled': disabled or [0, 1],
            'command': command, 'confirmed': command, 'ui_resource_epoch': 77}

    def test_epoch_retry_death_and_roulette_dedup(self):
        rows = [('QA_R200_APPLIED', '0 0 0'), self.wave(5), self.wave(5), self.roster(1, 5), self.wheel(1), self.wheel(1), self.state(1, 0),
                ('QA_R200_APPLIED', '1 0 0'), self.wave(6, 'room_ready', None, -1), self.wave(6, 'wave_begin', None, -1, 0),
                self.wave(6, dead=False), self.roster(2, 6), self.wheel(2), self.state(2)]
        self.write_case(rows)
        result = arena.summarize(self.case)
        self.assertEqual(result['integrity']['status'], 'verified')
        a, b = result['room_epochs']
        self.assertEqual(list(a['first_dead_poll_true']), ['2'])
        self.assertEqual(b['first_dead_poll_true'], {})
        self.assertIsNone(b['six_registered'])
        self.assertEqual(len(a['roulette_sessions'][0]['observations']), 1)
        self.assertEqual(a['roulette_sessions'][0]['confirmed_commands'], [14])
        self.assertEqual(a['roulette_sessions'][0]['observations'][0]['disabled'], [0, 1])
        self.assertFalse(a['roulette_sessions'][0]['last_command14_enabled'])
        self.assertEqual(a['roulette_sessions'][0]['observations'][0]['enabled_choices'], [7])
        self.assertEqual(a['first_dead_poll_true']['2']['comparison_coverage'], 'matched_prefix')
        self.assertEqual(b['wave_begin'][0]['wave'], 0)

    def test_missing_observations_no_hp_inference(self):
        self.write_case([self.state(1, 0), self.state(2, 0)])
        result = arena.summarize(self.case)
        self.assertEqual(result['room_epochs'], [])
        self.assertEqual(result['integrity']['status'], 'verified')

    def test_stale_trace_rejected_and_failure_kept(self):
        self.write_case([self.state(1), self.state(2)])
        with (self.case / 'stderr.log').open('a') as stream:
            stream.write('QA_R200_APPLIED 2 0\nNATIVE_FRONTIER {"pc":"12C0F8"}\n')
        result = arena.summarize(self.case)
        self.assertEqual(result['integrity']['status'], 'failed')
        self.assertEqual(result['failure_boundaries'][0]['tick'], 3)

    def test_same_epoch_multiple_wheel_sessions_and_missing_roster(self):
        self.write_case([self.roster(1, 5), self.wheel(1, 0, -1), self.state(1),
                         self.roster(2, 5), self.wheel(2), self.state(2), self.wheel(3)])
        result = arena.summarize(self.case)
        self.assertEqual(len(result['room_epochs'][0]['roulette_sessions']), 2)
        self.assertEqual(len(result['unassigned_roulette']), 1)

    def test_malformed_and_missing_files(self):
        self.assertEqual(arena.summarize(self.case)['integrity']['status'], 'unverified')
        (self.case / 'stderr.log').write_text('QA_R103_ROULETTE {"tick":1,"tick":2}\n')
        result = arena.summarize(self.case)
        self.assertEqual(result['malformed_records'], 1)
        self.assertEqual(result['integrity']['status'], 'failed')

    def test_zero_is_observed_not_unknown_and_extension_is_not_compared(self):
        wave = self.wave(6)[1]
        wave.update(six_registered=0, both_bosses_dead=False)
        self.write_case([self.state(1), self.state(2), ('QA_R200_APPLIED', '2 0'),
                         ('QA_R103_WAVE_TRACE', wave), self.roster(3, 6), self.wheel(3, disabled=[0, 0]), self.state(3)])
        result = arena.summarize(self.case)
        epoch = result['room_epochs'][0]
        self.assertEqual(epoch['six_registered'], 0)
        self.assertIs(epoch['both_bosses_dead'], False)
        self.assertEqual(epoch['first_dead_poll_true']['2']['comparison_coverage'], 'observed_extension')
        self.assertTrue(epoch['roulette_sessions'][0]['last_command14_enabled'])


if __name__ == '__main__':
    unittest.main()
