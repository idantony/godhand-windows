import importlib.util
from pathlib import Path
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
