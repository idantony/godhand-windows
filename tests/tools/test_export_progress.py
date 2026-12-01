"""The early progress exporter must never erase newer curated evidence."""
import importlib.util
import copy
import json
from pathlib import Path
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location("export_progress", ROOT / "tools/export-progress.py")
tool = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tool)


def assert_r200_gate_consistency(progress):
    """Check this cohort only; later milestones may keep it as history."""
    stage = progress.get("stage", "")
    if not stage.startswith("r200-esp24-native-continuation-"):
        return
    cohort = progress.get("r200_esp24_continuation", {})
    gates = {
        "current_full_native_suite": "passed",
        "current_windows_main_build_gate": "built",
        "current_windows_eight_inspection_targets_gate": "built",
    }
    complete = all(cohort.get(key) == expected for key, expected in gates.items())
    if "full-gates-pending" in stage:
        assert not complete, "R200 stage says full-gates-pending although all three gates passed"
    if "full-gates-passed" in stage:
        for key, expected in gates.items():
            assert cohort.get(key) == expected, f"R200 stage claims full gates passed without {key}={expected}"


class ProgressConsistencyTests(unittest.TestCase):
    def setUp(self):
        self.progress = json.loads((ROOT / "docs/progress.json").read_text(encoding="utf-8"))

    def test_current_public_stage_matches_its_gates(self):
        assert_r200_gate_consistency(self.progress)

    def test_old_pending_stage_with_passed_gates_is_rejected(self):
        # The pre-fix document had these same completed gates and this exact title.
        self.progress["stage"] = "r200-esp24-native-continuation-full-gates-pending"
        with self.assertRaisesRegex(AssertionError, "although all three gates passed"):
            assert_r200_gate_consistency(self.progress)

    def test_completed_stage_requires_each_of_the_three_gates(self):
        self.progress["stage"] = "r200-esp24-native-continuation-full-gates-passed-natural-pickup-pending"
        for key in ("current_full_native_suite", "current_windows_main_build_gate",
                    "current_windows_eight_inspection_targets_gate"):
            for value in (None, "pending", "failed"):
                with self.subTest(key=key, value=value):
                    changed = copy.deepcopy(self.progress)
                    if value is None:
                        changed["r200_esp24_continuation"].pop(key)
                    else:
                        changed["r200_esp24_continuation"][key] = value
                    with self.assertRaisesRegex(AssertionError, key):
                        assert_r200_gate_consistency(changed)

    def test_later_stage_can_retain_historical_cohort(self):
        self.progress["stage"] = "r201-next-cohort-full-gates-pending"
        assert_r200_gate_consistency(self.progress)


class ProgressExportTests(unittest.TestCase):
    def setUp(self):
        base = ROOT / ".work/tests/export-progress"
        base.mkdir(parents=True, exist_ok=True)
        temp = tempfile.TemporaryDirectory(dir=base)
        self.addCleanup(temp.cleanup)
        self.target = Path(temp.name) / "docs/progress.json"
        self.progress = {"schema_version": 1, "stage": "native-windows-R100-first-player-hit",
                         "tests": {"native_build": "passed"}}

    def assert_preserved(self, existing):
        self.target.parent.mkdir(parents=True, exist_ok=True)
        original = json.dumps(existing, ensure_ascii=False).encode("utf-8")
        self.target.write_bytes(original)
        with self.assertRaisesRegex(SystemExit, "existing progress is unchanged"):
            tool.write_progress(self.target, self.progress)
        self.assertEqual(self.target.read_bytes(), original)

    def test_first_export_and_early_receipt_refresh(self):
        tool.write_progress(self.target, self.progress)
        self.assertEqual(json.loads(self.target.read_text()), self.progress)
        self.progress["tests"]["native_build"] = "refreshed"
        tool.write_progress(self.target, self.progress)
        self.assertEqual(json.loads(self.target.read_text()), self.progress)

    def test_later_stage_and_extended_evidence_are_preserved(self):
        for extension in ({"stage": "r200-esp24-native-continuation-full-gates-passed-natural-pickup-pending"},
                          {"later_milestone": {"tick": 1568}},
                          {"tests": {"native_build": "passed", "later_checks": 407}},
                          {"schema_version": 2}):
            with self.subTest(extension=extension):
                self.assert_preserved(dict(self.progress, **extension))

    def test_early_export_with_optional_history_can_use_separate_output(self):
        existing = dict(self.progress, historical_observation={"tick": 1})
        self.assert_preserved(existing)
        separate = self.target.with_name("early-r100-progress.json")
        tool.write_progress(separate, self.progress)
        self.assertEqual(json.loads(separate.read_text()), self.progress)
        self.assertEqual(json.loads(self.target.read_text()), existing)

    def test_real_curated_progress_is_preserved(self):
        self.assert_preserved(json.loads((ROOT / "docs/progress.json").read_text(encoding="utf-8")))

    def test_invalid_existing_document_is_never_replaced(self):
        self.target.parent.mkdir(parents=True)
        self.target.write_text("{broken", encoding="utf-8")
        with self.assertRaises(json.JSONDecodeError):
            tool.write_progress(self.target, self.progress)
        self.assertEqual(self.target.read_text(), "{broken")


if __name__ == "__main__":
    unittest.main()
