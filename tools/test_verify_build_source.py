"""Small identity cohorts; no compilers or game binaries are executed."""
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

spec = importlib.util.spec_from_file_location('verify_build_source',
                                             Path(__file__).with_name('verify-build-source.py'))
tool = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tool)


class VerifyBuildSourceTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name).resolve()
        self.snapshot = self.root / 'source'
        self.source = self.snapshot / 'src/a.c'
        self.source.parent.mkdir(parents=True)
        self.source.write_text('int main(void) { return 0; }\n')
        self.hashes = {'src/a.c': tool.digest(self.source)}
        self.write(self.snapshot / 'analysis/source-snapshot.json', dict(
            snapshot=str(self.snapshot), status='copied-exact-bytes; not-yet-built-or-tested',
            source_sha256=self.hashes))
        self.exe = self.root / 'probe.exe'
        self.exe.write_bytes(b'fixture identity only, never executed')
        self.sha = tool.digest(self.exe)
        source = dict(path=str(self.source), sha256=self.hashes['src/a.c'], size=self.source.stat().st_size)
        actual = dict(path=str(self.exe), sha256=self.sha, size=self.exe.stat().st_size)
        self.native = dict(status='focused-passed', project=str(self.snapshot),
            subprocess_cwd=str(self.snapshot), initial_source_sha256=self.hashes,
            source_sha256=self.hashes, steps=[dict(name='test-fixture', returncode=0,
                process_executed=True, command=[str(self.exe)], cwd=str(self.snapshot),
                compiled_sources=[source], execution_executable=actual,
                compiled_executable=dict(**actual, sources=[source]))])
        self.native_path = self.root / 'native.json'
        self.report = dict(status='built', target='startup-cpu-qa', source_sha256=self.hashes,
            executable_sha256=self.sha, archived_executable=str(self.exe),
            steps=[dict(name='compile', returncode=0, command=['cc', 'src/a.c', '-o', str(self.exe)])])
        self.report_path = self.root / 'build-report.json'
        self.receipt_path = self.root / 'receipt.json'
        self.launch_path = self.root / 'launch.json'
        self.modern = dict(argv=[str(self.exe)], exe_sha256=self.sha)
        self.flush()

    def write(self, path, value):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(json.dumps(value))

    def flush(self):
        self.write(self.native_path, self.native)
        self.write(self.report_path, self.report)
        self.write(self.receipt_path, dict(target='startup-cpu-qa', returncode=0,
            report_fresh=True, report_sha256=tool.digest(self.report_path),
            executable_sha256=self.sha, archived_executable=str(self.exe)))
        self.write(self.launch_path, self.modern)

    def verify(self):
        return tool.verify(self.snapshot, [self.native_path], [self.receipt_path], [self.launch_path])

    def test_current_and_legacy_launch_and_full_status(self):
        self.assertEqual(self.verify()['native'][0]['executed_tests'], 1)
        self.native['status'] = 'passed'
        self.modern = dict(command=[str(self.exe)], input_sha256={str(self.exe): self.sha})
        self.flush()
        self.assertEqual(self.verify()['launches'][0]['schema'], 'legacy-command')

    def test_bad_source_hash_and_unsafe_manifest(self):
        self.source.write_text('changed')
        with self.assertRaisesRegex(ValueError, 'hash differs'):
            self.verify()
        self.write(self.snapshot / 'analysis/source-snapshot.json', dict(snapshot=str(self.snapshot),
            status='copied-exact-bytes; not-yet-built-or-tested', source_sha256={'../escape.c': self.sha}))
        with self.assertRaisesRegex(ValueError, 'unsafe source'):
            self.verify()

    def test_wrong_report_source_and_initial_source(self):
        self.native['source_sha256'] = {'src/a.c': '0' * 64}
        self.flush()
        with self.assertRaisesRegex(ValueError, 'source differs'):
            self.verify()
        self.native['source_sha256'] = self.hashes
        self.native.pop('initial_source_sha256')
        self.flush()
        with self.assertRaisesRegex(ValueError, 'initial/final'):
            self.verify()

    def test_unexecuted_fixture_and_changed_execution(self):
        self.native['steps'][0]['process_executed'] = False
        self.flush()
        with self.assertRaisesRegex(ValueError, 'not executed'):
            self.verify()
        self.native['steps'][0]['process_executed'] = True
        self.native['steps'][0]['execution_executable'] = dict(path=str(self.exe), size=1, sha256='0' * 64)
        self.flush()
        with self.assertRaisesRegex(ValueError, 'execution/build'):
            self.verify()

    def test_stale_report_exe_and_unbound_legacy_launch(self):
        self.report_path.write_text('{}')
        with self.assertRaisesRegex(ValueError, 'hash differs'):
            self.verify()
        self.flush()
        self.exe.write_bytes(b'changed executable')
        with self.assertRaisesRegex(ValueError, 'hash differs'):
            self.verify()
        self.exe.write_bytes(b'fixture identity only, never executed')
        other = self.root / 'other.exe'
        other.write_bytes(self.exe.read_bytes())
        self.write(self.launch_path, dict(command=[str(other)], input_sha256={str(other): self.sha}))
        with self.assertRaisesRegex(ValueError, 'bind a supplied'):
            self.verify()

    def test_missing_compiled_input_and_wrong_cpu_receipt(self):
        self.report['steps'][0]['command'][1] = 'src/missing.c'
        self.flush()
        with self.assertRaisesRegex(ValueError, 'absent from source map'):
            self.verify()
        self.report['steps'][0]['command'][1] = 'src/a.c'
        self.modern['cpu_build_receipt_sha256'] = '0' * 64
        self.flush()
        with self.assertRaisesRegex(ValueError, 'CPU receipt differs'):
            self.verify()


if __name__ == '__main__':
    unittest.main()
