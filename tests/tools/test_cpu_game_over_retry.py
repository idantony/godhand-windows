"""Keep the R100/R101/R105/R203 retry contract in normal Python discovery."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

PROJECT = Path(__file__).resolve().parents[2]

@unittest.skipUnless(os.name == 'nt', 'Windows QA contract')
class CPUGameOverRetryTests(unittest.TestCase):
    def test_existing_observed_menu_input_and_reload_contract(self):
        compiler = next((p / '.tools/zig-x86_64-windows-0.17.1/zig.exe'
                         for p in [PROJECT, *PROJECT.parents]
                         if (p / '.tools/zig-x86_64-windows-0.17.1/zig.exe').is_file()), None)
        if compiler is None:
            self.skipTest('Project Zig toolchain is not installed')
        compiler = compiler.resolve()
        canonical = compiler.parent.parent.parent
        scratch = canonical / '.work/tool-tests'
        scratch.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix='cpu-retry-', dir=scratch) as temporary:
            exe = Path(temporary) / 'fixture.exe'
            env = os.environ.copy()
            env['ZIG_GLOBAL_CACHE_DIR'] = str(canonical / '.work/cache/zig-global')
            env.update({key: temporary for key in ('TEMP', 'TMP', 'TMPDIR')})
            result = subprocess.run([str(compiler), 'c++', '-std=c++17', '-target', 'x86_64-windows-gnu',
                '-DGH_NATIVE_STARTUP_QA=1', '-O2', '-Wall', '-Wextra', '-Werror',
                str(PROJECT / 'tests/platform/test_startup_qa_game_over.cpp'), '-o', str(exe)],
                env=env, capture_output=True, text=True, timeout=60)
            self.assertEqual(result.returncode, 0, result.stderr)
            result = subprocess.run([str(exe)], capture_output=True, text=True, timeout=10)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn('PASS R100/R101/R105/R203', result.stdout)

if __name__ == '__main__':
    unittest.main()
