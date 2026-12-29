"""Large test TUs retain compiler-resolved dependencies and frozen identities."""
import hashlib
import importlib.util
from pathlib import Path
import sys
import subprocess
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
spec = importlib.util.spec_from_file_location('test_object_build', Path(__file__).resolve().parents[2] / 'tools/build-native.py')
build = importlib.util.module_from_spec(spec)
spec.loader.exec_module(build)
from compiled_objects import compilation_key
from test_contracts import manifest_cases


class TestObjectDependencies(unittest.TestCase):
    def setUp(self):
        self.scratch = build.work_root(build.PROJECT) / 'verification/native-test-object-unit'
        self.scratch.mkdir(parents=True, exist_ok=True)

    def test_wait_candidate_rejects_wrong_recipe_key_and_payload_without_publication(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            source = 'fixture.c'
            (root / source).write_text('int ok;')
            cache = build.ObjectCache(root / 'objects', 'compiler-id')
            candidate = build.FocusPrecompile()
            def compiler(command, **kwargs):
                path = Path(command[command.index('-MF') + 1] if '-M' in command else command[-1])
                self.assertEqual(path.parent.parent, root / 'cache/tmp')
                self.assertEqual(kwargs['env']['TEMP'], str(path.parent))
                if '-M' in command:
                    path.write_text('gh-test-output: fixture.c\n')
                else:
                    path.write_bytes(b'private object')
                return subprocess.CompletedProcess(command, 0, '')
            args = (['fixture'], root, root / 'zig', root / 'zig-global', cache.root)
            with patch.object(build, 'PROJECT', root), patch.dict(build.SPLIT_TEST_SOURCES, fixture=source), \
                    patch.object(build.ObjectCache, 'for_build', return_value=cache), \
                    patch.object(build.subprocess, 'run', side_effect=compiler) as run:
                candidate.prepare(*args)
                key = candidate.report['key']
                target = root / 'shared.o'
                target.write_bytes(b'previous object')
                command = [*candidate.report['command'][:-1], target]
                self.assertFalse(candidate.restore('different-toolchain-key', command))
                self.assertFalse(candidate.restore(key, [v for v in command if v != '-UNDEBUG']))
                candidate.payload = b'corrupt'
                self.assertFalse(candidate.restore(key, command))
                self.assertEqual(target.read_bytes(), b'previous object')
                self.assertFalse(cache.root.exists())
                cache.store(key, target)
                run.reset_mock()
                warm = build.FocusPrecompile()
                warm.prepare(*args)
                self.assertEqual(warm.report['status'], 'cache-present')
                self.assertEqual(run.call_count, 1)
                run.side_effect = subprocess.CalledProcessError(1, 'failed -M')
                failed = build.FocusPrecompile()
                failed.prepare(*args)
                self.assertEqual(failed.report['status'], 'fallback')
                self.assertFalse(failed.restore(key, command))
                self.assertEqual(list((root / 'cache/tmp').iterdir()), [])

    def test_split_tests_have_distinct_object_targets_and_current_archive(self):
        # All registered C fixtures have a separate target namespace. Keep
        # historical FocusPrecompile source registrations and link contracts.
        sources = {name: source for name, source, _ in manifest_cases(build.PROJECT / 'tools/build-native.py')}
        self.assertEqual(build.SPLIT_TEST_SOURCES['game-enemy-motion'], sources['game-enemy-motion'])
        targets = {str(Path('build') / (name + '.o')).casefold() for name, _ in build.NATIVE_MODULES}
        for name, source in build.SPLIT_TEST_SOURCES.items():
            with self.subTest(name=name):
                self.assertEqual(source, sources[name])
                target = str(build.test_object_target(Path('build'), 'compile-' + name + '-tests', source)).casefold()
                self.assertNotIn(target, targets)
                targets.add(target)
                archive = Path('current/native-modules.a')
                self.assertEqual(build.extra_test_link_inputs(name, source, [], archive)[-2:], [source, archive])

    def test_registered_c_sources_automatically_opt_in_but_not_qa_cpp_or_aliases(self):
        cases = {'ordinary': ('ordinary', 'tests/core/new_fixture.c', 'none'),
                 'cpp': ('cpp', 'tests/core/new_fixture.cpp', 'none'),
                 'outside': ('outside', 'src/core/new_fixture.c', 'none'),
                 'escape': ('escape', 'tests/core/../new_fixture.c', 'none'),
                 'native-test-assertions': ('native-test-assertions',
                                           build.STANDALONE_QA_SOURCES['native-test-assertions'], 'none')}
        self.assertNotIn('ordinary', build.SPLIT_TEST_SOURCES)
        self.assertEqual(build.extra_test_object_source('ordinary', cases['ordinary'][1], cases),
                         cases['ordinary'][1])
        for name in ['cpp', 'outside', 'escape', 'native-test-assertions']:
            with self.subTest(name=name):
                self.assertIsNone(build.extra_test_object_source(name, cases[name][1], cases))
        self.assertIsNone(build.extra_test_object_source('ordinary', 'tests/core/different.c', cases))
        self.assertIsNone(build.extra_test_object_source('unregistered', cases['ordinary'][1], cases))
        archive, transport = Path('current/native-modules.a'), Path('current/recording.o')
        self.assertEqual(build.extra_test_link_inputs('ordinary', cases['ordinary'][1], [transport], archive)[-3:],
                         [cases['ordinary'][1], transport, archive])

    def test_automatic_objects_cannot_collide_with_modules_duplicate_stems_or_shared_sources(self):
        output = Path('build')
        cases = [('compile-first-tests', 'tests/core/shared.c'),
                 ('compile-second-tests', 'tests/platform/shared.c'),
                 ('compile-alias-tests', 'tests/core/shared.c'),
                 ('compile-FIRST-tests', 'tests/core/shared.c')]
        targets = [build.test_object_target(output, label, source) for label, source in cases]
        self.assertEqual(len({str(path).casefold() for path in targets}), len(cases))
        for path, (label, source) in zip(targets, cases):
            self.assertEqual(path.parent, output)
            self.assertTrue(path.name.startswith('.test-object-'))
            self.assertEqual(path.suffix, '.o')
            self.assertEqual(path, build.test_object_target(output, label, source))
            self.assertNotEqual(path, output / 'shared.o')

    def test_dependency_and_compile_commands_are_never_link_or_exe_reuse_steps(self):
        compiler = Path('zig.exe')
        for flag in ['-M', '-MM', '-E', '-c', '-fsyntax-only']:
            with self.subTest(flag=flag):
                self.assertFalse(build.compiler_link_command([compiler, 'cc', flag, 'test.c'], compiler))
        self.assertTrue(build.compiler_link_command([compiler, 'cc', 'test.o', 'new.a', '-o', 'test.exe'], compiler))

    def test_compiler_graph_covers_nested_inc_and_flags_without_production_c(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            library = root.parent / 'compiler-lib'
            files = {'fixture.c': '#include "a.inc"', 'a.inc': '#include "b.inc"',
                     'b.inc': 'int value;', 'public.h': 'int api();', 'production.c': 'int api(){return 1;}'}
            for name, data in files.items():
                (root / name).write_text(data)
            hashes = {name: hashlib.sha256((root / name).read_bytes()).hexdigest() for name in files}
            depfile = root / 'fixture.d'
            depfile.write_text('gh-test-output: fixture.c a.inc b.inc public.h\n')
            graph, volatile = build.test_object_dependencies(root, library, 'fixture.c', depfile, hashes)
            self.assertEqual(volatile, set())
            def key(flags=('cc', '-O2', '-UNDEBUG')):
                return compilation_key('compiler', flags, 'fixture.c', hashes, graph, volatile)
            original = key()
            hashes['production.c'] = 'new production object must relink, not recompile this TU'
            self.assertEqual(key(), original)
            self.assertNotEqual(key(('cc', '-O0', '-UNDEBUG')), original)
            for name in ['a.inc', 'b.inc', 'public.h', 'fixture.c']:
                prior = hashes[name]
                hashes[name] = 'changed'
                self.assertNotEqual(key(), original)
                hashes[name] = prior

    def test_rejects_missing_truncated_changed_and_external_dependencies(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            (root / 'fixture.c').write_text('int main(){}')
            hashes = {'fixture.c': hashlib.sha256((root / 'fixture.c').read_bytes()).hexdigest()}
            depfile = root / 'fixture.d'
            for data in ['gh-test-output: fixture.c', 'gh-test-output: unknown.h\n',
                         'gh-test-output: ../external.h\n', 'gh-test-output: \n']:
                depfile.write_text(data)
                with self.subTest(data=data), self.assertRaises((ValueError, OSError)):
                    build.test_object_dependencies(root, root / 'lib', 'fixture.c', depfile, hashes)
            depfile.write_text('gh-test-output: fixture.c\n')
            (root / 'fixture.c').write_text('changed after freezing')
            with self.assertRaisesRegex(ValueError, 'snapshot'):
                build.test_object_dependencies(root, root / 'lib', 'fixture.c', depfile, hashes)

    def test_time_macro_in_inc_disables_cache(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            files = {'fixture.c': 'int main(){}', 'a.inc': '__TIMESTAMP__'}
            for name, data in files.items():
                (root / name).write_text(data)
            hashes = {name: hashlib.sha256((root / name).read_bytes()).hexdigest() for name in files}
            depfile = root / 'fixture.d'
            depfile.write_text('gh-test-output: fixture.c a.inc\n')
            graph, volatile = build.test_object_dependencies(root, root / 'lib', 'fixture.c', depfile, hashes)
            self.assertIsNone(compilation_key('compiler', ['cc'], 'fixture.c', hashes, graph, volatile))

    def test_real_compiler_resolves_macro_nested_and_new_shadow_header(self):
        compiler = build.PROJECT / '.tools/zig-x86_64-windows-0.17.1/zig.exe'
        if not compiler.is_file():
            self.skipTest('installed Zig required')
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            (root / 'fallback').mkdir()
            files = {'fixture.c': '#include PICK\n', 'selected.inc': '#include "nested.h"\n',
                     'fallback/nested.h': 'int value;\n'}
            for name, data in files.items():
                (root / name).write_text(data)
            depfile = root / 'fixture.d'
            def graph():
                command = [str(compiler), 'cc', '-std=c11', '-UNDEBUG', '-DPICK="selected.inc"',
                           '-Ifallback', '-M', '-MT', 'gh-test-output', '-MF', str(depfile), 'fixture.c']
                subprocess.run(command, cwd=root, check=True, capture_output=True)
                hashes = {name: hashlib.sha256((root / name).read_bytes()).hexdigest() for name in files}
                return build.test_object_dependencies(root, compiler.parent / 'lib', 'fixture.c', depfile, hashes)[0]
            self.assertIn('fallback/nested.h', graph()['fixture.c'])
            files['nested.h'] = 'int shadow;\n'
            (root / 'nested.h').write_text(files['nested.h'])
            fresh = graph()['fixture.c']
            self.assertIn('nested.h', fresh)
            self.assertNotIn('fallback/nested.h', fresh)


if __name__ == '__main__':
    unittest.main()
