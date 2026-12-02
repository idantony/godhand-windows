import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
SPEC = importlib.util.spec_from_file_location("windows_build", ROOT / "tools/build-windows.py")
BUILD = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(BUILD)


class WindowsLinkContextTests(unittest.TestCase):
    def setUp(self):
        scratch = ROOT / ".work/tests"
        scratch.mkdir(parents=True, exist_ok=True)
        temporary = tempfile.TemporaryDirectory(dir=scratch)
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name).resolve()
        self.project = self.root / "源 snapshot"
        self.project.mkdir()
        self.build = self.root / "stable target"
        self.build.mkdir()

    def test_compile_keeps_source_context_and_command(self):
        command = ["zig", "cc", "-c", "src/main.c", "-o", "main.o"]
        actual, cwd, response = BUILD.prepare_windows_step(
            "compile-main", command, self.project, self.build)
        self.assertEqual(actual, command)
        self.assertEqual(cwd, self.project)
        self.assertIsNone(response)
        self.assertFalse((self.build / "link.rsp").exists())

    def test_same_link_inputs_from_two_snapshots_keep_cwd_and_response(self):
        stable_object = self.build / "已编译 object.o"
        executable = self.build / "game.exe"
        sdk = self.root / "SDK libs"
        flags = ["-target", "x86_64-windows-gnu", stable_object, "-L" + str(sdk), "-o", executable]
        command = ["zig", "c++", *flags]
        other_snapshot = self.root / "next snapshot"
        other_snapshot.mkdir()
        first = BUILD.prepare_windows_step("link", command, self.project, self.build)
        second = BUILD.prepare_windows_step("link", command, other_snapshot, self.build)
        self.assertEqual(first, second)
        actual, cwd, response = second
        self.assertEqual(cwd, self.build)
        path = Path(response["path"])
        self.assertEqual(path, self.build / "link.rsp")
        self.assertEqual(actual, ["zig", "c++", "@" + str(path)])
        tokens = [json.loads(line) for line in path.read_text(encoding="utf-8").splitlines()]
        self.assertEqual(tokens, [str(flag).replace("\\", "/") for flag in flags])


if __name__ == "__main__":
    unittest.main()
