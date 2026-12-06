import importlib.util
from pathlib import Path
import subprocess
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location("skill_sync", Path(__file__).parents[1] / "scripts/sync-skill-from-git.py")
MODULE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MODULE)


class SkillSyncTests(unittest.TestCase):
    def test_preserves_independent_unchanged_notes_and_accepts_crlf(self):
        with tempfile.TemporaryDirectory() as directory:
            root, installed = self.fixture(Path(directory))
            result = MODULE.sync(root, "skill/port", installed, "HEAD~1")
            self.assertEqual((installed / "SKILL.md").read_bytes(), b"new\n")
            self.assertEqual((installed / "case.md").read_bytes(), b"independent notes\n")
            self.assertEqual((installed / "new.md").read_bytes(), b"added\n")
            self.assertEqual(len(result["files"]), 2)

    def test_conflict_preflight_prevents_partial_sync(self):
        with tempfile.TemporaryDirectory() as directory:
            root, installed = self.fixture(Path(directory))
            (installed / "new.md").write_bytes(b"independent\n")
            with self.assertRaisesRegex(ValueError, "independent installed edit"):
                MODULE.sync(root, "skill/port", installed, "HEAD~1")
            self.assertEqual((installed / "SKILL.md").read_bytes(), b"old\r\n")

    def test_rejects_subtree_escape(self):
        for path in ("../skill", "/skill", "C:/skill", ".", "skill\\port"):
            with self.subTest(path=path), self.assertRaises(ValueError):
                MODULE.relative_skill_path(path)

    def fixture(self, directory):
        root = directory / "repo"
        root.mkdir()
        def git(*args):
            return subprocess.check_output(["git", "-C", str(root), *args], stderr=subprocess.DEVNULL)
        git("init", "-q")
        git("config", "user.name", "Skill sync test")
        git("config", "user.email", "test@example.invalid")
        git("config", "core.autocrlf", "false")
        source = root / "skill/port"
        source.mkdir(parents=True)
        (source / "SKILL.md").write_bytes(b"old\n")
        (source / "case.md").write_bytes(b"shared\n")
        git("add", ".")
        git("commit", "-qm", "base")
        (source / "SKILL.md").write_bytes(b"new\n")
        (source / "new.md").write_bytes(b"added\n")
        git("add", ".")
        git("commit", "-qm", "update")
        installed = directory / "installed"
        installed.mkdir()
        (installed / "SKILL.md").write_bytes(b"old\r\n")
        (installed / "case.md").write_bytes(b"independent notes\n")
        return root, installed


if __name__ == "__main__":
    unittest.main()
