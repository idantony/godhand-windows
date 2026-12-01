import hashlib
import importlib.util
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from workspace_paths import work_root

TOOL = ROOT / "tools" / "normalize-git-patch.py"
BUILD_ROOT = work_root(ROOT) / "builds/test-tools/checks/patch-normalizer"
spec = importlib.util.spec_from_file_location("normalize_git_patch", TOOL)
normalizer = importlib.util.module_from_spec(spec)
spec.loader.exec_module(normalizer)


def git(cwd, *args, data=None):
    result = subprocess.run(["git", *args], cwd=cwd, input=data,
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if result.returncode:
        raise AssertionError(result.stderr.decode(errors="replace"))
    return result.stdout


class NormalizeGitPatchTests(unittest.TestCase):
    def setUp(self):
        BUILD_ROOT.mkdir(parents=True, exist_ok=True)
        self.temp = tempfile.TemporaryDirectory(dir=BUILD_ROOT)
        self.repo = Path(self.temp.name) / "repo"
        self.repo.mkdir()
        git(self.repo, "init", "-q")
        git(self.repo, "config", "user.email", "test@example.invalid")
        git(self.repo, "config", "user.name", "Patch Test")
        git(self.repo, "config", "core.autocrlf", "false")
        git(self.repo, "commit", "--allow-empty", "-qm", "empty base")

    def tearDown(self):
        self.temp.cleanup()

    def make_patch(self, files, new_files=()):
        for name, content in files.items():
            path = self.repo / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(content)
        git(self.repo, "add", "-A")
        git(self.repo, "commit", "-qm", "base")
        for name, content in files.items():
            (self.repo / name).write_bytes(content + b" changed\n")
        for name, content in new_files:
            path = self.repo / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(content)
        return git(self.repo, "diff", "--no-ext-diff", "--binary", data=None)

    def assert_applies(self, patch_bytes):
        git(self.repo, "reset", "--hard", "-q", "HEAD")
        git(self.repo, "apply", "--check", data=patch_bytes)
        git(self.repo, "apply", data=patch_bytes)

    def test_modification_patch_applies_and_valid_output_is_semantic_identity(self):
        patch = self.make_patch({"old.txt": b"before\n"})
        src, dst = self.repo / "input.patch", self.repo / "output.patch"
        src.write_bytes(patch)
        result = normalizer.derive(src, hashlib.sha256(patch).hexdigest(), dst)
        self.assertEqual(dst.read_bytes(), patch)
        self.assertEqual(result["original_sha256"], result["derived_sha256"])
        self.assert_applies(dst.read_bytes())

    def test_crlf_and_missing_new_file_mode_are_repaired(self):
        patch = (b"diff --git a/new.txt b/new.txt\r\n--- /dev/null\r\n"
                 b"+++ b/new.txt\r\n@@ -0,0 +1 @@\r\n+hello\r\n")
        src, dst = self.repo / "input.patch", self.repo / "output.patch"
        src.write_bytes(patch)
        result = normalizer.derive(src, hashlib.sha256(patch).hexdigest(), dst)
        expected = patch.replace(b"\r\n", b"\n").replace(
            b"diff --git a/new.txt b/new.txt\n",
            b"diff --git a/new.txt b/new.txt\nnew file mode 100644\n")
        self.assertEqual(dst.read_bytes(), expected)
        self.assertEqual(result["changes"], {"crlf_sequences_replaced": 5,
                                             "new_file_modes_inserted": 1})
        self.assert_applies(dst.read_bytes())
        self.assertEqual((self.repo / "new.txt").read_bytes(), b"hello\n")

    def test_wrong_hash_creates_no_output(self):
        src, dst = self.repo / "input.patch", self.repo / "out.patch"
        src.write_bytes(b"contents")
        with self.assertRaisesRegex(ValueError, "mismatch"):
            normalizer.derive(src, "0" * 64, dst)
        self.assertFalse(dst.exists())

    def test_deleted_content_is_not_new_file_metadata(self):
        path = self.repo / "old.txt"
        path.write_bytes(b"-- /dev/null\n")
        git(self.repo, "add", "old.txt")
        git(self.repo, "commit", "-qm", "existing text")
        path.write_bytes(b"after\n")
        patch = git(self.repo, "diff", "--no-ext-diff")
        self.assertIn(b"\n--- /dev/null\n", patch)
        result, changes = normalizer.normalize(patch)
        self.assertEqual(result, patch)
        self.assertEqual(changes["new_file_modes_inserted"], 0)
        self.assert_applies(result)
        self.assertEqual(path.read_bytes(), b"after\n")

    def test_existing_output_is_preserved(self):
        src, dst = self.repo / "input.patch", self.repo / "out.patch"
        src.write_bytes(b"contents")
        dst.write_bytes(b"keep")
        with self.assertRaises(FileExistsError):
            normalizer.derive(src, hashlib.sha256(b"contents").hexdigest(), dst)
        self.assertEqual(dst.read_bytes(), b"keep")

    def test_real_fixture_matches_known_derived_hash(self):
        fixture = work_root(ROOT) / "staging/r200-part15-effect/fixture.patch"
        if not fixture.is_file():
            self.skipTest("private original handoff fixture is unavailable")
        expected_input = "d47dd382b6111deef1d5191d79d9b4106381df2372a88c3a2cadb922cbc578b6"
        expected_output = "39358f919cac1a6a7cc353873aed2617c928066d9261748272dcaf0d0f424c08"
        output = self.repo / "fixture.normalized.patch"
        result = normalizer.derive(fixture, expected_input, output)
        self.assertEqual(result["derived_sha256"], expected_output)
        self.assertEqual(hashlib.sha256(fixture.read_bytes()).hexdigest(), expected_input)


if __name__ == "__main__":
    unittest.main()
