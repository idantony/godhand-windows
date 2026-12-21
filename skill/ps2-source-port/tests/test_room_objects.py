import json
from pathlib import Path
from runpy import run_path
import unittest

tool = run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "check-room-objects.py"))
check, manifest = tool["check"], tool["manifest"]


def state(tick, room=1, stop=0):
    row = dict(tick=tick, room=room, state=4, frontier=stop, phase=0)
    return b"QA_NATIVE_STATE " + json.dumps(row).encode()


def obj(handle, kind=17, vt=1):
    return f"LAB_KIND id={handle} kind={kind:x} actual={kind:x} v={vt:x}\r\n".encode()


class Objects(unittest.TestCase):
    def test_each_visit_needs_distinct_handles(self):
        want = manifest([[1, 17, 2]])
        lines = [state(1), obj(2), state(2), obj(2), obj(3), state(3, 2),
                 obj(8), state(4), obj(2)]
        with self.assertRaisesRegex(ValueError, "tick 4"):
            check(lines, want)
        visits = check(lines + [obj(3), obj(4, 15)], want)
        self.assertEqual([v["observed"] for v in visits], [2, 2])

    def test_duplicates_bad_identities_and_stops(self):
        for bad in [obj(2), obj(2, vt=7), obj(2, kind=3), obj(3, vt=0), obj(0),
                    obj(3).replace(b"actual=11", b"actual=12"), b"LAB_KIND bad",
                    state(3), state(2, stop=5)]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                check([state(1), obj(2), bad], manifest([[1, 17, 2]]))

    def test_missing_rooms_and_bad_manifests(self):
        with self.assertRaisesRegex(ValueError, "missing rooms"):
            check([state(1, 2), obj(4)], manifest([[1, 17, 1]]))
        for rows in [[], [[1, 2, 0]], [[1, 1, 1]] * 2, [[True, 2, 1]], [[1, 2]]]:
            with self.assertRaises(ValueError):
                manifest(rows)
