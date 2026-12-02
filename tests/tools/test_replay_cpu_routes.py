import importlib.util
import json
from pathlib import Path
import tempfile
import unittest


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


if __name__ == '__main__':
    unittest.main()
