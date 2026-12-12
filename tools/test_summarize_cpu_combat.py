import importlib.util
import json
import hashlib
from pathlib import Path
import tempfile
import math
import struct
import unittest

spec = importlib.util.spec_from_file_location('combat', Path(__file__).with_name('summarize-cpu-combat.py'))
combat = importlib.util.module_from_spec(spec)
spec.loader.exec_module(combat)


def seal(case):
    terminal = None
    for line in (case / 'stderr.log').read_text().splitlines():
        if line.startswith('QA_NATIVE_STATE '):
            terminal = json.loads(line.partition(' ')[2])
    (case / 'comparison.json').write_text('{"status":"matched"}')
    (case / 'verification.json').write_text(json.dumps(dict(
        status='verified-prefix', terminal=terminal,
        trace_sha256=hashlib.sha256((case / 'stderr.log').read_bytes()).hexdigest(),
        comparison_sha256=hashlib.sha256((case / 'comparison.json').read_bytes()).hexdigest())))


class SummaryTests(unittest.TestCase):
    def test_r102_pairs_only_complete_same_tick_before_partial_damage(self):
        with tempfile.TemporaryDirectory() as directory:
            case = Path(directory)
            lines = []
            for tick in (1, 2):
                common = dict(tick=tick, room=258)
                lines.append('NATIVE_ENEMY_STATE ' + json.dumps(dict(common, room_epoch=3, handle=7,
                    stamp=2, hp=12 if tick == 1 else 0)))
                lines.append('NATIVE_ENEMY_ROSTER ' + json.dumps(dict(common, room_epoch=3, status=0, count=1)))
                lines.append('QA_R102_ROOM_POST ' + json.dumps(dict(common, completed=tick == 1, room_known=tick == 1,
                    epoch=3 if tick == 1 else None, defeats=1, dead2=False, dead16=True, door_bit29=False,
                    area15_known=False, area15_inside=False)))
                lines.append('QA_NATIVE_STATE ' + json.dumps(dict(common, phase=tick - 1, player=[23 if tick == 1 else 0],
                    frontier='00000000' if tick == 1 else '0020A7E0')))
            log = case / 'stderr.log'
            log.write_text('\n'.join(lines) + '\n')
            seal(case)
            result = combat.summarize(case)
            self.assertEqual(result['terminal']['tick'], 2)
            self.assertEqual(result['last_complete_r102'], dict(tick=1, epoch=3, player_hp=23,
                enemies=[dict(handle=7, stamp=2, hp=12)], defeats=1, dead2=False, dead16=True,
                door_bit29=False, area15_inside=None))
            log.write_text(log.read_text().replace('"hp": 12', '"hp": 11'))
            self.assertIsNone(combat.summarize(case)['last_complete_r102'])
            log.write_text('\n'.join(lines[1:]) + '\n')
            seal(case)
            self.assertIsNone(combat.summarize(case)['last_complete_r102'])

    def test_positions_require_same_tick_complete_finite_members_and_trace(self):
        def bits(x):
            return struct.unpack('<I', struct.pack('<f', x))[0]
        with tempfile.TemporaryDirectory() as directory:
            case = Path(directory)
            lines = []
            for tick in range(1, 7):
                common = dict(tick=tick, room=258, room_epoch=3)
                for handle, x, z in [(9, 3, 4), (8, 0, 1.25)]:
                    point = [bits(x), bits(0), bits(z)]
                    if tick == 3 and handle == 9:
                        point[0] = bits(math.nan)
                    lines.append('NATIVE_ENEMY_STATE ' + json.dumps(dict(common, handle=handle,
                        stamp=255, hp=0 if handle == 8 else 1, position_bits=point)))
                lines.append('NATIVE_ENEMY_ROSTER ' + json.dumps(dict(common, status=0,
                    count=1 if tick == 2 else 2, player_yaw_bits=bits(math.pi / 2))))
                lines.append('QA_NATIVE_STATE ' + json.dumps(dict(tick=tick,
                    room=259 if tick == 4 else 258, phase=int(tick == 6), player=[21],
                    frontier='00271810' if tick == 6 else '00000000', xyz=[0, 0, 0])))
            log = case / 'stderr.log'
            log.write_text('\n'.join(lines) + '\n')
            seal(case)
            self.assertNotIn('positions', combat.summarize(case))
            result = combat.summarize(case, [6, 1, 2, 3, 4, 5, 5, 7], 1)
            self.assertEqual(result['missing_ticks'], [2, 3, 4, 6, 7])
            self.assertEqual([s['tick'] for s in result['positions']], [1, 5])
            rows = result['positions'][0]['nearest']
            self.assertEqual([(r['handle'], r['distance_xz']) for r in rows], [(8, 1.25)])
            self.assertAlmostEqual(rows[0]['relative_yaw_rad'], -math.pi / 2, places=6)
            log.write_text(log.read_text() + 'extra\n')
            result = combat.summarize(case, [1])
            self.assertEqual((result['positions'], result['missing_ticks']), ([], [1]))

    def test_epoch_reuse_gap_and_absence_are_observations(self):
        with tempfile.TemporaryDirectory() as directory:
            case = Path(directory)
            lines = []
            for tick, epoch, hp, count in [(1, 3, 10, 1), (2, 3, 0, 1), (3, 3, None, 0),
                                           (5, 3, 8, 1), (6, 4, 20, 1)]:
                if hp is not None:
                    lines.append('NATIVE_ENEMY_STATE ' + json.dumps(dict(tick=tick, room=258, room_epoch=epoch, handle=7, stamp=2, hp=hp)))
                lines.append('NATIVE_ENEMY_ROSTER ' + json.dumps(dict(tick=tick, room=258, room_epoch=epoch, status=0, count=count)))
                lines.append('QA_NATIVE_STATE ' + json.dumps(dict(tick=tick, room=258, player=[100], frontier='00000000')))
            (case / 'stderr.log').write_text('\n'.join(lines) + '\n')
            seal(case)
            result = combat.summarize(case)
            events = result['room_epochs'][0]['events']
            self.assertEqual([e['hp'] for e in events if e['observation'] == 'enemy_hp'], [10, 0, 8])
            self.assertEqual([e['tick'] for e in events if e['observation'] == 'absence_observed'], [3])
            self.assertFalse(any(e['observation'] == 'appearance_observed' for e in events))
            self.assertIsNone(result['room_epochs'][1]['events'][0]['previous_hp'])
            self.assertIsNone(result['cap_reached'])

    def test_missing_incomplete_and_malformed_do_not_infer_absence(self):
        with tempfile.TemporaryDirectory() as directory:
            case = Path(directory)
            (case / 'stderr.log').write_text('\n'.join([
                'NATIVE_ENEMY_STATE {"tick":1,"room":258,"room_epoch":3,"handle":7,"stamp":2,"hp":10}',
                'NATIVE_ENEMY_ROSTER {"tick":1,"room":258,"room_epoch":3,"status":0,"count":1}',
                'NATIVE_ENEMY_ROSTER {"tick":2,"room":258,"room_epoch":3,"status":1,"count":0}',
                'QA_NATIVE_STATE {broken',
            ]))
            result = combat.summarize(case)
            self.assertEqual(result['malformed_records'], 1)
            self.assertFalse(any(e['observation'] == 'absence_observed'
                                 for g in result['room_epochs'] for e in g['events']))
            self.assertIsNone(result['terminal']['tick'])

    def test_invalid_rosters_and_unverified_trace_never_infer(self):
        for mutation in ('duplicate_roster', 'missing_epoch', 'zero_epoch', 'duplicate_handle', 'wrong_room', 'wrong_epoch', 'tampered'):
            with self.subTest(mutation=mutation), tempfile.TemporaryDirectory() as directory:
                case = Path(directory)
                lines = []
                for tick in (1, 2):
                    roster = dict(tick=tick, room=258, room_epoch=3, status=0, count=1 if tick == 1 else 0)
                    enemy = dict(tick=tick, room=258, room_epoch=3, handle=7, stamp=2, hp=10)
                    if tick == 1:
                        if mutation == 'missing_epoch':
                            roster.pop('room_epoch')
                        if mutation == 'zero_epoch':
                            roster['room_epoch'] = 0
                        if mutation == 'wrong_room':
                            enemy['room'] = 259
                        if mutation == 'wrong_epoch':
                            enemy['room_epoch'] = 4
                        lines.append('NATIVE_ENEMY_STATE ' + json.dumps(enemy))
                        if mutation == 'duplicate_handle':
                            enemy['stamp'] = 9
                            lines.append('NATIVE_ENEMY_STATE ' + json.dumps(enemy))
                            roster['count'] = 2
                        if mutation == 'duplicate_roster':
                            lines.append('NATIVE_ENEMY_ROSTER ' + json.dumps(roster))
                    lines.append('NATIVE_ENEMY_ROSTER ' + json.dumps(roster))
                    lines.append('QA_NATIVE_STATE ' + json.dumps(dict(tick=tick, room=258, player=[100])))
                (case / 'stderr.log').write_text('\n'.join(lines) + '\n')
                seal(case)
                if mutation == 'tampered':
                    with (case / 'stderr.log').open('a') as stream:
                        stream.write('extra bytes\n')
                result = combat.summarize(case)
                self.assertFalse(any(e['observation'] in ('appearance_observed', 'absence_observed')
                                     for g in result['room_epochs'] for e in g['events']))
                if mutation == 'tampered':
                    self.assertEqual(result['integrity']['status'], 'failed')


if __name__ == '__main__':
    unittest.main()
