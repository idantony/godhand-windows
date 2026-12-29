import runpy
import unittest
from pathlib import Path

script = Path(__file__).resolve().parent.parent / "scripts" / "review-repeated-tables.py"
repeated = runpy.run_path(str(script))["repeated"]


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
