"""Regression checks for the native replay window summary."""
from importlib.util import module_from_spec, spec_from_file_location
import json
from pathlib import Path
import unittest

SPEC = spec_from_file_location("wave_timeline", Path(__file__).resolve().parents[2] / "tools/wave-timeline.py")
wave = module_from_spec(SPEC)
SPEC.loader.exec_module(wave)


def frame(tick, actors=(), epoch=9, phase=0, count=None):
    def record(tag, **fields):
        return tag + b" " + json.dumps(dict(tick=tick, **fields)).encode() + b"\n"
    lines = [record(wave.ENEMY, room=257, room_epoch=epoch, kind=514, handle=h, stamp=s, hp=hp,
                    dependency=d, state=[2, 2, 4] if not hp else [0, 0, 1]) for h, s, hp, d in actors]
    return lines + [
        record(wave.ROSTER, room=257, room_epoch=epoch, status=0, count=len(actors) if count is None else count),
        record(wave.PLAYER, room=257, phase=phase, frontier="00000000", player=[7]),
        record(wave.ITEMS, key_cards=2, continue_count=0, retry_ready=0)]


class Timeline(unittest.TestCase):
    def test_retirement_and_reused_stamp(self):
        trace = frame(9) + frame(10, [(12, 37, 13, 527)]) + frame(11, [(12, 37, 0, 527)])
        trace += frame(12, [(12, 37, 0, 527)]) + frame(13) + frame(14, [(13, 37, 322, 551)])
        result = wave.summarize(trace, 257, 10, 14, True)
        a, b = result["actors"]
        self.assertEqual(a["hp"], [[10, 13], [11, 0]])
        self.assertEqual((a["last_seen"], a["first_absent"]), (12, 13))
        self.assertIsNone(b["first_absent"])
        self.assertEqual(a["actions"][-1], [11, [2, 2, 4]])
        self.assertEqual(result["cards_continues_retry"], [[10, [2, 0, 0]]])

    def test_incomplete_frames_are_not_retirements(self):
        before = frame(10, [(10, 30, 0, 551)])
        for after in ([], frame(12), frame(11, phase=1), frame(11, epoch=0), frame(11, count=1),
                      frame(11, epoch=10), frame(11)[:-1], frame(11, [(10, 31, 1, 551)]),
                      frame(11, [(8, 30, 1, 551)] * 2)):
            with self.assertRaises(ValueError):
                wave.summarize(before + after, 257, 10, 11)

    def test_exchange_and_missing_handle(self):
        trace = frame(1, [(7, 31, 322, 512)]) + frame(2, [(7, 31, 322, 551)])
        actor, = wave.summarize(trace, 257, 1, 2)["actors"]
        self.assertEqual(actor["dependencies"], [[1, 512], [2, 551]])
        self.assertNotIn("actions", actor)
        with self.assertRaises(ValueError):
            wave.summarize(trace + frame(3) + frame(4, [(7, 31, 322, 551)]), 257, 1, 4)


if __name__ == "__main__":
    unittest.main()
