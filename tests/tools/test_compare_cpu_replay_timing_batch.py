import contextlib
import importlib.util
import io
import json
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

SPEC=importlib.util.spec_from_file_location('batch',Path(__file__).resolve().parents[2]/'tools/compare-cpu-replay-timing-batch.py')
TOOL=importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)


class TimingBatchTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)

    def trace(self,name,seconds,observation=1):
        path=self.root/name
        path.write_text('QA_MOVIE0_READ_POLLS [0,1]\nQA_R200_APPLIED 0 0 0 0 0 0 0 0 1\n'
            +'QA_NATIVE_STATE '+json.dumps(dict(tick=1,phase=0,frontier='00000000',rng=[observation]))+'\n'
            +'QA_CPU_REPLAY_TIMING '+json.dumps(dict(schema=1,timed_ticks=1,replay_seconds=seconds,
                host_tick_seconds=seconds-2,snapshot_seconds=1,input_observer_trace_wait_seconds=1))+'\n'
            +'QA_SOUND_EXIT_TAPE_END {"complete":1}\nCPU replay host cleanup complete\n')
        return path

    def test_equal_group_weights_and_unmatched_all_retained(self):
        before=[self.trace('a1',10),self.trace('a2',14),self.trace('a3',100,2),self.trace('a4',7,3)]
        after=[self.trace('b1',8),self.trace('b2',80,2),self.trace('b3',90,2),self.trace('b4',5,4)]
        result=TOOL.compare_batch(before,after)
        self.assertEqual(result['input_counts'],{'before':4,'after':4})
        self.assertEqual(len(result['groups']),2)
        self.assertEqual(len(result['unmatched']),2)
        self.assertEqual(result['overall']['mean_replay_seconds'],{'before':56,'after':46.5})
        self.assertEqual(result['overall']['seconds_saved'],9.5)
        self.assertEqual(result['cross_group_comparison']['before_after_pairs'],12)
        represented=[row['path'] for group in result['groups']+result['unmatched'] for side in ('before','after') for row in group[side]]
        self.assertCountEqual(represented,list(map(str,before+after)))

    def test_gzip_matches_raw_and_refuses_a_truncated_stream(self):
        import gzip
        plain = self.trace('plain', 10)
        zipped = self.root / 'after.log.gz'
        valid = gzip.compress(plain.read_bytes(), mtime=0)
        zipped.write_bytes(valid)
        self.assertEqual(len(TOOL.compare_batch([plain], [zipped])['groups']), 1)
        zipped.write_bytes(valid[:-6])
        with self.assertRaisesRegex(ValueError, 'after.log.gz'):
            TOOL.compare_batch([plain], [zipped])

    def test_no_cross_group_fallback(self):
        result=TOOL.compare_batch([self.trace('a',5)],[self.trace('b',4,2)])
        self.assertEqual(result['status'],'no-comparable-groups')
        self.assertEqual(result['groups'],[])
        self.assertIsNone(result['overall'])
        with patch('sys.argv',['batch','--before',str(self.root/'a'),'--after',str(self.root/'b')]),contextlib.redirect_stdout(io.StringIO()),contextlib.redirect_stderr(io.StringIO()):
            with self.assertRaises(SystemExit) as error:
                TOOL.main()
        self.assertEqual(error.exception.code,1)

    def test_duplicate_paths_across_and_within_sides(self):
        a,b=self.trace('a',5),self.trace('b',4)
        for before,after in [([a,a],[b]),([a],[a]),([a,self.root/'.'/'a'],[b])]:
            with self.subTest(before=before),self.assertRaisesRegex(ValueError,'duplicate'):
                TOOL.compare_batch(before,after)

    def test_no_omission_of_invalid_unmatched_input(self):
        a,b,bad=self.trace('a',5),self.trace('b',4),self.trace('bad',8,99)
        bad.write_text(bad.read_text().replace('cleanup complete','cleanup'))
        with self.assertRaisesRegex(ValueError,'unfinished'):
            TOOL.compare_batch([a,bad],[b])
        with self.assertRaises(OSError):
            TOOL.compare_batch([a,self.root/'missing'],[b])

    def test_existing_ordered_gate_and_single_read_per_input(self):
        a,b=self.trace('a',5),self.trace('b',4)
        with patch.object(TOOL.TIMING,'read_trace',wraps=TOOL.TIMING.read_trace) as read:
            result=TOOL.compare_batch([a],[b])
        self.assertEqual(read.call_count,2)
        self.assertEqual(result['groups'][0]['seconds_saved'],1)
        original=TOOL.TIMING.compare(a,b)
        self.assertEqual(result['groups'][0]['seconds_saved'],original['seconds_saved']['replay_seconds'])
        counts,digest,timing=TOOL.TIMING.read_trace(a)
        with self.assertRaisesRegex(ValueError,'ordered observations differ'):
            TOOL.TIMING.compare_traces((counts,digest,timing),(counts,'other',timing))

    def test_selected_audio_difference_creates_separate_unmatched_groups(self):
        a,b=self.trace('a',5),self.trace('b',4)
        b.write_text(b.read_text().replace('QA_SOUND_EXIT_TAPE_END','QA_SOUND_EXIT_WAIT {"tick":1}\nQA_SOUND_EXIT_TAPE_END'))
        result=TOOL.compare_batch([a],[b])
        self.assertEqual(result['status'],'no-comparable-groups')
        self.assertEqual(len(result['unmatched']),2)

    def test_hardlink_alias_cannot_be_double_weighted(self):
        a,b=self.trace('a',5),self.trace('b',4)
        alias=self.root/'alias'
        try:
            os.link(a,alias)
        except OSError as error:
            self.skipTest(str(error))
        with self.assertRaisesRegex(ValueError,'duplicate'):
            TOOL.compare_batch([a,alias],[b])


if __name__ == '__main__':
    unittest.main()
