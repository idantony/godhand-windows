"""Workflow regression tests; all generated repositories remain under the active work root."""
import importlib.util
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import unittest
import uuid
from contextlib import contextmanager
from unittest.mock import Mock, patch

PROJECT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT / "tools"))
from test_contracts import check_contracts, literal_argc, manifest_cases, TestContractError
from compiled_objects import OBJECT_CACHE_DIRECTORY
from workspace_paths import (default_object_cache, native_build_report, retry_windows_file_operation,
                             windows_build_report, work_root)

spec = importlib.util.spec_from_file_location("staged_eof", PROJECT / "tools/normalize-staged-eof.py")
eof = importlib.util.module_from_spec(spec)
spec.loader.exec_module(eof)
spec = importlib.util.spec_from_file_location("stage_snapshot", PROJECT / "tools/stage-verified-snapshot.py")
snapshot_stage = importlib.util.module_from_spec(spec)
spec.loader.exec_module(snapshot_stage)
spec = importlib.util.spec_from_file_location("freeze_source", PROJECT / "tools/freeze-source.py")
snapshot_freeze = importlib.util.module_from_spec(spec)
spec.loader.exec_module(snapshot_freeze)
SCRATCH = Path(os.environ.get("GH_TEST_SCRATCH", str(snapshot_freeze.SCRATCH / "tool-tests")))


@contextmanager
def override_work_root(value):
    # patch.dict clears/restores every variable. On Python 3.9 Windows that
    # drops unrelated inherited empty values from the native child environment.
    key = "GODHAND_WORK_ROOT"
    previous = os.environ.get(key)
    os.environ[key] = value
    try:
        yield
    finally:
        if previous is None:
            os.environ.pop(key, None)
        else:
            os.environ[key] = previous


class WorkflowTools(unittest.TestCase):
    def setUp(self):
        self.root = (SCRATCH / ("workflow-" + uuid.uuid4().hex)).resolve()
        if SCRATCH.resolve() not in self.root.parents:
            raise RuntimeError("Test repository escaped its dedicated scratch")
        self.root.mkdir(parents=True)
        self.git("init", "--quiet")
        self.git("config", "core.autocrlf", "false")

    def git(self, *args):
        return subprocess.check_output(["git", *args], cwd=self.root, stderr=subprocess.DEVNULL)

    def test_work_root_override_keeps_empty_git_config_in_real_children(self):
        # Supply an actual native empty value at process creation. Merely
        # checking os.environ in this process misses the Windows regression.
        environment = dict(os.environ, GIT_CONFIG_COUNT="1",
                           GIT_CONFIG_KEY_0="credential.helper", GIT_CONFIG_VALUE_0="")
        script = """
import os, subprocess, sys
sys.path.insert(0, sys.argv[1])
from test_project_workflow_tools import override_work_root
def child_git():
    subprocess.run(['git', 'init', '--quiet'], cwd=sys.argv[2], check=True)
    subprocess.run([sys.executable, '-c',
        "import os; assert 'GIT_CONFIG_VALUE_0' in os.environ; assert os.environ['GIT_CONFIG_VALUE_0'] == ''"], check=True)
child_git()
previous = os.environ.get('GODHAND_WORK_ROOT')
for value in ('', sys.argv[2]):
    with override_work_root(value):
        assert os.environ.get('GODHAND_WORK_ROOT') == value
        child_git()
    assert os.environ.get('GODHAND_WORK_ROOT') == previous
    child_git()
"""
        result = subprocess.run([sys.executable, "-B", "-c", script,
                                 str(PROJECT / "tests/tools"), str(self.root)],
                                env=environment, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)

    def stage(self, name, data):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        self.git("add", "--", name)
        return path

    def test_plain_snapshot_shares_only_default_object_cache(self):
        canonical = self.root / "canonical"
        (canonical / ".tools").mkdir(parents=True)
        (canonical / "tools").mkdir()
        for name in ("build-native.py", "build-windows.py", "compiled_objects.py"):
            (canonical / "tools" / name).touch()
        common = canonical / ".work"
        first = common / "verification/first/source"
        second = common / "verification/second/source"
        for donor in (first, second):
            donor.mkdir(parents=True)
        with override_work_root(""):
            for donor in (first, second):
                self.assertEqual(work_root(donor), donor / ".work")
                self.assertEqual(default_object_cache(donor, OBJECT_CACHE_DIRECTORY),
                                 common / OBJECT_CACHE_DIRECTORY)
            self.assertEqual(default_object_cache(canonical, OBJECT_CACHE_DIRECTORY),
                             common / OBJECT_CACHE_DIRECTORY)
        override = self.root / "explicit"
        with override_work_root(str(override)):
            self.assertEqual(default_object_cache(first, OBJECT_CACHE_DIRECTORY),
                             override / OBJECT_CACHE_DIRECTORY)

    def test_unrelated_work_directory_keeps_local_object_cache(self):
        project = self.root / "unrelated/.work/copy"
        project.mkdir(parents=True)
        with override_work_root(""):
            self.assertEqual(default_object_cache(project, OBJECT_CACHE_DIRECTORY),
                             project / ".work" / OBJECT_CACHE_DIRECTORY)

    def test_worker_hash_pairs_keep_both_file_versions(self):
        name = "src/model.c"
        old, new = "A" * 64, "B" * 64
        hash_rows = [{"path": name, "base": old, "overlay": new}]
        file_map = {"files": {name: {"base_sha256": old, "overlay_sha256": new}}}
        for receipt in (hash_rows, file_map):
            normalized, predecessors = snapshot_freeze.overlay_receipt(receipt)
            self.assertEqual(normalized["files"], [{"path": name, "sha256": new.lower()}])
            self.assertEqual(predecessors, {name: old.lower()})
        with self.assertRaisesRegex(ValueError, "duplicate"):
            snapshot_freeze.overlay_receipt(hash_rows * 2)
        normalized, predecessors = snapshot_freeze.overlay_receipt([{"path": name, "base": None, "overlay": new}])
        self.assertEqual(normalized["files"], [{"path": name, "sha256": new.lower()}])
        self.assertEqual(predecessors, {name: None})
        with self.assertRaisesRegex(ValueError, "SHA-256"):
            snapshot_freeze.overlay_receipt([{"path": name, "base": "", "overlay": new}])
        with self.assertRaisesRegex(ValueError, "hash pair"):
            snapshot_freeze.overlay_receipt([{"path": name, "overlay": new}])

    def test_freeze_from_worktree_inherits_base_disc_and_junctions(self):
        base = self.root / "base"
        analysis = base / "analysis"
        analysis.mkdir(parents=True)
        source = base / "src/model.c"
        source.parent.mkdir()
        source.write_bytes(b"int model;\n")
        baseline = analysis / "disc-baseline.json"
        baseline.write_bytes(b'{"disc": "fixture"}\n')
        pinned_disc = snapshot_freeze.digest(baseline)
        (analysis / "source-snapshot.json").write_text(json.dumps({
            "source_sha256": {"src/model.c": snapshot_freeze.digest(source)},
            "disc_baseline_sha256": pinned_disc,
        }), encoding="utf-8")
        for name in (".tools", "reference"):
            (base / name).mkdir()

        bundle = self.root / "bundle"
        fixture_name = "tests/core/motion_fixture.inc"
        fixture = bundle / fixture_name
        fixture.parent.mkdir(parents=True)
        fixture.write_bytes(b"int fixture(void) { return 1; }\n")
        (bundle / "receipt.json").write_text(json.dumps({"files": {
            fixture_name: {"base_sha256": None, "overlay_sha256": snapshot_freeze.digest(fixture)}
        }}), encoding="utf-8")

        def freeze(destination):
            args = ["freeze", "--base-snapshot", str(base), "--overlay-bundle", str(bundle),
                    "--destination", str(destination)]
            with patch.object(snapshot_freeze, "PROJECT", self.root), \
                 patch.object(snapshot_freeze, "SCRATCH", self.root), patch.object(sys, "argv", args):
                snapshot_freeze.main()

        output = self.root / "verified"
        freeze(output)
        self.assertEqual((output / fixture_name).read_bytes(), fixture.read_bytes())
        self.assertEqual((output / "analysis/disc-baseline.json").read_bytes(), baseline.read_bytes())
        for name in (".tools", "reference"):
            self.assertEqual((output / name).resolve(), (base / name).resolve())
        with override_work_root(""):
            self.assertEqual(default_object_cache(output, OBJECT_CACHE_DIRECTORY),
                             base / ".work" / OBJECT_CACHE_DIRECTORY)
        receipt = json.loads((output / "analysis/source-snapshot.json").read_text(encoding="utf-8"))
        self.assertEqual(receipt["disc_baseline_sha256"], pinned_disc)

        baseline.write_bytes(b'{"disc": "different"}\n')
        rejected = self.root / "rejected"
        with self.assertRaises(SystemExit):
            freeze(rejected)
        self.assertFalse(rejected.exists())

    def test_index_only_preserves_worker_and_snapshot(self):
        path = self.stage("src/demo.c", b"int value;\n\n\n")
        snapshot = self.root / "immutable-copy.c"
        snapshot.write_bytes(path.read_bytes())
        path.write_bytes(b"new worker edit\n\n")
        index = (self.root / ".git/index").read_bytes()
        plan = eof.normalize(self.root)
        self.assertEqual(len(plan["files"]), 1)
        self.assertEqual((self.root / ".git/index").read_bytes(), index)
        result = eof.normalize(self.root, apply=True)
        self.assertEqual(result["files"][0]["terminal_newlines_removed"], 2)
        self.assertEqual(self.git("show", ":src/demo.c"), b"int value;\n")
        self.assertEqual(path.read_bytes(), b"new worker edit\n\n")
        self.assertEqual(snapshot.read_bytes(), b"int value;\n\n\n")
        self.assertEqual(eof.normalize(self.root, apply=True)["files"], [])

    def test_worker_absolute_receipt_uses_relative_path_and_checks_predecessor(self):
        existing = {"relative": "src/model.c", "path": "G:/worker/src/model.c",
                    "sha256": "B" * 64, "bytes": 18,
                    "supersedes": {"path": "G:/base/src/model.c", "sha256": "A" * 64}}
        added = {"relative": "tests/model.c", "path": "G:/worker/tests/model.c",
                 "sha256": "C" * 64, "supersedes": None}
        normalized, predecessors = snapshot_freeze.overlay_receipt({"schema": 1, "files": [existing, added]})
        self.assertEqual(normalized["files"], [
            {"path": "src/model.c", "sha256": "b" * 64, "bytes": 18},
            {"path": "tests/model.c", "sha256": "c" * 64},
        ])
        self.assertEqual(predecessors, {"src/model.c": "a" * 64, "tests/model.c": None})
        del existing["supersedes"]
        with self.assertRaisesRegex(ValueError, "predecessor"):
            snapshot_freeze.overlay_receipt({"schema": 1, "files": [existing, added]})

    def test_worker_relative_receipts_enforce_all_supplied_predecessors(self):
        name, added = "src/model.c", "tests/model.c"
        old, new = "A" * 64, "B" * 64
        canonical = {"schema": 1, "files": [{"path": name, "sha256": new}, {"path": added, "sha256": new}],
                     "supersedes": {name: old, added: None}}
        chained = {"schema": 1, "files": [{"path": name, "sha256": new, "base_sha256": old},
                                         {"path": added, "overlay_sha256": new, "base_sha256": None}]}
        for receipt in (canonical, chained, {"files": chained["files"]}):
            normalized, predecessors = snapshot_freeze.overlay_receipt(receipt)
            self.assertEqual(normalized["files"], [{"path": name, "sha256": new.lower()},
                                                  {"path": added, "sha256": new.lower()}])
            self.assertEqual(predecessors, {name: old.lower(), added: None})
        with self.assertRaisesRegex(ValueError, "Conflicting"):
            snapshot_freeze.overlay_receipt({**chained, "supersedes": {name: new}})
        with self.assertRaisesRegex(ValueError, "Unmatched"):
            snapshot_freeze.overlay_receipt({**canonical, "supersedes": {"src/unrelated.c": old}})

    def test_rejects_other_whitespace_atomically(self):
        path = self.stage("src/demo.c", b"trailing space \n\n")
        before = (self.root / ".git/index").read_bytes()
        with self.assertRaisesRegex(ValueError, "non-EOF"):
            eof.normalize(self.root, apply=True)
        self.assertEqual((self.root / ".git/index").read_bytes(), before)
        self.assertEqual(path.read_bytes(), b"trailing space \n\n")

    def test_snapshot_batch_filters_immutable_bytes_at_the_original_path(self):
        attrs = b"*.c text eol=lf\n*.py -text\n"
        self.stage(".gitattributes", attrs)
        snapshot = self.root / "snapshot"
        (snapshot / "src").mkdir(parents=True)
        (snapshot / ".gitattributes").write_bytes(attrs)
        files = {"src/测试 name.c": b"int frozen;\r\n", "src/raw.py": b"pass\r\n"}
        for name, data in files.items():
            (snapshot / name).write_bytes(data)
            live = self.stage(name, b"worker edit\n")
            live.write_bytes(b"new worker edit\n")
        index = (self.root / ".git/index").read_bytes()
        with patch.object(snapshot_stage, "git", wraps=snapshot_stage.git) as git:
            blobs = snapshot_stage.filtered_blobs(self.root, snapshot, files)
            self.assertTrue(any("--stdin-paths" in call.args[1] for call in git.call_args_list))
        self.assertEqual([self.git("cat-file", "blob", blob) for blob in blobs],
                         [b"int frozen;\n", b"pass\r\n"])
        self.assertEqual((self.root / ".git/index").read_bytes(), index)
        self.assertEqual((self.root / "src/测试 name.c").read_bytes(), b"new worker edit\n")
        self.assertEqual((snapshot / "src/测试 name.c").read_bytes(), b"int frozen;\r\n")

        # A snapshot with stale attributes still uses the live repository rule.
        (snapshot / ".gitattributes").write_bytes(b"*.c -text\n*.py -text\n")
        with patch.object(snapshot_stage, "git", wraps=snapshot_stage.git) as git:
            self.assertEqual(snapshot_stage.filtered_blobs(self.root, snapshot, files), blobs)
            self.assertFalse(any("--stdin-paths" in call.args[1] for call in git.call_args_list))

    def test_windows_sharing_retry_preserves_permanent_errors(self):
        sharing = PermissionError("temporary sharing lock")
        sharing.winerror = 32
        operation = Mock(side_effect=[sharing, "published"])
        with patch("workspace_paths.sleep") as sleep:
            self.assertEqual(retry_windows_file_operation(operation), "published")
            sleep.assert_called_once_with(0.05)
        for error, attempts in ((FileExistsError("target exists"), 1), (sharing, 5)):
            with self.subTest(error=error):
                operation = Mock(side_effect=error)
                with patch("workspace_paths.sleep"), self.assertRaises(type(error)):
                    retry_windows_file_operation(operation)
                self.assertEqual(operation.call_count, attempts)

    def test_snapshot_selects_reports_from_independent_builds(self):
        snapshot = self.root / "snapshot"
        source = snapshot / "src/model.c"
        source.parent.mkdir(parents=True)
        source.write_bytes(b"int model;\n")
        name = "src/model.c"
        sources = {name: hashlib.sha256(source.read_bytes()).hexdigest()}
        analysis = snapshot / "analysis"
        native = {"status": "passed", "source_sha256": sources}
        windows = {"status": "built", "target": "startup-qa", "source_sha256": sources}

        def write_report(path, report):
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(json.dumps(report), encoding="utf-8")

        def check(*options):
            args = ["stage", "--snapshot", str(snapshot), "--check-only", *options]
            with patch.object(snapshot_stage, "ROOT", self.root), patch.object(sys, "argv", args):
                snapshot_stage.main()

        write_report(analysis / "source-snapshot.json", {
            "source_project": str(self.root), "snapshot": str(snapshot), "source_sha256": sources,
        })
        native_scratch = self.root / "native-run"
        windows_scratch = self.root / "windows-run"
        local_native = native_build_report(native_scratch)
        local_windows = windows_build_report(windows_scratch, "startup-qa")
        latest_native = analysis / "native-verification.json"
        latest_windows = analysis / "windows-startup-qa-build.json"
        select_native = ("--native-build-scratch", str(native_scratch))
        select_windows = ("--windows-build-scratch", str(windows_scratch))
        target = ("--windows-target", "startup-qa")

        write_report(latest_native, native)
        write_report(latest_windows, windows)
        check(*target)
        with self.assertRaisesRegex(SystemExit, "Native verification report missing"):
            check(*target, *select_native)
        with self.assertRaisesRegex(SystemExit, "Windows build report missing"):
            check(*target, *select_windows)

        write_report(local_native, native)
        write_report(local_windows, windows)
        write_report(latest_native, {"status": "running"})
        write_report(latest_windows, {"status": "running"})
        check(*target, *select_native, *select_windows)
        write_report(local_windows, {**windows, "target": "native"})
        with self.assertRaisesRegex(SystemExit, "Requested Windows target"):
            check(*target, *select_native, *select_windows)
        write_report(local_windows, {**windows, "source_sha256": {name: "0" * 64}})
        with self.assertRaisesRegex(SystemExit, "Reports disagree"):
            check(*target, *select_native, *select_windows)
        write_report(local_native, {**native, "source_sha256": {name: "0" * 64}})
        with self.assertRaisesRegex(SystemExit, "Source changed"):
            check(*select_native, "--extra-authored", name)

    def test_unicode_spaces_and_executable_mode(self):
        name = "src/测试 名称.py"
        self.stage(name, b"print(1)\n\n")
        self.git("update-index", "--chmod=+x", "--", name)
        eof.normalize(self.root, apply=True)
        self.assertTrue(self.git("ls-files", "--stage", "--", name).startswith(b"100755 "))
        self.assertEqual(self.git("show", ":" + name), b"print(1)\n")

    def test_existing_report_is_not_overwritten(self):
        self.stage("src/demo.c", b"x\n\n")
        report = self.root / "existing.json"
        report.write_text("preserve", encoding="utf-8")
        before = (self.root / ".git/index").read_bytes()
        result = subprocess.run([sys.executable, "-B", str(PROJECT / "tools/normalize-staged-eof.py"),
            "--repository", str(self.root), "--apply", "--report", str(report)], capture_output=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertEqual(report.read_text(), "preserve")
        self.assertEqual((self.root / ".git/index").read_bytes(), before)

    def test_concurrent_index_and_foreign_lock_are_preserved(self):
        self.stage("src/demo.c", b"x\n\n")
        index = self.root / ".git/index"
        before = index.read_bytes()
        self.stage("src/new.c", b"new staging\n")
        current = index.read_bytes()
        with self.assertRaisesRegex(RuntimeError, "Index changed"):
            eof.replace_index(index, before, b"must not replace")
        self.assertEqual(index.read_bytes(), current)
        lock = self.root / ".git/index.lock"
        self.assertFalse(lock.exists())
        lock.write_bytes(b"another process owns this")
        with self.assertRaises(FileExistsError):
            eof.replace_index(index, current, b"must not replace")
        self.assertEqual(lock.read_bytes(), b"another process owns this")
        self.assertEqual(index.read_bytes(), current)

    def test_contract_ignores_comments_and_strings(self):
        source = '/* C(argc==3) */ int main(int argc,char**argv){puts("C(argc==9)");C(argc==2&&argv);}'
        self.assertEqual(literal_argc(source), 2)
        self.assertIsNone(literal_argc("int main(void){return 0;}"))
        self.assertIsNone(literal_argc("int main(int argc,char**argv){C(argc==2);C(argc==3);}"))
        self.assertIsNone(literal_argc("int main(int argc,char**argv){C(argc==2||argc==3);}"))
        self.assertIsNone(literal_argc("int main(int argc,char**argv){if(argc==2)C(argc==2);}"))

    def test_contract_catches_wrong_file_count(self):
        source = self.root / "test.c"
        source.write_text("int main(int argc,char**argv){C(argc==2);}")
        with self.assertRaisesRegex(TestContractError, "mode both supplies argc=3"):
            check_contracts(self.root, [("door", "test.c", "both")])
        result = check_contracts(self.root, [("door", "test.c", "iso")])
        self.assertEqual(result["known"], 1)

    def test_manifest_is_read_as_data(self):
        manifest = self.root / "build.py"
        manifest.write_text("raise RuntimeError('must never execute')\nextra_tests=[('a','test.c','iso')]\n")
        self.assertEqual(manifest_cases(manifest), [("a", "test.c", "iso")])

    def test_media_modes_and_unknown_mode(self):
        (self.root / "test.c").write_text("int main(int argc,char**argv){C(argc==3);}")
        result = check_contracts(self.root, [("movie", "test.c", "movie"), ("adx", "test.c", "adx-reference")])
        self.assertEqual(result["known"], 2)
        with self.assertRaisesRegex(TestContractError, "Unknown test argument mode"):
            check_contracts(self.root, [("bad", "test.c", "unexpected")])


if __name__ == "__main__":
    unittest.main()
