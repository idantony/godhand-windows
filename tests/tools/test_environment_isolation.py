"""Exercise the native inherited-empty regression in real Python/Git children."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

if __package__:
    from .environment_test_support import isolated_environment
else:
    from environment_test_support import isolated_environment


class EnvironmentIsolation(unittest.TestCase):
    def test_mapping_restored_on_nested_and_exception_paths(self):
        original = os.environ
        with isolated_environment({'GODHAND_TEST_ENV_ISOLATION': 'outer'}):
            outer = os.environ
            with self.assertRaisesRegex(RuntimeError, 'fixture'):
                with isolated_environment({'GODHAND_TEST_ENV_ISOLATION': 'inner'}, clear=True):
                    self.assertEqual(dict(os.environ), {'GODHAND_TEST_ENV_ISOLATION': 'inner'})
                    raise RuntimeError('fixture')
            self.assertIs(os.environ, outer)
            self.assertEqual(os.environ['GODHAND_TEST_ENV_ISOLATION'], 'outer')
        self.assertIs(os.environ, original)

    def test_real_children_keep_inherited_empty_git_config(self):
        environment = dict(os.environ, GIT_CONFIG_COUNT='1',
                           GIT_CONFIG_KEY_0='credential.helper', GIT_CONFIG_VALUE_0='',
                           GODHAND_TEST_ENV_ISOLATION='native')
        script = r"""
import os, subprocess, sys
sys.path.insert(0, sys.argv[1])
from environment_test_support import isolated_environment
original = os.environ

def native_child():
    subprocess.run(['git', 'init', '--quiet'], cwd=sys.argv[2], check=True)
    subprocess.run([sys.executable, '-B', '-c',
        "import os; assert 'GIT_CONFIG_VALUE_0' in os.environ; "
        "assert os.environ['GIT_CONFIG_VALUE_0'] == ''; "
        "assert os.environ['GODHAND_TEST_ENV_ISOLATION'] == 'native'"], check=True)

native_child()
for clear in (False, True):
    for fail in (False, True):
        try:
            with isolated_environment({'GODHAND_TEST_ENV_ISOLATION': 'private'}, clear=clear):
                assert os.environ['GODHAND_TEST_ENV_ISOLATION'] == 'private'
                assert ('GIT_CONFIG_VALUE_0' not in os.environ) == clear
                native_child()
                child_environment = dict(os.environ)
                if os.name == 'nt':
                    child_environment['SYSTEMROOT'] = original['SYSTEMROOT']
                subprocess.run([sys.executable, '-B', '-c',
                    "import os; assert os.environ['GODHAND_TEST_ENV_ISOLATION'] == 'private'"],
                    env=child_environment, check=True)
                with isolated_environment({'GODHAND_TEST_ENV_ISOLATION': ''}):
                    native_child()
                assert os.environ['GODHAND_TEST_ENV_ISOLATION'] == 'private'
                if fail:
                    raise RuntimeError('fixture')
        except RuntimeError:
            assert fail
        assert os.environ is original
        native_child()
"""
        with tempfile.TemporaryDirectory() as root:
            result = subprocess.run([sys.executable, '-B', '-c', script,
                                     str(Path(__file__).resolve().parent), root],
                                    env=environment, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)


if __name__ == '__main__':
    unittest.main()
