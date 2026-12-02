import importlib.util
import json
import subprocess
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from replay_inventory import InventoryObserver, summarize
spec = importlib.util.spec_from_file_location('inventory_test_watch', ROOT / 'tools/watch-replay-prefix.py')
watch = importlib.util.module_from_spec(spec)
spec.loader.exec_module(watch)


def sample(observer, tick, count=None, room=257):
    observer.raw(tick)
    observer.state({'tick': tick, 'room': room})
    if count is not None:
        observer.line('QA_R101_RESOURCES ' + json.dumps({'tick': tick, 'key_cards': count}))


class InventoryTests(unittest.TestCase):
    def test_generic_retry_and_inventory_share_one_completed_tick(self):
        observer = InventoryObserver()
        for tick, room, ready, count in ((1, 0x100, 0, 0), (2, 0x100, 1, 0),
                                         (3, 0x100, 0, 1), (4, 0x101, 0, 1)):
            observer.raw(tick)
            observer.state({'tick': tick, 'room': room, 'state': 4})
            row = {'tick': tick, 'continue_count': count, 'retry_ready': ready}
            if room == 0x101:
                row['key_cards'] = 1
            observer.line('QA_REPLAY_RESOURCES ' + json.dumps(row))
        result = observer.finish()
        self.assertEqual(result['last'], {'tick': 4, 'key_cards': 1})
        game_over = result['game_over']
        self.assertEqual(game_over['observation_count'], 4)
        self.assertEqual(game_over['unobserved_ticks'], 0)
        self.assertEqual(game_over['first_retry_ready']['tick'], 2)
        self.assertEqual(game_over['last']['continue_count'], 1)
        self.assertEqual(len(game_over['adjacent_tick_changes']), 2)

    def test_legacy_shape_and_gaps_do_not_infer_retry(self):
        observer = InventoryObserver()
        sample(observer, 1, 0)
        self.assertNotIn('game_over', observer.finish())
        for tick, count in ((2, 0), (4, 1)):
            if tick == 4:
                sample(observer, 3, 0)
            observer.raw(tick)
            observer.state({'tick': tick, 'room': 258, 'state': 3})
            observer.line('QA_REPLAY_RESOURCES ' + json.dumps(
                {'tick': tick, 'continue_count': count, 'retry_ready': 0}))
        result = observer.finish()['game_over']
        self.assertEqual(result['unobserved_ticks'], 2)
        self.assertEqual(result['adjacent_tick_changes'], [])
        self.assertIsNone(result['first_retry_ready'])

    def test_generic_schema_state_and_duplicate_rejected(self):
        payloads = ('{}', '{"tick":1,"continue_count":0,"retry_ready":true}',
                    '{"tick":1,"continue_count":-1,"retry_ready":0}',
                    '{"tick":1,"continue_count":0,"retry_ready":2}',
                    '{"tick":1,"continue_count":0,"retry_ready":0,"extra":0}',
                    '{"tick":1,"continue_count":0,"continue_count":1,"retry_ready":0}')
        for payload in payloads:
            observer = InventoryObserver()
            observer.raw(1)
            observer.state({'tick': 1, 'room': 256, 'state': 4})
            with self.subTest(payload=payload), self.assertRaises(ValueError):
                observer.line('QA_REPLAY_RESOURCES ' + payload)
        for mode in ('duplicate', 'wrong-room', 'wrong-tick', 'pending', 'wrong-state'):
            observer = InventoryObserver()
            observer.raw(1)
            observer.state({'tick': 1, 'room': 256, 'state': 3 if mode == 'wrong-state' else 4})
            row = {'tick': 2 if mode == 'wrong-tick' else 1, 'continue_count': 0,
                   'retry_ready': int(mode == 'wrong-state')}
            if mode == 'duplicate':
                observer.line('QA_REPLAY_RESOURCES ' + json.dumps(row))
            if mode == 'wrong-room':
                row['key_cards'] = 0
            if mode == 'pending':
                observer.raw(2)
            with self.subTest(mode=mode), self.assertRaises(ValueError):
                observer.line('QA_REPLAY_RESOURCES ' + json.dumps(row))

    def test_room_reload_distinguishes_placed_restored_and_serialized_items(self):
        observer = InventoryObserver()
        for tick, counts in enumerate(([0x3d3, 1, 0, 0], [0x3d3, 1, 1, 1]), 1):
            observer.raw(tick)
            observer.line('QA_ROOM_ITEMS ' + json.dumps(
                dict(room=0x101, scan_complete=True, by_kind=[counts])))
            observer.state(dict(tick=tick, room=0x101))
        self.assertEqual(observer.finish()['room_item_loads'], [
            dict(tick=1, room=0x101, by_kind=[[0x3d3, 1, 0, 0]]),
            dict(tick=2, room=0x101, by_kind=[[0x3d3, 1, 1, 1]])])

    def test_room_census_requires_complete_scan_and_matching_room(self):
        observer = InventoryObserver()
        observer.raw(1)
        for rows, complete in (([], False), ([[0x3d3, -1, 0, 0]], True),
                               ([[0x3d3, 1, 0, 0]] * 2, True)):
            with self.assertRaises(ValueError):
                observer.line('QA_ROOM_ITEMS ' + json.dumps(
                    dict(room=0x101, scan_complete=complete, by_kind=rows)))
        event = 'QA_ROOM_ITEMS ' + json.dumps(dict(room=0x101, scan_complete=True, by_kind=[]))
        observer.line(event)
        with self.assertRaises(ValueError):
            observer.line(event)
        with self.assertRaises(ValueError):
            observer.state(dict(tick=1, room=0x102))

    def test_adjacent_changes(self):
        observer = InventoryObserver()
        for tick, count in enumerate((0, 0, 1, 0), 1):
            sample(observer, tick, count)
        result = observer.finish()
        self.assertEqual(result['observation_count'], 4)
        self.assertEqual([c['delta'] for c in result['adjacent_tick_changes']], [1, -1])
        self.assertEqual(result['continuous_intervals'], [{'first_tick': 1, 'last_tick': 4, 'count': 4}])

    def test_gap_never_infers_change(self):
        observer = InventoryObserver()
        sample(observer, 1, 0)
        sample(observer, 2)
        sample(observer, 3, 1)
        result = observer.finish()
        self.assertEqual(len(result['continuous_intervals']), 2)
        self.assertEqual(result['adjacent_tick_changes'], [])
        self.assertEqual(result['unobserved_r101_ticks'], 1)

    def test_missing_observer_unknown(self):
        observer = InventoryObserver()
        sample(observer, 1)
        self.assertEqual(observer.finish()['status'], 'unknown-no-observer')

    def test_invalid_resource_rows(self):
        for payload in ('{}', '{"tick":1,"key_cards":true}',
                        '{"tick":1,"key_cards":-1}',
                        '{"tick":1,"key_cards":0,"key_cards":1}',
                        '{"tick":2,"key_cards":0}',
                        '{"tick":1,"key_cards":0,"extra":0}'):
            with self.subTest(payload=payload):
                observer = InventoryObserver()
                sample(observer, 1)
                with self.assertRaises(ValueError):
                    observer.line('QA_R101_RESOURCES ' + payload)

    def test_duplicate_wrong_room_and_pending_raw(self):
        for mode in ('duplicate', 'room', 'pending'):
            observer = InventoryObserver()
            sample(observer, 1, 0 if mode == 'duplicate' else None,
                   room=258 if mode == 'room' else 257)
            if mode == 'pending':
                observer.raw(2)
            with self.assertRaises(ValueError):
                observer.line('QA_R101_RESOURCES {"tick":1,"key_cards":0}')

    def test_empty_missing_pair_and_noncontinuous(self):
        with self.assertRaises(ValueError):
            InventoryObserver().finish()
        observer = InventoryObserver()
        observer.raw(1)
        with self.assertRaises(ValueError):
            observer.finish()
        with self.assertRaises(ValueError):
            observer.raw(2)
        with self.assertRaises(ValueError):
            InventoryObserver().raw(2)

    def test_output_cannot_replace_the_observed_trace(self):
        with tempfile.TemporaryDirectory() as tmp:
            log = Path(tmp) / 'input.log'
            content = b'QA_R200_APPLIED 0 0 0 0 0 0 0 0 1\n'
            log.write_bytes(content)
            result = subprocess.run([sys.executable, '-B', str(ROOT / 'tools/replay_inventory.py'),
                                     str(log), '--output', str(log)], capture_output=True)
            self.assertEqual(result.returncode, 2)
            self.assertIn(b'input replay log', result.stderr)
            self.assertEqual(log.read_bytes(), content)

    def test_stream_and_truncated_last_line(self):
        directory = ROOT / '.work/tests'
        directory.mkdir(parents=True, exist_ok=True)
        text = ('QA_R200_APPLIED 0 0 0 0 0 0 0 0 1\n'
                'QA_NATIVE_STATE {"tick":1,"room":257}\n'
                'QA_R101_RESOURCES {"tick":1,"key_cards":0}\n')
        with tempfile.TemporaryDirectory(dir=directory) as tmp:
            path = Path(tmp) / 'stderr.log'
            path.write_text(text)
            self.assertEqual(summarize(path, watch)['last']['key_cards'], 0)
            path.write_text(text.rstrip())
            with self.assertRaises(ValueError):
                summarize(path, watch)


if __name__ == '__main__':
    unittest.main()
