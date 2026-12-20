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
    def test_non_card_rooms_keep_retry_and_wallet_evidence(self):
        def sample(tick, money):
            rows = [x.replace(b'"room": 257', b'"room": 258') for x in frame(tick)]
            rows[-1] = rows[-1].replace(b'"key_cards": 2, ', b'')
            roster = json.loads(rows[0].split(b" ", 1)[1])
            roster["resources"] = {"known": True, "save": {"money": money}}
            rows[0] = wave.ROSTER + b" " + json.dumps(roster).encode() + b"\n"
            return rows

        trace = sample(9, 0) + sample(10, 0) + sample(11, 500)
        result = wave.summarize(trace, 0x102, 9, 11, resources=True)
        self.assertEqual(result["cards_continues_retry"], [[9, [None, 0, 0]]])
        self.assertEqual(result["money"], [[9, 0], [11, 500]])
        self.assertNotIn("item_awards", result)
        self.assertNotIn("money", wave.summarize(trace, 0x102, 9, 11))
        for field in (b"continue_count", b"retry_ready"):
            with self.assertRaises(ValueError):
                wave.summarize([x.replace(field, b"missing") for x in trace], 0x102, 9, 11)
        with self.assertRaises(ValueError):
            wave.summarize([x.replace(b"key_cards", b"missing") for x in frame(9)], 0x101, 9, 9)

    def test_optional_resources_and_distinct_clocks(self):
        def enriched(tick, bits):
            rows = frame(tick)
            tag, raw = rows[0].split(b" ", 1)
            row = json.loads(raw)
            row["resources"] = {"known": True, "heat": {"current_bits": bits}}
            rows[0] = tag + b" " + json.dumps(row).encode() + b"\n"
            return rows
        award = b'QA_ITEM_AWARD {"tick":55008,"room":257,"kind":968}\n'
        trace = enriched(10, 0x3f800000) + [award] + enriched(11, 0x40000000)
        self.assertNotIn("heat", wave.summarize(trace, 257, 10, 11))
        result = wave.summarize(trace, 257, 10, 11, resources=True)
        self.assertEqual([v[1]["current"] for v in result["heat"]], [1., 2.])
        self.assertEqual(result["item_awards"][0]["native_tick"], 11)
        self.assertEqual(result["item_awards"][0]["work_clock"], 55008)
        self.assertEqual(result["item_awards"][0]["association"], "following_complete_frame")
        self.assertNotIn("heat", wave.summarize(frame(1), 257, 1, 1, resources=True))
        self.assertNotIn("item_awards", wave.summarize(frame(1), 257, 1, 1, resources=True))
        # Changing the clock difference does not affect stream association.
        trace[3] = award.replace(b"55008", b"123")
        self.assertEqual(wave.summarize(trace, 257, 10, 11, resources=True)["item_awards"][0]["work_clock"], 123)

    def test_award_samples_without_log_and_pre_window_filter(self):
        def with_kind(tick, kind):
            rows = frame(tick)
            roster = json.loads(rows[0].split(b" ", 1)[1])
            roster["resources"] = {"known": True, "last_award_kind": kind}
            rows[0] = wave.ROSTER + b" " + json.dumps(roster).encode() + b"\n"
            return rows
        old = b'QA_ITEM_AWARD {"tick":922,"room":257,"kind":968}\n'
        trace = [old] + frame(8) + with_kind(9, 65535) + with_kind(10, 0x3e2)
        result = wave.summarize(trace, 257, 9, 10, resources=True)
        self.assertNotIn("item_awards", result)
        self.assertEqual(result["last_award_samples"], [[10, 0x3e2]])

    def test_resource_filtering_and_unknown_heat(self):
        award = b'QA_ITEM_AWARD {"tick":777,"room":258,"kind":968}\n'
        self.assertNotIn("item_awards", wave.summarize([award] + frame(10), 257, 10, 10, resources=True))
        rows = frame(10)
        row = json.loads(rows[0].split(b" ", 1)[1])
        row["resources"] = {"known": False, "heat": {"current_bits": 0}}
        rows[0] = wave.ROSTER + b" " + json.dumps(row).encode() + b"\n"
        self.assertNotIn("heat", wave.summarize(rows, 257, 10, 10, resources=True))
        # An incomplete frame must never publish its queued pickup.
        with self.assertRaises(ValueError):
            wave.summarize([award] + frame(10)[:-1], 257, 10, 10, resources=True)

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
