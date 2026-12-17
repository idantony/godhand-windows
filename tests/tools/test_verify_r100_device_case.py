import importlib.util
import json
from pathlib import Path
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[2] / 'tools/verify-r100-device-case.py'
SPEC = importlib.util.spec_from_file_location('verify_r100_device_case', SCRIPT)
VERIFY = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(VERIFY)


class CapturePlan(unittest.TestCase):
    def test_export_trace_digest_requires_both_original_logs(self):
        with tempfile.TemporaryDirectory() as tmp:
            case = Path(tmp)
            err, out = case / 'stderr.log', case / 'stdout.log'
            err.write_bytes(b'QA_CAPTURE_PRESENTED 34519\n')
            out.write_bytes(b'{}')
            digest = VERIFY.cpu.digest(err)
            receipt = dict(trace_sha256=digest, stdout_sha256=VERIFY.cpu.digest(out))
            self.assertEqual(VERIFY.checked_trace(case, receipt, 'trace_sha256'), digest)
            for path in (err, out):
                saved = path.read_bytes()
                path.write_bytes(saved + b' ')
                with self.assertRaises(ValueError):
                    VERIFY.checked_trace(case, receipt, 'trace_sha256')
                path.write_bytes(saved)

    def test_first_publication_at_room_change(self):
        with tempfile.TemporaryDirectory() as root:
            reference = Path(root) / 'cpu'
            observed = Path(root) / 'observed'
            observed.mkdir()
            meta = observed / 'launch.json'
            meta.write_text(json.dumps(dict(executable_sha256='exe', tape_sha256='pad')))
            launch = dict(reference=str(observed), observed_launch_sha256=VERIFY.cpu.digest(meta),
                          command=['game'], input_sha256={'game': 'exe'}, tape_sha256='pad')
            trace = observed / 'stderr.log'
            rows = [(10, 4), (11, 5), (12, 3), (12, 4), (13, 4)]
            trace.write_bytes(b'other row\n' + b''.join(
                b'QA_NATIVE_STATE ' + json.dumps(dict(tick=i, scene=s, state=g, phase=0,
                                                     player=[1, i], room=257)).encode() + b'\n'
                for i, (s, g) in enumerate(rows, 1)))
            receipt = dict(launch_sha256=VERIFY.cpu.digest(meta), stderr_sha256=VERIFY.cpu.digest(trace))
            (observed / 'verification.json').write_text(json.dumps(receipt))
            self.assertEqual(VERIFY.transition_scenes(reference, launch, [10, 11, 12, 13]), [11, 12])
            self.assertEqual(VERIFY.transition_scenes(reference, launch, [10, 13]), [])
            self.assertIsNone(VERIFY.transition_scenes(reference, dict(launch, tape_sha256='other'), [12]))
            self.assertIsNone(VERIFY.transition_scenes(reference, {}, [12]))
            trace.write_bytes(trace.read_bytes() + b'changed')
            self.assertIsNone(VERIFY.transition_scenes(reference, launch, [12]))

    def test_consecutive_still_works(self):
        self.assertEqual(VERIFY.capture_plan(2, None, None, 6), [2])
        self.assertEqual(VERIFY.command_plan(
            ['--qa-capture-frame', '4', '--qa-capture-count', '3'], 6), [4, 5, 6])

    def test_sparse_new_game_uses_serials_without_filling_gaps(self):
        plan = [42700, 51920, 52900]
        self.assertEqual(VERIFY.capture_plan(None, None, plan, 54000), plan)
        self.assertEqual(VERIFY.command_plan(
            ['--qa-new-game', '--qa-capture-scenes', '42700,51920,52900'], 54000), plan)

    def test_rejects_mixed_repeated_unordered_and_out_of_bounds(self):
        sparse = ['--qa-capture-scenes', '3,7']
        for argv in (sparse * 2, sparse + ['--qa-capture-frame', '2'],
                     sparse + ['--qa-capture-count', '1'],
                     ['--qa-capture-scenes'], ['--qa-capture-count', '1']):
            with self.subTest(argv=argv), self.assertRaises(ValueError):
                VERIFY.command_plan(argv, 10)
        for arg in ('', '1,,2', '3,0', '-1', '4,3', '3,3', '1,11', '1,+2'):
            with self.subTest(arg=arg), self.assertRaises(ValueError):
                VERIFY.command_plan(['--qa-capture-scenes', arg], 10)
        for args in ((None, 1, [3]), (1, None, [3]), (1, 121, None), (0, 1, None),
                     (1, 0, None), (9, 3, None), (None, None, list(range(1, 122)))):
            with self.subTest(args=args), self.assertRaises(ValueError):
                VERIFY.capture_plan(*args, 10)


class DeviceEvidence(unittest.TestCase):
    def test_diagnostic_window_cannot_claim_complete_presentation(self):
        with tempfile.TemporaryDirectory() as directory:
            case = Path(directory)
            (case / 'launch.json').write_text(json.dumps(dict(
                command=['probe', '--qa-new-game', '--qa-skip-draw-ticks', '1850', '12780'])))
            with self.assertRaisesRegex(ValueError, 'diagnostic draw skips'):
                VERIFY.verify(case / 'cpu', case)


class RoomInputs(unittest.TestCase):
    def test_menu_must_match_even_if_the_pad_samples_agree(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            tape, cpu, device = root / 'tape.csv', root / 'cpu.log', root / 'device.log'
            tape.write_text('tick,move,buttons,left_x,left_y,right_x,right_y,connected,left_trigger,right_trigger,room\n'
                            '1,2,0,0,0,0,0,1,0,0,256\n15,4,2,0,0,0,0,1,0,0,2\n')
            poll = dict(room=2, tick=15, move=4, offset=0, hp=1, scene=12, pad=[2, 0, 0, 0, 0, 1, 0, 0])
            sample = 'QA_ROOM_PAD_STATE ' + json.dumps(poll) + '\n'
            change = 'QA_ROOM_MENU ' + json.dumps(dict(room=2, tick=15, move=4, phase=5, choice=0, ready=1)) + '\n'
            cpu.write_text(change + sample)
            device.write_text(change + sample)
            self.assertEqual(VERIFY.compare_room_inputs(tape, cpu, device)['menu_changes'], 1)
            device.write_text(change.replace('"ready": 1', '"ready": 0') + sample)
            with self.assertRaisesRegex(ValueError, 'menu state differs'):
                VERIFY.compare_room_inputs(tape, cpu, device)
            cpu.write_text(sample)
            device.write_text(sample)
            with self.assertRaisesRegex(ValueError, 'missing R002'):
                VERIFY.compare_room_inputs(tape, cpu, device)

    def test_death_prefix_requires_complete_live_moves_and_continuous_death(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            tape, cpu, device = root / 'tape.csv', root / 'cpu.log', root / 'device.log'
            header = 'tick,move,buttons,left_x,left_y,right_x,right_y,connected,left_trigger,right_trigger,room\n'
            head = '1,2,0,0,0,0,0,1,0,0,256\n15,4,0,0,0,0,0,1,0,0,261\n'
            tail = '16,5,512,0,0,0,0,1,0,0,261\n17,6,0,0,0,0,0,1,0,0,261\n'
            tape.write_text(header + head + tail)
            sample = dict(room=261, tick=15, move=4, offset=0, hp=3, scene=10,
                          pad=[0, 0, 0, 0, 0, 1, 0, 0])
            live = 'QA_ROOM_PAD_STATE ' + json.dumps(sample) + '\n'
            cpu.write_text(live)

            def native(tick, hp, room=261):
                player = dict(ready=1, hp=hp, updates=tick-11, state=[1 if hp else 2])
                return 'NATIVE_INPUT ' + json.dumps(dict(tick=tick, room=room, player=player, scene_serial=tick-5)) + '\n'

            good = live + native(15, 3) + native(16, 0) + native(17, 0)
            device.write_text(good)
            with self.assertRaisesRegex(ValueError, 'incomplete'):
                VERIFY.compare_room_inputs(tape, cpu, device)
            def partial():
                return VERIFY.compare_room_inputs(tape, cpu, device, death_end_tick=17)
            result = partial()
            self.assertEqual(result['moves'], 1)
            self.assertEqual(result['death_prefix']['unused_rows'], 2)
            self.assertEqual(result['death_prefix']['first_dead_tick'], 16)
            for bad in (native(16, 1) + native(17, 0), native(16, 0), native(17, 0),
                        native(16, 0) + native(17, 3), native(16, 0) + native(17, 0, 262)):
                device.write_text(live + native(15, 3) + bad)
                with self.assertRaises(ValueError):
                    partial()
            device.write_text(good)
            for bad in (tail.replace('16,5,', '16,4,'), tail.splitlines(True)[1],
                        tail.replace(',261', ',262')):
                tape.write_text(header + head + bad)
                with self.assertRaises(ValueError):
                    partial()

    def test_post_opening_coverage_and_held_controls(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            tape, cpu, device = root / 'tape.csv', root / 'cpu.log', root / 'device.log'
            tape.write_text('tick,move,buttons,left_x,left_y,right_x,right_y,connected,left_trigger,right_trigger,room\n'
                            '1,2,0,0,0,0,0,1,0,0,256\n15,4,512,0,0,0,0,1,0,255,261\n16,4,0,0,0,0,0,1,0,0,261\n')
            def sample(i):
                record = dict(room=261, tick=15+i, move=4, offset=i, hp=18, scene=10+i,
                              pad=[0 if i else 512, 0, 0, 0, 0, 1, 0, 0 if i else 255])
                return 'QA_ROOM_PAD_STATE ' + json.dumps(record) + '\n'
            rows = ''.join(map(sample, range(3)))
            cpu.write_text(rows)
            device.write_text(rows)
            self.assertEqual(VERIFY.compare_room_inputs(tape, cpu, device), dict(
                moves=1, samples=3, rooms=[261], consumed_rows=2,
                last_pad_sample=dict(room=261, move=4, tick=17, scene=12, hp=18)))
            self.assertEqual(VERIFY.preflight_room_inputs(tape, cpu)['consumed_rows'], 2)
            with self.assertRaisesRegex(ValueError, 'missing device'):
                VERIFY.compare_room_inputs(tape, cpu, None)
            device.write_text(rows.replace('512', '513'))
            with self.assertRaisesRegex(ValueError, 'differs'):
                VERIFY.compare_room_inputs(tape, cpu, device)
            cpu.write_text(device.read_text())
            with self.assertRaisesRegex(ValueError, 'unexpected room'):
                VERIFY.compare_room_inputs(tape, cpu, device)
            cpu.write_text(sample(0))
            with self.assertRaisesRegex(ValueError, 'incomplete'):
                VERIFY.preflight_room_inputs(tape, cpu)
            device.write_text(sample(0))
            with self.assertRaisesRegex(ValueError, 'incomplete'):
                VERIFY.compare_room_inputs(tape, cpu, device)


class SoundExitComparison(unittest.TestCase):
    def compare(self, left, right):
        with tempfile.TemporaryDirectory() as directory:
            paths = [Path(directory) / name for name in ('cpu.log', 'device.log')]
            for path, text in zip(paths, (left, right)):
                path.write_text(text, encoding='utf-8')
            return VERIFY.compare_sound_exit(*paths)

    def row(self, **changes):
        value = dict(tick=463, epoch=1, room=32, next_room=256, state=5,
                     phase=2, bgm_ready=1, se_nodes=0, exposed_ready=0,
                     raw_ready=1, accepted=1)
        value.update(changes)
        return 'QA_SOUND_EXIT_WAIT ' + json.dumps(value) + '\n'

    def test_physical_readiness_can_differ_while_game_waits(self):
        result = self.compare(self.row(), self.row(bgm_ready=0, se_nodes=2, raw_ready=0))
        self.assertEqual(result['status'], 'matched')
        self.assertEqual(result['polls'], 1)
        self.assertNotEqual(result['cpu'], result['device'])

    def test_visible_context_and_release_must_match(self):
        for change in (dict(tick=464), dict(epoch=2), dict(room=33),
                       dict(next_room=257), dict(state=3), dict(phase=1),
                       dict(exposed_ready=1)):
            with self.subTest(change=change), self.assertRaises(ValueError):
                self.compare(self.row(), self.row(**change))

    def test_missing_extra_and_reordered_records_fail(self):
        rows = self.row() + self.row(tick=464)
        for right in ('', self.row(), rows + self.row(tick=465),
                      self.row(tick=464) + self.row()):
            with self.subTest(right=right), self.assertRaises(ValueError):
                self.compare(rows, right)
        with self.assertRaises(ValueError):
            self.compare('', self.row())

    def test_rejected_or_malformed_actual_logs_fail(self):
        for right in (self.row(accepted=0), self.row(raw_ready=0),
                      'QA_SOUND_EXIT_TAPE_ERROR mismatch\n',
                      'QA_SOUND_EXIT_WAIT {}\n', self.row().rstrip()):
            with self.subTest(right=right), self.assertRaises(ValueError):
                self.compare(self.row(), right)

    def test_old_logs_without_records_remain_explicitly_legacy(self):
        result = self.compare('QA old CPU\n', 'D3D11 adapter old\n')
        self.assertEqual(result, dict(status='legacy-no-records', polls=0, cpu=[], device=[]))


if __name__ == '__main__':
    unittest.main()
