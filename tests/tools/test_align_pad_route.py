"""Input alignment never imports a donor's runtime or reuses a rejected final tick."""
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[2] / "tools/align-pad-route.py"
SPEC = importlib.util.spec_from_file_location("align", SCRIPT)
align = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(align)


def bits(x):
    return struct.unpack('<I', struct.pack('<f', x))[0]


def recording(directory, positions, buttons, partial=False):
    directory.mkdir()
    tape = directory / 'pad.txt'
    rows = [f'{i} {b} 0 0 0 0 0 0 1\n' for i, b in enumerate(buttons)]
    tape.write_text(''.join(rows))
    launch = dict(argv=['cpu', 'iso', 'media', 'card', str(len(rows)), '--raw-r200-tape', str(tape)],
                  tape_sha256=align.cpu.digest(tape))
    (directory / 'launch.json').write_text(json.dumps(launch))
    trace = directory / 'stderr.log'
    with trace.open('w') as stream:
        for tick, x in enumerate(positions, 1):
            phase = int(partial and tick == len(rows))
            state = dict(tick=tick, phase=phase, frontier='00123456' if phase else '00000000',
                         player=[28, tick, 123, 0, 2, 1], xyz=[bits(x), 0, 0], room=257)
            stream.write('QA_R200_APPLIED ' + rows[tick-1] + 'QA_NATIVE_STATE ' + json.dumps(state) + '\n')
        stream.write('CPU replay host cleanup complete\n')
    proof = dict(status='verified-prefix', terminal=state, applied_samples=len(rows),
                 host_cleanup={'status': 'complete'}, trace_sha256=align.cpu.digest(trace))
    (directory / 'verification.json').write_text(json.dumps(proof))
    return directory


class TestAlignment(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        root = Path(temp.name)
        self.ref = recording(root / 'dest', [1, 2, 3, 4], [0]*4)
        self.src = recording(root / 'source', [3, 2, 1, 2.1, 3, 4, 5], [0, 0, 0, 0, 3, 7, 8], True)

    def test_direction_and_zero_based_input_boundary(self):
        plan, details = align.plan(self.ref, 2, self.src, 2, 5, 2, 2, 0.3)
        self.assertEqual(details['donor_tick'], 4)
        self.assertEqual(details['candidates'], 1)
        self.assertEqual(plan[0]['through_tick'], 2)
        rows, end = align.cpu.segment_samples(align.cpu.tape_samples(self.ref/'pad.txt'), 2, plan[0])
        self.assertEqual(end, 4)
        self.assertEqual([s[1] for s in rows], [0, 0, 3, 7])
        out = self.ref / 'plan.json'
        self.assertEqual(align.extractor.write_fresh(out, plan), hashlib.sha256(out.read_bytes()).hexdigest())
        with self.assertRaises(FileExistsError):
            align.extractor.write_fresh(out, plan)

    def test_reject_incomplete_unchanged_and_outside_tolerance(self):
        for donor, first, last, frames, tolerance in (
                (self.src, 2, 5, 3, .3), (self.ref, 2, 2, 1, .3), (self.src, 2, 5, 2, .01)):
            with self.assertRaisesRegex(ValueError, 'no usable approach'):
                align.plan(self.ref, 2, donor, first, last, frames, 2, tolerance)
        with self.assertRaisesRegex(ValueError, 'bounds'):
            align.plan(self.ref, 2, self.src, 2, 5, 2, 2, float('nan'))

    def test_room_action_and_gaps(self):
        good = (257, [1], [1, 2, 3])
        for bad in (None, (258, [1], [1, 2, 3]), (257, [2], [1, 2, 3])):
            self.assertIsNone(align.score({1: good, 2: good}, {1: bad, 2: good}, 2, 2, 2, 1))

    def test_donor_raw_and_trace_must_agree(self):
        tape = self.src / 'pad.txt'
        tape.write_text(tape.read_text().replace('4 3 ', '4 2 '))
        with self.assertRaisesRegex(ValueError, 'tape changed'):
            align.plan(self.ref, 2, self.src, 2, 5, 2, 2, .3)
        path = self.src / 'launch.json'
        path.write_text(json.dumps(dict(json.loads(path.read_bytes()), tape_sha256=align.cpu.digest(tape))))
        with self.assertRaisesRegex(ValueError, 'input differs'):
            align.plan(self.ref, 2, self.src, 2, 5, 2, 2, .3)


if __name__ == '__main__':
    unittest.main()
