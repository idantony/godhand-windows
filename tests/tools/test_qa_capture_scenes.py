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
    def test_cpu_screens_room_teardown_and_repeated_scene_without_claiming_present(self):
        def sample(tick, scene, state=4, hp=3):
            return 'QA_NATIVE_STATE ' + json.dumps(dict(tick=tick, scene=scene, room=258, phase=0,
                                                        state=state, player=[hp, 100]))

        lines = [sample(10, 1), sample(11, 2, 5, 0), sample(12, 3, 3),
                 sample(13, 3), sample(14, 4, hp=0)]
        result = qa.query_gameplay_candidates(iter(lines), [1, 2, 3, 4, 5])
        self.assertEqual(result['candidates'], [1])
        self.assertEqual([r['reason'] for r in result['rejected']],
                         ['outside live gameplay', 'repeated', 'outside live gameplay', 'missing'])
        for trace in ([], ['NATIVE_INPUT {}'], lines + [lines[-1]], [sample(1, True)]):
            with self.assertRaises(ValueError):
                qa.query_gameplay_candidates(trace, [1])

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

    def test_world_required_needs_explicit_layer_not_just_present(self):
        rows = [line(1, 7, 0), line(2, 8, 1),
                'QA_SCENE_PRESENT_WORLD ' + json.dumps(dict(tick=2, scene_serial=8, scene_presents=2, world_bytes=0)),
                line(3, 9, 2),
                'QA_SCENE_PRESENT_WORLD ' + json.dumps(dict(tick=3, scene_serial=9, scene_presents=3, world_bytes=917504)),
                line(4, 10, 3)]
        result = qa.query_presented_scenes(rows, [7, 8, 9], require_world=True)
        missing, empty, good = result['queries']
        self.assertEqual(missing['status'], 'world-layer-unproven')
        self.assertEqual(missing['observations'][0]['world_status'], 'unknown')
        self.assertEqual(empty['observations'][0]['world_status'], 'empty')
        self.assertEqual(missing['exact'], [])
        self.assertEqual(empty['exact'], [])
        self.assertEqual(good['exact'][0]['world_bytes'], 917504)
        self.assertEqual(missing['nearest_after'][0]['serial'], 9)
        # Legacy mode retains its old scene-counter-only contract.
        self.assertEqual(qa.query_presented_scenes(rows, [7])['queries'][0]['status'], 'proven-scene-present')

    def test_explicit_world_present_proves_last_frame_without_guessing_counter(self):
        rows = [line(5, 17, 3),
                'QA_SCENE_PRESENT_WORLD ' + json.dumps(dict(tick=5, scene_serial=17, scene_presents=4, world_bytes=917504))]
        result = qa.query_presented_scenes(rows, [17], require_world=True)
        self.assertEqual(result['queries'][0]['exact'][0]['presents_after'], 4)
        self.assertEqual(qa.query_presented_scenes(rows, [17])['queries'][0]['status'], 'unproven')

    def test_legacy_captured_world_requires_actual_matching_present(self):
        world = 'QA_WORLD_CAPTURE ' + json.dumps(dict(scene_serial=17, world_bytes=917504, presentation_tracking=True))
        rows = [line(5, 17, 3), world]
        self.assertEqual(qa.query_presented_scenes(rows, [17], require_world=True)['queries'][0]['exact'], [])
        proof = qa.query_presented_scenes(rows + ['QA_CAPTURE_PRESENTED 17'], [17], require_world=True)
        witness = proof['queries'][0]['exact'][0]
        self.assertEqual(witness['evidence'], 'legacy-world-capture-presented')
        self.assertIsNone(witness['presents_after'])  # No post-Present counter in this old log.
        wrong = qa.query_presented_scenes(rows + ['QA_CAPTURE_PRESENTED 18'], [17], require_world=True)
        self.assertEqual(wrong['queries'][0]['exact'], [])

    def test_wrong_world_context_counts_sizes_rejected_or_unproven(self):
        for change in (dict(tick=2), dict(scene_serial=18), dict(scene_presents=3), dict(world_bytes=True)):
            event = dict(tick=1, scene_serial=17, scene_presents=4, world_bytes=917504)
            event.update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                qa.query_presented_scenes([line(1, 17, 3), 'QA_SCENE_PRESENT_WORLD ' + json.dumps(event)], [17], require_world=True)
        event = 'QA_SCENE_PRESENT_WORLD ' + json.dumps(dict(tick=1, scene_serial=17, scene_presents=4, world_bytes=917504))
        with self.assertRaises(ValueError):
            qa.query_presented_scenes([line(1, 17, 3), event, line(2, 18, 3)], [17], require_world=True)
        unsupported = event.replace('917504', '16')
        self.assertEqual(qa.query_presented_scenes([line(1, 17, 3), unsupported], [17], require_world=True)['queries'][0]['exact'], [])

    def test_legacy_world_does_not_cross_native_ticks_or_untracked_capture(self):
        world = 'QA_WORLD_CAPTURE ' + json.dumps(dict(scene_serial=17, world_bytes=917504, presentation_tracking=True))
        rows = [line(1, 17, 3), world, line(2, 17, 3), 'QA_CAPTURE_PRESENTED 17']
        self.assertEqual(qa.query_presented_scenes(rows, [17], require_world=True)['queries'][0]['exact'], [])
        rows = [line(1, 17, 3), world.replace('true', 'false'), 'QA_CAPTURE_PRESENTED 17']
        self.assertEqual(qa.query_presented_scenes(rows, [17], require_world=True)['queries'][0]['exact'], [])

    def test_existing_capture_plan_validation_unchanged(self):
        self.assertEqual(qa.validate([1, 4]), [1, 4])
        for scenes in (None, [], [4, 1], [True]):
            with self.subTest(scenes=scenes), self.assertRaises(ValueError):
                qa.query_presented_scenes([line(1, 1, 0)], scenes)


if __name__ == '__main__':
    unittest.main()
