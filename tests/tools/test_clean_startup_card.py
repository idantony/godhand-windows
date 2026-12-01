"""Focused pure-Python checks; child processes only emit synthetic text."""
import importlib.util
import io
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

PROJECT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT / "tools"))
from workspace_paths import work_root

SCRIPT = PROJECT / "skill/ps2-source-port/scripts/check-replay-checkpoints.py"
spec = importlib.util.spec_from_file_location("replay_checkpoints", SCRIPT)
tool = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = tool
spec.loader.exec_module(tool)


def sample(tick, live=0, phase=2, **changes):
    value = dict(tick=tick, title=dict(live=live), card=dict(phase=phase, subphase=0))
    value.update(changes)
    return b"NATIVE_INPUT " + json.dumps(value).encode() + b"\n"


class StartupChecks(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scratch = work_root(PROJECT) / "tool-tests"
        cls.scratch.mkdir(parents=True, exist_ok=True)

    def test_title_without_card_scan_is_inconclusive(self):
        for rows in ([sample(1, live=1)], [sample(1, phase=1), sample(2, live=1)]):
            with self.subTest(rows=rows), self.assertRaisesRegex(ValueError, "without a pre-title card scan"):
                self.check(rows)

    def check(self, lines, expectations=()):
        return tool.check(iter(lines), [tool.checkpoint(e) for e in expectations],
                          require_clean_startup_card=True)

    def test_clean_and_later_load_allowed(self):
        self.check([sample(1), sample(2, live=1), sample(3, phase=3)])

    def test_first_title_phase3_is_not_earlier(self):
        self.check([sample(1), sample(2, live=1, phase=3)])

    def test_phase3_fails_immediately_with_provenance(self):
        def lines():
            yield b"adapter message\n"
            yield sample(1, phase=3)
            self.fail("consumed beyond first failure")
        with self.assertRaisesRegex(ValueError, "line 2 tick 1.*phase3"):
            self.check(lines())

    def test_missing_truncated_and_other_tag_fail(self):
        for rows in ([], [sample(1)], [b'QA_NATIVE_STATE {"tick":1}\n'],
                     [sample(2, live=1)], [sample(1), sample(3, live=1)],
                     [sample(1), sample(1, live=1)]):
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                self.check(rows)

    def test_schema_errors(self):
        bad = [b"NATIVE_INPUT\n", b"NATIVE_INPUT {\n", b"NATIVE_INPUT []\n",
               b'NATIVE_INPUT {"tick":1,"tick":2}\n',
               sample(True, live=1), sample(1.0, live=1), sample(1, live=True),
               sample(1, live="1"), sample(1, live=2), sample(1, phase=False),
               sample(1, phase=-1), sample(1, card={"phase":0}),
               sample(1, card={"phase":0,"subphase":"0"}),
               sample(1, title=[]), sample(1, title={})]
        for row in bad:
            with self.subTest(row=row), self.assertRaises(ValueError):
                self.check([row])

    def test_expect_before_and_after_title(self):
        self.check([b"A tick=5\n", sample(1), sample(2, live=1), b"B tick=9\n"],
                   ["A @5", "B @9"])
        self.check([b"A tick=5\n", sample(1), sample(2, live=1)], ["A @5"])
        with self.assertRaisesRegex(ValueError, "missing B"):
            self.check([sample(1), sample(2, live=1)], ["B @9"])
        with self.assertRaisesRegex(ValueError, "expected at tick"):
            self.check([sample(1), sample(2, live=1), b"B tick=8\n"], ["B @9"])

    def test_original_checkpoints_unchanged(self):
        tool.check(iter([b"A value=x tick=7\n", b"B tick=9\n"]),
                   [tool.checkpoint("A value=x @7"), tool.checkpoint("B @9")])

    def test_copy_preserves_bytes(self):
        rows = [b"adapter\n", sample(1), sample(2, live=1)]
        capture = io.BytesIO()
        tool.check(iter(rows), [], capture, True)
        self.assertEqual(capture.getvalue(), b"".join(rows))

    def run_live(self, code, folder, *options):
        return subprocess.run([sys.executable, "-B", str(SCRIPT), *options,
                               "--stderr", str(folder / "stderr"),
                               "--stdout", str(folder / "stdout"), "--",
                               sys.executable, "-B", "-c", code],
                              capture_output=True, timeout=10)

    def test_live_failure_65_early_and_captured(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as name:
            folder = Path(name)
            row = sample(1, phase=3)
            result = self.run_live("import sys,time;sys.stderr.buffer.write(" + repr(row) +
                                   ");sys.stderr.flush();time.sleep(60)", folder,
                                   "--require-clean-startup-card")
            self.assertEqual(result.returncode, 65, result.stderr)
            self.assertEqual((folder / "stderr").read_bytes(), row)

    def test_live_success_passthrough_and_child_exit(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as name:
            folder = Path(name)
            rows = sample(1) + sample(2, live=1) + sample(3, phase=3) + b"tail\n"
            code = "import sys;sys.stdout.buffer.write(b'out');sys.stderr.buffer.write(" + repr(rows) + ");sys.exit(7)"
            result = self.run_live(code, folder, "--require-clean-startup-card")
            self.assertEqual(result.returncode, 7, result.stderr)
            self.assertEqual((folder / "stderr").read_bytes(), rows)
            self.assertEqual((folder / "stdout").read_bytes(), b"out")

    def test_live_eof_missing_title_is_65(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as name:
            result = self.run_live("pass", Path(name), "--require-clean-startup-card")
            self.assertEqual(result.returncode, 65)

    def test_archived_cli_mixed_and_original_live_call(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as name:
            folder = Path(name)
            log = folder / "archived.log"
            log.write_bytes(b"A tick=7\n" + sample(1) + sample(2, live=1) + b"B tick=9\n")
            result = subprocess.run([sys.executable, "-B", str(SCRIPT),
                                     "--require-clean-startup-card", "--expect", "A @7",
                                     "--expect", "B @9", "--log", str(log)], capture_output=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            result = self.run_live("import sys;sys.stderr.buffer.write(b'A tick=7\\ntail\\n')", folder,
                                   "--expect", "A @7")
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual((folder / "stderr").read_bytes(), b"A tick=7\ntail\n")

    def test_fresh_capture_and_options_required(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as name:
            folder = Path(name)
            (folder / "stdout").write_bytes(b"keep")
            result = self.run_live("raise Exception('must not run')", folder,
                                   "--require-clean-startup-card")
            self.assertEqual(result.returncode, 1)
            self.assertEqual((folder / "stdout").read_bytes(), b"keep")
            result = subprocess.run([sys.executable, "-B", str(SCRIPT), "--log", str(folder / "stdout")], capture_output=True)
            self.assertEqual(result.returncode, 2)


if __name__ == "__main__":
    unittest.main()
