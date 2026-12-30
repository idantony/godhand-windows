"""Exercise temporary overlay scope without requiring a compiler."""
import hashlib
import json
from pathlib import Path
import runpy
from tempfile import TemporaryDirectory
import unittest


tools = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts/clang-preview.py"))
preview = tools["preview_overlay"]
read_build_input = tools["read_build_input"]


class OverlayTests(unittest.TestCase):
    def setUp(self):
        root = TemporaryDirectory()
        self.addCleanup(root.cleanup)
        self.base = Path(root.name).resolve()
        self.work = self.base / "scratch"
        self.work.mkdir()
        (self.base / "input.c").write_bytes(b"source")

    def test_pinned_inputs_survive_a_parallel_build(self):
        library = self.work / "native.a"
        library.write_bytes(b"original")
        row = {"path": str(library), "size": 8, "sha256": hashlib.sha256(b"original").hexdigest()}
        pinned = read_build_input(self.work, row)
        library.write_bytes(b"modified")
        self.assertEqual(pinned, b"original")
        with self.assertRaisesRegex(ValueError, "changed"):
            read_build_input(self.work, row)

    def test_link_input_scope_and_size(self):
        response = self.work / "link.rsp"
        response.write_bytes(b"source")
        row = {"path": response.name, "size": 6, "sha256": hashlib.sha256(b"source").hexdigest()}
        self.assertEqual(read_build_input(self.work, row), b"source")
        with self.assertRaises(ValueError):
            read_build_input(self.work, dict(row, size=5))
        with self.assertRaises(ValueError):
            read_build_input(self.work, dict(row, path="../input.c"))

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
