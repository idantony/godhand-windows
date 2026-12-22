from pathlib import Path
import runpy
import tempfile
import unittest


prepare = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" /
                             "clip-checkpoint-input.py"))["prepare"]


class CheckpointInput(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.local, self.source, self.out = [Path(tmp.name) / x for x in ("local", "source", "out")]
        self.local.write_bytes(self.rows(7))
        self.source.write_bytes(self.rows(14))

    @staticmethod
    def rows(n):
        return b"".join(f"{i} -1 0 0 0 0 0 0 1\r\n".encode() for i in range(n))

    def clip(self, admission=(1, 6), ready=(3, 11)):
        return prepare(self.local, self.source, self.out, cap=6, admission=admission, ready=ready)

    def test_clips_only_local_tape(self):
        result = self.clip()
        self.assertEqual(result["required_source_rows"], 14)
        self.assertEqual(result["last_gameplay_source_tick"], 13)
        self.assertEqual(self.out.read_bytes(), self.rows(6))
        self.assertEqual(self.local.read_bytes(), self.rows(7))
        self.assertEqual(self.source.read_bytes(), self.rows(14))
        with self.assertRaises(FileExistsError):
            self.clip()

    def test_longer_construction_window(self):
        self.assertEqual(self.clip((0, 9), (5, 10))["required_source_rows"], 14)

    def test_rejects_short_disordered_and_malformed_input(self):
        for path in (self.local, self.source):
            data = path.read_bytes()
            for bad in (self.rows(5 if path == self.local else 13),
                        data.replace(b"3 -1", b"2 -1"), data.replace(b"3 -1", b"3 x"),
                        data.replace(b"3 -1", b"3")):
                path.write_bytes(bad)
                with self.assertRaises(ValueError):
                    self.clip()
                self.assertFalse(self.out.exists())
            path.write_bytes(data)

    def test_both_clocks_and_unused_source_tail_must_fit_host(self):
        def bounded(limit):
            return prepare(self.local, self.source, self.out, cap=6, admission=(1, 6),
                           ready=(3, 11), max_rows=limit)
        with self.assertRaisesRegex(ValueError, "requested local 6 and source 14"):
            bounded(13)
        self.source.write_bytes(self.rows(15))
        with self.assertRaisesRegex(ValueError, "Source tape exceeds 14"):
            bounded(14)
        self.assertFalse(self.out.exists())
        self.assertEqual(bounded(15)["required_source_rows"], 14)

    def test_rejects_bad_anchors(self):
        for ready in ((6, 12), (0, 6), (3, 5)):
            with self.assertRaises(ValueError):
                self.clip(ready=ready)
        self.assertFalse(self.out.exists())
