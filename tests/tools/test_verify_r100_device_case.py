import importlib.util
import json
from pathlib import Path
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[2] / 'tools/verify-r100-device-case.py'
SPEC = importlib.util.spec_from_file_location('verify_r100_device_case', SCRIPT)
VERIFY = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(VERIFY)


class DeviceEvidence(unittest.TestCase):
    def test_diagnostic_window_cannot_claim_complete_presentation(self):
        with tempfile.TemporaryDirectory() as directory:
            case = Path(directory)
            (case / 'launch.json').write_text(json.dumps(dict(
                command=['probe', '--qa-new-game', '--qa-skip-draw-ticks', '1850', '12780'])))
            with self.assertRaisesRegex(ValueError, 'diagnostic draw skips'):
                VERIFY.verify(case / 'cpu', case)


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
