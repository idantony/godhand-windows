import copy
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location(
    'r100_sound_reference', Path(__file__).resolve().parents[2] / 'tools/r100_sound_reference.py')
helper = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(helper)


def marker(tag, row):
    return tag + ' ' + json.dumps(row) + '\n'


class DonorTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.reference, self.donor = self.root / 'reference', self.root / 'donor'
        self.reference.mkdir()
        self.donor.mkdir()
        self.rows = [dict(tick=tick, room=256 if tick == 9 else 32,
                          main=3 if tick == 9 else 5 if tick >= 2 else 4 if tick else 0,
                          title_move=0, movie_frames=0 if not tick else 90,
                          movie_complete=int(bool(tick)), event=0, event_state=0, cut=-1,
                          cut_frame_bits=3212836864, scene=tick, move=0,
                          rng_index=tick * 2, rng_block_word=123) for tick in range(10)]
        self.polls = list(range(91))
        self.waits = [dict(tick=tick, epoch=1, room=32, next_room=256, state=5, phase=2,
                           bgm_ready=1, se_nodes=int(tick == 4), exposed_ready=int(tick == 5),
                           raw_ready=int(tick == 5), accepted=1) for tick in (4, 5)]
        self.write(self.reference)
        self.write(self.donor, waits=self.waits)

    def write(self, directory, *, rows=None, polls=None, waits=()):
        text = marker('QA_MOVIE0_READ_POLLS', self.polls if polls is None else polls)
        text += ''.join(marker('QA_R100_STARTUP_MT', row) for row in
                        (self.rows if rows is None else rows))
        text += ''.join(marker('QA_SOUND_EXIT_WAIT', row) for row in waits)
        (directory / 'stderr.log').write_text(text)

    def validate(self):
        return helper.validate_donor(self.reference, self.donor)

    def test_measured_prefix_returns_scoped_prepare_input_and_provenance(self):
        result = self.validate()
        self.assertEqual(result['reference'], str(self.donor.resolve()))
        self.assertEqual(result['through_tick'], 9)
        proof = result['provenance']
        self.assertEqual(proof['startup_samples'], 10)
        self.assertEqual(proof['measured_waits'], 2)
        self.assertFalse(proof['original_audio_device_observed'])
        trial = self.root / 'trial'
        trial.mkdir()
        metadata = helper.sound.prepare(self.donor, trial, {}, {}, through_tick=result['through_tick'])
        self.assertEqual(metadata['sound_exit_schedule_sha256'], proof['measured_waits_sha256'])
        self.assertEqual(proof['original_trace_sha256'], helper._hash((self.reference / 'stderr.log').read_bytes()))

    def test_later_other_room_waits_are_never_borrowed(self):
        later = dict(self.waits[-1], tick=20, epoch=2, room=256, next_room=257)
        self.write(self.donor, waits=[*self.waits, later])
        result = self.validate()
        self.assertEqual(result['provenance']['measured_waits'], 2)
        trial = self.root / 'trial'
        trial.mkdir()
        pin = helper.sound.prepare(self.donor, trial, {}, {}, through_tick=result['through_tick'])
        self.assertEqual(pin['sound_exit_polls'], 2)

    def test_any_startup_field_difference_including_boundary_rejected(self):
        for tick, key in ((0, 'rng_index'), (3, 'cut_frame_bits'), (9, 'scene')):
            with self.subTest(tick=tick, key=key):
                rows = copy.deepcopy(self.rows)
                rows[tick][key] += 1
                self.write(self.donor, rows=rows, waits=self.waits)
                with self.assertRaisesRegex(ValueError, 'startup prefix differs'):
                    self.validate()

    def test_missing_duplicate_or_unknown_startup_fields_rejected(self):
        for mode in ('missing-tick', 'duplicate-tick', 'missing-field', 'unknown-field', 'boolean'):
            with self.subTest(mode=mode):
                rows = copy.deepcopy(self.rows)
                if mode == 'missing-tick': del rows[3]
                elif mode == 'duplicate-tick': rows.insert(3, rows[3])
                elif mode == 'missing-field': del rows[3]['event']
                elif mode == 'unknown-field': rows[3]['unknown'] = 1
                else: rows[3]['event'] = False
                self.write(self.donor, rows=rows, waits=self.waits)
                with self.assertRaises(ValueError): self.validate()

    def test_movie_poll_difference_and_incomplete_startup_rejected(self):
        self.write(self.donor, polls=[*range(90), 92], waits=self.waits)
        with self.assertRaisesRegex(ValueError, 'Movie0'): self.validate()
        self.write(self.donor, rows=self.rows[:-1], waits=self.waits)
        with self.assertRaisesRegex(ValueError, 'handoff'): self.validate()

    def test_wrong_initial_route_and_missing_exit_rejected(self):
        for rows in ([dict(row, room=257) for row in self.rows],
                     [dict(row, main=4) if row['main'] == 5 else row for row in self.rows]):
            self.write(self.donor, rows=rows, waits=self.waits)
            with self.assertRaises(ValueError): self.validate()

    def test_wrong_wait_owner_epoch_gap_or_release_rejected(self):
        variants = [[], [dict(self.waits[0], room=256), self.waits[1]],
                    [dict(self.waits[0], epoch=2), self.waits[1]],
                    [dict(self.waits[0], tick=3), self.waits[1]],
                    [self.waits[0], dict(self.waits[1], phase=3)],
                    [self.waits[0]], [self.waits[1]],
                    [dict(self.waits[0], exposed_ready=1), self.waits[1]]]
        # A single measured success is valid if it starts at the original first
        # poll. Here it would omit tick4, so also bind the first poll to Main5.
        for waits in variants:
            with self.subTest(waits=waits):
                self.write(self.donor, waits=waits)
                with self.assertRaises(ValueError): self.validate()

    def test_existing_reference_visible_wait_conflict_rejected(self):
        self.write(self.reference, waits=[dict(self.waits[-1], tick=4)])
        with self.assertRaisesRegex(ValueError, 'different visible'): self.validate()


if __name__ == '__main__':
    unittest.main()
