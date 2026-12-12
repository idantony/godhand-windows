import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

path = Path(__file__).resolve().parents[2] / 'tools' / 'compare-cpu-replay-timing.py'
spec = importlib.util.spec_from_file_location('cpu_timing', path)
timing = importlib.util.module_from_spec(spec)
spec.loader.exec_module(timing)


class TimingTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.a, self.b = [Path(temp.name) / name for name in ('a', 'b')]
        self.record = (
            'QA_MOVIE0_READ_POLLS [0,1]\nQA_R200_APPLIED 0 0 0 0 0 0 0 0 1\n'
            'QA_NATIVE_STATE {"tick":1,"phase":0,"frontier":"00000000","rng":[4,5]}\n'
            'QA_CPU_REPLAY_TIMING ' + json.dumps(dict(schema=1, timed_ticks=1,
                replay_seconds=6, host_tick_seconds=3, snapshot_seconds=1,
                input_observer_trace_wait_seconds=2)) + '\n'
            'QA_SOUND_EXIT_TAPE_END {"complete":1}\nCPU replay host cleanup complete\n')
        self.a.write_text(self.record)

    def test_detail_is_optional_and_not_counted_twice(self):
        self.b.write_text(self.record.replace('seconds": 6', 'seconds": 5').replace('seconds": 3', 'seconds": 2')
                          + 'QA_CPU_OBSERVATION_TIMING {"schema":1,"post_snapshot_seconds":0.5,"movie_sleep_seconds":1}\n')
        result = timing.compare(self.a, self.b)
        self.assertEqual(result['seconds_saved']['replay_seconds'], 1)
        self.assertNotIn('post_snapshot_seconds', result['seconds_saved'])

    def test_refuse_mismatches_and_incomplete_traces(self):
        for old, new in [('4,5', '5,5'), ('APPLIED 0 0', 'APPLIED 0 1'), ('"tick":1', '"tick":2'),
                         ('"phase":0', '"phase":1'), ('"complete":1', '"complete":0'),
                         ('cleanup complete', 'cleanup'), ('seconds": 3', 'seconds": -3'),
                         ('seconds": 6', 'seconds": 8'), ('seconds": 6', 'seconds": NaN')]:
            with self.subTest(old=old):
                self.b.write_text(self.record.replace(old, new))
                with self.assertRaises(ValueError):
                    timing.compare(self.a, self.b)

    def phases(self, record=None, summary=None, rows=None):
        if summary is None:
            summary = dict(schema=1, dropped=0, clock_errors=0, open_depth=0,
                           measurement='inclusive; self subtracts children')
        if rows is None:
            rows = [dict(scene='0030F090', entry=entry, calls=4, returned=4, failed=1,
                         inclusive_seconds=.5, self_seconds=.25, max_seconds=.25)
                    for entry in sorted(timing.PHASE_ENTRIES)]
        phase = 'QA_CPU_ACTOR_PHASE_SUMMARY ' + json.dumps(summary) + '\n'
        phase += ''.join('QA_CPU_ACTOR_PHASE_TIMING ' + json.dumps(row) + '\n' for row in rows)
        return (record or self.record).replace('CPU replay host cleanup complete',
                                              phase + 'CPU replay host cleanup complete')

    def test_actor_phases_keeps_whole_wall_regression_and_all_stages(self):
        self.a.write_text(self.phases())
        slower = self.record.replace('seconds": 6', 'seconds": 7').replace('seconds": 3', 'seconds": 4')
        self.b.write_text(self.phases(slower).replace('self_seconds": 0.25', 'self_seconds": 0.125'))
        result = timing.compare(self.a, self.b, True)
        self.assertEqual(result['seconds_saved']['replay_seconds'], -1)
        self.assertEqual(len(result['actor_phases']['stages']), 6)
        for stage in result['actor_phases']['stages']:
            self.assertEqual(stage['seconds_saved'], dict(self_seconds=.125, inclusive_seconds=0))

    def test_actor_phases_is_explicit_and_observations_gate_first(self):
        bad_phase = 'QA_CPU_ACTOR_PHASE_SUMMARY invalid\n'
        self.a.write_text(self.record + bad_phase)
        self.b.write_text(self.record + bad_phase)
        self.assertNotIn('actor_phases', timing.compare(self.a, self.b))
        self.b.write_text((self.record + bad_phase).replace('4,5', '9,5'))
        with self.assertRaisesRegex(ValueError, 'ordered observations differ'):
            timing.compare(self.a, self.b, True)
        # A readiness snapshot cannot be silently dropped because gameplay
        # state and the selected fast phase otherwise match.
        audio = 'QA_SOUND_EXIT_WAIT {"tick":1,"se_nodes":7}\n'
        self.a.write_text(self.phases(self.record + audio))
        self.b.write_text(self.phases(self.record + audio.replace('7', '6')))
        with self.assertRaisesRegex(ValueError, 'ordered observations differ'):
            timing.compare(self.a, self.b, True)

    def test_actor_phases_refuses_missing_or_failed_summaries(self):
        self.a.write_text(self.phases())
        for field, value in [('schema', 2), ('schema', True), ('dropped', 1),
                             ('clock_errors', 1), ('open_depth', 1), ('dropped', False),
                             ('measurement', ''), ('measurement', None)]:
            summary = dict(schema=1, dropped=0, clock_errors=0, open_depth=0, measurement='complete')
            summary[field] = value
            with self.subTest(field=field, value=value):
                self.b.write_text(self.phases(summary=summary))
                with self.assertRaises(ValueError):
                    timing.compare(self.a, self.b, True)
        self.b.write_text(self.record)
        with self.assertRaisesRegex(ValueError, 'missing actor phase evidence'):
            timing.compare(self.a, self.b, True)

    def test_actor_phases_refuses_malformed_duplicate_or_truncated_rows(self):
        self.a.write_text(self.phases())
        rows = [dict(scene='0030F090', entry=entry, calls=4, returned=4, failed=1,
                     inclusive_seconds=.5, self_seconds=.25, max_seconds=.25)
                for entry in sorted(timing.PHASE_ENTRIES)]
        for field, value in [('scene', []), ('entry', 'DEADBEEF'), ('calls', True),
                             ('calls', 0), ('returned', 3), ('failed', 5), ('failed', -1),
                             ('self_seconds', .6), ('inclusive_seconds', float('nan')),
                             ('max_seconds', float('inf')), ('max_seconds', .6),
                             ('max_seconds', .01)]:
            changed = [dict(row) for row in rows]
            changed[0][field] = value
            with self.subTest(field=field, value=value):
                self.b.write_text(self.phases(rows=changed))
                with self.assertRaises(ValueError):
                    timing.compare(self.a, self.b, True)
        for records in (rows + [rows[0]], rows[:-1]):
            self.b.write_text(self.phases(rows=records))
            with self.assertRaises(ValueError):
                timing.compare(self.a, self.b, True)
        # Even matching partial category coverage is not inferred as a complete run.
        self.a.write_text(self.phases(rows=rows[:-1]))
        with self.assertRaises(ValueError):
            timing.compare(self.a, self.b, True)
        self.a.write_text(self.phases())
        for text in (self.phases() + 'QA_CPU_ACTOR_PHASE_TIMING {}',
                     self.phases().replace('"dropped": 0', '"dropped": 1, "dropped": 0'),
                     self.phases().replace('"dropped": 0, ', ''),
                     self.phases().replace('"dropped": 0', '"dropped": 0, "unknown": 0'),
                     self.phases().replace('QA_CPU_ACTOR_PHASE_SUMMARY',
                                           'QA_CPU_ACTOR_PHASE_SUMMARY {}\nQA_CPU_ACTOR_PHASE_SUMMARY', 1)):
            self.b.write_text(text)
            with self.assertRaises(ValueError):
                timing.compare(self.a, self.b, True)

    def test_actor_phases_refuses_changed_work_or_bucket_sets(self):
        self.a.write_text(self.phases())
        for old, new in [('"failed": 1', '"failed": 0'),
                         ('"calls": 4, "returned": 4', '"calls": 5, "returned": 5'),
                         ('inclusive; self subtracts children', 'different measurement')]:
            self.b.write_text(self.phases().replace(old, new))
            with self.assertRaisesRegex(ValueError, 'differ'):
                timing.compare(self.a, self.b, True)
        self.b.write_text(self.phases().replace('"scene": "0030F090"', '"scene": "0030F650"', 1))
        with self.assertRaisesRegex(ValueError, 'bucket sets differ'):
            timing.compare(self.a, self.b, True)


if __name__ == '__main__':
    unittest.main()
