"""Small, data-free regressions for the local C include extractor."""
import contextlib
import importlib.util
import io
import json
from pathlib import Path
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[1] / 'scripts' / 'split-local-include.py'
if not SCRIPT.exists():  # Allow a standalone scratch copy beside the script.
    SCRIPT = Path(__file__).with_name('split-local-include.py')
SPEC = importlib.util.spec_from_file_location('split_local_include', SCRIPT)
TOOL = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)

SOURCE = (b'#include <stddef.h>\n\n'
          b'static int first(void)\n{\n  return 1;\n}\n\n\n'
          b'static int second(void)\n{\n  /* } */\n'
          b'  const char *s = "{\\\"}";\n  return s[0];\n}\n\n'
          b'static int after(void)\n{ return 3; }\n')


class SplitTests(unittest.TestCase):
    def extract(self, source=SOURCE, start='static int first', end='static int after', name='helpers.inc'):
        return TOOL.split(source, start, end, name)

    def test_exact_expansion_lf_crlf_and_adjacent_blanks(self):
        for newline in (b'\n', b'\r\n'):
            with self.subTest(newline=newline):
                source = SOURCE.replace(b'\n', newline)
                main, fragment = self.extract(source)
                include = b'#include "helpers.inc"' + newline
                self.assertEqual(main.count(include), 1)
                self.assertEqual(main.replace(include, fragment), source)
                self.assertTrue(fragment.endswith(newline * 2))
                self.assertIn(newline * 3, fragment)
                self.assertIn(b'static int second', fragment)
                self.assertNotIn(b'static int first', main)

    def test_keep_separator_bytes_comments_and_line_endings(self):
        for newline in (b'\n', b'\r\n'):
            for suffix in (b'', b'\n', b' \t\n\n'):
                with self.subTest(newline=newline, suffix=suffix):
                    source = (b'int f(void) {}\n/* comment */\n' + suffix +
                              b'int after(void) {}\n').replace(b'\n', newline)
                    main, fragment = TOOL.split(source, 'int f', 'int after', 'group.inc',
                                                keep_separator=True)
                    include = b'#include "group.inc"' + newline
                    self.assertEqual(fragment, b'int f(void) {}' + newline + b'/* comment */' + newline)
                    self.assertEqual(main, include + suffix.replace(b'\n', newline) +
                                     b'int after(void) {}' + newline)
                    self.assertEqual(main.replace(include, fragment), source)
                    self.assertEqual(TOOL.split(source, 'int f', 'int after', 'group.inc'),
                                     TOOL.split(source, 'int f', 'int after', 'group.inc',
                                                keep_separator=False))

    def test_keep_separator_retains_interior_blanks_and_directives(self):
        source = b'#if X\nint f(void) {}\n\n/* kept */\n#endif\n\n\nint after(void) {}\n'
        main, fragment = TOOL.split(source, '#if X', 'int after', 'group.inc',
                                    keep_separator=True)
        self.assertTrue(fragment.endswith(b'#endif\n'))
        self.assertIn(b'{}\n\n/* kept */', fragment)
        self.assertTrue(main.startswith(b'#include "group.inc"\n\n\n'))
        self.assertEqual(main.replace(b'#include "group.inc"\n', fragment), source)

    def test_comment_marker_and_bytes_markers(self):
        source = b'/* group */\nint f(void) {return 1;}\n/* end */\n'
        main, fragment = TOOL.split(source, b'/* group */', b'/* end */', 'group.inc')
        self.assertEqual(main.replace(b'#include "group.inc"\n', fragment), source)

    def test_missing_duplicate_reversed_and_non_column_zero(self):
        for source, start, end in (
                (SOURCE, 'missing', 'static int after'),
                (SOURCE + b'static int first_duplicate(void) {}\n', 'static int first', 'static int after'),
                (SOURCE, 'static int after', 'static int first'),
                (SOURCE, ' static int first', 'static int after'),
                (SOURCE, 'first(void)', 'static int after'),
                (SOURCE, 'static int first\n', 'static int after')):
            with self.subTest(start=start):
                with self.assertRaises(ValueError):
                    self.extract(source, start, end)

    def test_unsafe_and_existing_names(self):
        for name in ('../x.inc', 'dir/x.inc', 'dir\\x.inc', 'x.c', 'x.inc\n', 'x".inc', '.x.inc', 'CON.inc', 'LPT9.inc', 'a..b.inc'):
            with self.subTest(name=name):
                with self.assertRaises(ValueError):
                    self.extract(name=name)
        for directive in (b'#include "HELPERS.INC"\n', b' # include <helpers.inc>\n', b'#include "dir/helpers.inc"\n'):
            with self.assertRaises(ValueError):
                self.extract(directive + SOURCE)

    def test_reject_truncation_and_interior_boundaries(self):
        cases = [
            (SOURCE + b'/*', 'static int first', 'static int after'),
            (SOURCE.replace(b'return 1;', b'return "oops;'), 'static int first', 'static int after'),
            (SOURCE.replace(b'  return 1;', b'cut_here();'), 'cut_here', 'static int after'),
            (SOURCE.replace(b'static int first(void)', b'static int\nfirst(void)'), 'first(void)', 'static int after'),
            (SOURCE[:-2], 'static int first', 'static int after'),
            (b'int f(void) {\n/*\ninside\n*/\n}\nend\n', 'inside', 'end'),
            (b'int f(void) {}\nint after(\n', 'int f', 'int after'),
            (b'int f(void) {}\nint partial;\nend\n', 'int f', 'end'),
            (b'struct S {int n;};\nend\n', 'struct S', 'end'),
        ]
        for source, start, end in cases:
            with self.subTest(source=source):
                with self.assertRaises(ValueError):
                    self.extract(source, start, end)

    def test_conditional_groups(self):
        source = b'#if ENABLE\nint f(void) {}\n#endif\nint after(void) {}\n'
        main, fragment = self.extract(source, '#if ENABLE', 'int after')
        self.assertEqual(main.replace(b'#include "helpers.inc"\n', fragment), source)
        with self.assertRaises(ValueError):
            self.extract(source, 'int f', 'int after')
        with self.assertRaises(ValueError):
            self.extract(source, '#if ENABLE', '#endif')
        with self.assertRaises(ValueError):
            self.extract(source.replace(b'#endif\n', b''), '#if ENABLE', 'int after')

    def test_conditional_branch_cannot_be_detached_from_its_if(self):
        source = b'#if X\nint first(void) {}\n#else\nint second(void) {}\nint after(void) {}\n#endif\n'
        with self.assertRaises(ValueError):
            self.extract(source, 'int first', 'int after')

    def test_invalid_encoding_and_splice(self):
        for source in (SOURCE.replace(b'\n', b'\r', 1), SOURCE.replace(b'\n', b'\r\n', 1), b'\0' + SOURCE, SOURCE.replace(b'return 1;', b'return \\\n1;')):
            with self.assertRaises(ValueError):
                self.extract(source)
        with self.assertRaises(ValueError):
            self.extract(source='not bytes')

    def test_cli_report_check_and_safe_generation(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / 'unit.c'
            source.write_bytes(SOURCE)
            args = [str(source), '--start', 'static int first', '--end', 'static int after', '--inc', 'helpers.inc']
            def run(extra):
                report = io.StringIO()
                with contextlib.redirect_stdout(report):
                    self.assertEqual(TOOL.main(args + extra), 0)
                return json.loads(report.getvalue())
            self.assertEqual(run([])['written'], [])
            output = root / 'output'
            self.assertEqual(run(['--output-dir', str(output), '--check'])['written'], [])
            self.assertFalse(output.exists())
            report = run(['--output-dir', str(output)])
            self.assertEqual(len(report['written']), 2)
            main = (output / 'unit.c').read_bytes()
            fragment = (output / 'helpers.inc').read_bytes()
            self.assertEqual(main.replace(b'#include "helpers.inc"\n', fragment), SOURCE)
            for target in (output, root, source):
                with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as caught:
                    TOOL.main(args + ['--output-dir', str(target)])
                self.assertEqual(caught.exception.code, 2)
            separated = root / 'separated'
            run(['--keep-separator', '--output-dir', str(separated)])
            main = (separated / 'unit.c').read_bytes()
            fragment = (separated / 'helpers.inc').read_bytes()
            self.assertTrue(fragment.endswith(b'}\n'))
            self.assertFalse(fragment.endswith(b'\n\n'))
            self.assertIn(b'#include "helpers.inc"\n\nstatic int after', main)
            self.assertEqual(main.replace(b'#include "helpers.inc"\n', fragment), SOURCE)
            self.assertEqual(source.read_bytes(), SOURCE)


if __name__ == '__main__':
    unittest.main()
