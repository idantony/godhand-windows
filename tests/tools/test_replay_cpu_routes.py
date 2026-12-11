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
        (self.reference / 'launch.json').write_text(json.dumps({
            'argv': ['probe.exe', 'iso', 'profile', 'ffmpeg', '20', '--raw-r200-tape', 'tape.csv']
        }), encoding='utf-8')
        self.plan = self.base / 'plan.json'
        self.destination = self.base / 'results'

    def plan_route(self, options):
        self.plan.write_text(json.dumps([dict(name='route', reference='reference',
                                                through_tick=10, **options)]), encoding='utf-8')
        return routes.read_plan(self.plan, self.destination)[0]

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

    def test_bounded_cadence_cannot_be_combined_with_full_cadence(self):
        self.plan.write_text(json.dumps([dict(name='route', reference='reference', through_tick=10,
            window_cadence=True, window_cadence_from_tick=2, window_cadence_through_tick=8)]), encoding='utf-8')
        with self.assertRaisesRegex(ValueError, 'inconsistent bounded'):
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
