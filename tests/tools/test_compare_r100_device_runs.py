import copy
from pathlib import Path
import runpy
import unittest

tools = Path(__file__).resolve().parents[2] / 'tools'
compare = runpy.run_path(str(tools / 'compare-r100-device-runs.py'))


def evidence():
    launch = dict(tape_sha256='a', movie_poll_schedule_sha256='b',
                  static_sha256_from_authenticated_cpu={'data': 'c'},
                  test_volume_percent=10, sound_exit_extend=False)
    proof = dict(adapter=['a'], route='New Game', terminal={'room': '0105'},
                 captured_presentations=[40], capture_files={'scene.rgba': 'd'},
                 sound_exit_waits={'device': [[1, 1, 32, 256, 5, 2, 1, 5, 0]]})
    timing = dict(groups=[dict(room=256, state=4, phase=0, loops=12,
                               first_tick=0, last_tick=12, first_scene=0, last_scene=12)])
    return launch, proof, timing


class TestDevicePair(unittest.TestCase):
    def test_device_queue_may_change_but_game_result_must_match(self):
        left = evidence()
        right = copy.deepcopy(left)
        poll = right[1]['sound_exit_waits']['device'][0]
        poll[7] = 3
        compare['comparable'](left, right)
        poll[8] = 1
        with self.assertRaisesRegex(ValueError, 'audio waits'):
            compare['comparable'](left, right)

    def test_reject_changed_capture_input_or_timed_range(self):
        left = evidence()
        for index, key in ((0, 'tape_sha256'), (0, 'movie_poll_schedule_sha256'),
                           (0, 'static_sha256_from_authenticated_cpu'), (1, 'adapter'),
                           (1, 'terminal'), (1, 'captured_presentations'), (1, 'capture_files'),
                           (2, 'groups')):
            right = copy.deepcopy(left)
            right[index][key] = None if index != 2 else []
            with self.subTest(key=key), self.assertRaises(ValueError):
                compare['comparable'](left, right)

    def test_tick_equality_includes_world_state_and_both_endpoints(self):
        rows = [dict(tick=i, rng=[10, i]) for i in (1, 2)]
        match = compare['match_inputs']
        match(rows, rows, 2)
        for other in (rows[:1], rows[::-1], rows + [dict(tick=3)], [rows[0], dict(tick=2, rng=[10, 1])]):
            with self.assertRaises(ValueError):
                match(rows, other, 2)
        with self.assertRaises(ValueError):
            match(rows[:1], rows[:1], 2)

    def test_reduction_is_relative_to_before(self):
        delta = compare['delta']
        self.assertEqual(delta(20, 15)['reduction_percent'], 25)
        self.assertEqual(delta(20, 22)['reduction_percent'], -10)
        self.assertIsNone(delta(0, 0)['reduction_percent'])
