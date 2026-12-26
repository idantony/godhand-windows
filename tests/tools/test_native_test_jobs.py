"""Bounded reviewed execution, serial barriers and unmodified evidence contracts."""
import contextlib
import importlib.util
import io
import re
from pathlib import Path
import subprocess
import sys
import tempfile
import threading
import unittest
from unittest.mock import Mock, patch

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
def load(name, filename):
    spec = importlib.util.spec_from_file_location(name, TOOLS / filename)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module
build = load("native_test_jobs_build", "build-native.py")
project = load("native_test_jobs_project", "build-project.py")
from test_contracts import manifest_cases
from native_build_evidence import NativeBuildEvidence, verified_test_output


class TestJobsTests(unittest.TestCase):
    def cases(self, count):
        return sorted(build.PARALLEL_EXTRA_TESTS)[:count]

    def test_reviewed_contracts_exist_and_hazards_stay_serial(self):
        manifest = manifest_cases(TOOLS / "build-native.py")
        self.assertTrue(build.PARALLEL_EXTRA_TESTS.issubset(set(manifest)))
        self.assertEqual(len(build.PARALLEL_EXTRA_TESTS), 132)
        self.assertTrue({
            ('game-scene-at-point', 'tests/core/test_game_scene_at_point.c', 'none'),
            ('game-heat-gain', 'tests/core/test_game_heat_gain.c', 'none'),
            ('game-stage-shadow', 'tests/core/test_game_stage_shadow.c', 'iso'),
        }.issubset(build.PARALLEL_EXTRA_TESTS))
        approved = {case[0] for case in build.PARALLEL_EXTRA_TESTS}
        for case in manifest:
            if case[2] not in ("none", "iso", "elf", "both"):
                self.assertNotIn(case[0], approved)
        for name in ("game-om33f", "game-enemy-actor", "game-actor-matrix", "game-player-springs", "game-om309", "game-enemy-resources",
                     "game-em27-retired-escape", "game-actor-attached-pitch", "game-actor-attached-sound",
                     "r103-registered-take", "game-enemy-first-damage", "audio-session-volume", "video-player",
                     "se-voice", "game-object-sounds", "native-test-assertions"):
            self.assertNotIn(name, approved)
        case = self.cases(1)[0]
        self.assertNotIn((case[0], "tests/new_fixture.c", case[2]), build.PARALLEL_EXTRA_TESTS)
        self.assertNotIn((case[0], case[1], "scratch"), build.PARALLEL_EXTRA_TESTS)
        self.assertNotIn(("new-" + case[0], case[1], case[2]), build.PARALLEL_EXTRA_TESTS)

    def test_reviewed_sources_and_local_fixtures_have_no_external_writers_or_devices(self):
        # Fail for review if an admitted test later acquires an obvious external
        # side effect. This guard supplements the explicit audit, not a sandbox.
        tests_root = (TOOLS.parent / "tests").resolve()
        seen = set()
        def check(path):
            path = path.resolve()
            if path in seen or not path.is_relative_to(tests_root) or not path.is_file():
                return
            seen.add(path)
            text = path.read_text(encoding="utf-8-sig")
            self.assertNotRegex(text, r"\b(?:fwrite|freopen|remove|rename|mkdir|_wfopen|system|popen|"
                                r"CreateFile\w*|CreateProcess\w*|DeleteFile\w*|SetEnvironmentVariable\w*|"
                                r"_putenv\w*|gh_audio_output_create|waveOut\w*)\s*\(", str(path))
            self.assertNotIn("test_scratch.h", text, str(path))
            for call in re.findall(r"\bfopen\([^;]*?\)", text):
                self.assertRegex(call, r',\s*"rb"\s*\)$', str(path))
            for include in re.findall(r'#\s*include\s*"([^"]+)"', text):
                check(path.parent / include)
        for _, source, _ in build.PARALLEL_EXTRA_TESTS:
            check(TOOLS.parent / source)

    def test_default_serial_order_and_skip(self):
        cases = self.cases(3)
        calls, skipped = [], []
        def run(label, command):
            self.assertIs(threading.current_thread(), threading.main_thread())
            calls.append((label, command))
        build.execute_extra_tests(cases, lambda c: None if c == cases[1] else [c[0]], run, skipped.append)
        self.assertEqual(calls, [("test-" + c[0], [c[0]]) for c in (cases[0], cases[2])])
        self.assertEqual(skipped, ["test-" + cases[1][0]])

    def test_bound_parallel_workers_and_serial_barriers(self):
        for jobs in (2, 3, 4):
            with self.subTest(jobs=jobs):
                cases = self.cases(jobs)
                barrier = threading.Barrier(jobs, timeout=5)
                lock = threading.Lock()
                active, peak, done = 0, 0, []
                serial = ("unreviewed", "tests/new.c", "none")
                def run(label, command):
                    nonlocal active, peak
                    if label == "test-unreviewed":
                        self.assertEqual(active, 0)
                        self.assertEqual(len(done), jobs)
                        done.append(label)
                        return
                    with lock:
                        active += 1
                        peak = max(peak, active)
                    barrier.wait()
                    with lock:
                        done.append(label)
                        active -= 1
                build.execute_extra_tests([*cases, serial], lambda c: [c[0]], run,
                                          self.fail, test_jobs=jobs)
                self.assertEqual(peak, jobs)
                self.assertEqual(len(set(done)), jobs + 1)
                self.assertEqual(done[-1], "test-unreviewed")

    def test_unexpected_exception_joins_workers_before_propagation(self):
        cases = self.cases(2)
        joined = threading.Event()
        started = threading.Barrier(2, timeout=5)
        def run(label, command):
            started.wait()
            if label == "test-" + cases[0][0]:
                raise RuntimeError("worker failed")
            joined.set()
        with self.assertRaisesRegex(RuntimeError, "worker failed"):
            build.execute_extra_tests(cases, lambda c: [c[0]], run, self.fail, test_jobs=2)
        self.assertTrue(joined.is_set())

    def test_real_children_keep_raw_output_failure_audit_and_source_binding(self):
        # Tiny Python children, never a compiler/game/QA process. Every scheduled
        # case really executes and its separate output verifies via production evidence.
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "sentinel.c"
            source.write_text("unchanged source")
            import hashlib
            def hashes(project, names):
                return {n: hashlib.sha256((project / n).read_bytes()).hexdigest() for n in names}
            initial = hashes(root, ["sentinel.c"])
            manifest = {"steps": []}
            evidence = NativeBuildEvidence(root, root / "report.json", manifest, initial, hashes)
            # Unit-only build identity for the fixed interpreter fixture; no compiler runs.
            evidence.compiled_output(["fixture", "-o", sys.executable], evidence.sources([source]))
            cases = self.cases(4)
            labels = {"test-" + c[0]: i for i, c in enumerate(cases)}
            lock = threading.Lock()
            def command(case):
                i = cases.index(case)
                return [sys.executable, "-c", "import sys;sys.stdout.buffer.write(bytes([255," + str(i) + ",13,10]));sys.exit(" + str(i % 2) + ")"]
            def run(label, cmd):
                details = evidence.before(label, cmd)
                result = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=False)
                step = dict(name=label, command=cmd, returncode=result.returncode,
                            process_executed=True, **details)
                with lock:
                    step.update(evidence.test_output(step, result.stdout))
                    if result.returncode:
                        step.update(evidence.failure(label, "failed child"))
                    manifest["steps"].append(step)
            build.execute_extra_tests(cases, command, run, self.fail, test_jobs=4)
            self.assertEqual(len(manifest["steps"]), 4)
            self.assertEqual(len({s["test_output"]["path"] for s in manifest["steps"]}), 4)
            for step in manifest["steps"]:
                i = labels[step["name"]]
                self.assertEqual(step["returncode"], i % 2)
                self.assertEqual(verified_test_output(step, initial), bytes([255, i, 13, 10]))
                if i % 2:
                    self.assertTrue(Path(step["failure_output"]["path"]).is_file())
            self.assertFalse(manifest["failure_source_changed"])
            self.assertEqual(hashes(root, initial), initial)

    def test_native_cli_admits_only_full_keep_going_and_valid_range(self):
        for options in (["--test-jobs", "0"], ["--test-jobs", "5"],
                        ["--test-jobs", "2"],
                        ["--test-jobs", "2", "--keep-going", "--focus", "game-enemy-first-damage"],
                        ["--test-jobs", "2", "--keep-going", "--skip-tests"]):
            with self.subTest(options=options), patch.object(sys, "argv", ["build-native.py", *options]), \
                    patch.object(build, "build_native") as run, contextlib.redirect_stderr(io.StringIO()):
                with self.assertRaises(SystemExit) as stopped:
                    build.main()
                self.assertEqual(stopped.exception.code, 2)
                run.assert_not_called()
        for options, expected in (([], 1), (["--test-jobs", "4", "--keep-going"], 4)):
            with patch.object(sys, "argv", ["build-native.py", *options]), \
                    patch.object(build, "missing_full_suite_references", return_value=[]), \
                    patch.object(build, "BuildDirectoryLock"), \
                    patch.object(build, "overlaps_authored_tree", return_value=False), \
                    patch.object(build, "build_native", return_value=0) as run:
                self.assertEqual(build.main(), 0)
                self.assertEqual(run.call_args.args[0].test_jobs, expected)

    def test_unified_forwarding_only_native_and_validation(self):
        with patch.object(project.subprocess, "run", return_value=Mock(returncode=0)) as run, patch("builtins.print"):
            self.assertEqual(project.main(["--test-jobs", "4", "--keep-going"]), 0)
            commands = [call.args[0] for call in run.call_args_list]
            self.assertEqual(commands[0][commands[0].index("--test-jobs") + 1], "4")
            self.assertTrue(all("--test-jobs" not in cmd for cmd in commands[1:]))
        for options in (["--test-jobs", "0"], ["--test-jobs", "5"], ["--test-jobs", "2"],
                        ["--test-jobs", "2", "--keep-going", "--only", "main"],
                        ["--test-jobs", "2", "--keep-going", "--only", "native-tests", "--focus", "x"]):
            with self.subTest(options=options), patch.object(project.subprocess, "run") as run, \
                    contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                project.main(options)
            run.assert_not_called()


if __name__ == "__main__":
    unittest.main()
