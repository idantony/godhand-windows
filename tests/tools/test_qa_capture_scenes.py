import importlib.util
import json
from pathlib import Path
import unittest
import subprocess
import sys
import tempfile

SPEC = importlib.util.spec_from_file_location('qa_capture_scenes', Path(__file__).resolve().parents[2] / 'tools/qa_capture_scenes.py')
qa = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(qa)


def line(tick, serial, count, **extra):
    return 'NATIVE_INPUT ' + json.dumps(dict(tick=tick, scene_serial=serial, scene_presents=count, **extra))


class SceneQueryTests(unittest.TestCase):
    def test_exact_and_nearest_mc_gap(self):
        rows = [line(1, 7, 10), line(2, 8, 11, card={'phase': 7}),
                line(3, 9, 11), line(4, 10, 12), line(5, 11, 13)]
        result = qa.query_presented_scenes(rows, [7, 8, 10])
        a, menu, later = result['queries']
        self.assertEqual(a['exact'][0], dict(tick=1, serial=7, presents_before=10, line=1,
                                            next_tick=2, presents_after=11,
                                            status='proven-scene-present', reason='adjacent-unit-counter-increase'))
        self.assertEqual(menu['status'], 'no-scene-present-observed')
        self.assertEqual(menu['exact'], [])
        self.assertEqual(menu['nearest_before'][0]['serial'], 7)
        self.assertEqual(menu['nearest_after'][0]['serial'], 9)
        self.assertEqual(menu['observations'][0]['mc_only_present'], 'not-proven-by-scene-counter')
        self.assertEqual(later['status'], 'proven-scene-present')

    def test_gap_never_assigns_counter_increment_to_scene(self):
        result = qa.query_presented_scenes([line(1, 4, 0), line(3, 6, 1), line(4, 7, 2)], [4, 5])
        self.assertEqual(result['gaps'], [dict(after_tick=1, before_tick=3)])
        self.assertEqual(result['queries'][0]['status'], 'unproven')
        self.assertEqual(result['queries'][0]['exact'], [])
        self.assertEqual(result['queries'][1]['status'], 'scene-not-observed')

    def test_tail_is_unproven_even_with_terminal_record(self):
        result = qa.query_presented_scenes([line(1, 5, 2), 'QA_TICK_CAP_END {"scene_presents":3}'], [5])
        self.assertEqual(result['queries'][0]['status'], 'unproven')
        self.assertEqual(result['final_unpaired']['reason'], 'end-of-log-no-next-sample')
        self.assertEqual(result['queries'][0]['nearest_after'], [])

    def test_counter_jump_and_zero_scene_are_unproven(self):
        result = qa.query_presented_scenes([line(1, 0, 0), line(2, 5, 1), line(3, 6, 3)], [5])
        self.assertEqual(result['proven_intervals'], 0)
        self.assertEqual(result['queries'][0]['observations'][0]['reason'], 'counter-jump')

    def test_repeated_scene_retains_each_actual_witness(self):
        result = qa.query_presented_scenes([line(1, 5, 2), line(2, 5, 3), line(3, 6, 4)], [5])
        self.assertEqual([r['tick'] for r in result['queries'][0]['exact']], [1, 2])

    def test_bad_or_ambiguous_counter_logs_rejected(self):
        cases = [[], ['NATIVE_INPUT {}'], ['NATIVE_INPUT bad'],
                 [line(1, 1, True)], [line(0, 1, 0)],
                 [line(2, 1, 0), line(2, 2, 1)],
                 [line(2, 1, 1), line(3, 2, 0)]]
        for rows in cases:
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                qa.query_presented_scenes(rows, [1])

    def test_cli_writes_new_receipt_and_preserves_existing_file(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            log, output = root / 'stderr.log', root / 'query.json'
            log.write_text(line(1, 7, 0) + '\n' + line(2, 8, 1) + '\n')
            command = [sys.executable, '-B', str(Path(qa.__file__)), '--log', str(log),
                       '--scenes', '7,8', '--output', str(output)]
            first = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(first.returncode, 0, first.stderr)
            payload = output.read_bytes()
            receipt = json.loads(payload)
            self.assertEqual(receipt['queries'][0]['status'], 'proven-scene-present')
            self.assertEqual(len(receipt['log_sha256']), 64)
            second = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(second.returncode, 2)
            self.assertEqual(output.read_bytes(), payload)

    def test_existing_capture_plan_validation_unchanged(self):
        self.assertEqual(qa.validate([1, 4]), [1, 4])
        for scenes in (None, [], [4, 1], [True]):
            with self.subTest(scenes=scenes), self.assertRaises(ValueError):
                qa.query_presented_scenes([line(1, 1, 0)], scenes)


if __name__ == '__main__':
    unittest.main()
