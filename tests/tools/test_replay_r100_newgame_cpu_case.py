"""Focused fail-closed regressions for the R100 replay evidence runner."""
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

SPEC = importlib.util.spec_from_file_location('runner', Path(__file__).resolve().parents[2] / 'tools/replay-r100-newgame-cpu-case.py')
runner = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(runner)


class ReplayTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)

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
            self.assertTrue(runner.run(first, receipt, second)['recorded_movie_reads_match'])
            observed = log([*polls[:-1], 181])
            with self.assertRaisesRegex(ValueError, 'actual Movie0 reads differ'):
                runner.run(first, receipt, self.root / 'different-read')
        self.assertEqual(runner.read(self.root / 'different-read/verification.json')['status'], 'failed')
        (first / 'stderr.log').write_bytes(observed)
        with self.assertRaisesRegex(ValueError, 'reference schedule hash'):
            runner.run(first, receipt, self.root / 'changed-reference')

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
