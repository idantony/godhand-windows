"""Use the same room checks for raw and archived controller replays."""
import gzip
import hashlib
import json
from pathlib import Path
import runpy
import tempfile
import unittest


CHECK = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "check-room-window.py"))


class ArchiveTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = Path(folder.name) / "stderr.full.log.gz"
        self.raw = b"".join(
            b"QA_NATIVE_STATE " + json.dumps(dict(tick=i, room=room, state=state, phase=0,
                                                  frontier="00000000")).encode() + b"\r\n"
            for i, (room, state) in enumerate([(1, 3), (1, 4), (1, 5), (2, 3), (2, 4)], 1)
        ) + b"unrelated record\n"
        self.path.write_bytes(gzip.compress(self.raw))
        self.receipt = self.path.with_name("stderr-archive.json")
        self.receipt.write_text(json.dumps(dict(original_bytes=len(self.raw),
                                                sha256=hashlib.sha256(self.raw).hexdigest())))

    def check(self, path):
        return CHECK["check_handoffs"](CHECK["replay_lines"](path), [1, 2], 5, None, final_updates=1)

    def test_same_handoff(self):
        raw = self.path.with_name("stderr.log")
        raw.write_bytes(self.raw)
        self.assertEqual(self.check(raw), self.check(self.path))
        self.assertEqual(self.check(self.path)["final_updates"], 1)

    def test_modified_non_state_record(self):
        self.path.write_bytes(gzip.compress(self.raw.replace(b"unrelated", b"different")))
        with self.assertRaisesRegex(ValueError, "archive"):
            self.check(self.path)

    def test_missing_receipt(self):
        self.receipt.unlink()
        with self.assertRaises(FileNotFoundError):
            self.check(self.path)

    def test_truncated_archive(self):
        self.path.write_bytes(self.path.read_bytes()[:-4])
        with self.assertRaises(EOFError):
            self.check(self.path)
