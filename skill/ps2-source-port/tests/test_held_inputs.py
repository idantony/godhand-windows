from io import BytesIO
import json
from pathlib import Path
import runpy
import unittest


inspect = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "check-held-inputs.py"))["inspect"]


class HeldControls(unittest.TestCase):
    def run_case(self, *, active=(), omit=None, ticks=range(6), rooms=(1, 1, 1, 1, 1, 1)):
        moves = (1, 2, 2, 2, 3, 3)
        log = b"unrelated message\n" + b"".join(
            b"FRAME " + json.dumps(dict(t=i, room=rooms[i], pl=dict(move=moves[i]))).encode() + b"\n"
            for i in ticks)
        tape = "".join(f"{i} {int(i in active)} 1\n" for i in range(5) if i != omit)
        return inspect(BytesIO(log), BytesIO(tape.encode()), 0, 5, tag="FRAME",
                       clock="t", counter="pl.move", neutral=(0, 1), offset=10)

    def test_active_edges(self):
        for tick in (1, 2, 3):
            r = self.run_case(active=(tick,))
            self.assertTrue(r["needs_reader_evidence"])
            self.assertEqual(r["holds"], [dict(room=1, update=2, first=11, last=13, active=[tick + 10])])

    def test_terminal_has_no_control(self):
        r = self.run_case(active=(0, 4))
        self.assertFalse(r["needs_reader_evidence"])
        self.assertEqual(len(r["holds"]), 1)

    def test_room_change(self):
        r = self.run_case(active=(1,), rooms=(1, 1, 2, 2, 2, 2))
        self.assertFalse(r["needs_reader_evidence"])
        self.assertEqual(r["holds"][0]["first"], 12)

    def test_missing_and_duplicate_ticks(self):
        for ticks in ((0, 1, 3, 4, 5), (0, 1, 1, 2, 3, 4, 5), range(5)):
            with self.assertRaises(ValueError):
                self.run_case(ticks=ticks)
        for i in range(5):
            with self.assertRaises(ValueError):
                self.run_case(omit=i)

    def test_wrong_tape_width(self):
        with self.assertRaises(ValueError):
            inspect(BytesIO(b'QA_NATIVE_STATE {"tick":0,"player":[10,1]}\n'), BytesIO(b"0 0\n"), 0, 1)


if __name__ == "__main__":
    unittest.main()
