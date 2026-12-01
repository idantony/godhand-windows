import hashlib
import importlib.util
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
SPEC = importlib.util.spec_from_file_location("compare_frozen", TOOLS / "compare-frozen-source.py")
COMPARE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(COMPARE)


class ByteClassificationTests(unittest.TestCase):
    def test_raw_and_normalized_results_remain_independent(self):
        for left, right, expected in ((b"a\n", b"a\n", "identical"),
                                      (b"a\r\n", b"a\n", "CRLF_LF_only"),
                                      (b"a\n\n", b"a\n", "terminal_empty_lines_only"),
                                      (b"a\r\n\r\n", b"a\n", "terminal_empty_lines_only")):
            with self.subTest(expected=expected):
                row = COMPARE.compare_bytes(left, right)
                self.assertEqual(row["classification"], expected)
                self.assertEqual(row["raw_equal"], left == right)
                self.assertEqual(row["snapshot_sha256"], hashlib.sha256(left).hexdigest())
                self.assertEqual(row["first_byte_difference"] is None, left == right)

    def test_spaces_tabs_internal_lines_and_missing_terminator_are_not_erased(self):
        for left, right in ((b"a \n", b"a\n"), (b"a\t\n", b"a\n"),
                            (b"a\n \n", b"a\n"), (b"a\n\nb\n", b"a\nb\n"),
                            (b"a", b"a\n"), (b"a\nz", b"a\n")):
            with self.subTest(left=left):
                self.assertEqual(COMPARE.compare_bytes(left, right)["classification"], "content_changed")

    def test_binary_invalid_utf8_and_lone_CR_are_not_normalized(self):
        for left, right in ((b"a\0\r\n", b"a\0\n"), (b"a\r", b"a\n"),
                            (b"\xff\r\n", b"\xff\n")):
            with self.subTest(left=left):
                row = COMPARE.compare_bytes(left, right)
                self.assertEqual(row["classification"], "content_changed")
                self.assertFalse(row["text_normalization_supported"])


@unittest.skipUnless(shutil.which("git"), "Git required for isolated repository fixtures")
class FrozenGitTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.repo = self.root / "repo"
        self.repo.mkdir()
        (self.root / "no-hooks").mkdir()
        self.git("init", "-q")
        (self.repo / "src").mkdir()
        (self.repo / "tools").mkdir()
        (self.repo / "src/a.c").write_bytes(b"a\n")
        (self.repo / "src/git-only.c").write_bytes(b"git only\n")
        (self.repo / "tools/tool.py").write_bytes(b"print(1)\n")
        self.git("add", ".")
        self.git("-c", "user.name=Fixture", "-c", "user.email=fixture@example.invalid",
                 "-c", "commit.gpgsign=false", "commit", "-qm", "fixture")
        self.snapshot = self.root / "冻结"
        (self.snapshot / "src").mkdir(parents=True)
        (self.snapshot / "tools").mkdir()
        (self.snapshot / "analysis").mkdir()
        (self.snapshot / "src/a.c").write_bytes(b"a\r\n\r\n")
        (self.snapshot / "src/private.c").write_bytes(b"private\n")
        (self.snapshot / "tools/tool.py").write_bytes(b"print(1)\n")
        self.save_receipt()

    def git(self, *args):
        return subprocess.run(["git", "-c", "core.autocrlf=false", "-c",
                               "core.hooksPath=" + str(self.root / "no-hooks"), *args], cwd=self.repo,
                              check=True, capture_output=True).stdout

    def save_receipt(self):
        files = {path.relative_to(self.snapshot).as_posix(): hashlib.sha256(path.read_bytes()).hexdigest()
                 for folder in ("src", "tools") for path in (self.snapshot / folder).iterdir()}
        self.receipt = dict(snapshot=str(self.snapshot), source_sha256=files)
        (self.snapshot / "analysis/source-snapshot.json").write_text(json.dumps(self.receipt), encoding="utf-8")

    def compare(self, prefixes=None):
        return COMPARE.compare(self.snapshot, self.repo, "HEAD", prefixes)

    def test_default_scopes_and_both_one_sided_paths(self):
        result = self.compare()
        self.assertEqual(result["counts"], dict(terminal_empty_lines_only=1, git_only=1, snapshot_only=1, identical=1))
        self.assertEqual(result["prefixes"], ["src", "tools"])
        self.assertEqual(result["verified_snapshot_files"], 3)
        self.assertEqual(next(row for row in result["files"] if row["path"] == "src/a.c")["git_oid"],
                         self.git("rev-parse", "HEAD:src/a.c").decode().strip())

    def test_batch_reader_uses_constant_three_git_processes(self):
        for index in range(80):
            (self.repo / f"src/file{index}.c").write_bytes(b"same\n")
        self.git("add", ".")
        self.git("-c", "user.name=Fixture", "-c", "user.email=fixture@example.invalid",
                 "-c", "commit.gpgsign=false", "commit", "-qm", "many")
        original = subprocess.Popen
        with mock.patch.object(COMPARE.subprocess, "Popen", wraps=original) as calls:
            result = self.compare()
        commands = [call.args[0] for call in calls.call_args_list]
        self.assertEqual(len(commands), 3)
        self.assertEqual(sum("cat-file" in command for command in commands), 1)
        self.assertGreater(len(result["files"]), 80)

    def test_tampered_snapshot_is_rejected(self):
        (self.snapshot / "src/a.c").write_bytes(b"changed\n")
        with self.assertRaisesRegex(ValueError, "snapshot SHA256 mismatch"):
            self.compare()

    def test_authorized_scope_and_path_escape_are_enforced(self):
        with self.assertRaisesRegex(ValueError, "prefix must select authored"):
            self.compare(["analysis"])
        with self.assertRaisesRegex(ValueError, "not authorized"):
            self.compare(["docs"])
        self.receipt["source_sha256"]["src/../outside.c"] = "0" * 64
        (self.snapshot / "analysis/source-snapshot.json").write_text(json.dumps(self.receipt))
        with self.assertRaisesRegex(ValueError, "invalid source path"):
            self.compare()

    def test_cli_machine_json_and_fresh_output(self):
        output = self.root / "comparison.json"
        command = [sys.executable, "-B", str(TOOLS / "compare-frozen-source.py"),
                   "--snapshot", str(self.snapshot), "--repository", str(self.repo),
                   "--ref", "HEAD", "--output", str(output)]
        result = subprocess.run(command, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(json.loads(output.read_text())["counts"]["snapshot_only"], 1)
        self.assertEqual(json.loads(result.stdout)["prefixes"], ["src", "tools"])
        self.assertEqual(subprocess.run(command, capture_output=True).returncode, 1)

    def test_unlisted_disk_files_are_never_read(self):
        (self.snapshot / "src/unlisted.c").write_bytes(b"not authorized\n")
        result = self.compare()
        self.assertNotIn("src/unlisted.c", [row["path"] for row in result["files"]])


if __name__ == "__main__":
    unittest.main()
