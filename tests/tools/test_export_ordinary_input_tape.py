import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[2] / "tools/export-ordinary-input-tape.py"
SPEC = importlib.util.spec_from_file_location("ordinary_input_tape", SCRIPT)
tool = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(tool)


def controls():
    return dict(synthetic=False, focused=1, connected=1, analog_valid=1,
                digital=0, wire=[128] * 4, axes=[0] * 4, held=0, pressed=0, released=0)


class OrdinaryInputTape(unittest.TestCase):
    def test_every_wire_byte_round_trips_through_axis_quantization(self):
        for wire in range(256):
            c = controls()
            c["wire"] = [wire, 255-wire, (wire+19) % 256, (wire+93) % 256]
            _, lx, ly, rx, ry, _, _, _ = tool.sample(c)
            self.assertEqual(c["wire"], [(rx+32768) >> 8, (min(32767, -ry)+32768) >> 8,
                                         (lx+32768) >> 8, (min(32767, -ly)+32768) >> 8])

    def test_physical_buttons_and_digital_triggers(self):
        # Raw button bits, in ascending order, map to the default adapter's XInput values.
        expected = [0, 0, 256, 512, 32768, 8192, 4096, 16384,
                    32, 64, 128, 16, 1, 8, 2, 4]
        for i, buttons in enumerate(expected):
            c = dict(controls(), digital=1 << i)
            out = tool.sample(c)
            self.assertEqual((out[0], out[5], out[6]), (buttons, 255*(i == 0), 255*(i == 1)))

    def test_capture_fails_closed_on_incomplete_input(self):
        for changes in (dict(wire=[0]*3), dict(digital=True), dict(connected=2), dict(synthetic=True),
                        dict(focused=0, digital=64), dict(connected=0, wire=[0]*4)):
            with self.assertRaises(ValueError):
                tool.sample(dict(controls(), **changes))
        c = controls()
        del c["wire"]
        with self.assertRaisesRegex(ValueError, "predates"):
            tool.sample(c)

    def test_window_with_an_actual_frontier_can_be_exported_and_pinned(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            c = dict(controls(), focused=0)
            end = dict(ticks=1, frontier="002CBF78", synthetic_input=False, hidden=False,
                       prefix_mode=False, exit_code=4, scene_frames_presented=0)
            row = dict(tick=1, host_phase=1, room=256, game_state=4, rng=[6, 7], scene_presents=0,
                       scene_serial=5, frontier=end["frontier"], input=c,
                       title=dict.fromkeys(("live", "mode", "phase", "subphase", "timer", "selection"), 0),
                       card=dict.fromkeys(("phase", "subphase", "load_mode", "load_phase", "present_mask"), 0),
                       player=dict(hp=78, updates=9, state_entry=8, state=[1, 2, 3], position_bits=[4, 5, 6]))
            exe = root / "game.exe"
            exe.write_bytes(b"test")
            log = root / "stderr.log"
            log.write_bytes(("NATIVE_INPUT " + json.dumps(row) + "\n").encode("ascii"))
            stdout = root / "stdout.log"
            stdout.write_text(json.dumps(end), encoding="ascii")
            proc = dict(argv=[str(exe)], returncode=4, trace_rows=1,
                        profile_existed_before=False, profile_before={}, profile_after={})
            for path, key in ((exe, "exe"), (log, "stderr.log"), (stdout, "stdout.log")):
                proc[key + "_sha256"] = hashlib.sha256(path.read_bytes()).hexdigest()
            manifest = root / "process.json"
            manifest.write_text(json.dumps(proc), encoding="ascii")
            receipt = tool.export(manifest, root / "out")
            self.assertEqual(receipt["source_frontier"], end["frontier"])
            pair = (root / "out/comparison-reference.log").read_text().splitlines()
            self.assertEqual((root / "out/window-port.txt").read_text(), "0 0 1\n")
            self.assertEqual(pair[0], "QA_R200_APPLIED 0 0 0 0 0 0 0 0 1")
            state = json.loads(pair[1].split(" ", 1)[1])
            self.assertEqual(state["player"], [78, 9, 8, 1, 2, 3])
            self.assertEqual(state["rng"], [6, 7])
            log.write_bytes(b"changed")
            with self.assertRaisesRegex(ValueError, "SHA-256"):
                tool.export(manifest, root / "tampered")
            self.assertFalse((root / "tampered").exists())
