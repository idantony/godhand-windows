import json
from pathlib import Path
import runpy
import unittest

audit = runpy.run_path(str(Path(__file__).resolve().parents[1] /
                           "scripts" / "summarize-encounters.py"))["audit"]


def actor(tick, hp, **changes):
    data = dict(tick=tick, hp=hp, room=0x203, room_epoch=19, stamp=1, handle=100, dependency=520)
    data.update(changes)
    return b"NATIVE_ENEMY_STATE " + json.dumps(data).encode("ascii")


class EncounterSummaryTests(unittest.TestCase):
    def test_masks_count_only_present_slots(self):
        first = b"LAB_DEFEATED room=206 count=24 mask=ffffffffffffffff\r\n"
        other = b"LAB_DEFEATED room=400 count=7 mask=7e\n"
        result = audit([first, first, other, actor(1, 1), actor(2, 0), actor(3, 0)])
        self.assertEqual(result["masked_rows"], 54)
        self.assertEqual(result["distinct_room_rows"], 30)
        self.assertEqual(result["masked_by_room"], {"R206": 48, "R400": 6})
        self.assertEqual(result["consecutive_zero_hp"], 1)
        self.assertEqual(result["transitions"][0]["tick"], 2)

    def test_requires_consecutive_identical_actor(self):
        for name in ("room", "room_epoch", "handle", "stamp", "dependency"):
            result = audit([actor(1, 1), actor(2, 0, **{name: 9})])
            self.assertFalse(result["transitions"])
        self.assertFalse(audit([actor(1, 1), actor(3, 0)])["transitions"])

    def test_rejects_unusable_logs(self):
        for case in ([], [b"LAB_DEFEATED room=2 count=1 mask=XX"], [actor(1, True)],
                     [actor(1, 2), actor(1, 0)], [b"NATIVE_ENEMY_STATE {}"]):
            with self.assertRaises(ValueError):
                audit(case)
