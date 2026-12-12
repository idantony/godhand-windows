import copy
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

spec = importlib.util.spec_from_file_location('gate', Path(__file__).resolve().parents[2] / 'tools/verify-r102-gate.py')
gate = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gate)


class GateTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.case = Path(temp.name)
        self.rows = []
        self.event_rows = []
        left, right = gate.scalar(3226482720), gate.scalar(1087890416)
        initial = right
        steps = []
        while gate.f32(right - initial) <= 5:
            left, right = gate.f32(left - gate.f32(.1)), gate.f32(right + gate.f32(.1))
            steps.append(dict(step=len(steps) + 1, left_x_bits=gate.bits(left), right_x_bits=gate.bits(right)))
        self.end_tick = 4 + len(steps)
        self.last = self.end_tick + 4
        for tick in range(1, self.last + 1):
            self.rows.append(('QA_R200_APPLIED', ' '.join(map(str, [tick - 1] + [0] * 8))))
            def event(name, **fields):
                row = dict(event=name, room_epoch=7, frame_clock=tick + 1000, pc=0, result=0, **fields)
                self.rows.append(('QA_R102_GATE_TRACE', row))
                self.event_rows.append(row)
            if tick == 3:
                event('trigger', defeated=6, dead2=1, dead16=1, area_id=15, player_state=0x10200, player15f4=0x520)
                event('split_task_started')
                for stamp in (25, 26, 10, 19, 63):
                    event('stamp_set', stamp=stamp, actor_present=1)
            if tick == 4:
                event('split_begin')
                event('collision_disabled', key=gate.OM094_SCROLL_KEY, changed_triangles=1)
                event('panels_begin', left_x_bits=3226482720, right_x_bits=1087890416)
            if 4 <= tick < self.end_tick:
                event('panels_move', **steps[tick - 4])
            if tick == self.end_tick - 6:
                event('gate_end')  # The independent camera task ends before the panel task.
            if tick == self.end_tick:
                event('panels_end', **steps[-1])
                event('retire_mark')
                event('split_end')
            self.rows.append(('QA_R102_ROOM_POST', dict(tick=tick, room=258, completed=True,
                room_known=True, epoch=7, defeats=6, dead2=True, dead16=True,
                door_bit29=tick >= 3, area15_known=True, area15_inside=tick == 3)))
            self.rows.append(('QA_NATIVE_STATE', dict(tick=tick, phase=0, room=258, frontier='00000000',
                xyz=[gate.bits(1), gate.bits(.1), gate.bits(-34 if tick <= self.end_tick else -38)])))

    def write(self, rows=None, **comparison_fields):
        rows = self.rows if rows is None else rows
        text = ''.join(tag + ' ' + (value if type(value) is str else json.dumps(value)) + '\n' for tag, value in rows)
        trace = (text + 'CPU replay host cleanup complete\n').encode()
        comparison = dict(status='matched', from_tick=1, through_tick=self.last,
            matched=dict(raw=self.last, state=self.last), explicitly_ignored_fields=[], selected_fields='all JSON fields')
        comparison.update(comparison_fields)
        data = json.dumps(comparison).encode()
        terminal = next(value for tag, value in reversed(rows) if tag == 'QA_NATIVE_STATE')
        verification = dict(status='verified-prefix', through_tick=self.last, compared=comparison['matched'],
            comparison_sha256=hashlib.sha256(data).hexdigest(), trace_sha256=hashlib.sha256(trace).hexdigest(), terminal=terminal)
        (self.case / 'stderr.log').write_bytes(trace)
        (self.case / 'comparison.json').write_bytes(data)
        (self.case / 'verification.json').write_text(json.dumps(verification))

    def test_complete_gate_clock_is_not_tick_and_crossing_is_optional(self):
        self.write()
        result = gate.verify(self.case, True)
        self.assertEqual(result['status'], 'proved')
        self.assertEqual(result['panel_steps'], 50)
        self.assertEqual(result['events'][0]['tick'], 3)
        self.assertEqual(result['events'][0]['frame_clock'], 1003)
        self.assertEqual(result['crossing']['first']['tick'], self.end_tick + 1)
        self.assertEqual(gate.verify(self.case)['crossing']['status'], 'not_requested')

    def test_no_crossing_and_crossing_outside_door_or_epoch_not_inferred(self):
        for mode in ('no_crossing', 'outside_x', 'missing_epoch'):
            rows = copy.deepcopy(self.rows)
            for tag, value in rows:
                if tag == 'QA_NATIVE_STATE':
                    if mode == 'no_crossing':
                        value['xyz'][2] = gate.bits(-34)
                    elif mode == 'outside_x':
                        value['xyz'][0] = gate.bits(20)
            if mode == 'missing_epoch':
                rows = [(tag, value) for tag, value in rows if not (tag == 'QA_R102_ROOM_POST' and value['tick'] > self.end_tick)]
            self.write(rows)
            self.assertEqual(gate.verify(self.case, True)['crossing']['status'], 'not_observed_in_verified_window')

    def test_hash_and_verification_failures(self):
        for name, change in [('trace_sha256', '0' * 64), ('comparison_sha256', '0' * 64),
                             ('status', 'failed'), ('terminal', {})]:
            self.write()
            p = self.case / 'verification.json'
            data = json.loads(p.read_text()); data[name] = change; p.write_text(json.dumps(data))
            with self.assertRaises(ValueError):
                gate.verify(self.case)
        self.write(explicitly_ignored_fields=['rng'])
        with self.assertRaises(ValueError):
            gate.verify(self.case)

    def test_raw_bounds_partial_and_duplicate_json_or_events_refused(self):
        for bad in ('0 0 0', '0 0 40000 0 0 0 0 0 1', '0 0 0 0 0 0 0 0 2'):
            rows = copy.deepcopy(self.rows); rows[0] = ('QA_R200_APPLIED', bad); self.write(rows)
            with self.assertRaises(ValueError): gate.verify(self.case)
        rows = copy.deepcopy(self.rows)
        target = next(index for index, (tag, value) in enumerate(rows) if tag == 'QA_R102_GATE_TRACE')
        rows.insert(target, copy.deepcopy(rows[target])); self.write(rows)
        with self.assertRaises(ValueError): gate.verify(self.case)
        self.write()
        data = (self.case / 'stderr.log').read_bytes().removesuffix(b'CPU replay host cleanup complete\n')
        (self.case / 'stderr.log').write_bytes(data)
        v = json.loads((self.case / 'verification.json').read_text())
        v['trace_sha256'] = hashlib.sha256(data).hexdigest()
        (self.case / 'verification.json').write_text(json.dumps(v))
        with self.assertRaises(ValueError): gate.verify(self.case)
        self.write()
        p = self.case / 'stderr.log'
        data = p.read_bytes().replace(b'"result": 0', b'"result": 1, "result": 0', 1)
        p.write_bytes(data)
        # Even a freshly rebound checksum must not legalize duplicate fields.
        v = json.loads((self.case / 'verification.json').read_text())
        v['trace_sha256'] = hashlib.sha256(data).hexdigest()
        (self.case / 'verification.json').write_text(json.dumps(v))
        with self.assertRaises(ValueError): gate.verify(self.case)

    def test_resigned_semantic_gate_tampering_is_refused(self):
        changes = [('trigger', 'defeated', 5), ('trigger', 'area_id', 14), ('trigger', 'player15f4', 0),
                   ('stamp_set', 'stamp', 63), ('stamp_set', 'actor_present', 0),
                   ('collision_disabled', 'changed_triangles', 0), ('collision_disabled', 'key', 1),
                   ('panels_move', 'left_x_bits', 0), ('panels_move', 'step', 2),
                   ('panels_end', 'right_x_bits', 0), ('retire_mark', 'result', -1),
                   ('split_end', 'pc', 1), ('gate_end', 'room_epoch', 8)]
        for event, field, value in changes:
            rows = copy.deepcopy(self.rows)
            target = next(v for t, v in rows if t == 'QA_R102_GATE_TRACE' and v['event'] == event)
            target[field] = value
            if field == 'player15f4':
                target['player_state'] = 0x701
            self.write(rows)
            with self.subTest(event=event, field=field), self.assertRaises(ValueError):
                gate.verify(self.case)
        for event in ('trigger', 'gate_end', 'panels_end', 'retire_mark', 'split_end'):
            self.write([(t, v) for t, v in self.rows if not (t == 'QA_R102_GATE_TRACE' and v['event'] == event)])
            with self.subTest(missing=event), self.assertRaises(ValueError):
                gate.verify(self.case)

    def test_resigned_tick_epoch_bit_and_raw_tampering_is_refused(self):
        for mode in ('missing_raw', 'missing_state', 'duplicate_state', 'partial_state', 'epoch_gap', 'bit_false', 'duplicate_room'):
            rows = copy.deepcopy(self.rows)
            for index, (tag, value) in enumerate(rows):
                if tag == 'QA_NATIVE_STATE' and value['tick'] == 5:
                    if mode == 'missing_state': rows.pop(index)
                    if mode == 'duplicate_state': rows.insert(index, (tag, value))
                    if mode == 'partial_state': value['phase'] = 1
                    break
            if mode == 'missing_raw':
                rows = [(t, v) for t, v in rows if not (t == 'QA_R200_APPLIED' and v.startswith('4 '))]
            for index, (tag, value) in enumerate(rows):
                if tag == 'QA_R102_ROOM_POST' and value['tick'] == 5:
                    if mode == 'epoch_gap': value['epoch'] = 8
                    if mode == 'bit_false': value['door_bit29'] = False
                    if mode == 'duplicate_room': rows.insert(index, (tag, value))
                    break
            self.write(rows)
            with self.subTest(mode=mode), self.assertRaises(ValueError):
                gate.verify(self.case)


if __name__ == '__main__':
    unittest.main()
