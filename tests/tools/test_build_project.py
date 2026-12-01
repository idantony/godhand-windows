"""Check unified build routing without launching compilers or touching build roots."""
import importlib.util
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import Mock, patch

PROJECT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT / "tools"))
spec = importlib.util.spec_from_file_location("build_project", PROJECT / "tools/build-project.py")
build = importlib.util.module_from_spec(spec)
spec.loader.exec_module(build)


class UnifiedBuildTests(unittest.TestCase):
    def commands(self, arguments=()):
        with patch("builtins.print"), patch.object(build.subprocess, "run", return_value=Mock(returncode=0)) as run:
            self.assertEqual(build.main(list(arguments)), 0)
        return [call.args[0] for call in run.call_args_list]

    def test_all_uses_two_fixed_roots_and_identical_cache(self):
        commands = self.commands()
        root = build.work_root(PROJECT)
        self.assertEqual(len(commands), 10)
        self.assertTrue(commands[0][2].endswith("build-native.py"))
        self.assertEqual(commands[0][commands[0].index("--scratch") + 1], str(root / "builds/test-tools"))
        self.assertEqual(commands[1][commands[1].index("--scratch") + 1], str(root / "builds/main"))
        self.assertEqual([c[c.index("--target") + 1] for c in commands[2:]], list(build.TOOL_TARGETS))
        for option, expected in (("--object-cache", root / "cache/windows-objects"),
                                 ("--compiler-cache", root / "cache/zig-global")):
            self.assertEqual({c[c.index(option) + 1] for c in commands}, {str(expected.resolve())})
        self.assertFalse(any("--no-object-cache" in c or "--skip-tests" in c for c in commands))

    def test_only_and_forwarding(self):
        commands = self.commands(["--only", "main", "--jobs", "2", "--hardware-audio",
                                  "--movie-codec", "codec.exe", "--sdk-lib", "sdk",
                                  "--compiler", "zig.exe", "--object-cache", "objects",
                                  "--compiler-cache", "zig-cache"])
        self.assertEqual(len(commands), 1)
        self.assertTrue(commands[0][2].endswith("build-windows.py"))
        self.assertNotIn("--hardware-audio", commands[0])
        self.assertNotIn("--movie-codec", commands[0])
        self.assertIn("--sdk-lib", commands[0])
        for c in commands:
            self.assertEqual(c[c.index("--jobs") + 1], "2")
            self.assertEqual(c[c.index("--compiler") + 1], str(Path("zig.exe").resolve()))
            self.assertEqual(c[c.index("--object-cache") + 1], str(Path("objects").resolve()))
        tools = self.commands(["--only", "test-tools", "--hardware-audio", "--movie-codec", "codec.exe"])
        self.assertEqual(len(tools), 9)
        self.assertIn("--hardware-audio", tools[0])
        self.assertIn("--movie-codec", tools[0])
        self.assertNotIn("native", [c[c.index("--target") + 1] for c in tools[1:]])

    def test_failure_stops_later_commands_and_preserves_code(self):
        for failure_at in (0, 2):
            outcomes = [Mock(returncode=0)] * failure_at + [Mock(returncode=7)]
            with patch("builtins.print"), patch.object(build.subprocess, "run", side_effect=outcomes) as run:
                self.assertEqual(build.main([]), 7)
                self.assertEqual(run.call_count, failure_at + 1)

    def test_archive_report_forwarded_only_to_native_verification(self):
        with tempfile.TemporaryDirectory() as folder:
            report = Path(folder) / "fresh.json"
            for only in ("all", "test-tools"):
                commands = self.commands(["--only", only, "--archive-report", str(report)])
                self.assertEqual(commands[0][commands[0].index("--archive-report") + 1],
                                 str(report.resolve()))
                self.assertTrue(all("--archive-report" not in c for c in commands[1:]))
                self.assertFalse(report.exists())

    def test_archive_report_rejects_main_without_running_child(self):
        with patch.object(build.subprocess, "run") as run, patch("sys.stderr") as stderr:
            with self.assertRaises(SystemExit) as error:
                build.main(["--only", "main", "--archive-report", "fresh.json"])
            self.assertEqual(error.exception.code, 2)
            self.assertIn("requires native verification", "".join(c.args[0] for c in stderr.write.call_args_list))
            run.assert_not_called()

    def test_existing_archive_report_is_preserved_without_running_child(self):
        with tempfile.TemporaryDirectory() as folder:
            report = Path(folder) / "existing.json"
            report.write_bytes(b"existing evidence\n")
            with patch.object(build.subprocess, "run") as run, patch("sys.stderr"):
                with self.assertRaises(SystemExit) as error:
                    build.main(["--archive-report", str(report)])
                self.assertEqual(error.exception.code, 2)
                run.assert_not_called()
            self.assertEqual(report.read_bytes(), b"existing evidence\n")

    def test_invalid_jobs_never_runs_child(self):
        with patch.object(build.subprocess, "run") as run:
            with self.assertRaises(SystemExit):
                build.main(["--jobs", "17"])
            run.assert_not_called()


if __name__ == "__main__":
    unittest.main()
