"""Exercise writer-owned scheduling without a compiler or native process."""
import contextlib
import importlib.util
import io
from pathlib import Path
import sys
import tempfile
import threading
import unittest
from unittest.mock import Mock, patch

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
from compiled_objects import source_hashes
from native_build_evidence import NativeBuildEvidence, verified_test_output


def load(name):
    spec = importlib.util.spec_from_file_location(name, TOOLS / (name + ".py"))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


build, project = load("build-native"), load("build-project")


class Pipeline(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.cases = [(name, name + ".c", "none") for name in ("first", "second", "third")]
        for name, source, _ in self.cases:
            (self.root / source).write_text(name)
        self.initial = source_hashes(self.root, [c[1] for c in self.cases])
        self.archive = self.root / "receipt.json"
        self.evidence = NativeBuildEvidence(self.root, self.archive, {}, self.initial, source_hashes)
        self.executed, self.skipped = [], []

    def path(self, name):
        return self.root / ("test_" + name + ".exe")

    def link(self, case):
        name, source, _ = case
        exe = self.path(name)
        exe.write_bytes(name.encode())
        command = ["compiler", source, "-o", str(exe)]
        built = self.evidence.compiled_output(command, self.evidence.sources(command))
        return dict(name="compile-" + name + "-tests", returncode=0, process_executed=True,
                    compiled_executable=built)

    def consume(self, label, command):
        self.assertIs(threading.current_thread(), threading.main_thread())
        details = self.evidence.before(label, command)
        if details.get("identity_error"):
            raise ValueError(details["identity_error"])
        step = dict(name=label, command=list(map(str, command)), returncode=int(not self.executed),
                    process_executed=True, **details)
        step.update(self.evidence.test_output(step, b"preserved\r\n"))
        self.executed.append(step)

    def pipeline(self, link=None, consume=None, commands=None):
        return build.execute_native_pipeline(self.cases, link or self.link, self.path,
                                             commands or (lambda c: [self.path(c[0])]),
                                             consume or self.consume, self.skipped.append, self.evidence, 2)

    def test_overlap_manifest_order_keep_going_and_private_evidence(self):
        later_link = threading.Event()
        first_test = threading.Event()
        def link(case):
            if case[0] == "second":
                later_link.set()
                self.assertTrue(first_test.wait(5))
            return self.link(case)
        def consume(label, command):
            if label == "test-first":
                self.assertTrue(later_link.wait(5))
                first_test.set()
            self.consume(label, command)
        self.pipeline(link, consume)
        self.assertEqual([s["name"] for s in self.executed], ["test-" + c[0] for c in self.cases])
        self.assertEqual([s["returncode"] for s in self.executed], [1, 0, 0])
        for step in self.executed:
            self.assertEqual(verified_test_output(step, self.initial), b"preserved\r\n")

    def test_verified_hit_allowed_deferred_and_skipped_still_linked(self):
        consumed = threading.Event()
        def link(case):
            if case[0] == "first":
                self.assertTrue(consumed.wait(5))
            step = self.link(case)
            if case[0] == "second":
                step.update(process_executed=False, test_executable_reuse=dict(
                    reused=True, receipt="fixture.json", fingerprint="a" * 64))
            return step
        def consume(label, command):
            self.consume(label, command)
            consumed.set()
        with patch.object(build, "PARALLEL_EXTRA_TESTS", {self.cases[0]}):
            later = self.pipeline(link, consume, lambda c: None if c[0] == "third" else [self.path(c[0])])
        self.assertEqual(later, self.cases[:1])
        self.assertEqual([s["name"] for s in self.executed], ["test-second"])
        self.assertEqual(self.skipped, ["test-third"])
        self.assertEqual(len(self.evidence.compiled), 3)

    def test_failed_link_never_consumes_leftover_and_joins_sibling(self):
        self.path("first").write_bytes(b"stale")
        started, finished = threading.Event(), threading.Event()
        def link(case):
            if case[0] == "first":
                self.assertTrue(started.wait(5))
                raise SystemExit(17)
            started.set()
            try:
                return self.link(case)
            finally:
                finished.set()
        with self.assertRaises(SystemExit) as error:
            self.pipeline(link)
        self.assertEqual(error.exception.code, 17)
        self.assertTrue(finished.is_set())
        self.assertFalse(self.executed)

    def test_consumer_exception_waits_for_outstanding_link(self):
        started, release, finished = threading.Event(), threading.Event(), threading.Event()
        def link(case):
            if case[0] == "second":
                started.set()
                self.assertTrue(release.wait(5))
                finished.set()
            return self.link(case)
        def fail(*_):
            self.assertTrue(started.wait(5))
            release.set()
            raise RuntimeError("test launcher failed")
        with self.assertRaisesRegex(RuntimeError, "test launcher"):
            self.pipeline(link, fail)
        self.assertTrue(finished.is_set())

    def test_wrong_link_proof_fails_closed(self):
        for defect in ("status", "stale", "unexecuted", "missing-proof", "wrong-source", "wrong-output", "tampered"):
            with self.subTest(defect=defect):
                self.evidence.compiled.clear()
                self.cases = self.cases[:1]
                def link(case):
                    step = self.link(case)
                    if defect == "status":
                        step["returncode"] = 1
                    elif defect == "stale":
                        self.evidence.compiled.clear()
                    elif defect == "unexecuted":
                        step["process_executed"] = False
                    elif defect == "missing-proof":
                        step.update(process_executed=False, test_executable_reuse=dict(reused=True))
                    elif defect == "wrong-source":
                        step["compiled_executable"]["sources"][0]["sha256"] = "0" * 64
                    elif defect == "wrong-output":
                        step["compiled_executable"]["path"] = str(self.path("second"))
                    else:
                        self.path(case[0]).write_bytes(b"changed after link")
                    return step
                with self.assertRaises(ValueError):
                    self.pipeline(link)
                self.assertFalse(self.executed)

    def test_alias_and_extra_dependency_rejected_before_launch(self):
        compiler = Mock()
        self.cases.append(self.cases[0])
        with self.assertRaises(ValueError):
            self.pipeline(compiler)
        self.cases.pop()
        self.cases[0] = ("first", "first.c", "iso")
        for arg in ("other.exe", "codec.dll"):
            with self.assertRaises(ValueError):
                self.pipeline(compiler, commands=lambda c: [self.path(c[0]), arg])
        compiler.assert_not_called()

    def test_precompile_only_for_focused_native_contention(self):
        flag = '--precompile-focus-on-wait'
        options = ['--focus', 'game-enemy-first-damage']
        with patch.object(project.subprocess, 'run', return_value=Mock(returncode=0)) as child, patch('builtins.print'):
            self.assertEqual(project.main(['--only', 'native-tests', *options, flag]), 0)
            self.assertIn(flag, child.call_args.args[0])
        for flags in ([], [flag]):
            with patch.object(sys, 'argv', ['build-native.py', *options, *flags]), \
                    patch.object(build, 'BuildDirectoryLock') as lock, patch.object(build, 'build_native'), \
                    patch.object(build.FocusPrecompile, 'prepare') as prepare:
                build.main()
                self.assertEqual(bool(lock.call_args.kwargs['on_wait']), bool(flags))
                prepare.assert_not_called()
        for extra in ([], ['--focus', 'qa-tick-cap'], [*options, '--no-object-cache']):
            with contextlib.redirect_stderr(io.StringIO()), patch.object(build, 'BuildDirectoryLock') as lock, \
                    patch.object(sys, 'argv', ['build-native.py', flag, *extra]), self.assertRaises(SystemExit):
                build.main()
            lock.assert_not_called()

    def test_focused_pipeline_keeps_order_and_checks_device_argument(self):
        first = ("game-om309", self.cases[0][1], "both")
        cases = [first, *self.cases[1:]]
        def invoke(option):
            def command(case):
                args = ["iso", "elf", option] if case == first else []
                return [self.path(case[0]), *args]
            return build.execute_native_pipeline(cases, self.link, self.path, command,
                                                 self.consume, None, self.evidence, 2,
                                                 focused=True, hardware_audio=True)
        with patch.object(build, "PARALLEL_EXTRA_TESTS", set(cases)):
            with self.assertRaisesRegex(ValueError, "Unsupported pipeline dependency"):
                invoke("--other")
            self.assertFalse(self.executed)
            self.assertEqual(invoke("--hardware-audio"), [])
            self.assertEqual([step["name"] for step in self.executed], ["test-" + c[0] for c in cases])

    def test_focused_pipeline_cli(self):
        options = ["--only", "native-tests", "--focus", "game-om309", "--hardware-audio",
                   "--archive-report", str(self.archive), "--keep-going", "--pipeline-native-tests", "--jobs", "2"]
        with patch.object(project.subprocess, "run", return_value=Mock(returncode=0)) as child, patch("builtins.print"):
            self.assertEqual(project.main(options), 0)
            self.assertIn("--pipeline-native-tests", child.call_args_list[0].args[0])
        with patch.object(sys, "argv", ["build-native.py", *options[2:]]), patch.object(build, "BuildDirectoryLock"), \
                patch.object(build, "build_native", return_value=0) as call:
            self.assertEqual(build.main(), 0)
            self.assertTrue(call.call_args.args[0].pipeline_native_tests)
        for missing in ("--keep-going", "--archive-report"):
            invalid = options[:]
            i = invalid.index(missing)
            del invalid[i:i + (2 if missing == "--archive-report" else 1)]
            with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                project.main(invalid)

    def test_cli_opt_in_and_forwarding(self):
        options = ["--keep-going", "--archive-report", str(self.archive), "--private-independent-tests"]
        flag = "--pipeline-native-tests"
        with patch.object(project.subprocess, "run", return_value=Mock(returncode=0)) as child, patch("builtins.print"):
            self.assertEqual(project.main(options), 0)
            self.assertTrue(all(flag not in c.args[0] for c in child.call_args_list))
            child.reset_mock()
            self.assertEqual(project.main(options + [flag]), 0)
            self.assertIn(flag, child.call_args_list[0].args[0])
            self.assertTrue(all(flag not in c.args[0] for c in child.call_args_list[1:]))
        with patch.object(sys, "argv", ["build-native.py", *options, flag, "--jobs", "2"]), \
                patch.object(build, "missing_full_suite_references", return_value=[]), \
                patch.object(build, "BuildDirectoryLock"), patch.object(build, "build_native", return_value=0) as call:
            self.assertEqual(build.main(), 0)
            self.assertTrue(call.call_args.args[0].pipeline_native_tests)
        for extra in (["--focus", "case"], ["--hardware-audio"], ["--jobs", "1"], ["--jobs", "5"],
                      ["--movie-codec", "x"], ["--adx-reference-wave", "x"], ["--event-adx-reference-wave", "x"], []):
            argv = [flag, *options, *extra] if extra else [flag]
            with self.subTest(argv=argv), contextlib.redirect_stderr(io.StringIO()), \
                    patch.object(project.subprocess, "run") as child, patch.object(build, "BuildDirectoryLock") as lock, \
                    patch.object(sys, "argv", ["build-native.py", *argv]):
                with self.assertRaises(SystemExit):
                    project.main(["--only", "native-tests", *argv])
                with self.assertRaises(SystemExit):
                    build.main()
                child.assert_not_called()
                lock.assert_not_called()


class CompiledObjectArtifactsTests(unittest.TestCase):
    def test_all_requested_private_objects_including_cache_hits(self):
        # The R801 shim was absent from the old hand-maintained artifact list.
        paths = [Path("out/se_voice_r801_wait_audio.o"),
                 Path("out/se_voice_recording_sequence.o"),
                 Path("out/.test-object-fixture.o"), Path("out/game_services.o")]
        steps = [dict(command=["zig", "cc", "-c", "source.c", "-o", str(path)],
                      returncode=0, **({"object_cache": "verified-key"} if i == 1 else
                                      {"process_executed": False} if i == 2 else {}))
                 for i, path in enumerate(paths)]
        self.assertEqual(build.compiled_object_artifacts(steps), set(paths))
        self.assertEqual(build.compiled_object_artifacts(steps + steps), set(paths))

    def test_leftovers_failures_links_and_incomplete_commands_are_excluded(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            requested = root / "requested.o"
            stale = root / "unrequested.o"
            requested.write_bytes(b"current")
            stale.write_bytes(b"leftover")
            good = dict(command=["zig", "cc", "-c", "a.c", "-o", str(requested)], returncode=0)
            noise = [dict(command=["zig", "cc", "-c", "b.c", "-o", str(stale)], returncode=1),
                     dict(command=["zig", "cc", str(stale), "a.c", "-o", "test.exe"], returncode=0),
                     dict(command=["zig", "cc", "-M", "a.c"], returncode=0),
                     dict(command=["zig", "cc", "-c", "a.c", "-o"], returncode=0),
                     dict(command=["zig", "cc", "-c", "a.c", "-o", "unknown.o"])]
            self.assertEqual(build.compiled_object_artifacts([good, *noise]), {requested})
            self.assertEqual(build.compiled_object_artifacts([]), set())
            self.assertTrue(stale.is_file())


if __name__ == "__main__":
    unittest.main()
