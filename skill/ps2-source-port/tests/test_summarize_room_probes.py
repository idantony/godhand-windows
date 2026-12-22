import json
from pathlib import Path
import runpy
import tempfile
import unittest


inspect_room = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" /
                                  "summarize-room-probes.py"))["inspect_room"]


class RoomProbes(unittest.TestCase):
    def read(self, text="", code=3, pc="00000000", cleanup=True, stamps=None, terminal="060A"):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp)
            result = json.dumps(dict(frontier=pc, ticks=800, room=terminal))
            (p / "receipt.json").write_text(json.dumps(dict(code=code, output=result[:6])))
            (p / "stdout.log").write_text("boot\n" + result)
            log = "LAB_DEFEATED room=60a count=2 mask=fe\n" + text
            if cleanup:
                log += "CPU replay host cleanup complete\n"
            (p / "stderr.log").write_text(log)
            return inspect_room(p, stamps)

    def test_no_false_positive_from_next_room(self):
        row = self.read('LAB_DEFEATED room=500 count=8 mask=ff\n'
                        'NATIVE_ENEMY_STATE {"room":1280,"stamp":2,"tick":18}\n')
        self.assertEqual((row["room"], row["masked"], row["status"]), ("R60A", 1, "cap-no-updates"))

    def test_probe_owns_real_updates(self):
        row = self.read('PRIVATE_SIDE_READY_MISMATCH mt=3/2\n'
                        'NATIVE_ENEMY_STATE {"room":1546,"stamp":9,"tick":44}\n'
                        'NATIVE_ENEMY_STATE {"room":1546,"stamp":9,"tick":45}\n')
        self.assertEqual((row["updates"], row["active_stamps"], row["last_update"]), (2, [9], 45))
        self.assertEqual(row["status"], "cap-with-updates")
        self.assertTrue(row["changed_ready_state"])

    def test_first_matching_stop_keeps_zero_stamp(self):
        row = self.read('QA_EMS_SPAWN_STOP {"pc":"002905D0","stamp":0}\n'
                        'QA_ROOM_SETUP_STOP {"pc":"002905D0"}\n', 4, "002905D0")
        self.assertEqual((row["stop"], row["blocked_stamp"]), ("QA_EMS_SPAWN_STOP", 0))

    def test_stamp_is_not_the_mask_index(self):
        log = ('QA_SE_PCM where=DUPLICATE_FAILURE room=060a stamp=37 selected=8/10 finite_stage=5\n'
               'QA_ENEMY_STOP {"pc":"002CBF78","room":1546,"stamp":37,"dependency":513,'
               '"runtime_dependency":552,"ai_pc":"0023B968"}\n')
        r = self.read(log, 4, "002CBF78", stamps={"R60A": [37, 0]})
        self.assertEqual(r["suggested_mask"], dict(index=0, low=3, high=0))
        self.assertEqual(r["audio"]["selected"], "8/10")
        self.assertEqual((r["runtime_dependency"], r["ai_pc"]), (552, "0023B968"))
        for order in ([1, 37], [37, 37], [0, 2]):
            self.assertIsNone(self.read(log, 4, "002CBF78", stamps={"R60A": order})["suggested_mask"])
        with self.assertRaises(ValueError):
            self.read(log, 4, "002CBF78", stamps={"R60A": [37]})

    def test_other_room_or_unrelated_sound(self):
        log = ('QA_SE_PCM where=FAIL room=060a stamp=6 selected=8/10\n'
               'QA_ENEMY_STOP {"pc":"002CBF78","room":1546,"stamp":2}\n')
        r = self.read(log, 4, "002CBF78", stamps={"R60A": [2, 6]}, terminal="060b")
        self.assertIsNone(r["suggested_mask"])
        self.assertIsNone(r["audio"])
        self.assertIsNone(self.read(log, 4, "002CBF78")["audio"])

    def test_two_word_mask_preserves_existing_bits(self):
        fn = inspect_room.__globals__["next_mask"]
        self.assertEqual(fn(list(range(64)), 64, 1 << 31, 63),
                         dict(index=63, low=1 << 31, high=1 << 31))
        with self.assertRaises(ValueError):
            fn([True], 1, 0, 1)
        with self.assertRaises(ValueError):
            fn(list(range(65)), 65, 0, 50)

    def test_incomplete(self):
        self.assertEqual(self.read(cleanup=False)["status"], "incomplete")
        self.assertEqual(self.read(code=4)["status"], "incomplete")
        with self.assertRaises(ValueError):
            self.read("NATIVE_ENEMY_STATE invalid\n")


if __name__ == "__main__":
    unittest.main()
