import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[2] / "skill/ps2-source-port/scripts/compare-replay-prefix.py"
SPEC = importlib.util.spec_from_file_location("compare_replay_prefix", SCRIPT)
PREFIX = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(PREFIX)

START = 'START {"tick": 5, "room": 0}\n'
PLAY = 'PLAY {"tick": 6, "hp": 10}\n'
AFTER = 'PLAY {"tick": 7, "hp": 8}\n'
TITLE = "QA Title tick152 move0 mode1\n"
LOAD = "QA Title Load tick=510 slots00000001 done1\n"


class ContinuousFieldDifferences(unittest.TestCase):
    def rows(self, *rows):
        return ["STATE " + json.dumps(dict(tick=i + 1, **row)) + "\n"
                for i, row in enumerate(rows)]

    def compare(self, left, right, end=4):
        return PREFIX.compare_continuous(left, right, "STATE", end,
                                         first_difference_per_field=True)

    def test_nested_difference_preserves_escaped_keys_and_custom_root(self):
        left = {'room': [{'item"2': [0, 1], 'z': False}]}
        right = {'room': [{'z': True, 'item"2': [0, True]}]}
        delta = PREFIX.first_field_difference(left, right, path="root")
        self.assertEqual(delta['field'], 'root["room"][0][' + json.dumps('item"2') + '][1]')
        self.assertEqual(delta['kind'], 'type')
        self.assertIs(delta['actual'], True)

    def test_collects_later_fields_without_ignoring_first(self):
        left = self.rows(dict(scene=1, rng=[1]), dict(scene=2, rng=[2]),
                         dict(scene=3, rng=[3]))
        right = self.rows(dict(scene=0, rng=[1]), dict(scene=1, rng=[4]),
                          dict(scene=2, rng=[5]))
        result = self.compare(left, right)
        self.assertFalse(result["full_baseline_match"])
        self.assertEqual(result["first_difference"]["tick"], 1)
        self.assertEqual(result["first_difference_by_field"]["rng"]["tick"], 2)
        self.assertEqual(result["records_read"], dict(baseline=3, replay=3))

    def test_mismatch_keeps_tail_missing_and_other_stream_validation(self):
        left = self.rows(dict(scene=1), dict(scene=2), dict(scene=3))
        right = self.rows(dict(scene=0), dict(scene=1))
        result = self.compare(left, right)
        self.assertEqual(result["records_read"], dict(baseline=3, replay=2))
        self.assertEqual(result["validation_errors"][0]["side"], "replay")
        self.assertIn("missing tick 3", result["validation_errors"][0]["error"])
        self.assertFalse(result["full_baseline_match"])

    def test_missing_fields_types_and_array_length_are_differences(self):
        left = self.rows(dict(a=1, b=[1], c=True))
        right = self.rows(dict(b=[1, 2], c=1))
        result = self.compare(left, right, 2)
        fields = result["first_difference_by_field"]
        self.assertEqual(fields["a"]["kind"], "missing_field")
        self.assertEqual(fields["b"]["kind"], "array_length")
        self.assertEqual(fields["c"]["kind"], "type")

    def test_empty_duplicate_gap_and_malformed_never_pass(self):
        valid = self.rows(dict(a=1), dict(a=2), dict(a=3))
        for invalid in ([], valid[:1] + valid, valid[1:], valid[:1] + ['STATE {\n']):
            with self.subTest(invalid=invalid):
                result = self.compare(valid, invalid)
                self.assertFalse(result["full_baseline_match"])
                self.assertTrue(result["validation_errors"])

    def test_equal_reads_last_and_rejects_duplicate_last(self):
        rows = self.rows(dict(a=1), dict(a=2), dict(a=3))
        self.assertTrue(self.compare(rows, rows)["full_baseline_match"])
        result = self.compare(rows, rows + rows[-1:])
        self.assertFalse(result["full_baseline_match"])
        self.assertTrue(result["validation_errors"])


class StartupTransitions(unittest.TestCase):
    @staticmethod
    def rows(values):
        return ['STARTUP ' + json.dumps(dict(tick=i, **value)) + '\n'
                for i, value in enumerate(values)]

    def compare(self, left, right, end=4, fields=('room', 'main')):
        return PREFIX.compare_continuous(left, right, 'STARTUP', end, from_tick=0,
                                         first_difference_per_field=True,
                                         transition_fields=fields)

    def test_zero_tick_and_room_handoff_keep_full_before_after_and_later_fields(self):
        left = self.rows([dict(room=32, main=5, rng=7), dict(room=32, main=5, rng=7),
                          dict(room=256, main=3, rng=7), dict(room=256, main=3, rng=8)])
        right = self.rows([dict(room=32, main=5, rng=7), dict(room=32, main=5, rng=7),
                           dict(room=32, main=5, rng=7), dict(room=256, main=3, rng=9)])
        result = self.compare(left, ['other log\n'] + right)
        self.assertEqual(result['first_difference_by_field']['room']['tick'], 2)
        self.assertEqual(result['first_difference_by_field']['rng']['tick'], 3)
        transition = result['first_transition_by_field']['room']
        self.assertEqual(transition['tick_delta'], 1)
        self.assertEqual(transition['baseline']['before']['record'],
                         dict(tick=1, room=32, main=5, rng=7))
        self.assertEqual(transition['baseline']['after']['record']['main'], 3)
        self.assertEqual(transition['replay']['after']['line'], 5)
        self.assertFalse(result['full_baseline_match'])

    def test_tick_zero_is_compared_and_transition_type_changes_are_exact(self):
        left = self.rows([dict(room=0, main=0), dict(room=False, main=0)])
        right = self.rows([dict(room=0, main=1), dict(room=0, main=1)])
        result = self.compare(left, right, 2)
        self.assertEqual(result['first_difference']['tick'], 0)
        self.assertEqual(result['first_transition_by_field']['room']['baseline']['after']['record']['tick'], 1)
        self.assertIsNone(result['first_transition_by_field']['room']['replay'])
        self.assertIsNone(result['first_transition_by_field']['room']['tick_delta'])

    def test_no_transition_is_explicit_and_default_positive_mode_is_unchanged(self):
        rows = self.rows([dict(room=32, main=5)] * 4)
        result = self.compare(rows, rows)
        self.assertTrue(result['full_baseline_match'])
        self.assertEqual(result['first_transition_by_field']['room'],
                         dict(baseline=None, replay=None, tick_delta=None))
        with self.assertRaises(ValueError):
            PREFIX.compare_continuous(rows, rows, 'STARTUP', 4)

    def test_transition_never_masks_missing_field_gap_or_duplicate_tail(self):
        rows = self.rows([dict(room=32, main=5), dict(room=256, main=3),
                          dict(room=256, main=3), dict(room=256, main=3)])
        for bad in (rows[:2] + rows[3:], rows + rows[-1:],
                    self.rows([dict(room=32, main=5), dict(main=3)])):
            with self.subTest(bad=bad):
                result = self.compare(rows, bad)
                self.assertFalse(result['full_baseline_match'])
                self.assertTrue(result['validation_errors'])

    def test_cli_startup_fields_and_handoff_context(self):
        rows = self.rows([dict(room=32, main=5), dict(room=256, main=3)])
        with tempfile.TemporaryDirectory() as directory:
            baseline, replay = (Path(directory) / name for name in ('left.log', 'right.log'))
            baseline.write_text(''.join(rows), encoding='utf-8')
            replay.write_text(''.join(rows), encoding='utf-8')
            command = [sys.executable, '-B', str(SCRIPT), str(baseline), str(replay),
                       '--tag', 'STARTUP', '--require-contiguous', '--from-tick', '0',
                       '--before-tick', '2', '--first-difference-per-field',
                       '--transition-field', 'room', '--transition-field', 'main']
            run = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(run.returncode, 0, run.stderr)
            self.assertEqual(json.loads(run.stdout)['first_transition_by_field']['room']['tick_delta'], 0)
            replay.write_text(''.join(self.rows([dict(room=32, main=5)] * 2)), encoding='utf-8')
            run = subprocess.run(command, capture_output=True, text=True)
            self.assertEqual(run.returncode, 2, run.stderr)
            self.assertFalse(json.loads(run.stdout)['full_baseline_match'])


class ReplayPrefix(unittest.TestCase):
    def compare(self, baseline, replay):
        return PREFIX.compare(baseline, replay, {"START", "PLAY"}, before_tick=7)

    def test_same_tick_window_ignores_unselected_and_later_records(self):
        result = self.compare([START, PLAY], ["other log\n", START, PLAY, AFTER])
        self.assertTrue(result["full_baseline_match"])
        self.assertEqual(result["tag_counts"], {"START": 1, "PLAY": 1})

    def test_missing_record_fails_coverage(self):
        result = self.compare([START, PLAY], [START, AFTER])
        self.assertFalse(result["full_baseline_match"])
        self.assertEqual(result["records_matched"], 1)
        self.assertEqual(result["first_difference"], {
            "expected": ("PLAY", {"tick": 6, "hp": 10}), "actual": None,
        })

    def test_live_stream_stops_consuming_at_first_difference(self):
        def replay():
            yield START
            yield PLAY.replace("10", "9")
            self.fail("Consumed replay after divergence")

        result = self.compare([START, PLAY], replay())
        self.assertFalse(result["full_baseline_match"])
        self.assertEqual(result["first_difference"]["actual"], ("PLAY", {"tick": 6, "hp": 9}))

    def test_missing_baseline_tag_fails_closed(self):
        with self.assertRaisesRegex(ValueError, "No baseline records in range for PLAY"):
            self.compare([START, AFTER], [START, PLAY])

    def test_plain_text_keeps_exact_order_and_chooses_longer_prefix(self):
        prefixes = ["QA Title ", "QA Title Load "]
        later = "QA Title Load tick511 another-row\n"
        result = PREFIX.compare_text([TITLE, LOAD, later], [TITLE, PLAY, LOAD, later], prefixes, before_tick=511)
        self.assertTrue(result["full_baseline_match"])
        self.assertEqual(result["tag_counts"], {"QA Title": 1, "QA Title Load": 1})

        changed = LOAD.replace(" done1", "  done1")
        mismatch = PREFIX.compare_text([TITLE, LOAD], [TITLE, changed], prefixes, before_tick=511)
        self.assertFalse(mismatch["full_baseline_match"])
        self.assertEqual(mismatch["first_difference"], {
            "expected": ("QA Title Load", LOAD.rstrip("\n")),
            "actual": ("QA Title Load", changed.rstrip("\n")),
        })
        reordered = PREFIX.compare_text([TITLE, LOAD], [LOAD, TITLE], prefixes, before_tick=511)
        self.assertEqual(reordered["records_matched"], 0)

    def test_plain_text_missing_record_preserves_coverage_failure(self):
        result = PREFIX.compare_text([TITLE, LOAD], [TITLE], ["QA Title", "QA Title Load"], before_tick=511)
        self.assertEqual(result["records_matched"], 1)
        self.assertIsNone(result["first_difference"]["actual"])
        self.assertFalse(result["full_baseline_match"])

    def test_plain_text_rejects_empty_or_missing_selection(self):
        for prefixes in ([], [" "], ["QA Title\n"]):
            with self.subTest(prefixes=prefixes), self.assertRaisesRegex(ValueError, "nonempty text prefixes"):
                PREFIX.compare_text([TITLE], [TITLE], prefixes, before_tick=511)
        with self.assertRaisesRegex(ValueError, "No baseline records in range for QA Title Load"):
            PREFIX.compare_text([TITLE, LOAD], [TITLE, LOAD], ["QA Title", "QA Title Load"], before_tick=510)

    def test_plain_text_rejects_malformed_selected_tick(self):
        with self.assertRaisesRegex(ValueError, "Line 2, QA Title Load: expected tickN or tick=N"):
            PREFIX.compare_text(
                [TITLE, LOAD], [TITLE, "QA Title Load tick510x done1\n"],
                ["QA Title", "QA Title Load"], before_tick=511,
            )

    def test_mixed_records_check_order_across_input_and_presentation(self):
        present = "PRESENT tick=6 scene=4\n"
        baseline = [START, PLAY, present, AFTER]
        selected = {"tags": {"START", "PLAY"}, "text_prefixes": ["PRESENT"], "before_tick": 7}
        result = PREFIX.compare(baseline, baseline, **selected)
        self.assertEqual(result["tag_counts"], {"START": 1, "PLAY": 1, "PRESENT": 1})
        self.assertTrue(result["full_baseline_match"])

        reordered = PREFIX.compare(baseline, [START, present, PLAY, AFTER], **selected)
        self.assertEqual(reordered["records_matched"], 1)
        self.assertEqual(reordered["first_difference"], {
            "expected": ("PLAY", {"tick": 6, "hp": 10}),
            "actual": ("PRESENT", present.rstrip("\n")),
        })

    def test_mixed_records_fail_closed_on_missing_or_ambiguous_text(self):
        with self.assertRaisesRegex(ValueError, "No baseline records in range for PRESENT"):
            PREFIX.compare([START], [START], {"START"}, 7, text_prefixes=["PRESENT"])
        with self.assertRaisesRegex(ValueError, "cannot be both JSON and text"):
            PREFIX.compare([START], [START], {"START"}, 7, text_prefixes=["START"])

    def test_raw_mode_excludes_boundary_and_does_not_read_replay_tail(self):
        def replay():
            yield b"native diagnostic\r\n"
            yield b"INPUT tick=6 ready=1\r\n"
            self.fail("Consumed replay at the excluded boundary")

        result = PREFIX.compare_bytes_before(
            [b"native diagnostic\r\n", b"INPUT tick=6 ready=1\r\n", b"STATE tick=7 old_stop\r\n"],
            replay(), b"STATE tick=7 ",
        )
        self.assertTrue(result["full_baseline_match"])
        self.assertEqual(result["baseline_boundary_line"], 3)
        self.assertEqual(result["lines_matched"], 2)

    def test_raw_mode_keeps_line_endings_and_rejects_a_truncated_replay(self):
        baseline = [b"native diagnostic\r\n", b"STATE tick=7 old_stop\r\n"]
        for replay in ([], [b"native diagnostic\n"]):
            result = PREFIX.compare_bytes_before(baseline, replay, b"STATE tick=7 ")
            self.assertFalse(result["full_baseline_match"])
            self.assertEqual(result["first_difference"]["line"], 1)

    def test_raw_mode_rejects_missing_or_empty_baseline_range(self):
        with self.assertRaisesRegex(ValueError, "does not contain"):
            PREFIX.compare_bytes_before([b"native diagnostic\n"], [b"native diagnostic\n"], b"STATE")
        with self.assertRaisesRegex(ValueError, "no preceding lines"):
            PREFIX.compare_bytes_before([b"STATE tick=7\n"], [], b"STATE")


class ContinuousOrdinary(unittest.TestCase):
    @staticmethod
    def rows(*ticks):
        return ["NATIVE_INPUT " + json.dumps({"tick": tick, "player": {"hp": 100},
                                             "input": {"held": 0, "axes": [0, 0]}}) + "\n"
                for tick in ticks]

    def compare(self, a, b, start=1, end=4):
        return PREFIX.compare_continuous(iter(a), iter(b), "NATIVE_INPUT", end, from_tick=start)

    def test_complete_stream_and_inclusive_start_exclusive_end(self):
        rows = self.rows(1, 2, 3, 4)
        changed_start = list(rows)
        changed_start[0] = changed_start[0].replace('"hp": 100', '"hp": 99')
        result = self.compare(rows, changed_start, start=2)
        self.assertTrue(result["full_baseline_match"])
        self.assertEqual(result["records_matched"], 2)

    def test_last_included_row_is_compared(self):
        rows = self.rows(1, 2, 3)
        changed = list(rows)
        changed[-1] = changed[-1].replace('"hp": 100', '"hp": 99')
        result = self.compare(rows, changed)
        self.assertEqual(result["records_matched"], 2)
        self.assertEqual(result["first_difference"]["tick"], 3)
        self.assertEqual(result["first_difference"]["field"], '$["player"]["hp"]')

    def test_missing_empty_identically_short_and_tick_order_fail(self):
        good = self.rows(1, 2, 3)
        for bad in ([], self.rows(1, 2), self.rows(1, 3), self.rows(2, 3),
                    self.rows(1, 2, 2, 3), self.rows(1, 2, 3, 3), self.rows(1, 2, 1)):
            for a, b in ((good, bad), (bad, good), (bad, bad)):
                with self.subTest(bad=bad), self.assertRaises(ValueError):
                    self.compare(a, b)

    def test_malformed_partial_duplicate_json_and_tick_types_fail(self):
        invalid = ['NATIVE_INPUT {\n', 'NATIVE_INPUT\n', 'NATIVE_INPUT []\n',
                   'NATIVE_INPUT {"tick":true}\n', 'NATIVE_INPUT {"tick":1.0}\n',
                   'NATIVE_INPUT {"tick":1,"tick":1}\n',
                   'NATIVE_INPUT {"tick":1,"value":NaN}\n',
                   self.rows(1)[0].rstrip("\n")]
        for row in invalid:
            with self.subTest(row=row), self.assertRaises(ValueError):
                self.compare([row], [row], end=2)

    def test_type_missing_field_and_array_shape_are_differences(self):
        pairs = [({"value": True}, {"value": 1}), ({"value": 1}, {"value": 1.0}),
                 ({"value": None}, {}), ({"value": [0]}, {"value": [0, 1]})]
        for a, b in pairs:
            rows = lambda value: ['NATIVE_INPUT ' + json.dumps(dict(tick=1, **value)) + '\n']
            with self.subTest(a=a, b=b):
                self.assertFalse(self.compare(rows(a), rows(b), end=2)["full_baseline_match"])

    def test_lazy_first_difference_and_boundary(self):
        def lines(hp):
            yield 'NATIVE_INPUT ' + json.dumps({"tick": 1, "hp": hp}) + '\n'
            self.fail("read beyond first difference")
        self.assertFalse(self.compare(lines(1), lines(2))["full_baseline_match"])
        def bounded():
            yield from self.rows(1, 2, 3, 4)
            self.fail("read beyond excluded tick")
        self.assertTrue(self.compare(bounded(), bounded())["full_baseline_match"])

    def test_nonempty_window_and_tag_are_required(self):
        for start, end in ((-1, 2), (2, 2), (3, 2)):
            with self.assertRaises(ValueError):
                self.compare([], [], start, end)
        with self.assertRaises(ValueError):
            PREFIX.compare_continuous([], [], "two tags", 2)


if __name__ == "__main__":
    unittest.main()
