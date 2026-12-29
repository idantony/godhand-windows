import runpy
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "review-scenario-checks.py"
changes = runpy.run_path(str(SCRIPT))["changes"]


class ScenarioChecks(unittest.TestCase):
    def diff(self, before, after):
        return list(changes(before, after, {"room", "entry_number"}, {0x640}))

    def test_skip_comments_strings_other_fields_and_offsets(self):
        src = '''/* a->room == 1 */
        puts("b.room != 0x50"); // c->entry_number != 7
        if (d.count == 4 && word(p + 0x564) == 2) return 1;
        '''
        self.assertEqual(self.diff("", src), [])

    def test_locations_and_normalized_numbers(self):
        old = "x.room == 256u"
        new = "/* comment\\n */\nx->room == 0x100;\nx.room == 0400;\n"
        self.assertEqual(self.diff(old, new), [(("room", "==", 256), 1, [2, 3])])

    def test_new_offset_and_removed_member(self):
        self.assertEqual(self.diff("e->entry_number == 9", "half(p+0X640) != 12u"),
                         [(("+0x640", "!=", 12), 1, [1]), (("entry_number", "==", 9), -1, [])])

    def test_inventory_counts_repeated_sites_and_skips_empty_files(self):
        sources = [("a.c", "if (a.room == 1 || b.room == 1) {}"),
                   ("b.inc", "half(p + 0x640) != 11 && a.entry_number == 4"),
                   ("c.h", "/* a.room == 1 */")]
        counts, files = runpy.run_path(str(SCRIPT))["inventory"](iter(sources), {"room", "entry_number"}, {0x640})
        self.assertEqual(counts, {"room": 2, "entry_number": 1, "+0x640": 1})
        self.assertEqual(files, {"a.c": 2, "b.inc": 2})

    def test_multiple_lines_and_dynamic_values(self):
        new = "/* one\n two */\n p->room\n != 2;\n a.room == b.room"
        self.assertEqual(self.diff("", new), [(("room", "!=", 2), 1, [3])])


if __name__ == "__main__":
    unittest.main()
