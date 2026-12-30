import runpy
import unittest
from pathlib import Path

script = Path(__file__).resolve().parent.parent / "scripts" / "review-repeated-tables.py"
lib = runpy.run_path(str(script))
repeated = lib["repeated"]
shared_runs = lib["shared_runs"]


class RepeatedTables(unittest.TestCase):
    def test_order_and_weights(self):
        a = "static const unsigned vector[] = {0x08u, 8, /* same */ 10, 024,};"
        b = "// ignored\nunsigned other[4] = {8, 8, 10L, 20};"
        c = "unsigned wrong[] = {8, 10, 8, 20};"
        result = repeated([("b.c", b), ("a.h", a), ("c.inc", c)], 4)
        self.assertEqual(result, [((8, 8, 10, 20), [("a.h", 1, "vector"), ("b.c", 2, "other")])])

    def test_excludes_incomplete_or_nonliteral_arrays(self):
        samples = [
            "/* int a[]={1,2,3}; */", '"int a[]={1,2,3};"', "int a[]={1,U,3};",
            "int a[]={2,2,2};", "int a[]={1,2};", "int a[]={1+1,2,3};",
            "int a[]={1,2,3,,};", 'int a[]={1,2,"",3};', "int a[]={01,09,03};",
        ]
        for text in samples:
            with self.subTest(text=text):
                self.assertEqual(repeated([("x.c", text), ("y.c", text)], 3), [])

    def test_ranks_by_copy_count(self):
        sample = "int a[] = {2,1};\nint b[] = {1,2,3};\n"
        result = repeated([("b", sample), ("a", sample), ("c", "int v[] = {2,1};")], 2)
        self.assertEqual([v for v, _ in result], [(2, 1), (1, 2, 3)])

    def test_mixed_declarators_and_offsets(self):
        a = "short attack[] = {0x10, 0x20, 0x20, 0x30}, grabs[] = {1, 2};"
        b = "short sound[] = {3, 16, 32, 32, 48, 64};"
        self.assertEqual(shared_runs([("b", b), ("a", a)], 3),
                         [((16, 32, 32, 48), [("a", 1, "attack[0:4]"), ("b", 1, "sound[1:5]")])])
        self.assertEqual(repeated([("a", a), ("b", "int r[]={16,32,32,48};")], 3)[0][1][0],
                         ("a", 1, "attack"))

    def test_run_requires_distinct_directories(self):
        one = "int a[] = {1,2,3,1,2,3};"
        self.assertEqual(shared_runs([("a", one), ("b", one)], 3), [])
        self.assertEqual(shared_runs([("a", one), ("b", "int b[]={1,3,2};")], 3), [])
        self.assertEqual(shared_runs([("a", "int a[]={1,1,1}; int b[]={1,1,1,2};")], 3), [])

    def test_shared_prefix_and_following_group(self):
        sample = "int a[]={1,2,3,4}; int b[]={1,2,3,5}; int c[]={9,2,3,4};"
        self.assertEqual([v for v, _ in shared_runs([("f", sample)], 3)], [(1, 2, 3), (2, 3, 4)])

    def test_run_after_constant_window(self):
        sample = "int a[]={4,4,4,7,9}; int b[]={4,4,4,7,9,1};"
        self.assertEqual([v for v, _ in shared_runs([("f", sample)], 3)], [(4, 4, 7, 9)])
        with self.assertRaises(ValueError):
            shared_runs([], 1)

    def test_longer_run_shared_by_fewer_tables(self):
        sample = "int a[]={7,1,2,3}; int b[]={7,1,2,3,5}; int c[]={7,1,2,4};"
        self.assertEqual([v for v, _ in shared_runs([("f", sample)], 3)], [(7, 1, 2), (1, 2, 3)])
