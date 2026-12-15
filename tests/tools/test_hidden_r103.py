"""No EXE, device or desktop is required for the hidden R103 smoke tests."""
import os
import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2] / "tools"
sys.path.insert(0, str(TOOLS))
import check_hidden_r103 as check

spec = importlib.util.spec_from_file_location("r103_driver", TOOLS / "run-hidden-r103.py")
driver = importlib.util.module_from_spec(spec)
spec.loader.exec_module(driver)


class HiddenR103(unittest.TestCase):
    def setUp(self):
        base = check.work_root(check.PROJECT) / "verification"
        base.mkdir(parents=True, exist_ok=True)
        tmp = tempfile.TemporaryDirectory(dir=base)
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.case = self.root / "case"
        self.ref = self.root / "reference"
        self.snapshot = self.root / "source/analysis/source-snapshot.json"
        self.receipt = self.root / "native/receipt.json"
        self.report = self.receipt.parent / "build-report.json"
        exe = self.receipt.parent / "godhand-windows.exe"
        self.receipt.parent.mkdir()
        self.snapshot.parent.mkdir(parents=True)
        exe.write_bytes(b"NATIVE_TEST_SESSION_VOLUME fixture only")
        sources = {"src/main.cpp": "1"*64}
        driver.save(self.snapshot, dict(source_sha256=sources, clean_git_head=dict(verified=True, head="a"*40)))
        build = dict(target="native", archived_executable=str(exe), executable_sha256=check.proof.digest(exe))
        driver.save(self.report, dict(build, source_sha256=sources, status="built",
                    steps=[dict(name=name, command=["compiler"], returncode=0) for name in ("compile-cxx-main", "link")]))
        driver.save(self.receipt, dict(build, returncode=0, report_fresh=True, report_sha256=check.proof.digest(self.report),
                    command=["python", "-B", str(self.snapshot.parent.parent / "tools/build-windows.py")]))
        (self.ref / "profile").mkdir(parents=True)
        card = self.ref / "profile/slot"
        card.write_bytes(b"private fixture")
        driver.save(self.ref / "launch.json", dict(card_before={"slot": check.proof.digest(card)}))
        self.iso, self.ffmpeg = self.root / "input.iso", self.root / "ffmpeg.exe"
        self.iso.touch()
        self.ffmpeg.touch()
        self.args = type("Args", (), dict(case=self.case, reference=self.ref, snapshot=self.snapshot,
                         receipt=self.receipt, receipt_sha256=check.proof.digest(self.receipt),
                         iso=self.iso, ffmpeg=self.ffmpeg, forward_ticks=12, first_hit=False))

    def trial(self, hold=12, hit=False):
        self.args.forward_ticks = hold
        self.args.first_hit = hit
        case, launch = driver.prepare(self.args)
        driver.save(case / "pid.json", dict(pid=10, argv=launch["argv"]))
        lines, events, captures, volumes = [], [], [], []
        def emit(tag, data):
            lines.append(tag + " " + json.dumps(data) + "\n")

        def post(message, key=0):
            event = dict(pid=10, hwnd=42, tick=tick, message=message, key=key)
            events.append(event)
            return event

        for backend in ("xaudio2", "movie", "adx"):
            volumes.append(dict(status="applied", pid=10, backend=backend, matched_sessions=1, readback_count=1,
                                muted_sessions=0, requested_percent=10, session_gain=.1,
                                min_session_gain=.1, max_session_gain=.1))
            emit("NATIVE_TEST_SESSION_VOLUME", volumes[-1])
        requested = []
        route = driver.Route(hold, post, requested.append, first_hit=hit)
        tick = 0
        post(7)
        attack = 19 + max(27, hold+3) + 1 + (20 if hit else 0)
        for tick in range(1, attack+26):
            room = 32 if tick < 19 else 259
            ax = 127 if 20 <= tick < 20 + hold else 0
            pressed = 64 if tick in (2, 8, 14) else 128 if tick == attack else 0
            release = 64 if tick in (4, 10, 16) else 128 if tick == attack+2 else 0
            digital = 64 if tick in (2, 3, 8, 9, 14, 15) else 128 if tick in (attack, attack+1) else 0
            pad = dict(pressed=pressed, released=release, digital=digital, held=digital, focused=1,
                       axes=[0, ax, 0, 0], synthetic=False)
            player = dict(ready=1, updates=tick, hp=100, state_entry=check.IDLE, position_bits=[int(tick >= 20)*0x3f800000, 0, 0],
                          state=[0, 11, int(tick > attack)] if tick >= attack else [0, 0, 1])
            row = dict(tick=tick, room=room, game_state=4, event_state=0, scene_presents=tick, frontier="00000000",
                       save_map=dict(active=tick == 13, phase=5, selected=1), title=dict(live=False),
                       card=dict(load_mode=True, load_phase=2, present_mask=3,
                                 phase={1: 3, 7: 4}.get(tick, 6), subphase=1), player=player, input=pad)
            emit("NATIVE_INPUT", row)
            group = [dict(tick=tick, room=room, room_epoch=1, stamp=k, handle=4+k, kind=516, dependency=532+k, hp=40)
                     for k in range(2)] if room == 259 else []
            if hit and group:
                group.append(dict(tick=tick, room=room, room_epoch=1, stamp=2, handle=6, kind=516,
                                  dependency=512, hp=74 if tick < attack+11 else 71,
                                  position_bits=[0x40c00000 if tick < attack-1 else 0x40000000, 0, 0],
                                  state=[0, 6, 1] if tick < attack+11 else [1, 0, 1]))
            for e in group:
                emit("NATIVE_ENEMY_STATE", e)
            emit("NATIVE_ENEMY_ROSTER", dict(tick=tick, room=room, room_epoch=1, status=0, count=len(group)))
            if route.observe(row, group, captures):
                post(16)
                break
            if requested and tick == requested[0]:
                info = dict(token=1, status="captured", width=640, height=480, present_serial=70,
                            source="swapchain-backbuffer-before-present")
                emit("NATIVE_WINDOW_CAPTURE", info)
                captures.append(dict(after_tick=tick, info=info))
        self.assertEqual(tick, attack+25)
        capture = case / "capture"
        (capture / "request.txt").write_bytes(b"1\n")
        rgba = capture / "backbuffer-1.rgba"
        rgba.write_bytes(bytes([10, 20, 30, 255]) * (640*480))
        driver.save(capture / "backbuffer-1.json", dict(info, format="RGBA8", bytes=rgba.stat().st_size))
        terminal = dict(exit_code=0, hidden=True, muted=True, ticks=tick, prefix_mode=False, synthetic_input=False,
                        room="0103", game_state=4, world_packets_submitted=1, scene_frames_presented=tick,
                        frontier="00000000", window_error=4, host_error=0, subsystem_error=0,
                        renderer_error=0, effect_post_error=0, world_gpu_error=0, host_phase=0)
        (case / "stdout.log").write_bytes((json.dumps(terminal)+"\n").encode())
        (case / "stderr.log").write_bytes("".join(lines).encode())
        record = dict(launch, pid=10, events=events, captures=captures, volume=volumes, trace_rows_observed=tick,
                      foreground_before=7, foreground_after=7,
                      close_reason="route-owned-WM_CLOSE", close_observed_tick=tick, capture_request_tick=requested[0],
                      returncode=0, profile_after=launch["profile_before"], reference_after=launch["profile_before"],
                      pixels_sha256=check.proof.digest(rgba),
                      output_sha256={f:check.proof.digest(case / f) for f in ("stderr.log", "stdout.log")})
        driver.save(case / "process.json", record)
        return record

    def test_complete_offline_route_and_rejections(self):
        with patch.object(driver.subprocess, "Popen", side_effect=AssertionError("offline only")):
            record = self.trial()
            checked = check.verify(self.case)
            self.assertEqual((checked["square"], checked["capture"]["ticks"]), (47, [52, 53]))
            self.assertTrue(checked["roster_and_hp_unchanged"])
            for mutation in ("owner", "edge", "capture", "watchdog", "gain", "duplicate", "qa", "visible", "changed card"):
                with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                    data = json.loads(json.dumps(record))
                    if mutation == "owner":
                        data["events"][2]["pid"] += 1
                    if mutation == "edge":
                        data["events"][-3]["received"] += 1
                    if mutation == "capture":
                        data["pixels_sha256"] = "0"*64
                    if mutation == "watchdog":
                        data["forced_cleanup"] = True
                    if mutation == "gain":
                        data["volume"][0]["session_gain"] = 1
                    if mutation == "duplicate":
                        data["captures"] *= 2
                    if mutation == "qa":
                        data["argv"].append("--qa-load")
                    if mutation == "visible":
                        data["argv"][7] = "--show"
                    if mutation == "changed card":
                        (self.case / "profile/slot").write_bytes(b"changed")
                    (self.case / "process.json").write_text(json.dumps(data))
                    check.verify(self.case)

    def test_longer_forward(self):
        self.trial(45)
        self.assertEqual(check.verify(self.case)["square"], 68)
        with self.assertRaisesRegex(ValueError, "first-hit"):
            check.verify(self.case, require_first_hit=True)

    def test_first_hit_waits_for_same_enemy_and_actual_presentation(self):
        record = self.trial(hit=True)
        result = check.verify(self.case, require_first_hit=True)
        self.assertEqual((result["square"], result["capture"]["ticks"]), (67, [78, 79]))
        self.assertEqual((result["first_hit"]["hp_before"], result["first_hit"]["hp_after"]), (74, 71))
        trace = self.case / "stderr.log"
        rows = check.ordinary.trace_rows(trace)
        groups, _ = check.observations(trace, rows)
        for field, value in [("handle", 9), ("room_epoch", 2), ("dependency", 513), ("stamp", 3),
                             ("hp", 74), ("hp", 75), ("state", [0, 6, 1]), ("position_bits", [0x41000000, 0, 0])]:
            with self.subTest(field=field):
                original = groups[77][-1]
                groups[77][-1] = dict(original, **{field:value})
                with self.assertRaises(ValueError):
                    check.opening_hit(rows, groups, 19, record["events"][-3], 78, result["capture"])
                groups[77][-1] = original
        with self.assertRaisesRegex(ValueError, "late"):
            check.opening_hit(rows, groups, 19, record["events"][-3], 78, dict(ticks=[80,81]))
        groups[76][-1]["state"] = [1, 0, 1]
        with self.assertRaisesRegex(ValueError, "reaction"):
            check.opening_hit(rows, groups, 19, record["events"][-3], 78, result["capture"])
        groups[76][-1]["state"] = [0, 6, 1]
        groups[76][-1]["hp"] = 73
        with self.assertRaisesRegex(ValueError, "earlier"):
            check.opening_hit(rows, groups, 19, record["events"][-3], 78, result["capture"])
        groups[76][-1]["hp"] = 74
        rows[76]["player"]["state"] = [0, 0, 1]
        with self.assertRaisesRegex(ValueError, "interrupted"):
            check.opening_hit(rows, groups, 19, record["events"][-3], 78, result["capture"])

    def test_mismatched_receipt_and_existing_case(self):
        self.args.receipt_sha256 = "f"*64
        with self.assertRaisesRegex(ValueError, "SHA256"):
            driver.prepare(self.args)
        self.assertFalse(self.case.exists())
        self.case.mkdir()
        with self.assertRaisesRegex(ValueError, "fresh"):
            driver.prepare(self.args)

    def test_qa_compile_define_rejected_even_with_fresh_hashes(self):
        build = json.loads(self.report.read_bytes())
        build["steps"][0]["command"].append("-DGH_NATIVE_STARTUP_QA=1")
        self.report.write_text(json.dumps(build))
        receipt = json.loads(self.receipt.read_bytes())
        receipt["report_sha256"] = check.proof.digest(self.report)
        self.receipt.write_text(json.dumps(receipt))
        self.args.receipt_sha256 = check.proof.digest(self.receipt)
        with self.assertRaisesRegex(ValueError, "QA build"):
            driver.prepare(self.args)

    def test_no_hardlinked_card(self):
        driver.prepare(self.args)
        copy = self.case / "profile/slot"
        copy.unlink()
        os.link(self.ref / "profile/slot", copy)
        expected = check.card(check.proof.Inputs(), self.ref)
        with self.assertRaisesRegex(ValueError, "shared"):
            check.check_copy(check.proof.Inputs(), self.case, self.ref, expected)

    def test_reject_roster_wrong_tick_and_duplicate_capture(self):
        row = dict(tick=1, room=259)
        with self.assertRaisesRegex(ValueError, "roster"):
            check.roster(row, [], dict(tick=2, count=0, status=0, room=259))
        self.trial()
        trace = self.case / "stderr.log"
        lines = trace.read_bytes().splitlines(keepends=True)
        lines.append(next(x for x in lines if x.startswith(b"NATIVE_WINDOW_CAPTURE ")))
        trace.write_bytes(b"".join(lines))
        with self.assertRaisesRegex(ValueError, "capture"):
            check.observations(trace, check.ordinary.trace_rows(trace))

    def test_wrong_capture_tick_and_unrequested_controller_input(self):
        record = self.trial()
        trace = self.case / "stderr.log"
        rows = check.ordinary.trace_rows(trace)
        rows[4]["input"]["digital"] = 128
        with self.assertRaisesRegex(ValueError, "unexplained"):
            check.actions(record, rows)
        record["captures"][0]["after_tick"] = 46
        with self.assertRaisesRegex(ValueError, "outside Square"):
            check.capture(check.proof.Inputs(), self.case, record, rows, record["captures"], 47)

    def test_missing_delivery_cannot_advance_menu(self):
        events = []
        def post(message, key):
            events.append(dict(message=message, key=key, tick=1))
            return events[-1]
        route = driver.Route(12, post, self.fail)
        row = dict(tick=1, frontier="00000000", room=32, player={}, title={}, save_map=dict(active=False),
                   card=dict(load_mode=True, load_phase=2, phase=3, subphase=1, present_mask=3),
                   input=dict(focused=1, synthetic=False, pressed=0, digital=0, axes=[0]*4))
        route.observe(row, [], [])
        row["tick"] = 31
        with self.assertRaisesRegex(ValueError, "no press acknowledged"):
            route.observe(row, [], [])
        self.assertEqual(len(events), 1)


if __name__ == "__main__":
    unittest.main()
