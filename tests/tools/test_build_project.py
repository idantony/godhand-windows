"""Check unified build routing without launching compilers or touching build roots."""
import importlib.util
import hashlib
import io
import json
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

    def test_early_module_cache_requires_focused_archived_run(self):
        option = "--publish-modules-after-link"
        base = ["--only", "native-tests", "--focus", "game-enemy-motion"]
        with tempfile.TemporaryDirectory() as tmp:
            archive = ["--archive-report", str(Path(tmp) / "focused.json")]
            self.assertNotIn(option, self.commands(base + archive)[0])
            self.assertIn(option, self.commands(base + archive + [option])[0])
            for args in (base, base[:2] + archive):
                with self.assertRaises(SystemExit), patch("sys.stderr", io.StringIO()):
                    build.main(args + [option])

    def test_all_uses_two_fixed_roots_and_identical_cache(self):
        commands = self.commands()
        root = build.work_root(PROJECT)
        self.assertEqual(len(commands), 2 + len(build.TOOL_TARGETS))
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
        self.assertEqual(len(tools), 1 + len(build.TOOL_TARGETS))
        self.assertIn("--hardware-audio", tools[0])
        self.assertIn("--movie-codec", tools[0])
        self.assertNotIn("native", [c[c.index("--target") + 1] for c in tools[1:]])

    def test_native_reuse_explicit_options_are_forwarded_only_to_native(self):
        for option in ("--reuse-test-executables", "--reuse-frozen-test-executables", "--no-test-executable-reuse"):
            commands = self.commands([option])
            self.assertIn(option, commands[0])
            self.assertTrue(all(option not in command for command in commands[1:]))
            with patch.object(build.subprocess, "run") as run, patch("sys.stderr"):
                with self.assertRaises(SystemExit):
                    build.main(["--only", "main", option])
                run.assert_not_called()
        self.assertTrue(all("--reuse-test-executables" not in c for c in self.commands()))
        with patch.object(build.subprocess, "run") as run, patch("sys.stderr"):
            with self.assertRaises(SystemExit):
                build.main(["--reuse-test-executables", "--no-test-executable-reuse"])
            run.assert_not_called()

    def test_failure_stops_later_commands_and_preserves_code(self):
        for failure_at in (0, 2):
            outcomes = [Mock(returncode=0)] * failure_at + [Mock(returncode=7)]
            with patch("builtins.print"), patch.object(build.subprocess, "run", side_effect=outcomes) as run:
                self.assertEqual(build.main([]), 7)
                self.assertEqual(run.call_count, failure_at + 1)

    def test_native_tests_share_the_full_verification_command(self):
        options = ["--jobs", "2", "--hardware-audio", "--movie-codec", "codec.exe"]
        full = self.commands(["--only", "test-tools", *options])[0]
        self.assertEqual(self.commands(["--only", "native-tests", *options]), [full])
        focused = self.commands(["--only", "native-tests", "--focus", "se-voice",
                                 "--focus", "mc-file-save"])[0]
        self.assertEqual([focused[i + 1] for i, value in enumerate(focused)
                          if value == "--focus"], ["se-voice", "mc-file-save"])

    def test_incompatible_native_selection_rejects_before_build(self):
        for args in (["--only", "main", "--focus", "se-voice"],
                     ["--only", "native-tests", "--windows-report-dir", "unused"]):
            with self.subTest(args=args), patch.object(build.subprocess, "run") as run, patch("sys.stderr"):
                with self.assertRaises(SystemExit):
                    build.main(args)
                run.assert_not_called()

    def test_windows_tools_use_the_existing_commands_and_shared_roots(self):
        full = self.commands(["--only", "test-tools", "--jobs", "2"])[1:]
        self.assertEqual(self.commands(["--only", "windows-tools", "--jobs", "2"]), full)
        for target, command in zip(build.TOOL_TARGETS, full):
            with self.subTest(target=target):
                self.assertEqual(self.commands(["--only", target, "--jobs", "2"]), [command])

    def test_windows_tool_build_rejects_native_report_before_creating_outputs(self):
        for only in ("windows-tools", *build.TOOL_TARGETS):
            with self.subTest(only=only), patch.object(build.subprocess, "run") as run, patch("sys.stderr"):
                with self.assertRaises(SystemExit):
                    build.main(["--only", only, "--archive-report", "fresh.json"])
                run.assert_not_called()

    def test_archive_report_forwarded_only_to_native_verification(self):
        with tempfile.TemporaryDirectory() as folder:
            report = Path(folder) / "fresh.json"
            for only in build.NATIVE_GROUPS:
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


class WindowsArchiveTests(unittest.TestCase):
    CHILD = r"""
import datetime
import hashlib
import json
from pathlib import Path
import sys

scratch = Path(sys.argv[sys.argv.index('--scratch') + 1])
target = sys.argv[sys.argv.index('--target') + 1]
mode = sys.argv[1]

print('real stdout progress', flush=True)
print('real stderr detail', file=sys.stderr, flush=True)

if mode not in ('stale', 'failed'):
    build_directory = scratch / 'build' / ('windows-' + target)
    build_directory.mkdir(parents=True, exist_ok=True)
    executable = build_directory / 'owned-fixture.exe'
    executable.write_bytes(b'fixture only; never executed')

    report_target = 'wrong' if mode == 'wrong-target' else target
    report_status = 'failed' if mode == 'failed-report' else 'built'
    executable_sha256 = hashlib.sha256(executable.read_bytes()).hexdigest()
    if mode == 'wrong-sha':
        executable_sha256 = 'bad'

    report = {
        'created_utc': datetime.datetime.now(datetime.timezone.utc).isoformat(),
        'target': report_target,
        'status': report_status,
        'steps': [{'returncode': 0}],
        'executable': str(executable),
        'executable_sha256': executable_sha256,
        'source_sha256': {'module.c': hashlib.sha256(b'requested source').hexdigest()},
    }
    (build_directory / 'build-report.json').write_text(json.dumps(report))
    if '--keep-archive-executable' in sys.argv:
        saved = Path(sys.argv[sys.argv.index('--archive-build-report') + 1]).parent / executable.name
        saved.write_bytes(executable.read_bytes())
        report['archived_executable'] = str(saved)
        if mode == 'wrong-archive-sha':
            saved.write_bytes(b'not the recorded executable')
    Path(sys.argv[sys.argv.index('--archive-build-report') + 1]).write_text(json.dumps(report))
    if mode == 'fixed-overwritten':
        (build_directory / 'build-report.json').write_bytes(b'next build report')
        executable.write_bytes(b'next build executable')


exit_code = 7 if mode in ('failed', 'failed-report') else 0
sys.exit(exit_code)
"""

    def run_child(self, root, mode, keep=False):
        scratch = root / "scratch"
        evidence = root / "evidence"
        evidence.mkdir()
        (root / "module.c").write_bytes(b'other source' if mode == 'other-source' else b'requested source')
        command = [
            sys.executable, "-B", "-c", self.CHILD, mode,
            "--target", "native", "--scratch", str(scratch),
        ]
        with patch.object(build.sys, "stdout", io.StringIO()) as live_stdout, \
             patch.object(build.sys, "stderr", io.StringIO()) as live_stderr:
            exit_code = build.run_windows_archived(command, evidence, project=root, keep_executable=keep)
        receipt = json.loads((evidence / "native/receipt.json").read_text())
        return exit_code, receipt, live_stdout.getvalue(), live_stderr.getvalue()

    def test_real_child_streams_are_live_and_archived_and_report_hash_is_checked(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            exit_code, receipt, stdout, stderr = self.run_child(root, "success")
            self.assertEqual(exit_code, 0)
            self.assertIn("real stdout progress", stdout)
            self.assertIn("real stderr detail", stderr)
            self.assertTrue(receipt["report_fresh"])
            expected_logs = [
                ("stdout.log", "real stdout progress"),
                ("stderr.log", "real stderr detail"),
            ]
            for filename, expected_text in expected_logs:
                content = (root / "evidence/native" / filename).read_bytes()
                self.assertIn(expected_text.encode(), content)
                self.assertEqual(
                    receipt[filename + "_sha256"],
                    hashlib.sha256(content).hexdigest(),
                )
            self.assertFalse((root / "evidence/native/owned-fixture.exe").exists())
            self.assertEqual(
                build.file_sha256(Path(receipt["executable"])),
                receipt["executable_sha256"],
            )

    def test_wrong_target_or_executable_hash_rejects_built_report_but_preserves_it(self):
        cases = [("wrong-target", "target/status"), ("wrong-sha", "SHA-256")]
        for mode, expected_error in cases:
            with self.subTest(mode=mode), tempfile.TemporaryDirectory() as folder:
                root = Path(folder)
                exit_code, receipt, stdout, stderr = self.run_child(root, mode)
                self.assertEqual(exit_code, 1)
                self.assertIn(expected_error, receipt["validation_error"])
                self.assertTrue((root / "evidence/native/build-report.json").is_file())

    def test_private_executable_hash_mismatch_is_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            code, receipt, _, _ = self.run_child(Path(folder), "wrong-archive-sha", keep=True)
            self.assertEqual(code, 1)
            self.assertIn('SHA-256', receipt['validation_error'])
            self.assertNotIn('archived_executable', receipt)

    def test_private_report_and_executable_survive_immediate_fixed_overwrite(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            code, receipt, _, _ = self.run_child(root, "fixed-overwritten", keep=True)
            self.assertEqual(code, 0)
            self.assertEqual(Path(receipt["archived_executable"]).read_bytes(),
                             b'fixture only; never executed')
            self.assertEqual(json.loads((root / "evidence/native/build-report.json").read_text())["status"], "built")

    def test_kept_executable_survives_reuse_of_the_shared_build_slot(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            code, receipt, _, _ = self.run_child(root, "success", keep=True)
            self.assertEqual(code, 0)
            Path(receipt["executable"]).write_bytes(b"next build")
            saved = Path(receipt["archived_executable"])
            self.assertEqual(saved, root / "evidence/native/owned-fixture.exe")
            self.assertEqual(build.file_sha256(saved), receipt["executable_sha256"])

    def test_kept_executable_rejects_a_fresh_report_from_another_source(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            code, receipt, _, _ = self.run_child(root, "other-source", keep=True)
            self.assertEqual(code, 1)
            self.assertIn("sources differ", receipt["validation_error"])
            self.assertNotIn("archived_executable", receipt)
            # The child-owned artifact is retained as rejected evidence; it is
            # never certified or returned in the receipt after source mismatch.
            self.assertTrue((root / "evidence/native/owned-fixture.exe").exists())

    def test_keep_requires_an_archive_destination(self):
        with patch.object(build.subprocess, "run") as child, patch("sys.stderr"):
            with self.assertRaises(SystemExit):
                build.main(["--only", "main", "--keep-executable"])
            child.assert_not_called()

    def test_stale_report_is_never_archived_as_new_on_success_or_failure(self):
        for mode, expected_exit_code in [("stale", 1), ("failed", 7)]:
            with self.subTest(mode=mode), tempfile.TemporaryDirectory() as folder:
                root = Path(folder)
                previous_report = root / "scratch/build/windows-native/build-report.json"
                previous_report.parent.mkdir(parents=True)
                previous_report.write_bytes(b"previous successful report")
                exit_code, receipt, stdout, stderr = self.run_child(root, mode)
                self.assertEqual(exit_code, expected_exit_code)
                self.assertFalse(receipt["report_fresh"])
                self.assertFalse((root / "evidence/native/build-report.json").exists())
                self.assertEqual(previous_report.read_bytes(), b"previous successful report")
                self.assertIn(
                    "real stderr detail",
                    (root / "evidence/native/stderr.log").read_text(),
                )

    def test_existing_directory_rejected_before_any_child(self):
        with tempfile.TemporaryDirectory() as folder, \
             patch.object(build.subprocess, "run") as child_run, patch("sys.stderr"):
            with self.assertRaises(SystemExit):
                build.main(["--windows-report-dir", folder])
            child_run.assert_not_called()

    def test_opt_in_archives_only_windows_commands_and_keeps_routing(self):
        with tempfile.TemporaryDirectory() as folder:
            evidence = Path(folder) / "new"
            with patch("builtins.print"), \
                 patch.object(build.subprocess, "run", return_value=Mock(returncode=0)) as native_run, \
                 patch.object(build, "run_windows_archived", return_value=0) as windows_run:
                self.assertEqual(build.main(["--windows-report-dir", str(evidence)]), 0)
            self.assertEqual(native_run.call_count, 1)
            self.assertEqual(windows_run.call_count, 1 + len(build.TOOL_TARGETS))
            windows_targets = [
                call.args[0][call.args[0].index("--target") + 1]
                for call in windows_run.call_args_list
            ]
            self.assertEqual(windows_targets, ["native", *build.TOOL_TARGETS])

    def test_failed_child_new_report_and_streams_are_retained(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            exit_code, receipt, stdout, stderr = self.run_child(root, "failed-report")
            self.assertEqual(exit_code, 7)
            self.assertTrue(receipt["report_fresh"])
            report = json.loads((root / "evidence/native/build-report.json").read_text())
            self.assertEqual(report["status"], "failed")
            self.assertIn(
                "real stderr detail",
                (root / "evidence/native/stderr.log").read_text(),
            )

    def test_archived_failure_stops_later_windows_targets(self):
        with tempfile.TemporaryDirectory() as folder, patch("builtins.print"), \
             patch.object(build.subprocess, "run", return_value=Mock(returncode=0)), \
             patch.object(build, "run_windows_archived", side_effect=[0, 7]) as windows_run:
            evidence = Path(folder) / "new"
            self.assertEqual(build.main(["--windows-report-dir", str(evidence)]), 7)
            self.assertEqual(windows_run.call_count, 2)

    def test_empty_steps_report_is_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            executable = Path(folder) / "owned.exe"
            executable.write_bytes(b"owned")
            report = {
                "target": "native",
                "status": "built",
                "steps": [],
                "executable": str(executable),
                "executable_sha256": build.file_sha256(executable),
            }
            with self.assertRaisesRegex(ValueError, "invalid or failed step"):
                build.verify_windows_report(report, "native")

    def test_authored_directory_rejected_but_work_subdirectory_allowed(self):
        with tempfile.TemporaryDirectory() as folder:
            project = Path(folder) / "project"
            project.mkdir()
            with patch.object(build, "PROJECT", project), \
                 patch.object(build.subprocess, "run") as child_run, patch("sys.stderr"):
                with self.assertRaises(SystemExit):
                    build.main([
                        "--only", "main", "--windows-report-dir", str(project / "docs/reports"),
                    ])
                child_run.assert_not_called()
                self.assertFalse((project / "docs").exists())
                with patch.object(build, "run_windows_archived", return_value=0), \
                     patch("builtins.print"):
                    self.assertEqual(build.main([
                        "--only", "main", "--windows-report-dir", str(project / ".work/reports"),
                    ]), 0)

    def test_launch_failure_leaves_real_error_and_receipt(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            evidence = root / "evidence"
            evidence.mkdir()
            command = [
                str(root / "missing-child.exe"),
                "--target", "native", "--scratch", str(root / "scratch"),
            ]
            with patch("builtins.print"):
                self.assertEqual(build.run_windows_archived(command, evidence, project=root), 1)
            receipt = json.loads((evidence / "native/receipt.json").read_text())
            self.assertIn("launch_error", receipt)
            self.assertTrue((evidence / "native/stderr.log").read_bytes())


if __name__ == "__main__":
    unittest.main()
