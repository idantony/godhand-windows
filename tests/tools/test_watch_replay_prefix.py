import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[2] / 'tools/watch-replay-prefix.py'
SPEC = importlib.util.spec_from_file_location('watch_replay_prefix', SCRIPT)
WATCH = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(WATCH)


def state(tick, **extra):
    return 'QA_NATIVE_STATE ' + json.dumps(dict(tick=tick, scene=tick + 10, rng=[tick, 9], room=258, **extra)) + '\n'


def raw(tick):
    return f'QA_R200_APPLIED {tick} 0 0 0 0 0 0 0 1\n'


def trace(count=2):
    return ''.join(raw(tick - 1) + state(tick) for tick in range(1, count + 1))


class PrefixWatcher(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.baseline = self.root / 'baseline.log'
        self.baseline.write_bytes(trace().encode())

    def comparator(self, **options):
        return WATCH.Comparison(WATCH.Baseline(self.baseline, **options))

    def test_exact_two_lanes_and_final_eof(self):
        comparison = self.comparator()
        comparison.feed(trace().encode())
        result = comparison.report(True)
        self.assertEqual(result['status'], 'matched')
        self.assertEqual(result['matched'], {'raw': 2, 'state': 2})
        self.assertEqual(comparison.report(False)['status'], 'pending')

    def test_half_lines_and_multibyte_chunks_wait_for_newline(self):
        comparison = self.comparator()
        data = trace().encode()
        for value in data[:-1]:
            comparison.feed(bytes([value]))
            self.assertIsNone(comparison.outcome)
        self.assertEqual(comparison.report(False)['status'], 'pending')
        comparison.feed(data[-1:])
        self.assertEqual(comparison.report(True)['status'], 'matched')

    def test_final_half_line_is_invalid_not_gameplay_difference(self):
        comparison = self.comparator()
        comparison.feed(trace().encode()[:-1])
        self.assertEqual(comparison.report(False)['status'], 'pending')
        self.assertEqual(comparison.report(True)['status'], 'invalid')
        self.assertIn('truncated', comparison.report(True)['validation_error'])

    def test_partial_tag_after_complete_range_cannot_certify_eof(self):
        comparison = self.comparator()
        comparison.feed(trace().encode() + b'QA_NATIVE_STA')
        self.assertEqual(comparison.report(False)['status'], 'pending')
        self.assertEqual(comparison.report(True)['status'], 'invalid')

    def test_duplicate_last_state_is_not_hidden_by_completed_range(self):
        comparison = self.comparator()
        comparison.feed((trace() + state(2)).encode())
        self.assertEqual(comparison.report(True)['status'], 'invalid')
        self.assertIn('repeated', comparison.outcome['validation_error'])

    def test_raw_duplicate_gap_and_missing_tail_are_invalid(self):
        for data in [raw(0) + raw(0), raw(0) + raw(2), raw(0) + state(1)]:
            with self.subTest(data=data):
                comparison = self.comparator()
                comparison.feed(data.encode())
                self.assertEqual(comparison.report(True)['status'], 'invalid')

    def test_state_gap_duplicate_json_key_and_nonfinite_are_invalid(self):
        for line in [state(2), 'QA_NATIVE_STATE {"tick":1,"tick":1}\n',
                     'QA_NATIVE_STATE {"tick":1,"rng":NaN}\n']:
            comparison = self.comparator()
            comparison.feed(line.encode())
            self.assertEqual(comparison.report(True)['status'], 'invalid')

    def test_first_actual_field_difference_only(self):
        comparison = self.comparator()
        comparison.feed((raw(0) + state(1).replace('[1, 9]', '[3, 9]') + 'QA_NATIVE_STATE {\n').encode())
        result = comparison.report(True)
        self.assertEqual(result['status'], 'different')
        difference = result['first_difference']
        self.assertEqual((difference['tick'], difference['lane'], difference['field']),
                         (1, 'state', '$["rng"][0]'))

    def test_explicit_scene_ignore_keeps_other_fields(self):
        replay = trace().replace('"scene": 11', '"scene": 91')
        exact = self.comparator()
        exact.feed(replay.encode())
        self.assertEqual(exact.report(True)['status'], 'different')
        ignored = self.comparator(ignore_scene=True)
        ignored.feed(replay.encode())
        self.assertEqual(ignored.report(True)['status'], 'matched')
        self.assertEqual(ignored.report(True)['explicitly_ignored_fields'], ['scene'])

    def test_selected_fields_range_and_type_exactness(self):
        comparison = self.comparator(from_tick=2, through_tick=2, fields=['rng'])
        comparison.feed(trace().replace('"room": 258', '"room": 259').encode())
        self.assertEqual(comparison.report(True)['status'], 'matched')
        self.assertEqual(comparison.matched, {'raw': 1, 'state': 1})
        comparison = self.comparator(fields=['rng'])
        comparison.feed(trace().replace('[1, 9]', '[true, 9]').encode())
        self.assertEqual(comparison.report(True)['first_difference']['kind'], 'type')

    def test_raw_start_can_precede_gameplay_range_without_skipping_title_input(self):
        replay = trace().replace(raw(0), 'QA_R200_APPLIED 0 8 0 0 0 0 0 0 1\n')
        default = self.comparator(from_tick=2)
        default.feed(replay.encode())
        self.assertEqual(default.report(True)['status'], 'matched')
        all_raw = self.comparator(from_tick=2, raw_from_index=0)
        all_raw.feed(replay.encode())
        difference = all_raw.report(True)['first_difference']
        self.assertEqual((difference['lane'], difference['tick'], difference['raw_sample_index']),
                         ('raw', 1, 0))
        all_raw = self.comparator(from_tick=2, raw_from_index=0)
        all_raw.feed(trace().encode())
        self.assertEqual(all_raw.report(True)['matched'], {'raw': 2, 'state': 1})
        self.assertEqual(all_raw.report(True)['raw_from_index'], 0)
        for invalid in (-1, 2):
            with self.assertRaises(ValueError):
                self.comparator(from_tick=2, raw_from_index=invalid)

    def test_invalid_baseline_and_field_conflict_fail_before_observation(self):
        for content in [trace() + raw(1), trace().replace(state(2), ''), trace() + state(2)]:
            self.baseline.write_bytes(content.encode())
            with self.assertRaises(ValueError):
                WATCH.Baseline(self.baseline)
        self.baseline.write_bytes(trace().encode())
        with self.assertRaises(ValueError):
            WATCH.Baseline(self.baseline, fields=['scene'], ignore_scene=True)

    def test_stopping_an_observed_process_is_not_supported(self):
        replay = self.root / 'observed.log'
        replay.write_bytes(trace().encode())
        with self.assertRaises(ValueError):
            WATCH.observe(WATCH.Baseline(self.baseline), replay, stop_on_difference=True)

    def test_raw_state_order_is_checked_in_baseline_and_replay(self):
        inverted = state(1) + raw(0) + state(2) + raw(1)
        comparison = self.comparator()
        comparison.feed(inverted.encode())
        self.assertIn('raw/state order', comparison.report(True)['validation_error'])
        self.baseline.write_text(inverted)
        with self.assertRaisesRegex(ValueError, 'raw/state order'):
            WATCH.Baseline(self.baseline)

    def test_observe_rejects_nonpositive_idle_timeout(self):
        for value in (0, -1):
            with self.assertRaisesRegex(ValueError, 'positive idle timeout'):
                WATCH.observe(WATCH.Baseline(self.baseline), self.root / 'unused', idle_timeout=value)

    def test_owned_child_unexpected_exit_is_not_cli_success(self):
        writer = self.root / 'writer.py'
        writer.write_text('import sys\nsys.stderr.write(' + repr(trace()) + ')\nsys.exit(7)\n')
        result = self.cli('--run', sys._base_executable, str(writer))
        self.assertEqual(result.returncode, 2, result.stderr)
        report = json.loads(result.stdout)
        self.assertEqual(report['owned_child']['returncode'], 7)
        self.assertIn('unexpected owned child exit', report['validation_error'])

    def test_owned_child_configured_exit_can_be_accepted(self):
        writer = self.root / 'writer.py'
        writer.write_text('import sys\nsys.stderr.write(' + repr(trace()) + ')\nsys.exit(7)\n')
        result = self.cli('--allow-exit-code', '7', '--run', sys._base_executable, str(writer))
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_bounded_frontier_exit_remains_accepted(self):
        writer = self.root / 'writer.py'
        writer.write_text('import sys\nsys.stderr.write(' + repr(trace()) + ')\nsys.exit(4)\n')
        result = self.cli('--run', sys._base_executable, str(writer))
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_bounded_tick_limit_exit_remains_accepted(self):
        writer = self.root / 'writer.py'
        writer.write_text('import sys\nsys.stderr.write(' + repr(trace()) + ')\nsys.exit(3)\n')
        result = self.cli('--run', sys._base_executable, str(writer))
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_failed_owned_child_is_reaped_without_stop_flag(self):
        writer = self.root / 'writer.py'
        bad = raw(0) + state(1).replace('[1, 9]', '[4, 9]')
        writer.write_text('import sys,time\nsys.stderr.write(' + repr(bad) + ')\nsys.stderr.flush()\ntime.sleep(10)\n')
        result = self.cli('--run', sys._base_executable, str(writer))
        self.assertEqual(result.returncode, 1, result.stderr)
        report = json.loads(result.stdout)
        self.assertTrue(report['owned_child']['stopped_by_runner'])
        self.assertIsNotNone(report['owned_child']['returncode'])

    def test_owned_child_idle_is_stopped_and_reaped(self):
        writer = self.root / 'writer.py'
        writer.write_text('import time\ntime.sleep(10)\n')
        result = self.cli('--idle-timeout', '.05', '--run', sys._base_executable, str(writer))
        self.assertEqual(result.returncode, 3, result.stderr)
        report = json.loads(result.stdout)
        self.assertTrue(report['owned_child']['stopped_by_runner'])
        self.assertIsNotNone(report['owned_child']['returncode'])

    def test_external_follow_idle_is_pending_not_missing_tick(self):
        replay = self.root / 'growing.log'
        replay.write_bytes(trace().encode()[:12])
        result = WATCH.observe(WATCH.Baseline(self.baseline), replay, follow=True, idle_timeout=0.02)
        self.assertEqual(result['status'], 'pending')

    def test_owned_child_complete_half_writes_are_drained(self):
        writer = self.root / 'writer.py'
        writer.write_text('import sys,time\nsys.stderr.write(' + repr(trace()[:-1]) + ')\nsys.stderr.flush()\ntime.sleep(.03)\nsys.stderr.write("\\n")\nsys.stderr.flush()\n')
        result = self.cli('--run', sys._base_executable, str(writer))
        self.assertEqual(result.returncode, 0, result.stderr)
        report = json.loads(result.stdout)
        self.assertFalse(report['owned_child']['stopped_by_runner'])
        self.assertEqual(report['owned_child']['returncode'], 0)

    def test_only_explicitly_launched_child_is_optionally_stopped(self):
        writer = self.root / 'writer.py'
        bad = raw(0) + state(1).replace('[1, 9]', '[4, 9]')
        writer.write_text('import sys,time\nsys.stderr.write(' + repr(bad) + ')\nsys.stderr.flush()\ntime.sleep(10)\n')
        result = self.cli('--stop-on-difference', '--run', sys._base_executable, str(writer))
        self.assertEqual(result.returncode, 1, result.stderr)
        report = json.loads(result.stdout)
        self.assertTrue(report['owned_child']['stopped_by_runner'])
        self.assertLess(report['elapsed_seconds'], 5)

    def cli(self, *extra):
        return subprocess.run([sys.executable, '-B', str(SCRIPT), '--baseline', str(self.baseline),
                               '--replay', str(self.root / 'actual.log'), *extra],
                              capture_output=True, text=True, timeout=15)


if __name__ == '__main__':
    unittest.main()
