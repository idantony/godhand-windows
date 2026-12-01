import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from workspace_paths import write_verification_reports


class VerificationReportArchiveTests(unittest.TestCase):
    def test_later_worker_progress_preserves_failed_run_evidence(self):
        with TemporaryDirectory() as temporary:
            root = Path(temporary)
            report, archive, latest = [root / name for name in ("fixed.json", "archive.json", "latest.json")]
            failed = json.dumps({"status": "failed", "steps": ["first worker failed"]})
            later = json.dumps({"status": "failed", "steps": ["first worker failed", "second worker completed"]})
            write_verification_reports(report, failed, latest=latest, archive=archive, terminal=True)
            write_verification_reports(report, later, latest=latest, archive=archive)
            self.assertEqual(archive.read_bytes(), report.read_bytes())
            self.assertEqual(json.loads(archive.read_text())["steps"], ["first worker failed", "second worker completed"])
            self.assertEqual(json.loads(latest.read_text())["steps"], ["first worker failed"])

    def test_success_replaces_progress_with_final_result(self):
        with TemporaryDirectory() as temporary:
            root = Path(temporary)
            report, archive = root / "fixed.json", root / "archive.json"
            write_verification_reports(report, '{"status":"running"}', archive=archive)
            write_verification_reports(report, '{"status":"focused-passed"}', archive=archive, terminal=True)
            self.assertEqual(archive.read_bytes(), report.read_bytes())
            self.assertEqual(json.loads(archive.read_text())["status"], "focused-passed")


if __name__ == "__main__":
    unittest.main()
