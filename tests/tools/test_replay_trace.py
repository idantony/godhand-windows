import importlib.util
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch


tool = Path(__file__).resolve().parents[2] / "tools/replay_trace.py"
spec = importlib.util.spec_from_file_location("replay_trace", tool)
trace = importlib.util.module_from_spec(spec)
spec.loader.exec_module(trace)


class TraceStorageTests(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = Path(folder.name) / "stderr.log"

    def test_child_writes_while_verifier_reads(self):
        with trace.new_log(self.path) as stream:
            with self.path.open("rb") as reader:
                for n in (1, 2):
                    subprocess.run([sys.executable, "-B", "-c",
                                    "import sys; sys.stderr.buffer.write(b'x' * 131072)"],
                                   stderr=stream, check=True)
                    self.assertEqual(reader.read(), b"x" * 131072)
                    self.assertEqual(reader.tell(), 131072 * n)
        self.assertEqual(self.path.read_bytes(), b"x" * 262144)

    def test_cannot_replace_existing_evidence(self):
        self.path.write_bytes(b"untouched")
        with self.assertRaises(FileExistsError), trace.new_log(self.path):
            self.fail("reopened an existing log")
        self.assertEqual(self.path.read_bytes(), b"untouched")

    @unittest.skipUnless(os.name == "nt", "Windows compression only")
    def test_storage_failure_keeps_log(self):
        with patch.object(trace, "_compress_windows_file", side_effect=OSError) as request:
            with trace.new_log(self.path) as stream:
                request.assert_called_once_with(stream)
                stream.write(b"ok")
        self.assertEqual(self.path.read_bytes(), b"ok")

    def test_write_error_propagates_and_closes_file(self):
        with self.assertRaisesRegex(OSError, "write failed"):
            with trace.new_log(self.path) as stream:
                raise OSError("write failed")
        self.assertTrue(stream.closed)


if __name__ == "__main__":
    unittest.main()
