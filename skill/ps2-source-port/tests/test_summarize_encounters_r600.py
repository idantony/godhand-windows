import json
from pathlib import Path
import runpy
import unittest

audit = runpy.run_path(str(Path(__file__).resolve().parents[1] / 'scripts' / 'summarize-encounters.py'))['audit']

class R600NativeAssistanceTests(unittest.TestCase):
    edit = b'QA_R600_NATIVE_HP1 room=600 t=88 stamp=20 dependency=201 before=192 after=1 state=100'
    lock = b'QA_R600_PLAYER_HP_LOCK room=600 t=90 before=83 after=100'
    population = b'QA_R600_NATIVE_HP1_STATE room=600 t=88 published=6 positive_hp=6 zero_hp=0'
    clear = b'QA_R600_FORCE_REINFORCEMENTS_CLEARED flags=60000080'

    def sample(self, tick, hp, **changes):
        row = dict(tick=tick, hp=hp, room=0x600, room_epoch=2, handle=183,
                   stamp=20, dependency=0x201, kind=0x20d, state=[0, 1, 0], actor_flags=32)
        row.update(changes)
        return b'NATIVE_ENEMY_STATE ' + json.dumps(row).encode()

    def test_markers_alone_are_not_death_or_victory(self):
        report = audit([self.edit, self.lock, self.population])
        self.assertEqual(report['r600_hp_controls'], [dict(room='R600', local_tick=88,
            stamp=20, dependency=0x201, before=192, applied=1, state=0x100)])
        self.assertEqual(report['r600_player_hp_locks'], [dict(room='R600', local_tick=90, before=83, applied=100)])
        self.assertEqual(report['r600_population_observations'][0]['published'], 6)
        for key in ('forced_reinforcement_clears', 'r600_reinforcement_actor_observations',
                    'player_hit_checks', 'door_observations'):
            self.assertFalse(report[key])
        self.assertEqual(report['consecutive_zero_hp'], 0)
        self.assertNotIn('victory', report)

    def test_adjacent_same_instance_zero_is_only_hp_assisted_observation(self):
        report = audit([self.sample(816, 192), self.edit, self.sample(817, 1), self.sample(818, 0)])
        self.assertEqual(report['r600_hp_controls'][0]['observed_tick'], 817)
        self.assertEqual(report['hp_assisted_transitions'], report['transitions'])
        self.assertEqual(report['r600_reinforcement_zero_hp_observations'], report['transitions'])
        row, = report['r600_reinforcement_actor_observations']
        self.assertEqual((row['hp'], row['state'], row['actor_flags']), (0, [0, 1, 0], 32))
        self.assertFalse(report['forced_reinforcement_clears'])

    def test_identity_epoch_dependency_and_tick_gaps_do_not_certify_edit(self):
        for changes, tick in ((dict(handle=184), 817), (dict(room_epoch=3), 817),
                              (dict(dependency=0x21a), 817), ({}, 818)):
            with self.subTest(changes=changes, tick=tick):
                report = audit([self.sample(816, 192), self.edit,
                                self.sample(tick, 1, **changes), self.sample(tick + 1, 0, **changes)])
                self.assertNotIn('observed_tick', report['r600_hp_controls'][0])
                self.assertFalse(report['hp_assisted_transitions'])

    def test_multiple_edits_and_repeated_markers_are_preserved(self):
        edits = [self.edit.replace(b'stamp=20', f'stamp={n}'.encode()) for n in (20, 21)]
        rows = [self.sample(816, 192, stamp=n, handle=183+n) for n in (20, 21)] + edits
        rows += [self.sample(t, hp, stamp=n, handle=183+n) for t, hp in ((817, 1), (818, 0)) for n in (20, 21)]
        report = audit(rows + [self.lock, self.lock, self.population, self.population])
        self.assertEqual(len(report['hp_assisted_transitions']), 2)
        self.assertEqual(len(report['r600_player_hp_locks']), 2)
        self.assertEqual(len(report['r600_population_observations']), 2)

    def test_zero_before_first_sample_and_zero_population_cannot_prove_death(self):
        report = audit([self.edit, self.sample(817, 0), self.population.replace(
            b'positive_hp=6 zero_hp=0', b'positive_hp=0 zero_hp=6')])
        self.assertEqual(report['consecutive_zero_hp'], 0)
        self.assertFalse(report['hp_assisted_transitions'])
        self.assertNotIn('observed_tick', report['r600_hp_controls'][0])
        self.assertEqual(report['r600_population_observations'][0]['zero_hp'], 6)
        self.assertFalse(report['door_observations'])

    def test_force_clear_breaks_hp_and_door_continuity(self):
        state = b'QA_NATIVE_STATE {"room":1536,"tick":816,"state":4}'
        report = audit([self.sample(816, 192), state, self.edit, self.clear,
                        b'LAB_JMP room=600 jump=1 t=89', b'LAB_4 door callback ret=0 pc=0', self.sample(817, 0)])
        self.assertEqual(report['consecutive_zero_hp'], 0)
        self.assertNotIn('positive_hp_stamps', report['door_observations'][0])
        self.assertFalse(report['hp_assisted_transitions'])
        self.assertEqual(audit([self.clear])['forced_reinforcement_clears'], [dict(room='R600', after='60000080')])

    def test_invalid_r600_producer_records_fail_closed(self):
        edits = [(b'stamp=20', b'stamp=19'), (b'stamp=20', b'stamp=26'),
                 (b'dependency=201', b'dependency=203'), (b'before=192', b'before=1'),
                 (b'before=192', b'before=32768'), (b'state=100', b'state=1101'),
                 (b'after=1', b'after=0'), (b'room=600', b'room=601'), (b't=88', b't=4294967296')]
        invalid = [self.edit.replace(a,b) for a,b in edits] + [self.edit + b' extra=1',
            self.lock.replace(b'before=83', b'before=0'), self.lock.replace(b'before=83', b'before=100'),
            self.lock.replace(b'after=100', b'after=5001'), self.population.replace(b'published=6', b'published=5'),
            self.population.replace(b'published=6', b'published=11')]
        for line in invalid:
            with self.subTest(line=line), self.assertRaises(ValueError):
                audit([line])

    def test_unknown_r600_controls_remain_visible(self):
        row, = audit([b'QA_R600_FUTURE_CONTROL x=1'])['unclassified_private_assistance']
        self.assertEqual(row['marker'], 'QA_R600_FUTURE_CONTROL')

    def test_six_assisted_spawns_and_unfinished_frontier(self):
        # Minimal events in the original order. Keep local counters independent
        # from the global observation tick and preserve the unresolved stop.
        deps = (0x201, 0x201, 0x22c, 0x201, 0x201, 0x201)
        def actors(tick, hp):
            return [self.sample(tick, hp, stamp=i, handle=163+i, dependency=dep)
                    for i, dep in enumerate(deps, 20)]
        events = [b'QA_R600_NATIVE_HP1_STATE room=600 t=1 published=0 positive_hp=0 zero_hp=0']
        events.extend(actors(816, 192))
        events.extend(f'QA_R600_NATIVE_HP1 room=600 t=88 stamp={i} dependency={dep:x} before=192 after=1 state=100'.encode()
                      for i, dep in enumerate(deps, 20))
        events.append(self.population)
        events.extend(actors(817, 1))
        for last_tick, frontier in ((939, '0025E600'), (855, '00262AA8')):
            with self.subTest(frontier=frontier):
                final = dict(tick=last_tick, phase=1, room=0x600, state=4, frontier=frontier,
                             player=[100, 0, 0, 0, 0, 0])
                report = audit(events + [b'QA_NATIVE_STATE ' + json.dumps(final).encode()])
                self.assertEqual(len(report['r600_hp_controls']), 6)
                self.assertEqual(sum(row['before'] - row['applied'] for row in report['r600_hp_controls']), 1146)
                self.assertTrue(all(row['observed_tick'] == 817 for row in report['r600_hp_controls']))
                self.assertEqual(len(report['r600_population_observations']), 2)
                for key in ('r600_player_hp_locks', 'forced_reinforcement_clears',
                            'r600_reinforcement_zero_hp_observations', 'door_observations'):
                    self.assertFalse(report[key])
                self.assertEqual({row['hp'] for row in report['r600_reinforcement_actor_observations']}, {1})
                final = report['r600_last_runtime_observation']
                self.assertEqual((final['tick'], final['frontier']), (last_tick, frontier))
                self.assertEqual(final['player'][0], 100)

class R600IdleControlTests(unittest.TestCase):
    # Synthetic unit events only; no replay fixtures or private files.
    hold = b"QA_R600_NATIVE_IDLE_HOLD room=600 stamp=20 dependency=201 motion=16 sequence=32 blend=10 hp=1"
    request = b"QA_R600_NATIVE_IDLE_REQUEST room=600 stamp=20 prior=00000100 motion=16 sequence=32"
    direction = b"QA_R600_APPROACH_DIRECTION tick=7 stamp=20 orientation=2"

    def test_holds_aggregate_by_stamp_and_dependency_without_per_frame_rows(self):
        report = audit([self.hold] * 1000 + [self.hold.replace(b"stamp=20", b"stamp=21"),
                       self.hold.replace(b"dependency=201", b"dependency=22c")])
        rows = report["r600_idle_holds"]
        self.assertEqual(len(rows), 3)
        self.assertEqual([(v["stamp"], v["dependency"], v["count"]) for v in rows],
                         [(20, 0x201, 1000), (21, 0x201, 1), (20, 0x22c, 1)])
        self.assertEqual(rows[0]["motion_bindings"], [dict(motion=16, sequence=32, blend=10)])
        self.assertEqual(report["consecutive_zero_hp"], 0)
        self.assertFalse(report["forced_reinforcement_clears"])

    def test_aggregate_preserves_changed_binding_and_hp_range(self):
        changed = self.hold.replace(b"motion=16", b"motion=48").replace(b"hp=1", b"hp=9")
        row, = audit([self.hold, changed, self.hold])["r600_idle_holds"]
        self.assertEqual((row["count"], row["hp_min"], row["hp_max"], row["last_hp"]), (3, 1, 9, 1))
        self.assertEqual(len(row["motion_bindings"]), 2)

    def test_requests_and_selected_rays_are_ai_input_assistance_only(self):
        report = audit([self.request, self.direction, self.direction])
        self.assertEqual(report["r600_idle_requests"], [dict(room="R600", stamp=20, prior=0x100, motion=16, sequence=32)])
        self.assertEqual(report["r600_approach_directions"], [dict(room="R600", local_tick=7, stamp=20, orientation=2)] * 2)
        self.assertFalse(report["r600_hp_controls"])
        self.assertFalse(report["r600_player_hp_locks"])
        self.assertFalse(report["transitions"])
        self.assertFalse(report["door_observations"])
        self.assertNotIn("victory", report)
        self.assertNotIn("direction_mode", report["r600_approach_directions"][0])
        accepted = self.request.replace(b"00000100", b"00010100")
        self.assertEqual(audit([accepted])["r600_idle_requests"][0]["prior"], 0x10100)

    def test_idle_controls_do_not_turn_an_observed_zero_into_a_forced_clear(self):
        def sample(tick, hp):
            row = dict(tick=tick, hp=hp, room=0x600, room_epoch=3, handle=91, stamp=20,
                       dependency=0x201, state=[1, 4, 2], actor_flags=32)
            return b"NATIVE_ENEMY_STATE " + json.dumps(row).encode()
        report = audit([sample(9, 1), self.hold, self.request, self.direction, sample(10, 0)])
        self.assertEqual(report["consecutive_zero_hp"], 1)
        self.assertFalse(report["hp_assisted_transitions"])
        self.assertFalse(report["forced_reinforcement_clears"])
        row, = report["r600_reinforcement_actor_observations"]
        self.assertEqual((row["hp"], row["state"]), (0, [1, 4, 2]))
        # No completed death or victory is inferred from a raw HP transition.
        self.assertNotIn("kills", report)
        self.assertNotIn("victory", report)

    def test_idle_markers_preserve_hp_edit_provenance(self):
        def sample(tick, hp):
            row = dict(tick=tick, hp=hp, room=0x600, room_epoch=3, handle=91, stamp=20, dependency=0x201)
            return b"NATIVE_ENEMY_STATE " + json.dumps(row).encode()
        hp = b"QA_R600_NATIVE_HP1 room=600 t=2 stamp=20 dependency=201 before=50 after=1 state=100"
        report = audit([sample(9, 50), hp, self.hold, sample(10, 1), self.direction, sample(11, 0)])
        self.assertEqual(report["hp_assisted_transitions"], report["transitions"])
        self.assertEqual(report["r600_hp_controls"][0]["observed_tick"], 10)

    def test_malformed_holds_fail_closed(self):
        replacements = [(b"stamp=20", b"stamp=19"), (b"stamp=20", b"stamp=26"),
                        (b"dependency=201", b"dependency=203"), (b"motion=16", b"motion=0"),
                        (b"motion=16", b"motion=4294967296"), (b"sequence=32", b"sequence=0"),
                        (b"blend=10", b"blend=0"), (b"hp=1", b"hp=0"),
                        (b"hp=1", b"hp=32768"), (b"room=600", b"room=601")]
        for line in [self.hold.replace(x, y) for x, y in replacements] + [self.hold + b" extra=1"]:
            with self.subTest(line=line), self.assertRaises(ValueError):
                audit([line])

    def test_malformed_requests_fail_closed(self):
        replacements = [(b"prior=00000100", b"prior=00000101"), (b"prior=00000100", b"prior=01000100"),
                        (b"prior=00000100", b"prior=100"), (b"stamp=20", b"stamp=26"),
                        (b"motion=16", b"motion=0"), (b"sequence=32", b"sequence=4294967296")]
        for line in [self.request.replace(x, y) for x, y in replacements] + [self.request + b" extra=1"]:
            with self.subTest(line=line), self.assertRaises(ValueError):
                audit([line])

    def test_malformed_selected_directions_fail_closed(self):
        replacements = [(b"orientation=2", b"orientation=4"), (b"orientation=2", b"orientation=5"),
                        (b"tick=7", b"tick=-1"), (b"tick=7", b"tick=4294967296"),
                        (b"stamp=20", b"stamp=26")]
        for line in [self.direction.replace(x, y) for x, y in replacements] + [self.direction + b" extra=1"]:
            with self.subTest(line=line), self.assertRaises(ValueError):
                audit([line])


if __name__ == '__main__':
    unittest.main()
