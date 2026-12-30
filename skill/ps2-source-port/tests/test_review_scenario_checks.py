import argparse
import contextlib
import io
import runpy
import sys
from unittest import mock
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "review-scenario-checks.py"
changes = runpy.run_path(str(SCRIPT))["changes"]


class ScenarioChecks(unittest.TestCase):
    def test_shared_calls_keep_larger_family_and_collapse_redundant_prefix(self):
        find = runpy.run_path(str(SCRIPT))["shared_calls"]
        a, b, c = "clear_00123456", "run_00234567", "next_00345678"
        calls = f"{a}(); read(unit); {b}(); {c}();"
        src = f"void one(){{{calls}{calls}}}\nvoid two(){{{calls}}}"
        rows = list(find([("one.c", src)]))
        self.assertEqual([(seq, len(sites)) for seq, sites in rows], [((a, b, c), 2)])
        extra = f"void third(){{{a}(); {b}();}}"
        rows = list(find([("one.c", src), ("extra.inc", extra)]))
        self.assertEqual([(seq, len(sites)) for seq, sites in rows],
                         [((a, b), 3), ((a, b, c), 2)])
        self.assertEqual(rows[0][1][0], ("extra.inc", 1, "third"))

    def test_shared_calls_skip_single_function_repetition_and_quoted_names(self):
        find = runpy.run_path(str(SCRIPT))["shared_calls"]
        src = """
void a(){x_00100000(); y_00100004(); x_00100000(); y_00100004();}
void b(){puts("x_00100000(); y_00100004();"); /* x_00100000(); y_00100004(); */ }
void c(){x_00100000(); x_00100000(); helper_123();}
void d(){x_00100000(); x_00100000(); helper_123();}
"""
        self.assertEqual(list(find([("x.c", src)])), [])

    def test_room_callers_rank_calls_inside_each_function(self):
        src = r'''#define MACRO(x) \
  gh_r100_alias(x)
int r711_name(int x);
static int
r711_name(int x) {
  if (x) { gh_r802_step(); r510_pick(x); } // r300_no(x)
  r510_pick(x); gh_r510_other(); puts("r500_fake()");
}
int b(void) { return a_r00A_wait() + r00a_timer(); }
int other(void) { return r0020_suffix() + other500(x); }'''
        rows = list(runpy.run_path(str(SCRIPT))["room_callers"]([("path.inc", src)]))
        self.assertEqual(rows, [(2, 3, 4, "path.inc", 5, "r711_name"), (1, 2, 2, "path.inc", 9, "b")])

    def test_room_callers_cli(self):
        ns = runpy.run_path(str(SCRIPT))
        src = "int one(){ r600_one(); } int two(){ gh_r001_other(); r004_more(); }"
        output = io.StringIO()
        with mock.patch.dict(ns["main"].__globals__, {"git": lambda *_: b"0123456789abcdef",
                             "sources_at": lambda *_: [("motion.c", src)]}), \
             mock.patch.object(sys, "argv", [str(SCRIPT), "HEAD", "--room-callers", "--top", "1"]), \
             contextlib.redirect_stdout(output):
            ns["main"]()
        self.assertIn("motion.c:1 two", output.getvalue())
        self.assertNotIn("one", output.getvalue())

    def test_combined_ranking_preserves_function_boundaries(self):
        src = """#define SKIP(x) (x->room==8)
int one(void) { if (a->room == 1) { gh_r100_go(); gh_r100_go(); } }
int two(void) { return stamp==3 || rd(p+0x640)!=5 || r200_idle(); }
int three(void) { puts("r100_test() a->room==7"); /* r300_x(); */ }
int four(void) { return info.entry_number == 9; }"""
        rank = runpy.run_path(str(SCRIPT))["ranked_functions"]
        rows = list(rank([("a.c", src)], {"room", "entry_number"}, {0x640}, {"stamp"}))
        self.assertEqual(rows, [(3, 1, 2, 1, "a.c", 2, "one"),
                                (3, 2, 1, 1, "a.c", 3, "two"),
                                (1, 1, 0, 0, "a.c", 5, "four")])

    def test_function_ranking_cli(self):
        ns = runpy.run_path(str(SCRIPT))
        src = "int one(){ r600_one(); } int two(){ if (room==3) r004_more(); }"
        output = io.StringIO()
        with mock.patch.dict(ns["main"].__globals__, {"git": lambda *_: b"0123456789abcdef",
                             "sources_at": lambda *_: [("motion.c", src)]}), \
             mock.patch.object(sys, "argv", [str(SCRIPT), "HEAD", "--functions",
                                             "--local", "room", "--top", "1"]), \
             contextlib.redirect_stdout(output):
            ns["main"]()
        self.assertIn("motion.c:1 two", output.getvalue())
        self.assertNotIn("one", output.getvalue())

    def test_function_delta_tracks_moves_repeats_and_equal_count_replacements(self):
        compare = runpy.run_path(str(SCRIPT))["function_delta"]
        old = ("int walk(){r001_start(); r001_start(); if(room==1) go();}"
               "int same(){if (a.room==1) ok();} int turn(){r102_test();}")
        new = ("/* r103_skip(); */\nint walk(){go();}"
               "int helper(){r001_start();} int same(){if (a.room==0x1) ok();}"
               "int turn(){r101_test();}")
        self.assertEqual(list(compare("a.c", old, new, {"room"}, set(), {"room"})), [
            (1, 0, "a.c", "helper", (0, 0), (0, 1)),
            (1, 1, "a.c", "turn", (0, 1), (0, 1)),
            (0, 3, "a.c", "walk", (1, 2), (0, 0)),
        ])

    def test_function_delta_cli_includes_added_and_removed_files(self):
        ns = runpy.run_path(str(SCRIPT))
        def git(op, *args):
            if op == "rev-parse":
                return b"0123456789abcdef"
            if op == "diff":
                return b"D\0old.inc\0A\0new.c\0"
            self.assertEqual(op, "show")
            return b"int run(){r002_now();}" if args[-1].endswith("new.c") else b"int old(){r003_old();}"
        output = io.StringIO()
        with mock.patch.dict(ns["main"].__globals__, {"git": git}), \
             mock.patch.object(sys, "argv", [str(SCRIPT), "HEAD~1", "HEAD", "--function-delta"]), \
             contextlib.redirect_stdout(output):
            ns["main"]()
        self.assertIn("functions changed 2", output.getvalue())
        self.assertIn("old.inc old", output.getvalue())
        self.assertIn("new.c run", output.getvalue())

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


    def test_locals_opt_in_exact_names_and_distinct_members(self):
        src = "room == 1; stamp != 2; room2 == 3; showroom == 4; a.room == 5; b -> room != 6;"
        ns = runpy.run_path(str(SCRIPT))
        self.assertEqual(list(ns["checks"](src, set(), set())), [])
        self.assertEqual(list(ns["checks"](src, {"room"}, set(), {"room", "stamp"})),
                         [(("room", "==", 5), 1), (("room", "!=", 6), 1),
                          (("local:room", "==", 1), 1), (("local:stamp", "!=", 2), 1)])

    def test_locals_comments_strings_spacing_and_original_lines(self):
        src = ('/* room == 8 */\n"room != 9"; \'stamp == 3\'; // room == 10\n'
               'a . /* hidden */ room == 11; b -> \n room != 12;\n'
               'room /* gap */\n == 0x10u; stamp\t!=\t020; other == 4;\n'
               'room == 1.5; room == variable; ns::room == 13;')
        ns = runpy.run_path(str(SCRIPT))
        self.assertEqual(list(ns["checks"](src, set(), set(), {"room", "stamp"})),
                         [(("local:room", "==", 16), 5), (("local:stamp", "!=", 16), 6)])

    def test_locals_c_line_splicing_precedes_lexing(self):
        join = "\\" + "\n"
        src = ('ro' + join + 'om == 0x' + join + '10;\n'
               'a -' + join + '> room == 7;\n'
               '// hidden ' + join + 'room == 8;\n'
               '"hidden ' + join + 'room == 9";\n'
               'stamp' + join + ' != 02;')
        ns = runpy.run_path(str(SCRIPT))
        self.assertEqual(list(ns["checks"](src, {"room"}, set(), {"room", "stamp"})),
                         [(("local:room", "==", 16), 1), (("local:stamp", "!=", 2), 10)])

    def test_local_identifier_validation_and_crlf_splicing(self):
        ns = runpy.run_path(str(SCRIPT))
        self.assertEqual(ns["identifier"]("stamp"), "stamp")
        for name in ("a.room", "room,stamp", "room-name", "1room", ""):
            with self.assertRaises(argparse.ArgumentTypeError):
                ns["identifier"](name)
        src = "ro" + "\\" + "\r\n" + "om != 2;"
        self.assertEqual(list(ns["checks"](src, set(), set(), ["room", "room"])),
                         [(("local:room", "!=", 2), 1)])

    def test_local_diff_and_inventory(self):
        ns = runpy.run_path(str(SCRIPT))
        self.assertEqual(list(ns["changes"]("room == 16", "room == 0x10; stamp != 2", set(), set(), {"room", "stamp"})),
                         [(("local:stamp", "!=", 2), 1, [1])])
        counts, files = ns["inventory"]([("a.c", "a.room == 1; room == 2; stamp != 3")], {"room"}, set(), {"room", "stamp"})
        self.assertEqual(counts, {"room": 1, "local:room": 1, "local:stamp": 1})
        self.assertEqual(files, {"a.c": 3})

    def test_cli_repeatable_locals_inventory_and_diff(self):
        ns = runpy.run_path(str(SCRIPT))
        scope = ns["main"].__globals__
        for mode in ([], ["--inventory"]):
            def fake_git(*args):
                if args[0] == "rev-parse":
                    return b"abcdef123456\n"
                if args[0] == "diff":
                    return b"A\0a.c\0"
                return b"a.room == 1; room == 2; stamp != 3"
            output = io.StringIO()
            with mock.patch.dict(scope, {"git": fake_git, "sources_at": lambda *_: [("a.c", "a.room == 1; room == 2; stamp != 3")]}), \
                 mock.patch.object(sys, "argv", [str(SCRIPT), "HEAD", "--local", "room", "--local", "stamp"] + mode), \
                 contextlib.redirect_stdout(output):
                ns["main"]()
            self.assertIn("local:room", output.getvalue())
            self.assertIn("local:stamp", output.getvalue())
            self.assertIn("3", output.getvalue())


if __name__ == "__main__":
    unittest.main()
