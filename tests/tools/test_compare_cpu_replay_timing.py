import gzip
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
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

    def test_first_observation_difference_is_physical_and_ordered(self):
        audio = 'QA_SOUND_EXIT_WAIT {"tick":19234,"se_nodes":14,"accepted":1}\n'
        self.a.write_text(self.phases(audio + self.record))
        self.b.write_text('ignored\n' + self.phases(
            (audio + self.record).replace('14,', '13,').replace('4,5', '8,5')))
        for mode in (False, True):
            with self.assertRaisesRegex(ValueError, r'ordered observations differ, timing comparison refused: '
                                       r'observation #1, before line 1 QA_SOUND_EXIT_WAIT, '
                                       r'after line 2 QA_SOUND_EXIT_WAIT, tick=19234 field \$.se_nodes 14 -> 13'):
                timing.compare(self.a, self.b, mode)

    def test_mismatch_field_paths_and_byte_fallback(self):
        for old, new, detail in [
            ('4,5', '4,6', 'tick=1 field $.rng[1] 5 -> 6'),
            ('4,5', '4,true', 'field $.rng[1] 5 -> true'),
            ('4,5', '4', 'field $.rng.length 2 -> 1'),
            ('"rng"', '"other"', 'field $.rng missing in after'),
            ('APPLIED 0 0', 'APPLIED 0 1', 'raw_index=0 field $.buttons "0" -> "1"'),
            ('4,5', '4, 5', 'payload byte'),
            ('"rng"', '"rng":null,"rng"', 'payload byte'),
            ('[0,1]', 'invalid', 'payload byte 1'),
        ]:
            with self.subTest(new=new):
                self.b.write_text(self.record.replace(old, new))
                with self.assertRaises(ValueError) as error:
                    timing.compare(self.a, self.b)
                self.assertIn(detail, str(error.exception))
        self.b.write_bytes(self.record.replace('\n', '\r\n').encode())
        self.a.write_bytes(self.record.encode())
        with self.assertRaisesRegex(ValueError, 'observation #1, .*payload byte'):
            timing.compare(self.a, self.b)

    def test_observation_order_and_extra_record_remain_refused(self):
        lines = self.record.splitlines(keepends=True)
        lines[0], lines[1] = lines[1], lines[0]
        self.b.write_text(''.join(lines))
        with self.assertRaisesRegex(ValueError, 'QA_MOVIE0_READ_POLLS, after line 1 QA_R200_APPLIED, record type'):
            timing.compare(self.a, self.b)
        self.b.write_text(self.record + 'QA_REPLAY_RESOURCES {"tick":1}\n')
        with self.assertRaisesRegex(ValueError, 'observation #5, before EOF, after line 7 QA_REPLAY_RESOURCES'):
            timing.compare(self.a, self.b)
        with self.assertRaisesRegex(ValueError, 'before line 7 QA_REPLAY_RESOURCES, after EOF'):
            timing.compare(self.b, self.a)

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

    def test_gzip_matches_plain_and_reports_observation_difference(self):
        self.a.write_bytes(self.record.encode())
        compressed = self.b.with_suffix('.log.gz')
        compressed.write_bytes(gzip.compress(self.record.encode(), mtime=0))
        self.assertEqual(timing.compare(self.a, compressed), timing.compare(self.a, self.a))
        self.assertEqual(timing.compare(compressed, self.a), timing.compare(self.a, self.a))
        changed = self.record.replace('"rng":[4,5]', '"rng":[4,6]')
        self.assertNotEqual(changed, self.record)
        compressed.write_bytes(gzip.compress(changed.encode(), mtime=0))
        with self.assertRaisesRegex(ValueError, r'observation #3, .*field.*rng'):
            timing.compare(self.a, compressed)

    def test_gzip_rejects_truncated_and_invalid_streams(self):
        self.a.write_bytes(self.record.encode())
        compressed = self.b.with_suffix('.gz')
        valid = gzip.compress(self.record.encode(), mtime=0)
        for data in (valid[:-5], b'not gzip'):
            with self.subTest(data=data[:10]):
                compressed.write_bytes(data)
                with self.assertRaises((OSError, EOFError, timing.zlib.error)):
                    timing.compare(self.a, compressed)
                result = subprocess.run([sys.executable, '-B', str(path), str(self.a), str(compressed)],
                                        capture_output=True, text=True)
                self.assertEqual(result.returncode, 1)
                self.assertNotIn('Traceback', result.stderr)

if __name__ == '__main__':
    unittest.main()
