import runpy
import unittest
from pathlib import Path
from unittest.mock import patch

SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "review-shared-probes.py"
review = runpy.run_path(str(SCRIPT))
functions = review["functions"]
repeated = review["repeated"]
source_paths = review["source_paths"]


class SharedProbes(unittest.TestCase):
    def test_renamed_bases_and_integer_spellings(self):
        source = """
int first(void) { if (word(p+0x10U)) alpha(); put(p+020,1); beta(); half(p+0x20); }
int second(void) { if (word(other + 16)) alpha(); put(other + 16UL,9); beta(); half(other + 040); }
"""
        streams = list(functions("a.c", source))
        matches = repeated(streams, 5)
        self.assertEqual(len(matches), 1)
        signature, sites = matches[0]
        self.assertEqual(signature, ("read:word(+0x10)", "call:alpha", "write:put(+0x10)",
                                     "call:beta", "read:half(+0x20)"))
        self.assertEqual(sites, [(0, 0), (1, 0)])
        self.assertEqual([item["events"][0][1] for item in streams], [2, 3])

    def test_control_flow_call_order_is_retained(self):
        source = """
int first(void) { if (word(p+16)) alpha(); else beta(); }
int second(void) { if (word(q+16)) beta(); else alpha(); }
"""
        self.assertFalse(repeated(list(functions("a.inc", source)), 3))

    def test_single_function_repetitions_are_not_cross_function(self):
        source = "int one(void) { alpha(); word(p+16); beta(); alpha(); word(p+16); beta(); }"
        self.assertFalse(repeated(list(functions("a.c", source)), 3))

    def test_comments_and_strings_do_not_introduce_events_or_functions(self):
        source = '''// int fake(void) { hidden(); word(p+16); }
/* int other(void) { hidden(); } */
int real(void) {
  const char *s = "hidden(); word(p+16); } int invented(){";
  const char *t = "escaped \\" brace } fake()";
  /* hidden(); { } */
  visible();
}
'''
        streams = list(functions("a.c", source))
        self.assertEqual([item["function"] for item in streams], ["real"])
        self.assertEqual(streams[0]["events"], [("call:visible", 7)])

    def test_short_readers_keep_offsets_and_access_width_distinct(self):
        source = """
int first(void) { h(p+0x10); w(p+0x20); commit(); }
int same(void) { h(q+020); w(q+32U); commit(); }
int swapped(void) { h(q+32); w(q+16); commit(); }
int width(void) { w(q+16); h(q+32); commit(); }
"""
        streams = list(functions("a.c", source))
        matches = repeated(streams, 3)
        self.assertEqual(len(matches), 1)
        self.assertEqual(matches[0][0], ("read:h(+0x10)", "read:w(+0x20)", "call:commit"))
        self.assertEqual(matches[0][1], [(0, 0), (1, 0)])

    def test_canonical_path_deduplication_without_writing_fixtures(self):
        source = SCRIPT.parent / "probe_fixture.c"
        alias = SCRIPT.parent / "not-created" / ".." / source.name
        # The paths need not exist: only availability is mocked. resolve()
        # still supplies the actual canonical spelling used by the scanner.
        with patch.object(Path, "is_file", return_value=True):
            self.assertEqual(list(source_paths([source, alias, source])), [source])


if __name__ == "__main__":
    unittest.main()
