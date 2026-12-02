import importlib.util
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest


path = Path(__file__).resolve().parents[2] / 'tools/sound_exit_schedule.py'
spec = importlib.util.spec_from_file_location('sound_exit_schedule', path)
sound = importlib.util.module_from_spec(spec)
spec.loader.exec_module(sound)


def line(tick, bgm, nodes, exposed, **extra):
    row = dict(zip(sound.FIELDS, (tick, 1, 32, 256, 5, 2, bgm, nodes, exposed)))
    row.update(raw_ready=int(bool(bgm) and nodes == 0))
    row.update(extra)
    return 'QA_SOUND_EXIT_WAIT ' + json.dumps(row) + '\n'


def consumed(count, extra=0):
    return 'QA_SOUND_EXIT_TAPE_END ' + json.dumps(dict(enabled=1, expected=count, matched=count,
                                                       extra=extra, complete=1, extend=1)) + '\n'


class SoundExitScheduleTests(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.ref = Path(tmp.name) / 'reference'
        self.run = Path(tmp.name) / 'run'
        self.ref.mkdir()
        self.run.mkdir()
        self.logs = [line(471, 0, 1, 0), line(472, 1, 0, 1)]
        self.write(self.ref, self.logs)

    def write(self, directory, lines):
        (directory / 'stderr.log').write_bytes(''.join(lines).encode('ascii'))

    def test_hold_early_physical_ready_and_authenticate_next_reference(self):
        env = {}
        old = sound.prepare(self.ref, self.run, {}, env)
        self.assertEqual(env[sound.ENV], old['sound_exit_schedule'])
        self.assertEqual(env[sound.EXTEND], '1')
        self.write(self.run, [line(471, 1, 0, 0), self.logs[1], consumed(2)])
        result = sound.verify(self.run, old, complete=True)
        self.assertEqual(result['sound_exit_waits']['matched'], 2)
        next_run = self.run.parent / 'again'
        next_run.mkdir()
        newer = sound.prepare(self.run, next_run, old, {}, extend=False)
        self.assertNotEqual(newer['sound_exit_schedule_sha256'], old['sound_exit_schedule_sha256'])

    def test_missing_changed_extra_and_extended_polls(self):
        old = sound.prepare(self.ref, self.run, {}, {})
        for lines in ([], [self.logs[1]], [*self.logs, line(475, 1, 0, 1, epoch=2), consumed(2, 1)]):
            self.write(self.run, lines)
            with self.assertRaises(ValueError):
                sound.verify(self.run, old, complete=True)
        self.assertEqual(1, sound.verify(self.run, old, complete=False)['sound_exit_waits']['extra'])
        self.write(self.run, self.logs[:1])
        with self.assertRaises(ValueError):
            sound.verify(self.run, old, complete=False)

    def test_completed_state_window_excludes_next_poll(self):
        old = sound.prepare(self.ref, self.run, {}, {}, through_tick=472)
        self.assertEqual(1, old['sound_exit_polls'])
        self.write(self.run, [self.logs[0], consumed(1)])
        self.assertEqual('matched', sound.verify(self.run, old, complete=True)['sound_exit_waits']['status'])

    def test_legacy_and_first_recording(self):
        env = {sound.ENV: 'inherited-tape', sound.EXTEND: '1'}
        self.write(self.ref, ['QA_R100_STARTUP_MT {}\n'])
        self.assertEqual({}, sound.prepare(self.ref, self.run, {}, env))
        self.assertEqual({}, env)
        self.write(self.run, self.logs)
        self.assertEqual({'status': 'observed', 'observed': 2},
                         sound.verify(self.run, {}, complete=True)['sound_exit_waits'])

    def test_bad_device_records_and_runtime_errors_fail_even_without_pin(self):
        for bad in (line(1, 0, 0, 1), line(1, 1, 0, 1, raw_ready=0),
                    line(1, 1, 0, 0, accepted=0), 'QA_SOUND_EXIT_TAPE_ERROR {}\n',
                    self.logs[0].rstrip(), 'QA_SOUND_EXIT_WAIT {"tick":1,"tick":1}\n'):
            self.write(self.run, [bad])
            with self.assertRaises(ValueError):
                sound.verify(self.run, {}, complete=False)

    def test_changed_pinned_tape_and_deleted_reference_poll_are_rejected(self):
        old = sound.prepare(self.ref, self.run, {}, {})
        self.write(self.run, self.logs[:1])
        third = self.run.parent / 'third'
        third.mkdir()
        with self.assertRaisesRegex(ValueError, 'count'):
            sound.prepare(self.run, third, old, {})
        Path(old['sound_exit_schedule']).write_bytes(b'changed\n')
        with self.assertRaisesRegex(ValueError, 'hash'):
            sound.verify(self.run, old, complete=True)

    def test_matching_visible_rows_without_consumption_receipt_fail(self):
        old = sound.prepare(self.ref, self.run, {}, {})
        for trailer in ('', consumed(1)):
            self.write(self.run, [*self.logs, trailer])
            with self.assertRaisesRegex(ValueError, 'confirm consumption'):
                sound.verify(self.run, old, complete=True)


if __name__ == '__main__':
    unittest.main()
