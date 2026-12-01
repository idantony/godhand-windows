import contextlib
import importlib.util
import io
import json
from pathlib import Path
import tempfile
import unittest


PROJECT = Path(__file__).resolve().parents[2]
SCRIPT = PROJECT / "skill/ps2-source-port/scripts/compare-probe-fields.py"
SPEC = importlib.util.spec_from_file_location("compare_probe_fields", SCRIPT)
probe = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(probe)


class CompareProbeFieldsTests(unittest.TestCase):
    def test_first_different_gate_precedes_unobserved_later_gate(self):
        with tempfile.TemporaryDirectory() as temp:
            reference = Path(temp) / "replay.log"
            fixture = Path(temp) / "fixture.log"
            reference.write_text('PAIR {"target":3,"active":1,"overlap":0}\n'
                                 'PAIR {"target":4,"active":1,"overlap":1,"stored":1}\n')
            fixture.write_text('PAIR {"active":1,"overlap":0}\n')
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                status = probe.main([str(reference), str(fixture), "--tag", "PAIR",
                                     "--reference-where", "target=4",
                                     "--fields", "active", "overlap", "stored"])
            self.assertEqual(status, 2)
            self.assertEqual(json.loads(output.getvalue()), {
                "status": "different", "field": "overlap", "reference": 1, "fixture": 0,
                "matched_fields": ["active"], "reference_line": 2, "fixture_line": 1
            })

    def test_missing_field_is_inconclusive_even_if_both_lack_it(self):
        result = probe.compare({"active": 1}, {"active": 1}, ["active", "overlap"])
        self.assertEqual(result["status"], "unobserved")
        self.assertEqual(result["missing_from"], ["reference", "fixture"])

    def test_ambiguous_or_absent_candidate_cannot_pass(self):
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / "log"
            path.write_text('PAIR {"id":1}\nPAIR {"id":1}\n')
            with self.assertRaisesRegex(ValueError, "ambiguous"):
                probe.observation(path, "PAIR", [("id", 1)])
            with self.assertRaisesRegex(ValueError, "no matching"):
                probe.observation(path, "PAIR", [("id", True)])

    def test_zero_is_an_observed_value(self):
        self.assertEqual(probe.compare({"count": 0}, {"count": 0}, ["count"])["status"],
                         "matched")


if __name__ == "__main__":
    unittest.main()
