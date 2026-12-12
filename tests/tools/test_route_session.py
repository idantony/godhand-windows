import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import Mock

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
        config = {'cap': 99, 'from': 1, 'room': 258, 'route': self.steps}
        applied = [(i, 16384 if i in (1, 3) else 0, 0, 0, 0, 0, 0, 0, 1) for i in range(6)]
        states = [dict(tick=i+1, room=258, phase=0) for i in range(6)]
        def check(completed):
            session.check_trace(self.root, config, states, applied, completed, 0)
        finished = [dict(tick=6, segments=2)]
        check(finished)
        with self.assertRaisesRegex(ValueError, 'completion'):
            check([dict(tick=6, segments=3)])
        with self.assertRaisesRegex(ValueError, 'preset'):
            session.send(self.root, 0, 1, self.steps[0])
        applied[2] = applied[1]
        with self.assertRaisesRegex(ValueError, 'pad samples'):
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
