import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

if __package__:
    from .test_check_ordinary_save_reload import save_record
else:
    from test_check_ordinary_save_reload import save_record

SCRIPT = Path(__file__).resolve().parents[2] / "tools/plan-roulette-input.py"
SPEC = importlib.util.spec_from_file_location("roulette_plan", SCRIPT)
PLAN = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(PLAN)


class RoulettePlan(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.case = Path(temp.name) / "case"
        self.out = self.case.parent / "plan.json"
        name = "BASLUS-21503GODHD000"
        card = self.case / "profile" / name / name
        card.parent.mkdir(parents=True)
        card.write_bytes(save_record(0x103))
        self.tape = self.case / "segments-pad.txt"
        self.tape.write_text("".join(f"{i} 0 0 0 0 0 0 0 1\n" for i in range(4)))
        self.launch = dict(argv=["absent.exe", "absent.iso", "absent", "profile", "4",
                                 "--raw-r200-tape", str(self.tape)],
                           tape_sha256=PLAN.CPU.digest(self.tape),
                           card_before=PLAN.CPU.card_files(self.case / "profile"))
        self.comparison = dict(status="matched", from_tick=1, through_tick=1, raw_from_index=0,
                               matched=dict(raw=1, state=1), selected_fields="all JSON fields",
                               explicitly_ignored_fields=[])
        self.record()

    def record(self, room=0x103, change=None, extra=None, final_room=None, raw=None):
        def write(name, obj):
            path = self.case / name
            path.write_text(json.dumps(obj))
            return PLAN.CPU.digest(path)
        wheel = dict(mode=1, phase=3, tick=1, count=7, cursor=6, highlight=0, confirmed=-1,
                     pressed=0, choices=[14, 2, 7, 1, 3, 11, 23], disabled=[0]*7)
        if room == 0x103:
            wheel.update(command=-1, ui_resource_epoch=1)
        observations = {1: wheel, 2: dict(wheel, mode=2, tick=2)}
        observations[2].update(change or {})
        if extra:
            observations[3] = dict(observations[2], **extra)
        lines = []
        for i, row in enumerate(self.tape.read_text().splitlines()):
            lines.append("QA_R200_APPLIED " + (raw if raw and i == 0 else row))
            if i in observations:
                lines.append(f"QA_R{room:X}_ROULETTE " + json.dumps(observations[i]))
            state = dict(tick=i+1, phase=0, room=(final_room or room) if i == 3 else room,
                         state=4, frontier="00000000")
            lines.append("QA_NATIVE_STATE " + json.dumps(state))
        trace = self.case / "stderr.log"
        trace.write_text("\n".join(lines) + "\nCPU replay host cleanup complete\n")
        write("launch.json", self.launch)
        write("verification.json", dict(
            status="verified-prefix", applied_samples=4, terminal=state, host_cleanup={"status": "complete"},
            trace_sha256=PLAN.CPU.digest(trace), compared=self.comparison["matched"],
            comparison_sha256=write("comparison.json", self.comparison)))

    def test_idle_transition_preserves_prefix_and_exact_raw_indices(self):
        with patch.object(PLAN.CPU, "replay", side_effect=AssertionError("unexpected execution")):
            result = PLAN.prepare(self.case, 7, 140, self.out)
        self.assertEqual((result["through_tick"], result["tick_cap"], result["confirm_tick"]), (3, 152, 12))
        self.assertEqual(result["compared_through"], 1)
        rows = PLAN.CPU.parse_tape(self.tape.read_text())
        generated, end = PLAN.CPU.segment_samples(rows, 3, json.loads(self.out.read_bytes()))
        self.assertEqual(generated[:3], rows[:3])
        self.assertEqual([r[0] for r in generated if r[3] == -32767], [3, 7])
        self.assertEqual([r[0] for r in generated if r[1] == 4096], [11])
        self.assertEqual(end, 152)
        self.assertEqual(result["segments_sha256"], hashlib.sha256(self.out.read_bytes()).hexdigest())
        self.assertEqual(result["tape_sha256"], self.launch["tape_sha256"])

    def test_r100_initial_choice_without_tail(self):
        self.record(room=0x100)
        result = PLAN.prepare(self.case, 14, 0, self.out)
        self.assertEqual(result["tick_cap"], 4)
        self.assertEqual(json.loads(self.out.read_bytes()), {"segments": [{"frames": 1, "buttons": 4096}]})

    def reject(self, command=7, tail=1):
        with self.assertRaises(ValueError):
            PLAN.prepare(self.case, command, tail, self.out)
        self.assertFalse(self.out.exists())

    def test_reject_stale_conflicting_pressed_or_confirmed(self):
        for change in (dict(tick=1), dict(mode=3), dict(phase=1), dict(confirmed=7, command=7),
                       dict(command=7), dict(highlight=2), dict(ui_resource_epoch=2),
                       dict(pressed=2), dict(pressed=False), dict(count=6), dict(choices=[])):
            with self.subTest(change=change):
                self.record(change=change)
                self.reject()
        self.record(extra=dict(tick=3, mode=3, confirmed=7, command=7))
        self.reject()
        self.record(final_room=0x102)
        self.reject()

    def test_reject_bad_choices_and_bounds(self):
        self.reject(command=88)
        self.reject(tail=-1)
        self.reject(tail=100000)
        row = dict(tick=1828, cursor=2, highlight=0, count=3, choices=[14, 2, 7], disabled=[0, 0, 0])
        for bad in (dict(disabled=[0, 0, 1]), dict(disabled=[0, 1, 0]), dict(choices=[7, 2, 7]),
                    dict(disabled=[0, 0]), dict(choices=[1, True, 7]), dict(highlight=1)):
            with self.assertRaises(ValueError):
                PLAN.segments(dict(row, **bad), 7, 0)

    def test_reject_tampered_trace_comparison_input_and_rehashed_mismatch(self):
        for file in ("stderr.log", "comparison.json", "segments-pad.txt"):
            path = self.case / file
            old = path.read_bytes()
            path.write_bytes(old + b" ")
            self.reject()
            path.write_bytes(old)
        self.record(raw="0 512 0 0 0 0 0 0 1")
        self.reject()
        self.comparison["explicitly_ignored_fields"] = ["scene"]
        self.record()
        self.reject()

    def test_reject_non_neutral_tail_and_existing_destination(self):
        self.out.write_bytes(b"keep")
        with self.assertRaises(FileExistsError):
            PLAN.prepare(self.case, 7, 140, self.out)
        self.assertEqual(self.out.read_bytes(), b"keep")
        self.out = self.out.with_name("second.json")
        self.tape.write_text(self.tape.read_text().replace("\n3 0 ", "\n3 4096 "))
        self.launch["tape_sha256"] = PLAN.CPU.digest(self.tape)
        self.record()
        self.reject()


if __name__ == "__main__":
    unittest.main()
