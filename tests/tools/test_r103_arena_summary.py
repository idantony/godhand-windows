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
    def bosses(tick, a, b, player, epoch=2, handles=(79, 80)):
        common = dict(tick=tick, room=259, room_epoch=epoch)
        return [('NATIVE_ENEMY_STATE', dict(common, handle=handles[i], kind=0x204,
                dependency=0x214 + i, stamp=i, hp=(a, b)[i])) for i in (0, 1)] + [
            ('NATIVE_ENEMY_ROSTER', dict(common, count=2, status=0)),
            ('QA_NATIVE_STATE', dict(tick=tick, room=259, phase=0, frontier='00000000', player=[player]))]

    def test_hp_changes_and_first_simultaneous_minimum(self):
        rows = self.bosses(1, 5, 10, 8)
        rows[:2] = reversed(rows[:2])
        rows[2][1]['count'] = 3
        rows.insert(2, ('NATIVE_ENEMY_STATE', dict(rows[0][1], stamp=5, dependency=0x20a, handle=83, hp=0)))
        rows += self.bosses(2, 5, 10, 8) + self.bosses(3, 5, 10, 7)
        rows += self.bosses(4, 8, 1, 6) + self.bosses(5, 9, 0, 0)
        rows += self.bosses(6, 20, 20, 10, epoch=3, handles=(178, 179))
        self.write_case(rows)
        result = arena.summarize(self.case)
        first, retry = result['room_epochs']
        hp = first['boss_hp']
        self.assertEqual(hp['handles_by_stamp'], [79, 80])
        self.assertEqual(hp['samples'], 5)
        self.assertEqual([v['tick'] for v in hp['changes']], [1, 3, 4, 5])
        self.assertEqual(hp['changes'][0]['comparison_coverage'], 'matched_prefix')
        self.assertEqual(hp['minimum_total'], dict(tick=4, total_hp=9, stamp0_hp=8, stamp1_hp=1,
                                                   player_hp=6, comparison_coverage='observed_extension'))
        self.assertEqual([v['tick'] for v in hp['minimum_by_stamp'].values()], [1, 5])
        self.assertIsNone(first['both_bosses_dead'])
        self.assertEqual(retry['boss_hp']['minimum_total']['total_hp'], 40)
        self.assertEqual(retry['boss_hp']['handles_by_stamp'], [178, 179])

    def test_invalid_or_partial_samples_never_lower_hp(self):
        for index, field, value in [
                (0, 'room_epoch', 3), (0, 'room', 258), (0, 'tick', 9), (0, 'handle', 80),
                (0, 'handle', 0), (0, 'kind', 0x202), (0, 'dependency', 0x215), (0, 'stamp', False),
                (1, 'stamp', 0), (1, 'hp', -1), (1, 'hp', True), (1, 'hp', 65536),
                (2, 'count', 1), (2, 'status', 1), (2, 'status', False), (2, 'room_epoch', 0),
                (3, 'phase', 1), (3, 'phase', False), (3, 'frontier', '0023E6B0'), (3, 'room_epoch', 3),
                (3, 'player', None), (3, 'player', []), (3, 'player', [False]), (3, 'player', [-1])]:
            with self.subTest(index=index, field=field, value=value):
                bad = self.bosses(2, 0, 0, 0)
                bad[index][1][field] = value
                self.write_case(self.bosses(1, 10, 11, 8) + bad + self.bosses(3, 9, 11, 7))
                hp = arena.summarize(self.case)['room_epochs'][0]['boss_hp']
                self.assertEqual([v['tick'] for v in hp['changes']], [1, 3])
                self.assertEqual(hp['minimum_total']['total_hp'], 20)

    def test_missing_or_duplicate_evidence_and_handle_replacement(self):
        for index in range(4):
            with self.subTest(index=index):
                for duplicate in (True, False):
                    rows = self.bosses(1, 0, 0, 0)
                    if duplicate:
                        rows.insert(index, rows[index])
                    else:
                        rows.pop(index)
                    self.write_case(rows + self.bosses(2, 8, 8, 2))
                    hp = arena.summarize(self.case)['room_epochs'][0]['boss_hp']
                    self.assertEqual(hp['first_tick'], 2)
        self.write_case(self.bosses(1, 8, 8, 2) + self.bosses(2, 0, 0, 0, handles=(80, 79)))
        hp = arena.summarize(self.case)['room_epochs'][0]['boss_hp']
        self.assertEqual(hp['handle_mismatches'], 1)
        self.assertEqual(hp['last_tick'], 1)
        self.assertEqual(hp['minimum_total']['total_hp'], 16)

    def test_ambiguous_actor_and_zero_hp_do_not_infer_death(self):
        for stamp in (0, 3):
            rows = self.bosses(1, 0, 0, 0)
            rows[2][1]['count'] = 3
            rows.insert(2, ('NATIVE_ENEMY_STATE', dict(rows[0][1], handle=81, stamp=stamp)))
            self.write_case(rows)
            self.assertIsNone(arena.summarize(self.case)['room_epochs'][0]['boss_hp'])
        self.write_case(self.bosses(1, 0, 0, 0))
        epoch = arena.summarize(self.case)['room_epochs'][0]
        self.assertEqual(epoch['boss_hp']['minimum_total']['total_hp'], 0)
        self.assertIsNone(epoch['both_bosses_dead'])
        self.assertEqual(epoch['first_dead_poll_true'], {})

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
