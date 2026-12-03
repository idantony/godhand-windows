import importlib.util
from pathlib import Path
import unittest

SPEC = importlib.util.spec_from_file_location('pending_keyboard', Path(__file__).resolve().parents[2] / 'skill/ps2-source-port/scripts/win32_keyboard.py')
MOD = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MOD)


class PendingActionTests(unittest.TestCase):
    def test_edge_in_state_transition_row_and_release_later(self):
        action = MOD.PendingInputAction(10, 4, selection_before=0)
        self.assertEqual(action.observe(10, 4, 0, selection=0), {})
        receipt = action.observe(11, 4, 0, selection=1)
        self.assertEqual(receipt, dict(received_tick=11, selection_changed_tick=11, selection_after=1))
        self.assertEqual(action.observe(12, 0, 4, eligible=False)['released_tick'], 12)
        self.assertEqual(action.observe(13, 4, 0, selection=2)['received_tick'], 11)
        self.assertEqual(action.receipt['selection_after'], 1)

    def test_no_receipt_from_post_or_unrelated_scope(self):
        action = MOD.PendingInputAction(10, 4, selection_before=0)
        self.assertEqual(action.observe(11, 4, 4, eligible=False, selection=1), {})
        self.assertEqual(action.observe(12, 0, 4, selection=1), {})

    def test_duplicate_is_idempotent_but_conflicting_or_older_rejected(self):
        action = MOD.PendingInputAction(10, 4)
        self.assertEqual(action.observe(11, 4, 0), action.observe(11, 4, 0))
        with self.assertRaises(ValueError):
            action.observe(11, 0, 0)
        with self.assertRaises(ValueError):
            action.observe(10, 4, 0)

    def test_invalid_arguments_and_receipt_is_not_mutable_alias(self):
        for tick, mask in ((-1, 1), (True, 1), (1, 0), (1, True)):
            with self.assertRaises(ValueError):
                MOD.PendingInputAction(tick, mask)
        action = MOD.PendingInputAction(0, 1)
        for args in ((1, True, 0), (-1, 0, 0), (1, 0, -1)):
            with self.assertRaises(ValueError):
                action.observe(*args)
        receipt = action.observe(1, 1, 0)
        receipt['received_tick'] = 99
        self.assertEqual(action.receipt['received_tick'], 1)


if __name__ == '__main__':
    unittest.main()
