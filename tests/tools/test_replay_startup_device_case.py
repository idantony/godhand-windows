"""Independent acceptance/failure fixtures; no device, build or game launch."""
import contextlib
import importlib.util
import io
import json
import os
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch
if __package__:
    from .environment_test_support import isolated_environment
else:
    from environment_test_support import isolated_environment

SCRIPT = Path(__file__).resolve().parents[2] / 'tools/replay-startup-device-case.py'
SPEC = importlib.util.spec_from_file_location('startup_device_case_tests', SCRIPT)
CASE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CASE)


def record(tag, value):
    return tag + ' ' + json.dumps(value) + '\n'


class DeviceCaseTests(unittest.TestCase):
    def test_cpu_readonly_observation_tail_is_validated_and_not_forwarded(self):
        self.launch['argv'].extend(['--observe-enemies', '2', '3', '--observe-r102-room', '1', '2'])
        path = self.ref / 'launch.json'
        path.write_text(json.dumps(self.launch))
        original = path.read_bytes()
        self.run_case()
        self.assertNotIn('--observe-enemies', self.spawned[0])
        self.assertNotIn('--observe-r102-room', self.spawned[0])
        recorded = json.loads((self.args.destination / 'launch.json').read_text())
        self.assertEqual(recorded['cpu_readonly_enemy_observation']['first_tick'], 2)
        self.assertEqual(recorded['cpu_readonly_enemy_observation']['last_tick'], 3)
        self.assertEqual(recorded['cpu_readonly_r102_room_observation']['first_tick'], 1)
        self.assertEqual(recorded['cpu_readonly_r102_room_observation']['last_tick'], 2)
        self.assertEqual(path.read_bytes(), original)

    def test_invalid_cpu_observation_or_unknown_tail_never_launches(self):
        base = self.launch['argv'][:]
        tails = [[], ['--observe-enemies'], ['--observe-enemies', '1'],
                 ['--observe-enemies', '0', '2'], ['--observe-enemies', '3', '2'],
                 ['--observe-enemies', '1', '4'], ['--observe-enemies', '-1', '2'],
                 ['--observe-enemies', '+1', '2'], ['--observe-enemies', '1.0', '2'],
                 ['--observe-enemies', '１', '2'], ['--unknown', '1', '2'],
                 ['--observe-r102-room', '0', '2'], ['--observe-r102-room', '2', '1'],
                 ['--observe-r102-room', '1', '2', '--observe-r102-room', '2', '3'],
                 ['--observe-enemies', '1', '2', '--observe-enemies', '1', '2']]
        for tail in tails[1:]:
            with self.subTest(tail=tail):
                self.launch['argv'] = base + tail
                (self.ref / 'launch.json').write_text(json.dumps(self.launch))
                with patch.object(CASE.subprocess, 'Popen') as spawn:
                    with self.assertRaises(ValueError): CASE.run(self.args)
                    spawn.assert_not_called()
                self.assertFalse(self.args.destination.exists())
        misplaced = base[:5] + ['--observe-enemies', '1', '2'] + base[5:]
        with self.assertRaises(ValueError): CASE.physical_cpu_argv(misplaced)
        oversized = base[:]; oversized[4] = '18446744073709551616'
        with self.assertRaises(ValueError):
            CASE.physical_cpu_argv(oversized + ['--observe-enemies', '1', '18446744073709551616'])

    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.ref = self.root / 'reference'
        self.profile = self.ref / 'profile'
        self.profile.mkdir(parents=True)
        (self.profile / 'slot').write_bytes(b'original card')
        self.iso, self.codec, self.exe = [self.root / name for name in ('disc.iso', 'ffmpeg.exe', 'probe.exe')]
        for path in (self.iso, self.codec, self.exe):
            path.write_bytes(path.name.encode())
        self.tape = self.root / 'pad.txt'
        self.tape.write_text(''.join(f'{i} 0 0 0 0 0 0 0 1\n' for i in range(3)))
        self.samples = CASE.cpu.tape_samples(self.tape)
        self.reference_trace = self.trace(offset=0, device=False)
        (self.ref / 'stderr.log').write_text(self.reference_trace)
        observer = CASE.cpu.inventory_module.InventoryObserver()
        for tick in range(1, 4):
            observer.raw(tick)
            observer.state(self.state(tick))
            observer.line(record('QA_R101_RESOURCES', dict(tick=tick, key_cards=0)))
        self.proof = dict(status='verified-prefix', trace_sha256=CASE.cpu.digest(self.ref / 'stderr.log'),
                          terminal=self.state(3), applied_samples=3, exit=3, inventory=observer.finish())
        self.save_proof()
        self.launch = dict(argv=['cpu.exe', str(self.iso), str(self.codec), str(self.profile), '3',
                                 '--raw-r200-tape', str(self.tape)],
                           tape_sha256=CASE.cpu.digest(self.tape), card_before=CASE.cpu.card_files(self.profile))
        (self.ref / 'launch.json').write_text(json.dumps(self.launch))
        self.device_launch = self.root / 'device-launch.json'
        self.timing = dict(argv=['probe.exe', '--qa-load', '--qa-hold-title-audio-ready', '1', '0x101'],
                           iso_sha256=CASE.cpu.digest(self.iso), ffmpeg_sha256=CASE.cpu.digest(self.codec))
        self.device_launch.write_text(json.dumps(self.timing))
        self.receipt = self.root / 'receipt.json'
        (self.root / 'build-report.json').write_text('{"status":"built"}\n')
        self.build_receipt = dict(target='startup-qa', report_fresh=True, returncode=0,
                                  archived_executable=str(self.exe), executable_sha256=CASE.cpu.digest(self.exe),
                                  report_sha256=CASE.cpu.digest(self.root / 'build-report.json'))
        self.receipt.write_text(json.dumps(self.build_receipt))
        self.args = SimpleNamespace(reference=self.ref, receipt=self.receipt, device_launch=self.device_launch,
                                    destination=self.root / 'trial', from_tick=2, idle_timeout=1,
                                    capture_frame=20, capture_count=1)
        self.output_trace = self.trace()
        self.summary = dict(ticks=3, frontier='00000000', room='0101', scene_frames_presented=3,
                            renderer_error=0, world_gpu_error=0, effect_post_error=0, window_error=0)
        self.exit_code = 3
        self.capture_payload = bytes(512 * 448 * 4)
        self.emit_files = True
        self.on_launch = lambda: None
        self.spawned = []

    @staticmethod
    def state(tick, offset=0):
        return dict(tick=tick, phase=0, room=257, state=4, scene=tick + 10 + offset,
                    frontier='00000000', rng=[1, 2], player=[100, tick], xyz=[0, 0, 0],
                    input=[0, 0, 0, 1, 0, 0, 0, 0])

    def trace(self, offset=7, device=True):
        lines = ['QA_REAL_TITLE_READY tick=1 real_ready=1 expose=1 hold_until=1 next=0101\n'] if device else []
        for tick in range(1, 4):
            lines.append(f'QA_R200_APPLIED {tick - 1} 0 0 0 0 0 0 0 1\n')
            if device:
                lines.append(record('NATIVE_INPUT', dict(tick=tick, input=dict(held=0, pressed=0, released=0, analog_valid=1, axes=[0, 0, 0, 0]))))
            lines.append(record('QA_NATIVE_STATE', self.state(tick, offset)))
            lines.append(record('QA_R101_RESOURCES', dict(tick=tick, key_cards=0)))
        if device:
            lines.extend([record('QA_WORLD_CAPTURE', dict(scene_serial=20, world_bytes=512*448*4,
                                                          presentation_tracking=True)),
                          'QA scene capture: frame20, 512x448 rawRGBA\n', 'QA_CAPTURE_PRESENTED 20\n'])
        return ''.join(lines)

    def measured_case(self):
        self.args.match_movie_polls = True
        self.args.media_manifest = self.device_launch
        self.args.device_launch = None
        self.args.from_tick = 1
        self.args.cpu_receipt = self.root / 'cpu-build' / 'receipt.json'
        self.args.cpu_receipt.parent.mkdir()
        source = {'src/shared.c': 'a' * 64}
        (self.root / 'build-report.json').write_text(json.dumps({'source_sha256': source}))
        self.build_receipt['report_sha256'] = CASE.cpu.digest(self.root / 'build-report.json')
        self.receipt.write_text(json.dumps(self.build_receipt))
        report = self.args.cpu_receipt.parent / 'build-report.json'
        report.write_text(json.dumps({'source_sha256': source}))
        cpu_receipt = dict(self.build_receipt, target='startup-cpu-qa', report_sha256=CASE.cpu.digest(report))
        self.args.cpu_receipt.write_text(json.dumps(cpu_receipt))
        self.launch['exe_sha256'] = self.build_receipt['executable_sha256']
        (self.ref / 'launch.json').write_text(json.dumps(self.launch))
        movie = record('QA_MOVIE0_READ_POLLS', list(range(91)))
        wait = record('QA_SOUND_EXIT_WAIT', dict(tick=1, epoch=1, room=32, next_room=257,
                      state=5, phase=0, bgm_ready=1, se_nodes=0, exposed_ready=1, raw_ready=1))
        (self.ref / 'stderr.log').write_text(self.reference_trace + movie + wait)
        self.proof['trace_sha256'] = CASE.cpu.digest(self.ref / 'stderr.log')
        self.save_proof()
        self.output_trace = self.trace(offset=0).split('\n', 1)[1] + movie + wait + record(
            'QA_SOUND_EXIT_TAPE_END', dict(enabled=1, expected=1, matched=1, extra=0, complete=1, extend=0))
        self.timing.pop('argv')
        self.device_launch.write_text(json.dumps(self.timing))

    def test_draw_skip_has_distinct_status_and_binds_each_capture(self):
        self.measured_case()
        self.args.skip_draw_ticks=(1,2)  # Compact routing fixture; bounds tested separately.
        association=[dict(tick=3,scene=20,ordinal=2)]
        idle=[dict(tick=2,scene=19,evidence='independent witness fixture')]
        with patch.object(CASE.draw_skip,'validate',return_value=(1,2)), \
                patch.object(CASE.draw_skip,'verify',return_value={'first_after':association[0],'native_nonpublication':idle}), \
                patch.object(CASE.draw_skip,'verify_captures',return_value=association) as verify:
            result=self.run_case()
        self.assertEqual(result['status'],'verified-device-tail-replay')
        self.assertEqual(result['tail_capture_presentations'],association)
        self.assertEqual(result['draw_skip']['native_nonpublication'],idle)
        self.assertEqual(verify.call_args.args[2],result['captured_presentations'])

    def test_measured_no_hold_replays_own_movie_and_real_wait(self):
        self.measured_case()
        result = self.run_case()
        command = self.spawned[0]
        self.assertNotIn('--qa-hold-title-audio-ready', command)
        self.assertEqual(result['scene_offset'], 0)
        self.assertEqual(result['status'],'verified-device-replay')
        self.assertEqual(result['sound_exit_waits']['matched'], 1)
        launch = json.loads((self.args.destination / 'launch.json').read_text())
        self.assertEqual(launch['timing_mode'], 'measured-cpu')
        self.assertEqual(launch['source_comparison'], 'all-src-hashes-equal')
        self.assertEqual(Path(launch['movie_poll_schedule']).read_text(), ''.join(f'{i}\n' for i in range(91)))

    def test_new_single_interval_cli_routes_legacy_driver_pair(self):
        self.measured_case()
        self.args.skip_draw_intervals=['800:802']
        association=[dict(tick=3,scene=20,ordinal=2)]
        with patch.object(CASE.draw_skip,'validate_many',return_value=(1,2)), \
                patch.object(CASE.draw_skip,'verify',return_value={'first_after':association[0]}), \
                patch.object(CASE.draw_skip,'verify_captures',return_value=association):
            result=self.run_case()
        command=self.spawned[0]
        index=command.index('--qa-skip-draw-ticks')
        self.assertEqual(command[index:index+3],['--qa-skip-draw-ticks','1','2'])
        self.assertEqual(command.count('--qa-skip-draw-ticks'),1)
        self.assertEqual(result['status'],'verified-device-tail-replay')

    def test_device_save_requires_the_same_record_and_keeps_both_starting_cards(self):
        from shutil import copytree
        from test_check_ordinary_save_reload import save_record
        self.measured_case()
        name = "BASLUS-21503GODHD001"
        cpu_clock = bytes.fromhex("00 36 17 11 00 03 12 26")
        def save(profile, room, clock=cpu_clock, padding=0):
            slot = profile / name
            slot.mkdir()
            data = bytearray(save_record(room, clock=clock))
            data[-1] = padding
            (slot / name).write_bytes(data)
            for icon in ("godh0.ico", "icon.sys"):
                (slot / icon).write_bytes(b"icon")
        cpu_output = self.ref / "written-profile"
        copytree(self.profile, cpu_output)
        save(cpu_output, 0x103)
        rows = [dict(self.state(i), card=[14, int(i == 3), 0, 0, 3 if i == 3 else 1])
                for i in range(1, 4)]
        source = self.ref / "stderr.log"
        trace = source.read_text()
        for row in rows:
            old, new = record("QA_NATIVE_STATE", self.state(row["tick"])), record("QA_NATIVE_STATE", row)
            trace = trace.replace(old, new)
            self.output_trace = self.output_trace.replace(old, new)
        source.write_text(trace)
        self.launch.update(expected_save_slot=1)
        self.launch["argv"][3] = str(cpu_output)
        (self.ref / "launch.json").write_text(json.dumps(self.launch))
        self.proof.update(trace_sha256=CASE.cpu.digest(source),
                          slot_write=CASE.cpu.verify_written_slot(self.launch["card_before"], cpu_output, 1, rows))
        self.save_proof()
        self.on_launch = lambda: save(self.args.destination / "written-profile", 0x103)
        self.assertEqual(self.run_case()["slot_write"], self.proof["slot_write"])
        self.assertEqual(CASE.cpu.card_files(self.args.destination / "profile"), self.launch["card_before"])
        self.assertEqual(CASE.cpu.card_files(self.profile), self.launch["card_before"])
        self.args.destination = self.root / "later"
        self.on_launch = lambda: save(self.args.destination / "written-profile", 0x103,
                                      bytes.fromhex("00 28 27 11 00 03 12 26"))
        comparison = self.run_case()["slot_write_comparison"]
        self.assertEqual(comparison, dict(byte_identical=False, cpu_local_time="2026-12-03T11:17:36",
                                          device_local_time="2026-12-03T11:27:28"))
        self.args.destination = self.root / "bad-clock"
        self.on_launch = lambda: save(self.args.destination / "written-profile", 0x103,
                                      bytes.fromhex("00 7F 27 11 00 03 12 26"))
        self.rejects("invalid Windows save clock")
        self.args.destination = self.root / "different-padding"
        self.on_launch = lambda: save(self.args.destination / "written-profile", 0x103, padding=1)
        self.rejects("differs outside")
        self.args.destination = self.root / "different-device"
        self.on_launch = lambda: save(self.args.destination / "written-profile", 0x104)
        self.rejects("device slot write differs")

    def test_snapshot_allows_target_specific_inputs_but_verifies_each(self):
        self.measured_case()
        snapshot = self.root / 'source'
        (snapshot / 'analysis').mkdir(parents=True)
        for name in ('src/shared.c', 'src/main.cpp', 'tools/probe.cpp'):
            target = snapshot / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(name)
        hashes = {name: CASE.cpu.digest(snapshot / name) for name in ('src/shared.c', 'src/main.cpp', 'tools/probe.cpp')}
        (snapshot / 'analysis/source-snapshot.json').write_text(json.dumps({'source_sha256': hashes}))
        cpu_path = self.args.cpu_receipt.parent / 'build-report.json'
        cpu_path.write_text(json.dumps({'source_sha256': {k: hashes[k] for k in ('src/shared.c', 'tools/probe.cpp')}}))
        value = json.loads(self.args.cpu_receipt.read_text())
        value['report_sha256'] = CASE.cpu.digest(cpu_path)
        self.args.cpu_receipt.write_text(json.dumps(value))
        device_report = {'source_sha256': {k: hashes[k] for k in ('src/shared.c', 'src/main.cpp')}}
        proof = CASE.verify_cpu_receipt(self.args.cpu_receipt, self.launch, device_report, snapshot)
        self.assertEqual(proof['source_input_counts'], {'cpu': 2, 'device': 2})
        for name in ('src/shared.c', 'src/main.cpp', 'tools/probe.cpp'):
            target = snapshot / name
            original = target.read_bytes()
            target.write_bytes(b'changed')
            with self.assertRaisesRegex(ValueError, 'input differs'):
                CASE.verify_cpu_receipt(self.args.cpu_receipt, self.launch, device_report, snapshot)
            target.write_bytes(original)
        device_report['source_sha256']['src/unlisted.c'] = 'a' * 64
        with self.assertRaisesRegex(ValueError, 'input differs'):
            CASE.verify_cpu_receipt(self.args.cpu_receipt, self.launch, device_report, snapshot)

    def test_measured_rejects_cpu_executable_identity_mismatch(self):
        self.measured_case()
        value = json.loads(self.args.cpu_receipt.read_text())
        value['executable_sha256'] = '0' * 64
        self.args.cpu_receipt.write_text(json.dumps(value))
        self.rejects('CPU reference executable differs')
        self.assertFalse(self.spawned)

    def test_measured_rejects_cpu_pinned_movie_disagreement(self):
        self.measured_case()
        self.launch.update(movie_poll_schedule=str(self.root / 'missing'), movie_poll_schedule_sha256='0' * 64)
        (self.ref / 'launch.json').write_text(json.dumps(self.launch))
        self.rejects('CPU movie schedule differs')
        self.assertFalse(self.spawned)

    def test_measured_rejects_early_rng_difference(self):
        self.measured_case()
        self.output_trace = self.output_trace.replace('"rng": [1, 2]', '"rng": [1, 3]', 1)
        self.rejects()

    def test_measured_rejects_changed_movie_actual_reads(self):
        self.measured_case()
        self.output_trace = self.output_trace.replace('89, 90]', '89, 91]')
        self.rejects('Movie0 reads differ')

    def test_measured_rejects_legacy_hold(self):
        self.measured_case()
        self.output_trace = 'QA_REAL_TITLE_READY tick=1 real_ready=1 expose=1 hold_until=1 next=0101\n' + self.output_trace
        self.rejects('manual title hold')

    def test_measured_rejects_wrong_source_receipt(self):
        self.measured_case()
        report = self.args.cpu_receipt.parent / 'build-report.json'
        report.write_text(json.dumps({'source_sha256': {'src/shared.c': 'b' * 64}}))
        value = json.loads(self.args.cpu_receipt.read_text())
        value['report_sha256'] = CASE.cpu.digest(report)
        self.args.cpu_receipt.write_text(json.dumps(value))
        self.rejects('source manifests differ')
        self.assertFalse(self.spawned)

    def test_measured_rejects_changed_media(self):
        self.measured_case()
        self.iso.write_bytes(b'other disc')
        self.rejects('iso_sha256 differs')
        self.assertFalse(self.spawned)

    def test_measured_rejects_missing_wait(self):
        self.measured_case()
        trace = self.ref / 'stderr.log'
        trace.write_text(''.join(line for line in trace.read_text().splitlines(True) if not line.startswith('QA_SOUND_EXIT_WAIT')))
        self.proof['trace_sha256'] = CASE.cpu.digest(trace)
        self.save_proof()
        self.rejects('requires real CPU sound-exit WAIT')
        self.assertFalse(self.spawned)

    def test_measured_rejects_incomplete_wait_consumption(self):
        self.measured_case()
        self.output_trace = self.output_trace.replace('"matched": 1', '"matched": 0')
        self.rejects('consumption')

    def test_measured_rejects_scene_offset(self):
        self.measured_case()
        self.output_trace = self.output_trace.replace('"scene": 11', '"scene": 12')
        self.rejects()

    def test_child_volume_overrides_parent_after_old_filter(self):
        for index, value in enumerate((None, '95')):
            self.args.destination = self.root / f'volume-{index}'
            parent = {} if value is None else {'GODHAND_TEST_VOLUME_PERCENT': value}
            def filtered(reference, destination, launch, env, **kwargs):
                env.pop('GODHAND_TEST_VOLUME_PERCENT', None)
                return {}
            with isolated_environment( parent, clear=True), patch.object(CASE.cpu.sound_exit_schedule, 'prepare', side_effect=filtered):
                self.run_case()
                self.assertEqual(CASE.os.environ.get('GODHAND_TEST_VOLUME_PERCENT'), value)
            self.assertEqual(json.loads((self.args.destination/'launch.json').read_text())['test_volume_percent'], 10)

    def test_actor_trace_requires_explicit_bounded_configuration(self):
        key = "GODHAND_QA_ACTOR_DRAW_TRACE"
        for name, requested in (("actor-default", None), ("actor-enabled", "1:3:418:490")):
            self.args.destination = self.root / name
            self.args.actor_draw_trace = requested
            with isolated_environment( {key: "99:100:1:2"}):
                self.run_case()
            launch = json.loads((self.args.destination / "launch.json").read_text())
            self.assertEqual(self.child_env.get(key), requested)
            self.assertEqual(launch.get("actor_draw_trace"), requested)

    def test_invalid_actor_trace_precedes_device_and_output(self):
        for value in ("2:1:1:2", "1:65:1:2", "1:2:0:2", "1:2:4294967296:2",
                      "1:18446744073709551616:1:2", "-1:2:1:2", "1:2:1:2x"):
            with self.subTest(value=value):
                self.args.actor_draw_trace = value
                self.rejects("actor draw trace")
                self.assertFalse(self.args.destination.exists())
                self.assertFalse(self.spawned)

    def test_warp_trace_requires_an_explicit_scene_range(self):
        key = "GODHAND_QA_WARP_TRACE_SCENES"
        for name, requested in (("default", None), ("enabled", "1:3")):
            self.args.destination = self.root / name
            self.args.warp_trace_scenes = requested
            with isolated_environment( {key: "99:100"}):
                self.run_case()
            launch = json.loads((self.args.destination / "launch.json").read_text())
            self.assertEqual(self.child_env.get(key), requested)
            self.assertEqual(launch.get("warp_trace_scenes"), requested)

    def test_invalid_warp_trace_precedes_device_and_output(self):
        for value in ("2:1", "1:18446744073709551616", "-1:3", "1,2", "1:"):
            with self.subTest(value=value):
                self.args.warp_trace_scenes = value
                self.rejects("warp trace")
                self.assertFalse(self.args.destination.exists())
                self.assertFalse(self.spawned)

    def test_device_trace_accepts_generic_resource_observations(self):
        trace = self.output_trace
        for tick in range(1, 4):
            trace = trace.replace(record('QA_R101_RESOURCES', dict(tick=tick, key_cards=0)),
                                  record('QA_REPLAY_RESOURCES', dict(tick=tick, key_cards=0,
                                         continue_count=int(tick == 3), retry_ready=int(tick == 2))))
        path = self.root / 'generic-device.log'
        path.write_text(trace)
        result = CASE.verify_trace(self.ref / 'stderr.log', path, self.samples, 2, 3)
        self.assertEqual(result['inventory']['game_over']['observation_count'], 3)
        self.assertEqual(result['inventory']['game_over']['first_retry_ready']['tick'], 2)
        self.assertEqual(result['inventory']['last'], {'tick': 3, 'key_cards': 0})

    def test_room_item_duplication_is_detected_even_when_player_state_matches(self):
        event = record('QA_ROOM_ITEMS', dict(room=0x101, scan_complete=True, by_kind=[[0x3d5, 1, 1, 1]]))
        marker = record('QA_NATIVE_STATE', self.state(3, 7))
        self.assertIn(marker, self.output_trace)
        self.output_trace = self.output_trace.replace(marker, event + marker)
        self.proof['inventory']['room_item_loads'] = [dict(tick=3, room=0x101, by_kind=[[0x3d5, 1, 0, 0]])]
        self.save_proof()
        self.rejects('inventory coverage or amounts differ')

    def save_proof(self):
        (self.ref / 'verification.json').write_text(json.dumps(self.proof))

    def fake_child(self, command, **kwargs):
        self.child_env = kwargs["env"]
        self.assertEqual(kwargs['env']['GODHAND_TEST_VOLUME_PERCENT'], '10')
        self.assertIn('--muted', command)
        self.spawned.append(command)
        self.on_launch()
        kwargs['stderr'].write(self.output_trace.encode())
        kwargs['stderr'].flush()
        kwargs['stdout'].write(json.dumps(self.summary).encode())
        kwargs['stdout'].flush()
        if self.emit_files and '--qa-capture' in command:
            path = Path(command[command.index('--qa-capture') + 1])
            path.write_bytes(self.capture_payload)
            path.with_name(path.name + '.world.rgba').write_bytes(self.capture_payload)
        return SimpleNamespace(pid=12345, returncode=self.exit_code, poll=lambda: self.exit_code,
                               wait=lambda: self.exit_code, terminate=lambda: None)

    def run_case(self):
        with patch.object(CASE.subprocess, 'Popen', side_effect=self.fake_child), contextlib.redirect_stdout(io.StringIO()):
            CASE.run(self.args)
        return json.loads((self.args.destination / 'verification.json').read_text())

    def rejects(self, pattern=None):
        with self.assertRaises((ValueError, KeyError, OSError)) as error:
            self.run_case()
        if pattern:
            self.assertRegex(str(error.exception), pattern)
        self.assertFalse((self.args.destination / 'verification.json').exists())

    def test_tick_cap_separates_actual_scene_present_from_an_idle_tick(self):
        state = dict(tick=3, scene=20)
        native = dict(tick=3, scene_serial=20, scene_presents=7)
        summary = dict(ticks=3, exit_code=3, scene_frame_serial=20,
                       scene_frames_presented=8, mc_frames_presented=1)
        end = dict(tick=3, cap=3, scene=20, prepared_scene=20, drained=True,
                   scene_presents=8, mc_presents=1, exit=3)
        verify = CASE.verify_tick_cap
        self.assertTrue(verify(end, native, state, summary)["terminal_scene_presented"])
        idle = dict(end, drained=False, scene_presents=7)
        self.assertFalse(verify(idle, native, state, dict(summary, scene_frames_presented=7))["terminal_scene_presented"])
        for invalid in (dict(end, prepared_scene=19), dict(end, drained=False),
                        dict(end, mc_presents=2), dict(end, cap=4)):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                verify(invalid, native, state, summary)

    def test_instrumented_build_requires_terminal_report(self):
        report = self.root / 'build-report.json'
        report.write_text(json.dumps({"source_sha256": {"src/platform/startup_qa_tick_cap.h": "a" * 64}}))
        self.build_receipt["report_sha256"] = CASE.cpu.digest(report)
        self.receipt.write_text(json.dumps(self.build_receipt))
        self.rejects("missing tick-cap record")

    def test_accepts_constant_scene_offset_and_records_capture_hashes(self):
        result = self.run_case()
        self.assertEqual(result['status'], 'verified-device-replay')
        self.assertEqual(result['scene_offset'], 7)
        self.assertEqual(result['raw_samples'], 3)
        self.assertEqual(result['compared_gameplay_states'], 2)
        self.assertEqual(result['captured_presentations'], [20])
        self.assertEqual(len(result['capture_files']), 2)
        self.assertEqual(CASE.cpu.card_files(self.profile), CASE.cpu.card_files(self.args.destination / 'profile'))

    def test_new_relative_run_passes_absolute_card_and_capture_to_child(self):
        previous = Path.cwd()
        self.addCleanup(os.chdir, previous)
        os.chdir(self.root)
        self.args.destination = Path("relative-device-run")
        self.run_case()
        argv = json.loads((self.args.destination / "launch.json").read_bytes())["argv"]
        for flag, name in [("--profile", "profile"), ("--qa-capture", "screen.rgba")]:
            path = Path(argv[argv.index(flag) + 1])
            self.assertTrue(path.is_absolute())
            self.assertEqual(path, self.args.destination.resolve() / name)

    def test_sound_exit_preparation_and_complete_verification_are_recorded(self):
        for enabled in (False, True):
            with self.subTest(enabled=enabled):
                self.args.destination = self.root / f'sound-{enabled}'
                metadata = {'sound_exit_schedule': 'fixture-tape'} if enabled else {}
                proof = {'sound_exit_verified': True} if enabled else {}
                environment = None
                def prepare(reference, destination, launch, env, *, through_tick, extend):
                    nonlocal environment
                    self.assertEqual(reference, self.ref)
                    self.assertTrue(destination.is_dir())
                    self.assertEqual(launch, self.launch)
                    self.assertEqual(through_tick, 3)
                    self.assertFalse(extend)
                    environment = env
                    env['SOUND_EXIT_TEST_PREPARED'] = '1'
                    return metadata
                original = self.fake_child
                def child(command, **kwargs):
                    self.assertIs(kwargs['env'], environment)
                    self.assertEqual(kwargs['env']['SOUND_EXIT_TEST_PREPARED'], '1')
                    recorded = json.loads((self.args.destination / 'launch.json').read_text())
                    for key, value in metadata.items():
                        self.assertEqual(recorded[key], value)
                    return original(command, **kwargs)
                with patch.object(CASE.cpu.sound_exit_schedule, 'prepare', side_effect=prepare) as setup, \
                        patch.object(CASE.cpu.sound_exit_schedule, 'verify', return_value=proof) as check, \
                        patch.object(self, 'fake_child', side_effect=child):
                    result = self.run_case()
                setup.assert_called_once()
                check.assert_called_once_with(self.args.destination, metadata, complete=True)
                self.assertEqual({key: result[key] for key in proof}, proof)
                self.assertEqual('sound_exit_verified' in result, enabled)

    def test_sound_exit_mismatch_cannot_write_successful_device_verification(self):
        with patch.object(CASE.cpu.sound_exit_schedule, 'prepare', return_value={'sound_exit_schedule': 'pin'}), \
                patch.object(CASE.cpu.sound_exit_schedule, 'verify', side_effect=ValueError('sound context differs')):
            self.rejects('sound context differs')

    @staticmethod
    def generic_resources(trace):
        for tick in range(1, 4):
            trace = trace.replace(record('QA_R101_RESOURCES', dict(tick=tick, key_cards=0)),
                                  record('QA_REPLAY_RESOURCES', dict(tick=tick, key_cards=0,
                                         continue_count=int(tick == 3), retry_ready=int(tick == 2))))
        return trace

    def use_generic_cpu_reference(self):
        path = self.ref / 'stderr.log'
        path.write_text(self.generic_resources(self.reference_trace))
        self.proof['trace_sha256'] = CASE.cpu.digest(path)
        self.proof['inventory'] = CASE.cpu.inventory_module.summarize(path, CASE.cpu.watch)
        self.save_proof()

    def test_new_device_with_legacy_cpu_labels_retry_as_device_only(self):
        self.output_trace = self.generic_resources(self.output_trace)
        result = self.run_case()
        self.assertEqual(result['game_over_comparison'], 'device-only-observation')
        self.assertEqual(result['inventory']['game_over']['last']['continue_count'], 1)
        self.assertEqual({key: value for key, value in result['inventory'].items()
                          if key != 'game_over'}, self.proof['inventory'])

    def test_new_device_with_legacy_cpu_still_rejects_inventory_changes(self):
        self.output_trace = self.generic_resources(self.output_trace).replace(
            '"tick": 3, "key_cards": 0', '"tick": 3, "key_cards": 1')
        self.rejects('inventory coverage or amounts differ')

    def test_legacy_device_cannot_drop_cpu_retry_observations(self):
        self.use_generic_cpu_reference()
        self.rejects('inventory coverage or amounts differ')

    def test_matching_new_cpu_and_device_retry_observations(self):
        self.use_generic_cpu_reference()
        self.output_trace = self.generic_resources(self.output_trace)
        result = self.run_case()
        self.assertEqual(result['inventory'], self.proof['inventory'])
        self.assertNotIn('game_over_comparison', result)

    def test_new_cpu_requires_identical_device_retry_observations(self):
        self.use_generic_cpu_reference()
        self.output_trace = self.generic_resources(self.output_trace).replace(
            '"continue_count": 1', '"continue_count": 2')
        self.rejects('inventory coverage or amounts differ')

    def test_changed_raw_before_gameplay_range_rejected(self):
        self.output_trace = self.output_trace.replace('QA_R200_APPLIED 0 0 ', 'QA_R200_APPLIED 0 1 ')
        self.rejects()

    def test_changed_final_gameplay_rejected(self):
        row = self.state(3, 7)
        self.output_trace = self.output_trace.replace(record('QA_NATIVE_STATE', row),
                                                     record('QA_NATIVE_STATE', dict(row, player=[99, 3])))
        self.rejects()

    def test_nonconstant_scene_offset_rejected(self):
        row = self.state(3, 7)
        self.output_trace = self.output_trace.replace(record('QA_NATIVE_STATE', row),
                                                     record('QA_NATIVE_STATE', dict(row, scene=row['scene']+1)))
        self.rejects('scene offset')

    def test_missing_scene_serial_rejected(self):
        row = self.state(3, 7)
        changed = dict(row)
        del changed['scene']
        self.output_trace = self.output_trace.replace(record('QA_NATIVE_STATE', row), record('QA_NATIVE_STATE', changed))
        self.rejects()

    def test_truncated_tail_even_after_matched_prefix_rejected(self):
        self.output_trace += 'unfinished diagnostic'
        self.rejects()

    def test_extra_raw_after_terminal_rejected(self):
        self.output_trace += 'QA_R200_APPLIED 3 0 0 0 0 0 0 0 1\n'
        self.rejects()

    def test_missing_final_state_rejected(self):
        self.output_trace = self.output_trace.replace(record('QA_NATIVE_STATE', self.state(3, 7)), '')
        self.rejects()

    def test_duplicate_or_missing_native_input_rejected(self):
        self.output_trace += record('NATIVE_INPUT', dict(tick=3))
        self.rejects()

    def test_inventory_amount_change_rejected(self):
        self.output_trace = self.output_trace.replace('"tick": 3, "key_cards": 0', '"tick": 3, "key_cards": 1')
        self.rejects('inventory')

    def test_inventory_coverage_missing_rejected(self):
        self.output_trace = self.output_trace.replace(record('QA_R101_RESOURCES', dict(tick=2, key_cards=0)), '')
        self.rejects('inventory')

    def test_reference_hash_failure_does_not_launch(self):
        (self.ref / 'stderr.log').write_text(self.reference_trace + 'changed\n')
        self.rejects('CPU trace')
        self.assertEqual(self.spawned, [])

    def test_receipt_report_hash_failure_does_not_launch(self):
        (self.root / 'build-report.json').write_text('changed')
        self.rejects('receipt')
        self.assertEqual(self.spawned, [])

    def test_reference_profile_change_does_not_launch(self):
        (self.profile / 'extra').write_bytes(b'unrecorded')
        self.rejects('profile')
        self.assertEqual(self.spawned, [])

    def test_profile_mutation_during_child_rejected(self):
        self.on_launch = lambda: (self.args.destination / 'profile' / 'slot').write_bytes(b'changed')
        self.rejects('profile')

    def test_tape_mutation_during_child_rejected(self):
        self.on_launch = lambda: self.tape.write_text(self.tape.read_text() + '3 0 0 0 0 0 0 0 1\n')
        self.rejects('tape')

    def test_wrong_exit_rejected(self):
        self.exit_code = 4
        self.rejects('exit')

    def test_renderer_failure_rejected(self):
        self.summary['renderer_error'] = 1
        self.rejects('presentation')

    def test_no_actual_presentations_rejected(self):
        self.summary['scene_frames_presented'] = 0
        self.rejects('presentation')

    def test_summary_terminal_mismatch_rejected(self):
        self.summary['ticks'] = 2
        self.rejects('terminal')

    def test_missing_real_title_ready_rejected(self):
        self.output_trace = self.output_trace.replace('QA_REAL_TITLE_READY tick=1 real_ready=1 expose=1 hold_until=1 next=0101\n', '')
        self.rejects()

    def test_title_ready_must_be_exposed_at_recorded_checkpoint(self):
        self.output_trace = self.output_trace.replace('expose=1 hold_until=1 next=0101', 'expose=0 hold_until=1 next=0101')
        self.rejects()

    def test_title_ready_wrong_room_rejected(self):
        self.output_trace = self.output_trace.replace('next=0101', 'next=0102')
        self.rejects()

    def test_capture_marker_without_actual_files_rejected(self):
        self.emit_files = False
        self.rejects()

    def test_short_capture_file_rejected(self):
        self.capture_payload = b'not a full frame'
        self.rejects()

    def test_capture_requires_world_readback(self):
        self.output_trace = self.output_trace.replace(record('QA_WORLD_CAPTURE', dict(scene_serial=20, world_bytes=512*448*4,
                                                                                     presentation_tracking=True)), '')
        self.rejects()

    def test_capture_requires_correct_dimensions(self):
        self.output_trace = self.output_trace.replace('512x448 rawRGBA', '448x512 rawRGBA')
        self.rejects()

    def test_capture_wrong_presented_scene_rejected(self):
        self.output_trace = self.output_trace.replace('QA_CAPTURE_PRESENTED 20', 'QA_CAPTURE_PRESENTED 21')
        self.rejects()

    def test_typed_input_payload_must_match_same_tick_state(self):
        native = record('NATIVE_INPUT', dict(tick=3, input=dict(held=0, pressed=0, released=0, analog_valid=1, axes=[0, 0, 0, 0])))
        self.output_trace = self.output_trace.replace(native, native.replace('"held": 0', '"held": 1'))
        self.rejects('typed controller')

    def test_extra_unlisted_capture_file_rejected(self):
        original = self.fake_child
        def extra(command, **kwargs):
            child = original(command, **kwargs)
            (self.args.destination / 'unrequested.rgba').write_bytes(self.capture_payload)
            return child
        with patch.object(self, 'fake_child', side_effect=extra):
            self.rejects()

    def test_wrong_world_readback_serial_rejected(self):
        self.output_trace = self.output_trace.replace('"scene_serial": 20', '"scene_serial": 21')
        self.rejects()

    def test_untracked_world_readback_rejected(self):
        self.output_trace = self.output_trace.replace('"presentation_tracking": true', '"presentation_tracking": false')
        self.rejects()

    def test_readback_without_actual_presentation_rejected(self):
        self.output_trace = self.output_trace.replace('QA_CAPTURE_PRESENTED 20\n', '')
        self.rejects()

    def test_title_ready_duplicate_release_rejected(self):
        self.output_trace += 'QA_REAL_TITLE_READY tick=1 real_ready=1 expose=1 hold_until=1 next=0101\n'
        self.rejects()

    def test_title_ready_wrong_hold_target_rejected(self):
        self.output_trace = self.output_trace.replace('hold_until=1', 'hold_until=2')
        self.rejects()

    def test_missing_native_input_lane_rejected(self):
        self.output_trace = ''.join(line for line in self.output_trace.splitlines(keepends=True)
                                    if not line.startswith('NATIVE_INPUT '))
        self.rejects()

    def test_capture_manifest_covers_numbered_series(self):
        self.args.capture_count = 2
        self.output_trace += record('QA_WORLD_CAPTURE', dict(scene_serial=21, world_bytes=512*448*4,
                                                            presentation_tracking=True))
        self.output_trace += 'QA scene capture: frame21, 512x448 rawRGBA\nQA_CAPTURE_PRESENTED 21\n'
        original = self.fake_child
        def series(command, **kwargs):
            child = original(command, **kwargs)
            for suffix in ('screen.scene-21.rgba', 'screen.scene-21.rgba.world.rgba'):
                (self.args.destination / suffix).write_bytes(self.capture_payload)
            return child
        with patch.object(self, 'fake_child', side_effect=series):
            result = self.run_case()
        self.assertEqual(set(result['capture_files']), {'screen.rgba', 'screen.rgba.world.rgba',
                                                       'screen.scene-21.rgba', 'screen.scene-21.rgba.world.rgba'})

    def test_failed_observation_terminates_and_reaps_owned_child(self):
        calls = []
        child = SimpleNamespace(pid=12345, returncode=None)
        child.poll = lambda: child.returncode
        def terminate():
            calls.append('terminate')
            child.returncode = 9
        def wait():
            calls.append('wait')
            return child.returncode
        child.terminate, child.wait = terminate, wait
        with patch.object(CASE.subprocess, 'Popen', return_value=child), \
                patch.object(CASE.cpu.watch, 'observe', return_value=dict(status='pending')), \
                patch.object(CASE.cpu.sound_exit_schedule, 'verify') as sound_check, \
                contextlib.redirect_stdout(io.StringIO()):
            with self.assertRaisesRegex(ValueError, 'pending'):
                CASE.run(self.args)
        sound_check.assert_not_called()
        self.assertEqual(calls, ['terminate', 'wait'])
        self.assertFalse((self.args.destination / 'verification.json').exists())

    def test_nonpositive_idle_timeout_rejected_before_launch(self):
        self.args.idle_timeout = 0
        self.rejects()
        self.assertEqual(self.spawned, [])


    def sparse_case(self):
        self.measured_case();self.args.capture_frame=None;self.args.capture_count=None;self.args.capture_scenes=[11,13]
        lines=[line for line in self.output_trace.splitlines(True) if not line.startswith(('QA_WORLD_CAPTURE ','QA scene capture:','QA_CAPTURE_PRESENTED '))]
        self.output_trace=''.join(lines)
        for tick,scene in [(1,11),(3,13)]:
            marker=record('QA_R101_RESOURCES',dict(tick=tick,key_cards=0))
            capture=record('QA_WORLD_CAPTURE',dict(scene_serial=scene,world_bytes=512*448*4,presentation_tracking=True))+f'QA scene capture: frame{scene}, 512x448 rawRGBA\nQA_CAPTURE_PRESENTED {scene}\n'
            self.output_trace=self.output_trace.replace(marker,marker+capture)
        def extra():
            for name in ['screen.scene-13.rgba','screen.scene-13.rgba.world.rgba']:(self.args.destination/name).write_bytes(self.capture_payload)
        self.on_launch=extra
    def test_capture_ticks_map_verified_offset_scenes_and_keep_receipts(self):
        self.sparse_case()
        self.args.capture_scenes = None
        self.args.capture_ticks = [1, 3]
        original = (self.ref / 'launch.json').read_bytes()
        result = self.run_case()
        command = self.spawned[0]
        self.assertEqual(command[command.index('--qa-capture-scenes') + 1], '11,13')
        self.assertNotIn('--capture-ticks', command)
        mapping = [dict(tick=1, scene=11), dict(tick=3, scene=13)]
        self.assertEqual(result['capture_scenes'], [11, 13])
        self.assertEqual(result['capture_tick_mapping'], mapping)
        receipt = json.loads((self.args.destination / 'launch.json').read_text())
        self.assertEqual(receipt['capture_ticks'], [1, 3])
        self.assertEqual(receipt['capture_tick_mapping'], mapping)
        self.assertEqual((self.ref / 'launch.json').read_bytes(), original)

    def test_capture_tick_warning_precedes_launch_and_keeps_exact_plan(self):
        self.sparse_case()
        self.args.capture_scenes = None
        self.args.capture_ticks = [1, 3]
        path = self.ref / 'stderr.log'
        original = record('QA_NATIVE_STATE', self.state(1))
        loading = record('QA_NATIVE_STATE', dict(self.state(1), state=3))
        path.write_text(path.read_text().replace(original, loading))
        self.proof['trace_sha256'] = CASE.cpu.digest(path)
        self.save_proof()
        self.output_trace = self.output_trace.replace(original, loading)
        stderr, emit_extra = io.StringIO(), self.on_launch
        def check_before_child():
            self.assertIn('tick 1 / scene 11 (state 3)', stderr.getvalue())
            emit_extra()
        self.on_launch = check_before_child
        with contextlib.redirect_stderr(stderr):
            result = self.run_case()
        launch = json.loads((self.args.destination / 'launch.json').read_text())
        self.assertEqual(launch['capture_tick_warnings'], [
            dict(tick=1, scene=11, state=3, nearby_state4_ticks=[], world_frame_proven=False)])
        self.assertEqual(result['captured_presentations'], [11, 13])
        self.assertEqual(result['capture_ticks'], [1, 3])

    def test_capture_tick_conflicts_and_bounds_precede_output_and_launch(self):
        self.args.capture_frame = self.args.capture_count = None
        self.args.match_movie_polls = True
        for ticks in ([], [0], [True], [2, 1], [1, 1], [2**64], list(range(1, 122)), [4]):
            with self.subTest(ticks=ticks):
                self.args.capture_ticks = ticks
                self.rejects('capture tick')
                self.assertFalse(self.spawned)
                self.assertFalse(self.args.destination.exists())
        self.args.capture_ticks = [2]
        for field, value in [('capture_scenes', [12]), ('capture_frame', 12), ('capture_count', 1)]:
            setattr(self.args, field, value)
            self.rejects('capture ticks')
            self.assertFalse(self.args.destination.exists())
            setattr(self.args, field, None)
        self.args.match_movie_polls = False
        self.rejects('measured timing')
        self.assertFalse(self.spawned)

    def test_tick_mapping_uses_prefix_before_from_tick(self):
        self.sparse_case()
        self.args.capture_scenes = None
        self.args.capture_ticks = [2]
        self.args.from_tick = 2
        path = self.ref / 'stderr.log'
        path.write_text(path.read_text().replace(record('QA_NATIVE_STATE', self.state(2)),
                                                record('QA_NATIVE_STATE', dict(self.state(2), scene=11))))
        self.proof['trace_sha256'] = CASE.cpu.digest(path)
        self.save_proof()
        self.rejects('tick 2.*first CPU tick 1.*scene 11')
        self.assertFalse(self.spawned)
        self.assertFalse(self.args.destination.exists())

    def test_capture_ticks_skip_rejection_precedes_output(self):
        self.sparse_case()
        self.args.capture_scenes = None
        self.args.capture_ticks = [1, 3]
        self.args.skip_draw_ticks = (1, 2)
        with patch.object(CASE.draw_skip, 'validate', return_value=(1, 2)):
            self.rejects('capture tick 1 / scene 11.*draw-skip')
        self.assertFalse(self.spawned)
        self.assertFalse(self.args.destination.exists())

    def test_sparse_exact_scenes_route_and_receipt(self):
        self.sparse_case();result=self.run_case();command=self.spawned[0]
        self.assertEqual(command[command.index('--qa-capture-scenes')+1],'11,13')
        self.assertNotIn('--qa-capture-frame',command);self.assertNotIn('--qa-capture-count',command)
        self.assertEqual(result['capture_scenes'],[11,13]);self.assertEqual(result['captured_presentations'],[11,13])
        self.assertEqual(len(result['capture_files']),4)
    def test_sparse_invalid_order_or_ambiguous_range_never_launches(self):
        for scenes,frame,count in [([13,11],None,None),([11,11],None,None),([],None,None),([0],None,None),([True],None,None),([11],20,None),([11],None,1),([2**64],None,None),(list(range(1,122)),None,None)]:
            self.args.capture_scenes=scenes;self.args.capture_frame=frame;self.args.capture_count=count
            self.rejects();self.assertFalse(self.spawned)
    def test_sparse_scene_outside_verified_range_never_launches(self):
        self.sparse_case();self.args.capture_scenes=[14];self.rejects('outside the verified');self.assertFalse(self.spawned)
    def test_sparse_missing_requested_present_is_not_substituted(self):
        self.sparse_case();self.output_trace=self.output_trace.replace('scene_serial": 13','scene_serial": 12').replace('frame13,','frame12,').replace('QA_CAPTURE_PRESENTED 13','QA_CAPTURE_PRESENTED 12')
        self.rejects('requested captures')
    def test_capture_count_zero_still_rejected(self):
        self.args.capture_count=0;self.rejects();self.assertFalse(self.spawned)

    def test_sparse_skip_cannot_request_an_omitted_or_prefix_scene(self):
        self.sparse_case();self.args.skip_draw_ticks=(1,2)
        with patch.object(CASE.draw_skip,'validate',return_value=(1,2)):
            self.rejects('actually resumed tail')
        self.assertFalse(self.spawned)

class CaptureTickMappingTests(unittest.TestCase):
    def states(self):
        # The published serial starts 150 ticks later than CPU time. Scene1
        # persists across an idle CPU tick and must be requested only once.
        return {t: (dict(tick=t, scene=scene, phase=0), t)
                for t, scene in [(150, 0), (151, 1), (152, 1), (153, 2), (154, 3)]}

    def test_offset_and_first_publication(self):
        scenes, mapping = CASE.capture_ticks_to_scenes([151, 153, 154], self.states(), 150, 154)
        self.assertEqual(scenes, [1, 2, 3])
        self.assertEqual(mapping, [dict(tick=151, scene=1), dict(tick=153, scene=2), dict(tick=154, scene=3)])

    def test_nonfirst_even_when_first_is_before_comparison_window(self):
        for first in (150, 152):
            with self.assertRaisesRegex(ValueError, 'tick 152.*first CPU tick 151.*scene 1'):
                CASE.capture_ticks_to_scenes([152], self.states(), first, 154)

    def test_missing_conflicting_unpublished_and_terminal_samples(self):
        cases = []
        missing = self.states(); del missing[153]
        cases.append(([153], missing, 'missing'))
        conflict = self.states(); conflict[153] = (dict(tick=154, scene=2, phase=0), 1)
        cases.append(([153], conflict, 'conflicting CPU tick/scene'))
        reversed_scene = self.states(); reversed_scene[154] = (dict(tick=154, scene=1, phase=0), 1)
        cases.append(([154], reversed_scene, 'reversed CPU scene'))
        failed = self.states(); failed[154][0]['phase'] = 1
        cases.extend([([154], failed, 'no capturable scene'), ([150], self.states(), 'no capturable scene'),
                      ([149], self.states(), '149.*150..154.*scene range 0..3'),
                      ([155], self.states(), '155.*150..154')])
        for ticks, states, error in cases:
            with self.subTest(error=error), self.assertRaisesRegex(ValueError, error):
                CASE.capture_ticks_to_scenes(ticks, states, 150, 154)

    def test_omitted_ticks_and_nonfinal_drawn_gap_are_rejected(self):
        states = self.states()
        with self.assertRaisesRegex(ValueError, 'tick 151 / scene 1.*draw-skip'):
            CASE.capture_ticks_to_scenes([151], states, 150, 154, (151, 153))
        with self.assertRaisesRegex(ValueError, 'resumed capture tick range 154..154'):
            CASE.capture_ticks_to_scenes([151], states, 150, 154, ((150, 151), (152, 154)))
        self.assertEqual(CASE.capture_ticks_to_scenes([154], states, 150, 154, (151, 154))[0], [3])


if __name__ == '__main__':
    unittest.main()
