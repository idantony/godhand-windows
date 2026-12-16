"""Focused fail-closed regressions for the R100 replay evidence runner."""
import importlib.util
import json
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
if __package__:
    from .environment_test_support import isolate_fake_replay_quota, isolated_environment
else:
    from environment_test_support import isolate_fake_replay_quota, isolated_environment

SPEC = importlib.util.spec_from_file_location('runner', Path(__file__).resolve().parents[2] / 'tools/replay-r100-newgame-cpu-case.py')
runner = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(runner)


class ReplayTests(unittest.TestCase):
    def test_remove_only_authenticated_observation_ranges(self):
        base = ['exe', 'iso', 'decoder', 'profile', '22000', '--pad-tape', 'tape',
                '--after-victory-frames', '21999']
        extra = ['--observe-enemies', '100', '22000', '--observe-r102-room', '1', '22000']
        command = base + extra
        raw = json.dumps(dict(command=command)).encode()
        for stream in ('stdout', 'stderr'):
            (self.root / (stream + '.log')).write_bytes(b'trace')
        signature = runner.digest(self.root / 'stderr.log')
        runner.write(self.root / 'verification.json', dict(status='observed', timed_out=False,
                     cleanup_complete=True, input_identity_unchanged=True, absent_card_remained_absent=True,
                     selected_prefix_matched=True, launch_sha256=runner.hashlib.sha256(raw).hexdigest(),
                     stderr_sha256=signature, stdout_sha256=signature))
        replay, metadata = runner.replay_inputs(self.root, raw, command)
        self.assertEqual(replay, base)
        self.assertEqual(metadata['omitted_observers'], extra)
        self.assertEqual(command, base + extra)
        for i, value in ((9, '--jump-r105'), (10, '0'), (11, '98'), (12, '--pad-tape'), (14, '22001')):
            with self.assertRaisesRegex(ValueError, 'observation arguments'):
                runner.replay_inputs(self.root, raw, command[:i] + [value] + command[i+1:])
        with self.assertRaisesRegex(ValueError, 'Retry inputs'):
            runner.replay_inputs(self.root, json.dumps(dict(command=command, game_over_retry=True)).encode(), command)
        with self.assertRaisesRegex(ValueError, 'unverified'):
            runner.replay_inputs(self.root, raw + b' ', command)
        (self.root / 'stderr.log').write_bytes(b'changed')
        with self.assertRaisesRegex(ValueError, 'unverified'):
            runner.replay_inputs(self.root, raw, command)

    def test_idle_retry_driver_needs_full_live_trace_and_empty_suffix(self):
        command = ['exe', 'iso', 'decoder', 'profile', '2', '--pad-tape', 'tape',
                   '--after-victory-frames', '1', '--observe-enemies', '1', '2',
                   '--observe-r102-room', '1', '2']
        suffix = self.root / 'retry-pad.txt'
        suffix.write_bytes(b'0 0 0 0 0 0 0 0 1\n')
        token = runner.digest(suffix)
        raw = json.dumps(dict(command=command, game_over_retry=True, retry_pad_tape=str(suffix),
                              retry_pad_sha256=token, input_sha256={str(suffix): token})).encode()
        summary = dict(menu_scene_observed=0, menu_epoch=0, press_tick=0, continue_tick=0,
                       handoff_tick=0, continues_before=0, continues_after=0, first_reloaded_scene=0,
                       hp=7, released=False, complete=False, presented=False)
        applied = dict(origin_tick=0, planned=1, applied=0, complete=False)
        records = [('QA_NATIVE_STATE', dict(tick=i, player=[7, i])) for i in (1, 2)]
        records += [('QA_REPLAY_RESOURCES', dict(tick=i, continue_count=0, retry_ready=0)) for i in (1, 2)]
        records += [('QA_CPU_RETRY_SUFFIX', applied), ('QA_CPU_RETRY', summary)]
        def seal(rows):
            runner.write(self.root / 'stdout.log', dict(ticks=2))
            trace = self.root / 'stderr.log'
            trace.write_bytes(''.join(k + ' ' + json.dumps(v) + '\n' for k, v in rows).encode())
            runner.write(self.root / 'verification.json', dict(status='observed', timed_out=False,
                         cleanup_complete=True, input_identity_unchanged=True, absent_card_remained_absent=True,
                         selected_prefix_matched=True, launch_sha256=runner.hashlib.sha256(raw).hexdigest(),
                         stderr_sha256=runner.digest(trace), stdout_sha256=runner.digest(self.root / 'stdout.log')))
        seal(records)
        with self.assertRaisesRegex(ValueError, 'Retry inputs'):
            runner.replay_inputs(self.root, raw, command)
        base, metadata = runner.replay_inputs(self.root, raw, command, verify_idle_retry=True)
        self.assertEqual(base, command[:9])
        self.assertEqual(metadata['unused_retry']['ticks'], 2)
        for i, change in [(1, dict(player=[0, 1])), (2, dict(continue_count=1)), (3, dict(retry_ready=1)),
                          (4, dict(applied=1)), (5, dict(press_tick=1)), (0, dict(tick=2))]:
            rows = records.copy()
            rows[i] = (rows[i][0], dict(rows[i][1], **change))
            seal(rows)
            with self.assertRaises(ValueError):
                runner.replay_inputs(self.root, raw, command, verify_idle_retry=True)
        for rows in [records[:-1], records[1:], records + records[-1:], records + [('QA_CPU_RETRY_INPUT', {})]]:
            seal(rows)
            with self.assertRaises(ValueError):
                runner.replay_inputs(self.root, raw, command, verify_idle_retry=True)
        seal(records)
        suffix.write_bytes(b'changed')
        with self.assertRaisesRegex(ValueError, 'Retry inputs'):
            runner.replay_inputs(self.root, raw, command, verify_idle_retry=True)

    def test_bounded_command_preserves_inputs_and_records_limits(self):
        original = ['exe', 'iso', 'decoder', 'profile', '19000', '--pad-tape', 'tape',
                    '--after-victory-frames', '18900']
        command, metadata = runner.bounded_command(original, 1800)
        self.assertEqual(original[4], '19000')
        self.assertEqual(command[:4], original[:4])
        self.assertEqual(command[5:8], original[5:8])
        self.assertEqual((command[4], command[8]), ('1800', '1799'))
        self.assertEqual(metadata['bounded_from'], {'max_ticks': 19000, 'after_victory_frames': 18900})
        for bad in (True, 0, 1, 19001):
            with self.assertRaises(ValueError):
                runner.bounded_command(original, bad)

    def test_cadence_requires_unique_correct_rate_and_elapsed_observation(self):
        path=self.root/'pace.log'
        good=dict(numerator=30000,denominator=1001,ticks=3,seconds=.1)
        path.write_text('QA_CPU_WINDOW_CADENCE '+json.dumps(good)+'\n')
        self.assertEqual(runner.cadence_observation(path,3),good)
        for rows in ([],[good,good],[dict(good,ticks=2)],[dict(good,seconds=.001)],
                     [dict(good,seconds=float('nan'))],[dict(good,denominator=True)]):
            path.write_text(''.join('QA_CPU_WINDOW_CADENCE '+json.dumps(row)+'\n' for row in rows))
            with self.assertRaises(ValueError):runner.cadence_observation(path,3)

    def setUp(self):
        isolate_fake_replay_quota(self, runner.cpu_quota)
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)

    def test_child_volume_overrides_missing_high_and_filtered_environment(self):
        ref, receipt, _, _ = self.make_recording()
        class Done:
            returncode = 4
            def wait(self, timeout): return self.returncode
        for index, value in enumerate((None, '95')):
            parent = {} if value is None else {'GODHAND_TEST_VOLUME_PERCENT': value}
            def launch(command, stdout, stderr, env):
                self.assertEqual(env['GODHAND_TEST_VOLUME_PERCENT'], '10')
                stdout.write(b'{}');stderr.write((ref / 'stderr.log').read_bytes())
                return Done()
            def filtered(reference, destination, launch, env, **kwargs):
                env.pop('GODHAND_TEST_VOLUME_PERCENT', None)
                return {}
            destination = self.root / f'volume-{index}'
            with isolated_environment( parent, clear=True), patch.object(runner.sound_exit, 'prepare', side_effect=filtered), patch.object(runner.subprocess, 'Popen', side_effect=launch):
                runner.run(ref, receipt, destination)
            self.assertEqual(runner.read(destination / 'launch.json')['test_volume_percent'], 10)

    def test_receipt_and_report_are_both_pinned(self):
        exe = self.root / 'probe.exe'
        exe.write_bytes(b'cpu')
        report = self.root / 'build-report.json'
        report.write_text(json.dumps(dict(target='startup-cpu-qa', status='built', executable_sha256=runner.digest(exe))))
        receipt = dict(target='startup-cpu-qa', returncode=0, report_fresh=True,
                       archived_executable=str(exe), executable_sha256=runner.digest(exe),
                       report_sha256=runner.digest(report))
        path = self.root / 'receipt.json'
        runner.write(path, receipt)
        self.assertEqual(runner.pinned_build(path)[0], exe)
        for key, bad in [('target', 'startup-qa'), ('report_fresh', False), ('returncode', 1),
                         ('executable_sha256', 'bad'), ('report_sha256', 'bad')]:
            runner.write(path, dict(receipt, **{key: bad}))
            with self.assertRaises(ValueError):
                runner.pinned_build(path)
        runner.write(report, dict(target='startup-cpu-qa', status='built', executable_sha256='other-build'))
        runner.write(path, dict(receipt, report_sha256=runner.digest(report)))
        with self.assertRaises(ValueError):
            runner.pinned_build(path)
        runner.write(path, receipt)
        report.write_text('{}')
        with self.assertRaises(ValueError):
            runner.pinned_build(path)

    def test_malformed_tapes_rejected(self):
        path = self.root / 'tape.csv'
        header = 'tick,move,buttons,left_x,left_y,right_x,right_y,connected\n'
        row = '1,0,0,0,0,0,0,1\n'
        path.write_text(header + row)
        self.assertEqual(runner.tape_check(path), 1)
        for data in [header, header + row + row, header + '2,0,0,32768,0,0,0,1\n',
                     header + '1,0,0,0,0,0,0,2\n', header + '1,9223372036854775808,0,0,0,0,0,1\n',
                     header + '"1",0,0,0,0,0,0,1\n', header + '1,0,0,0,0,0,0\n']:
            path.write_text(data)
            with self.assertRaises(ValueError):
                runner.tape_check(path)


    def test_room_tape_pins_the_room_of_each_move(self):
        path, variant = self.root / 'route.csv', self.root / 'variant.csv'
        header = 'tick,move,buttons,left_x,left_y,right_x,right_y,connected,left_trigger,right_trigger,room\n'
        opening = '1,2,0,0,0,0,0,1,0,0,256\n'
        later = '15,4,512,0,0,0,0,1,0,255,261\n'
        path.write_text(header + opening + later)
        self.assertEqual(runner.tape_check(path), 2)
        variant.write_text(header + opening + later.replace('512', '1024'))
        self.assertEqual(runner.first_control_change(path, variant), 4)
        variant.write_text(header + opening + later.replace('261', '262'))
        with self.assertRaises(ValueError):
            runner.first_control_change(path, variant)
        for invalid in (later, opening + later.replace('15,4', '15,2'), opening + later.replace('261', '-1'),
                        opening + later.replace('261', '65536'), opening + later.replace('255', '256')):
            path.write_text(header + invalid)
            with self.assertRaises(ValueError):
                runner.tape_check(path)

    def test_pins_read_once_and_detect_source_replacement(self):
        path = self.root / 'iso'
        path.write_bytes(b'fixture-iso')
        pins = runner.InputPins()
        self.addCleanup(pins.close)
        self.assertEqual(pins.pin(path), runner.digest(path))
        self.assertEqual(pins.bytes_read, 11)
        self.assertTrue(pins.unchanged())
        path.write_bytes(b'changed-iso')
        self.assertFalse(pins.unchanged())
        self.assertEqual(pins.bytes_read, 11)

    def test_static_input_reuse_checks_change_time_and_falls_back_without_it(self):
        path = self.root / 'disc'
        path.write_bytes(b'first')
        def observe(prior=None):
            pins = runner.InputPins()
            try:
                value = pins.pin(path, static=True, prior=prior)
                self.assertTrue(pins.unchanged())
                return pins.static_inputs[str(path)], pins.bytes_read, value
            finally:
                pins.close()

        original, size, first_hash = observe()
        self.assertEqual(size, 5)
        self.assertGreater(original['change_time'], 0)
        self.assertEqual(observe(original)[1:], (0, first_hash))
        times = path.stat()
        path.write_bytes(b'other')
        os.utime(path, ns=(times.st_atime_ns, times.st_mtime_ns))
        changed, size, second_hash = observe(original)
        self.assertEqual(size, 5)
        self.assertNotEqual(first_hash, second_hash)
        with patch.object(runner, 'change_time', return_value=None):
            self.assertEqual(observe(changed)[1:], (5, second_hash))

    def make_recording(self):
        ref = self.root / 'ref'
        ref.mkdir()
        exe = self.root / 'probe.exe'
        exe.write_bytes(b'cpu')
        iso = self.root / 'iso'
        iso.write_bytes(b'iso')
        codec = self.root / 'decoder'
        codec.write_bytes(b'decoder')
        tape = self.root / 'tape.csv'
        tape.write_text('tick,move,buttons,left_x,left_y,right_x,right_y,connected\n1,0,0,0,0,0,0,1\n')
        runner.write(ref / 'launch.json', dict(command=[str(exe), str(iso), str(codec),
                     str(ref / 'no-card'), '10', '--pad-tape', str(tape),
                     '--after-victory-frames', '1'], tape_sha256=runner.digest(tape)))
        row = dict(move=1, tick=1, scene=1, **{field: [] for field in
                   ('pad', 'hp', 'state', 'position_bits', 'yaw_bits', 'scenario', 'dead', 'target', 'skill')})
        (ref / 'stderr.log').write_text('QA_R100_PAD_STATE ' + json.dumps(row) + '\n')
        runner.write(ref / 'stdout.log', {})
        report = self.root / 'build-report.json'
        runner.write(report, dict(status='built', target='startup-cpu-qa', executable_sha256=runner.digest(exe)))
        receipt = self.root / 'receipt.json'
        runner.write(receipt, dict(target='startup-cpu-qa', returncode=0, report_fresh=True,
                     archived_executable=str(exe), executable_sha256=runner.digest(exe),
                     report_sha256=runner.digest(report)))
        return ref, receipt, exe, tape

    def test_timeout_and_unexpected_exit_remain_failed(self):
        ref, receipt, exe, tape = self.make_recording()
        original_build = runner.pinned_build
        def forked_build(path):
            result = original_build(path)
            exe.write_bytes(b'different executable payload')
            return result
        with patch.object(runner, 'pinned_build', side_effect=forked_build), patch.object(runner.subprocess, 'Popen') as popen:
            with self.assertRaisesRegex(ValueError, 'actual executable payload'):
                runner.run(ref, receipt, self.root / 'forked-exe')
            popen.assert_not_called()
        exe.write_bytes(b'cpu')
        original_read_bytes = Path.read_bytes
        def forked_tape(path):
            if path == tape:
                return b'tick,move,buttons,left_x,left_y,right_x,right_y,connected\n1,0,1,0,0,0,0,1\n'
            return original_read_bytes(path)
        with patch.object(Path, 'read_bytes', forked_tape), patch.object(runner.subprocess, 'Popen') as popen:
            with self.assertRaisesRegex(ValueError, 'actual copied tape'):
                runner.run(ref, receipt, self.root / 'forked-tape')
            popen.assert_not_called()
        class Child:
            returncode = 99
            def wait(self, timeout=None):
                if timeout is not None and timed_out:
                    raise runner.subprocess.TimeoutExpired('fixture', timeout)
            def kill(self):
                self.returncode = -9
        for timed_out in (True, False):
            destination = self.root / str(timed_out)
            with patch.object(runner.subprocess, 'Popen', return_value=Child()):
                with self.assertRaises(ValueError):
                    runner.run(ref, receipt, destination, timeout=1)
            result = runner.read(destination / 'verification.json')
            self.assertEqual(result['status'], 'failed')
            self.assertEqual(result['timed_out'], timed_out)
            self.assertFalse((destination / 'comparison.json').exists())

    def test_repeats_the_real_frame_and_eof_reads_and_checks_the_next_capture(self):
        ref, receipt, _, _ = self.make_recording()
        pad = (ref / 'stderr.log').read_bytes()
        polls = list(range(0, 182, 2))
        tag = b'QA_MOVIE0_READ_POLLS '
        def log(indexes):
            return tag + json.dumps(indexes).encode() + b'\n' + pad
        observed = log(polls)
        (ref / 'stderr.log').write_bytes(observed)
        class Done:
            returncode = 4
            def wait(self, timeout):
                return self.returncode

        def replay(command, stdout, stderr, env):
            schedule = Path(env['GODHAND_QA_MOVIE0_POLL_SCHEDULE'])
            self.assertEqual(schedule.read_text().splitlines(), list(map(str, polls)))
            stdout.write(b'{}')
            stderr.write(observed)
            return Done()

        first = self.root / 'first'
        second = self.root / 'second'
        with patch.object(runner.subprocess, 'Popen', side_effect=replay):
            self.assertTrue(runner.run(ref, receipt, first, match_movie_polls=True)['recorded_movie_reads_match'])
            repeated = runner.run(first, receipt, second)
            self.assertTrue(repeated['recorded_movie_reads_match'])
            self.assertEqual({pin['source'] for pin in repeated['static_inputs'].values()}, {'prior-verified-input'})
            launch_path = first / 'launch.json'
            original = launch_path.read_bytes()
            launch_path.write_bytes(original + b' ')
            rehashed = runner.run(first, receipt, self.root / 'changed-launch')
            self.assertEqual({pin['source'] for pin in rehashed['static_inputs'].values()}, {'hashed-this-run'})
            launch_path.write_bytes(original)
            observed = log([*polls[:-1], 181])
            with self.assertRaisesRegex(ValueError, 'actual Movie0 reads differ'):
                runner.run(first, receipt, self.root / 'different-read')
        self.assertEqual(runner.read(self.root / 'different-read/verification.json')['status'], 'failed')
        (first / 'stderr.log').write_bytes(observed)
        with self.assertRaisesRegex(ValueError, 'reference schedule hash'):
            runner.run(first, receipt, self.root / 'changed-reference')

    def test_static_donor_shares_only_matching_pinned_content(self):
        ref, receipt, _, _ = self.make_recording()
        pad = (ref / 'stderr.log').read_bytes()
        class Done:
            returncode = 3
            def wait(self, timeout):
                return self.returncode

        def replay(cmd, stdout, stderr, env):
            stderr.write(pad)
            stdout.write(b'{}')
            return Done()

        base, donor, goal = (self.root / name for name in ('base', 'donor', 'goal'))
        with patch.object(runner.subprocess, 'Popen', side_effect=replay):
            runner.run(ref, receipt, base)
            runner.run(base, receipt, donor, tick_cap=6)
            proof = runner.run(base, receipt, goal, static_input_reference=donor)
            saved = runner.read(goal / 'launch.json')
            self.assertEqual(saved['command'][4], '10')
            self.assertEqual(saved['reference'], str(base))
            self.assertEqual(saved['static_input_reference']['verification_sha256'],
                             runner.digest(donor / 'verification.json'))
            self.assertEqual({e['source'] for e in proof['static_inputs'].values()}, {'prior-verified-input'})
            launch = donor / 'launch.json'
            original = launch.read_bytes()
            launch.write_bytes(original + b' ')
            with self.assertRaisesRegex(ValueError, 'unverified static input'):
                runner.run(base, receipt, self.root / 'modified', static_input_reference=donor)
            launch.write_bytes(original)
            (self.root / 'iso').write_bytes(b'changed')
            with self.assertRaisesRegex(ValueError, 'static input bytes changed'):
                runner.run(base, receipt, self.root / 'stale', static_input_reference=donor)
            metadata = runner.read(donor / 'verification.json')
            metadata['static_inputs'][str(self.root / 'iso')]['sha256'] = '1' * 64
            (donor / 'verification.json').write_text(json.dumps(metadata))
            with self.assertRaisesRegex(ValueError, 'disagrees with original'):
                runner.run(base, receipt, self.root / 'forged', static_input_reference=donor)

    def test_variant_preserves_ticks_and_reports_first_control_change(self):
        ref, receipt, _, tape = self.make_recording()
        original = tape.read_bytes() + b'2,1,0,0,0,0,0,1\n3,2,0,0,0,0,0,1\n'
        tape.write_bytes(original)
        launch = runner.read(ref / 'launch.json')
        launch['tape_sha256'] = runner.digest(tape)
        runner.write(ref / 'launch.json', launch)
        variant = self.root / 'variant.csv'
        variant.write_bytes(original.replace(b'3,2,0,', b'3,2,16384,'))
        def replay(command, stdout, stderr, env):
            self.assertEqual(Path(command[6]).read_bytes(), variant.read_bytes())
            stdout.write(b'{}')
            stderr.write((ref / 'stderr.log').read_bytes())
            class Done:
                returncode = 4
                def wait(self, timeout):
                    pass
            return Done()
        destination = self.root / 'result'
        with patch.object(runner.subprocess, 'Popen', side_effect=replay):
            runner.run(ref, receipt, destination, variant_tape=variant)
        saved = runner.read(destination / 'launch.json')
        self.assertEqual(saved['reference_tape_sha256'], runner.digest(tape))
        self.assertEqual(saved['tape_sha256'], runner.digest(variant))
        self.assertEqual(runner.read(destination / 'comparison.json')['variant_prefix'],
                         dict(first_changed_move=2, observed_moves=1, last_observed_move=1, first_difference=None))
        for replacement, reason in [(b'4,2,16384,0,0,0,0,1\n', 'tick'), (b'', 'length'),
                                    (b'3,2,0,0,0,0,0,1\n', 'no changed')]:
            variant.write_bytes(original.replace(b'3,2,0,0,0,0,0,1\n', replacement))
            with self.assertRaisesRegex(ValueError, reason):
                runner.first_control_change(tape, variant)

    def test_movie_timing_requires_a_complete_supported_capture(self):
        trace = self.root / 'stderr.log'
        polls = list(range(91))
        tag = b'QA_MOVIE0_READ_POLLS '
        complete = tag + json.dumps(polls).encode() + b'\n'
        for data in (b'', complete * 2, tag + b'{"movie_complete":true}\n',
                     tag + json.dumps(polls[:-1]).encode(),
                     tag + json.dumps([*polls[:-1], 601]).encode(),
                     tag + json.dumps([False, *polls[1:]]).encode(),
                     tag + json.dumps([*polls[:-1], 89]).encode()):
            with self.subTest(data=data[:40]):
                trace.write_bytes(data)
                with self.assertRaises(ValueError):
                    runner.recorded_movie_polls(trace)

    def test_bad_reference_trace_refuses_before_output(self):
        # The shared comparator rejects malformed/out-of-order player updates.
        spec = importlib.util.spec_from_file_location('compare', Path(__file__).resolve().parents[2] / 'tools/compare-r100-pad-traces.py')
        compare = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(compare)
        path = self.root / 'stderr.log'
        valid = dict(move=1, tick=1, scene=1, **{field: [] for field in compare.FIELDS})
        path.write_text(('QA_R100_PAD_STATE ' + json.dumps(valid) + '\n') * 2)
        with self.assertRaises(ValueError):
            compare.samples(path)
        for text in ['', 'QA_R100_PAD_STATE {"move":1}\n', 'QA_R100_PAD_STATE not-json\n']:
            path.write_text(text)
            with self.assertRaises(ValueError):
                compare.samples(path)


if __name__ == '__main__':
    unittest.main()
