"""Check receipt compatibility and binding a readback to its presented scene."""
import contextlib
import hashlib
import io
import json
from pathlib import Path
from runpy import run_path
import sys
import tempfile
import unittest
from unittest.mock import patch

PROJECT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT / "tools"))
from workspace_paths import work_root

VERIFY = run_path(str(PROJECT / "skill/ps2-source-port/scripts/verify-presented-replay.py"))


def trace(scene=6, width=2, height=1):
    return [
        b'QA_WORLD_CAPTURE {"scene_serial":5,"world_bytes":8,"presentation_tracking":true}\n',
        b"QA scene capture: frame5, 2x1 rawRGBA\n",
        b"QA_CAPTURE_PRESENTED 5\n",
        f'QA_WORLD_CAPTURE {{"scene_serial":{scene},"world_bytes":8,"presentation_tracking":true}}\n'.encode(),
        f"QA scene capture: frame{scene}, {width}x{height} rawRGBA\n".encode(),
        f"QA_CAPTURE_PRESENTED {scene}\n".encode(),
    ]


class PresentedReplayTests(unittest.TestCase):
    def test_series_and_base_capture(self):
        check = VERIFY["check_presented_capture"]
        argv = ["game.exe", "--qa-capture", "frame.rgba"]
        check(iter(trace()), argv, "frame.scene-6.rgba", 6, 2, 1)
        check(iter(trace()), argv, "frame.rgba", 5, 2, 1)

    def test_wrong_scene_filename_and_dimensions(self):
        check = VERIFY["check_presented_capture"]
        argv = ["game.exe", "--qa-capture", "frame.rgba"]
        for capture, scene, rows in (
                ("frame.scene-5.rgba", 6, trace()),
                ("frame.rgba", 6, trace()),
                ("frame.scene-5.rgba", 5, trace()),
                ("frame.scene-6.rgba", 6, trace(width=1, height=2)),
                ("frame.scene-6.rgba", 6, trace()[:-1])):
            with self.subTest(capture=capture, scene=scene), self.assertRaises(ValueError):
                check(iter(rows), argv, capture, scene, 2, 1)

    def test_missing_world_readback_is_rejected(self):
        rows = [line for line in trace() if not line.startswith(b"QA_WORLD_CAPTURE ")]
        with self.assertRaises(ValueError):
            VERIFY["check_presented_capture"](iter(rows), ["--qa-capture", "frame.rgba"],
                                               "frame.scene-6.rgba", 6, 2, 1)

    def test_legacy_and_current_receipts(self):
        scratch = work_root(PROJECT) / "builds/test-tools/checks/receipt-verifier"
        scratch.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=scratch) as directory:
            run = Path(directory)
            capture = run / "frame.scene-6.rgba"
            capture.write_bytes(bytes(range(8)))
            log = run / "replay.stderr.log"
            log.write_bytes(b"QA_TEST value=7 tick=5\n" + b"".join(trace()))
            report = {"outputs": {p.name: hashlib.sha256(p.read_bytes()).hexdigest() for p in (capture, log)}}
            for name in ("process.json", "verification.json"):
                if name == "verification.json":
                    report.update(argv=["--qa-capture", "frame.rgba"], prefix_expected=3, prefix_matched=3)
                receipt = run / name
                receipt.write_text(json.dumps(report))
                common = ["verify", str(run), "--receipt-sha256", hashlib.sha256(receipt.read_bytes()).hexdigest(),
                          "--capture", capture.name, "--width", "2", "--height", "1"]
                options = ["--expect", "QA_TEST value=7 @5"] if name == "process.json" else [
                    "--receipt", name, "--presented-scene", "6"]
                with patch.object(sys, "argv", common + options), contextlib.redirect_stdout(io.StringIO()):
                    VERIFY["main"]()
            report["prefix_matched"] = 2
            receipt.write_text(json.dumps(report))
            common[common.index("--receipt-sha256") + 1] = hashlib.sha256(receipt.read_bytes()).hexdigest()
            with patch.object(sys, "argv", common + options), contextlib.redirect_stderr(io.StringIO()):
                with self.assertRaises(SystemExit):
                    VERIFY["main"]()


if __name__ == "__main__":
    unittest.main()
