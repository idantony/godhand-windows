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


if __name__ == '__main__':
    unittest.main()
