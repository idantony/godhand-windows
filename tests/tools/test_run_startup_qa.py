"""Exercise QA cohort guards and receipts without opening any window/device."""
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch
if __package__:
    from .environment_test_support import isolated_environment
else:
    from environment_test_support import isolated_environment

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
spec = importlib.util.spec_from_file_location("startup_runner", ROOT / "tools/run-startup-qa.py")
tool = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tool)
frontier_spec = importlib.util.spec_from_file_location("startup_frontier", ROOT / "tools/record-startup-frontier.py")
frontier = importlib.util.module_from_spec(frontier_spec)
frontier_spec.loader.exec_module(frontier)



class StartupRunnerTests(unittest.TestCase):
    def setUp(self):
        temp_root = tool.proof.SCRATCH_ROOT / "tests/tools"
        temp_root.mkdir(parents=True, exist_ok=True)
        self.temp = tempfile.TemporaryDirectory(prefix="startup-runner-", dir=str(temp_root))
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name).resolve()
        self.snapshot, self.scratch = self.root / "snapshot", self.root / "scratch"
        self.analysis = self.snapshot / "analysis"
        self.analysis.mkdir(parents=True)
        self.source = self.snapshot / "src/fixture.c"
        self.source.parent.mkdir()
        self.source.write_bytes(b"fixture")
        self.exe = self.scratch / "build/windows-startup-qa/probe-native-startup.exe"
        self.exe.parent.mkdir(parents=True)
        self.exe.write_bytes(b"not executed")
        self.iso, self.ffmpeg = self.root / "fixture.iso", self.root / "ffmpeg.exe"
        self.iso.write_bytes(b"fixture"); self.ffmpeg.write_bytes(b"fixture")
        hashes = {"src/fixture.c": tool.proof.digest(self.source)}
        self.write(self.analysis / "source-snapshot.json", {"snapshot": str(self.snapshot), "source_project": str(ROOT),
                   "source_sha256": hashes, "status": "copied-exact-bytes; not-yet-built-or-tested"})
        self.report_path = self.analysis / "windows-startup-qa-build.json"
        self.report = {"status": "built", "target": "startup-qa", "is_playable_game": False,
                       "source_sha256": hashes, "steps": [{"name": "link", "returncode": 0}],
                       "executable": str(self.exe), "executable_sha256": tool.proof.digest(self.exe)}
        self.write(self.report_path, self.report)

    def write(self, path, value):
        path.write_text(json.dumps(value), encoding="utf-8")

    def prepare(self):
        return tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg)

    def test_game_over_retry_preflight_supports_both_routes_and_fresh_captures(self):
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                                r003_controlled=True, game_over_retry=True)
        self.assertIn("--qa-r003-controlled", prepared["command"])
        self.assertIn("--qa-game-over-retry", prepared["command"])
        r100 = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                            control_probe="repeat-triangle-pair-continue", game_over_retry=True)
        self.assertIn("repeat-triangle-pair-continue", r100["command"])
        self.assertIn("--qa-game-over-retry", r100["command"])
        with self.assertRaisesRegex(tool.proof.ProofError, "requires New Game"):
            tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                         title_load=True, game_over_retry=True)
        (self.scratch / "first-scene-candidate.retry.rgba").touch()
        with self.assertRaisesRegex(tool.proof.ProofError, "outputs already exist"):
            tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, game_over_retry=True)

    def test_game_over_retry_proof_requires_distinct_render_epoch_and_matching_captures(self):
        capture = self.scratch / "first-scene-candidate.rgba"
        for suffix in (".game-over.rgba", ".retry.rgba"):
            capture.with_suffix(suffix).write_bytes(bytes(512 * 448 * 4))
        status = dict(room=261, menu_scene=90, menu_epoch=2, press_tick=100, confirm_edge=1,
                      continue_tick=101, continues_before=0, continues_after=1, handoff_tick=130,
                      first_reloaded_scene=110, reloaded_scene=120, reloaded_epoch=3, player_hp=100)
        log = ("QA_GAME_OVER_CAPTURE menu scene=90 room=0105\n"
               "QA_GAME_OVER_CAPTURE retry scene=120 room=0105\n"
               "QA_GAME_OVER_STATUS ")
        self.assertEqual(tool.game_over_observations(log + json.dumps(status), capture, 0), status)
        with self.assertRaisesRegex(tool.proof.ProofError, "new presentation"):
            tool.game_over_observations(log + json.dumps(dict(status, reloaded_epoch=2)), capture, 0)
        with self.assertRaisesRegex(tool.proof.ProofError, "retry capture"):
            tool.game_over_observations(log.replace("retry scene=120", "retry scene=119") +
                                        json.dumps(status), capture, 0)

    def test_game_over_retry_uses_observed_room_without_route_whitelist(self):
        capture = self.scratch / "observed-retry.rgba"
        for suffix in (".game-over.rgba", ".retry.rgba"):
            capture.with_suffix(suffix).write_bytes(bytes(512 * 448 * 4))
        for room in (0x100, 0x104, 0x105, 0x203, 0x700):
            status = dict(room=room, menu_scene=90, menu_epoch=2, press_tick=100, confirm_edge=1,
                          continue_tick=101, continues_before=2, continues_after=3, handoff_tick=130,
                          first_reloaded_scene=110, reloaded_scene=120, reloaded_epoch=3, player_hp=100)
            records = (f"QA_GAME_OVER_CAPTURE menu scene=90 room={room:04X}\n"
                       f"QA_GAME_OVER_CAPTURE retry scene=120 room={room:04X}\n")
            log = records + "QA_GAME_OVER_STATUS " + json.dumps(status)
            with self.subTest(room=room):
                self.assertEqual(tool.game_over_observations(log, capture, 0, f"{room:04X}"), status)
                for terminal in (f"{room ^ 1:04X}", "unknown", 0x104):
                    with self.assertRaisesRegex(tool.proof.ProofError, "terminal room"):
                        tool.game_over_observations(log, capture, 0, terminal)
                for key, value in (("room", room ^ 1), ("room", 0x10000),
                                   ("menu_epoch", 0), ("reloaded_epoch", 2),
                                   ("continues_after", 4), ("confirm_edge", 0)):
                    with self.assertRaises(tool.proof.ProofError):
                        tool.game_over_observations(records + "QA_GAME_OVER_STATUS " +
                                                    json.dumps(dict(status, **{key: value})), capture, 0)
                for bad in (records.replace(f"retry scene=120 room={room:04X}",
                                             f"retry scene=120 room={room ^ 1:04X}"),
                            records + f"QA_GAME_OVER_CAPTURE retry scene=120 room={room ^ 1:04X}\n",
                            "\n".join(reversed(records.splitlines())) + "\n"):
                    with self.assertRaisesRegex(tool.proof.ProofError, "retry capture"):
                        tool.game_over_observations(bad + "QA_GAME_OVER_STATUS " + json.dumps(status), capture, 0)

    def write_archive(self, status, capture_names, mode, observations):
        stdout = self.scratch / "startup-newgame.json"
        stderr = self.scratch / "startup-newgame.stderr.log"
        self.write(stdout, dict(exit_code=0, hidden=True, muted=True, prefix_mode=False,
                                synthetic_input=True, ticks=142, frontier="00000000",
                                room=status, game_state=4, scene_frames_presented=121,
                                renderer_error=0, world_gpu_error=0, window_error=0))
        stderr.write_text(observations, encoding="utf-8")
        paths = [stdout, stderr]
        for name in capture_names:
            path = self.scratch / name
            path.write_bytes(bytes(512 * 448 * 4))
            paths.append(path)
        return dict(exit_code=0, executable_sha256_before="1" * 64,
                    executable_sha256_after="1" * 64,
                    command=["Z:/missing/archive.exe", "--qa-capture",
                             "Z:/missing/first-scene-candidate.rgba", *mode],
                    outputs_sha256={path.name: tool.proof.digest(path) for path in paths})

    def test_verify_archive_reuses_retry_validation_and_rejects_bad_receipts(self):
        observations = ("QA_GAME_OVER_CAPTURE menu scene=90 room=0105\n"
                        "QA_GAME_OVER_CAPTURE retry scene=120 room=0105\n"
                        "QA_GAME_OVER_STATUS " + json.dumps(dict(room=261, menu_scene=90, menu_epoch=2,
                            press_tick=100, confirm_edge=1, continue_tick=101, continues_before=0,
                            continues_after=1, handoff_tick=130, first_reloaded_scene=110,
                            reloaded_scene=120, reloaded_epoch=3, player_hp=100)))
        names = ("first-scene-candidate.game-over.rgba", "first-scene-candidate.retry.rgba")
        receipt = self.write_archive("0105", names, ["--qa-game-over-retry"], observations)
        path = self.scratch / "startup-process.json"
        self.write(path, receipt)
        digest = tool.proof.digest(path)
        with patch.object(tool.subprocess, "run") as launch:
            summary = tool.verify_archive(self.scratch, digest)
            launch.assert_not_called()
        self.assertEqual(summary["game_over_retry"]["player_hp"], 100)
        with self.assertRaisesRegex(tool.proof.ProofError, "receipt SHA256 mismatch"):
            tool.verify_archive(self.scratch, "0" * 64)

        for changed, error in [
            (dict(receipt, wait_outcome="timed_out"), "successful completed"),
            (dict(receipt, outputs_sha256={}), "missing required"),
            (dict(receipt, outputs_sha256=dict(receipt["outputs_sha256"], **{"../outside.rgba": "0" * 64})),
             "invalid archived output"),
        ]:
            with self.subTest(error=error):
                self.write(path, changed)
                with self.assertRaisesRegex(tool.proof.ProofError, error):
                    tool.verify_archive(self.scratch, tool.proof.digest(path))

        capture = self.scratch / names[1]
        self.write(path, receipt)
        capture.write_bytes(b"tampered")
        with self.assertRaisesRegex(tool.proof.ProofError, "output SHA256 mismatch"):
            tool.verify_archive(self.scratch, tool.proof.digest(path))

    def test_verify_archive_reuses_pad_tape_victory_validation(self):
        names = ("first-scene-candidate.rgba.battle-won.rgba",
                 "first-scene-candidate.rgba.battle-won.rgba.world.rgba")
        observation = "QA_R100_PAD_TAPE " + json.dumps(dict(sampled_moves=100, victory_scene=120,
            stamp19_scene=110, stamp20_scene=119, stamp19_handle=19, stamp20_handle=20,
            death_mask=3, scenario_flags=0x1000000, player_hp=1))
        receipt = self.write_archive("0100", names, ["--qa-pad-tape", "Z:/missing/input.csv"], observation)
        receipt.update(pad_tape_sha256_before="2" * 64, pad_tape_sha256_after="2" * 64)
        path = self.scratch / "startup-process.json"
        self.write(path, receipt)
        self.assertEqual(tool.verify_archive(self.scratch, tool.proof.digest(path))["pad_tape"]["victory_scene"], 120)

        log = self.scratch / "startup-newgame.stderr.log"
        log.write_text(observation.replace('"death_mask": 3', '"death_mask": 0'), encoding="utf-8")
        receipt["outputs_sha256"][log.name] = tool.proof.digest(log)
        self.write(path, receipt)
        with self.assertRaisesRegex(tool.proof.ProofError, "lacks original deaths"):
            tool.verify_archive(self.scratch, tool.proof.digest(path))

    def test_r102_walk_preflight_uses_its_existing_native_route(self):
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                                max_ticks=7000, capture_count=16, r102_walk=True)
        self.assertIn("--qa-r102-walk", prepared["command"])
        self.assertNotIn("--qa-r003-controlled", prepared["command"])
        self.assertNotIn("--qa-load", prepared["command"])
        with self.assertRaisesRegex(tool.proof.ProofError, "own controlled R105 exit route"):
            tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                         max_ticks=7000, r102_walk=True, title_load=True)

    def test_r102_walk_requires_cut_order_continue_input_walk_and_capture_hashes(self):
        qa = dict(exit_code=0, room="0102", game_state=4, frontier="00000000",
                  effect_post_error=0, scene_frames_presented=156, scene_frame_serial=156, ticks=300)
        r003 = dict(handoff_tick=2, first_scene=1, last_scene=40, frames=40, last_ev02_cut=0)
        r105 = dict(first_scene=50, last_scene=60, frames=11)
        r002 = dict(first_scene=65, last_scene=103, frames=39, first_cut_scene=68)
        r102 = dict(first_scene=121, last_scene=156, frames=36)
        walk = dict(inputs=24, first_scene=128, last_scene=156, first_room_frame=8, last_room_frame=36,
                    moving_frames=21, start_xz=[0, 0], end_xz=[1, 0], distance_squared=1.0,
                    hp_before=100, hp_after=100, complete=True)
        lines = [
            "QA_R003_PRESENTED cut=0 scene=10", f"QA_R003_STATUS {json.dumps(r003)}",
            "QA_R105_PRESENTED scene=50 tick=80", f"QA_R105_STATUS {json.dumps(r105)}",
            f"QA_R002_STATUS {json.dumps(r002)}",
            *(f"QA_R002_PRESENTED event=4 cut={i} scene={68+i} tick={101+i}" for i in range(24)),
            "QA_SAVE_MAP_PAD room=0002 buttons=0002 tick=135 scene=98",
            "QA_SAVE_MAP room=0002 phase=5 choice=1 tick=136 scene=99",
            "QA_SAVE_MAP_PAD room=0002 buttons=1000 tick=137 scene=100",
            "QA_SAVE_MAP room=0002 phase=21 choice=1 tick=140 scene=103",
            f"QA_R102_STATUS {json.dumps(r102)}", f"QA_R102_WALK {json.dumps(walk)}",
            "QA_CAPTURE_PRESENTED 121", "QA_CAPTURE_PRESENTED 122",
        ]
        capture = self.scratch / "first-scene-candidate.rgba"
        paths = (capture, capture.with_name("first-scene-candidate.scene-122.rgba"))
        hashes = {}
        for raster in paths:
            for path in (raster, Path(str(raster) + ".world.rgba")):
                path.write_bytes(bytes(512 * 448 * 4))
                hashes[path.name] = tool.proof.digest(path)

        log = "\n".join(lines)
        result = tool.r102_walk_observations(log, capture, 2, qa, hashes)
        self.assertEqual(result["ev04_presented_cuts"], 24)
        self.assertEqual(result["r002_continue_tick"], 137)
        self.assertEqual(result["r102_walk"], walk)
        for bad, message in [
            (log.replace("cut=11 scene=79", "cut=12 scene=79"), "EV04 cut"),
            (log.replace("buttons=1000", "buttons=0000"), "Continue step"),
            (log.replace('"inputs": 24', '"inputs": 23'), "complete input"),
            (log.replace("QA_CAPTURE_PRESENTED 122", "QA_CAPTURE_PRESENTED 123"), "presentation order"),
        ]:
            with self.subTest(message=message):
                with self.assertRaisesRegex(tool.proof.ProofError, message):
                    tool.r102_walk_observations(bad, capture, 2, qa, hashes)
        paths[1].write_bytes(b"tampered")
        with self.assertRaisesRegex(tool.proof.ProofError, "mismatched R102 capture"):
            tool.r102_walk_observations(log, capture, 2, qa, hashes)

    def test_r102_punch_uses_title_load_trace_and_exact_capture_count(self):
        profile = self.scratch / "profile-load"
        profile.mkdir()
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                                max_ticks=1400, capture_count=32, r102_punch=True)
        self.assertIn("--qa-load", prepared["command"])
        self.assertIn("--qa-r102-punch", prepared["command"])
        self.assertIn("--trace-native-input", prepared["command"])
        self.assertEqual(prepared["command"][prepared["command"].index("--profile") + 1], str(profile))
        with self.assertRaisesRegex(tool.proof.ProofError, "requires 32 captured"):
            tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, r102_punch=True)
        with self.assertRaisesRegex(tool.proof.ProofError, "own Title Load route"):
            tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                         r102_punch=True, r102_walk=True)

    def test_r102_punch_proves_load_mapped_square_hit_and_presented_tail(self):
        qa = dict(exit_code=0, room="0102", game_state=4, assets_loaded=True, frontier="00000000",
                  effect_post_error=0, mc_load_mode=1, mc_load_phase=5, ticks=919, scene_frame_serial=766)
        room = dict(first_scene=467, last_scene=766, frames=300)
        hit = dict(press_tick=888, press_room_frame=268, hit_tick=899, hit_scene=746,
                   target=174, stamp=11, hp_before=74, hp_after=71, reaction=0, reaction_phase=1)
        rows = [
            "QA Title Load tick510 mode-phase5 control6/1 slots00000001 done1",
            "QA_R102_STATUS " + json.dumps(room), "QA_R102_PUNCH " + json.dumps(hit),
        ]
        for tick, scene, pressed in ((888, 735, 128), (899, 746, 0)):
            rows.append("NATIVE_INPUT " + json.dumps(dict(tick=tick, scene_serial=scene, room=0x102,
                game_state=4, input=dict(synthetic=True, pressed=pressed))))
        capture = self.scratch / "first-scene-candidate.rgba"
        fingerprints = {}
        for serial in range(735, 767):
            rows.append(f"QA_CAPTURE_PRESENTED {serial}")
            raster = capture if serial == 735 else capture.with_name(f"{capture.stem}.scene-{serial}.rgba")
            for path in (raster, Path(str(raster) + ".world.rgba")):
                path.write_bytes(bytes(512 * 448 * 4))
                fingerprints[path.name] = tool.proof.digest(path)
        log = "\n".join(rows)
        result = tool.r102_punch_observations(log, capture, qa, fingerprints)
        self.assertEqual(result["r102_punch"], hit)
        for before, after, why in [
            ("done1", "done0", "completed original Title Load"),
            ('"pressed": 128', '"pressed": 0', "mapped Square edge"),
            ('"hp_after": 71', '"hp_after": 74', "target damage"),
            ("QA_CAPTURE_PRESENTED 756", "QA_CAPTURE_PRESENTED 757", "presentation order"),
        ]:
            with self.subTest(why=why):
                with self.assertRaisesRegex(tool.proof.ProofError, why):
                    tool.r102_punch_observations(log.replace(before, after), capture, qa, fingerprints)

    def test_frozen_launcher_uses_its_original_project(self):
        with patch.object(tool, "PROJECT", self.snapshot):
            prepared = self.prepare()
            self.assertEqual(prepared["executable"], self.exe)
        with patch.object(tool, "PROJECT", self.root / "other-project"):
            with self.assertRaisesRegex(tool.proof.ProofError, "source project mismatch"):
                self.prepare()

    def qa(self, **changes):
        data = dict(hidden=True, muted=True, synthetic_input=True, prefix_mode=False, exit_code=4,
                    frontier="00142060", ticks=489, world_packets_submitted=0,
                    renderer_error=0, world_gpu_error=0, window_error=0)
        data.update(changes)
        return data

    def fake_run(self, data, trace=b"test-only synthetic launch\n"):
        def launch(command, stdout, stderr, env):
            self.assertEqual(env["GODHAND_TEST_VOLUME_PERCENT"], "10")
            stdout.write(json.dumps(data).encode("utf-8"))
            stderr.write(trace)
            return subprocess.CompletedProcess(command, data["exit_code"])
        return launch

    def test_repeat_square_receipt_requires_presented_defeat_for_success(self):
        for exit_code, defeat_scene, succeeds in ((0, 77, True), (3, 0, True), (0, 0, False), (4, 77, False)):
            with self.subTest(exit_code=exit_code, defeat_scene=defeat_scene):
                scratch = self.root / f"repeat-{exit_code}-{defeat_scene}"
                prepared = tool.prepare(self.snapshot, scratch, self.iso, self.ffmpeg,
                                        control_probe="repeat-square", build_scratch=self.scratch)
                self.assertEqual(prepared["command"][-2:], ["--qa-control", "repeat-square"])
                status = {"attempts": 2, "defeat_scene": defeat_scene}
                trace = ("QA_REPEAT_STATUS " + json.dumps(status) + "\n").encode("utf-8")
                qa = self.qa(exit_code=exit_code)
                with patch.object(tool.subprocess, "run", self.fake_run(qa, trace)):
                    if succeeds:
                        self.assertEqual(tool.run(prepared)["repeat_square"], status)
                    else:
                        with self.assertRaisesRegex(tool.proof.ProofError, "exit and presented defeat disagree"):
                            tool.run(prepared)

    def test_controlled_r003_receipt_requires_its_own_presented_frames(self):
        for index, capture in enumerate((452, 399)):
            scratch = self.root / f"controlled-r003-{index}"
            prepared = tool.prepare(self.snapshot, scratch, self.iso, self.ffmpeg,
                                    build_scratch=self.scratch, r003_controlled=True)
            self.assertIn("--qa-r003-controlled", prepared["command"])
            self.assertNotIn("--qa-new-game", prepared["command"])
            status = dict(handoff_tick=383, first_scene=400, last_scene=466, frames=67, last_ev02_cut=0)
            trace = (f"QA_R003_PRESENTED cut=0 scene=451\nQA_CAPTURE_PRESENTED {capture}\n"
                     f"QA_R003_STATUS {json.dumps(status)}\n").encode("utf-8")
            qa = self.qa(playable_game_verified=False, frontier_module="main ELF",
                         scene_frames_presented=466, effect_post_error=0)
            with patch.object(tool.subprocess, "run", self.fake_run(qa, trace)):
                if capture >= status["first_scene"]:
                    self.assertEqual(tool.run(prepared)["controlled_r003"], status)
                    runner = self.snapshot / "tools/run-startup-qa.py"
                    runner.parent.mkdir()
                    runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
                    options = {"expected_frontier": "00142060", "build_scratch": self.scratch}
                    with self.assertRaisesRegex(frontier.proof.ProofError, "unexpected process executable or QA flags"):
                        frontier.validate(self.snapshot, scratch, **options)
                    recorded, _ = frontier.validate(self.snapshot, scratch, r003_controlled=True, **options)
                    self.assertEqual(recorded["observation"]["controlled_r003"], status)
                else:
                    with self.assertRaisesRegex(tool.proof.ProofError, "capture presented outside controlled rooms"):
                        tool.run(prepared)

        with self.assertRaisesRegex(tool.proof.ProofError, "controlled R003 requires its own title run"):
            tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                         title_load=True, r003_controlled=True)

    def test_controlled_r105_requires_a_first_presentation_after_r003(self):
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                                build_scratch=self.scratch, r003_controlled=True)
        r003 = dict(handoff_tick=383, first_scene=400, last_scene=466, frames=67, last_ev02_cut=0)
        r105 = dict(first_scene=470, last_scene=472, frames=3)
        prior = f"QA_R003_PRESENTED cut=0 scene=451\nQA_R003_STATUS {json.dumps(r003)}\n"
        arrival = (f"QA_R105_PRESENTED scene=470 tick=488\nQA_CAPTURE_PRESENTED 470\n"
                   f"QA_R105_STATUS {json.dumps(r105)}\n")
        qa = self.qa(playable_game_verified=False, frontier_module="main ELF",
                     scene_frames_presented=472, effect_post_error=0)
        with patch.object(tool.subprocess, "run", self.fake_run(qa, (prior + arrival).encode("utf-8"))):
            summary = tool.run(prepared)
        self.assertEqual(summary["controlled_r003"], r003)
        expected = dict(r105, first_tick=488)
        self.assertEqual(summary["controlled_r105"], expected)
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        recorded, _ = frontier.validate(self.snapshot, self.scratch, r003_controlled=True,
            expected_frontier="00142060", build_scratch=self.scratch)
        self.assertEqual(recorded["observation"]["controlled_r105"], expected)
        in_gap = (prior + arrival).replace("QA_CAPTURE_PRESENTED 470", "QA_CAPTURE_PRESENTED 469")
        with self.assertRaisesRegex(tool.proof.ProofError, "capture presented outside controlled rooms"):
            tool.proof.controlled_room_observations(in_gap, qa)
        for bad in (arrival.replace("scene=470", "scene=471"),
                    arrival.replace("tick=488", "tick=500"),
                    arrival.replace('"frames": 3', '"frames": 4'),
                    arrival.replace('"first_scene": 470', '"first_scene": 466'),
                    arrival.split("\n", 1)[1],
                    arrival.split("\n", 1)[0] + "\n" + arrival):
            with self.subTest(trace=bad), self.assertRaises(tool.proof.ProofError):
                tool.proof.controlled_r105_status(prior + bad, qa, r003)
        zero = 'QA_R105_STATUS {"first_scene":0,"last_scene":0,"frames":0}\n'
        self.assertIsNone(tool.proof.controlled_r105_status(prior + zero, qa, r003))

    def test_repeat_triangle_pair_requires_two_presented_deaths_and_room_save(self):
        successful = {"defeat_scene": 77, "stamp19_scene": 62, "stamp20_scene": 75,
                      "stamp19_handle": 253, "stamp20_handle": 254, "room_dead_mask": 3}
        cases = ({}, {"room_dead_mask": 1}, {"stamp20_scene": 62}, {"stamp20_handle": 253})
        for index, changes in enumerate(cases):
            with self.subTest(changes=changes):
                scratch = self.root / f"pair-{index}"
                prepared = tool.prepare(self.snapshot, scratch, self.iso, self.ffmpeg,
                                        control_probe="repeat-triangle-pair", build_scratch=self.scratch)
                status = dict(successful, **changes)
                trace = ("QA_REPEAT_STATUS " + json.dumps(status) + "\n").encode("utf-8")
                with patch.object(tool.subprocess, "run", self.fake_run(self.qa(exit_code=0), trace)):
                    if changes:
                        with self.assertRaisesRegex(tool.proof.ProofError, "lacks two ordered presented defeats"):
                            tool.run(prepared)
                    else:
                        self.assertEqual(tool.run(prepared)["repeat_triangle_pair"], status)

    def test_frontier_record_uses_runner_output_fingerprints(self):
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, control_probe="run")
        qa = self.qa(playable_game_verified=False, frontier_module="main ELF",
                     last_move_handle=248, player_updates_completed=2)
        placement = {"handle": 248, "stamp": 8, "appearance": 5}
        task = {"slot": 3, "stage": 3}
        render = {"handle": 254, "frontier": "00142060", "draw_phase": 10}
        trace = ("QA_ENEMY_PLACEMENT " + json.dumps(placement) + "\n"
                 "QA_SCENARIO_TASK " + json.dumps(task) + "\n"
                 "GH_ACTOR_FRONTIER " + json.dumps(render) + "\n"
                 "QA_CONTROL mode=run tick=488 updates=3 handle=157 axes=0,127\n"
                 "QA_CONTROL_PRESENTED mode=run handle=157 scene=370\n"
                 "QA_CONTROL_STATUS mode=run saw_event=1 pressed=1 motion_presented=1\n").encode("utf-8")
        with patch.object(tool.subprocess, "run", self.fake_run(qa, trace)):
            tool.run(prepared)
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        result, _ = frontier.validate(self.snapshot, self.scratch, expected_frontier="00142060")
        self.assertEqual(result["classification"], "original-frontier")
        self.assertFalse(result["verification_success"])
        self.assertFalse(result["playable_game_verified"])
        self.assertEqual(result["observation"]["enemy_placement"], placement)
        self.assertEqual(result["observation"]["scenario_task"], task)
        self.assertEqual(result["observation"]["actor_render"], render)
        self.assertEqual(result["observation"]["control_probe"]["presented_motion"],
                         {"handle": 157, "scene_serial": 370})
        self.assertEqual(result["observation"]["player_updates_completed"], 2)
        (self.scratch / "startup-newgame.stderr.log").write_bytes(b"post-launch modification")
        with self.assertRaisesRegex(frontier.proof.ProofError, "SHA256 mismatch"):
            frontier.validate(self.snapshot, self.scratch, expected_frontier="00142060")

    def test_frontier_record_pins_healthy_bounded_replay(self):
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                                control_probe="repeat-square", max_ticks=489)
        qa = self.qa(playable_game_verified=False, exit_code=3, frontier="00000000",
                     host_phase=0, host_error=0, subsystem_error=0, scene_frames_presented=31)
        trace = b'QA_REPEAT_STATUS {"attempts":1,"defeat_scene":0}\n'
        with patch.object(tool.subprocess, "run", self.fake_run(qa, trace)):
            tool.run(prepared)
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        result, _ = frontier.validate(self.snapshot, self.scratch, expected_tick_limit=489)
        self.assertEqual(result["classification"], "tick-limit")
        self.assertEqual(result["observation"]["scene_frames_presented"], 31)
        self.assertFalse(result["playable_game_verified"])
        with self.assertRaisesRegex(frontier.proof.ProofError, "tick limit differs"):
            frontier.validate(self.snapshot, self.scratch, expected_tick_limit=490)

    def test_launcher_accepts_only_verified_explicit_tick_cap(self):
        healthy = self.qa(exit_code=3, frontier="00000000", host_phase=0,
                          host_error=0, subsystem_error=0, scene_frames_presented=31)
        cases = (
            (None, {}, "unexpected child exit"),
            (489, {}, None),
            (489, {"ticks": 488}, "tick limit differs"),
            (489, {"effect_post_error": 1}, "bounded QA must exit cleanly"),
            (489, {"scene_frames_presented": 0}, "needs presented scene frames"),
        )
        for index, (expected, changes, message) in enumerate(cases):
            with self.subTest(changes=changes, expected=expected):
                prepared = tool.prepare(self.snapshot, self.root / f"cap-{index}", self.iso, self.ffmpeg,
                                        max_ticks=489, build_scratch=self.scratch)
                with patch.object(tool.subprocess, "run", self.fake_run(dict(healthy, **changes))):
                    if message:
                        with self.assertRaisesRegex(tool.proof.ProofError, message):
                            tool.run(prepared, expected_tick_limit=expected)
                    else:
                        self.assertEqual(tool.run(prepared, expected_tick_limit=expected)["classification"],
                                         "tick-limit")

    def test_r100_pad_tape_proof_requires_death_flags_and_actual_frames(self):
        capture = self.scratch / "first-scene-candidate.rgba"
        for suffix in (".battle-won.rgba", ".battle-won.rgba.world.rgba"):
            Path(str(capture) + suffix).write_bytes(bytes(512 * 448 * 4))
        qa = self.qa(exit_code=0, room="0100", game_state=4, scene_frames_presented=78)
        status = dict(sampled_moves=101, victory_scene=78, stamp19_scene=71, stamp20_scene=78,
                      stamp19_handle=19, stamp20_handle=20, death_mask=3,
                      scenario_flags=0x01000000, player_hp=1)
        trace = "QA_R100_PAD_TAPE "
        self.assertEqual(tool.pad_tape_observations(trace + json.dumps(status), capture, qa), status)
        for bad in (dict(death_mask=1), dict(scenario_flags=0), dict(victory_scene=79), dict(stamp20_handle=19)):
            with self.subTest(bad=bad), self.assertRaisesRegex(tool.proof.ProofError, "lacks original deaths"):
                tool.pad_tape_observations(trace + json.dumps({**status, **bad}), capture, qa)

    def test_r100_post_victory_counts_actual_presented_frames_and_living_player(self):
        capture = self.scratch / "first-scene-candidate.rgba"
        for name in ("battle-won", "post-victory"):
            for suffix in (".rgba", ".rgba.world.rgba"):
                Path(f"{capture}.{name}{suffix}").write_bytes(bytes(512 * 448 * 4))
        qa = self.qa(exit_code=0, room="0100", game_state=4, scene_frames_presented=98, scene_frame_serial=98)
        won = dict(sampled_moves=101, victory_scene=78, stamp19_scene=71, stamp20_scene=78,
                   stamp19_handle=19, stamp20_handle=20, death_mask=3,
                   scenario_flags=0x01000000, player_hp=1)
        tail = dict(frames=20, scene=98, player_hp=1, scenario_flags=0x21000000)
        trace = "QA_R100_PAD_TAPE " + json.dumps(won) + "\nQA_R100_POST_VICTORY "
        self.assertEqual(tool.pad_tape_observations(trace + json.dumps(tail), capture, qa, 20)["post_victory"], tail)
        for broken in (dict(frames=19), dict(scene=97), dict(player_hp=0)):
            with self.subTest(broken=broken), self.assertRaisesRegex(tool.proof.ProofError, "requested presented frames"):
                tool.pad_tape_observations(trace + json.dumps({**tail, **broken}), capture, qa, 20)

    def test_title_load_frontier_pins_its_own_run_scope_and_card_progress(self):
        (self.scratch / "profile-load").mkdir()
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, title_load=True)
        qa = self.qa(playable_game_verified=False, exit_code=1, frontier="00000000",
                     renderer_error=8, renderer_frontier="002B0028", mc_frames_presented=59,
                     mc_phase=3, mc_present_mask="00000008")
        with patch.object(tool.subprocess, "run", self.fake_run(qa)), self.assertRaises(tool.proof.ProofError):
            tool.run(prepared)
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        options = {"expected_native_error": "renderer_error:8"}
        with self.assertRaisesRegex(frontier.proof.ProofError, "unexpected process executable or QA flags"):
            frontier.validate(self.snapshot, self.scratch, **options)
        result, _ = frontier.validate(self.snapshot, self.scratch, title_load=True, **options)
        self.assertEqual(result["classification"], "native-renderer-error")
        self.assertEqual(result["observation"]["renderer_frontier"], "002B0028")
        self.assertEqual(result["observation"]["mc_frames_presented"], 59)
        self.assertEqual(result["observation"]["mc_present_mask"], "00000008")

    def test_replay_reuses_the_exact_executable_with_fresh_outputs(self):
        replay = self.root / "replay"
        prepared = tool.prepare(self.snapshot, replay, self.iso, self.ffmpeg, build_scratch=self.scratch)
        self.assertFalse(replay.exists())
        self.assertEqual(prepared["command"][0], str(self.exe))
        qa = self.qa(playable_game_verified=False, frontier_module="main ELF")
        with patch.object(tool.subprocess, "run", self.fake_run(qa)):
            tool.run(prepared)
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        options = {"expected_frontier": "00142060"}
        with self.assertRaisesRegex(frontier.proof.ProofError, "executable belongs to another scratch"):
            frontier.validate(self.snapshot, replay, **options)
        result, _ = frontier.validate(self.snapshot, replay, build_scratch=self.scratch, **options)
        self.assertEqual(result["classification"], "original-frontier")
        receipt = replay / "startup-process.json"
        process = json.loads(receipt.read_text(encoding="utf-8"))
        process["build_scratch"] = str(replay)
        self.write(receipt, process)
        with self.assertRaisesRegex(frontier.proof.ProofError, "process build scratch differs"):
            frontier.validate(self.snapshot, replay, build_scratch=self.scratch, **options)

    def test_older_build_remains_verifiable_after_a_second_build(self):
        local_report = self.exe.with_name("build-report.json")
        self.write(local_report, self.report)
        replay = self.root / "replay"
        prepared = tool.prepare(self.snapshot, replay, self.iso, self.ffmpeg, build_scratch=self.scratch)
        self.assertEqual(prepared["windows_build"]["path"], str(local_report))
        qa = self.qa(playable_game_verified=False, frontier_module="main ELF")
        with patch.object(tool.subprocess, "run", self.fake_run(qa)):
            tool.run(prepared)

        newer_exe = self.root / "newer/build/windows-startup-qa/probe-native-startup.exe"
        newer_exe.parent.mkdir(parents=True)
        newer_exe.write_bytes(b"second build")
        self.write(self.report_path, dict(self.report, executable=str(newer_exe),
                                          executable_sha256=tool.proof.digest(newer_exe)))
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        result, _ = frontier.validate(self.snapshot, replay, build_scratch=self.scratch,
                                      expected_frontier="00142060")
        self.assertEqual(result["classification"], "original-frontier")

    def test_invalid_local_build_report_cannot_fall_back_to_latest(self):
        self.exe.with_name("build-report.json").write_text("incomplete", encoding="utf-8")
        with self.assertRaisesRegex(tool.proof.ProofError, "invalid JSON"):
            self.prepare()

    def test_square_presentation_requires_an_advancing_attack_sample(self):
        command = ["probe-native-startup.exe", "--qa-control", "square"]
        status = "QA_CONTROL_STATUS mode=square saw_event=1 pressed=1 motion_presented=1"
        presented = "QA_CONTROL_PRESENTED mode=square handle=157 scene=370 entry=0010D3A8"
        result = frontier.control_observation(command, [status, presented + " sample_before=0.5 sample=1"])
        self.assertEqual(result["presented_motion"], {"handle": 157, "scene_serial": 370,
                         "entry": "0010D3A8", "sample_before": 0.5, "sample": 1})
        with self.assertRaisesRegex(frontier.proof.ProofError, "sample did not advance"):
            frontier.control_observation(command, [status, presented + " sample_before=1 sample=1"])
        with self.assertRaisesRegex(frontier.proof.ProofError, "presentation differ"):
            frontier.control_observation(command, [status])

    def test_presented_player_damage_requires_same_target_hit_and_visible_health_update(self):
        control = {"mode": "approach-square", "motion_presented": True,
                   "presented_motion": {"scene_serial": 1629},
                   "input_trace": ["QA_CONTROL mode=approach-square tick=1778 updates=44 target=253"],
                   "combat_trace": [
                       "QA_COMBAT tick=1777 scene=1637 enemy=253 stamp=19 hp=74 player_hit_kind=0 player_hit_power=0 xz=.2,20.5",
                       "QA_COMBAT tick=1778 scene=1638 enemy=253 stamp=19 hp=71 player_hit_kind=7 player_hit_power=3 xz=.2,20.4",
                   ]}
        frames = [{"scene_serial": scene, "presented": True, "composite": {"nonblack_rgb_pixels": 10}}
                  for scene in (1637, 1638)]
        self.assertEqual(frontier.presented_player_damage(control, frames), {
            "enemy_stamp": 19, "hit_kind": 7, "hit_power": 3, "hp_before": 74, "hp_after": 71,
            "contact_scene_serial": 1638, "damage_scene_serial": 1638,
        })
        frames[1]["presented"] = False
        self.assertIsNone(frontier.presented_player_damage(control, frames))
        frames[1]["presented"] = True
        for field, old, new in ((1, "enemy=253", "enemy=254"), (1, "hp=71", "hp=70"),
                                (1, "scene=1638", "scene=1637"), (1, "player_hit_kind=7", "player_hit_kind=46")):
            with self.subTest(new=new):
                modified = control["combat_trace"].copy()
                modified[field] = modified[field].replace(old, new)
                self.assertIsNone(frontier.presented_player_damage(dict(control, combat_trace=modified), frames))

    def test_frontier_capture_range_hashes_both_layers_and_ignores_alpha(self):
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, 500, 370, 3)
        qa = self.qa(playable_game_verified=False, frontier_module="main ELF")
        size = 512 * 448 * 4
        capture_lines = "".join("QA_WORLD_CAPTURE " + json.dumps({"scene_serial": scene,
            "world_bytes": size, "fade_visible": 1, "fade_rgba": fade, "presentation_tracking": True}) + "\n"
            for scene, fade in ((370, "FF000000"), (371, "77000000")))
        trace = (capture_lines + "QA_CAPTURE_PRESENTED 370\n").encode("utf-8")
        capture = self.scratch / "first-scene-candidate.rgba"
        later = self.scratch / "first-scene-candidate.scene-371.rgba"
        alpha_only = b"\x00\x00\x00\xff"
        visible = b"\x02\x00\x00\xff"

        def launch(command, stdout, stderr, env):
            self.assertEqual(env["GODHAND_TEST_VOLUME_PERCENT"], "10")
            for path, pixel in ((capture, alpha_only), (later, visible)):
                path.write_bytes(pixel + bytes(size - 4))
                path.with_name(path.name + ".world.rgba").write_bytes(visible + bytes(size - 4))
            return self.fake_run(qa, trace)(command, stdout, stderr, env)

        with patch.object(tool.subprocess, "run", launch):
            tool.run(prepared)
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        options = {"expected_frontier": "00142060", "capture_series": True}
        result, _ = frontier.validate(self.snapshot, self.scratch, **options)
        frames = result["captures"]
        self.assertEqual([frame["scene_serial"] for frame in frames], [370, 371])
        self.assertEqual([frame["presented"] for frame in frames], [True, False])
        self.assertEqual([frame["composite"]["nonblack_rgb_pixels"] for frame in frames], [0, 1])
        self.assertEqual([frame["world"]["nonblack_rgb_pixels"] for frame in frames], [1, 1])
        later.with_name(later.name + ".world.rgba").write_bytes(bytes(size))
        with self.assertRaisesRegex(frontier.proof.ProofError, "SHA256 mismatch"):
            frontier.validate(self.snapshot, self.scratch, **options)

    def test_renderer_error_has_distinct_classification_and_no_success(self):
        prepared = self.prepare()
        qa = self.qa(playable_game_verified=False, frontier_module="main ELF", world_gpu_error=2)
        with patch.object(tool.subprocess, "run", self.fake_run(qa)), self.assertRaises(tool.proof.ProofError):
            tool.run(prepared)
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        result, _ = frontier.validate(self.snapshot, self.scratch, expected_native_error="world_gpu_error:2")
        self.assertEqual(result["classification"], "native-renderer-error")
        self.assertFalse(result["verification_success"])
        with self.assertRaisesRegex(frontier.proof.ProofError, "no native renderer errors"):
            frontier.validate(self.snapshot, self.scratch, expected_frontier="00142060")
        with self.assertRaisesRegex(frontier.proof.ProofError, "unexpected native error"):
            frontier.validate(self.snapshot, self.scratch, expected_native_error="world_gpu_error:3")

    def test_exact_command_always_hides_mutes_and_uses_absent_profile(self):
        command = self.prepare()["command"]
        self.assertEqual(command[0], str(self.exe))
        self.assertTrue(all(flag in command for flag in ("--hidden", "--muted", "--qa-new-game")))
        self.assertEqual(command[command.index("--profile") + 1], str(self.scratch / "profile-absent"))
        self.assertEqual(command[-4:], ["--qa-capture-frame", "370", "--max-ticks", "1100"])

    def test_capture_range_preserves_first_path_and_process_command(self):
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, 500, 370, 3)
        command = prepared["command"]
        self.assertEqual(command[-2:], ["--qa-capture-count", "3"])
        self.assertEqual(command[command.index("--qa-capture") + 1],
                         str(self.scratch / "first-scene-candidate.rgba"))
        with patch.object(tool.subprocess, "run", self.fake_run(self.qa())):
            tool.run(prepared)
        receipt = json.loads((self.scratch / "startup-process.json").read_text())
        self.assertEqual(receipt["command"], command)

    def test_capture_range_rejects_existing_scene_or_world_frame(self):
        for name in ("first-scene-candidate.scene-371.rgba",
                     "first-scene-candidate.scene-371.rgba.world.rgba"):
            path = self.scratch / name
            path.write_bytes(b"preserve")
            with self.subTest(name=name), self.assertRaises(tool.proof.ProofError):
                tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, 500, 370, 3)
            self.assertEqual(path.read_bytes(), b"preserve")
            path.unlink()

    def test_capture_range_bounds_rejected(self):
        for capture, count in ((370, 0), (370, tool.MAX_CAPTURE_COUNT + 1), (500, 2)):
            with self.subTest(capture=capture, count=count), self.assertRaises(tool.proof.ProofError):
                tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, 500, capture, count)
        self.assertFalse((self.scratch / "startup-run.lock").exists())

    def test_control_probe_requires_a_named_action_and_preserves_qa_flags(self):
        for action in ("walk", "run", "square", "approach-square"):
            with self.subTest(action=action):
                command = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg,
                                       control_probe=action)["command"]
                self.assertEqual(command[-2:], ["--qa-control", action])
                self.assertTrue(all(flag in command for flag in ("--hidden", "--muted", "--qa-new-game")))
        with self.assertRaises(tool.proof.ProofError):
            tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, control_probe="other")
        self.assertNotIn("--qa-control", self.prepare()["command"])

    def test_modified_launcher_is_rejected_before_outputs_are_reserved(self):
        runner = self.snapshot / "tools/run-startup-qa.py"
        runner.parent.mkdir()
        runner.write_bytes((ROOT / "tools/run-startup-qa.py").read_bytes())
        tool.require_frozen_runner(self.snapshot)
        runner.write_bytes(b"older launcher")
        with self.assertRaisesRegex(tool.proof.ProofError, "differs from the frozen snapshot"):
            tool.require_frozen_runner(self.snapshot)
        self.assertFalse((self.scratch / "startup-run.lock").exists())

    def test_title_load_uses_only_the_local_scratch_profile(self):
        args = (self.snapshot, self.scratch, self.iso, self.ffmpeg)
        with self.assertRaisesRegex(tool.proof.ProofError, "profile-load"):
            tool.prepare(*args, title_load=True)
        profile = self.scratch / "profile-load"
        profile.mkdir()
        command = tool.prepare(*args, title_load=True)["command"]
        self.assertIn("--qa-load", command)
        self.assertNotIn("--qa-new-game", command)
        self.assertEqual(command[command.index("--profile") + 1], str(profile.resolve()))
        with self.assertRaisesRegex(tool.proof.ProofError, "requires NewGame"):
            tool.prepare(*args, title_load=True, control_probe="approach-square")

    def test_modified_source_rejected_before_launch(self):
        self.source.write_bytes(b"changed")
        with self.assertRaises(tool.proof.ProofError): self.prepare()
        self.assertFalse((self.scratch / "startup-run.lock").exists())

    def test_modified_executable_rejected(self):
        self.exe.write_bytes(b"changed")
        with self.assertRaises(tool.proof.ProofError): self.prepare()

    def test_foreign_build_cohort_rejected(self):
        self.report["source_sha256"] = {"src/fixture.c": "0" * 64}
        self.write(self.report_path, self.report)
        with self.assertRaises(tool.proof.ProofError): self.prepare()

    def test_foreign_executable_and_wrong_target_rejected(self):
        for field, value in (("executable", str(self.root / "elsewhere.exe")), ("target", "native")):
            with self.subTest(field=field):
                report = dict(self.report); report[field] = value; self.write(self.report_path, report)
                with self.assertRaises(tool.proof.ProofError): self.prepare()

    def test_existing_outputs_and_profile_are_never_overwritten(self):
        for name in ("startup-run.lock", "startup-newgame.json", "startup-process.json", "startup-newgame.stderr.log",
                     "first-scene-candidate.rgba", "first-scene-candidate.rgba.world.rgba", "profile-absent"):
            path = self.scratch / name; path.write_bytes(b"preserve")
            with self.subTest(name=name), self.assertRaises(tool.proof.ProofError): self.prepare()
            self.assertEqual(path.read_bytes(), b"preserve"); path.unlink()

    def test_test_child_volume_is_ten_without_changing_parent_or_mute(self):
        for index, value in enumerate((None, '95')):
            parent = {} if value is None else {'GODHAND_TEST_VOLUME_PERCENT': value}
            prepared = tool.prepare(self.snapshot, self.root/f'volume-{index}', self.iso, self.ffmpeg, build_scratch=self.scratch)
            with isolated_environment( parent, clear=True), patch.object(tool.subprocess, 'run', self.fake_run(self.qa())):
                result = tool.run(prepared)
                self.assertEqual(tool.os.environ.get('GODHAND_TEST_VOLUME_PERCENT'), value)
            receipt = json.loads((prepared['scratch']/'startup-process.json').read_text())
            self.assertEqual(receipt['test_volume_percent'], 10)
            self.assertIn('--muted', receipt['command'])

    def test_strict_frontier_exit_keeps_process_and_exact_hashes(self):
        with patch.object(tool.subprocess, "run", self.fake_run(self.qa())):
            result = tool.run(self.prepare())
        self.assertEqual(result["frontier"], "00142060"); self.assertEqual(result["exit_code"], 4)
        receipt = json.loads((self.scratch / "startup-process.json").read_text())
        self.assertEqual(receipt["executable_sha256_before"], receipt["executable_sha256_after"])
        self.assertIn("--muted", receipt["command"])
        with self.assertRaises(tool.proof.ProofError): self.prepare()

    def test_actual_device_error_rejected_but_receipt_retained(self):
        with patch.object(tool.subprocess, "run", self.fake_run(self.qa(world_gpu_error=2))):
            with self.assertRaises(tool.proof.ProofError): tool.run(self.prepare())
        self.assertTrue((self.scratch / "startup-process.json").is_file())

    def test_launch_failure_keeps_failure_receipt(self):
        with patch.object(tool.subprocess, "run", side_effect=OSError("fixture launch failure")):
            with self.assertRaises(tool.proof.ProofError): tool.run(self.prepare())
        receipt = json.loads((self.scratch / "startup-process.json").read_text())
        self.assertIn("launch_error", receipt); self.assertNotIn("exit_code", receipt)

    def test_wall_timeout_keeps_partial_log_fingerprints_without_native_exit(self):
        prepared = tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, trace_native_input=True)
        self.assertIn("--trace-native-input", prepared["command"])

        def interrupted(command, stdout, stderr, timeout, env):
            self.assertEqual(timeout, 20)
            stdout.write(b'{"ticks":')
            stderr.write(b'QA_GAME_OVER_STATUS {"menu_scene":0}\n'
                         b'NATIVE_INPUT {"tick":45,"room":261}\n'
                         b'NATIVE_INPUT {"tick":46}\n'
                         b'NATIVE_INPUT {"tick":47}')
            raise subprocess.TimeoutExpired(command, timeout)

        with patch.object(tool.subprocess, "run", interrupted):
            with self.assertRaisesRegex(tool.proof.ProofError, "wall-timeout expired"):
                tool.run(prepared, wall_timeout=20)
        receipt = json.loads((self.scratch / "startup-process.json").read_text())
        self.assertEqual(receipt["wait_outcome"], "timed_out")
        self.assertEqual(receipt["wall_timeout_seconds"], 20)
        self.assertNotIn("exit_code", receipt)
        self.assertNotIn("launch_error", receipt)
        self.assertEqual(receipt["observations_unvalidated"], {
            "last_native_input": {"tick": 46},
            "game_over_status": {"menu_scene": 0},
        })
        self.assertEqual(receipt["outputs_sha256"], {
            name: tool.proof.digest(self.scratch / name)
            for name in ("startup-newgame.json", "startup-newgame.stderr.log")
        })

    def test_wall_timeout_option_keeps_actual_exit_validation(self):
        prepared = self.prepare()
        self.assertNotIn("--trace-native-input", prepared["command"])

        def exited(command, stdout, stderr, timeout, env):
            self.assertEqual(timeout, 20)
            return self.fake_run(self.qa(world_gpu_error=2))(command, stdout, stderr, env)

        with patch.object(tool.subprocess, "run", exited):
            with self.assertRaisesRegex(tool.proof.ProofError, "world_gpu_error"):
                tool.run(prepared, wall_timeout=20)
        receipt = json.loads((self.scratch / "startup-process.json").read_text())
        self.assertEqual(receipt["wait_outcome"], "exited")
        self.assertEqual(receipt["exit_code"], 4)
        self.assertEqual(receipt["observations_unvalidated"], {})

    def test_invalid_wall_timeout_does_not_reserve_outputs(self):
        prepared = self.prepare()
        for invalid in (0, -1, True):
            with self.subTest(invalid=invalid), self.assertRaisesRegex(tool.proof.ProofError, "positive"):
                tool.run(prepared, wall_timeout=invalid)
        self.assertFalse((self.scratch / "startup-run.lock").exists())

    def test_frame_bounds_rejected(self):
        for ticks, capture in ((0, 370), (100, 370), (1100, 0), (100001, 370)):
            with self.subTest(ticks=ticks, capture=capture), self.assertRaises(tool.proof.ProofError):
                tool.prepare(self.snapshot, self.scratch, self.iso, self.ffmpeg, ticks, capture)


if __name__ == "__main__":
    unittest.main()
