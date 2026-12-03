import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[2] / "tools/compare-pad-prefix.py"
SPEC = importlib.util.spec_from_file_location("compare_pad_prefix", SCRIPT)
TOOL = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)


class ControllerPrefixTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.recorded = self.root / "recorded.txt"
        self.candidate = self.root / "candidate.txt"
        self.rows = ["0 0 0 0 0 0 0 0 1", "1 4 0 0 0 0 0 0 1", "2 0 0 0 0 0 0 0 1"]
        self.recorded.write_text("\n".join(self.rows))
        launch = dict(argv=["exe", "iso", "codec", "card", "3", "--raw-r200-tape", str(self.recorded)],
                      tape_sha256=TOOL.cpu.digest(self.recorded))
        (self.root / "launch.json").write_text(json.dumps(launch))
        terminal = dict(tick=2, frontier="0020A178")
        trace = ("QA_R200_APPLIED " + self.rows[0] + '\nQA_NATIVE_STATE {"tick":1,"frontier":"00000000"}\n'
                 + "QA_R200_APPLIED " + self.rows[1] + "\nQA_NATIVE_STATE " + json.dumps(terminal) + "\n").encode()
        (self.root / "stderr.log").write_bytes(trace)
        proof = dict(status="verified-prefix", applied_samples=2, trace_sha256=hashlib.sha256(trace).hexdigest(),
                     terminal=terminal)
        (self.root / "verification.json").write_text(json.dumps(proof))

    def compare(self, rows):
        self.candidate.write_text("\r\n".join(rows))
        return TOOL.compare(self.root, self.candidate)

    def test_changed_button_after_stop_and_inside_observed_run(self):
        after = self.compare([*self.rows[:2], "2 8 0 0 0 0 0 0 1"])
        self.assertTrue(after["candidate_matches_all_observed_pad_samples"])
        self.assertEqual(after["first_difference"], dict(tick=3, fields={"buttons": [0, 8]}))
        before = self.compare([self.rows[0], "1 2 0 0 0 0 0 0 1"])
        self.assertFalse(before["candidate_matches_all_observed_pad_samples"])
        self.assertEqual(before["common_samples"], 1)

    def test_shorter_input_and_equivalent_text_encodings(self):
        short = self.compare(self.rows[:1])
        self.assertEqual(short["first_difference"], dict(tick=2, ended="candidate"))
        self.assertFalse(short["candidate_matches_all_observed_pad_samples"])
        self.assertIsNone(self.compare(self.rows)["first_difference"])

    def test_changed_tape_and_changed_trace_are_rejected(self):
        self.candidate.write_bytes(self.recorded.read_bytes())
        trace = self.root / "stderr.log"
        trace.write_bytes(trace.read_bytes().replace(b"1 4 0", b"1 2 0"))
        with self.assertRaisesRegex(ValueError, "applied input"):
            TOOL.compare(self.root, self.candidate)
        self.recorded.write_bytes(b"changed")
        with self.assertRaisesRegex(ValueError, "recorded controller tape changed"):
            TOOL.compare(self.root, self.candidate)
