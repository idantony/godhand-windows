import runpy
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "review-shared-writes.py"
scan = runpy.run_path(str(SCRIPT))["repeated_writes"]


class SharedWrites(unittest.TestCase):
    def test_same_offsets_different_power_and_base(self):
        src = [
            ("a.c", "put(p+0x10,a); /* b\nb */\nput(p+20,word(p+20)+a); put_half(p+24,a);"),
            ("b.inc", "\nput(x + 16U,b);put(x+0x14,b);put_half(x+030,b);"),
        ]
        self.assertEqual(scan(src, {"put", "put_half"}, 3),
                         {(("put", 16), ("put", 20), ("put_half", 24)): [("a.c", 1), ("b.inc", 2)]})

    def test_stop_at_branch_call_or_owner_change(self):
        src = 'put(a+0,1); put(a+4,2);'
        for other in ('put(b+0,1);put(c+4,2);', 'put(a+0,1); if (x) put(a+4,2);',
                      'put(a+0,1); release(); put(a+4,2);', 'put(a+0,1);put_half(a+4,2);',
                      f'printf("{src}"); // {src}'):
            self.assertFalse(scan([("a.c", src), ("b.c", other)], {"put", "put_half"}, 2))

    def test_overlapping_windows_and_lines(self):
        src = "put(p+0,\n1);\nput(p+0,2);put(p+0,3);"
        self.assertEqual(scan([("a.c", src)], {"put"}, 2),
                         {(("put", 0), ("put", 0)): [("a.c", 1), ("a.c", 3)]})


if __name__ == "__main__":
    unittest.main()
