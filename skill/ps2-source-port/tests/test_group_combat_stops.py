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

    def test_compact_receipt_and_selector_offsets(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp)
            header = folder / "fields.h"
            header.write_text('gh_frontier_named_field(&out,view,"hit_selector",0x32,1,1);')
            offsets = TOOL["guard_offsets"](header)
            receipt = dict(code=4, seconds=1)
            actor = dict(stamp=7, state=1, dependency=3)
            stop = dict(actor, room=2, pc="00002000")
            event = dict(receiver=actor, room=2, pc=stop["pc"], contact=dict(effect=7, power=3),
                         receiver_guard_fields=dict(hit_selector=0))
            state = dict(tick=8, room=2, frontier=stop["pc"])
            (folder / "receipt.json").write_text(json.dumps(receipt))
            (folder / "compact-result.json").write_text(json.dumps(
                dict(receipt=receipt, last_state=state, enemy_stop=stop)))
            (folder / "stderr-summary.log").write_text(
                "NATIVE_FRONTIER " + json.dumps(event) + "\nQA_ENEMY_STOP " + json.dumps(stop))
            item = next(TOOL["group"]([folder], offsets))
            self.assertEqual(item["runs"][0]["selectors"], {"hit_selector@0x32": 0})
            self.assertEqual(item["runs"][0]["power"], 3)
            (folder / "receipt.json").write_text('{"code":4,"seconds":2}')
            self.assertEqual(next(TOOL["group"]([folder]))["status"], "unreadable")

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
