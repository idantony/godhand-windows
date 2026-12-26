import io
import json
from pathlib import Path
import runpy
import tempfile
import unittest

TOOL = runpy.run_path(str(Path(__file__).parents[1] / "scripts/group-combat-stops.py"))


class CombatStops(unittest.TestCase):
    def test_new_attempt_does_not_borrow_a_hit(self):
        trace = (b'NATIVE_FRONTIER {"contact":{"effect":7}}\nQA_NATIVE_STATE {}\n'
                 b'QA_ENEMY_STOP {"stamp":2}\n')
        self.assertEqual(TOOL["last_attempt"](io.BytesIO(trace)), ({"stamp": 2}, {}))

    def test_no_scan_beyond_tail(self):
        trace = b'QA_ENEMY_STOP {"stamp":2}\n' + b"x" * TOOL["TAIL_BYTES"]
        self.assertEqual(TOOL["last_attempt"](io.BytesIO(trace)), ({}, {}))

    def test_group_retries_and_separate_other_receivers(self):
        with tempfile.TemporaryDirectory() as tmp:
            folders = []
            for name, stamp in (("a", 2), ("b", 2), ("c", 3)):
                path = Path(tmp) / name
                path.mkdir()
                folders.append(path)
                result = dict(room="0100", ticks=10, frontier="00002000")
                (path / "receipt.json").write_text(json.dumps(dict(code=4, output="GAME START\n" + json.dumps(result))))
                actor = dict(stamp=2, state=0, dependency=512)
                event = dict(receiver=actor, contact=dict(effect=7), room=256, pc="00002000")
                stop = dict(actor, stamp=stamp, room=256, death_context=dict(motion_offset=4))
                (path / "stderr.log").write_bytes(
                    ("NATIVE_FRONTIER " + json.dumps(event) + "\nQA_ENEMY_STOP " +
                     json.dumps(stop) + '\nQA_NATIVE_STATE {"tick":10}\n').encode())
            groups = list(TOOL["group"](folders))
            self.assertEqual([len(item["runs"]) for item in groups], [2, 1])
            self.assertEqual(groups[0]["effect"], "0x7")
            self.assertIsNone(groups[1]["effect"])
            (folders[0] / "receipt.json").write_text('{"code":1}')
            self.assertEqual(next(TOOL["group"](folders[:1]))["status"], "unfinished")


if __name__ == "__main__":
    unittest.main()
