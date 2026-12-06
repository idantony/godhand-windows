import base64
import json
from pathlib import Path
import sys
import subprocess
import tempfile
import textwrap
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from compiled_objects import ObjectCache
from compiler_response import write_response_file
from windows_link_inputs import BuildDirectoryLock, capture_link_inputs, restore_link_inputs, archive_link_response, verify_link_inputs


class LinkInputTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.obj = self.root / 'shared space' / 'same.o'
        self.obj.parent.mkdir()
        self.obj.write_bytes(b'original mother A')
        self.cache = ObjectCache(self.root / 'cache')
        self.key = 'a' * 64
        # This is a compile cache MISS published after compilation, not a hit.
        self.cache.store(self.key, self.obj)
        self.args = ['-O2', str(self.obj), '-o', str(self.root / 'shared.exe')]
        self.response = write_response_file(self.root / 'link.rsp', self.args)
        self.report = {'link_inputs': capture_link_inputs(self.response, self.args,
                       {str(self.obj): self.key}, self.cache.root)}

    def test_overwritten_shared_object_restores_original(self):
        self.obj.write_bytes(b'different mother B')
        result = restore_link_inputs(self.report, self.root / 'private')
        self.assertEqual((self.root / 'private/0000-same.o').read_bytes(), b'original mother A')
        self.assertEqual(self.obj.read_bytes(), b'different mother B')
        self.assertEqual(Path(result['output']).parent, self.root / 'private')
        self.assertEqual((self.root / 'private/link.rsp').read_bytes(),
                         base64.b64decode(self.report['link_inputs']['response_base64']))

    def test_wrong_valid_cache_payload_rejected(self):
        self.obj.write_bytes(b'different mother B')
        self.cache.store(self.key, self.obj)
        with self.assertRaisesRegex(ValueError, 'digest mismatch'):
            restore_link_inputs(self.report, self.root / 'private')
        self.assertFalse((self.root / 'private').exists())

    def test_missing_cache_and_changed_shared_rejected(self):
        self.obj.write_bytes(b'new')
        self.cache.entry(self.key).unlink()
        with self.assertRaisesRegex(ValueError, 'rebuild required'):
            restore_link_inputs(self.report, self.root / 'private')

    def test_no_cache_matching_shared_supported(self):
        self.report['link_inputs']['inputs'][0]['object_cache_key'] = None
        restore_link_inputs(self.report, self.root / 'private')
        self.assertEqual((self.root / 'private/0000-same.o').read_bytes(), self.obj.read_bytes())

    def test_no_cache_changed_shared_rejected(self):
        self.report['link_inputs']['inputs'][0]['object_cache_key'] = None
        self.obj.write_bytes(b'new')
        with self.assertRaises(ValueError):
            restore_link_inputs(self.report, self.root / 'private')

    def test_legacy_explicit_downgrade(self):
        self.assertEqual(archive_link_response({}, self.root)['status'], 'legacy-rebuild-required')
        with self.assertRaisesRegex(ValueError, 'Legacy'):
            restore_link_inputs({}, self.root / 'private')

    def test_existing_destination_preserved(self):
        dest = self.root / 'private'
        dest.mkdir()
        (dest / 'old').write_bytes(b'keep')
        with self.assertRaises(ValueError):
            restore_link_inputs(self.report, dest)
        self.assertEqual((dest / 'old').read_bytes(), b'keep')

    def test_response_corruption_rejected(self):
        self.report['link_inputs']['response_sha256'] = '0' * 64
        with self.assertRaisesRegex(ValueError, 'response digest'):
            restore_link_inputs(self.report, self.root / 'private')

    def test_second_process_cannot_write_owned_target(self):
        with BuildDirectoryLock(self.root / 'target'):
            code = ('from windows_link_inputs import BuildDirectoryLock; '
                    'from pathlib import Path; '
                    'BuildDirectoryLock(Path(' + repr(str(self.root / 'target')) + ')).__enter__()')
            child = subprocess.run([sys.executable, '-B', '-c', code],
                                   cwd=Path(__file__).resolve().parents[2] / 'tools',
                                   capture_output=True)
            self.assertNotEqual(child.returncode, 0)
            self.assertIn(b'already owned', child.stderr)
        with BuildDirectoryLock(self.root / 'target'):
            pass

    def test_windows_builder_waits_before_entering_owned_target(self):
        project = Path(__file__).resolve().parents[2]
        scratch = self.root / 'windows build'
        sdk = self.root / 'sdk'
        sdk.mkdir()
        marker = self.root / 'entered-build.txt'
        code = textwrap.dedent(f'''\
            import importlib.util
            from pathlib import Path
            import sys

            spec = importlib.util.spec_from_file_location(
                'waiting_windows_builder', {str(project / 'tools/build-windows.py')!r})
            build = importlib.util.module_from_spec(spec)
            spec.loader.exec_module(build)

            def entered_target(*args):
                Path({str(marker)!r}).write_text('entered after release')
                return 0

            build.build_target = entered_target
            sys.argv = ['build-windows.py', '--target', 'startup-cpu-qa',
                        '--scratch', {str(scratch)!r}, '--sdk-lib', {str(sdk)!r},
                        '--compiler', sys.executable,
                        '--compiler-cache', {str(self.root / 'compiler-cache')!r},
                        '--object-cache', {str(self.root / 'objects')!r}]
            raise SystemExit(build.main())
        ''')
        child = None
        try:
            with BuildDirectoryLock(scratch / 'build/windows-startup-cpu-qa'):
                child = subprocess.Popen([sys.executable, '-B', '-c', code],
                                         cwd=project / 'tools', stdout=subprocess.PIPE,
                                         stderr=subprocess.PIPE)
                self.assertIn(b'Waiting for shared build directory', child.stdout.readline())
                self.assertIsNone(child.poll())
                self.assertFalse(marker.exists())
            output, errors = child.communicate(timeout=10)
            self.assertEqual(child.returncode, 0, errors.decode(errors='replace'))
            self.assertEqual(marker.read_text(), 'entered after release')
            self.assertEqual(output, b'')
        finally:
            if child is not None:
                if child.poll() is None:
                    child.kill()
                child.communicate(timeout=10)

    def test_lock_releases_after_failure_without_removing_others(self):
        with self.assertRaises(RuntimeError):
            with BuildDirectoryLock(self.root / 'target'):
                raise RuntimeError('failed compile')
        with BuildDirectoryLock(self.root / 'target'):
            with self.assertRaises(SystemExit):
                with BuildDirectoryLock(self.root / 'target'):
                    pass
            self.assertTrue((self.root / 'target/.windows-build.lock').exists())

    def test_killed_writer_lock_is_automatically_released(self):
        code = ('from windows_link_inputs import BuildDirectoryLock; '
                'from pathlib import Path; import time; '
                'lock=BuildDirectoryLock(Path(' + repr(str(self.root / 'target')) + ')); '
                'lock.__enter__(); print("owned", flush=True); time.sleep(30)')
        child = subprocess.Popen([sys.executable, '-B', '-c', code],
                                 cwd=Path(__file__).resolve().parents[2] / 'tools',
                                 stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        try:
            self.assertEqual(child.stdout.readline().strip(), b'owned')
            with self.assertRaises(SystemExit):
                with BuildDirectoryLock(self.root / 'target'):
                    pass
        finally:
            child.terminate()
            child.communicate(timeout=5)
        with BuildDirectoryLock(self.root / 'target'):
            pass

    def test_second_native_build_waits_for_owner_before_using_same_directory(self):
        directory = self.root / 'locks/native-tests'
        code = ("from windows_link_inputs import BuildDirectoryLock\n"
                f"with BuildDirectoryLock({str(directory)!r}, wait=True):\n"
                " print('acquired', flush=True)\n")
        with BuildDirectoryLock(directory):
            child = subprocess.Popen([sys._base_executable, '-B', '-c', code],
                                     cwd=Path(__file__).resolve().parents[2] / 'tools',
                                     stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            try:
                self.assertIn(b'Waiting for shared build directory', child.stdout.readline())
                self.assertIsNone(child.poll())
            except BaseException:
                child.terminate()
                child.communicate()
                raise
        out, err = child.communicate(timeout=60)
        self.assertEqual(child.returncode, 0, err)
        self.assertEqual(out.strip(), b'acquired')

    def test_response_changed_during_link_rejected(self):
        Path(self.response['path']).write_bytes(b'replaced by another writer')
        with self.assertRaisesRegex(ValueError, 'response changed'):
            verify_link_inputs(self.report['link_inputs'], self.response['path'])

    def test_object_changed_during_link_rejected(self):
        self.obj.write_bytes(b'wrong object')
        with self.assertRaisesRegex(ValueError, 'input changed'):
            verify_link_inputs(self.report['link_inputs'], self.response['path'])

    def test_unknown_object_never_silently_omitted(self):
        with self.assertRaisesRegex(ValueError, 'Unidentified'):
            capture_link_inputs(self.response, self.args, {}, self.cache.root)

    def test_unc_response_preserves_tokens(self):
        args = [r'\\server\share with space\item.o', '-o', r'\\server\share\out.exe']
        response = write_response_file(self.root / 'unc.rsp', args)
        data = Path(response['path']).read_text()
        self.assertIn('"//server/share with space/item.o"', data)

    def test_repeated_input_order_and_spaces(self):
        args = [str(self.obj), str(self.obj), '-o', str(self.root / 'x.exe')]
        rsp = write_response_file(self.root / 'twice.rsp', args)
        report = {'link_inputs': capture_link_inputs(rsp, args, {str(self.obj): self.key}, self.cache.root)}
        result = restore_link_inputs(report, self.root / 'private')
        self.assertEqual([x['argument_index'] for x in result['inputs']], [0, 1])
        self.assertTrue((self.root / 'private/0001-same.o').exists())


if __name__ == '__main__':
    unittest.main()
