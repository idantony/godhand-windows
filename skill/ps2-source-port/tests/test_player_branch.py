import json
from pathlib import Path
import runpy
import unittest


check = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" /
                           "check-player-branch.py"))["check"]


class Branch(unittest.TestCase):
    expected = [(10, 70, 1, 9, 1, 1, 0), (11, 0, 1, 9, 3, 1, 1)]

    def rows(self):
        lines = [b"unrelated record"]
        for tick, hp, first, second, phase, continues, ready in self.expected:
            for name, row in [
                ("QA_NATIVE_STATE", dict(tick=tick, room=514, player=[hp, 0, 0, first, second, phase])),
                ("QA_REPLAY_RESOURCES", dict(tick=tick, continue_count=continues, retry_ready=ready)),
            ]:
                lines.append(name.encode() + b" " + json.dumps(row).encode())
        return lines

    def test_once(self):
        self.assertEqual(check(iter(self.rows()), 514, self.expected), [10, 11])

    def test_incomplete_or_repeated_stream(self):
        lines = self.rows()
        for data in [lines[:-1], lines[2:], lines + [lines[-1]], list(reversed(lines))]:
            with self.assertRaises(ValueError):
                check(data, 514, self.expected)

    def test_wrong_outcome(self):
        with self.assertRaises(ValueError):
            check(self.rows(), 513, self.expected)
        for index in range(7):
            altered = list(self.expected[-1])
            altered[index] += 1
            with self.assertRaises(ValueError):
                check(self.rows(), 514, [altered])
