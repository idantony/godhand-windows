"""Keep the bounded physical audio drain contract in normal Python discovery."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

PROJECT = Path(__file__).resolve().parents[2]

@unittest.skipUnless(os.name == 'nt', 'Windows QA contract')
class CPUFiniteTitleWaitTests(unittest.TestCase):
    def test_existing_bounded_wait_never_advances_host(self):
        compiler = next((p / '.tools/zig-x86_64-windows-0.17.1/zig.exe'
                         for p in [PROJECT, *PROJECT.parents]
                         if (p / '.tools/zig-x86_64-windows-0.17.1/zig.exe').is_file()), None)
        if compiler is None:
            self.skipTest('Project Zig toolchain is not installed')
        compiler = compiler.resolve()
        canonical = compiler.parent.parent.parent
        scratch = canonical / '.work/tool-tests'
        scratch.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix='cpu-finite-', dir=scratch) as temporary:
            exe = Path(temporary) / 'fixture.exe'
            env = os.environ.copy()
            env['ZIG_GLOBAL_CACHE_DIR'] = str(canonical / '.work/cache/zig-global')
            env.update({key: temporary for key in ('TEMP', 'TMP', 'TMPDIR')})
            result = subprocess.run([str(compiler), 'cc', '-std=c11', '-target', 'x86_64-windows-gnu',
                '-DGH_NATIVE_STARTUP_QA=1', '-O2', '-Wall', '-Wextra', '-Werror',
                str(PROJECT / 'tests/platform/test_qa_finite_audio_wait.c'), '-o', str(exe)],
                env=env, capture_output=True, text=True, timeout=60)
            self.assertEqual(result.returncode, 0, result.stderr)
            result = subprocess.run([str(exe)], capture_output=True, text=True, timeout=10)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn('qa-finite-audio-wait: PASS', result.stdout)

if __name__ == '__main__':
    unittest.main()
