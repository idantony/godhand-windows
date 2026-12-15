import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from unittest.mock import patch


path = Path(__file__).resolve().parents[2] / 'tools' / 'replay-cpu-routes.py'
spec = importlib.util.spec_from_file_location('cpu_routes', path)
routes = importlib.util.module_from_spec(spec)
spec.loader.exec_module(routes)


class TestCpuRouteAcceptance(unittest.TestCase):
    def setUp(self):
        self.launch = {'command': ['probe.exe'], 'input_sha256': {'probe.exe': 'abc'}}
        self.verification = dict(status='replayed-evidence-only', recorded_movie_reads_match=True,
                                 input_identity_unchanged=True, absent_card_remained_absent=True,
                                 terminal=dict(ticks=9, frontier='1234', room='0100'))
        self.comparison = dict(right_covers_left_prefix=True, first_difference_by_field={},
                               left_samples=6, shared_updates=6, timeline_offsets={
                                   f: dict(initial=0, first_change=None) for f in ('scene', 'tick')})

    def check_moves(self):
        return routes.check_prefix('--pad-tape', None, self.launch, self.verification, self.comparison, 'abc')

    def test_records_observed_stop_and_only_credits_compared_updates(self):
        self.assertEqual(6, self.check_moves()['matched'])
        self.assertEqual(9, self.check_moves()['terminal_tick'])

    def test_successful_runner_with_gameplay_difference_fails(self):
        self.comparison['first_difference_by_field'] = {'hp': {'move': 2}}
        with self.assertRaisesRegex(ValueError, 'updates'):
            self.check_moves()

    def test_shifted_clock_and_late_drift_each_fail(self):
        for field in ('scene', 'tick'):
            for offset in (dict(initial=1, first_change=None), dict(initial=0, first_change={'move': 3})):
                with self.subTest(field=field, offset=offset):
                    self.comparison['timeline_offsets'][field] = offset
                    with self.assertRaisesRegex(ValueError, 'timing'):
                        self.check_moves()
            self.comparison['timeline_offsets'][field] = dict(initial=0, first_change=None)

    def test_different_executable_fails(self):
        self.launch['input_sha256']['probe.exe'] = 'other'
        with self.assertRaisesRegex(ValueError, 'identity'):
            self.check_moves()

    def test_plan_resolves_audio_reference_only_for_absent_card_routes(self):
        with tempfile.TemporaryDirectory() as directory:
            base = Path(directory).resolve()
            recording = base / 'recording'
            recording.mkdir()
            source = recording / 'launch.json'
            plan = base / 'routes.json'
            row = dict(name='west', reference='recording', sound_exit_reference='audio')
            plan.write_text(json.dumps([row]), encoding='utf-8')
            source.write_text(json.dumps({'command': ['exe', 'a', 'b', 'c', 'd', '--pad-tape', 'f']}))
            self.assertEqual(routes.read_plan(plan, base / 'results')[0][4], base / 'audio')
            plan.write_text(json.dumps([dict(row, window_cadence=True)]))
            with self.assertRaisesRegex(ValueError, 'raw controller recording'):
                routes.read_plan(plan, base / 'results')
            plan.write_text(json.dumps([row]))
            with self.assertRaisesRegex(ValueError, 'overlaps an audio recording'):
                routes.read_plan(plan, base / 'audio' / 'results')
            source.write_text(json.dumps({'argv': ['exe', 'a', 'b', 'c', 'd', '--raw-r200-tape', 'f']}))
            with self.assertRaisesRegex(ValueError, 'R100 recording'):
                routes.read_plan(plan, base / 'results')

    def test_matrix_reports_only_the_measured_audio_prefix_as_matched(self):
        donor = Path('audio').resolve()
        launch = dict(sound_exit_reference={'reference': str(donor)}, sound_exit_schedule='waits',
                      sound_exit_polls=13)
        report = dict(status='extended', matched=13, extra=2, observed=15)
        self.assertEqual(routes.checked_audio_waits(launch, {'sound_exit_waits': report}, donor),
                         {'sound_exit_waits': report})
        with self.assertRaisesRegex(ValueError, 'differs'):
            routes.checked_audio_waits(launch, {'sound_exit_waits': report}, donor.parent)
        for update in ({'matched': 12}, {'observed': 14}, {'status': 'matched'}, {'extra': -1}):
            with self.subTest(update=update), self.assertRaisesRegex(ValueError, 'did not match'):
                routes.checked_audio_waits(launch, {'sound_exit_waits': dict(report, **update)}, donor)
        with self.assertRaisesRegex(ValueError, 'no pinned waits'):
            routes.checked_audio_waits({'sound_exit_reference': {'reference': str(donor)}}, {}, donor)
        observed = {'sound_exit_waits': {'status': 'observed', 'observed': 4}}
        self.assertEqual(routes.checked_audio_waits({}, observed, None), observed)

    def test_raw_partial_or_ignored_fields_fail(self):
        comparison = dict(status='matched', from_tick=1, through_tick=3, matched={'raw': 3, 'state': 3},
                          explicitly_ignored_fields=[])
        verification = dict(status='verified-prefix', compared=comparison['matched'],
                            terminal=dict(tick=5, frontier='1234', room=258))
        def check():
            return routes.check_prefix('--raw-r200-tape', 3, {'exe_sha256': 'abc'}, verification, comparison, 'abc')
        self.assertEqual(3, check()['matched'])
        for key, value in [('from_tick', 2), ('through_tick', 2), ('explicitly_ignored_fields', ['scene']),
                           ('matched', {'raw': 3, 'state': 2})]:
            with self.subTest(key=key):
                old = comparison[key]
                comparison[key] = value
                with self.assertRaisesRegex(ValueError, 'prefix'):
                    check()
                comparison[key] = old


class TestRawRouteOptions(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.base = Path(self.temp.name).resolve()
        self.reference = self.base / 'reference'
        self.reference.mkdir()
        self.tape = self.reference / 'segments-pad.txt'
        self.tape.write_text(' '.join(f'{index} 0 0 0 0 0 0 0 1' for index in range(20)))
        (self.reference / 'launch.json').write_text(json.dumps({
            'argv': ['probe.exe', 'iso', 'profile', 'ffmpeg', '20', '--raw-r200-tape', 'old/segments-pad.txt']
        }), encoding='utf-8')
        self.plan = self.base / 'plan.json'
        self.destination = self.base / 'results'

    def plan_route(self, options):
        self.plan.write_text(json.dumps([dict(name='route', reference='reference',
                                                through_tick=10, **options)]), encoding='utf-8')
        return routes.read_plan(self.plan, self.destination)[0]

    def test_fast_movie_plan_preflight_requires_a_recorded_schedule_and_no_pacing(self):
        trace = self.reference / 'stderr.log'
        trace.write_text('')
        with self.assertRaisesRegex(ValueError, 'expected one completed Movie0'):
            self.plan_route(dict(fast_movie_polls=True))
        trace.write_text('QA_MOVIE0_READ_POLLS ' + json.dumps(list(range(91))) + '\n')
        for extra in (dict(window_cadence=True), dict(window_cadence_from_tick=12)):
            with self.assertRaisesRegex(ValueError, 'exclude window cadence'):
                self.plan_route(dict(fast_movie_polls=True, **extra))
        self.assertIs(self.plan_route(dict(fast_movie_polls=True))[6]['fast_movie_polls'], True)
        launch = self.reference / 'launch.json'
        launch.write_text(json.dumps(dict(json.loads(launch.read_bytes()), movie_poll_schedule_sha256='wrong')))
        with self.assertRaisesRegex(ValueError, 'schedule differs'):
            self.plan_route(dict(fast_movie_polls=True))

    def test_raw_option_schema_rejects_bool_missing_inverted_and_over_cap_ranges(self):
        invalid = [
            ({'tick_cap': True}, 'positive integer'),
            ({'window_cadence_through_tick': 8}, 'inconsistent bounded'),
            ({'window_cadence_from_tick': 8, 'window_cadence_through_tick': 7}, 'inconsistent bounded'),
            ({'tick_cap': 12, 'window_cadence_from_tick': 13}, 'does not cover'),
            ({'tick_cap': 12, 'observe_enemies': [11, 13]}, 'ordered two-tick range'),
            ({'observe_r102_room': [2, True]}, 'ordered two-tick range'),
        ]
        for options, message in invalid:
            with self.subTest(options=options), self.assertRaisesRegex(ValueError, message):
                self.plan_route(options)

    def test_tail_expands_to_existing_windows_with_inherited_or_explicit_limit(self):
        short = self.plan_route(dict(observe_from_tick=9))
        self.assertEqual(self.plan_route(dict(observe_enemies=[9, 20], observe_r102_room=[9, 20])), short)
        self.assertEqual(dict(tick_cap=12, observe_enemies=[9, 12], observe_r102_room=[9, 12]),
                         self.plan_route(dict(tick_cap=12, observe_from_tick=9))[6])
        for settings in (dict(observe_from_tick=True), dict(observe_from_tick=-1),
                         dict(observe_from_tick=21), dict(observe_before_stop=0),
                         dict(observe_from_tick=9, observe_before_stop=1),
                         dict(observe_from_tick=9, observe_r102_room=[9, 20]),
                         dict(observe_from_tick=9, observe_enemies=[9, 20]),
                         dict(observe_enemies=[1, 21]), dict(window_cadence_from_tick=21)):
            with self.subTest(settings=settings), self.assertRaises(ValueError):
                self.plan_route(settings)

    def test_branch_reuses_pad_and_compares_only_the_unchanged_prefix(self):
        steps = [dict(frames=4, ry=-32767), dict(frames=12, buttons=32768, pulse_every=3)]
        with patch.object(routes.raw_runner, 'parse_tape', wraps=routes.raw_runner.parse_tape) as parse:
            row = dict(reference='reference', through_tick=10, observe_from_tick=8)
            self.plan.write_text(json.dumps([dict(row, name='back', segments=steps),
                                             dict(row, name='left', segments=[dict(frames=1, rx=-32767)])]))
            back, left = routes.read_plan(self.plan, self.destination)
            parse.assert_called_once()
        self.assertEqual((10, 26, [8, 26]), (back[3], back[6]['tick_cap'], back[6]['observe_enemies']))
        self.assertEqual((11, [8, 11]), (left[6]['tick_cap'], left[6]['observe_r102_room']))
        for invalid in ([], [{}], [dict(frames=1)], [dict(frames=True)], [dict(frames=2, ry=40000)]):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                self.plan_route(dict(segments=invalid))
        with self.assertRaisesRegex(ValueError, 'cover all segment'):
            self.plan_route(dict(segments=steps, tick_cap=25))
        with self.assertRaisesRegex(ValueError, 'explicit through_tick'):
            routes.preflight_raw(self.reference, routes.raw_runner.recorded_launch(self.reference),
                                 None, False, dict(segments=steps, through_last_complete=True), {})

    def test_branch_launch_binds_segment_bytes_boundary_and_output_tape(self):
        self.options_for_ack = dict(segments=[dict(frames=2, buttons=1)])
        branch = self.plan_route(self.options_for_ack)
        def fake(command, **kwargs):
            result = self._fake_successful_launch(command, **kwargs)
            trial = Path(command[command.index('--destination') + 1])
            path = Path(command[command.index('--segments') + 1])
            self.assertEqual(self.options_for_ack, routes.runner.read(path))
            tape = trial / 'segments-pad.txt'
            rows, end = routes.raw_runner.segment_samples(routes.raw_runner.tape_samples(self.tape), 10,
                                                          self.options_for_ack)
            tape.write_text(' '.join(str(n) for row in rows for n in row))
            launch = routes.runner.read(trial / 'launch.json')
            launch['argv'][6] = str(tape)
            launch.update(segments=str(path), segments_sha256=routes.runner.digest(path),
                          segment_start_index=10, segment_end_index=end,
                          first_changed_input_tick=11, tape_sha256=routes.runner.digest(tape))
            routes.runner.write(trial / 'launch.json', launch)
            verified = routes.runner.read(trial / 'verification.json')
            routes.runner.write(trial / 'verification.json', dict(verified, changed_input_reached=True))
            if corrupt:
                tape.write_text('modified')
            return result
        for corrupt in (False, True):
            out = self.base / str(corrupt)
            out.mkdir()
            with patch.object(routes.subprocess, 'run', side_effect=fake):
                result = routes.run_route(branch, out, self.base / 'receipt.json', 'abc')
            self.assertEqual(not corrupt, result['passed'], result)
            self.assertGreaterEqual(result['elapsed_seconds'], 0)
            if not corrupt:
                self.assertEqual((10, 11), (result['matched'], result['first_changed_input_tick']))

    def test_oversized_second_route_aborts_batch_before_any_launch(self):
        row = dict(reference='reference', through_tick=10)
        self.plan.write_text(json.dumps([dict(row, name='ok'), dict(row, name='flip', tick_cap=21)]))
        args = ['routes', '--plan', str(self.plan), '--destination', str(self.destination),
                '--receipt', str(self.base / 'unused')]
        with patch.object(routes.sys, 'argv', args), patch.object(routes.runner, 'pinned_build') as build, \
                patch.object(routes.subprocess, 'run') as run, patch.object(routes.sys, 'stderr') as stderr, \
                patch.object(routes.raw_runner, 'parse_tape', wraps=routes.raw_runner.parse_tape) as parse:
            with self.assertRaises(SystemExit) as failure:
                routes.main()
            self.assertEqual(1, failure.exception.code)
            self.assertIn('flip: tick_cap 21 exceeds the 20-sample input tape', str(stderr.write.call_args))
            parse.assert_called_once()
            build.assert_not_called()
            run.assert_not_called()
        self.assertFalse(self.destination.exists())

    def test_raw_preflight_uses_recorded_hash_and_parser_not_line_count(self):
        self.assertEqual({}, self.plan_route({})[6])
        self.tape.write_text(self.tape.read_text().replace('19 0 ', '22 0 '))
        with self.assertRaisesRegex(ValueError, 'continuous'):
            self.plan_route({})
        self.tape.write_text('0 0 0 0 0 0 0 0 1')
        with self.assertRaisesRegex(ValueError, '20 exceeds the 1-sample'):
            self.plan_route({})
        launch = self.reference / 'launch.json'
        launch.write_text(json.dumps(dict(json.loads(launch.read_text()), tape_sha256='stale')))
        with self.assertRaisesRegex(ValueError, 'physical input tape has changed'):
            self.plan_route({})

    def test_bounded_cadence_cannot_be_combined_with_full_cadence(self):
        self.plan.write_text(json.dumps([dict(name='route', reference='reference', through_tick=10,
            window_cadence=True, window_cadence_from_tick=2, window_cadence_through_tick=8)]), encoding='utf-8')
        with self.assertRaisesRegex(ValueError, 'inconsistent bounded'):
            routes.read_plan(self.plan, self.destination)

    def test_raw_flag_schema_is_explicit_exclusive_and_cannot_disable_movie_matching(self):
        for options in (dict(through_last_complete=True, through_tick=10),
                        dict(through_last_complete=True, through_tick=None),
                        dict(through_last_complete=1), dict(through_last_complete=False),
                        dict(through_tick=10, match_movie_polls=1),
                        dict(through_tick=10, match_movie_polls=False), dict(match_movie_polls=True)):
            self.plan.write_text(json.dumps([dict(name='raw', reference='reference', **options)]))
            with self.subTest(options=options), self.assertRaises(ValueError):
                routes.read_plan(self.plan, self.destination)
        self.assertEqual(10, self.plan_route(dict(match_movie_polls=True))[3])
        (self.reference / 'launch.json').write_text(json.dumps({
            'command': ['exe', 'iso', 'ffmpeg', 'profile', '1', '--pad-tape', 'tape']}))
        for key in ('through_last_complete', 'match_movie_polls'):
            self.plan.write_text(json.dumps([dict(name='pad', reference='reference', **{key: True})]))
            with self.subTest(key=key), self.assertRaises(ValueError):
                routes.read_plan(self.plan, self.destination)

    def test_legacy_route_tuple_slots_remain_stable(self):
        (self.reference / 'launch.json').write_text(json.dumps({
            'command': ['probe.exe', 'iso', 'profile', 'ffmpeg', 'unused', '--pad-tape', 'recording']
        }), encoding='utf-8')
        self.plan.write_text(json.dumps([dict(name='pad', reference='reference')]), encoding='utf-8')
        row = routes.read_plan(self.plan, self.destination)[0]
        self.assertEqual('--pad-tape', row[2])
        self.assertIsNone(row[3])
        self.assertIsNone(row[4])
        self.assertIs(row[5], False)
        self.assertEqual({}, row[6])

    def _fake_successful_launch(self, command, stdout=None, stderr=None):
        self.launched_argv = command[:]
        trial = Path(command[command.index('--destination') + 1])
        trial.mkdir(parents=True)
        comparison = dict(status='matched', from_tick=1, through_tick=10,
                          matched={'raw': 10, 'state': 10}, explicitly_ignored_fields=[])
        (trial / 'comparison.json').write_text(json.dumps(comparison), encoding='utf-8')
        verification = dict(status='verified-prefix', compared=comparison['matched'],
                            comparison_sha256=routes.runner.digest(trial / 'comparison.json'),
                            terminal=dict(tick=11, frontier='0', room=258),
                            movie_read_timing={'status': 'matched'})
        (trial / 'verification.json').write_text(json.dumps(verification), encoding='utf-8')
        requested = self.options_for_ack
        launch = dict(exe_sha256='abc', argv=['probe.exe', 'iso', 'profile', 'ffmpeg', '12',
                                             '--raw-r200-tape', 'tape.csv'])
        for field in ('window_cadence_from_tick', 'window_cadence_through_tick'):
            if field in requested:
                launch[field + '_requested'] = requested[field]
        if 'observe_enemies' in requested:
            launch['enemy_observation_requested'] = dict(first_tick=requested['observe_enemies'][0],
                                                          last_tick=requested['observe_enemies'][1])
        if 'observe_r102_room' in requested:
            launch['r102_room_observation_requested'] = dict(first_tick=requested['observe_r102_room'][0],
                                                              last_tick=requested['observe_r102_room'][1])
        (trial / 'launch.json').write_text(json.dumps(launch), encoding='utf-8')
        class Child:
            returncode = 0
        return Child()

    def test_raw_options_are_exactly_forwarded_and_launch_acknowledgements_checked(self):
        self.options_for_ack = dict(tick_cap=12, window_cadence_from_tick=2,
                                    window_cadence_through_tick=11, observe_enemies=[3, 12],
                                    observe_r102_room=[4, 10])
        route = self.plan_route(self.options_for_ack)
        out = self.base / 'out'
        out.mkdir()
        with patch.object(routes.subprocess, 'run', side_effect=self._fake_successful_launch):
            result = routes.run_route(route, out, self.base / 'receipt.json', 'abc')
        self.assertTrue(result['passed'], result)
        self.assertEqual([
            '--observe-enemies', '3', '12', '--observe-r102-room', '4', '10', '--tick-cap', '12',
            '--window-cadence-from-tick', '2', '--window-cadence-through-tick', '11'
        ], self.launched_argv[-12:])

    def test_run_route_fails_if_observation_or_cap_is_not_acknowledged(self):
        options = dict(tick_cap=12, observe_enemies=[3, 12], observe_r102_room=[4, 10])
        route = self.plan_route(options)
        for key in ('argv', 'enemy_observation_requested', 'r102_room_observation_requested'):
            with self.subTest(missing=key):
                self.options_for_ack = options
                out = self.base / ('out-' + key)
                out.mkdir()
                def fake(command, stdout=None, stderr=None):
                    child = self._fake_successful_launch(command, stdout, stderr)
                    trial = Path(command[command.index('--destination') + 1])
                    launch = json.loads((trial / 'launch.json').read_text(encoding='utf-8'))
                    if key == 'argv':
                        launch['argv'][4] = '10'
                    else:
                        launch.pop(key, None)
                    (trial / 'launch.json').write_text(json.dumps(launch), encoding='utf-8')
                    return child
                with patch.object(routes.subprocess, 'run', side_effect=fake):
                    result = routes.run_route(route, out, self.base / 'receipt.json', 'abc')
                self.assertFalse(result['passed'])
                self.assertIn('missing or different', result['error'])

    def test_launch_readback_requires_every_requested_cap_and_observation_window(self):
        options = dict(tick_cap=12, window_cadence_from_tick=2,
                       window_cadence_through_tick=11, observe_enemies=[3, 12],
                       observe_r102_room=[4, 10])
        base = dict(argv=['probe.exe', 'iso', 'profile', 'ffmpeg', '12'],
                    window_cadence_from_tick_requested=2,
                    window_cadence_through_tick_requested=11,
                    enemy_observation_requested={'first_tick': 3, 'last_tick': 12},
                    r102_room_observation_requested={'first_tick': 4, 'last_tick': 10})
        routes.check_requested_options(options, base)
        for key in ('argv', 'enemy_observation_requested', 'r102_room_observation_requested',
                    'window_cadence_from_tick_requested', 'window_cadence_through_tick_requested'):
            altered = dict(base)
            altered.pop(key)
            with self.subTest(missing=key), self.assertRaises(ValueError):
                routes.check_requested_options(options, altered)
        altered = dict(base, argv=['probe.exe', 'iso', 'profile', 'ffmpeg', '11'])
        with self.assertRaisesRegex(ValueError, 'tick cap'):
            routes.check_requested_options(options, altered)

    def test_boolean_or_float_launch_bounds_cannot_impersonate_integer_ticks(self):
        for impostor in (True, 1.0):
            with self.subTest(impostor=impostor):
                with self.assertRaises(ValueError):
                    routes.check_requested_options({'window_cadence_from_tick': 1},
                        {'window_cadence_from_tick_requested': impostor})
                with self.assertRaises(ValueError):
                    routes.check_requested_options({'observe_enemies': [1, 2]},
                        {'enemy_observation_requested': {'first_tick': impostor, 'last_tick': 2}})


class TestAdoptedRoutes(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.base = Path(self.temp.name).resolve()
        self.source = self.base / 'old'
        self.trial = self.source / 'case'
        self.reference = self.base / 'reference'
        for directory in (self.trial, self.reference):
            (directory / 'profile').mkdir(parents=True)
            (directory / 'profile' / 'card').write_bytes(b'card')
        self.exe = self.base / 'probe.exe'
        self.exe.write_bytes(b'never execute')
        self.exe_sha = routes.runner.digest(self.exe)
        self.receipt = self.base / 'receipt.json'
        self.receipt.write_text('{}')
        self.tape = self.base / 'tape.txt'
        self.tape.write_text('0 0 0 0 0 0 0 0 1\n')
        self.state = dict(tick=1, scene=1, room=258, frontier='0')
        self.trace = 'QA_R200_APPLIED 0 0 0 0 0 0 0 0 1\nQA_NATIVE_STATE ' + json.dumps(self.state) + '\n'
        for directory in (self.trial, self.reference):
            (directory / 'stderr.log').write_text(self.trace)
        iso, decoder = self.base / 'iso', self.base / 'decoder'
        iso.write_bytes(b'iso')
        decoder.write_bytes(b'decoder')
        argv = [str(self.exe), str(iso), str(decoder), str(self.trial / 'profile'), '1',
                '--raw-r200-tape', str(self.tape)]
        card = routes.raw_runner.card_files(self.reference / 'profile')
        self.launch = dict(argv=argv, reference=str(self.reference), test_volume_percent=10,
                           exe_sha256=self.exe_sha, tape_sha256=routes.runner.digest(self.tape),
                           card_before=card, baseline_sha256=routes.runner.digest(self.reference / 'stderr.log'))
        self.write(self.reference / 'launch.json', dict(argv=argv, card_before=card))
        baseline = routes.raw_runner.watch.Baseline(self.reference / 'stderr.log', 1, 1, raw_from_index=0)
        comparison = routes.raw_runner.watch.observe(baseline, self.trial / 'stderr.log')
        comparison['baseline_sha256'] = baseline.sha256
        comparison['child_exit'] = 3
        self.write(self.trial / 'comparison.json', comparison)
        self.verification = dict(status='verified-prefix', compared={'raw': 1, 'state': 1},
            terminal=self.state, applied_samples=1, exit=3,
            comparison_sha256=routes.runner.digest(self.trial / 'comparison.json'),
            trace_sha256=routes.runner.digest(self.trial / 'stderr.log'))
        self.route = ('case', self.reference, '--raw-r200-tape', 1, None, False, {})
        self.build_patch = patch.object(routes.runner, 'pinned_build', return_value=(self.exe, {}))
        self.build_patch.start()
        self.addCleanup(self.build_patch.stop)

    def write(self, path, value):
        path.write_text(json.dumps(value), encoding='utf-8')

    def adopt(self):
        self.write(self.trial / 'launch.json', self.launch)
        self.write(self.trial / 'verification.json', self.verification)
        return routes.resume_route(self.route, self.base / 'fresh', self.receipt,
                                   self.exe_sha, self.source, True)

    def test_adoption_is_read_only_and_never_launches(self):
        self.adopt()
        before = {str(p): p.read_bytes() for p in self.source.rglob('*') if p.is_file()}
        with patch.object(routes.subprocess, 'run', side_effect=AssertionError('launch')):
            result = self.adopt()
        self.assertTrue(result['passed'], result)
        self.assertEqual(before, {str(p): p.read_bytes() for p in self.source.rglob('*') if p.is_file()})
        self.assertFalse((self.base / 'fresh').exists())

    def prepare_last_complete(self, phase, movie=False):
        # Tick 2 failed in the reference. The child may stop there again or complete it.
        self.tape.write_text(self.tape.read_text() + '1 0 0 0 0 0 0 0 1\n')
        self.launch['argv'][4] = '2'
        self.launch['tape_sha256'] = routes.runner.digest(self.tape)
        timing = {'status': 'not-recorded'}
        if movie:
            schedule = self.trial / 'movie0-polls.txt'
            schedule.write_bytes(''.join(f'{i}\n' for i in range(91)).encode('ascii'))
            timing = dict(status='matched', reads=91, schedule_sha256=routes.runner.digest(schedule))
            self.launch.update(movie_poll_schedule=str(schedule), movie_poll_schedule_sha256=timing['schedule_sha256'])
        self.write(self.reference / 'launch.json', self.launch)
        plan = self.base / 'plan.json'
        self.write(plan, [dict(name='case', reference='reference', through_last_complete=True,
                               match_movie_polls=True, tick_cap=2)])
        first = dict(self.state, phase=0, frontier='00000000')
        for path, stop in ((self.reference, 1), (self.trial, phase)):
            last = dict(first, tick=2, phase=stop, frontier='0020A7E0' if stop else '00000000')
            trace = ''.join(f'QA_R200_APPLIED {row["tick"]-1} 0 0 0 0 0 0 0 1\n'
                            + 'QA_NATIVE_STATE ' + json.dumps(row) + '\n' for row in (first, last))
            if movie:
                trace += 'QA_MOVIE0_READ_POLLS ' + json.dumps(list(range(91))) + '\n'
            (path / 'stderr.log').write_text(trace + 'CPU replay host cleanup complete\n')
            proof = dict(self.verification, terminal=last, host_cleanup={'status': 'complete'},
                         applied_samples=2, exit=4 if stop else 3, trace_sha256=routes.runner.digest(path / 'stderr.log'))
            self.write(path / 'verification.json', proof)
        self.route = routes.read_plan(plan, self.base / 'fresh')[0]
        bound = routes.raw_runner.last_complete_bound(self.reference)
        self.launch.update(through_tick=1, comparison_bound=bound, baseline_sha256=bound['trace_sha256'])
        baseline = routes.raw_runner.watch.Baseline(self.reference / 'stderr.log', 1, 1, raw_from_index=0)
        comparison = routes.raw_runner.watch.observe(baseline, self.trial / 'stderr.log')
        comparison.update(baseline_sha256=baseline.sha256, child_exit=proof['exit'])
        self.write(self.trial / 'comparison.json', comparison)
        self.verification = dict(proof, through_tick=1, comparison_bound=bound,
            comparison_sha256=routes.runner.digest(self.trial / 'comparison.json'),
            movie_read_timing=timing)
        self.write(self.trial / 'launch.json', self.launch)
        self.write(self.trial / 'verification.json', self.verification)

    def test_retry_raw_preserves_windows_paths_and_only_splits_the_first_equals(self):
        directory = r'E:\QA archive\Boss = 2\failed'
        self.assertEqual(routes.retry_raw('boss-2=' + directory), ('boss-2', Path(directory)))

    def test_retry_raw_archives_reusable_plan_and_expands_both_observers(self):
        self.prepare_last_complete(0)
        reference = self.reference.rename(self.base / 'Boss = 2')
        for lead, first in ((None, 1), (0, 2)):
            destination = self.base / f'fresh-{lead}'
            args = ['routes', '--receipt', str(self.receipt), '--destination', str(destination), '--jobs', '1',
                    '--retry-raw', f'one={reference}', '--retry-raw', f'two={reference}']
            if lead is not None:
                args.extend(['--observe-before-stop', str(lead)])
            with self.subTest(lead=lead), patch.object(routes.sys, 'argv', args), \
                    patch.object(routes.runner, 'pinned_build', return_value=(None, {'executable_sha256': self.exe_sha})), \
                    patch.object(routes, 'resume_route', return_value={'passed': True}) as resume:
                self.assertEqual(routes.main(), 0)
                actual = [call.args[0] for call in resume.call_args_list]
                saved = destination / 'plan.json'
                self.assertEqual(routes.runner.read(saved), [
                    dict(name=name, reference=str(reference), through_last_complete=True, match_movie_polls=True,
                         observe_before_stop=48 if lead is None else lead) for name in ('one', 'two')])
                self.assertEqual(actual, routes.read_plan(saved, self.base / 'another'))
                for route in actual:
                    self.assertEqual(route[6], dict(through_last_complete=True, match_movie_polls=True,
                        observe_enemies=[first, 2], observe_r102_room=[first, 2]))

    def test_retry_raw_archives_explicit_fast_movie_choice(self):
        self.prepare_last_complete(0, movie=True)
        fresh = self.base / 'fast'
        args = ['routes', '--receipt', str(self.receipt), '--destination', str(fresh),
                '--retry-raw', f'one={self.reference}', '--fast-movie-polls']
        with patch.object(routes.sys, 'argv', args), \
                patch.object(routes.runner, 'pinned_build', return_value=(None, {'executable_sha256': self.exe_sha})), \
                patch.object(routes, 'resume_route', return_value={'passed': True}) as resume:
            self.assertEqual(routes.main(), 0)
            self.assertIs(routes.runner.read(fresh / 'plan.json')[0]['fast_movie_polls'], True)
            self.assertIs(resume.call_args.args[0][6]['fast_movie_polls'], True)

    def test_retry_raw_rejects_invalid_requests_before_launch_or_writing_plan(self):
        self.prepare_last_complete(0)
        valid = ['--retry-raw', f'case={self.reference}']
        plan = ['--plan', str(self.base / 'plan.json')]
        old = self.base / 'exists'
        old.mkdir()
        (old / 'plan.json').write_bytes(b'preserve')
        pad = self.base / 'pad'
        pad.mkdir()
        self.write(pad / 'launch.json', {'argv': ['exe', 'a', 'b', 'c', '2', '--pad-tape', 'd']})
        fresh = self.base / 'fresh'
        cases = [([], 2), (valid + plan, 2), (plan + ['--observe-before-stop', '1'], 2),
                 (valid + ['--observe-before-stop', '-1'], 2), (valid + valid, 1)]
        for value in ('missing', '=folder', 'ok=', 'ok=  '):
            cases.append((['--retry-raw', value], 2))
        for name in ('../bad', 'nul', 'com1', 'a/b', 'A'):
            cases.append((valid + ['--retry-raw', f'{name}={self.reference}'], 1))
        for invalid in (self.trial, pad, self.base / 'missing'):
            cases.append((valid + ['--retry-raw', f'other={invalid}'], 1))
        for options, code in cases + [(valid, 1)]:
            destination = old if options == valid else fresh
            args = ['routes', '--receipt', str(self.receipt), '--destination', str(destination), *options]
            with self.subTest(options=options), patch.object(routes.sys, 'argv', args), \
                    patch.object(routes.sys, 'stderr'), patch.object(routes, 'resume_route') as resume, \
                    patch.object(routes.runner, 'pinned_build', return_value=(None, {'executable_sha256': self.exe_sha})):
                with self.assertRaises(SystemExit) as failure:
                    routes.main()
                self.assertEqual(failure.exception.code, code)
                resume.assert_not_called()
                self.assertFalse(fresh.exists())
                self.assertEqual((old / 'plan.json').read_bytes(), b'preserve')

    def test_relative_tail_uses_authenticated_failed_tick_and_requires_both_observers_on_resume(self):
        self.prepare_last_complete(0)
        plan = self.base / 'plan.json'
        row = dict(name='case', reference='reference', through_last_complete=True)
        for lead, expected in ((0, 2), (1, 1), (100, 1)):
            self.write(plan, [dict(row, observe_before_stop=lead)])
            self.route = routes.read_plan(plan, self.base / 'fresh')[0]
            self.assertEqual(dict(through_last_complete=True, observe_enemies=[expected, 2],
                                  observe_r102_room=[expected, 2]), self.route[6])
        with patch.object(routes.subprocess, 'run') as run:
            self.assertTrue(self.adopt()['error'].startswith('missing or different'))
            run.assert_not_called()
        for settings in (dict(observe_before_stop=True), dict(observe_before_stop=-1),
                         dict(observe_before_stop=0, tick_cap=1), dict(reference='old/case', observe_before_stop=1)):
            self.write(plan, [dict(row, **settings)])
            with self.subTest(settings=settings), self.assertRaises(ValueError):
                routes.read_plan(plan, self.base / 'fresh')

    def test_relative_tail_adopts_existing_explicit_window_without_relaunch(self):
        self.prepare_last_complete(1)
        plan = self.base / 'plan.json'
        self.write(plan, [dict(name='case', reference='reference', through_last_complete=True, observe_before_stop=0)])
        self.route = routes.read_plan(plan, self.base / 'fresh')[0]
        raw = routes.raw_runner
        argv = self.launch['argv']
        enemy = raw.enemy_observation.prepare([2, 2], 2, argv)
        room = raw.r102_room_observation.prepare([2, 2], 2, argv)
        self.launch.update(enemy_observation_requested=enemy, r102_room_observation_requested=room.request)
        roster = dict(tick=2, room=258, room_epoch=1, count=0, status=0, player_yaw_bits=0)
        post = dict.fromkeys(raw.r102_room_observation.FIELDS)
        post.update(tick=2, room=258, completed=False, room_known=False, area15_known=False)
        trace = self.trial / 'stderr.log'
        lines = trace.read_text().splitlines(keepends=True)
        lines[3:3] = ['NATIVE_ENEMY_ROSTER ' + json.dumps(roster) + '\n', 'QA_R102_ROOM_POST ' + json.dumps(post) + '\n']
        trace.write_text(''.join(lines))
        for line in lines:
            room.feed(line)
        self.verification.update(trace_sha256=routes.runner.digest(trace),
                                 **raw.enemy_observation.verify(trace, enemy, 2),
                                 **raw.r102_room_observation.finalize(room, 2))
        with patch.object(routes.subprocess, 'run', side_effect=AssertionError('launch')):
            result = self.adopt()
            self.assertTrue(result['passed'], result)
            self.assertEqual(1, result['matched'])
            with patch.dict(self.verification['r102_room_observation'], count=0):
                self.assertFalse(self.adopt()['passed'])

    def test_fast_movie_adoption_checks_plan_acknowledgment_and_real_omitted_count(self):
        self.prepare_last_complete(0, movie=True)
        self.route[6]['fast_movie_polls'] = True
        self.assertFalse(self.adopt()['passed'])
        self.launch['fast_movie_polls_requested'] = True
        self.verification['movie_read_timing']['skipped_sleeps'] = 90
        self.assertFalse(self.adopt()['passed'])
        trace = self.trial / 'stderr.log'
        unmarked = trace.read_text()
        for count, sleeps, extra in ((89, 0, ''), (90, 90, ''), (90, 0, 'QA_CPU_WINDOW_CADENCE {}\n'),
                                     (90, 0, 'QA_DISPLAY_REFRESH_END {}\n'), (90, 0, '')):
            observation = dict(schema=1, movie_sleeps=sleeps, movie_sleep_seconds=0)
            trace.write_text(unmarked + 'QA_CPU_OBSERVATION_TIMING ' + json.dumps(observation) +
                             f'\nQA_CPU_FAST_MOVIE_POLLS {count}\n' + extra)
            self.verification['trace_sha256'] = routes.runner.digest(trace)
            result = self.adopt()
            self.assertEqual(result['passed'], count == 90 and not sleeps and not extra, result)
        with patch.object(routes.subprocess, 'run') as run:
            run.return_value.returncode = 0
            result = routes.run_route(self.route, self.source, self.receipt, self.exe_sha)
            self.assertTrue(result['passed'], result)
            self.assertEqual(1, run.call_args.args[0].count('--fast-movie-polls'))
            self.assertEqual(1, run.call_args.args[0].count('--match-movie-polls'))
        del self.route[6]['fast_movie_polls']
        self.assertFalse(self.adopt()['passed'])
        del self.launch['fast_movie_polls_requested'], self.verification['movie_read_timing']['skipped_sleeps']
        self.assertFalse(self.adopt()['passed'])

    def test_last_complete_forwards_flags_once_and_reports_only_completed_suffix(self):
        self.prepare_last_complete(0, movie=True)
        with patch.object(routes.subprocess, 'run') as run:
            run.return_value.returncode = 0
            result = routes.run_route(self.route, self.source, self.receipt, self.exe_sha)
        self.assertTrue(result['passed'], result)
        command = run.call_args.args[0]
        self.assertIn(str(routes.RAW), command)
        self.assertEqual(1, command.count('--match-movie-polls'))
        self.assertEqual(1, command.count('--through-last-complete'))
        self.assertNotIn('--through-tick', command)
        self.assertNotIn('True', command)
        self.assertEqual((1, 1, 0), (result['matched'], result['completed_after_prefix'], result['terminal_phase']))
        self.assertEqual(1, result['comparison_bound']['terminal_phase'])
        self.assertEqual(result['movie_read_timing'], self.adopt()['movie_read_timing'])
        with patch.dict(self.launch, movie_poll_schedule_sha256='not the reference hash'):
            self.assertFalse(self.adopt()['passed'])
        with patch.dict(self.verification['movie_read_timing'], reads=90):
            self.assertFalse(self.adopt()['passed'])

    def test_last_complete_adoption_preserves_stop_and_rejects_resealed_or_stale_evidence(self):
        self.prepare_last_complete(1)
        with patch.object(routes.subprocess, 'run', side_effect=AssertionError('launch')):
            result = self.adopt()
            self.assertTrue(result['passed'], result)
            self.assertEqual(('0020A7E0', 0, 1), (result['frontier'], result['completed_after_prefix'],
                                                   result['terminal_phase']))
            for target, field, wrong in ((self.launch, 'comparison_bound', {}),
                                         (self.verification, 'through_tick', 2),
                                         (self.verification, 'host_cleanup', {'status': 'failed'}),
                                         (self.verification, 'movie_read_timing', {'status': 'matched'})):
                with self.subTest(field=field), patch.dict(target, {field: wrong}):
                    self.assertFalse(self.adopt()['passed'])
            trace = self.trial / 'stderr.log'
            original = trace.read_bytes()
            trace.write_bytes(original.replace(b'cleanup complete', b'cleanup failed'))
            with patch.dict(self.verification, trace_sha256=routes.runner.digest(trace)):
                self.assertFalse(self.adopt()['passed'])
            trace.write_bytes(original)
            with (self.reference / 'stderr.log').open('a') as stream:
                stream.write('CPU replay host cleanup complete\n')
            self.assertFalse(self.adopt()['passed'])

    def test_runner_failure_stays_local_to_its_route(self):
        self.prepare_last_complete(1)
        with patch.object(routes.subprocess, 'run') as run:
            run.return_value.returncode = 9
            failed = routes.run_route(self.route, self.source, self.receipt, self.exe_sha)
        self.assertFalse(failed['passed'])
        self.assertIn('exited 9', failed['error'])
        self.assertNotIn('completed_after_prefix', failed)
        self.assertTrue(self.adopt()['passed'])

    def test_mismatch_is_rejected_without_fallback(self):
        for key, value in [('exe_sha256', 'wrong'), ('reference', str(self.base)),
                           ('tape_sha256', 'wrong'), ('baseline_sha256', 'wrong'),
                           ('test_volume_percent', 100), ('window_cadence_requested', True)]:
            with self.subTest(key=key), patch.object(routes, 'run_route', side_effect=AssertionError('rerun')):
                saved = dict(self.launch)
                self.launch[key] = value
                self.assertFalse(self.adopt()['passed'])
                self.launch = saved

    def test_changed_trace_rejected_even_with_resealed_trace_hash(self):
        changed = self.trace.replace('"scene": 1', '"scene": 2')
        (self.trial / 'stderr.log').write_text(changed)
        self.verification['trace_sha256'] = routes.runner.digest(self.trial / 'stderr.log')
        self.assertFalse(self.adopt()['passed'])

    def test_card_tape_comparison_and_terminal_changes_rejected(self):
        self.verification['terminal'] = dict(self.state, room=259)
        self.assertFalse(self.adopt()['passed'])
        self.verification['terminal'] = self.state
        for path in (self.trial / 'profile' / 'card', self.tape, self.trial / 'comparison.json'):
            with self.subTest(path=path):
                old = path.read_bytes()
                path.write_bytes(b'changed')
                self.assertFalse(self.adopt()['passed'])
                path.write_bytes(old)

    def test_missing_case_runs_only_when_not_adopt_only(self):
        with patch.object(routes, 'run_route', return_value={'rerun': True}) as run:
            result = routes.resume_route(self.route, self.base / 'fresh', self.receipt,
                                         self.exe_sha, self.source, True)
            self.assertFalse(result['passed'])
            run.assert_not_called()
            self.assertEqual({'rerun': True}, routes.resume_route(self.route, self.base / 'fresh',
                             self.receipt, self.exe_sha, self.source, False))

    def test_unrequested_arguments_audio_and_observers_are_rejected(self):
        self.launch['argv'].append('--unexpected')
        self.assertFalse(self.adopt()['passed'])
        self.launch['argv'].pop()
        self.launch['enemy_observation_requested'] = dict(first_tick=1, last_tick=1)
        self.assertFalse(self.adopt()['passed'])
        self.launch.pop('enemy_observation_requested')
        self.launch['sound_exit_schedule'] = 'not-requested'
        self.assertFalse(self.adopt()['passed'])

    def test_changed_receipted_executable_is_rejected(self):
        self.exe.write_bytes(b'changed')
        self.assertFalse(self.adopt()['passed'])


class TestAdoptionInputPins(unittest.TestCase):
    def test_parallel_reuse_reads_once_and_closes(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'input'
            path.write_bytes(b'authenticated' * 100)
            pins = routes.AdoptionInputPins()
            try:
                with ThreadPoolExecutor(max_workers=4) as pool:
                    values = list(pool.map(pins.digest, [path] * 12))
                self.assertEqual(len(set(values)), 1)
                self.assertEqual(pins.pins.bytes_read, path.stat().st_size)
                streams = [stream for stream, _ in pins.pins.files.values()]
            finally:
                pins.close()
            self.assertTrue(all(s.closed for s in streams))
            with self.assertRaisesRegex(ValueError, 'closed'):
                pins.digest(path)

    def test_change_time_and_identity_checked_before_reuse(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'input'
            path.write_bytes(b'original')
            pins = routes.AdoptionInputPins()
            try:
                pins.digest(path)
                old_time = next(iter(pins.pins.static_inputs.values()))['change_time']
                with patch.object(routes.runner, 'change_time', return_value=old_time + 1):
                    with self.assertRaisesRegex(ValueError, 'changed'):
                        pins.digest(path)
                path.write_bytes(b'replaced data')
                with self.assertRaisesRegex(ValueError, 'changed'):
                    pins.digest(path)
            finally:
                pins.close()

    def test_standalone_adoption_closes_pins_on_failure(self):
        pins = routes.AdoptionInputPins()
        with patch.object(routes, 'AdoptionInputPins', return_value=pins), \
                patch.object(routes, '_adopt_route', side_effect=ValueError('failed')):
            with self.assertRaisesRegex(ValueError, 'failed'):
                routes.adopt_route(None, None, None, None)
        self.assertTrue(pins.closed)

    def test_unavailable_change_time_fails_closed_without_cached_reuse(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'input'
            path.write_bytes(b'original')
            pins = routes.AdoptionInputPins()
            with patch.object(routes.runner, 'change_time', return_value=None):
                with self.assertRaisesRegex(ValueError, 'stable identity'):
                    pins.digest(path)
            self.assertTrue(pins.closed)
            self.assertFalse(pins.hashes)
            self.assertTrue(all(stream.closed for stream, _ in pins.pins.files.values()))


if __name__ == '__main__':
    unittest.main()
