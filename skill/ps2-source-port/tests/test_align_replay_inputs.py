import json
from pathlib import Path
from runpy import run_path
import unittest


tool = run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "align-replay-inputs.py"))
spans, align, source_tick = (tool[name] for name in ("spans", "align", "source_tick"))


def route(rooms, skip=1, stop=False):
    rows = [dict(tick=idx, room=room, state=4, phase=0, frontier=0)
            for idx, room in enumerate(rooms, 101)]
    if stop:
        rows[-1]["phase"] = 1
    stream = [b"QA_NATIVE_STATE " + json.dumps(row).encode() for row in rows]
    return spans(tool["visits"](stream), skip)


class InputAlignment(unittest.TestCase):
    def test_move_start_and_repeat_visits(self):
        ref = route([4, 1, 4, 4, 2, 4], 3)
        self.assertEqual(ref, [(4, 1, 103, 105), (2, 1, 105, 106), (4, 2, 106, 107)])
        mapping = align(ref, route([4, 2, 2, 2, 4]))
        self.assertEqual(mapping[0]["omitted"], 1)
        self.assertEqual([source_tick(mapping[1], tick) for tick in range(102, 105)],
                         [105, None, None])
        self.assertEqual(source_tick(mapping[2], 105), 106)
        for tick in (101, 105):
            with self.assertRaises(ValueError):
                source_tick(mapping[1], tick)

    def test_route_mismatch(self):
        for rooms in ([1], [1, 3], [1, 2, 1]):
            with self.assertRaises(ValueError):
                align(route([1, 2]), route(rooms))

    def test_failed_or_missing_visit(self):
        for start in (0, 2):
            with self.assertRaises(ValueError):
                route([1], start)
        with self.assertRaises(ValueError):
            route([1, 2], stop=True)


if __name__ == "__main__":
    unittest.main()
