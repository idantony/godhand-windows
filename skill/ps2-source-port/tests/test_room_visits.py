import json
from pathlib import Path
from runpy import run_path
import unittest

tool = run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "compare-room-visits.py"))
visits, compare = tool["visits"], tool["compare"]


def record(tick, room, state=4, stop=0):
    row = dict(tick=tick, room=room, state=state, frontier=stop, phase=int(bool(stop)))
    return b"QA_NATIVE_STATE " + json.dumps(row).encode()


handoff = run_path(str(Path(__file__).resolve().parents[1] / "scripts" /
                       "check-room-window.py"))["check_handoffs"]


class RouteTests(unittest.TestCase):
    def test_repeat_rooms_and_missing_or_extra_visits(self):
        check = tool["require_live_route"]
        sequence = visits([record(n, r) for n, r in enumerate([1, 2, 1, 1])])
        check(sequence, [1, 2, 1], 2)
        for route in ([], [1, 2], [2, 1], [1, 2, 1, 3], [1, 3, 1]):
            with self.subTest(route=route), self.assertRaises(ValueError):
                check(sequence, route, 1)

    def test_stops_and_short_final_streaks_fail_even_for_identical_runs(self):
        check = tool["require_live_route"]
        for sequence in (
            visits([record(0, 1), record(1, 1, stop=9)]),
            visits([record(0, 1), record(1, 1, 3), record(2, 1)]),
            visits([record(0, 1), record(1, 1, 5)]),
        ):
            with self.assertRaises(ValueError):
                check(sequence, [1], 2)
        with self.assertRaises(ValueError):
            check(visits([record(1, 1)]), [1], 0)


class ExitTimingTests(unittest.TestCase):
    def sample(self, waits=2, final=4, intro=1, movie=5, stop=0):
        states = [(1, 3)] * intro + [(1, 4)] * movie + [(1, 5)] * waits
        states += [(2, 3)] + [(2, 4)] * final
        return visits([record(n, r, s, stop if n == len(states) else 0)
                       for n, (r, s) in enumerate(states, 1)])

    def test_only_the_exit_wait_and_final_tail_are_trimmed(self):
        align = tool["normalize_exit_waits"]
        original = self.sample()
        a, changes = align(original, 3)
        self.assertEqual(changes, [[1, 1], [2, 1]])
        self.assertIsNone(compare(a, align(self.sample(waits=9, final=6), 3)[0]))
        self.assertIsNotNone(compare(a, align(self.sample(waits=0), 3)[0]))
        self.assertIsNotNone(compare(a, align(self.sample(intro=2), 3)[0]))
        self.assertEqual(original, self.sample())

    def test_keep_exact_movie_delta(self):
        align = tool["normalize_exit_waits"]
        a, _ = align(self.sample(), 3)
        b, _ = align(self.sample(waits=7, movie=2), 3)
        self.assertIsNone(tool["compare_skip"](a, b, 1, 3))
        self.assertIsNotNone(tool["compare_skip"](a, b, 1, 2))

    def test_stops_and_short_tails_fail(self):
        for log in [self.sample(stop=1), self.sample(final=0), self.sample(final=2)]:
            with self.assertRaises(ValueError):
                tool["normalize_exit_waits"](log, 3)


class HandoffTests(unittest.TestCase):
    start = [record(1, 1, 3), record(2, 1), record(3, 1, 5)]

    def test_final_preload_must_be_explicit(self):
        log = self.start + [record(4, 2, 2), record(5, 2, 3, 123)]
        result = handoff(log, [1, 2], 5, 123, preload_rooms=[2])
        self.assertEqual(result["visits"][-1]["states"], [2, 3])
        with self.assertRaises(ValueError):
            handoff(log, [1, 2], 5, 123)
        with self.assertRaises(ValueError):
            handoff(log, [1, 2], 5, 123, preload_rooms=[2, 3])

    def test_final_preload_does_not_count_as_an_update(self):
        log = self.start + [record(4, 2, 2), record(5, 2, 3), record(6, 2)]
        result = handoff(log, [1, 2], 6, None, preload_rooms=[2], final_updates=1)
        self.assertEqual(result["final_updates"], 1)
        with self.assertRaises(ValueError):
            handoff(log, [1, 2], 6, None, preload_rooms=[2], final_updates=2)
        with self.assertRaises(ValueError):
            handoff(self.start + [record(4, 2, 3, 123)], [1, 2], 4, 123, preload_rooms=[2])


class VisitTests(unittest.TestCase):
    def test_reentry_and_suffix(self):
        log = [record(1, 1), record(2, 2), record(3, 1)]
        a = visits(log)
        self.assertIsNone(compare(a, visits(log)))
        self.assertEqual(compare(a, visits(log[:-1]))["visit"], 3)
        self.assertIsNone(compare(a, visits(log[:-1]))["after"])
        self.assertEqual(compare(a, visits(log + [record(4, 1)]))["visit"], 3)

    def test_same_total_different_states(self):
        a = visits([record(1, 1, 3), record(2, 1), record(3, 1, 5)])
        b = visits([record(1, 1, 3), record(2, 1, 3), record(3, 1)])
        self.assertEqual(compare(a, b)["visit"], 1)

    def test_stop_is_not_an_update(self):
        a = visits([record(1, 1), record(2, 1, stop=8)])
        self.assertEqual(a[0]["updates"], 1)
        self.assertEqual(a[0]["frontier"], "0x8")
        self.assertIsNotNone(compare(a, visits([record(1, 1), record(2, 1, stop=9)])))

    def test_allow_timing_drift(self):
        a = visits([record(1, 1), record(2, 2)])
        b = visits([record(1, 1), record(2, 1), record(3, 2)])
        self.assertEqual(compare(a, b)["visit"], 1)
        self.assertIsNone(compare(a, b, True))
        self.assertEqual(compare(a, visits([record(1, 1), record(2, 2, stop=8)]), True)["visit"], 2)
        self.assertEqual(compare(a, visits([record(1, 1)]), True)["visit"], 2)

    def test_malformed(self):
        for log in ([], [record(1, 1), record(3, 1)], [record(1, 1, stop=1), record(2, 2)]):
            with self.assertRaises(ValueError):
                visits(log)


class SkipTests(unittest.TestCase):
    def test_shift_only_the_selected_visit(self):
        def trace(span, stop=5, pause=0):
            sequence = [(1, 4), (2, 3)] + [(2, 4)] * span + [(2, 5)] + [(1, 3)] * pause
            return visits([record(i + 1, room, state) for i, (room, state) in enumerate(sequence)]
                          + [record(len(sequence) + 1, 1, 3, stop)])
        match = tool["compare_skip"]
        before = trace(6)
        self.assertIsNone(match(before, trace(2), 2, 4))
        self.assertEqual(before, trace(6))
        self.assertEqual(match(before, trace(3), 2, 4)["visit"], 2)
        self.assertEqual(match(before, trace(2, stop=7), 2, 4)["visit"], 3)
        self.assertEqual(match(before, trace(2, pause=1), 2, 4)["visit"], 3)
        for args in [(0, 1), (2, 0), (2, 6), (3, 1)]:
            with self.assertRaises(ValueError):
                match(before, trace(2), *args)


if __name__ == "__main__":
    unittest.main()
