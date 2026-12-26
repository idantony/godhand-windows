import json
from pathlib import Path
import runpy
import unittest

group = runpy.run_path(str(Path(__file__).resolve().parents[1] /
                           "scripts" / "summarize-effect-references.py"))["group_references"]


def record(**changes):
    row = dict(emitter=0, where="retire", handle=4, type=0, tag=0xb0001,
               parent=-1, previous=-1, next=-1, parent_serial=0,
               source_serial=5, source_current_serial=7, source_live=0)
    return b"QA_R100_RETIRE_EFFECT " + json.dumps(dict(row, **changes)).encode("ascii")


class EffectReferences(unittest.TestCase):
    def test_slot_generation_is_independent_of_current_activity(self):
        reports = group([b"other", record(), record(source_live=1), record(source_current_serial=5)])
        self.assertEqual([(r["origin"], r["observations"]) for r in reports],
                         [("slot reused", 2), ("inactive", 1)])
        self.assertTrue(all(r["links"] == "unlinked" for r in reports))

    def test_owners_and_still_linked_children_are_distinct(self):
        reports = group([record(), record(handle=9), record(previous=0), record(emitter=1)])
        self.assertEqual(len(reports), 4)
        self.assertEqual(reports[2]["links"], "linked or unknown")
        self.assertEqual(reports[3]["origin"], "emitter")

    def test_absent_generation_cannot_prove_reuse(self):
        self.assertEqual(group([record(source_serial=0)])[0]["origin"], "unknown")
        self.assertEqual(group([]), [])
