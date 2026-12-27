import gzip
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location('stage_summary', Path(__file__).resolve().parents[2] / 'tools/summarize-stage-timing.py')
MOD = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MOD)


def row():
    stages = {name: dict(calls=2, wall_ms=2., max_wall_ms=1.) for name in MOD.BASE + tuple(MOD.CHILDREN)}
    stages['frame_build'].update(wall_ms=10., max_wall_ms=5.)
    stages['host_tick'].update(wall_ms=8., max_wall_ms=4.)
    return dict(pid=10, reason='window', room=256, state=4, phase=0, loops=2,
        first_tick=0, last_tick=2, first_scene=0, last_scene=2,
        loop_wall_ms=30., main_thread_cpu_ms=12., gpu_ms=None,
        host_includes_movie_present=True, frame_build_includes=MOD.CHILDREN, stages=stages)


class TimingTests(unittest.TestCase):
    def summarize(self, rows, text=None):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / 'stderr.log'
            path.write_text(text if text is not None else 'other log\n' + ''.join(
                MOD.TAG + json.dumps(r) + '\n' for r in rows))
            return MOD.summarize(path)

    def test_streamed_gzip_keeps_archive_digest_and_metrics(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / 'trace'
            plain = ('ignored\n' * 16384 + MOD.TAG + json.dumps(row()) + '\n').encode()
            packed = gzip.compress(plain)
            for body in (packed, plain):
                with self.subTest(size=len(body)):
                    path.write_bytes(body)
                    result = MOD.summarize(path)
                    self.assertEqual(result['source_sha256'], hashlib.sha256(body).hexdigest())
                    self.assertEqual(result['groups'], self.summarize([row()])['groups'])
            path.write_bytes(packed[:-4])
            with self.assertRaises((EOFError, OSError)):
                MOD.summarize(path)

    def test_weighted_totals_nesting_and_context_groups(self):
        a, b, c = row(), row(), row()
        b.update(first_tick=2, last_tick=3, first_scene=2, last_scene=3, loops=1)
        b['stages']['world_submit'].update(calls=1, wall_ms=1., max_wall_ms=1.)
        c.update(room=257, first_tick=3, last_tick=5, first_scene=3, last_scene=5)
        result = self.summarize([a, b, c])
        first = result['groups'][0]
        self.assertEqual(result['total_loops'], 5)
        self.assertEqual(first['loop_wall_ms'], 60)
        self.assertEqual(first['loop_wall_ms_per_loop'], 20)
        self.assertEqual(first['main_thread_cpu']['ms_per_loop'], 8)
        self.assertEqual(first['stages']['world_submit']['calls'], 3)
        self.assertEqual(first['stages']['world_submit']['wall_ms_per_call'], 1)
        self.assertEqual(first['frame_build_unallocated']['wall_ms'], 9)
        # Children remain nested: 20ms frame_build is not inflated to 31ms.
        self.assertEqual(first['stages']['frame_build']['wall_ms'], 20)
        self.assertIsNone(result['gpu_ms'])

    def test_nested_readbacks(self):
        a = row()
        a['readback_includes'] = MOD.READBACK
        for name in MOD.READBACK:
            a['stages'][name] = dict(calls=1, wall_ms=1., max_wall_ms=1.)
        g = self.summarize([a])['groups'][0]
        self.assertEqual(g['frame_build_unallocated']['wall_ms'], 4.)
        a['stages']['ordered_readback'].update(wall_ms=3.)
        with self.assertRaisesRegex(ValueError, 'exceeds parent'):
            self.summarize([a])
        a['stages']['ordered_readback'].update(wall_ms=1.)
        del a['readback_includes']
        with self.assertRaisesRegex(ValueError, 'nesting contract'):
            self.summarize([a])

    def test_unknown_cpu_and_old_unsplit_trace_are_explicit(self):
        a = row()
        a['main_thread_cpu_ms'] = -1
        del a['frame_build_includes']
        for k in MOD.CHILDREN:
            del a['stages'][k]
        g = self.summarize([a])['groups'][0]
        self.assertIsNone(g['main_thread_cpu']['total_ms'])
        self.assertEqual(g['main_thread_cpu']['unknown_loops'], 2)
        self.assertIsNone(g['frame_build_unallocated']['wall_ms'])

    def test_separate_processes_not_merged(self):
        a, b = row(), row()
        b['pid'] = 11
        self.assertEqual(len(self.summarize([a, b])['groups']), 2)

    def test_zero_calls_has_no_per_call_duration(self):
        a = row()
        a['stages']['movie_present'] = dict(calls=0, wall_ms=0, max_wall_ms=0)
        self.assertIsNone(self.summarize([a])['groups'][0]['stages']['movie_present']['wall_ms_per_call'])

    def test_reject_invalid_records(self):
        modifications = [lambda r: r.update(loops=0), lambda r: r.update(loop_wall_ms=float('nan')),
            lambda r: r.update(main_thread_cpu_ms=-.5), lambda r: r.update(gpu_ms=1),
            lambda r: r.update(first_tick=3), lambda r: r.update(host_includes_movie_present=False),
            lambda r: r.update(frame_build_includes=['ui_flush']),
            lambda r: r['stages']['frame_build'].update(wall_ms=5),
            lambda r: r['stages']['poll'].update(calls=0),
            lambda r: r['stages'].pop('host_tick')]
        for change in modifications:
            with self.subTest(change=change):
                a = row()
                change(a)
                with self.assertRaises(ValueError):
                    self.summarize([a])

    def test_reject_duplicate_overlap_truncated_and_absent(self):
        a, b = row(), row()
        b.update(first_tick=1, last_tick=3)
        for rows in ([a, a], [a, b]):
            with self.assertRaises(ValueError):
                self.summarize(rows)
        for text in ('unrelated\n', MOD.TAG + json.dumps(a), MOD.TAG + '{"pid":1,"pid":2}\n'):
            with self.assertRaises(ValueError):
                self.summarize([], text)

    def test_rounding_residual_is_not_negative_gpu_estimate(self):
        a = row()
        a['stages']['frame_build'].update(wall_ms=5.999999)
        self.assertEqual(self.summarize([a])['groups'][0]['frame_build_unallocated']['wall_ms'], 0)


if __name__ == '__main__':
    unittest.main()
