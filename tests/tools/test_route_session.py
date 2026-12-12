import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import Mock, patch
import hashlib

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
import route_session as session


class RouteSessionTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.steps = [dict(frames=3, buttons=16384, pulse_every=2),
                      dict(frames=30, walk=[11, -14.2]), dict(finish=True)]
        self.boundaries = [dict(tick=t, segment=i) for i, t in enumerate((1, 4, 6))]
        self.log = self.root/'stderr.log'
        self.log.write_bytes(b'prefix\n' + b''.join(b'QA_ROUTE_READY ' + json.dumps(row).encode() + b'\r\n'
                                                       for row in self.boundaries))

    def test_preview_requires_current_complete_roster(self):
        lines = [b'QA_NATIVE_STATE {"tick":5,"room":258,"player":[1],"xyz":[1065353216,0,0]}',
                 b'QA_R102_ROOM_POST {"tick":4,"room":258,"door_bit29":true}',
                 b'NATIVE_ENEMY_ROSTER {"tick":5,"room":258,"room_epoch":3,"status":0,"count":1,"player_yaw_bits":0}']
        self.assertEqual(session.reading(lines, 4), {})
        self.assertEqual(session.reading(lines, 5), dict(room=258, player=[1], xyz=[1., 0., 0.]))
        lines.append(b'NATIVE_ENEMY_STATE {"tick":5,"room":258,"room_epoch":3,"stamp":4,"hp":298,"state":[0,22,1],"position_bits":[0,0,0]}')
        self.assertEqual(session.reading(lines, 5)['enemies'][0]['stamp'], 4)
        self.assertNotIn('gate', session.reading(lines, 5))

    def test_parameter_validation(self):
        session.validate(self.steps, 99)
        for step in [dict(finish=1), dict(finish=True, frames=2), dict(frames=1, x=32768),
                     dict(frames=2, pulse_every=0), dict(frames=25), dict(frames=True),
                     dict(frames=4, walk=[0, float('inf')]), dict(frames=1, walk=[0]),
                     dict(frames=1, walk=[0, 1], buttons=0), dict(frames=1, walk=[0, 1], radius=5)]:
            with self.subTest(step=step), self.assertRaises(ValueError):
                session.command(step, 24)
        with self.assertRaises(ValueError):
            session.validate([dict(finish=True), dict(frames=2)], 30)

    def test_preset_wire_and_trace(self):
        child = Mock(stdin=io.BytesIO())
        child.poll.side_effect = [None, 0]
        child.wait.return_value = 0
        self.assertEqual(session.drive(child, self.root, self.steps, 1, 99), 0)
        self.assertEqual(child.stdin.getvalue(), b'pad 3 16384 0 0 0 0 0 0 1 2\nwalk 30 11 -14.2 0.6\nfinish\n')
        text = self.log.read_text().replace('QA_ROUTE_READY {\"tick\": 6, \"segment\": 2}',
            'QA_WAYPOINT_REACHED {\"tick\":6,\"index\":0,\"x\":11.0,\"z\":-14.2}\nQA_ROUTE_READY {\"tick\": 6, \"segment\": 2}')
        self.log.write_text(text + 'QA_ROUTE_COMPLETE {\"tick\":6,\"segments\":2}\n')
        config = {'cap': 99, 'from': 1, 'room': 258, 'route': self.steps}
        applied = [(i, 16384 if i in (1, 3) else 0, 0, 0, 0, 0, 0, 0, 1) for i in range(6)]
        states = [self.state(i+1, (11, 0, -14.2)) for i in range(6)]
        def check(completed):
            session.check_trace(self.root, config, states, applied, completed, 0)
        finished = [dict(tick=6, segments=2)]
        check(finished)
        with self.assertRaisesRegex(ValueError, 'completion'):
            check([dict(tick=6, segments=3)])
        with self.assertRaisesRegex(ValueError, 'preset'):
            session.send(self.root, 0, 1, self.steps[0])
        applied[2] = applied[1]
        with self.assertRaisesRegex(ValueError, 'raw/state|pad samples'):
            check(finished)

    def test_no_input_at_idle_timeout(self):
        child = Mock(stdin=io.BytesIO())
        child.poll.return_value = None
        with self.assertRaisesRegex(TimeoutError, 'idle'):
            session.drive(child, self.root, [], 1, 99, idle=0)
        self.assertEqual(child.stdin.getvalue(), b'')
        self.assertFalse(list(self.root.glob('sent-*')))

    def test_live_segment_rejects_stale_or_duplicate(self):
        session.publish(self.root/'ready-000.json', dict(tick=1, segment=0, remaining=2, preset=False))
        with self.assertRaisesRegex(ValueError, 'stale'):
            session.send(self.root, 0, 2, dict(frames=1))
        with self.assertRaisesRegex(ValueError, 'budget'):
            session.send(self.root, 0, 1, dict(frames=3))
        session.send(self.root, 0, 1, dict(frames=1))
        with self.assertRaises(FileExistsError):
            session.send(self.root, 0, 1, dict(frames=2))
        self.assertEqual(json.loads((self.root/'input-000.json').read_bytes())['step'], dict(frames=1))

    def test_invalid_handshake_rejected_before_writing(self):
        child = Mock(stdin=io.BytesIO())
        child.poll.return_value = None
        with self.assertRaisesRegex(ValueError, 'boundary'):
            session.drive(child, self.root, self.steps, 2, 99)
        self.assertFalse(child.stdin.getvalue())


    @staticmethod
    def state(tick, xyz=(0, 0, 0), **changes):
        row = dict(tick=tick, room=258, phase=0, state=4, frontier='00000000', player=[1],
                   xyz=[session.struct.unpack('<I', session.struct.pack('<f', n))[0] for n in xyz])
        row.update(changes)
        return row

    def trace(self, steps, ticks, end=None, events=None, code=0, reason='frontier', terminal=None):
        end = end if end is not None else ticks[-1]
        config = dict(cap=99, **{'from': 1}, room=258, route=steps)
        states = [self.state(i+1) for i in range(end)]
        if terminal:
            states[-1].update(terminal)
        applied = [(i, 0, 0, 0, 0, 0, 0, 0, 1) for i in range(end)]
        lines = []
        for i, tick in enumerate(ticks):
            row = dict(tick=tick, segment=i)
            lines.append('QA_ROUTE_READY ' + json.dumps(row))
            session.publish(self.root/f'sent-{i:03}.json',
                            dict(**row, step=steps[i], wire=session.command(steps[i], 99-tick)))
            for event in (events or {}).get(i, []):
                lines.append('QA_WAYPOINT_REACHED ' + json.dumps(event))
        completed = [dict(tick=end, segments=len(ticks)-1)] if code == 0 else []
        if completed:
            lines.append('QA_ROUTE_COMPLETE ' + json.dumps(completed[0]))
        else:
            lines.append('QA_ROUTE_STOP ' + json.dumps(dict(tick=end, segments=max(0, len(ticks)-1), reason=reason)))
        self.log.write_text('\n'.join(lines)+'\n')
        return config, states, applied, completed, code

    def check(self, args):
        return session.check_trace(self.root, *args)

    def test_zero_progress_walk_requires_reached_and_real_position(self):
        steps = [dict(frames=30, walk=[0, 0]), dict(finish=True)]
        args = self.trace(steps, [1, 1], events={0: [dict(tick=1, index=0, x=0, z=0)]})
        self.assertEqual(self.check(args)['walks'][0]['outcome'], 'reached')
        args[1][-1]['xyz'][0] = self.state(1, (2, 0, 0))['xyz'][0]
        with self.assertRaisesRegex(ValueError, 'real position'):
            self.check(args)
        self.log.write_text(self.log.read_text().replace('QA_WAYPOINT_REACHED', 'OTHER'))
        with self.assertRaisesRegex(ValueError, 'lacks reached'):
            self.check(args)

    def test_same_tick_walk_events_are_assigned_in_command_order(self):
        steps = [dict(frames=30, walk=[0, 0]), dict(frames=30, walk=[.1, 0]), dict(finish=True)]
        event = dict(tick=1, index=0, x=0, z=0)
        args = self.trace(steps, [1, 1, 1], events={0: [event], 1: [event]})
        self.assertEqual(len(self.check(args)['walks']), 2)
        args[0]['route'][1]['walk'] = [5, 0]
        sent = json.loads((self.root/'sent-001.json').read_bytes())
        sent['step'] = args[0]['route'][1]
        sent['wire'] = session.command(sent['step'], 98)
        (self.root/'sent-001.json').write_text(json.dumps(sent))
        with self.assertRaisesRegex(ValueError, 'real position'):
            self.check(args)

    def test_float32_radius_edge_and_six_decimal_print_are_distinct(self):
        steps = [dict(frames=30, walk=[0, 0], radius=.05), dict(finish=True)]
        edge = session.binary32(.05)
        args = self.trace(steps, [1, 1], events={0: [dict(tick=1, index=0, x=.05, z=0)]})
        args[1][-1]['xyz'] = self.state(1, (edge, 0, 0))['xyz']
        self.assertTrue(self.check(args)['walks'][0]['at_target'])
        args[1][-1]['xyz'][0] += 1  # Same %.6f print; actually outside radius.
        with self.assertRaisesRegex(ValueError, 'real position'):
            self.check(args)

    def test_exact_max_frames_can_arrive_without_reached_log(self):
        steps = [dict(frames=2, walk=[1, 0], radius=.1), dict(finish=True)]
        args = self.trace(steps, [1, 3], terminal=dict(xyz=self.state(3, (1, 0, 0))['xyz']))
        proof = self.check(args)
        self.assertEqual(proof['walks'][0]['outcome'], 'max_frames')
        self.assertTrue(proof['walks'][0]['at_target'])
        args[1][-1]['xyz'] = self.state(3)['xyz']
        proof = self.check(args)
        self.assertTrue(proof['controller_finished'])
        self.assertFalse(proof['walks'][0]['at_target'])  # Finish is not navigation/room clear.

    def test_frontier_interrupts_walk_without_forged_early_completion(self):
        args = self.trace([dict(frames=30, walk=[11, -14.2])], [1], end=3, code=4,
                          terminal=dict(phase=1, frontier='0012C0F8'))
        proof = self.check(args)
        self.assertFalse(proof['controller_finished'])
        self.assertEqual(proof['walks'][0]['outcome'], 'interrupted')
        self.log.write_text(self.log.read_text().replace('QA_ROUTE_STOP', 'OTHER'))
        with self.assertRaisesRegex(ValueError, 'stop/exit'):
            self.check(args)

    def test_hp_zero_interrupt_preserves_partial_walk(self):
        args = self.trace([dict(frames=30, walk=[11, -14.2])], [1], end=3, code=3,
                          reason='player_dead', terminal=dict(player=[0]))
        self.assertEqual(self.check(args)['walks'][0]['outcome'], 'interrupted')
        args[1][-1]['player'] = [1]
        with self.assertRaisesRegex(ValueError, 'stop differs'):
            self.check(args)

    def test_native_frontier_before_first_command_keeps_verification_path(self):
        args = self.trace([], [], end=1, code=4, terminal=dict(phase=1, frontier='0020A178'))
        self.assertTrue(self.check(args)['stopped_before_command'])
        args[1][-1]['phase'] = 0
        with self.assertRaisesRegex(ValueError, 'terminal'):
            self.check(args)

    def test_reached_event_cannot_move_to_the_next_walk(self):
        steps = [dict(frames=30, walk=[0, 0]), dict(finish=True)]
        args = self.trace(steps, [1, 1], events={1: [dict(tick=1, index=0, x=0, z=0)]})
        with self.assertRaisesRegex(ValueError, 'lacks reached'):
            self.check(args)

    def test_total_timeout_writes_no_input(self):
        child = Mock(stdin=io.BytesIO())
        child.poll.return_value = None
        with self.assertRaisesRegex(TimeoutError, 'total'):
            session.drive(child, self.root, [], 1, 99, timeout=0)
        self.assertFalse(child.stdin.getvalue())
        self.assertFalse(list(self.root.glob('sent-*')))

    def test_controller_failure_archives_trace_and_preserves_primary_exception(self):
        class Child:
            returncode = None
            stdin = Mock()
            def poll(self): return self.returncode
            def kill(self): self.returncode = -9
            def wait(self): return self.returncode
        child = Child()
        child.stdin.close.side_effect = BrokenPipeError('closed')
        permit = Mock()
        permit.popen.return_value = child
        last = self.state(5)
        self.log.write_bytes(('QA_NATIVE_STATE '+json.dumps(last)+'\nQA_NATIVE_STATE {').encode())
        with (self.root/'stdout.log').open('wb') as out, self.log.open('ab') as err:
            with patch.object(session, 'drive', side_effect=TimeoutError('route idle timeout')):
                with self.assertRaisesRegex(TimeoutError, 'idle'):
                    session.run(permit, ['fixture'], {}, self.root, out, err,
                                dict(route=[], **{'from': 1}, cap=99))
        result = json.loads((self.root/'controller-failure.json').read_bytes())
        self.assertEqual(result['status'], 'unverified-controller-failure')
        self.assertEqual(result['error_type'], 'TimeoutError')
        self.assertEqual(result['last_complete_state'], last)
        self.assertEqual(result['returncode'], -9)
        self.assertTrue(result['terminated_by_controller'])
        self.assertEqual(result['cleanup_errors'], ['BrokenPipeError'])
        self.assertFalse(result['stock_verification_performed'])
        self.assertEqual(result['evidence_sha256']['stderr.log'], hashlib.sha256(self.log.read_bytes()).hexdigest())
        child.stdin.close.assert_called_once()


    def test_wire_float_avoids_double_rounding_at_float32_midpoint(self):
        # This binary64 value prints just above the midpoint. strtof rounds up;
        # casting the binary64 midpoint straight to float32 instead rounds down.
        text = '1.0000000596046448'
        self.assertEqual(session.binary32(float(text)), 1.)
        self.assertGreater(session.wire_float(text), 1.)

    def test_frontier_lost_pose_does_not_require_navigation_certificate(self):
        args = self.trace([dict(frames=30, walk=[11, -14.2])], [1], end=3, code=4,
                          terminal=dict(phase=1, frontier='0012C0F8', xyz=[0x7fc00000, 0, 0]))
        walk = self.check(args)['walks'][0]
        self.assertIsNone(walk['at_target'])
        self.assertEqual(walk['outcome'], 'interrupted')

    def test_duplicate_protocol_keys_and_premature_complete_are_rejected(self):
        args = self.trace([dict(finish=True)], [1])
        original = self.log.read_text()
        self.log.write_text(original.replace('"segment": 0', '"segment": 0, "segment": 0'))
        with self.assertRaisesRegex(ValueError, 'duplicate route'):
            self.check(args)
        self.log.write_text('\n'.join(reversed(original.splitlines()))+'\n')
        with self.assertRaisesRegex(ValueError, 'completion'):
            self.check(args)

    def test_launch_failure_also_has_unverified_evidence_receipt(self):
        permit = Mock()
        permit.popen.side_effect = OSError('fixture launch failure')
        with (self.root/'stdout.log').open('wb') as out, self.log.open('ab') as err:
            with self.assertRaisesRegex(OSError, 'launch failure'):
                session.run(permit, ['fixture'], {}, self.root, out, err,
                            dict(route=[], **{'from': 1}, cap=99))
        result = json.loads((self.root/'controller-failure.json').read_bytes())
        self.assertEqual(result['error_type'], 'OSError')
        self.assertIsNone(result['returncode'])
        self.assertFalse(result['terminated_by_controller'])
        self.assertFalse(result['controller_complete'])

    def test_natural_child_frontier_is_not_killed_during_controller_error(self):
        child = Mock(stdin=io.BytesIO())
        child.returncode = 4
        child.poll.return_value = 4
        child.wait.return_value = 4
        permit = Mock()
        permit.popen.return_value = child
        with (self.root/'stdout.log').open('wb') as out, self.log.open('ab') as err:
            with patch.object(session, 'drive', side_effect=BrokenPipeError('already stopped')):
                with self.assertRaises(BrokenPipeError):
                    session.run(permit, ['fixture'], {}, self.root, out, err,
                                dict(route=[], **{'from': 1}, cap=99))
        child.kill.assert_not_called()
        result = json.loads((self.root/'controller-failure.json').read_bytes())
        self.assertEqual(result['returncode'], 4)
        self.assertFalse(result['terminated_by_controller'])
