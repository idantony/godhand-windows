"""Real tiny native builds exercise terminal failure receipts, without EXE reuse."""
import contextlib
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2] / 'tools'
sys.path.insert(0, str(TOOLS))
spec = importlib.util.spec_from_file_location('failure_build', TOOLS / 'build-native.py')
build = importlib.util.module_from_spec(spec)
spec.loader.exec_module(build)
from native_build_evidence import NativeBuildEvidence


class NativeFailureEvidence(unittest.TestCase):
    def setUp(self):
        self.compiler = Path('E:/godhand_windows/.tools/zig-x86_64-windows-0.17.1/zig.exe')
        if sys.platform != 'win32' or not self.compiler.is_file():
            self.skipTest('requires the installed native Windows C compiler')
        hot = Path('E:/godhand_windows/.work/verification/native-failure-evidence-tests')
        hot.mkdir(parents=True, exist_ok=True)
        self.temp = tempfile.TemporaryDirectory(dir=hot)
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.shared = self.root / 'shared'

    def case(self, name):
        project = self.root / name
        (project / 'src/core').mkdir(parents=True)
        (project / 'tests/platform').mkdir(parents=True)
        (project / 'src/core/tiny.c').write_text('int tiny(void){return 1;}\n')
        (project / 'src/core/tiny.h').write_text('int tiny(void);\n')
        (project / 'tests/test_cpp_abi.cpp').write_text('int abi_check(){return 0;}\n')
        source = project / 'tests/platform/test_task_threads.c'
        source.write_text('#include <stdio.h>\nint main(void){puts("FIRST-' + name +
                          '");for(int i=0;i<12000;++i)putchar(120);return 1;}\n')
        return project, source

    def run_case(self, project, *, corrupt=False, change_source=False):
        archive = self.root / (project.name + '.json')
        original_inputs = build.project_inputs
        def inputs(root, modules, names):
            return original_inputs(root, modules, [n for n in names if (root / n).is_file()])
        original_record = NativeBuildEvidence.compiled_output
        def record(evidence, command, sources):
            result = original_record(evidence, command, sources)
            if result and corrupt:
                Path(result['path']).write_bytes(b'changed after successful compile')
            if result and change_source:
                (project / 'tests/platform/test_task_threads.c').write_text('changed source\n')
            return result
        args = ['build-native.py', '--focus', 'task-threads', '--jobs', '2',
                '--compiler', str(self.compiler), '--scratch', str(self.shared),
                '--compiler-cache', 'E:/godhand_windows/.work/cache/zig-global',
                '--object-cache', str(self.root / 'unused-cache'), '--no-object-cache',
                '--no-test-executable-reuse', '--archive-report', str(archive)]
        with patch.object(build, 'PROJECT', project), patch.object(build, 'NATIVE_MODULES', [('tiny', 'src/core/tiny.c')]), \
                patch.object(build, 'project_inputs', inputs), patch.object(build, 'check_contracts', return_value={}), \
                patch.object(NativeBuildEvidence, 'compiled_output', record), \
                patch.object(sys, 'argv', args), contextlib.redirect_stdout(io.StringIO()), \
                self.assertRaises(SystemExit) as stopped:
            build.main()
        self.assertEqual(stopped.exception.code, 1)
        return json.loads(archive.read_text())

    def test_two_source_cases_share_output_but_preserve_first_error_and_identity(self):
        a, source_a = self.case('A')
        first = self.run_case(a)
        failed = first['steps'][-1]
        preserved = Path(failed['failure_output']['path'])
        original = preserved.read_bytes()
        self.assertTrue(original.startswith(b'FIRST-A'))
        self.assertNotIn('FIRST-A', failed['output'])
        self.assertGreater(len(original), 8000)
        b, _ = self.case('B')
        second = self.run_case(b)
        self.assertIn('FIRST-B', Path(second['steps'][-1]['failure_output']['path']).read_text())
        self.assertEqual(preserved.read_bytes(), original)
        self.assertEqual(hashlib.sha256(original).hexdigest(), failed['failure_output']['sha256'])
        self.assertEqual(failed['cwd'], str(a.resolve()))
        self.assertEqual(first['project'], str(a.resolve()))
        self.assertEqual(failed['compiled_sources'][0]['path'], str(source_a.resolve()))
        self.assertEqual(failed['compiled_sources'][0]['sha256'], hashlib.sha256(source_a.read_bytes()).hexdigest())
        self.assertEqual(failed['compiled_executable']['sha256'], failed['execution_executable']['sha256'])
        self.assertTrue(first['artifacts'])
        self.assertEqual(first['initial_source_sha256'], first['failure_source_sha256'])
        self.assertFalse(first['failure_source_changed'])
        self.assertFalse(first['test_executable_reuse_policy']['enabled'])

    def test_changed_executable_is_rejected_before_execution(self):
        project, _ = self.case('tampered')
        report = self.run_case(project, corrupt=True)
        step = report['steps'][-1]
        self.assertFalse(step['process_executed'])
        self.assertIn('changed', step['identity_error'])
        self.assertNotEqual(step['compiled_executable']['sha256'], step['execution_executable']['sha256'])
        self.assertNotIn('FIRST-tampered', Path(step['failure_output']['path']).read_text())

    def test_failure_rechecks_changed_source(self):
        project, _ = self.case('mutated')
        report = self.run_case(project, change_source=True)
        self.assertTrue(report['failure_source_changed'])
        self.assertNotEqual(report['initial_source_sha256'], report['failure_source_sha256'])

    def test_compile_failure_also_has_source_and_private_output(self):
        project, source = self.case('compile-error')
        source.write_text('THIS_IS_THE_FIRST_COMPILER_ERROR\n')
        report = self.run_case(project)
        step = report['steps'][-1]
        self.assertEqual(step['name'], 'compile-task-threads-tests')
        self.assertIn('THIS_IS_THE_FIRST_COMPILER_ERROR', Path(step['failure_output']['path']).read_text())
        self.assertEqual(step['compiled_sources'][0]['path'], str(source.resolve()))
        self.assertEqual(report['initial_source_sha256'], report['failure_source_sha256'])
        self.assertIn('artifacts', report)

    def test_unattributed_old_test_executable_is_rejected(self):
        project, source = self.case('old-exe')
        target = self.shared / 'test_old.exe'
        target.parent.mkdir(parents=True)
        target.write_bytes(b'previous writer executable')
        evidence = NativeBuildEvidence(project, None, {},
                                       {'tests/platform/test_task_threads.c': hashlib.sha256(source.read_bytes()).hexdigest()},
                                       build.source_hashes)
        self.assertIn('No current-build', evidence.before('test-old', [target])['identity_error'])


if __name__ == '__main__':
    unittest.main()
