import hashlib
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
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

    def test_no_card_replaces_intro_pair_before_first_wave(self):
        rows = self.bosses(1, 618, 618, 1)
        rows += [self.wave(2, 'wave_begin', None, -1, 0)]
        rows += self.bosses(2, 618, 618, 1, handles=(181, 182))
        rows += self.bosses(3, 0, 0, 9, handles=(181, 182))
        rows += self.bosses(4, 5, 5, 9, handles=(182, 181))
        self.write_case(rows, verified=False)
        result = dict(ticks=4, frontier='00000000', room='0103')
        (self.case / 'stdout.log').write_text(json.dumps(result))
        (self.case / 'launch.json').write_text('{}')
        def digest(filename):
            return hashlib.sha256((self.case / filename).read_bytes()).hexdigest()
        receipt = dict(status='observed', terminal=result, launch_sha256=digest('launch.json'),
                       stdout_sha256=digest('stdout.log'), stderr_sha256=digest('stderr.log'),
                       cleanup_complete=True, input_identity_unchanged=True, absent_card_remained_absent=True,
                       strict_prefix_matched=True, selected_prefix_matched=True)
        (self.case / 'verification.json').write_text(json.dumps(receipt))
        summary, = arena.batch_summary([self.case])
        self.assertEqual(summary['integrity'], 'observed')
        self.assertIsNone(summary['matched_input_state_ticks'])
        self.assertEqual(summary['handles_by_stamp'], [181, 182])
        self.assertEqual(summary['bosses_by_stamp']['1']['first_zero_hp']['tick'], 3)
        self.assertEqual(arena.summarize(self.case)['room_epochs'][0]['boss_hp']['handle_mismatches'], 1)
        (self.case / 'stdout.log').write_text('{}')
        self.assertEqual(arena.summarize(self.case)['integrity']['status'], 'failed')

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

    def heated(self, tick, player=8, a=5, b=9, mode=0, current=0x42f00000, **kwargs):
        rows = self.bosses(tick, a, b, player, **kwargs)
        rows[2][1]['resources'] = dict(known=True, heat=dict(max_bits=0x42f00000, current_bits=current, mode=mode))
        return rows

    def test_heat_and_before_drop_use_actual_frame_even_when_hp_is_unchanged(self):
        rows = self.heated(1, current=0x42700000) + self.heated(2)
        rows += self.heated(3, 1, 4, mode=1) + self.heated(4, 1, 0, mode=1)
        rows += self.heated(5, 0, 0, 0)
        self.write_case(rows)
        epoch = arena.summarize(self.case)['room_epochs'][0]
        hp = epoch['boss_hp']
        self.assertEqual([v['tick'] for v in hp['changes']], [1, 3, 4, 5])
        self.assertEqual(hp['changes'][0]['heat'], dict(max=120, current=60, mode=0))
        self.assertEqual(hp['first_full_heat']['tick'], 2)
        self.assertEqual(hp['first_heat_activation']['tick'], 3)
        first, zero = hp['player_hp_drops']
        self.assertEqual(first['before'], hp['first_full_heat'])
        self.assertEqual(first['after'], hp['first_heat_activation'])
        self.assertEqual(first['before']['comparison_coverage'], 'matched_prefix')
        self.assertEqual(first['after']['comparison_coverage'], 'observed_extension')
        self.assertEqual(hp['minimum_total_all_alive'], first['after'])
        self.assertEqual(hp['minimum_total_player_alive'], zero['before'])
        self.assertEqual(hp['minimum_total'], zero['after'])
        self.assertIsNone(epoch['both_bosses_dead'])

    def test_unknown_and_invalid_meters_do_not_invalidate_hp_or_borrow_heat(self):
        for field, values in [('known', [1, False, None]), ('heat', [None, {}, []]),
                              ('max_bits', [0, -1, 1 << 32, True, 0x7f800000, 0xff800000, 0x7fc00000]),
                              ('current_bits', [None, True, -1, 1 << 32, 0xbf800000, 0x42f00001, 0x7fc00000]),
                              ('mode', [None, False, 1.0, 2, -1])]:
            for value in values:
                with self.subTest(field=field, value=value):
                    bad = self.heated(2, 7, a=1)
                    r = bad[2][1]['resources']
                    (r if field in r else r['heat'])[field] = value
                    self.write_case(self.heated(1, current=0) + bad + self.heated(3, mode=1))
                    hp = arena.summarize(self.case)['room_epochs'][0]['boss_hp']
                    self.assertEqual(hp['minimum_total_player_alive']['tick'], 2)
                    self.assertIsNone(hp['minimum_total_player_alive']['heat'])
                    self.assertIsNone(hp['first_full_heat'])
                    self.assertIsNone(hp['first_heat_activation'])

    def test_no_drop_or_activation_across_missing_or_replaced_roster(self):
        for issue in ('missing', 'wrong_handle', 'no_roster', 'other_room', 'other_epoch', 'duplicate', 'unfinished'):
            with self.subTest(issue=issue):
                middle = self.heated(2, player=1, mode=1)
                if issue == 'missing':
                    middle = []
                elif issue == 'wrong_handle':
                    middle[0][1]['handle'] = 81
                elif issue == 'no_roster':
                    del middle[2]
                elif issue == 'other_room':
                    middle[3][1]['room'] = 258
                elif issue == 'other_epoch':
                    middle = self.heated(2, player=1, mode=1, epoch=3)
                elif issue == 'duplicate':
                    middle.insert(2, middle[2])
                else:
                    middle[3][1]['phase'] = 1
                self.write_case(self.heated(1) + middle + self.heated(3, player=1, mode=1))
                for epoch in arena.summarize(self.case)['room_epochs']:
                    hp = epoch['boss_hp']
                    self.assertIsNone(hp['first_heat_activation'])
                    self.assertEqual(hp['player_hp_drops'], [])

    def test_batch_cli_keeps_epochs_cases_and_absent_evidence_separate(self):
        self.write_case(self.heated(1, a=1, b=20) + self.heated(2, 0, a=0, b=0)
                        + self.heated(3, a=12, b=2, epoch=3))
        second = self.case / 'second'
        second.mkdir()
        first, self.case = self.case, second
        self.write_case(self.bosses(1, 0, 0, 0))
        command = [sys.executable, '-B', str(ROOT / 'tools/summarize-r103-arena.py')]
        a, b, zero, missing = json.loads(subprocess.check_output(command + ['--batch', first, second, second / 'missing']))
        self.assertEqual(a['minimum_total_player_alive']['total_hp'], 21)
        self.assertEqual(a['matched_input_state_ticks'], [1, 2])
        self.assertEqual(a['before_player_hp_drops'], [1])
        self.assertEqual(a['first_drop_to_zero_tick'], 2)
        self.assertEqual(b['minimum_total_player_alive']['total_hp'], 14)
        self.assertEqual(b['room_epoch'], 3)
        self.assertEqual(zero['room_epoch'], 2)
        self.assertIsNone(zero['minimum_total_player_alive'])
        self.assertIsNone(zero['first_drop_to_zero_tick'])
        self.assertIsNone(missing['room_epoch'])
        self.assertIsNone(missing['matched_input_state_ticks'])
        self.assertIsNone(missing['before_player_hp_drops'])
        self.assertEqual(json.loads(subprocess.check_output(command + [first])), arena.summarize(first))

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

    def poll(self, stamp, known, dead, both, clock, epoch=2):
        tag, row = self.wave(epoch, stamp=stamp, dead=bool(dead & (1 << stamp)))
        row.update(frame_clock=clock, known_stamps_mask=known, dead_stamps_mask=dead, both_bosses_dead=both)
        return tag, row

    def test_batch_zero_and_confirmed_polls_have_independent_clocks_and_coverage(self):
        rows = self.bosses(1, 2, 10, 2) + self.bosses(2, 0, 10, 2)
        rows += [('QA_R200_APPLIED', '2 0'), self.poll(0, 253, 253, None, 95), self.poll(1, 255, 253, False, 95)]
        rows += self.bosses(3, 0, 10, 2) + self.bosses(4, 0, 0, 52)
        self.write_case(rows)
        summary, = arena.batch_summary([self.case])
        self.assertEqual(summary['integrity'], 'verified')
        first, second = summary['bosses_by_stamp'].values()
        self.assertEqual(first['first_zero_hp'], dict(tick=2, comparison_coverage='matched_prefix'))
        self.assertEqual(first['first_dead_poll_true'], dict(tick=3, frame_clock=95, comparison_coverage='observed_extension'))
        self.assertEqual(second['first_zero_hp']['tick'], 4)
        self.assertIsNone(second['first_dead_poll_true'])
        self.assertIsNone(summary['first_all_dead'])
        self.write_case(rows + [('QA_R200_APPLIED', '4 0'), self.poll(1, 255, 255, True, 97), self.state(5)])
        finished, = arena.batch_summary([self.case])
        self.assertEqual(finished['first_all_dead'], dict(tick=5, frame_clock=97, comparison_coverage='observed_extension'))
        self.assertEqual(finished['bosses_by_stamp']['1']['first_dead_poll_true'], finished['first_all_dead'])

    def test_batch_poll_without_hp_or_new_input_does_not_reuse_ticks_or_other_epochs(self):
        self.write_case([('QA_R200_APPLIED', '0 0'), self.poll(0, 253, 253, None, 67), self.state(1),
                         self.poll(1, 254, 254, None, 0, epoch=3), self.state(2)], verified=False)
        a, b = arena.batch_summary([self.case])
        self.assertEqual(a['integrity'], 'unverified')
        self.assertIsNone(a['bosses_by_stamp']['0']['first_zero_hp'])
        self.assertIsNone(a['bosses_by_stamp']['1']['first_dead_poll_true'])
        self.assertIsNone(b['bosses_by_stamp']['0']['first_dead_poll_true'])
        self.assertEqual(b['bosses_by_stamp']['1']['first_dead_poll_true'],
                         dict(tick=None, frame_clock=0, comparison_coverage='tick_unassigned'))
        self.assertIsNone(a['first_all_dead'])
        self.assertIsNone(b['first_all_dead'])

    def test_reinforcements_and_return_jump_are_distinct_from_boss_hp(self):
        ready = self.wave(2, 'reinforcements_ready', None, -1, 4)
        rows = [ready, self.poll(0, 255, 255, True, 30), self.poll(8, 511, 511, True, 31)]
        rows += [self.poll(9, 1023, 511, True, 32), self.state(1)]
        self.write_case(rows)
        partial, = arena.batch_summary([self.case])
        self.assertIsNone(partial['first_all_dead'])
        self.assertIsNone(partial['return_jump_enabled'])
        final = self.poll(9, 1023, 1023, True, 33)
        final[1]['six_registered'] = 6
        jump = self.wave(2, 'return_jump_enabled', None, -1)
        jump[1].update(frame_clock=110, known_stamps_mask=1023, dead_stamps_mask=1023,
                       both_bosses_dead=True, six_registered=6)
        self.write_case(rows + [final, jump, self.state(2)])
        complete, = arena.batch_summary([self.case])
        self.assertEqual(complete['first_all_dead']['frame_clock'], 33)
        self.assertEqual(complete['return_jump_enabled']['frame_clock'], 110)
        self.assertEqual(arena.summarize(self.case)['room_epochs'][0]['six_registered'], 6)
        for stamp, mask in ((10, 0x7ff), (10, 0x3ff), (9, 0x7ff)):
            with self.assertRaises(ValueError):
                arena.validate_wave_event(self.poll(stamp, mask, mask, True, 50)[1])

    def test_batch_requires_both_masks_and_explicit_true_in_one_record(self):
        for known, dead, both in [(3, 3, True), (255, 3, True), (255, 255, None),
                                  (None, 255, True), (255, None, True)]:
            with self.subTest(known=known, dead=dead, both=both):
                tag, row = self.poll(0, 255, 255, True, 32)
                row.update(known_stamps_mask=known, dead_stamps_mask=dead, both_bosses_dead=both)
                self.write_case([(tag, row), self.state(1)])
                summary, = arena.batch_summary([self.case])
                self.assertIsNone(summary['first_all_dead'])

    def test_batch_rejects_invalid_or_contradictory_poll(self):
        for field, value in [('known_stamps_mask', 253), ('dead_stamps_mask', 252), ('dead_stamps_mask', 511),
                             ('stamp', False), ('dead', False), ('frame_clock', True), ('frame_clock', 1 << 32),
                             ('both_bosses_dead', 1), ('both_bosses_dead', False), ('six_registered', 5)]:
            with self.subTest(field=field, value=value):
                tag, row = self.poll(1, 255, 255, True, 32)
                row[field] = value
                self.write_case([(tag, row)] + self.bosses(1, 0, 0, 2))
                summary, = arena.batch_summary([self.case])
                self.assertEqual(summary['integrity'], 'failed')
                self.assertIsNone(summary['first_all_dead'])
                self.assertIsNone(summary['bosses_by_stamp']['1']['first_dead_poll_true'])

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
