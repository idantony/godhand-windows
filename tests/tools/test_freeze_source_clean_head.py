"""Clean HEAD freezes use Git inventory while private directories remain borrowed."""
import contextlib
import importlib.util
import io
import json
import os
from pathlib import Path
import subprocess
import sys
import unittest
from unittest.mock import patch

if __package__:
    from .git_test_support import git_template, private_repo
else:
    from git_test_support import git_template, private_repo

TOOLS = Path(__file__).resolve().parents[2] / 'tools'
sys.path.insert(0, str(TOOLS))
try:
    SPEC = importlib.util.spec_from_file_location('freeze_clean_head', TOOLS / 'freeze-source.py')
    FREEZE = importlib.util.module_from_spec(SPEC)
    SPEC.loader.exec_module(FREEZE)
finally:
    sys.path.pop(0)


class CleanHeadTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.template = git_template(cls, 'Fixture', 'fixture@example.invalid')
        files = {
            '.gitignore': '/.work/\n/.tools/\n/analysis/\nreference/*\n!reference/.gitkeep\n',
            'reference/.gitkeep': '\n',
            'reference/private.iso': 'private game sentinel',
            '.tools/tool.exe': 'private tool sentinel',
            'analysis/disc-baseline.json': '{}',
            'src/base.c': 'int base;\n',
            'README.md': 'fixture\n',
        }
        for name, text in files.items():
            path = cls.template / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding='utf-8')
        subprocess.check_call(['git', 'add', '.'], cwd=cls.template)
        subprocess.check_call(['git', 'commit', '-qm', 'fixture'], cwd=cls.template)

    def setUp(self):
        self.root = private_repo(self, self.template)
        self.count = 0

    @unittest.skipUnless(os.name == "nt", "Windows staging")
    def test_compression_only_on_empty_staging(self):
        folder = self.root.resolve() / 'staging'
        folder.mkdir()
        with patch.object(subprocess, 'run', side_effect=OSError) as run:
            self.assertFalse(FREEZE.compress_staging(folder))
            self.assertEqual(run.call_args.args[0][1:], ['/C', '/Q', str(folder)])
            (folder / 'existing').write_bytes(b'keep')
            with self.assertRaises(ValueError):
                FREEZE.compress_staging(folder)
            run.assert_called_once()
            self.assertEqual((folder / 'existing').read_bytes(), b'keep')

    def test_fixture_copies_worktree_index_config_and_objects(self):
        for name in ('src/base.c', '.git/index', '.git/config', '.git/HEAD'):
            self.assertFalse((self.root / name).samefile(self.template / name))
        for obj in (self.template / '.git/objects').rglob('*'):
            if obj.is_file():
                self.assertFalse((self.root / obj.relative_to(self.template)).samefile(obj))

    def git(self, *args):
        return subprocess.check_output(['git', *args], cwd=self.root, stderr=subprocess.PIPE)

    def put(self, name, text):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding='utf-8')
        return path

    def commit(self):
        self.git('add', '.')
        self.git('commit', '-qm', 'fixture')

    def freeze(self, *options):
        self.count += 1
        output = self.root / '.work' / ('freeze-' + str(self.count))
        with patch.object(FREEZE, 'PROJECT', self.root), patch.object(FREEZE, 'SCRATCH', self.root / '.work'), \
                patch.object(sys, 'argv', ['freeze-source.py', '--destination', str(output), *options]), \
                contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            FREEZE.main()
        return output, json.loads((output / 'analysis/source-snapshot.json').read_bytes())

    def test_new_head_add_delete_and_borrowed_gitkeep(self):
        first, before = self.freeze('--clean-git-head')
        self.assertNotIn('reference/.gitkeep', before['source_sha256'])
        self.assertEqual(before['clean_git_head']['borrowed_tracked_paths'], ['reference/.gitkeep'])
        (self.root / 'src/base.c').unlink()
        self.put('src/new 神.c', 'int added;\n')
        self.commit()
        output, receipt = self.freeze('--clean-git-head')
        self.assertFalse((output / 'src/base.c').exists())
        self.assertNotIn('src/base.c', receipt['source_sha256'])
        self.assertEqual(receipt['source_sha256']['src/new 神.c'], FREEZE.digest(output / 'src/new 神.c'))
        self.assertEqual(receipt['clean_git_head']['head'], self.git('rev-parse', 'HEAD').decode().strip())
        self.assertEqual(receipt['clean_git_head']['tree'], self.git('rev-parse', 'HEAD^{tree}').decode().strip())
        self.assertTrue(receipt['clean_git_head']['verified'])
        self.assertEqual((output / '.tools').resolve(), self.root / '.tools')
        self.assertEqual((output / 'reference').resolve(), self.root / 'reference')
        self.assertFalse(any(name.startswith(('.tools/', 'reference/', 'analysis/')) for name in receipt['source_sha256']))
        self.assertTrue((first / 'src/base.c').is_file())

    def test_plain_git_worktree_borrows_resources_without_copying_private_files(self):
        # A fresh linked checkout only has the tracked reference/.gitkeep.
        override = os.environ.pop('GODHAND_WORK_ROOT', None)
        if override is not None:
            self.addCleanup(os.environ.__setitem__, 'GODHAND_WORK_ROOT', override)
        checkout = self.root / '.work' / 'checkout'
        checkout.parent.mkdir()
        self.git('worktree', 'add', '--detach', str(checkout), 'HEAD')
        output = self.root / '.work' / 'borrowed'
        argv = ['freeze-source.py', '--clean-git-head', '--resources-from', str(self.root),
                '--destination', str(output)]
        with patch.object(FREEZE, 'PROJECT', checkout), patch.object(sys, 'argv', argv), \
                contextlib.redirect_stdout(io.StringIO()):
            FREEZE.main()
        receipt = json.loads((output / 'analysis/source-snapshot.json').read_bytes())
        self.assertEqual(receipt['source_project'], str(checkout))
        self.assertEqual(receipt['borrowed_resource_project'], str(self.root))
        self.assertEqual((output / 'reference').resolve(), self.root / 'reference')
        self.assertEqual((output / '.tools').resolve(), self.root / '.tools')
        self.assertNotIn('reference/private.iso', receipt['source_sha256'])

    def test_dirty_tracked_staged_deleted_and_untracked_rejected(self):
        for kind in ('modified', 'staged', 'deleted', 'untracked'):
            with self.subTest(kind=kind):
                if kind == 'deleted':
                    (self.root / 'src/base.c').unlink()
                elif kind == 'untracked':
                    self.put('src/untracked.c', 'untracked')
                else:
                    self.put('src/base.c', 'changed')
                    if kind == 'staged':
                        self.git('add', 'src/base.c')
                with self.assertRaises(SystemExit):
                    self.freeze('--clean-git-head')
                self.git('restore', '--staged', '--worktree', 'src/base.c')
                (self.root / 'src/untracked.c').unlink(missing_ok=True)

    def test_ignored_private_is_not_authored_and_legacy_accepts_untracked(self):
        self.put('.work/private/evidence.json', 'private')
        _, receipt = self.freeze('--clean-git-head')
        self.assertFalse(any(name.startswith('.work/') for name in receipt['source_sha256']))
        self.put('src/new.c', 'legacy includes untracked')
        _, legacy = self.freeze()
        self.assertIn('src/new.c', legacy['source_sha256'])
        self.assertNotIn('clean_git_head', legacy)

    def test_copy_time_mutation_leaves_no_success_receipt(self):
        original = FREEZE.shutil.copyfile
        def mutate(source, target):
            result = original(source, target)
            if Path(source) == self.root / 'src/base.c':
                self.put('src/base.c', 'changed during copy')
            return result
        with patch.object(FREEZE.shutil, 'copyfile', side_effect=mutate):
            with self.assertRaisesRegex(SystemExit, 'Frozen input changed'):
                self.freeze('--clean-git-head')
        self.assertFalse((self.root / '.work/freeze-1/analysis/source-snapshot.json').exists())

    def test_final_path_is_invisible_until_receipt_and_junctions_are_complete(self):
        self.put('tools/build-native.py', 'raise SystemExit(0)\n')
        self.commit()
        output = self.root / '.work/freeze-1'
        original_copy = FREEZE.shutil.copyfile
        original_rename = Path.rename
        early = []

        def copying(source, target):
            self.assertFalse(output.exists())
            if not early:
                early.append(subprocess.run([sys.executable, str(output / 'tools/build-native.py')],
                                            capture_output=True))
            return original_copy(source, target)

        def publishing(staging, destination):
            self.assertEqual(destination, output)
            self.assertEqual(staging.resolve().parent, output.parent)
            receipt = json.loads((staging / 'analysis/source-snapshot.json').read_bytes())
            self.assertEqual(receipt['snapshot'], str(output))
            self.assertEqual((staging / '.tools').resolve(), self.root / '.tools')
            self.assertEqual((staging / 'reference').resolve(), self.root / 'reference')
            self.assertFalse(output.exists())
            return original_rename(staging, destination)

        with patch.object(FREEZE.shutil, 'copyfile', side_effect=copying), \
                patch.object(Path, 'rename', publishing):
            published, receipt = self.freeze('--clean-git-head')
        self.assertNotEqual(early[0].returncode, 0)
        self.assertEqual(subprocess.run([sys.executable, str(published / 'tools/build-native.py')]).returncode, 0)
        self.assertEqual(receipt['snapshot'], str(published))
        self.assertEqual((published / '.tools').resolve(), self.root / '.tools')
        self.assertEqual((published / 'reference').resolve(), self.root / 'reference')

    def test_copy_failure_retains_staging_without_publishing_destination(self):
        with patch.object(FREEZE.shutil, 'copyfile', side_effect=OSError('fixture copy failure')):
            with self.assertRaisesRegex(OSError, 'fixture copy failure'):
                self.freeze('--clean-git-head')
        self.assertFalse((self.root / '.work/freeze-1').exists())
        staging = list((self.root / '.work').glob('freeze-1.freezing-*'))
        self.assertEqual(len(staging), 1)
        self.assertFalse((staging[0] / 'analysis/source-snapshot.json').exists())

    def test_competing_destination_is_preserved(self):
        original_copy = FREEZE.shutil.copyfile
        output = self.root / '.work/freeze-1'

        def competing(source, target):
            if not output.exists():
                output.mkdir()
                (output / 'other-owner').write_text('preserve')
            return original_copy(source, target)

        with patch.object(FREEZE.shutil, 'copyfile', side_effect=competing):
            with self.assertRaisesRegex(SystemExit, 'destination appeared'):
                self.freeze('--clean-git-head')
        self.assertEqual((output / 'other-owner').read_text(), 'preserve')
        self.assertFalse((output / 'analysis/source-snapshot.json').exists())
        self.assertEqual(len(list(output.parent.glob('freeze-1.freezing-*'))), 1)

    def test_clean_freeze_reuses_source_hashes_across_pin_checks(self):
        source = self.root / 'src/base.c'
        original_read = Path.read_bytes
        reads = []
        def count_reads(path):
            if path == source:
                reads.append(path)
            return original_read(path)
        with patch.object(Path, 'read_bytes', count_reads):
            output, receipt = self.freeze('--clean-git-head')
        self.assertLessEqual(len(reads), 5)
        self.assertEqual(receipt['source_sha256']['src/base.c'], FREEZE.digest(output / 'src/base.c'))

    def test_committed_private_or_binary_inputs_rejected(self):
        self.put('src/private.iso', 'image sentinel')
        self.git('add', '-f', 'src/private.iso')
        self.git('commit', '-qm', 'bad fixture scope')
        with self.assertRaisesRegex(ValueError, 'Non-authored'):
            FREEZE.clean_head_inputs(self.root)

    def test_assume_unchanged_does_not_hide_changed_bytes(self):
        self.git('update-index', '--assume-unchanged', 'src/base.c')
        self.put('src/base.c', 'hidden changed bytes')
        self.assertEqual(self.git('status', '--porcelain'), b'')
        with self.assertRaisesRegex(ValueError, 'worktree bytes'):
            FREEZE.clean_head_inputs(self.root)


if __name__ == '__main__':
    unittest.main()
