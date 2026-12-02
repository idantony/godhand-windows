import importlib.util
import io
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest import mock


tool = Path(__file__).resolve().parents[2] / 'tools/replay-r100-device-case.py'
spec = importlib.util.spec_from_file_location('r100_device', tool)
runner = importlib.util.module_from_spec(spec)
spec.loader.exec_module(runner)


class DeviceProgressTests(unittest.TestCase):
    def test_incomplete_tick_is_read_after_its_newline_arrives(self):
        data = io.BytesIO(b'NATIVE_INPUT {"tick":15,')
        self.assertEqual(runner.latest_tick(data, 14), 14)
        self.assertEqual(data.tell(), 0)
        data.seek(0, 2)
        data.write(b'"room":256}\nQA_CAPTURE_PRESENTED 4667\n')
        data.seek(0)
        self.assertEqual(runner.latest_tick(data, 14), 15)

    def run_steps(self, lines, idle_seconds):
        with tempfile.TemporaryDirectory() as folder:
            trace = Path(folder) / 'trace.log'
            trace.write_bytes(b'')
            child = mock.Mock()
            clock = [0.0]
            steps = iter(lines)
            def wait(timeout=None):
                if timeout is None:
                    return 1
                clock[0] += timeout
                row = next(steps)
                if row is None:
                    child.poll.return_value = 0
                    return 0
                with trace.open('ab') as output:
                    output.write(row)
                raise subprocess.TimeoutExpired('test game', timeout)
            child.poll.return_value = None
            child.wait.side_effect = wait
            with mock.patch.object(runner.time, 'monotonic', side_effect=lambda: clock[0]):
                observed = runner.wait_for_game(child, trace, idle_seconds)
            return observed, child.kill.called

    def test_slow_game_survives_many_idle_intervals_with_steady_progress(self):
        rows = [b'NATIVE_INPUT {"tick":%d,"room":256}\n' % tick for tick in range(1, 12)]
        self.assertEqual(self.run_steps(rows + [None], 3), ((11, False), False))

    def test_unrelated_output_and_repeated_ticks_do_not_reset_timeout(self):
        self.assertEqual(self.run_steps([
            b'NATIVE_INPUT {"tick":4,"room":256}\n',
            b'NATIVE_INPUT {"tick":4,"room":256}\n',
            b'QA_EVENT {"tick":5}\n'], 3), ((4, True), True))

    def test_already_exited_child_retains_final_tick(self):
        with tempfile.TemporaryDirectory() as folder:
            trace = Path(folder) / 'trace.log'
            trace.write_bytes(b'NATIVE_INPUT {"tick":83,"room":256}\n')
            child = mock.Mock()
            child.poll.return_value = 4
            self.assertEqual(runner.wait_for_game(child, trace, 1), (83, False))
            child.kill.assert_not_called()
