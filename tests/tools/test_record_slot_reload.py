import importlib.util
import json
import os
from pathlib import Path
import shutil
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

if __package__:
    from .test_check_ordinary_save_reload import save_record
else:
    from test_check_ordinary_save_reload import save_record

TOOLS = Path(__file__).resolve().parents[2] / "tools"
SPEC = importlib.util.spec_from_file_location("record_slot_reload", TOOLS / "record-slot-reload.py")
reload = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(reload)
cpu = reload.cpu
POLLS = list(range(91))


def put(directory, number, room):
    name = f"BASLUS-21503GODHD{number:03d}"
    slot = directory / name
    slot.mkdir(parents=True)
    (slot / name).write_bytes(save_record(room))
    (slot / "icon.sys").write_bytes(b"i")
    (slot / "godh0.ico").write_bytes(b"o")


def trace(rows):
    lines = ["QA_MOVIE0_READ_POLLS " + json.dumps(POLLS)]
    for row in rows:
        lines.extend([f"QA_R200_APPLIED {row['tick'] - 1} 0 0 0 0 0 0 0 1", "QA_NATIVE_STATE " + json.dumps(row)])
    return ("\n".join(lines) + "\nCPU replay host cleanup complete\n").encode()


def receipt(directory, rows, count, baseline, **extra):
    matched = dict(raw=count, state=count)
    reload.write(directory / "comparison.json", dict(status="matched", from_tick=1, through_tick=count,
                 matched=matched, raw_from_index=0, selected_fields="all JSON fields",
                 explicitly_ignored_fields=[], baseline_sha256=baseline))
    reload.write(directory / "verification.json", dict(status="verified-prefix", compared=matched,
                 terminal=rows[-1], applied_samples=len(rows), host_cleanup={"status": "complete"},
                 trace_sha256=cpu.digest(directory / "stderr.log"),
                 comparison_sha256=cpu.digest(directory / "comparison.json"), **extra))


class ReloadTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name).resolve()
        w = root / "writer"
        self.source = w / "written-profile"
        put(w / "profile", 0, 0x103)
        shutil.copytree(w / "profile", self.source)
        put(self.source, 1, 0x105)
        self.args = SimpleNamespace(writer=w, destination=root / "new", receipt=root / "receipt.json",
                                    slot=1, ticks=9, room=0x105, hp=32, sound_through_tick=3, observe_from=None)
        self.trial = self.args.destination / "baseline"
        self.exe = root / "probe-startup-cpu.exe"
        self.exe.write_bytes(b"not executable")
        reload.write(self.args.receipt, dict(archived_executable=str(self.exe), target="startup-cpu-qa",
                     report_fresh=True, returncode=0, executable_sha256=cpu.digest(self.exe)))
        self.rows = []
        for tick, phase in enumerate([0, 0, 1, 2, 3, 4, 5, 5, 5], 1):
            self.rows.append(dict(tick=tick, room=0x20 if tick < 8 else 0x105, phase=0, frontier="00000000",
                                  state=0 if tick == 1 else 3 if tick == 8 else 4, scene=tick,
                                  title=[1, 3, 2] if tick == 2 else [0, 0, 0], player=[32 if tick == 9 else 0],
                                  card=[0, 0, int(bool(phase)), phase, 3 if phase else 0]))
        rows = self.rows + [dict(tick=10+i, card=[14, i, 0, 0, 1+2*i], phase=0, frontier="00000000")
                            for i in range(2)]
        before = cpu.card_files(w / "profile")
        saved = cpu.verify_written_slot(before, self.source, 1, rows)
        (w / "stderr.log").write_bytes(trace(rows))
        receipt(w, rows, 9, "a"*64, slot_write=saved)
        polls = w / "movie0-polls.txt"
        polls.write_bytes("".join(f"{i}\n" for i in POLLS).encode())
        tape = w / "pad.txt"
        tape.write_bytes("".join(f"{i} 0 0 0 0 0 0 0 1\r\n" for i in range(len(rows))).encode())
        reload.write(w / "launch.json", dict(card_before=before, expected_save_slot=1,
                     argv=[str(self.exe), "disc", "ffmpeg", str(self.source), "11", "--raw-r200-tape", str(tape)],
                     tape_sha256=cpu.digest(tape), exe_sha256=cpu.digest(self.exe),
                     movie_poll_schedule=str(polls), movie_poll_schedule_sha256=cpu.digest(polls)))
        permit = patch.object(cpu, "CpuPermit")
        self.permit = permit.start().return_value
        self.addCleanup(permit.stop)
        self.spawn = self.permit.__enter__.return_value.popen
        self.spawn.side_effect = self.fake_first
        runner = patch.object(reload.subprocess, "run", side_effect=self.fake_second)
        self.runner = runner.start()
        self.addCleanup(runner.stop)

    def fake_first(self, cmd, *, env, stderr, stdout):
        self.assertEqual(cmd[5], "--raw-r200-tape")
        self.assertEqual(Path(cmd[6]).read_bytes(), b"".join((self.args.writer / "pad.txt").read_bytes().splitlines(True)[:9]))
        self.assertEqual(env["GODHAND_TEST_VOLUME_PERCENT"], "10")
        self.assertNotIn("GODHAND_QA_GAME_OVER_RETRY", env)
        self.assertEqual(env["GODHAND_QA_MOVIE0_POLL_SCHEDULE"], str(self.trial / "movie0-polls.txt"))
        stderr.write(trace(self.rows))
        stdout.write(json.dumps(dict(ticks=9, room="0105", game_state=4, phase=0, frontier="00000000")).encode())
        return SimpleNamespace(wait=lambda: 3)

    def fake_second(self, cmd, *, env, check):
        self.permit.__exit__.assert_called_once()
        self.assertTrue(check)
        self.assertNotIn("GODHAND_QA_GAME_OVER_RETRY", env)
        self.assertNotIn("GODHAND_QA_MOVIE0_POLL_SCHEDULE", env)
        self.assertEqual(cmd[-7:], ["--from-tick", "1", "--through-tick", "9", "--tick-cap", "9", "--match-movie-polls"])
        proof = Path(cmd[cmd.index("--destination")+1])
        self.assertFalse((self.trial / "verification.json").exists())
        shutil.copytree(self.trial, proof)
        receipt(proof, self.rows, 9, cpu.digest(self.trial / "stderr.log"))

    def test_verified_write_to_new_cold_sample_and_independent_full_compare(self):
        with patch.dict(os.environ, {"GODHAND_QA_GAME_OVER_RETRY": "1", "GODHAND_TEST_VOLUME_PERCENT": "65"}), \
                patch.object(cpu.sound_exit_schedule, "prepare", wraps=cpu.sound_exit_schedule.prepare) as sound:
            result = reload.record(self.args)
        self.assertEqual(sound.call_args.kwargs, {"through_tick": 3, "extend": True})
        self.assertEqual(result["status"], "verified-slot-reload")
        self.assertEqual(result, reload.read(self.args.destination / "reload.json"))
        self.assertEqual(cpu.card_files(self.source), cpu.card_files(self.trial / "profile"))
        self.assertEqual(reload.read(self.trial / "cold.json")["active_tick"], 9)
        self.spawn.assert_called_once()
        self.runner.assert_called_once()

    def test_preflight_rejects_wrong_parameters_existing_outputs_and_changed_inputs(self):
        for attr, value in (("slot", 2), ("room", 0x101), ("ticks", 10), ("sound_through_tick", 10),
                            ("destination", self.args.writer / "profile")):
            with self.subTest(attr=attr), patch.object(self.args, attr, value), self.assertRaises(ValueError):
                reload.record(self.args)
        for file in ("movie0-polls.txt", "pad.txt", "stderr.log", "comparison.json", self.exe):
            path = self.args.writer / file
            saved = path.read_bytes()
            path.write_bytes(saved + b"x")
            with self.subTest(file=file), self.assertRaises(ValueError):
                reload.record(self.args)
            path.write_bytes(saved)
        self.spawn.assert_not_called()

    def test_duplicate_destination(self):
        info, profile, _ = cpu.certified_write(self.args.writer)
        put(profile, 7, 0x105)
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            reload.check_slot(profile, info, 1, 0x105)

    def test_interrupted_exit_blocks_comparison(self):
        self.spawn.side_effect = lambda *a, **kw: SimpleNamespace(wait=lambda: 4)
        with self.assertRaisesRegex(ValueError, "cold CPU exit"):
            reload.record(self.args)
        self.runner.assert_not_called()

    def test_cold_observation_rejects_bad_evidence(self):
        samples = cpu.tape_samples(self.args.writer / "pad.txt")[:9]
        self.trial.mkdir(parents=True)
        data = trace(self.rows)
        for before, after in [(b"cleanup complete", b"cleanup failed"), (b"APPLIED 3 0", b"APPLIED 3 1"),
                              (b'"tick": 7', b'"tick": 6'), (b'"player": [32]', b'"player": [1]'),
                              (b'"title": [1, 3, 2]', b'"title": [0, 0, 0]'), (b'"room": 261', b'"room": 260'),
                              (b'1, 3, 3]', b'1, 3, 1]'), (b'1, 3, 3]', b'1, 5, 3]'),
                              (b'"frontier": "00000000"', b'"frontier": "0020A178"')]:
            self.assertIn(before, data)
            (self.trial / "stderr.log").write_bytes(data.replace(before, after, 1))
            with self.subTest(before=before, after=after), self.assertRaises(ValueError):
                reload.check_trace(self.trial, samples, 1, 0x105, 32)

    def test_source_or_clone_mutation_blocks_second_launch(self):
        for source in (True, False):
            root = self.source if source else self.trial / "profile"
            with self.subTest(root=root):
                def mutate(*args, **kwargs):
                    (root / "extra").write_bytes(b"x")
                    return self.fake_first(*args, **kwargs)
                self.spawn.side_effect = mutate
                with self.assertRaisesRegex(ValueError, "card changed"):
                    reload.record(self.args)
                self.runner.assert_not_called()
                if root == self.source:
                    (root / "extra").unlink()
                    self.args.destination = self.args.destination.with_name("next")
                    self.trial = self.args.destination / "baseline"

    def test_second_run_cannot_ignore_scene(self):
        def partial(cmd, **kwargs):
            self.fake_second(cmd, **kwargs)
            proof = self.args.destination / "proof"
            comparison = proof / "comparison.json"
            data = reload.read(comparison)
            data["explicitly_ignored_fields"] = ["scene"]
            comparison.write_text(json.dumps(data))
            report = proof / "verification.json"
            report.write_text(json.dumps(dict(reload.read(report), comparison_sha256=cpu.digest(comparison))))
        self.runner.side_effect = partial
        with self.assertRaisesRegex(ValueError, "strict full match"):
            reload.record(self.args)
        self.assertFalse((self.args.destination / "reload.json").exists())


if __name__ == "__main__":
    unittest.main()
