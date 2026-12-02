"""Reject incomplete borrowed full-suite references before invoking the compiler."""
import contextlib
import importlib.util
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
try:
    spec = importlib.util.spec_from_file_location("build_native_references", TOOLS / "build-native.py")
    build = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(build)
finally:
    sys.path.pop(0)


class NativeReferenceTests(unittest.TestCase):
    def test_partial_reference_fails_before_compiler_or_build_directories(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            reference = root / "reference"
            reference.mkdir()
            (reference / "SLUS_215.03").write_bytes(b"existing private ELF sentinel")
            scratch = root / ".work" / "builds" / "test-tools"
            error = io.StringIO()
            with patch.object(build, "PROJECT", root), \
                    patch.object(sys, "argv", ["build-native.py", "--scratch", str(scratch)]), \
                    patch.object(build.subprocess, "check_output") as compiler, \
                    contextlib.redirect_stderr(error), self.assertRaises(SystemExit) as stopped:
                build.main()
            self.assertEqual(stopped.exception.code, 2)
            compiler.assert_not_called()
            self.assertFalse(scratch.exists())
            for name in build.FULL_SUITE_REFERENCES[1:]:
                self.assertIn(name, error.getvalue().replace("\\", "/"))
            self.assertNotIn("SLUS_215.03,", error.getvalue())
            self.assertEqual((reference / "SLUS_215.03").read_bytes(), b"existing private ELF sentinel")

    def reaches_compiler(self, root, *options):
        scratch = root / ".work"
        command = ["build-native.py", "--scratch", str(scratch / "builds/test-tools"),
                   "--compiler-cache", str(scratch / "cache/compiler"),
                   "--object-cache", str(scratch / "cache/objects"), *options]
        with patch.object(build, "PROJECT", root), patch.object(sys, "argv", command), \
                patch.object(build.subprocess, "check_output", side_effect=RuntimeError("compiler-stage")), \
                self.assertRaisesRegex(RuntimeError, "compiler-stage"):
            build.main()

    def test_focused_and_compile_only_do_not_require_full_suite_fixtures(self):
        for options in [("--focus", "rng"), ("--skip-tests",)]:
            with self.subTest(options=options), tempfile.TemporaryDirectory() as temporary:
                self.reaches_compiler(Path(temporary), *options)

    def test_complete_selected_reference_is_reused_without_changes(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            expected = {}
            for name in build.FULL_SUITE_REFERENCES:
                path = root / "reference" / name
                path.parent.mkdir(parents=True, exist_ok=True)
                expected[path] = ("private sentinel " + name).encode()
                path.write_bytes(expected[path])
            self.assertEqual(build.missing_full_suite_references(root), [])
            # Complete private inputs reach the existing compiler stage unchanged.
            self.reaches_compiler(root)
            self.assertEqual({path: path.read_bytes() for path in expected}, expected)
            # A directory with the right name does not satisfy the file contract.
            missing = root / "reference" / build.FULL_SUITE_REFERENCES[-1]
            missing.unlink()
            missing.mkdir()
            self.assertEqual(build.missing_full_suite_references(root), [missing])


if __name__ == "__main__":
    unittest.main()
