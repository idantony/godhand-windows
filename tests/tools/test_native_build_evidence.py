"""Real tiny native builds exercise terminal failure receipts and object reuse."""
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
from native_build_evidence import NativeBuildEvidence, verified_test_output
verify_spec = importlib.util.spec_from_file_location('output_verify_build_source', TOOLS / 'verify-build-source.py')
verify = importlib.util.module_from_spec(verify_spec)
verify_spec.loader.exec_module(verify)


class CurrentBuildIdentity(unittest.TestCase):
    def test_active_revision_and_shared_binary_are_independent_of_archive(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp).resolve()
            freeze = {'source_project': str(root),
                      'clean_git_head': {'verified': True, 'head': 'revision', 'tree': 'tree'}}
            binary, archive = root / 'shared.exe', root / 'pinned.exe'
            for path in (binary, archive):
                path.write_bytes(b'expected')
            report, receipt = root / 'build-report.json', root / 'receipt.json'
            report.write_text(json.dumps(dict(executable=str(binary))))
            receipt.write_text(json.dumps(dict(executable=str(binary), report_sha256=verify.digest(report))))
            builds = [dict(path=str(receipt), sha256=verify.digest(receipt), target='native',
                           executable=str(archive), executable_sha256=verify.digest(archive))]
            clean = (str(root) + '\nrevision\ntree\n').encode()
            def check(*git):
                with patch.object(verify.subprocess, 'check_output', side_effect=git):
                    return verify.check_current(root, freeze, builds)
            self.assertEqual(check(clean, b'', clean, b'')['windows'][0]['executable'], str(binary))
            with self.assertRaisesRegex(ValueError, 'revision differs'):
                check(clean.replace(b'\nrevision\n', b'\nother\n'))
            with self.assertRaisesRegex(ValueError, 'uncommitted'):
                check(clean, b'', clean, b' M work.c')
            with self.assertRaisesRegex(ValueError, 'frozen Git worktree'):
                verify.check_current(root.parent, freeze, builds)
            binary.write_bytes(b'next build')
            with self.assertRaisesRegex(ValueError, 'hash differs'):
                check(clean, b'')
            self.assertEqual(verify.digest(archive), builds[0]['executable_sha256'])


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

    def run_case(self, project, *, corrupt=False, change_source=False, success=False,
                 cache=False, suffix='', corrupt_module=False, precompile=False, keep_going=False):
        archive = self.root / (project.name + suffix + '.json')
        original_inputs = build.project_inputs
        def inputs(root, modules, names):
            return original_inputs(root, modules, [n for n in names if (root / n).is_file()])
        original_record = NativeBuildEvidence.compiled_output
        def record(evidence, command, sources):
            result = original_record(evidence, command, sources)
            if result and corrupt:
                Path(result['path']).write_bytes(b'changed after successful compile')
            if result and corrupt_module:
                (self.shared / 'build/native/tiny.o').write_bytes(b'changed after link')
            if result and change_source:
                (project / 'tests/platform/test_task_threads.c').write_text('changed source\n')
            return result
        args = ['build-native.py', '--focus', 'task-threads', '--jobs', '2',
                '--compiler', str(self.compiler), '--scratch', str(self.shared),
                '--compiler-cache', 'E:/godhand_windows/.work/cache/zig-global',
                '--object-cache', str(self.root / 'objects'),
                '--reuse-test-executables' if cache else '--no-test-executable-reuse',
                '--archive-report', str(archive)]
        if keep_going:
            args.append('--keep-going')
        if not cache:
            args.append('--no-object-cache')
        if precompile:
            args.append('--precompile-focus-on-wait')
        with patch.object(build, 'PROJECT', project), patch.object(build, 'NATIVE_MODULES', [('tiny', 'src/core/tiny.c')]), \
                patch.object(build, 'project_inputs', inputs), patch.object(build, 'check_contracts', return_value={}), \
                patch.object(NativeBuildEvidence, 'compiled_output', record), \
                patch.object(sys, 'argv', args), contextlib.redirect_stdout(io.StringIO()):
            if success:
                build.main()
            else:
                with self.assertRaises(SystemExit) as stopped:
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

    def test_success_bytes_survive_shared_writer_and_reject_normalization_or_truncation(self):
        def successful(name):
            project, source = self.case(name)
            source.write_text(source.read_text().replace('return 1;', 'return 0;').replace(
                'for(int i=0;', 'fflush(stdout);fputs("STDERR-' + name + r'\n",stderr);for(int i=0;'))
            return project
        first = self.run_case(successful('success-A'), success=True)
        step = next(s for s in first['steps'] if s['name'] == 'test-task-threads')
        raw = verified_test_output(step, first['initial_source_sha256'])
        self.assertIn(b'FIRST-success-A\r\n', raw)
        self.assertIn(b'STDERR-success-A\r\n', raw)
        self.assertGreater(len(raw), 8000)
        self.assertNotIn('FIRST-success-A', step['output'])
        first_archive = self.root / 'success-A.json'
        project = Path(first['project'])
        verify.native(first_archive, project, first['source_sha256'])
        historical = json.loads(json.dumps(first))
        for row in historical['steps']:
            row.pop('test_output', None)
        legacy = self.root / 'legacy.json'
        legacy.write_text(json.dumps(historical))
        verify.native(legacy, project, first['source_sha256'])
        self.run_case(successful('success-B'), success=True)
        self.assertIn('FIRST-success-B', Path(step['log']).read_text())
        self.assertEqual(verified_test_output(step, first['initial_source_sha256']), raw)
        private = Path(step['test_output']['path'])
        for modified in (raw.replace(b'\r\n', b'\n'), raw[:100] + raw[-8000:]):
            private.write_bytes(modified)
            with self.assertRaisesRegex(ValueError, 'size/SHA'):
                verified_test_output(step, first['initial_source_sha256'])
            with self.assertRaises(ValueError):
                verify.native(first_archive, project, first['source_sha256'])
        private.write_bytes(raw)
        changed = json.loads(json.dumps(step))
        changed['test_output']['path'] = step['log']
        with self.assertRaisesRegex(ValueError, 'binding'):
            verified_test_output(changed, first['initial_source_sha256'])
        with self.assertRaisesRegex(ValueError, 'shared logs'):
            verified_test_output(dict(step, test_output=None), first['initial_source_sha256'])
        changed = json.loads(json.dumps(step))
        changed['compiled_sources'][0]['sha256'] = '0' * 64
        with self.assertRaises(ValueError):
            verified_test_output(changed, first['initial_source_sha256'])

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

    def test_focused_failure_keeps_only_verified_modules_for_edited_fixture(self):
        project, source = self.case('retry')
        fixture = source.with_suffix('.inc')
        fixture.write_text(source.read_text())
        source.write_text('#include "test_task_threads.inc"\n')
        (project / 'src/core/tiny.c').write_text('#include "tiny.h"\nint tiny(void){return 1;}\n')
        # Reproduce the extra warning flag on the large damage and movement
        # modules. A failed test may reuse those objects after a fixture edit.
        flags = build.module_warnings('game_enemy_damage')
        self.assertIn('-Wshadow', flags)
        with patch.object(build, 'module_warnings', return_value=flags), \
                patch.dict(build.SPLIT_TEST_SOURCES, {'task-threads': 'tests/platform/test_task_threads.c'}):
            failed = self.run_case(project, cache=True)
            self.assertIn('-Wshadow', next(s['command'] for s in failed['steps'] if s['name']=='compile-tiny'))
            self.assertEqual(failed['status'], 'failed')
            self.assertEqual(failed['failed_test_module_cache']['store_attempts'], 1)
            self.assertEqual(len(list((self.root / 'objects').glob('*/*'))), 1)
            step = failed['steps'][-1]
            self.assertEqual(step['returncode'], 1)
            self.assertIn(b'FIRST-retry', verified_test_output(step, failed['initial_source_sha256']))
            self.assertFalse((self.shared / 'build/native/.test-executables/test_task_threads.exe.json').exists())
            fixture.write_text(fixture.read_text().replace('return 1;', 'return 0;'))
            fixed = self.run_case(project, cache=True, suffix='-fixed', success=True)
            by_name = {s['name']: s for s in fixed['steps']}
            self.assertIn('object_cache', by_name['compile-tiny'])
            self.assertEqual(fixed['object_cache']['hits'], 1)
            self.assertEqual(fixed['object_cache']['compiled'], 1)
            self.assertTrue(by_name['compile-task-threads-tests']['process_executed'])
            self.assertTrue(by_name['compile-task-threads-tests-object']['process_executed'])
            self.assertTrue(by_name['test-task-threads']['process_executed'])
            self.assertEqual(fixed['status'], 'focused-passed')
            (project / 'src/core/tiny.h').write_text('int tiny(void); /* new */\n')
            changed = self.run_case(project, cache=True, suffix='-header', success=True)
            self.assertTrue(next(s for s in changed['steps'] if s['name'] == 'compile-tiny')['process_executed'])

    def test_contended_split_focus_revalidates_before_link_and_runs(self):
        project, source = self.case('precompile')
        fixture = source.with_suffix('.inc')
        fixture.write_text('int main(void){return 0;}\n')
        source.write_text('#include "test_task_threads.inc"\n')
        prepare = build.FocusPrecompile.prepare
        target = build.test_object_target(self.shared / 'build/native', 'compile-task-threads-tests',
                                          'tests/platform/test_task_threads.c')
        def while_locked(candidate, *args):
            prepare(candidate, *args)
            self.assertEqual(candidate.report['status'], 'unused')
            self.assertFalse(Path(candidate.report['command'][-1]).parent.exists())
            self.assertFalse(build.ObjectCache(self.root / 'objects').entry(candidate.report['key']).exists())
            self.assertEqual(target.read_bytes() if target.exists() else None, prior)
            if changed:
                fixture.write_text('int main(void){return 0;} /* edited before lock */\n')
            writer.__exit__(None, None, None)
        with patch.dict(build.SPLIT_TEST_SOURCES, {'task-threads': 'tests/platform/test_task_threads.c'}), \
                patch.object(build.FocusPrecompile, 'prepare', while_locked):
            for changed in (False, True):
                if changed:
                    # A distinct edit also defeats the earlier object and exe caches.
                    fixture.write_text('int main(void){return 1;}\n')
                prior = target.read_bytes() if target.exists() else None
                with build.BuildDirectoryLock(self.shared / 'locks/native-tests') as writer:
                    report = self.run_case(project, cache=True, precompile=True, success=True, suffix=str(changed))
                by_name = {s['name']: s for s in report['steps']}
                info = report['focus_precompile']
                obj = by_name['compile-task-threads-tests-object']
                self.assertEqual(info['used'], not changed)
                self.assertEqual(info['status'], 'mismatch' if changed else 'used')
                self.assertEqual(obj['process_executed'], changed)
                self.assertTrue(by_name['compile-task-threads-tests-dependencies']['process_executed'])
                self.assertTrue(by_name['compile-task-threads-tests']['process_executed'])
                self.assertTrue(by_name['test-task-threads']['process_executed'])
                self.assertEqual(report['initial_source_sha256'], report['source_sha256'])
                if not changed:
                    self.assertEqual(obj['precompiled_object'], info['key'])
                    self.assertEqual(hashlib.sha256(Path(obj['command'][-1]).read_bytes()).hexdigest(), info['sha256'])

    def test_focused_fixture_compile_retry_reuses_only_completed_modules(self):
        project, source = self.case('bad-fixture')
        source.write_text('COMPILE_ERROR\n')
        failed = self.run_case(project, cache=True, keep_going=True)
        self.assertEqual(failed['status'], 'failed')
        self.assertFalse(failed['failure_source_changed'])
        self.assertEqual(failed['failed_test_module_cache']['store_attempts'], 1)
        self.assertFalse(any(s['name'].startswith('test-') for s in failed['steps']))
        source.write_text('int main(void){return 0;}\n')
        fixed = self.run_case(project, cache=True, keep_going=True, suffix='-retry', success=True)
        steps = {s['name']: s for s in fixed['steps']}
        self.assertIn('object_cache', steps['compile-tiny'])
        self.assertTrue(steps['compile-task-threads-tests']['process_executed'])
        self.assertTrue(steps['test-task-threads']['process_executed'])

    def test_no_module_publication_for_unverified_or_incomplete_failure(self):
        for name, options in [('source', {'change_source': True}), ('object', {'corrupt_module': True}),
                              ('exe', {'corrupt': True}), ('compiler', {})]:
            with self.subTest(name=name):
                project, source = self.case(name)
                if name == 'compiler':
                    (project / 'src/core/tiny.c').write_text('COMPILE_ERROR\n')
                report = self.run_case(project, cache=True, **options)
                self.assertEqual(report['status'], 'failed')
                self.assertNotIn('failed_test_module_cache', report)
                self.assertFalse(list((self.root / 'objects').glob('*/*')))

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
