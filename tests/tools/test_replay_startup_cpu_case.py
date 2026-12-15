import importlib.util
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from types import SimpleNamespace
from unittest.mock import patch
if __package__:
    from .test_check_ordinary_save_reload import save_record
    from .environment_test_support import isolate_fake_replay_quota, isolated_environment
else:
    from test_check_ordinary_save_reload import save_record
    from environment_test_support import isolate_fake_replay_quota, isolated_environment

SCRIPT = Path(__file__).resolve().parents[2] / "tools/replay-startup-cpu-case.py"
SPEC = importlib.util.spec_from_file_location("startup_cpu_case", SCRIPT)
CASE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CASE)


class LastCompleteTests(unittest.TestCase):
    def setUp(self):
        isolate_fake_replay_quota(self, CASE.cpu_quota)
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)

    def case(self, phase=0):
        rows = [dict(tick=i, phase=phase if i == 3 else 0,
                     frontier="001BC748" if i == 3 and phase else "00000000")
                for i in range(1, 4)]
        trace = "".join(f"QA_R200_APPLIED {i-1} 0 0 0 0 0 0 0 1\n"
                        + "QA_NATIVE_STATE " + json.dumps(row) + "\n"
                        for i, row in enumerate(rows, 1))
        trace += "CPU replay host cleanup complete\n"
        (self.root / "stderr.log").write_text(trace)
        proof = dict(status="verified-prefix", terminal=rows[-1], applied_samples=3,
                     host_cleanup={"status": "complete"}, trace_sha256=CASE.digest(self.root / "stderr.log"))
        self.proof(proof)
        return proof

    def proof(self, value):
        (self.root / "verification.json").write_text(json.dumps(value))

    def test_cap_included_and_failed_tick_excluded(self):
        for phase, through in ((0, 3), (1, 2)):
            self.case(phase)
            result = CASE.last_complete_bound(self.root)
            self.assertEqual(result["through_tick"], through)
            self.assertEqual(result["terminal_phase"], phase)
            self.assertEqual(result["verification_sha256"], CASE.digest(self.root / "verification.json"))

    def test_rejects_unverified_wrong_trace_terminal_and_missing_completion(self):
        for field, value in (("status", "failed"), ("trace_sha256", "0" * 64),
                             ("terminal", dict(tick=99)),
                             ("terminal", dict(tick=3.0, phase=0, frontier="00000000")),
                             ("applied_samples", 2),
                             ("host_cleanup", False)):
            with self.subTest(field=field):
                proof = self.case()
                proof[field] = value
                self.proof(proof)
                with self.assertRaises(ValueError):
                    CASE.last_complete_bound(self.root)

    def test_rejects_rehashed_truncated_missing_duplicate_and_failed_middle(self):
        for mutate in (lambda s: s.rstrip(),
                       lambda s: s.replace("QA_R200_APPLIED 1", "QA_R200_APPLIED 0"),
                       lambda s: s.replace('"tick": 2', '"tick": 3'),
                       lambda s: s.replace('"tick": 2, "phase": 0', '"tick": 2, "phase": 1'),
                       lambda s: s.replace("QA_R200_APPLIED 2 0 0 0 0 0 0 0 1\n", "")):
            proof = self.case()
            path = self.root / "stderr.log"
            path.write_text(mutate(path.read_text()))
            proof["trace_sha256"] = CASE.digest(path)
            self.proof(proof)
            with self.assertRaises(ValueError):
                CASE.last_complete_bound(self.root)

    def test_cli_modes_are_required_and_mutually_exclusive(self):
        args = [str(SCRIPT), "--reference", "ref", "--receipt", "receipt",
                "--destination", "out", "--from-tick", "1"]
        import contextlib
        import io
        for extra in ([], ["--through-tick", "2", "--through-last-complete"]):
            with patch.object(sys, "argv", args + extra), contextlib.redirect_stderr(io.StringIO()):
                with self.assertRaises(SystemExit) as raised:
                    CASE.main()
                self.assertEqual(raised.exception.code, 2)
        with patch.object(sys, "argv", args + ["--through-last-complete"]), patch.object(CASE, "replay") as replay:
            CASE.main()
            self.assertTrue(replay.call_args.args[0].through_last_complete)

    def reference(self, *, legacy=False, phase=0):
        proof = self.case(phase)
        if legacy:
            trace = self.root / "stderr.log"
            trace.write_text(trace.read_text().replace("CPU replay host cleanup complete\n", ""))
            proof.pop("host_cleanup")
            proof["trace_sha256"] = CASE.digest(trace)
        name = "BASLUS-21503GODHD000"
        card = self.root / "profile" / name / name
        card.parent.mkdir(parents=True, exist_ok=True)
        card.write_bytes(save_record(0x103))
        tape = self.root / "pad.txt"
        tape.write_text("".join(f"{i} 0 0 0 0 0 0 0 1\n" for i in range(3)))
        (self.root / "launch.json").write_text(json.dumps(dict(
            argv=["unavailable.exe", "unavailable.iso", "unavailable-ffmpeg.exe", "profile", "3",
                  "--raw-r200-tape", str(tape)], card_before=CASE.card_files(self.root / "profile"),
            tape_sha256=CASE.digest(tape))))
        last = 3 - phase
        comparison = dict(status="matched", from_tick=1, through_tick=last, raw_from_index=0,
                          matched=dict(raw=last, state=last), selected_fields="all JSON fields",
                          explicitly_ignored_fields=[])
        (self.root / "comparison.json").write_text(json.dumps(comparison))
        proof.update(compared=comparison["matched"], comparison_sha256=CASE.digest(self.root / "comparison.json"))
        self.proof(proof)
        return proof

    def test_offline_reference_checks_legacy_card_input_prefix_and_terminal_without_launch(self):
        for phase in (0, 1):
            self.reference(legacy=True, phase=phase)
            with patch.object(CASE.subprocess, "Popen") as spawn, patch.object(CASE, "replay") as replay:
                result = CASE.check_reference(self.root)
            spawn.assert_not_called()
            replay.assert_not_called()
            self.assertEqual(result["status"], "existing-reference-checked")
            self.assertEqual(result["completed_trace"]["through_tick"], 3 - phase)
            self.assertEqual(result["completed_trace"]["mode"], "existing-trace-completed-bound")
            self.assertEqual(result["terminal"]["phase"], phase)
            self.assertEqual(result["host_cleanup"], {"status": "not-recorded"})
            self.assertEqual(result["input"]["matched_trace_samples"], 3)
            self.assertEqual(next(iter(result["starting_card"]["validated_slots"].values()))["target_room"], 0x103)
            self.assertIn("does not verify a new build, another room/path", result["scope"])
            with self.assertRaises(ValueError):
                CASE.last_complete_bound(self.root)  # Legacy support must not weaken replay admission.

    def test_offline_reference_rejects_changed_card_tape_comparison_and_rehashed_input(self):
        for field in ("card", "tape", "comparison", "trace"):
            with self.subTest(field=field):
                proof = self.reference()
                if field == "card":
                    next((self.root / "profile").rglob("BASLUS-21503GODHD000/BASLUS-21503GODHD000")).write_bytes(b"changed")
                elif field == "tape":
                    (self.root / "pad.txt").write_text("0 0")
                elif field == "comparison":
                    (self.root / "comparison.json").write_text("{}")
                else:
                    trace = self.root / "stderr.log"
                    trace.write_text(trace.read_text().replace("QA_R200_APPLIED 1 0", "QA_R200_APPLIED 1 1"))
                    proof["trace_sha256"] = CASE.digest(trace)
                    self.proof(proof)
                with self.assertRaises(ValueError):
                    CASE.check_reference(self.root)

    def test_offline_reference_rechecks_rehashed_save_checksum_and_prefix_range(self):
        proof = self.reference()
        card = self.root / "profile/BASLUS-21503GODHD000/BASLUS-21503GODHD000"
        data = bytearray(card.read_bytes())
        data[0x40] ^= 1
        card.write_bytes(data)
        path = self.root / "launch.json"
        launch = json.loads(path.read_bytes())
        launch["card_before"] = CASE.card_files(self.root / "profile")
        path.write_text(json.dumps(launch))
        with self.assertRaisesRegex(ValueError, "checksum"):
            CASE.check_reference(self.root)
        proof = self.reference(phase=1)
        path = self.root / "comparison.json"
        comparison = json.loads(path.read_bytes())
        comparison.update(through_tick=3, matched=dict(raw=3, state=3))
        path.write_text(json.dumps(comparison))
        proof.update(compared=comparison["matched"], comparison_sha256=CASE.digest(path))
        self.proof(proof)
        with self.assertRaisesRegex(ValueError, "matched completed prefix"):
            CASE.check_reference(self.root)

    def test_offline_cli_does_not_require_replay_options_and_rejects_them(self):
        import contextlib
        import io
        self.reference()
        argv = [str(SCRIPT), "--reference", str(self.root), "--check-reference"]
        with patch.object(sys, "argv", argv), contextlib.redirect_stdout(io.StringIO()) as out:
            CASE.main()
        self.assertEqual(json.loads(out.getvalue())["status"], "existing-reference-checked")
        with patch.object(sys, "argv", argv + ["--tick-cap", "3"]), contextlib.redirect_stderr(io.StringIO()):
            with self.assertRaises(SystemExit) as error:
                CASE.main()
            self.assertEqual(error.exception.code, 2)

    def test_offline_reference_rejects_an_unpinned_time_schedule(self):
        self.reference()
        path = self.root / "launch.json"
        launch = json.loads(path.read_bytes())
        launch["movie_poll_schedule"] = str(self.root / "movie0-polls.txt")
        path.write_text(json.dumps(launch))
        with self.assertRaisesRegex(ValueError, "requires a path and hash"):
            CASE.check_reference(self.root)

    def test_offline_reference_checks_fast_request_readback_and_zero_waits(self):
        proof = self.reference()
        path = self.root / "launch.json"
        launch = json.loads(path.read_bytes())
        schedule = self.root / "movie0-polls.txt"
        values = list(range(90)) + [95]
        schedule.write_bytes(''.join(f'{v}\n' for v in values).encode('ascii'))
        launch.update(movie_poll_schedule=str(schedule), movie_poll_schedule_sha256=CASE.digest(schedule),
                      fast_movie_polls_requested=True)
        path.write_text(json.dumps(launch))
        trace = self.root / "stderr.log"
        rows = ('QA_MOVIE0_READ_POLLS ' + json.dumps(values) + '\n' +
                'QA_CPU_OBSERVATION_TIMING {"schema":1,"movie_sleeps":0,"movie_sleep_seconds":0}\n' +
                'QA_CPU_FAST_MOVIE_POLLS 95\n')
        trace.write_text(rows + trace.read_text())
        proof.update(trace_sha256=CASE.digest(trace), movie_read_timing=dict(
            status="matched", reads=91, skipped_sleeps=95, schedule_sha256=CASE.digest(schedule)))
        self.proof(proof)
        self.assertEqual(CASE.check_reference(self.root)["status"], "existing-reference-checked")
        for conflict in (dict(display_refresh={"mode": "native-dwm"}), dict(window_cadence_from_tick_requested=1),
                         dict(argv=launch["argv"] + ["--qa-refresh-native"])):
            with patch.dict(launch, conflict):
                path.write_text(json.dumps(launch))
                with self.assertRaisesRegex(ValueError, "pacing settings"):
                    CASE.check_reference(self.root)
        path.write_text(json.dumps(launch))
        proof["movie_read_timing"]["skipped_sleeps"] = 90
        self.proof(proof)
        with self.assertRaisesRegex(ValueError, "timing differs"):
            CASE.check_reference(self.root)

    def test_offline_legacy_cleanup_cannot_be_explicit_null(self):
        proof = self.reference(legacy=True)
        proof["host_cleanup"] = None
        self.proof(proof)
        with self.assertRaisesRegex(ValueError, "trace/verification binding"):
            CASE.check_reference(self.root)

    def test_offline_legacy_failed_cleanup_is_rejected(self):
        proof = self.reference(legacy=True)
        path = self.root / "stderr.log"
        path.write_text(path.read_text() + "CPU replay host cleanup failed\n")
        proof["trace_sha256"] = CASE.digest(path)
        self.proof(proof)
        with self.assertRaisesRegex(ValueError, "trace/verification binding"):
            CASE.check_reference(self.root)


class SharedExecutableTests(unittest.TestCase):
    def test_shared_linker_target_and_its_alias_are_rejected_before_launch(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'test-tools/build/windows-startup-cpu-qa/probe-startup-cpu.exe'
            path.parent.mkdir(parents=True)
            path.write_bytes(b'not executed')
            with self.assertRaisesRegex(ValueError, 'shared linker output'):
                CASE.require_private_cpu_executable(path)
            with self.assertRaisesRegex(ValueError, 'shared linker output'):
                CASE.require_private_cpu_executable(path.parent / '..' / path.parent.name / path.name)

    def test_archived_copy_with_same_basename_is_allowed(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'case/startup-cpu-qa/probe-startup-cpu.exe'
            self.assertEqual(CASE.require_private_cpu_executable(path), path.resolve())


class RecordedCaseTests(unittest.TestCase):
    def make_slot_write(self, clock=bytes(8)):
        self.args.expect_save_slot = 1
        self.args.through_tick = 1
        valid = self.root / "valid.bin"
        valid.write_bytes(save_record(0x103, clock=clock))
        self.program.write_text(
            "import json,sys,pathlib\n"
            "card=pathlib.Path(sys.argv[2]); name='BASLUS-21503GODHD001'\n"
            "slot=card/name;slot.mkdir()\n"
            f"(slot/name).write_bytes(pathlib.Path({str(valid)!r}).read_bytes())\n"
            "for icon in ('icon.sys','godh0.ico'): (slot/icon).write_bytes(b'icon')\n"
            "for i in range(3):\n"
            " print(f'QA_R200_APPLIED {i} 0 0 0 0 0 0 0 1',file=sys.stderr)\n"
            " row=dict(tick=i+1,frontier='00000000')\n"
            " if i: row['card']=[14,i-1,0,0,1 if i==1 else 3]\n"
            " print('QA_NATIVE_STATE '+json.dumps(row),file=sys.stderr)\n"
            "sys.exit(3)\n")
        CASE.replay(self.args)
        return self.args.destination

    def test_save_variant_preserves_its_starting_card_for_replay(self):
        case = self.make_slot_write()
        self.assertEqual(CASE.card_files(case / "profile"), CASE.card_files(self.ref / "profile"))
        launch = json.loads((case / "launch.json").read_bytes())
        self.assertEqual(Path(launch["argv"][3]), case / "written-profile")
        save = json.loads((case / "verification.json").read_bytes())["slot_write"]
        self.assertEqual((save["slot"], save["operation"], save["verified_tick"], save["target_room"]),
                         (1, "create", 3, 0x103))
        self.assertEqual(CASE.card_files(case / "written-profile"), save["profile_after"])

    def test_reopen_uses_the_new_writers_files_and_records_its_identity(self):
        original = self.make_slot_write(bytes.fromhex("00 01 02 03 00 03 12 26"))
        self.args.destination = self.root / "second-writer"
        fresh = self.make_slot_write(bytes.fromhex("00 02 02 03 00 03 12 26"))
        old_files = CASE.card_files(original / "written-profile")
        profile, new_files, source = CASE.replacement_card([original, fresh], old_files)
        self.assertEqual(profile, fresh / "written-profile")
        self.assertEqual(new_files, CASE.card_files(profile))
        self.assertNotEqual(new_files, old_files)
        self.assertEqual(source["fresh_verification_sha256"], CASE.digest(fresh / "verification.json"))
        self.assertFalse(source["byte_identical"])
        self.assertEqual(source["fresh_local_time"], "2026-12-03T03:02:02")
        with self.assertRaisesRegex(ValueError, "recorded load did not start"):
            CASE.replacement_card([original, fresh], {})
        (fresh / "written-profile/BASLUS-21503GODHD001/icon.sys").write_bytes(b"changed icon")
        with self.assertRaisesRegex(ValueError, "trace or card"):
            CASE.replacement_card([original, fresh], old_files)

    def test_reopen_rejects_a_changed_writer_trace(self):
        writer = self.make_slot_write()
        with (writer / "stderr.log").open("ab") as trace:
            trace.write(b"added after certification\n")
        with self.assertRaisesRegex(ValueError, "trace or card"):
            CASE.certified_write(writer)

    def test_overwrite_rejects_unrelated_changes_invalid_bytes_and_missing_card_completion(self):
        profile = self.root / "output"
        name = "BASLUS-21503GODHD000"
        (profile/name).mkdir(parents=True)
        record = profile/name/name
        record.write_bytes(save_record(0x102))
        before = CASE.card_files(profile)
        rows = [dict(tick=1, card=[14, 0, 0, 0, 1]), dict(tick=2, card=[14, 1, 0, 0, 1])]
        record.write_bytes(save_record(0x103))
        self.assertEqual(CASE.verify_written_slot(before, profile, 0, rows)["operation"], "overwrite")
        with self.assertRaisesRegex(ValueError, "missing completed"):
            CASE.verify_written_slot(before, profile, 0, rows[:1])
        extra = profile / "unrelated"
        extra.write_bytes(b"x")
        with self.assertRaisesRegex(ValueError, "only slot 0"):
            CASE.verify_written_slot(before, profile, 0, rows)
        extra.unlink()
        record.write_bytes(b"invalid")
        with self.assertRaisesRegex(ValueError, "record size"):
            CASE.verify_written_slot(before, profile, 0, rows)

    def test_reads_relative_case_owned_inputs_from_an_older_archive(self):
        receipt = self.ref / "launch.json"
        launch = json.loads(receipt.read_bytes())
        files = {"movie_poll_schedule": "movie0-polls.txt", "sound_exit_schedule": "sound-exit-waits.txt"}
        for key, filename in files.items():
            (self.ref / filename).write_bytes(b"sample")
            launch[key] = str(Path("old-work-dir") / filename)
        (self.ref / "segments-pad.txt").write_bytes(b"tape")
        launch["argv"][6] = str(Path("old-work-dir") / "segments-pad.txt")
        receipt.write_text(json.dumps(launch), encoding="utf8")
        normalized = CASE.recorded_launch(self.ref)
        for key, filename in files.items():
            self.assertEqual(Path(normalized[key]), self.ref / filename)
        self.assertEqual(Path(normalized["argv"][6]), self.ref / "segments-pad.txt")
        self.assertEqual(json.loads(receipt.read_bytes()), launch)

    def test_new_relative_run_records_portable_card_path(self):
        previous = Path.cwd()
        self.addCleanup(os.chdir, previous)
        os.chdir(self.root)
        self.args.destination = Path("relative-cpu-run")
        CASE.replay(self.args)
        argv = json.loads((self.args.destination / "launch.json").read_bytes())["argv"]
        profile = Path(argv[3])
        self.assertTrue(profile.is_absolute())
        self.assertEqual(profile, self.args.destination.resolve() / "profile")

    def test_enemy_observation_is_explicit_forwarded_and_verified(self):
        self.args.observe_enemies = [2, 3]
        self.args.through_tick = self.args.tick_cap = 3
        rows = ''.join('NATIVE_ENEMY_ROSTER ' + json.dumps(dict(tick=tick, room=257,
            room_epoch=7, count=0, status=0, player_yaw_bits=1065353216)) + '\n' for tick in (2, 3))
        suffix = "assert sys.argv[-3:]==['--observe-enemies','2','3']\n" + 'sys.stderr.write('+repr(rows)+')\n'
        suffix += 'import os\nassert os.environ["GODHAND_QA_CPU_FRONTIER"] == "1"\n'
        self.program.write_text(self.probe_text.replace('sys.exit(4)', suffix+'sys.exit(4)'))
        CASE.replay(self.args)
        launch = json.loads((self.args.destination/'launch.json').read_text())
        proof = json.loads((self.args.destination/'verification.json').read_text())
        self.assertEqual(launch['enemy_observation_requested']['first_tick'], 2)
        self.assertTrue(launch['native_frontier_requested'])
        self.assertEqual(proof['enemy_observation']['observed_ticks'], 2)
        self.assertTrue(proof['enemy_observation']['complete'])

    def test_enemy_observation_missing_rows_is_not_success(self):
        self.args.observe_enemies = [1, 2]
        with self.assertRaisesRegex(ValueError, 'missing enemy roster'):
            CASE.replay(self.args)

    def test_enemy_observation_never_inherits_reference_or_environment(self):
        path = self.ref/'launch.json'
        launch = json.loads(path.read_text())
        launch['argv'] += ['--observe-enemies', '1', '2', '--observe-r102-room', '1', '2']
        path.write_text(json.dumps(launch))
        suffix = ('import os\nassert "--observe-enemies" not in sys.argv\n'
                  'assert "--observe-r102-room" not in sys.argv\n'
                  'assert "GODHAND_QA_CPU_FRONTIER" not in os.environ\n'
                  'assert "GODHAND_TRACE_NATIVE_ENEMIES" not in os.environ\n')
        self.program.write_text(self.probe_text.replace('sys.exit(4)', suffix+'sys.exit(4)'))
        with isolated_environment( {'GODHAND_TRACE_NATIVE_ENEMIES':'1', 'GODHAND_QA_CPU_FRONTIER':'1'}):
            CASE.replay(self.args)
        launch = json.loads((self.args.destination/'launch.json').read_text())
        self.assertNotIn('enemy_observation_requested', launch)
        self.assertNotIn('native_frontier_requested', launch)
        self.assertNotIn('r102_room_observation_requested', launch)

    def test_explicit_refresh_native_is_forwarded_and_verified(self):
        self.args.qa_refresh_native = True
        with patch.object(CASE.display_field, 'verify', return_value={'display_refresh': {'status': 'fixture-verified'}}) as verify:
            CASE.replay(self.args)
        launch = json.loads((self.args.destination / 'launch.json').read_bytes())
        proof = json.loads((self.args.destination / 'verification.json').read_bytes())
        self.assertEqual(launch['argv'][-1], '--qa-refresh-native')
        self.assertEqual(launch['display_refresh']['mode'], 'native-dwm')
        self.assertEqual(proof['display_refresh']['status'], 'fixture-verified')
        self.assertEqual(verify.call_args.args[1]['display_refresh']['mode'], 'native-dwm')

    def test_explicit_refresh_recorded_is_copied_and_forwarded(self):
        tape = self.root / 'field.txt'
        tape.write_text('GODHAND_DWM_FIELD_TAPE_V1 ' + 'a' * 64 + '\n0 3 1 6 8 1560192477110 1560192643776 10000000 55556\n')
        self.args.qa_refresh_recorded = tape
        with patch.object(CASE.display_field, 'verify', return_value={}):
            CASE.replay(self.args)
        launch = json.loads((self.args.destination / 'launch.json').read_bytes())
        self.assertEqual(launch['argv'][-2], '--qa-refresh-recorded')
        self.assertEqual(Path(launch['argv'][-1]).read_bytes(), tape.read_bytes())
        self.assertEqual(launch['display_refresh']['planned'][0]['tick'], 3)

    def setUp(self):
        isolate_fake_replay_quota(self, CASE.cpu_quota)
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.ref = self.root / "reference"
        self.card = self.ref / "profile" / "slot"
        self.card.parent.mkdir(parents=True)
        self.card.write_text("original card")
        self.tape = self.root / "pad.txt"
        self.tape.write_text("".join(f"{i} 0 0 0 0 0 0 0 1\n" for i in range(3)))
        self.program = self.root / "fixture.py"
        self.probe_text = (
            "import json, sys\n"
            "for i in range(3):\n"
            " print(f'QA_R200_APPLIED {i} 0 0 0 0 0 0 0 1', file=sys.stderr)\n"
            " print('QA_NATIVE_STATE '+json.dumps(dict(tick=i+1,frontier='00000000')), file=sys.stderr)\n"
            "sys.exit(4)\n"
        )
        self.program.write_text(self.probe_text)
        # Launch the fixture itself. On Windows a venv launcher starts a second
        # process which can retain stderr after the owned launcher has exited.
        self.exe = Path(sys._base_executable)
        launch = {"argv": [str(self.exe), str(self.program), "codec", "old-profile", "3",
                           "--raw-r200-tape", str(self.tape)],
                  "card_before": {"slot": CASE.digest(self.card)}, "tape_sha256": CASE.digest(self.tape)}
        (self.ref / "launch.json").write_text(json.dumps(launch))
        self.receipt = self.root / "receipt.json"
        self.receipt.write_text(json.dumps({"target": "startup-cpu-qa", "report_fresh": True,
                                            "returncode": 0, "executable_sha256": CASE.digest(self.exe)}))
        text = "".join("QA_R200_APPLIED " + row + "\nQA_NATIVE_STATE " +
                       json.dumps({"tick": i + 1, "frontier": "00000000"}) + "\n"
                       for i, row in enumerate(self.tape.read_text().splitlines()))
        (self.ref / "stderr.log").write_text(text)
        self.args = SimpleNamespace(reference=self.ref, executable=self.exe, receipt=self.receipt,
                                    destination=self.root / "trial", from_tick=1, through_tick=2,
                                    tick_cap=None, movie_polls=None, variant_tape=None, ignore_scene=False,
                                    idle_timeout=CASE.DEFAULT_IDLE_TIMEOUT)

    def test_last_complete_replay_records_bound_and_preserves_caller_args(self):
        path = self.ref / "stderr.log"
        path.write_text(path.read_text().replace('"frontier":', '"phase": 0, "frontier":')
                        + "CPU replay host cleanup complete\n")
        terminal = dict(tick=3, phase=0, frontier="00000000")
        (self.ref / "verification.json").write_text(json.dumps(dict(
            status="verified-prefix", terminal=terminal, applied_samples=3,
            host_cleanup={"status": "complete"}, trace_sha256=CASE.digest(path))))
        self.program.write_text(self.probe_text.replace("dict(tick=i+1,frontier=", "dict(tick=i+1,phase=0,frontier="))
        self.args.through_tick = None
        self.args.through_last_complete = True
        CASE.replay(self.args)
        for name in ("launch.json", "verification.json"):
            result = json.loads((self.args.destination / name).read_bytes())
            self.assertEqual(result["through_tick"], 3)
            self.assertEqual(result["comparison_bound"]["through_tick"], 3)
            self.assertEqual(result["comparison_bound"]["mode"], "last-complete")
        self.assertIsNone(self.args.through_tick)

    def test_last_complete_bad_proof_rejects_before_output_or_launch(self):
        self.args.through_tick = None
        self.args.through_last_complete = True
        (self.ref / "verification.json").write_text(json.dumps(dict(status="failed")))
        with patch.object(CASE.subprocess, "Popen") as spawn:
            with self.assertRaises(ValueError):
                CASE.replay(self.args)
            spawn.assert_not_called()
        self.assertFalse(self.args.destination.exists())

    def test_cleanup_outcome_is_separate_from_verified_prefix_and_exit(self):
        cases = [
            ([], {"status": "unreported"}),
            (["CPU replay host cleanup complete"], {"status": "complete"}),
            (["CPU replay host cleanup failed"], {"status": "failed"}),
            (["Native game services cleanup failed (5, detail 3 at 00290770)",
              "CPU replay host cleanup failed"],
             {"status": "failed", "services": {"status": 5, "detail": 3, "address": "00290770"}}),
        ]
        for number, (messages, expected) in enumerate(cases):
            with self.subTest(expected=expected):
                self.args.destination = self.root / f"cleanup-{number}"
                tail = "".join(f"print({line!r}, file=sys.stderr)\n" for line in messages)
                self.program.write_text(self.probe_text.replace("sys.exit(4)", tail + "sys.exit(3)"))
                CASE.replay(self.args)
                report = json.loads((self.args.destination / "verification.json").read_text())
                self.assertEqual(report["host_cleanup"], expected)
                self.assertEqual((report["status"], report["exit"]), ("verified-prefix", 3))

    def test_contradictory_cleanup_diagnostics_reject_verification(self):
        messages = ("Native game services cleanup failed (5, detail 3 at 00290770)",
                    "CPU replay host cleanup complete")
        tail = "".join(f"print({line!r}, file=sys.stderr)\n" for line in messages)
        self.program.write_text(self.probe_text.replace("sys.exit(4)", tail + "sys.exit(3)"))
        with self.assertRaisesRegex(ValueError, "conflicting host cleanup diagnostics"):
            CASE.replay(self.args)
        self.assertFalse((self.args.destination / "verification.json").exists())

    def peripheral_fixture(self, row='3 0 1 1 4096 0 0 0 0 0 0 1', status=0, outcome=True):
        extra = ''
        if row is not None:
            extra += f"  print('QA_PERIPHERAL_INPUT {row}', file=sys.stderr)\n"
        if outcome:
            result = dict(tick=3, operation=40, pc='002BE200', argument=0,
                          status=status, detail=1 if status else 0, ready=0, sync_completed=12)
            extra += f"  print('NATIVE_SOFT_RESET_STEP '+json.dumps({result!r}), file=sys.stderr)\n"
        text = self.probe_text.replace(" print('QA_NATIVE_STATE", ' if i==2:\n' + extra + " print('QA_NATIVE_STATE")
        self.program.write_text(text)

    def configure_peripheral(self, text='3 0 1 1 4096 0 0 0 0 0 0 1\n', origin='authored-test'):
        self.extra = self.root/'extra.txt'
        self.extra.write_bytes(text.encode('ascii'))
        self.args.peripheral_input_tape = self.extra
        self.args.peripheral_input_origin = origin

    def ordinary_peripheral_source(self):
        folder = self.root/'ordinary-source'
        folder.mkdir()
        controls = dict(synthetic=False, analog_valid=1, focused=1, connected=1,
                        digital=0x40, wire=[128]*4)
        observation = dict(tick=3, ordinal=0, input=controls)
        (folder/'stderr.log').write_text('NATIVE_PERIPHERAL_INPUT '+json.dumps(observation)+'\n')
        (folder/'stdout.log').write_text(json.dumps(dict(synthetic_input=False, hidden=False,
                                                       prefix_mode=False, exit_code=4)))
        process = dict(argv=[str(self.exe)], returncode=4, exe_sha256=CASE.digest(self.exe))
        for name in ('stdout.log', 'stderr.log'):
            process[name+'_sha256'] = CASE.digest(folder/name)
        path = folder/'process.json'
        path.write_text(json.dumps(process))
        return path

    def retained_peripheral_reference(self):
        self.configure_peripheral()
        self.peripheral_fixture()
        CASE.replay(self.args)
        self.args.reference = self.args.destination
        self.args.destination = self.root / 'retained'
        self.args.through_tick = 3

    def test_authenticated_peripheral_prefix_replays_without_shortening_audio(self):
        self.retained_peripheral_reference()
        with patch.object(CASE.sound_exit_schedule, 'prepare', return_value={}) as prepare:
            CASE.replay(self.args)
        proof = json.loads((self.args.destination/'verification.json').read_text())
        self.assertEqual(proof['compared'], {'raw':3, 'state':3})
        self.assertEqual(proof['peripheral_input']['retained_prefix_polls'], 1)
        self.assertEqual(prepare.call_args.kwargs['through_tick'], 3)

    def test_retained_extra_preserves_waits_until_actual_frame_variant(self):
        self.audio_input_boundary_fixture(peripheral_tick=3)
        CASE.replay(self.args)
        self.args.reference = self.args.destination
        self.args.destination = self.root/'retained-audio-variant'
        self.args.through_tick = 3
        variant = self.tape.read_text().splitlines()
        variant[4] = variant[4].replace('4 0 ', '4 1 ', 1)
        self.args.variant_tape = self.root/'retained-variant.txt'
        self.args.variant_tape.write_text('\n'.join(variant)+'\n')
        self.program.write_text(self.program.read_text().replace('variant=None', 'variant=5'))
        original = CASE.sound_exit_schedule.prepare
        with patch.object(CASE.sound_exit_schedule, 'prepare', wraps=original) as prepare:
            CASE.replay(self.args)
        self.assertEqual(prepare.call_args.kwargs['through_tick'], 4)
        self.assertEqual(json.loads((self.args.destination/'verification.json').read_text())['compared'],
                         {'raw':3, 'state':3})

    def test_retained_prefix_and_new_tail_poll_are_distinguished(self):
        self.retained_peripheral_reference()
        self.extra.write_text(self.extra.read_text() + '4 1 1 1 0 0 0 0 0 0 0 1\n')
        self.args.destination.mkdir()
        owner = CASE.peripheral_module.PeripheralTape(CASE.watch.raw_record)
        try:
            metadata = owner.prepare(self.args, self.args.destination, {}, 4)
            self.assertEqual(metadata['retained_prefix_polls'], 1)
            self.assertEqual(owner.first_changed_tick, 4)
        finally:
            owner.close()

    def test_authenticated_ordinary_poll_keeps_original_source_hashes(self):
        self.configure_peripheral(origin='ordinary-window')
        self.args.peripheral_input_source = self.ordinary_peripheral_source()
        self.peripheral_fixture()
        CASE.replay(self.args)
        self.args.reference = self.args.destination
        self.args.destination = self.root/'ordinary-retained'
        self.args.through_tick = 3
        CASE.replay(self.args)
        proof = json.loads((self.args.destination/'verification.json').read_text())['peripheral_input']
        self.assertEqual(proof['retained_prefix_polls'], 1)
        self.assertEqual(proof['source']['process_sha256'], CASE.digest(self.args.peripheral_input_source))

    def test_retained_peripheral_requires_receipt_trace_payload_and_provenance(self):
        self.retained_peripheral_reference()
        ref = self.args.reference
        files = {p: p.read_bytes() for p in ref.iterdir() if p.is_file()}
        for kind in ('missing-proof', 'trace', 'comparison', 'consumption', 'tape', 'origin', 'omission'):
            with self.subTest(kind=kind):
                for p, data in files.items():
                    p.write_bytes(data)
                self.configure_peripheral()
                self.args.destination = self.root / ('invalid-' + kind)
                if kind == 'missing-proof':
                    (ref/'verification.json').unlink()
                elif kind in ('trace', 'comparison', 'tape'):
                    path = ref / {'trace':'stderr.log','comparison':'comparison.json','tape':'peripheral-input.txt'}[kind]
                    path.write_bytes(path.read_bytes() + b'changed')
                elif kind == 'consumption':
                    path = ref/'verification.json'
                    proof = json.loads(path.read_text())
                    proof['peripheral_input']['poll_results'][0]['status'] = 2
                    path.write_text(json.dumps(proof))
                elif kind == 'origin':
                    self.args.peripheral_input_origin = 'ordinary-window'
                    self.args.peripheral_input_source = self.ordinary_peripheral_source()
                elif kind == 'omission':
                    self.extra.write_bytes(b'')
                with patch.object(CASE.subprocess, 'Popen') as spawn:
                    with self.assertRaises((ValueError, FileNotFoundError)):
                        CASE.replay(self.args)
                    spawn.assert_not_called()
                self.args.peripheral_input_source = None

    def test_retained_peripheral_rejects_changed_tick_ordinal_and_every_control(self):
        self.retained_peripheral_reference()
        row = list(map(int, self.extra.read_text().split()))
        for column in range(12):
            with self.subTest(column=column):
                changed = row.copy()
                changed[column] = 2 if column == 0 else (1 if row[column] == 0 else 0)
                self.extra.write_text(' '.join(map(str, changed)) + '\n')
                self.args.destination = self.root / ('changed-' + str(column))
                with patch.object(CASE.subprocess, 'Popen') as spawn:
                    with self.assertRaises(ValueError):
                        CASE.replay(self.args)
                    spawn.assert_not_called()

    def test_peripheral_environment_and_old_launch_are_never_inherited(self):
        launch_path = self.ref/'launch.json'
        launch = json.loads(launch_path.read_text())
        launch['peripheral_input'] = dict(archived_input='missing-old-file')
        launch_path.write_text(json.dumps(launch))
        self.program.write_text("import os\nassert 'GODHAND_QA_PERIPHERAL_INPUT_TAPE' not in os.environ\n"+self.probe_text)
        with isolated_environment( {'GODHAND_QA_PERIPHERAL_INPUT_TAPE':'missing-parent-file'}):
            CASE.replay(self.args)
        summary = json.loads((self.args.destination/'verification.json').read_text())['peripheral_input']
        self.assertFalse(summary['enabled'])
        self.assertEqual((summary['observed_polls'], summary['poll_attempts']), (0, 0))

    def test_explicit_empty_peripheral_tape_records_the_missing_sample_boundary(self):
        self.configure_peripheral('')
        self.peripheral_fixture(row=None, status=2)
        CASE.replay(self.args)
        summary = json.loads((self.args.destination/'verification.json').read_text())['peripheral_input']
        self.assertEqual((summary['expected_polls'], summary['observed_polls'], summary['poll_attempts']), (0, 0, 1))
        self.assertEqual(summary['poll_results'][0]['status'], 2)
        self.assertEqual(summary['historical_input_samples_added'], 0)

    def test_authored_peripheral_event_is_archived_and_counted_separately(self):
        self.configure_peripheral()
        self.peripheral_fixture()
        CASE.replay(self.args)
        launch = json.loads((self.args.destination/'launch.json').read_text())['peripheral_input']
        summary = json.loads((self.args.destination/'verification.json').read_text())
        self.assertEqual(launch['origin'], 'authored-test')
        self.assertEqual(launch['input_sha256'], CASE.digest(self.extra))
        self.assertNotEqual(Path(launch['archived_input']), self.extra)
        self.assertEqual(Path(launch['archived_input']).read_bytes(), self.extra.read_bytes())
        self.assertEqual(summary['compared'], {'raw':2, 'state':2})
        self.assertEqual(summary['peripheral_input']['observed_polls'], 1)
        self.assertEqual(summary['peripheral_input']['historical_input_samples_added'], 0)

    def test_ordinary_peripheral_origin_requires_authenticated_matching_observations(self):
        self.configure_peripheral(origin='ordinary-window')
        source = self.ordinary_peripheral_source()
        self.args.peripheral_input_source = source
        self.peripheral_fixture()
        CASE.replay(self.args)
        summary = json.loads((self.args.destination/'verification.json').read_text())['peripheral_input']
        self.assertEqual(summary['origin'], 'ordinary-window')
        self.assertEqual(summary['source']['process_sha256'], CASE.digest(source))
        self.assertTrue(Path(summary['source']['archived_directory']).is_dir())
        self.args.destination = self.root/'wrong-ordinary-payload'
        self.extra.write_text('3 0 1 1 0 0 0 0 0 0 0 1\n')
        with self.assertRaisesRegex(ValueError, 'differs from the recorded ordinary'):
            CASE.replay(self.args)

    def test_peripheral_origin_and_comparison_window_are_explicit(self):
        for label, text, origin in [('no-origin', '3 0 1 1 0 0 0 0 0 0 0 1\n', None),
                                    ('old-prefix', '2 0 1 1 0 0 0 0 0 0 0 1\n', 'authored-test'),
                                    ('past-cap', '4 0 1 1 0 0 0 0 0 0 0 1\n', 'authored-test'),
                                    ('ordinal', '3 1 1 1 0 0 0 0 0 0 0 1\n', 'authored-test'),
                                    ('truncated', '3 0 1 1 0\n', 'authored-test')]:
            with self.subTest(label=label):
                self.args.destination = self.root/label
                self.configure_peripheral(text, origin)
                with patch.object(CASE.subprocess, 'Popen') as spawn:
                    with self.assertRaises(ValueError):
                        CASE.replay(self.args)
                    spawn.assert_not_called()

    def test_peripheral_actual_tick_count_and_result_are_all_required(self):
        for label, row, outcome in [('wrong-tick','2 0 1 1 4096 0 0 0 0 0 0 1',True),
                                    ('missing', None, True),
                                    ('missing-result', '3 0 1 1 4096 0 0 0 0 0 0 1', False)]:
            with self.subTest(label=label):
                self.args.destination = self.root/label
                self.configure_peripheral()
                self.peripheral_fixture(row, outcome=outcome)
                with self.assertRaisesRegex(ValueError, 'peripheral'):
                    CASE.replay(self.args)

    def test_peripheral_source_and_copy_are_checked_after_child_exit(self):
        for label in ('original', 'copy'):
            self.args.destination = self.root/label
            self.configure_peripheral()
            self.peripheral_fixture()
            target = repr(str(self.extra)) if label=='original' else "os.environ['GODHAND_QA_PERIPHERAL_INPUT_TAPE']"
            self.program.write_text("import os\nfrom pathlib import Path\nPath("+target+").write_text('changed')\n"+self.program.read_text())
            with self.assertRaisesRegex(ValueError, 'peripheral input/source identity changed'):
                CASE.replay(self.args)

    def test_peripheral_branch_retains_waits_before_the_same_tick_extra_poll(self):
        self.configure_peripheral()
        self.peripheral_fixture()
        with patch.object(CASE.sound_exit_schedule, 'prepare', return_value={}) as prepare:
            CASE.replay(self.args)
        self.assertEqual(prepare.call_args.kwargs['through_tick'], 3)

    def test_peripheral_origin_logs_and_archived_payload_are_authenticated(self):
        self.configure_peripheral(origin='ordinary-window')
        source = self.ordinary_peripheral_source()
        self.args.peripheral_input_source = source
        source.with_name('stderr.log').write_text('changed')
        with patch.object(CASE.subprocess, 'Popen') as spawn:
            with self.assertRaisesRegex(ValueError, 'source log hash mismatch'):
                CASE.replay(self.args)
            spawn.assert_not_called()
        self.args.peripheral_input_source = None
        self.args.peripheral_input_origin = 'authored-test'
        self.args.destination = self.root/'wrong-archive'
        original = CASE.peripheral_module.PeripheralTape.capture
        def wrong_payload(owner, path):
            data, value = original(owner, path)
            return data, ('0'*64 if Path(path).name=='peripheral-input.txt' else value)
        with patch.object(CASE.peripheral_module.PeripheralTape, 'capture', wrong_payload):
            with self.assertRaisesRegex(ValueError, 'archived peripheral tape differs'):
                CASE.replay(self.args)

    def test_ordinary_peripheral_source_is_still_pinned_during_execution(self):
        self.configure_peripheral(origin='ordinary-window')
        source = self.ordinary_peripheral_source()
        self.args.peripheral_input_source = source
        self.peripheral_fixture()
        self.program.write_text("from pathlib import Path\nPath("+repr(str(source.with_name('stderr.log')))+").write_text('changed')\n"+self.program.read_text())
        with self.assertRaisesRegex(ValueError, 'peripheral input/source identity changed'):
            CASE.replay(self.args)

    def test_child_volume_overrides_parent_after_old_filter(self):
        self.program.write_text("import os\nassert os.environ['GODHAND_TEST_VOLUME_PERCENT']=='10'\n" + self.probe_text)
        for index, value in enumerate((None, '95')):
            self.args.destination = self.root / f'volume-{index}'
            parent = dict(os.environ);parent.pop('GODHAND_TEST_VOLUME_PERCENT', None)
            if value is not None: parent['GODHAND_TEST_VOLUME_PERCENT'] = value
            def filtered(reference, destination, launch, env, **kwargs):
                env.pop('GODHAND_TEST_VOLUME_PERCENT', None)
                return {}
            with isolated_environment( parent, clear=True), patch.object(CASE.sound_exit_schedule, 'prepare', side_effect=filtered):
                CASE.replay(self.args)
                self.assertEqual(os.environ.get('GODHAND_TEST_VOLUME_PERCENT'), value)
            self.assertEqual(json.loads((self.args.destination/'launch.json').read_text())['test_volume_percent'], 10)

    def test_window_cadence_requires_a_matching_host_observation(self):
        self.args.window_cadence = True
        for label, seconds, accepted in [('complete', .11, True), ('too-fast', .002, False)]:
            self.args.destination = self.root / label
            observation = dict(numerator=30000, denominator=1001, ticks=3, seconds=seconds)
            program = self.probe_text.replace('sys.exit(4)',
                    'assert __import__("os").environ["GODHAND_QA_CPU_WINDOW_CADENCE"] == "1"\n'
                    + f"print('QA_CPU_WINDOW_CADENCE '+json.dumps({observation!r}), file=sys.stderr)\nsys.exit(4)")
            self.program.write_text(program)
            if accepted:
                CASE.replay(self.args)
                receipt = json.loads((self.args.destination / 'verification.json').read_text())
                self.assertEqual(receipt['window_cadence'], observation)
            else:
                with self.assertRaisesRegex(ValueError, 'incomplete Windows-cadence'):
                    CASE.replay(self.args)
        self.args.destination = self.root / 'old-host'
        self.program.write_text(self.probe_text)
        with self.assertRaisesRegex(ValueError, 'did not confirm'):
            CASE.replay(self.args)

    def test_tail_cadence_authenticates_start_count_and_elapsed(self):
        self.args.window_cadence_from_tick = 2
        for label, start, count, seconds, accepted in [
                ('good', 2, 2, .08, True), ('wrong-start', 1, 2, .08, False),
                ('wrong-count', 2, 3, .08, False), ('too-fast', 2, 2, .001, False)]:
            self.args.destination = self.root / label
            pace = dict(numerator=30000, denominator=1001, ticks=3, seconds=.08)
            tail = dict(from_tick=start, paced_ticks=count, seconds=seconds)
            self.program.write_text(self.probe_text.replace('sys.exit(4)',
                'assert __import__("os").environ["GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK"] == "2"\n'
                + f"print('QA_CPU_WINDOW_CADENCE '+json.dumps({pace!r}), file=sys.stderr)\n"
                + f"print('QA_CPU_WINDOW_CADENCE_TAIL '+json.dumps({tail!r}), file=sys.stderr)\nsys.exit(4)"))
            if accepted:
                CASE.replay(self.args)
                self.assertEqual(json.loads((self.args.destination/'verification.json').read_text())['window_cadence_tail'], tail)
            else:
                with self.assertRaisesRegex(ValueError, 'cadence'):
                    CASE.replay(self.args)
        for invalid in (0, 4):
            self.args.window_cadence_from_tick = invalid
            self.args.destination = self.root / f'invalid-{invalid}'
            with self.assertRaisesRegex(ValueError, 'cadence start tick'):
                CASE.replay(self.args)

    def test_bounded_cadence_authenticates_range_and_rejects_old_binary(self):
        self.args.window_cadence_from_tick = 2
        self.args.window_cadence_through_tick = 2
        pace = dict(numerator=30000, denominator=1001, ticks=3, seconds=.2)
        tail = dict(from_tick=2, paced_ticks=1, seconds=.04)
        bounded = dict(from_tick=2, through_tick=2, first_paced_tick=2,
                       last_paced_tick=2, paced_ticks=1, seconds=.04)
        for label, update, accepted in [
                ('good', {}, True), ('old-binary', None, False),
                ('wrong-end', {'through_tick': 3}, False),
                ('wrong-first', {'first_paced_tick': 1}, False),
                ('wrong-last', {'last_paced_tick': 3}, False),
                ('suffix-time', {'seconds': .2}, False)]:
            self.args.destination = self.root / label
            output = (f"print('QA_CPU_WINDOW_CADENCE '+json.dumps({pace!r}),file=sys.stderr)\n"
                      f"print('QA_CPU_WINDOW_CADENCE_TAIL '+json.dumps({tail!r}),file=sys.stderr)\n")
            if update is not None:
                record = dict(bounded, **update)
                output += f"print('QA_CPU_WINDOW_CADENCE_RANGE '+json.dumps({record!r}),file=sys.stderr)\n"
            self.program.write_text(self.probe_text.replace('sys.exit(4)',
                'assert __import__("os").environ["GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK"] == "2"\n'
                + output + 'sys.exit(4)'))
            if accepted:
                CASE.replay(self.args)
                receipt = json.loads((self.args.destination/'verification.json').read_text())
                self.assertEqual(receipt['window_cadence_range'], bounded)
            else:
                with self.assertRaisesRegex(ValueError, 'cadence'):
                    CASE.replay(self.args)

    def test_bounded_cadence_early_stop_and_unreached_window(self):
        self.tape.write_text(self.tape.read_text() + '3 0 0 0 0 0 0 0 1\n')
        launch_path = self.ref / 'launch.json'
        launch = json.loads(launch_path.read_text())
        launch['tape_sha256'] = CASE.digest(self.tape)
        launch_path.write_text(json.dumps(launch))
        for start, end, count, first, last, seconds in [(2, 4, 2, 2, 3, .08), (4, 4, 0, 0, 0, 0)]:
            self.args.tick_cap = 4
            self.args.window_cadence_from_tick = start
            self.args.window_cadence_through_tick = end
            self.args.destination = self.root / f'early-{start}'
            records = [('QA_CPU_WINDOW_CADENCE', dict(numerator=30000, denominator=1001, ticks=3, seconds=.2)),
                       ('QA_CPU_WINDOW_CADENCE_TAIL', dict(from_tick=start, paced_ticks=count, seconds=seconds)),
                       ('QA_CPU_WINDOW_CADENCE_RANGE', dict(from_tick=start, through_tick=end,
                            first_paced_tick=first, last_paced_tick=last, paced_ticks=count, seconds=seconds))]
            output = ''.join(f"print({tag!r}+' '+json.dumps({record!r}),file=sys.stderr)\n" for tag, record in records)
            self.program.write_text(self.probe_text.replace('sys.exit(4)', output+'sys.exit(4)'))
            CASE.replay(self.args)

    def test_bounded_cadence_rejects_invalid_end(self):
        for start, end in [(None, 2), (2, 1), (2, 4), (2, 0)]:
            self.args.window_cadence_from_tick = start
            self.args.window_cadence_through_tick = end
            self.args.destination = self.root / f'invalid-{start}-{end}'
            with self.assertRaisesRegex(ValueError, 'cadence end tick'):
                CASE.replay(self.args)

    def test_fast_replay_discards_inherited_pacing(self):
        self.program.write_text("import os\nassert 'GODHAND_QA_CPU_WINDOW_CADENCE' not in os.environ\nassert 'GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK' not in os.environ\nassert 'GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK' not in os.environ\n"
                                + self.probe_text)
        with isolated_environment( {'GODHAND_QA_CPU_WINDOW_CADENCE': '1', 'GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK': '2', 'GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK': '3'}):
            CASE.replay(self.args)
        receipt = json.loads((self.args.destination / 'verification.json').read_text())
        self.assertNotIn('window_cadence', receipt)

    def test_heap_origin_receipt_verifies_all_live_bytes(self):
        self.args.heap_origins = True
        records = ["QA_TITLE_SOFT_RESET_STOP " + json.dumps({"tick": 3}),
                   "QA_HEAP_LIVE 000000A0 16\t0x123=load",
                   "QA_HEAP_LIVE 000000B0 4\t0x456=?",
                   "QA_HEAP_TOTAL blocks=2 bytes=20 heap_used=20"]
        emit = "\n".join(f"print({r!r}, file=sys.stderr)" for r in records)
        self.program.write_text("import os\nassert os.environ['GODHAND_QA_HEAP_ORIGINS']=='1'\n"
                                + self.probe_text.replace("sys.exit(4)", emit + "\nsys.exit(4)"))
        CASE.replay(self.args)
        result = json.loads((self.args.destination / "heap-origins.json").read_text())
        self.assertEqual((result["blocks"], result["bytes"]), (2, 20))
        for broken in (records[1:-1], [records[1], records[1], records[-1]],
                       [*records[1:-1], "QA_HEAP_TOTAL blocks=2 bytes=20 heap_used=24"]):
            with self.assertRaises(ValueError):
                CASE.summarize_heap_origins(broken)

    def test_segments_preserve_prefix_tail_and_all_raw_fields(self):
        original = CASE.tape_samples(self.tape)
        rows, end = CASE.segment_samples(original, 1, {"segments": [
            {"frames": 1, "x": -32768, "y": 32767, "rx": 42, "ry": -9,
             "buttons": 65535, "left": 255, "right": 7, "connected": 0}]})
        self.assertEqual(end, 2)
        self.assertEqual(rows, [original[0], [1, 65535, -32768, 32767, 42, -9, 255, 7, 0], original[2]])
        self.assertEqual(original, CASE.tape_samples(self.tape))
        rows, end = CASE.segment_samples(original, 3, {"segments": [
            {"frames": 4, "buttons": 8, "pulse_every": 2}, {"frames": 1, "buttons": 4}]})
        self.assertEqual([row[1] for row in rows[3:]], [8, 0, 8, 0, 4])
        self.assertEqual(end, 8)

    def test_sound_exit_preparation_and_prefix_verification_are_recorded(self):
        self.program.write_text("import os\nassert os.environ['SOUND_EXIT_TEST_PREPARED'] == '1'\n" + self.probe_text)
        for enabled in (False, True):
            with self.subTest(enabled=enabled):
                self.args.destination = self.root / f'sound-{enabled}'
                metadata = {'sound_exit_schedule': 'fixture-tape'} if enabled else {}
                result = {'sound_exit_verified': True} if enabled else {}
                def prepare(reference, destination, launch, environment, *, through_tick, extend):
                    self.assertEqual(reference, self.ref)
                    self.assertTrue(destination.is_dir())
                    self.assertEqual(launch['argv'][5], '--raw-r200-tape')
                    self.assertEqual(through_tick, 3)
                    self.assertTrue(extend)
                    environment.pop('GODHAND_QA_SOUND_EXIT_TAPE', None)
                    environment['SOUND_EXIT_TEST_PREPARED'] = '1'
                    return metadata
                def verify(destination, supplied, *, complete):
                    self.assertFalse(complete)
                    self.assertEqual(supplied, metadata)
                    self.assertTrue((destination / 'stderr.log').is_file())
                    recorded = json.loads((destination / 'launch.json').read_text())
                    for key, value in metadata.items():
                        self.assertEqual(recorded[key], value)
                    return result
                with patch.object(CASE.sound_exit_schedule, 'prepare', side_effect=prepare) as setup, \
                        patch.object(CASE.sound_exit_schedule, 'verify', side_effect=verify) as check:
                    CASE.replay(self.args)
                setup.assert_called_once()
                check.assert_called_once()
                proof = json.loads((self.args.destination / 'verification.json').read_text())
                self.assertEqual({key: proof[key] for key in result}, result)
                self.assertEqual('sound_exit_verified' in proof, enabled)

    def test_sound_exit_plan_cuts_at_actual_cap_or_changed_input_prefix(self):
        for variant in (False, True):
            with self.subTest(variant=variant):
                self.args.destination = self.root / f'cut-{variant}'
                self.args.tick_cap = 3
                if variant:
                    self.args.variant_tape = self.root / 'variant-cut.txt'
                    self.args.variant_tape.write_text(self.tape.read_text().replace('2 0 0', '2 1 0'))
                    self.program.write_text(self.probe_text.replace('{i} 0', '{i} {int(i == 2)}'))
                with patch.object(CASE.sound_exit_schedule, 'prepare', return_value={}) as setup, \
                        patch.object(CASE.sound_exit_schedule, 'verify', return_value={}):
                    CASE.replay(self.args)
                self.assertEqual(setup.call_args.kwargs,
                                 dict(through_tick=2 if variant else 3, extend=True))

    def audio_input_boundary_fixture(self, variant_tick=None, peripheral_tick=None, corrupt_wait=None):
        frames = 6
        original = ''.join(f'{i} 0 0 0 0 0 0 0 1\n' for i in range(frames))
        self.tape.write_text(original)
        launch_path = self.ref/'launch.json'
        launch = json.loads(launch_path.read_text())
        launch['tape_sha256'] = CASE.digest(self.tape)
        launch['argv'][4] = str(frames)
        launch_path.write_text(json.dumps(launch))
        self.args.from_tick, self.args.through_tick, self.args.tick_cap = 1, 1, frames
        self.args.variant_tape = None
        self.args.peripheral_input_tape = None
        self.args.peripheral_input_origin = None
        waits = [dict(tick=i, epoch=1, room=32, next_room=256, state=5, phase=2,
                      bgm_ready=1, se_nodes=0, exposed_ready=1, raw_ready=1, accepted=1)
                 for i in range(frames)]
        baseline = []
        for i in range(frames):
            baseline.extend([f'QA_R200_APPLIED {i} 0 0 0 0 0 0 0 1\n',
                             'QA_SOUND_EXIT_WAIT '+json.dumps(waits[i])+'\n',
                             'QA_NATIVE_STATE '+json.dumps(dict(tick=i+1, frontier='00000000'))+'\n'])
        (self.ref/'stderr.log').write_text(''.join(baseline))
        if variant_tick is not None:
            rows = original.splitlines()
            if variant_tick > frames:
                rows.append(f'{frames} 1 0 0 0 0 0 0 1')
            else:
                rows[variant_tick-1] = f'{variant_tick-1} 1 0 0 0 0 0 0 1'
            self.args.variant_tape = self.root/'audio-variant.txt'
            self.args.variant_tape.write_text('\n'.join(rows)+'\n')
        if peripheral_tick is not None:
            self.configure_peripheral(f'{peripheral_tick} 0 1 1 0 0 0 0 0 0 0 1\n')
        self.program.write_text(
            'import json, os, sys\nfrom pathlib import Path\n'
            'planned=len(Path(os.environ["GODHAND_QA_SOUND_EXIT_TAPE"]).read_text().splitlines())\n'
            + f'waits={waits!r}\n'
            + f'variant={variant_tick!r}\nextra={peripheral_tick!r}\ncorrupt={corrupt_wait!r}\n'
            + 'for i in range(6):\n'
              ' print(f"QA_R200_APPLIED {i} {int(variant==i+1)} 0 0 0 0 0 0 1", file=sys.stderr)\n'
              ' if i==corrupt: waits[i]["phase"]=3\n'
              ' print("QA_SOUND_EXIT_WAIT "+json.dumps(waits[i]), file=sys.stderr)\n'
              ' if extra==i+1:\n'
              '  print(f"QA_PERIPHERAL_INPUT {i+1} 0 1 1 0 0 0 0 0 0 0 1", file=sys.stderr)\n'
              '  print("NATIVE_SOFT_RESET_STEP "+json.dumps(dict(tick=i+1,pc="002BE200",status=0)), file=sys.stderr)\n'
              ' print("QA_NATIVE_STATE "+json.dumps(dict(tick=i+1,frontier="00000000")), file=sys.stderr)\n'
              'print("QA_SOUND_EXIT_TAPE_END "+json.dumps(dict(enabled=1,expected=planned,matched=planned,extra=6-planned,complete=1,extend=1)), file=sys.stderr)\n'
              'sys.exit(4)\n')

    def test_audio_plan_retains_exact_pre_input_rows_for_frame_and_tail_combinations(self):
        cases = [('unchanged', None, None, 6), ('frame', 4, None, 3),
                 ('tail', None, 4, 4), ('frame-first', 3, 5, 2),
                 ('tail-first', 5, 3, 3), ('same-state', 4, 4, 3),
                 ('frame-change-after-cap', 7, None, 6)]
        for name, frame, extra, expected in cases:
            with self.subTest(name=name):
                self.args.destination = self.root/name
                self.audio_input_boundary_fixture(frame, extra)
                CASE.replay(self.args)
                launch = json.loads((self.args.destination/'launch.json').read_text())
                rows = CASE.sound_exit_schedule.records(self.ref/'stderr.log')
                prepared = [list(map(int, line.split())) for line in
                            Path(launch['sound_exit_schedule']).read_text().splitlines()]
                self.assertEqual(prepared, [list(row) for row in rows[:expected]])
                proof = json.loads((self.args.destination/'verification.json').read_text())
                self.assertEqual(proof['sound_exit_waits']['matched'], expected)
                self.assertEqual(proof['sound_exit_waits']['extra'], 6-expected)
                if frame is not None:
                    self.assertEqual(proof['changed_input_reached'], frame<=6)

    def test_changed_wait_before_same_state_extra_input_cannot_be_treated_as_extension(self):
        self.audio_input_boundary_fixture(peripheral_tick=3, corrupt_wait=2)
        self.args.through_tick = 2
        with self.assertRaisesRegex(ValueError, 'audio exit poll 3 differs'):
            CASE.replay(self.args)
        self.assertFalse((self.args.destination/'verification.json').exists())

    def test_sound_exit_mismatch_cannot_write_successful_cpu_verification(self):
        with patch.object(CASE.sound_exit_schedule, 'prepare', return_value={'sound_exit_schedule': 'pin'}), \
                patch.object(CASE.sound_exit_schedule, 'verify', side_effect=ValueError('sound context differs')):
            with self.assertRaisesRegex(ValueError, 'sound context differs'):
                CASE.replay(self.args)
        self.assertFalse((self.args.destination / 'verification.json').exists())

    def test_bad_segments_rejected_before_creating_or_launching(self):
        bad = [{"frames": 0}, {"frames": -1}, {"frames": True}, {"frames": 1.5},
               {"frames": 100001}, {"frames": 1, "pulse_every": 0},
               {"frames": 1, "x": 32768}, {"frames": 1, "left": -1},
               {"frames": 1, "connected": 2}, {"frames": 1, "typo": 1}]
        self.args.segments = self.root / "segments.json"
        for segment in bad:
            with self.subTest(segment=segment):
                self.args.segments.write_text(json.dumps({"segments": [segment]}))
                with self.assertRaises(ValueError):
                    CASE.replay(self.args)
                self.assertFalse(self.args.destination.exists())

    def test_segments_run_and_record_generated_tape(self):
        self.args.segments = self.root / "segments.json"
        self.args.segments.write_text(json.dumps({"segments": [{"frames": 1}]}))
        # Last original sample has connection 1, so change it to zero first.
        self.tape.write_text(self.tape.read_text().replace("2 0 0 0 0 0 0 0 1", "2 0 0 0 0 0 0 0 0"))
        launch = json.loads((self.ref / "launch.json").read_text())
        launch["tape_sha256"] = CASE.digest(self.tape)
        (self.ref / "launch.json").write_text(json.dumps(launch))
        CASE.replay(self.args)
        recorded = json.loads((self.args.destination / "launch.json").read_text())
        self.assertEqual(recorded["first_changed_input_tick"], 3)
        self.assertEqual(recorded["segment_start_index"], 2)
        self.assertEqual(recorded["tape_sha256"], CASE.digest(self.args.destination / "segments-pad.txt"))

    def test_replays_from_separate_card_through_goal_and_checks_later_input(self):
        CASE.replay(self.args)
        result = json.loads((self.args.destination / "verification.json").read_bytes())
        self.assertEqual(result["compared"], {"raw": 2, "state": 2})
        self.assertEqual((result["terminal"]["tick"], result["applied_samples"]), (3, 3))
        self.assertEqual(self.card.read_bytes(), (self.args.destination / "profile/slot").read_bytes())
        self.program.write_text(self.probe_text.replace("{i} 0", "{i} {int(i == 2)}"))
        self.args.destination = self.root / "changed"
        with self.assertRaisesRegex(ValueError, "consumed input"):
            CASE.replay(self.args)

    def test_generic_retry_summary_is_used_by_cpu_runner(self):
        lines = []
        for tick in range(1, 4):
            lines.extend([
                f'QA_R200_APPLIED {tick - 1} 0 0 0 0 0 0 0 1',
                'QA_NATIVE_STATE ' + json.dumps(dict(tick=tick, frontier='00000000', room=258, state=4)),
                'QA_REPLAY_RESOURCES ' + json.dumps(dict(tick=tick, continue_count=int(tick == 3),
                                                       retry_ready=int(tick == 2)))])
        trace = '\n'.join(lines) + '\n'
        (self.ref / 'stderr.log').write_text(trace)
        self.program.write_text('import sys\nsys.stderr.write(' + repr(trace) + ')\nsys.exit(4)\n')
        CASE.replay(self.args)
        result = json.loads((self.args.destination / 'verification.json').read_text())
        self.assertEqual(result['inventory']['game_over']['first_retry_ready']['tick'], 2)
        self.assertEqual(result['inventory']['game_over']['last']['continue_count'], 1)

    def test_inventory_summary_and_wrong_room_rejection(self):
        lines = (self.ref / 'stderr.log').read_text().splitlines()
        terminal = json.loads(lines[-1].split(' ', 1)[1])
        terminal['room'] = 257
        lines[-1] = 'QA_NATIVE_STATE ' + json.dumps(terminal)
        lines.append('QA_R101_RESOURCES {"tick":3,"key_cards":1}')
        trace = '\n'.join(lines) + '\n'
        self.program.write_text('import sys\nsys.stderr.write(' + repr(trace) + ')\nsys.exit(4)\n')
        CASE.replay(self.args)
        result = json.loads((self.args.destination / 'verification.json').read_text())
        self.assertEqual(result['inventory']['last'], {'tick': 3, 'key_cards': 1})
        self.assertEqual(result['inventory']['observation_count'], 1)
        self.args.destination = self.root / 'wrong-room'
        self.program.write_text('import sys\nsys.stderr.write(' +
                                repr(trace.replace('"room": 257', '"room": 258')) + ')\n')
        with self.assertRaisesRegex(ValueError, 'same-tick R101'):
            CASE.replay(self.args)

    def test_reports_only_terminal_tick_stops_with_matching_frontier(self):
        pc = "0012C0F8"
        lines = (self.ref / "stderr.log").read_text().splitlines()
        stop = {"pc": pc, "file": "player.c", "line": 17, "function": "damage"}
        def marker(tag, fields):
            return tag + " " + json.dumps(fields)
        trace = [
            lines[0], marker("QA_PLAYER_FRAME_STOP", dict(stop, line=2)), *lines[1:5],
            marker("QA_PLAYER_FRAME_STOP", dict(stop, pc="000000AB")),
            marker("QA_ENEMY_HIT_STATE", {"pc": pc, "hp": 14}),
            marker("QA_ENEMY_DAMAGE_STOP", dict(stop, line=51)),
            marker("QA_ITEM_CONTACT_STOP", dict(stop, line=72)),
            marker("QA_ROOM_SETUP_STOP", dict(stop, line=81)),
            marker("QA_SAVED_ITEM_SPAWN_STOP", dict(stop, line=92)),
            marker("QA_PLAYER_FRAME_STOP", stop),
            lines[5].replace("00000000", pc),
            marker("QA_ENEMY_STOP", dict(stop, line=99)),
        ]
        self.program.write_text("import sys\nsys.stderr.write(" + repr("\n".join(trace) + "\n") + ")")
        CASE.replay(self.args)
        result = json.loads((self.args.destination / "verification.json").read_bytes())
        self.assertEqual(result["terminal_source_stops"], [
            {"tag": "QA_ENEMY_HIT_STATE", "pc": pc, "hp": 14},
            dict(stop, line=51, tag="QA_ENEMY_DAMAGE_STOP"),
            dict(stop, line=72, tag="QA_ITEM_CONTACT_STOP"),
            dict(stop, line=81, tag="QA_ROOM_SETUP_STOP"),
            dict(stop, line=92, tag="QA_SAVED_ITEM_SPAWN_STOP"),
            dict(stop, tag="QA_PLAYER_FRAME_STOP"),
        ])

    def test_player_profile_receipt_requires_original_hashes(self):
        launch_path = self.ref / "launch.json"
        launch = json.loads(launch_path.read_bytes())
        launch["profile_before"] = launch.pop("card_before")
        launch_path.write_text(json.dumps(launch))
        CASE.replay(self.args)
        launch.pop("profile_before")
        launch_path.write_text(json.dumps(launch))
        self.args.destination = self.root / "missing"
        with self.assertRaisesRegex(ValueError, "starting card hashes"):
            CASE.replay(self.args)

    def test_wrong_card_or_outdated_link_is_rejected_before_creating_a_trial(self):
        self.card.write_text("changed")
        with self.assertRaisesRegex(ValueError, "starting card"):
            CASE.replay(self.args)
        self.receipt.write_text('{"target":"startup-cpu-qa","report_fresh":false}')
        with self.assertRaisesRegex(ValueError, "link receipt"):
            CASE.replay(self.args)
        self.assertFalse(self.args.destination.exists())

    def test_moved_archive_uses_its_sibling_and_validates_its_digest(self):
        self.args.executable = None
        self.args.receipt = self.receipt.parent
        saved = self.root / "recorded.exe"
        saved.write_bytes(b"owned fixture")
        receipt = json.loads(self.receipt.read_text())
        receipt.update(archived_executable=str(self.root / "old-location" / saved.name),
                       executable_sha256=CASE.digest(saved))
        self.receipt.write_text(json.dumps(receipt))
        self.card.write_text("changed")
        with self.assertRaisesRegex(ValueError, "starting card"):
            CASE.replay(self.args)
        saved.write_bytes(b"wrong build")
        with self.assertRaisesRegex(ValueError, "link receipt"):
            CASE.replay(self.args)
        self.assertFalse(self.args.destination.exists())

    def test_legacy_receipt_requests_explicit_executable(self):
        self.args.executable = None
        with self.assertRaisesRegex(ValueError, "supply --executable"):
            CASE.replay(self.args)
        self.assertFalse(self.args.destination.exists())

    def test_cap_beyond_tape_rejected_before_copy_or_launch(self):
        self.args.tick_cap = 4
        with self.assertRaisesRegex(ValueError, "tick cap 4.*3-sample input tape"):
            CASE.replay(self.args)
        self.assertFalse(self.args.destination.exists())

    def test_variant_pins_both_tapes_and_checks_the_changed_sample(self):
        variant = self.root / "variant.txt"
        variant.write_text(self.tape.read_text().replace("2 0 0", "2 1 0"))
        self.args.variant_tape = variant
        self.program.write_text(self.probe_text.replace("{i} 0", "{i} {int(i == 2)}"))
        CASE.replay(self.args)
        record = json.loads((self.args.destination / "launch.json").read_text())
        self.assertEqual(record["first_changed_input_tick"], 3)
        self.assertEqual(record["reference_tape_sha256"], CASE.digest(self.tape))
        self.assertEqual(record["tape_sha256"], CASE.digest(variant))
        self.assertEqual(Path(record["argv"][6]), variant)
        report = json.loads((self.args.destination / "verification.json").read_text())
        self.assertTrue(report["changed_input_reached"])

    def test_variant_cannot_change_input_in_its_claimed_prefix(self):
        self.args.variant_tape = self.root / "variant.txt"
        self.args.variant_tape.write_text(self.tape.read_text().replace("1 0 0", "1 1 0"))
        with self.assertRaisesRegex(ValueError, "after the compared prefix"):
            CASE.replay(self.args)
        self.assertFalse(self.args.destination.exists())

    def test_idle_owned_child_is_reaped_without_a_pass(self):
        self.program.write_text("import time; time.sleep(20)")
        self.args.idle_timeout = 0.25
        with patch.object(CASE.sound_exit_schedule, 'verify') as sound_check, \
                self.assertRaisesRegex(ValueError, r"pending after 0\.25s.*0 input and 0 state"):
            CASE.replay(self.args)
        sound_check.assert_not_called()
        result = json.loads((self.args.destination / "comparison.json").read_bytes())
        self.assertIsNotNone(result["child_exit"])
        self.assertFalse((self.args.destination / "verification.json").exists())

    def test_inverted_pair_after_comparison_window_is_rejected(self):
        lines = (self.ref / "stderr.log").read_text().splitlines(keepends=True)
        text = ''.join(lines[:4] + [lines[5], lines[4]])
        self.program.write_text("import sys\nsys.stderr.write(" + repr(text) + ")\nsys.exit(4)\n")
        with self.assertRaisesRegex(ValueError, "raw/state order"):
            CASE.replay(self.args)
        self.assertFalse((self.args.destination / "verification.json").exists())

    def test_tape_decimal_values_allow_native_whitespace_and_leading_zero(self):
        tokens = self.tape.read_text().split()
        self.tape.write_text('\n\t' + ' \n '.join('+' + token.zfill(2) for token in tokens))
        launch = json.loads((self.ref / "launch.json").read_text())
        launch['tape_sha256'] = CASE.digest(self.tape)
        (self.ref / "launch.json").write_text(json.dumps(launch))
        CASE.replay(self.args)
        self.assertTrue((self.args.destination / "verification.json").exists())

    def test_invalid_tape_is_rejected_before_creating_trial(self):
        for data in ('', '0 0', '1 0 0 0 0 0 0 0 1', '0 65536 0 0 0 0 0 0 1',
                     '0 0 32768 0 0 0 0 0 1', '0 0 0 0 0 0 256 0 1',
                     '0 0 0 0 0 0 0 0 2', '0 0x0 0 0 0 0 0 0 1'):
            with self.subTest(data=data):
                self.tape.write_text(data)
                with self.assertRaises(ValueError):
                    CASE.replay(self.args)
                self.assertFalse(self.args.destination.exists())

    def test_nonpositive_idle_timeout_is_rejected_before_launch(self):
        for value in (0, -1):
            self.args.idle_timeout = value
            with self.assertRaisesRegex(ValueError, 'positive idle timeout'):
                CASE.replay(self.args)
            self.assertFalse(self.args.destination.exists())

    def test_next_replay_inherits_and_checks_its_recorded_movie_schedule(self):
        polls = self.root / "polls.txt"
        polls.write_text("1 2 3\n")
        self.args.movie_polls = polls
        CASE.replay(self.args)
        first = self.args.destination
        self.args.reference = first
        self.args.destination = self.root / "rerun"
        self.args.movie_polls = None
        CASE.replay(self.args)
        recorded = json.loads((self.args.destination / "launch.json").read_bytes())
        self.assertEqual(recorded["reference"], str(first))
        self.assertEqual(recorded["movie_poll_schedule"], str(polls))
        self.assertEqual(recorded["movie_poll_schedule_sha256"], CASE.digest(polls))
        self.assertEqual(recorded["baseline_sha256"], CASE.digest(first / "stderr.log"))
        self.args.destination = self.root / "changed-schedule"
        polls.write_text("different\n")
        with self.assertRaisesRegex(ValueError, "schedule differs"):
            CASE.replay(self.args)
        self.assertFalse(self.args.destination.exists())

    def test_movie_reads_are_replayed_and_verified_even_without_an_old_launch_pin(self):
        values = list(range(90)) + [96]
        marker = 'QA_MOVIE0_READ_POLLS ' + json.dumps(values) + '\n'
        trace = self.ref / 'stderr.log'
        trace.write_text(trace.read_text() + marker)
        probe = (self.probe_text.split('sys.exit(4)')[0] +
                 "import os, pathlib\np = pathlib.Path(os.environ['GODHAND_QA_MOVIE0_POLL_SCHEDULE'])\n" +
                 "print('QA_MOVIE0_READ_POLLS ' + json.dumps(list(map(int,p.read_text().splitlines()))), file=sys.stderr)\n" +
                 "sys.exit(4)\n")
        self.program.write_text(probe)
        self.args.match_movie_polls = True
        CASE.replay(self.args)
        proof = json.loads((self.args.destination / 'verification.json').read_bytes())
        self.assertEqual(proof['movie_read_timing']['reads'], 91)
        self.assertEqual(proof['movie_read_timing']['status'], 'matched')
        self.assertEqual((self.args.destination / 'movie0-polls.txt').read_text().splitlines()[-1], '96')
        self.args.destination = self.root / 'unconsumed'
        self.program.write_text(self.probe_text)
        with self.assertRaisesRegex(ValueError, 'expected one completed Movie0'):
            CASE.replay(self.args)

    def test_fast_movie_polls_inherit_recorded_schedule_and_require_real_acknowledgment(self):
        values = list(range(90)) + [95]
        marker = 'QA_MOVIE0_READ_POLLS ' + json.dumps(values)
        trace = self.ref / 'stderr.log'
        trace.write_text(trace.read_text() + marker + '\n')
        schedule = self.ref / 'movie0-polls.txt'
        schedule.write_bytes(''.join(f'{v}\n' for v in values).encode('ascii'))
        launch = json.loads((self.ref / 'launch.json').read_bytes())
        launch.update(movie_poll_schedule=str(schedule), movie_poll_schedule_sha256=CASE.digest(schedule))
        (self.ref / 'launch.json').write_text(json.dumps(launch))
        self.args.fast_movie_polls = True
        program = (self.probe_text.split('sys.exit(4)')[0] +
                   "import os,pathlib\nassert os.environ['GODHAND_QA_CPU_FAST_MOVIE_POLLS']=='1'\n" +
                   "assert 'GODHAND_QA_CPU_WINDOW_CADENCE' not in os.environ\n" +
                   "p=pathlib.Path(os.environ['GODHAND_QA_MOVIE0_POLL_SCHEDULE'])\n" +
                   "print('QA_MOVIE0_READ_POLLS '+json.dumps(list(map(int,p.read_text().splitlines()))),file=sys.stderr)\n")
        observation = "print('QA_CPU_OBSERVATION_TIMING '+json.dumps(dict(schema=1,movie_sleeps=0,movie_sleep_seconds=0)),file=sys.stderr)\n"
        ack = observation + "print('QA_CPU_FAST_MOVIE_POLLS 95',file=sys.stderr)\n"
        self.program.write_text(program + ack + "sys.exit(4)\n")
        with patch.dict(os.environ, {'GODHAND_QA_CPU_FAST_MOVIE_POLLS': 'invalid',
                                     'GODHAND_QA_MOVIE0_POLL_SCHEDULE': 'missing',
                                     'GODHAND_QA_CPU_WINDOW_CADENCE': '1'}):
            CASE.replay(self.args)
        proof = json.loads((self.args.destination / 'verification.json').read_bytes())
        launch = json.loads((self.args.destination / 'launch.json').read_bytes())
        self.assertIs(launch["fast_movie_polls_requested"], True)
        self.assertEqual(proof['movie_read_timing'], dict(status='matched', reads=91, skipped_sleeps=95,
                                                          schedule_sha256=CASE.digest(schedule)))
        for i, bad in enumerate(('', ack * 2, ack.replace('95', '90'))):
            self.args.destination = self.root / f'bad{i}'
            self.program.write_text(program + bad + "sys.exit(4)\n")
            with self.assertRaisesRegex(ValueError, 'sleep count'):
                CASE.replay(self.args)

        for i, bad in enumerate((ack.replace(observation, ''), observation + ack,
                                 ack.replace('movie_sleeps=0', 'movie_sleeps=95'),
                                 ack.replace('movie_sleep_seconds=0', 'movie_sleep_seconds=2.34'))):
            self.args.destination = self.root / f'slept{i}'
            self.program.write_text(program + bad + "sys.exit(4)\n")
            with self.assertRaisesRegex(ValueError, 'zero movie sleeps'):
                CASE.replay(self.args)

    def test_fast_movie_polls_are_explicit_and_exclude_unbound_or_window_runs(self):
        flag = 'GODHAND_QA_CPU_FAST_MOVIE_POLLS'
        self.program.write_text(f"import os\nassert '{flag}' not in os.environ\n" + self.probe_text)
        with patch.dict(os.environ, {flag: '1'}):
            CASE.replay(self.args)
        launch = json.loads((self.args.destination / 'launch.json').read_bytes())
        self.assertNotIn('fast_movie_polls_requested', launch)
        self.args.destination = self.root / 'bad'
        self.args.fast_movie_polls = True
        with self.assertRaisesRegex(ValueError, 'expected one completed Movie0'):
            CASE.replay(self.args)
        for key in ('window_cadence', 'window_cadence_from_tick', 'qa_refresh_native', 'qa_refresh_recorded'):
            with self.subTest(key=key), patch.object(self.args, key, 1, create=True), \
                    self.assertRaisesRegex(ValueError, 'exclude window cadence'):
                CASE.replay(self.args)
        self.assertFalse(self.args.destination.exists())

    def test_old_trace_without_movie_reads_runs_and_reports_that_limit(self):
        self.args.match_movie_polls = True
        CASE.replay(self.args)
        proof = json.loads((self.args.destination / 'verification.json').read_bytes())
        self.assertEqual(proof['movie_read_timing'], {'status': 'not-recorded'})
        self.assertFalse((self.args.destination / 'movie0-polls.txt').exists())
