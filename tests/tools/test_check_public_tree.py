import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


TOOL = Path(__file__).resolve().parents[2] / 'tools' / 'check-public-tree.py'


class PublicTreeTest(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.repo = Path(temporary.name)
        self.git('init', '-q')
        self.git('config', 'core.autocrlf', 'false')
        self.git('config', 'user.name', 'Public check test')
        self.git('config', 'user.email', 'public-check@example.invalid')

    def git(self, *arguments):
        return subprocess.check_output(['git', *arguments], cwd=self.repo)

    def stage(self, name, content):
        path = self.repo / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
        self.git('add', '--', name)
        return path

    def commit(self, message='test'):
        self.git('commit', '-qm', message)
        return self.git('rev-parse', 'HEAD').strip().decode('ascii')

    def check(self, *arguments):
        run = subprocess.run([sys.executable, str(TOOL), *arguments], cwd=self.repo, capture_output=True)
        self.assertEqual(run.stderr, b'')
        return run, json.loads(run.stdout)

    def test_reads_unicode_and_space_paths_from_index_only(self):
        staged = b'staged code\n'
        first = self.stage('src/caf\u00e9 \u795e.c', staged)
        self.stage('tests/same blob.c', staged)
        first.write_bytes(b'worktree changed\0')
        run, report = self.check()
        self.assertEqual(run.returncode, 0)
        self.assertEqual(report, {'status': 'passed', 'files': 2,
                                  'bytes': 2 * len(staged), 'failures': []})

    def test_checks_paths_binary_size_and_secrets_without_disclosing_value(self):
        secret = b'ghp_' + b'Z' * 24
        binary = b'prefix\0' + secret
        oversized = b'x' * (1024 * 1024 + 1)
        self.stage('src/binary.c', binary)
        self.stage('src/oversized.c', oversized)
        self.stage('src/artifact.PNG', b'data')
        self.stage('tests/sample_evidence.json', b'{}')
        self.stage('tests/validation.json', b'{}')
        self.stage('private.txt', b'data')
        run, report = self.check()
        self.assertEqual(run.returncode, 1)
        self.assertNotIn(secret, run.stdout)
        self.assertEqual(report['status'], 'failed')
        self.assertEqual(report['files'], 2)
        self.assertEqual(report['bytes'], len(binary) + len(oversized))
        self.assertEqual(report['failures'], [
            {'file': 'private.txt', 'reason': 'outside published source allowlist'},
            {'file': 'src/artifact.PNG', 'reason': 'original/intermediate/private evidence file'},
            {'file': 'src/binary.c', 'reason': 'binary or oversized content'},
            {'file': 'src/binary.c', 'reason': 'credential-like content; value deliberately withheld'},
            {'file': 'src/oversized.c', 'reason': 'binary or oversized content'},
            {'file': 'tests/sample_evidence.json', 'reason': 'original/intermediate/private evidence file'},
            {'file': 'tests/validation.json', 'reason': 'original/intermediate/private evidence file'},
        ])

    def test_history_includes_merged_deleted_and_replaced_content(self):
        self.stage('README.md', b'public baseline\n')
        base = self.commit()
        self.git('branch', 'side')
        self.stage('src/main.c', b'normal text\n')
        self.commit()
        main = self.git('rev-parse', '--abbrev-ref', 'HEAD').strip().decode()
        self.git('checkout', '-q', 'side')
        secret = b'ghp_' + b'Q' * 24
        self.stage('src/transient.c', secret)
        self.stage('tools/temporary.exe', b'not even a binary')
        self.commit('unsafe intermediate')
        self.stage('src/transient.c', b'clean replacement\n')
        self.git('rm', '-q', 'tools/temporary.exe')
        self.commit('remove unsafe content')
        self.git('checkout', '-q', main)
        self.git('merge', '-q', '--no-ff', 'side', '-m', 'merge side')
        run, report = self.check('--since', base)
        self.assertEqual(run.returncode, 1)
        self.assertNotIn(secret, run.stdout)
        self.assertEqual(report['commits'], 4)
        self.assertEqual(report['path_versions'], 4)
        self.assertEqual(report['blobs'], 4)
        self.assertEqual(report['paths'], 3)
        self.assertEqual({(f['file'], f['reason']) for f in report['failures']}, {
            ('src/transient.c', 'credential-like content; value deliberately withheld'),
            ('tools/temporary.exe', 'original/intermediate/private evidence file')})

    def test_history_checks_renamed_known_blob_and_ignores_known_baseline(self):
        self.stage('README.md', b'already published\n')
        self.stage('old-private.bin', b'known baseline\0')
        base = self.commit()
        self.git('mv', 'README.md', 'private.txt')
        self.commit('rename')
        self.git('rm', '-q', 'private.txt')
        self.commit('delete renamed file')
        run, report = self.check('--since', base)
        self.assertEqual(run.returncode, 1)
        self.assertEqual(report['path_versions'], 1)
        self.assertEqual(report['failures'], [
            {'file': 'private.txt', 'reason': 'outside published source allowlist'}])

    def test_history_normal_text_ignores_index_and_worktree(self):
        self.stage('README.md', b'baseline\n')
        base = self.commit()
        path = self.stage('src/caf\u00e9 \u795e.c', b'public text\n')
        self.commit()
        path.write_bytes(b'not committed\0')
        self.stage('private.txt', b'not committed either')
        run, report = self.check('--since', base)
        self.assertEqual(run.returncode, 0)
        self.assertEqual(report['files'], 1)
        self.assertEqual(report['commits'], 1)
        self.assertEqual(report['failures'], [])
        run, report = self.check('--since', 'HEAD')
        self.assertEqual(run.returncode, 0)
        self.assertEqual(report['commits'], 0)
        self.assertEqual(report['path_versions'], 0)

    def test_history_rejects_missing_and_nonancestor_baselines(self):
        self.stage('README.md', b'baseline\n')
        original = self.commit()
        run, report = self.check('--since=--bad-ref')
        self.assertEqual(run.returncode, 1)
        self.assertEqual(report['files'], 0)
        self.git('checkout', '-q', '--orphan', 'unrelated')
        self.stage('README.md', b'unrelated\n')
        unrelated = self.commit()
        self.git('checkout', '-q', original)
        run, report = self.check('--since', unrelated)
        self.assertEqual(run.returncode, 1)
        self.assertIn('ancestor', report['failures'][0]['reason'])


if __name__ == '__main__':
    unittest.main()
