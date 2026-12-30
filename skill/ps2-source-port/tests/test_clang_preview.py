"""Exercise temporary overlay scope without requiring a compiler."""
import json
from pathlib import Path
import runpy
from tempfile import TemporaryDirectory
import unittest


preview = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts/clang-preview.py"))["preview_overlay"]


class OverlayTests(unittest.TestCase):
    def setUp(self):
        root = TemporaryDirectory()
        self.addCleanup(root.cleanup)
        self.base = Path(root.name).resolve()
        self.work = self.base / "scratch"
        self.work.mkdir()
        (self.base / "input.c").write_bytes(b"source")

    def test_contents_and_cleanup(self):
        with preview(self.base, self.work, {"input.c": "edit", "new.inc": b"header"}) as p:
            doc = json.loads(p.read_text(encoding="utf-8"))
            self.assertFalse(doc["use-external-names"])
            self.assertEqual([Path(f["external-contents"]).read_bytes() for f in doc["roots"]],
                             [b"edit", b"header"])
            self.assertEqual((self.base / "input.c").read_bytes(), b"source")
            self.assertFalse((self.base / "new.inc").exists())
        self.assertEqual(list(self.work.iterdir()), [])

    def test_rejected_paths_and_failure_cleanup(self):
        for key in ("../escape.c", "sub/../../other.h", "file.bin", str(self.base / "input.c")):
            with self.subTest(key=key), self.assertRaises(ValueError):
                with preview(self.base, self.work, {key: "bad"}):
                    self.fail("invalid path accepted")
        with self.assertRaises(RuntimeError):
            with preview(self.base, self.work, {"input.c": b"edit"}):
                raise RuntimeError("compile failed")
        self.assertEqual(list(self.work.iterdir()), [])


if __name__ == "__main__":
    unittest.main()
