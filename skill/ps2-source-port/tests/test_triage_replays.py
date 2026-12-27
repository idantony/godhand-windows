import json
from pathlib import Path
import runpy
from tempfile import TemporaryDirectory
import unittest

TRIAGE = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "triage-replays.py"))


class Triage(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.directory = Path(temp.name)

    def run_files(self, name, window=False, **more):
        path = self.directory / name
        path.mkdir()
        result = dict(ticks=21, room="0201", frontier="00000000")
        result.update(more)
        (path / "stdout.log").write_text("setup\n" + json.dumps(result) + "\n\n")
        if window:
            report = dict(terminal=dict(result, exit_code=3), verified=False, errors={},
                          sound_matches=False, images=[dict(nonblack=False)])
            (path / "verification.json").write_text(json.dumps(report))
        else:
            report = dict(code=3, pins_unchanged=True, last=dict(tick=21, room=513, frontier=result["frontier"]))
            (path / "receipt.json").write_text(json.dumps(report))
        return path

    def test_world_stop_survives_successful_gameplay(self):
        path = self.run_files("draw", True, world_frontier="0014b9a0")
        case = TRIAGE["inspect_run"](path)
        self.assertEqual(case["status"], "world_frontier/0014B9A0")
        self.assertIn("sound", case["issues"])

    def test_review_and_cap_differ(self):
        paths = [self.run_files("cpu"), self.run_files("window", True)]
        self.assertEqual([g["status"] for g in TRIAGE["groups"](paths)], ["cap", "review"])

    def test_same_pc_grouped(self):
        paths = [self.run_files(k, frontier="0023B968") for k in ("two", "one")]
        self.assertEqual([row["case"] for row in TRIAGE["groups"](paths)[0]["cases"]], ["one", "two"])

    def long_run(self, name, **extra):
        path = self.run_files(name)
        receipt = dict(code=3, pins_unchanged=True)
        summary = dict(receipt=receipt, last_state=dict(tick=21, room=513, frontier="00000000"),
                       input_validation=dict(all_exact=True), prefix=dict(last_tick=12, identical=True))
        summary.update(extra)
        (path / "receipt.json").write_text(json.dumps(receipt))
        (path / "compact-result.json").write_text(json.dumps(summary))
        return path

    def test_long_run_needs_no_full_trace(self):
        self.assertEqual(TRIAGE["inspect_run"](self.long_run("matched"))["status"], "cap")

    def test_short_prefix_and_sound_report(self):
        path = self.long_run("early", prefix=dict(last_tick=32, identical=False),
                             sound_exit_error="device-unready")
        row = TRIAGE["inspect_run"](path)
        self.assertEqual(row["issues"], ["short-prefix", "sound-exit"])
        self.assertEqual(row["status"], "review")

    def test_long_input_mismatch(self):
        path = self.long_run("bad", prefix=dict(last_tick=12, identical=False),
                             input_validation=dict(all_exact=False))
        self.assertEqual(TRIAGE["inspect_run"](path)["issues"], ["input", "prefix"])

    def test_stale_long_receipt(self):
        path = self.long_run("stale", receipt=dict(code=4, pins_unchanged=True))
        with self.assertRaisesRegex(ValueError, "stale compact result"):
            TRIAGE["inspect_run"](path)

    def test_mismatched_tick(self):
        with self.assertRaises(ValueError):
            TRIAGE["inspect_run"](self.run_files("partial", ticks=22))
