import contextlib
import io
import json
import unittest
from pathlib import Path
from runpy import run_path
from unittest.mock import patch

tool = run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "plan-sound-prefix.py"))
plan = tool["plan"]


def poll(tick, epoch, room, target, nodes=0, ready=1):
    return tick, epoch, room, target, 5, 2, 1, nodes, ready


class SoundPrefixTest(unittest.TestCase):
    def repeated_route(self):
        # Two earlier occurrences of R021 must not select the wrong R003 prefix.
        return [poll(10, 1, 0x21, 3), poll(20, 2, 3, 0x21),
                poll(30, 3, 0x21, 3, 2, 0), poll(31, 3, 0x21, 3),
                poll(40, 4, 3, 0x300), poll(50, 5, 0x300, 0x21),
                poll(60, 6, 0x21, 3, 1, 0), poll(61, 6, 0x21, 3)]

    def test_count_only_completed_arrivals(self):
        rows = [poll(2, 1, 1, 5, 7, 0), poll(3, 1, 1, 5),
                poll(9, 2, 5, 3), poll(15, 3, 3, 5, 0, 0), poll(16, 3, 3, 5)]
        self.assertEqual(plan(rows, 5, 1)["through_tick"], 4)
        self.assertEqual(plan(rows, 5, 2), dict(through_tick=17, epoch=3, source_room=3,
                                               target_room=5, arrival=2, polls=5))
        for visit in (0, 2):
            with self.assertRaises(ValueError):
                plan(rows[:-1], 5, visit)

    def test_reject_crossed_and_invalid_waits(self):
        start = poll(2, 1, 1, 5, 7, 0)
        for rows in ([start, poll(3, 2, 1, 5)], [start, poll(3, 1, 4, 5)],
                     [start, poll(2, 1, 1, 5)], [poll(2, 1, 1, 5, 1)],
                     [poll(1, 1, 1, 3), poll(2, 1, 1, 5)]):
            with self.assertRaises(ValueError):
                plan(rows, 5, 1)

    def test_after_tick_preserves_absolute_prefix_and_visit_order(self):
        rows = self.repeated_route()
        self.assertEqual(plan(rows, 3)["through_tick"], 11)
        self.assertEqual(plan(iter(rows), 3, after_tick=20),
                         dict(through_tick=32, epoch=3, source_room=0x21,
                              target_room=3, arrival=2, polls=4))
        self.assertEqual(plan(rows, 3, 2, after_tick=20)["through_tick"], 62)
        # A boundary inside the measured wait still includes all its polls.
        self.assertEqual(plan(rows, 3, after_tick=30)["polls"], 4)
        self.assertEqual(plan(rows, 3, after_tick=31)["arrival"], 3)
        self.assertEqual(plan(rows, 0x21, after_tick=20)["through_tick"], 51)

    def test_last_and_after_tick_do_not_invent_missing_releases(self):
        rows = self.repeated_route()
        self.assertEqual(plan(iter(rows), 3, last=True),
                         dict(through_tick=62, epoch=6, source_room=0x21,
                              target_room=3, arrival=3, polls=8))
        self.assertEqual(plan(rows, 3, after_tick=31, last=True)["arrival"], 3)
        for kwargs in ({"after_tick": 61}, {"after_tick": 61, "last": True},
                       {"after_tick": 31, "visit": 2}):
            with self.subTest(kwargs=kwargs), self.assertRaises(ValueError):
                plan(rows, 3, **kwargs)
        for kwargs in ({"last": True}, {"after_tick": 50}):
            with self.subTest(kwargs=kwargs), self.assertRaises(ValueError):
                plan(rows[:-1], 3, **kwargs)
        with self.assertRaises(ValueError):
            plan([], 3, last=True)

    def test_filtered_prefix_still_rejects_duplicate_or_unordered_rows(self):
        rows = self.repeated_route()
        for bad in (rows[:1] + rows, list(reversed(rows)),
                    [poll(10, 1, 0x21, 3, 2, 0)] + rows[1:],
                    rows + [poll(62, 5, 0x21, 3)]):
            # Request a boundary beyond the malformed row so it belongs to
            # the inspected prefix; the default still stops at its boundary.
            for kwargs in ({"after_tick": 100}, {"last": True}):
                with self.subTest(bad=bad, kwargs=kwargs), self.assertRaises(ValueError):
                    plan(bad, 3, **kwargs)

    def test_default_keeps_legacy_prefix_only_validation(self):
        rows = self.repeated_route() + [poll(62, 5, 0x21, 3)]
        self.assertEqual(plan(rows, 3, 1)["through_tick"], 11)

    def test_selection_argument_errors(self):
        for kwargs in ({"after_tick": -1}, {"after_tick": True},
                       {"after_tick": 1.5}, {"last": True, "visit": 2}):
            with self.subTest(kwargs=kwargs), self.assertRaises(ValueError):
                plan(self.repeated_route(), 3, **kwargs)

    def test_cli_selects_later_r021_to_003(self):
        output = io.StringIO()
        # main's globals belong to run_path, so patch its actual reader binding.
        with patch.dict(tool["main"].__globals__,
                        {"run_path": lambda _: {"records": lambda _: self.repeated_route()}}), \
                patch("sys.argv", ["plan-sound-prefix.py", "observed.log", "0x3",
                                   "--after-tick", "31", "--last"]), \
                contextlib.redirect_stdout(output):
            tool["main"]()
        self.assertEqual(json.loads(output.getvalue())["through_tick"], 62)

    def test_cli_rejects_ambiguous_visit_and_last(self):
        with patch("sys.argv", ["plan-sound-prefix.py", "observed.log", "3",
                               "--visit", "2", "--last"]), \
                contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as error:
            tool["main"]()
        self.assertEqual(error.exception.code, 2)
