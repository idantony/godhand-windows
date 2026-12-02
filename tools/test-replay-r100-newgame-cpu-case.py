"""Focused fail-closed regressions for the R100 replay evidence runner."""
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location('runner', Path(__file__).with_name('replay-r100-newgame-cpu-case.py'))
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
        report.write_text(json.dumps(dict(target='startup-cpu-qa', status='built')))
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
                     header + '1,0,0,0,0,0,0,2\n', header + '1,0,0,0,0,0,0\n']:
            path.write_text(data)
            with self.assertRaises(ValueError):
                runner.tape_check(path)

    def test_bad_reference_trace_refuses_before_output(self):
        # The shared comparator rejects malformed/out-of-order player updates.
        spec = importlib.util.spec_from_file_location('compare', Path(__file__).with_name('compare-r100-pad-traces.py'))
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

