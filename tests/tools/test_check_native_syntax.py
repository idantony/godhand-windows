import contextlib
import io
from pathlib import Path
import runpy
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
syntax = runpy.run_path(str(TOOLS / "check-native-syntax.py"))


class NativeSyntaxTests(unittest.TestCase):
    def setUp(self):
        scratch = TOOLS.parent / ".work/tests/tools"
        scratch.mkdir(parents=True, exist_ok=True)
        temp = tempfile.TemporaryDirectory(dir=scratch)
        self.addCleanup(temp.cleanup)
        self.project = Path(temp.name).resolve()
        self.compiler = self.write(".tools/zig-x86_64-windows-0.17.1/zig.exe")
        self.write("src/core/main.c", '#include "outer.inc"\n')
        self.write("src/core/outer.inc", '#include "./leaf.inc"\n')
        self.write("src/core/leaf.inc", '#include "outer.inc"\n')
        self.write("src/core/second.c", '# include "leaf.inc"\n')
        self.write("tests/core/main.c", '#include "leaf.inc"\n')
        self.write("tests/core/leaf.inc")

    def write(self, name, data=""):
        path = self.project / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(data, encoding="utf-8")
        return path

    def test_shared_nested_and_cyclic_fragments_select_only_sibling_owners_once(self):
        names = ["src/core/leaf.inc", "src/core/main.c", "src/core/outer.inc"]
        self.assertEqual(syntax["sources"](self.project, names),
                         [Path("src/core/main.c"), Path("src/core/second.c")])

    def test_unresolved_escaped_or_non_source_rejected_before_any_invocation(self):
        self.write("src/orphan.inc", '#include "orphan.inc"\n')
        self.write("src/file.h")
        self.write("@args.c")
        for name in ("src/orphan.inc", "../outside.c", "src/missing.c", "src/file.h", "@args.c"):
            with self.subTest(name=name), patch("subprocess.run") as run:
                with self.assertRaises(ValueError):
                    syntax["check"](self.project, ["src/core/main.c", name])
                run.assert_not_called()

    def test_explicit_sources_use_native_flags_without_scan_outputs_or_link(self):
        with patch.object(Path, "iterdir", side_effect=AssertionError), patch("subprocess.run") as run:
            run.return_value.returncode = 0
            with contextlib.redirect_stdout(io.StringIO()):
                result = syntax["check"](self.project, ["src/core/main.c", "tests/core/main.c"])
        self.assertEqual(result, 0)
        self.assertEqual(run.call_count, 2)
        for call, source in zip(run.call_args_list, ["src/core/main.c", "tests/core/main.c"]):
            command, = call.args
            self.assertEqual(command[:2], [self.compiler, "clang"])
            self.assertEqual(command[2:len(syntax["c_driver"](self.compiler))],
                             syntax["c_driver"](self.compiler)[2:])
            self.assertEqual(command[-2:], ["-fsyntax-only", source])
            self.assertTrue({"-o", "-c", "-E"}.isdisjoint(command))
            self.assertEqual("-UNDEBUG" in command, source.startswith("tests/"))
            self.assertEqual("-Isrc/core" in command, source.startswith("tests/"))
            self.assertEqual(call.kwargs["cwd"], self.project)
            for key in ("TMP", "TEMP", "TMPDIR", "ZIG_LOCAL_CACHE_DIR", "ZIG_GLOBAL_CACHE_DIR"):
                self.assertIn(self.project / ".work/cache", Path(call.kwargs["env"][key]).parents)

    def test_first_failure_stops_without_reporting_success(self):
        output = io.StringIO()
        with patch("subprocess.run") as run, contextlib.redirect_stdout(output):
            run.return_value.returncode = 1
            self.assertEqual(syntax["check"](self.project, ["src/core/leaf.inc"]), 1)
            run.assert_called_once()
        self.assertNotIn("Syntax OK", output.getvalue())


if __name__ == "__main__":
    unittest.main()
