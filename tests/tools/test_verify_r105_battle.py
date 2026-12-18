"""Unit tests for the physical menu route. No game data is required."""
import importlib.util
import struct
from pathlib import Path
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[2] / "tools/verify-r105-battle.py"
SPEC = importlib.util.spec_from_file_location("verify_r105_battle", SCRIPT)
CHECK = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CHECK)


class ContinueEvidence(unittest.TestCase):
    def setUp(self):
        sequence = [(1, 1), (2, 1), (3, 0), (4, 0), (5, 0), (5, 1), (8, 1), (9, 1), (21, 1)]
        self.menu = [dict(tick=t, move=7, room=2, phase=p, choice=c, ready=1)
                     for t, (p, c) in zip((2, 3, 4, 5, 6, 7, 9, 10, 11), sequence)]
        self.actions = [dict(room=2, move=7, tick=6 + i, offset=i, hp=1,
                             pad=[b, 0, 0, 0, 0, 1, 0, 0]) for i, b in enumerate((2, 0, 4096))]

    def test_menu_requires_order_ready_choice_and_release(self):
        CHECK.check_continue(self.menu, self.actions, 1, 12)
        for index, delta in [(4, dict(ready=0)), (5, dict(choice=0)), (6, dict(tick=8))]:
            menu = self.menu.copy()
            menu[index] = dict(menu[index], **delta)
            with self.assertRaises(ValueError):
                CHECK.check_continue(menu, self.actions, 1, 12)
        with self.assertRaises(ValueError):
            CHECK.check_continue(self.menu, [self.actions[0], self.actions[2]], 1, 12)

    def test_credit_is_distinct_from_zero_hp_and_actor_release(self):
        states = {i: dict(epoch=6, completed=True, room_known=True, defeats=int(i >= 6))
                  for i in range(1, 9)}
        rosters = {i: dict(room_epoch=6, status=0, count=int(i < 8)) for i in states}
        actors = {i: {9: dict(handle=9, kind=0x202, dependency=0x200, stamp=11, room_epoch=6, hp=hp)}
                  for i, hp in enumerate((74, 50, 26, 2, 0, 0, 0), 1)}
        def check():
            return CHECK.first_defeat(states, rosters, actors, 1, 8)
        result = check()
        self.assertEqual((result["hp"][-1][0], result["credited"], result["first_absent"]), (5, 6, 8))
        for record, key, value in ((states[4], "defeats", 1), (states[6], "completed", False),
                                    (actors[5][9], "hp", 1), (actors[6][9], "handle", 10),
                                    (rosters[8], "count", 1), (rosters[2], "room_epoch", 7)):
            old = record[key]
            record[key] = value
            with self.assertRaises(ValueError):
                check()
            record[key] = old

    def test_ordered_credits_bind_each_living_actor_and_room_flag(self):
        states, actors, rosters = {}, {}, {}
        for t in range(1, 9):
            states[t] = dict(epoch=6, completed=True, room_known=True, defeats=(t >= 4) + (t >= 6),
                             dead2=t >= 6, dead16=t >= 4)
            actors[t] = {h: dict(handle=h, kind=0x202, dependency=dep, stamp=stamp, room_epoch=6,
                                 hp=hp if t < zero else 0)
                         for h, dep, stamp, hp, zero, last in ((9, 512, 16, 74, 3, 5), (8, 522, 2, 148, 5, 7))
                         if t <= last}
            rosters[t] = dict(room_epoch=6, status=0, count=len(actors[t]))

        def check(order=(16, 2)):
            return CHECK.credited_defeats(states, rosters, actors, 1, 8, order)

        self.assertEqual([(a["stamp"], a["credited"], a["first_absent"]) for a in check()],
                         [(16, 4, 6), (2, 6, 8)])
        for order in ((2, 16), (16, 16), (16,), (16, 2, 7)):
            with self.assertRaises(ValueError):
                check(order)
        for row, key, bad in ((states[3], "dead16", True), (states[6], "dead2", False),
                              (states[5], "defeats", 0), (actors[2][9], "dependency", 522),
                              (actors[4][8], "hp", 0), (actors[7][8], "hp", 4)):
            old = row[key]
            row[key] = bad
            with self.assertRaises(ValueError):
                check()
            row[key] = old

    def test_escape_debits_the_new_child_before_the_parent_is_counted(self):
        room, rosters, actors = {}, {}, {}
        pos = [4, 5, 6]
        request = dict(parent=22, caller="0025BCC0", resource=544, dependency=544,
                       flags=0x01000000, manager53e=7, xyz_bits=pos, yaw_bits=29)
        result = dict(parent=22, status=0, frontier="00000000")
        phases = [[1, 14, n] for n in range(4)] + [[1, 7, 1], [1, 14, 0], [1, 14, 1], [1, 20, 1]]
        for t in range(1, 19):
            actors[t] = {}
            room[t] = dict(epoch=4, room_known=True, completed=True, defeats=int(t >= 6 and t != 11),
                           dead2=False, dead16=t >= 12)
            for stamp, h, hp in ((11, 21, [74, 69, 45, 21, 0, 0]),
                                 (16, 22, [74] * 7 + [62, 50, 0, 0, 0])):
                if t <= len(hp):
                    actors[t][h] = dict(handle=h, room_epoch=4, stamp=stamp, kind=0x202,
                                        dependency=0x200, hp=hp[t-1])
            if t >= 11:
                actors[t][23] = dict(handle=23, stamp=255, room_epoch=4, kind=544, dependency=544,
                                     state=phases[t-11], position_bits=pos, yaw_bits=29,
                                     hp=330 if t < 15 else 318 if t == 15 else 306)
            rosters[t] = dict(room_epoch=4, status=0, count=len(actors[t]))

        def check():
            return CHECK.escape_counter(room, rosters, actors, 1, 18, [request], [result])

        proof = check()
        self.assertEqual((proof["spawn"], proof["parent"]["credited"], proof["net_defeats"]), (11, 12, 1))
        with self.assertRaises(ValueError):
            CHECK.credited_defeats(room, rosters, actors, 1, 18, [11, 16])
        for obj, key, bad in ((request, "flags", 0x02000000), (result, "status", 4),
                              (room[11], "defeats", 1), (room[12], "dead16", False),
                              (actors[11][23], "position_bits", [5, 6, 7]), (actors[13][23], "state", [1, 14, 0]),
                              (actors[16][23], "handle", 22), (actors[17][23], "hp", 310)):
            previous = obj[key]
            obj[key] = bad
            with self.assertRaises(ValueError):
                check()
            obj[key] = previous

    def test_air_counter_preserves_hp_until_the_second_attack(self):
        room, rosters, actors = {}, {}, {}
        pos = [7, 4, 2]
        request = dict(parent=22, caller="00253DE8", resource=544, dependency=544,
                       flags=0x02000000, manager53e=7, xyz_bits=pos, yaw_bits=29)
        result = dict(parent=22, status=0, frontier="00000000")
        phases = [[1, 14, n] for n in range(4)] + [[1, 7, 1], [1, 9, 1], [1, 9, 2], [1, 9, 3],
                  [0, 0, 0], [0, 0, 1], [0, 21, 0], [0, 21, 1], [1, 1, 1], [0, 21, 0],
                  [0, 21, 1], [0, 107, 0], [0, 107, 1]]
        for t in range(1, 32):
            actors[t] = {}
            room[t] = dict(epoch=4, room_known=True, completed=True, defeats=int(t >= 6 and t != 15),
                           dead2=False, dead16=t >= 16)
            for stamp, h, hp in ((11, 21, [74, 69, 45, 21, 0, 0]),
                                 (16, 22, [74] * 7 + [62, 50, 38, 26, 14, 2, 0, 0, 0])):
                if t <= len(hp):
                    actors[t][h] = dict(handle=h, room_epoch=4, stamp=stamp, kind=0x202,
                                        dependency=0x200, hp=hp[t-1])
            if t >= 15:
                actors[t][23] = dict(handle=23, stamp=255, room_epoch=4, kind=544, dependency=544,
                                     state=phases[t-15], position_bits=pos, yaw_bits=29,
                                     hp=330 if t < 19 else 318 if t < 27 else 294)
            rosters[t] = dict(room_epoch=4, status=0, count=len(actors[t]))

        def check(hit=29):
            return CHECK.escape_counter(room, rosters, actors, 1, 31, [request], [result],
                                        [[1, 1], [20, 21], [hit, 1]])

        proof = check()
        self.assertEqual((proof["lift"], proof["landing"], proof["net_defeats"]), (20, 22, 1))
        with self.assertRaises(ValueError):
            check(26)
        for obj, key, bad in ((request, "caller", "0025BCC0"), (request, "flags", 0x01000000),
                              (actors[20][23], "hp", 306), (actors[21][23], "state", [1, 9, 3]),
                              (actors[29][23], "state", [1, 1, 1]), (room[15], "defeats", 1)):
            old, obj[key] = obj[key], bad
            with self.assertRaises(ValueError):
                check()
            obj[key] = old

    def test_standing_child_and_two_pickups_preserve_the_net_counter(self):
        room, rosters, actors = {}, {}, {}
        request = dict(parent=22, caller="0025E790", resource=544, dependency=544,
                       flags=0, manager53e=7, xyz_bits=[2, 3, 5], yaw_bits=8)
        result = dict(parent=22, status=0, frontier="00000000")
        phases = [[0, 4, 0], [0, 4, 1], [1, 0, 1], [0, 0, 0], [0, 21, 0], [0, 21, 1],
                  [1, 1, 1], [1, 0, 1], [0, 0, 0], [0, 21, 0], [1, 0, 1], [0, 0, 0]]
        for t in range(1, 86):
            actors[t] = {}
            room[t] = dict(epoch=4, room_known=True, completed=True, dead16=t >= 59, dead2=t >= 82,
                           defeats=int(t >= 6) - int(t >= 20) + int(t >= 59) + int(t >= 82))
            for stamp, h, dep, hp, release in (
                    (11, 21, 512, [74, 69, 45, 21, 0], 7),
                    (16, 22, 512, [74]*9 + [62, 50, 38, 26, 23, 19, 15, 11, 5, 2, 0], 62),
                    (2, 24, 522, [148]*63 + [145, 141, 137, 131, 128, 124, 120, 108, 96, 84, 72,
                                             60, 48, 36, 24, 12, 0], 84)):
                if t < release:
                    actors[t][h] = dict(handle=h, stamp=stamp, room_epoch=4, kind=514,
                                        dependency=dep, hp=hp[min(t, len(hp))-1])
            if t >= 20:
                actors[t][23] = dict(handle=23, stamp=255, room_epoch=4, kind=544, dependency=544,
                                     state=phases[min(t-20, 11)], position_bits=[2, 3, 5], yaw_bits=8,
                                     hp=330 if t < 22 else 326 if t < 26 else 314 if t == 26 else 311 if t < 30 else 307)
            money = 2700 if t < 60 else 2900 if t < 83 else 3100
            rosters[t] = dict(room_epoch=4, status=0, count=len(actors[t]), resources=dict(save=dict(money=money)))

        def check():
            return CHECK.standing_counter(room, rosters, actors, 1, 85, [request], [result])

        proof = check()
        self.assertEqual((proof["net_defeats"], proof["third"]["first_absent"]), (2, 84))
        for obj, key, bad in ((request, "caller", "00253DE8"), (request, "flags", 0x01000000),
                              (room[20], "defeats", 1), (room[58], "defeats", 1), (room[82], "dead2", False),
                              (actors[26][23], "hp", 326), (actors[30][23], "state", [0, 0, 0]),
                              (actors[65][24], "hp", 140), (rosters[82]["resources"]["save"], "money", 3100)):
            old, obj[key] = obj[key], bad
            with self.assertRaises(ValueError):
                check()
            obj[key] = old

        with self.assertRaises(ValueError):
            CHECK.standing_counter(room, rosters, actors, 1, 85, [request], [result], count=4)
        for t in range(86, 96):
            room[t] = dict(room[85], defeats=2 if t < 93 else 3)
            rosters[t] = dict(rosters[85])
            actors[t] = dict(actors[85])
        for t in range(1, 94):
            hp = [74, 62, 50, 38, 26, 14, 2, 0][min(7, max(0, t - 85))]
            actors[t][25] = dict(handle=25, stamp=8, room_epoch=4, kind=514, dependency=515, hp=hp)
            rosters[t]["count"] += 1
        proof = CHECK.standing_counter(room, rosters, actors, 1, 95, [request], [result], count=4)
        self.assertEqual((proof["fourth"]["first_absent"], proof["net_defeats"]), (94, 3))
        actors[88][25]["hp"] = 37
        with self.assertRaises(ValueError):
            CHECK.standing_counter(room, rosters, actors, 1, 95, [request], [result], count=4)

        actors[88][25]["hp"] = 38
        for t in range(96, 116):
            actors[t] = {23: dict(actors[95][23], hp=[283, 271, 259][min(2, t - 96)])}
            room[t] = dict(room[95], defeats=3 if t < 109 else 4)
            rosters[t] = dict(rosters[95])
        for t in range(1, 111):
            hp = [74, 62, 50, 38, 26, 14, 2, 0][min(7, max(0, t - 99))]
            actors[t][26] = dict(handle=26, stamp=3, room_epoch=4, kind=514, dependency=512, hp=hp)
            rosters[t]["count"] += 1

        def five(hp):
            return CHECK.standing_counter(room, rosters, actors, 1, 115, [request], [result], count=5, player_hp=hp)

        recovery = [[1, 1], [114, 21]]
        verified = five(recovery)
        self.assertEqual((verified["net_defeats"], verified["fifth"]["first_absent"]), (4, 111))
        for bad in (None, [[1, 1]], [[1, 1], [110, 21]], [[1, 1], [114, 20]]):
            with self.assertRaises(ValueError):
                five(bad)
        for row, field in ((actors[97][23], "hp"), (actors[105][26], "hp"), (room[109], "defeats")):
            row[field] += 1
            with self.assertRaises(ValueError):
                five(recovery)
            row[field] -= 1

        # A registered child offsets the room count once. Its delayed
        # death credit precedes removal and the pickup has its own clock.
        for t in range(116, 535):
            age = t - 450
            hp = (194 if t <= 120 else 189 if t < 435 else 27 if t < 442 else
                  23 if t < 444 else 19 if t < 446 else 7 if t < 450 else 0)
            state = [0, 21, 1] if t == 120 else [0, 105, 0] if t == 449 else [1, 1, 1]
            if age >= 0:
                state = [2, 2, 1 if age < 32 else 2 if age == 32 else 3 if age < 76 else 4]
            actors[t] = {23: dict(actors[115][23], hp=hp, state=state)} if t < 528 else {}
            room[t] = dict(room[115], defeats=4 if t < 526 else 5)
            heat = dict(mode=int(120 <= t < 420), current_bits=100 if t < 420 else 0, max_bits=100)
            rosters[t] = dict(room_epoch=4, status=0, count=len(actors[t]),
                              resources=dict(heat=heat, save=dict(money=3100 if t < 532 else 5100)))

        def six():
            return CHECK.standing_counter(room, rosters, actors, 1, 534, [request], [result],
                                          count=6, player_hp=recovery + [[440, 3]])

        verified = six()
        self.assertEqual(verified["activation"], dict(start=120, end=420, zero=450, pickup=532))
        self.assertEqual((verified["sixth"]["first_absent"], verified["net_defeats"]), (528, 5))
        for obj, key, bad in ((actors[120][23], "state", [0, 21, 0]), (actors[121][23], "hp", 188),
                              (rosters[130]["resources"]["heat"], "mode", 0),
                              (rosters[420]["resources"]["heat"], "current_bits", 1),
                              (actors[449][23], "state", [0, 105, 1]), (actors[482][23], "state", [2, 2, 1]),
                              (actors[516][23], "hp", 7), (room[526], "defeats", 4), (room[528], "defeats", 4),
                              (rosters[528], "count", 1), (rosters[526]["resources"]["save"], "money", 5100)):
            old, obj[key] = obj[key], bad
            with self.assertRaises(ValueError):
                six()
            obj[key] = old
        actors[534] = actors[527]
        rosters[534]["count"] = 1
        with self.assertRaises(ValueError):
            six()
        actors[534] = {}
        rosters[534]["count"] = 0

        # The transformed child retired before the final opponent. Its
        # registration still debits one credit through the last pickup.
        health = [322, 310, 307, 301, 297, 293, 287, 275, 263, 251, 239, 227, 215, 203, 191,
                  179, 167, 143, 131, 119, 107, 83, 71, 59, 47, 35, 23, 11, 0]
        for t in range(535, 570):
            actors[t] = {}
            room[t] = dict(room[534], defeats=5 if t < 564 else 6)
            rosters[t] = dict(room_epoch=4, status=0, count=0,
                              resources=dict(save=dict(money=5100 if t < 566 else 5400)))
        for t in range(1, 568):
            actors[t][41] = dict(handle=41, stamp=4, kind=0x202, dependency=0x227, room_epoch=4,
                                 hp=health[max(0, min(t - 534, len(health) - 1))])
            rosters[t]["count"] += 1

        def seven():
            return CHECK.standing_counter(room, rosters, actors, 1, 569, [request], [result],
                                          count=7, player_hp=recovery + [[440, 3]])

        proof = seven()
        self.assertEqual((proof["seventh"]["first_absent"], proof["net_defeats"]), (568, 6))
        for obj, key, bad in ((actors[560][41], "hp", 22), (actors[563][41], "dependency", 0x200),
                              (rosters[566]["resources"]["save"], "money", 5500), (room[565], "defeats", 5)):
            old, obj[key] = obj[key], bad
            with self.assertRaises(ValueError):
                seven()
            obj[key] = old

    def test_stun_requires_every_loop_sample_and_both_kick_pairs(self):
        steps = [(0, 322), (1, 310), (2, 307), (3, 301), (4, 297), (5, 293), (6, 287),
                 (20, 275), (23, 263), (72, 251), (75, 239)]
        rows = {}
        for i in range(227):
            health = [hp for start, hp in steps if start <= i][-1]
            state = [0, 112, 1] if i == 10 else [1, 1, 1]
            if i >= 89:
                state = [1, 15, 0 if i == 89 else 1 if i < 225 else 8 if i == 225 else 9]
            rows[i] = {4: dict(stamp=4, handle=4, kind=0x202, dependency=0x227, state=state, hp=health)}
        proof = CHECK.exchanged_stun(rows, 0, 226)
        self.assertEqual((proof["counter"], proof["stun"], proof["recovery"]), (10, 89, 226))
        for t, delta in [(10, dict(state=[0, 105, 1])), (20, dict(hp=287)), (75, dict(hp=238)),
                         (90, dict(state=[1, 15, 0])), (128, dict(state=[0, 15, 1])),
                         (225, dict(state=[1, 15, 1])), (226, dict(state=[1, 15, 8]))]:
            with self.subTest(t=t), self.assertRaises(ValueError):
                CHECK.exchanged_stun({**rows, t: {4: dict(rows[t][4], **delta)}}, 0, 226)
        for bad in ({t: v for t, v in rows.items() if t != 93}, {**rows, 105: {5: rows[105][4]}},
                    {**rows, 227: rows[0]}, {**rows, 227: rows[125]},
                    {**rows, 80: {4: dict(rows[80][4], state=[1, 1])}}):
            with self.assertRaises(ValueError):
                CHECK.exchanged_stun(bad, 0, max(bad))
        with self.assertRaises(ValueError):
            CHECK.exchanged_stun(rows, 0, 225)
        with self.assertRaises(ValueError):
            CHECK.exchanged_stun(rows, 226, 0)

    def test_exchanged_opponent_counters_then_deflects(self):
        steps = [(322, 6, 1), (310, 1, 1), (307, 0, 1), (307, 22, 3), (307, 105, 1),
                 (301, 1, 1), (297, 0, 1), (293, 0, 1), (287, 0, 1), (284, 0, 1),
                 (284, 22, 3), (284, 105, 1), (284, 105, 1), (284, 111, 1), (284, 71, 0), (284, 71, 1)]
        rows = {t: {1: dict(stamp=4, kind=0x202, dependency=0x227, handle=1, hp=h, state=[0, s, f])}
                for t, (h, s, f) in enumerate(steps)}
        result = CHECK.exchanged_guard(rows, 0, 15)
        self.assertEqual((result["counters"], result["deflect"], result["sweep"]), ([4, 11], 13, 14))
        for t, delta in [(1, dict(hp=311)), (3, dict(dependency=0x200)), (5, dict(handle=2)),
                         (6, dict(kind=0x204)), (10, dict(state=[0, 22, 4])), (12, dict(hp=283)),
                         (13, dict(state=[0, 105, 1])), (14, dict(state=[0, 71, 1]))]:
            with self.subTest(t=t), self.assertRaises(ValueError):
                CHECK.exchanged_guard({**rows, t: {1: dict(rows[t][1], **delta)}}, 0, 15)
        with self.assertRaises(ValueError):
            CHECK.exchanged_guard(rows, 0, 14)
        with self.assertRaises(ValueError):
            CHECK.exchanged_guard({**rows, 5: {1: rows[5][1], 2: dict(rows[5][1], handle=2)}}, 0, 15)

    def test_street_guard_requires_recoil_then_every_evade_sample(self):
        hits = list(enumerate((251, 245, 239, 236, 232, 224, 218, 210, 206, 194), 3))
        rows = {t: {7: dict(state=[1, 1, 1], hp=194, cooldown_bits=0)} for t in range(12, 26)}
        rows[14][7]["state"] = [0, 105, 0]
        for t, (phase, bits) in enumerate(zip((1, 1, 1, 2, 3, 3, 4, 5, 5, 5, 5),
                (0x41200000, 0x41100000, 0x41000000, 0x40e00000, 0x40c00000, 0x40a00000,
                 0x40800000, 0x40400000, 0x40000000, 0x3f800000, 0)), 15):
            rows[t][7].update(state=[0, 18, phase], cooldown_bits=bits)
        check = CHECK.guard_after_recoil
        self.assertEqual(check(rows, 7, hits, 2, 25), dict(guard=14, evade=15, ready=25))
        for t, field, wrong in ((13, "state", [0, 0, 0]), (14, "state", [0, 105, 1]),
                                (15, "state", [0, 18, 2]), (19, "hp", 182), (22, "cooldown_bits", 0)):
            old = rows[t][7][field]
            rows[t][7][field] = wrong
            with self.assertRaises(ValueError):
                check(rows, 7, hits, 2, 25)
            rows[t][7][field] = old
        for path, recovery, stop in ((hits[:-1], 2, 25), (hits, 3, 25), (hits, 2, 24)):
            with self.assertRaises(ValueError):
                check(rows, 7, path, recovery, stop)

    def test_held_polls_do_not_substitute_for_an_unread_action(self):
        with tempfile.TemporaryDirectory() as directory:
            folder = Path(directory)
            header = "tick,move,buttons,left_x,left_y,right_x,right_y,connected,left_trigger,right_trigger,room\n"
            body = "".join(f"{a['tick']},7,{a['pad'][0]},0,0,0,0,1,0,0,2\n" for a in self.actions)
            (folder / "pad-tape.csv").write_text(header + body, encoding="ascii")
            samples = self.actions + [dict(self.actions[-1], tick=9, offset=3)]
            inputs = dict(planned=3, consumed=3, first=samples[0], last=samples[-1])
            self.assertEqual(CHECK.check_pads(folder, inputs, samples, True), 3)
            with self.assertRaises(ValueError):
                CHECK.check_pads(folder, inputs, [samples[0], *samples[2:]], True)
            with self.assertRaises(ValueError):
                CHECK.check_pads(folder, dict(inputs, consumed=2, last=samples[1]), samples[:2], True)


class ArenaEntryEvidence(unittest.TestCase):
    def setUp(self):
        self.rows = [dict(room=0x102, tick=i+101, move=7+bool(i), offset=max(0, i-1),
                          pad=[b, 0, 0, 0, 0, 1, 0, 0])
                     for i, b in enumerate((8192, 0, 2, 0, 4096, 0))]
        self.roster = dict(status=0, room_epoch=7, count=8)
        self.actors = [dict(handle=i+10, stamp=i, dependency=dep, kind=0x204, room_epoch=7, hp=1)
                       for i, dep in enumerate((0x214, 0x215, 0x200, 0x200, 0x20a, 0x20a, 0x203, 0x203))]

    def check(self):
        return CHECK.check_arena_entry(self.rows, dict(panels_complete=100), 106, 120, 6,
                                       self.roster, self.actors)

    def test_transformed_transfer_preserves_last_live_street_hp(self):
        history = [[1, 1], [10, 21], [12, 3]]
        CHECK.check_arrival_hp(history, 1, 3, True)
        CHECK.check_arrival_hp(None, 1, 1, False)
        for args in ((history, 1, 1, True), ([], 1, 1, True), ([[2, 0]], 1, 0, True),
                     (history, 1, 3, False)):
            with self.assertRaises(ValueError):
                CHECK.check_arrival_hp(*args)

    def test_exit_requires_controller_progress_and_original_factory_rows(self):
        self.assertEqual(self.check(), dict(circle=101, down=103, cross=105, arrival=120, menu_polls=5, actors=8))
        for row, key, bad in ((self.rows[0], "move", 8), (self.rows[2], "pad", self.rows[1]["pad"]),
                              (self.rows[3], "offset", 1), (self.rows[3], "tick", 105),
                              (self.rows[4], "room", 0x103), (self.roster, "room_epoch", 6),
                              (self.actors[2], "stamp", 3), (self.actors[7], "handle", 10),
                              (self.actors[4], "dependency", 0x200), (self.actors[1], "hp", 0)):
            with self.subTest(key=key, value=bad):
                good, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    self.check()
                row[key] = good


    def test_two_roulette_results_and_distinct_removals_before_second_wave(self):
        keys = [(200, 512), (201, 4096), (205, 512), (206, 4096)]
        samples = [dict(room=0x103, tick=t, pad=[b, 0, 0, 0, 0, 1, 0, 0]) for t, b in keys]
        prompts = [dict(tick=t, mode=3, phase=0, count=2, highlight=1, choices=[1, 14],
                        confirmed=14, command=14, disabled=[0, 0]) for t in (201, 206)]
        rosters, actors = {}, {}
        for t in range(200, 210):
            actors[t] = {a["stamp"]: dict(a, state=[0, 0x15]) for a in self.actors}
            for stamp, zero in ((2, 202), (3, 207)):
                if t >= zero + 2:
                    del actors[t][stamp]
                elif t >= zero:
                    actors[t][stamp]["hp"] = 0
            rosters[t] = dict(self.roster, count=len(actors[t]))

        def check():
            return CHECK.check_arena_wave(samples, prompts, rosters, actors, 7, 209)

        self.assertEqual(check()["defeats"][3]["removed"], 209)
        for row, key, bad in ((prompts[0], "disabled", [0, 1]), (prompts[1], "confirmed", 7),
                              (samples[2], "pad", samples[3]["pad"]), (rosters[203], "count", 7),
                              (actors[201][2], "hp", 0), (actors[207][3], "handle", 99),
                              (actors[208][3], "hp", 1), (actors[209][7], "state", [0, 1])):
            with self.subTest(key=key, value=bad):
                good, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = good


    def test_standing_wave_needs_ordered_kicks_and_final_disposal(self):
        keys = [(200, 512), (201, 4096), (205, 512), (206, 4096)]
        keys.extend((i, 32768) for i in (209, 212, 215, 218))
        samples = [dict(room=0x103, tick=t, pad=[b, 0, 0, 0, 0, 1, 0, 0]) for t, b in keys]
        samples.insert(6, dict(room=0x103, tick=214, pad=[0, 0, 0, 0, 0, 1, 0, 255]))
        prompts = [dict(tick=t, mode=3, phase=0, count=1, highlight=0, choices=[14],
                        confirmed=14, command=14, disabled=[0]) for t in (201, 206)]
        rosters, actors = {}, {}
        for t in range(200, 222):
            actors[t] = {a["stamp"]: dict(a, state=[0, 117, 1]) for a in self.actors}
            for stamp, zero in zip((2, 6, 3, 7, 5, 4), (202, 207, 210, 213, 216, 219)):
                if t >= zero + 2:
                    del actors[t][stamp]
                elif t >= zero:
                    actors[t][stamp].update(hp=0, state=[2, 2, 4])
            rosters[t] = dict(self.roster, count=len(actors[t]))

        def check():
            return CHECK.check_arena_wave(samples, prompts, rosters, actors, 7, 221, standing=6)

        self.assertEqual(list(check()["defeats"]), [2, 6, 3, 7, 5, 4])
        for row, key, bad in ((actors[220][4], "state", [2, 1, 1]), (actors[209][7], "hp", 0),
                              (samples[4], "tick", 211), (samples[6]["pad"], 7, 0),
                              (actors[214][5], "hp", 0), (rosters[218], "count", 8)):
            with self.subTest(key=key, value=bad):
                good, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = good

    def test_reinforcement_hits_require_live_pair_and_simultaneous_contact(self):
        hp = [33, 28, 23, 19, 15, 15, 15, 15, 15, 15, 2, 2, 2]
        damage = [322] * 5 + [310, 298, 286, 274, 262, 250, 238, 226]
        players = {t: [h] for t, h in enumerate(hp)}
        cast = {t: {i: dict(room_epoch=7, handle=30+i, kind=0x204, dependency=0x227,
                            hp=615 if i < 2 else damage[min(t, 6)] if i == 8 else damage[t])
                    for i in (0, 1, 8, 9)} for t in players}

        def check():
            return CHECK.check_reinforcement_hits(cast, players, 7, 0, 12)

        self.assertEqual(check()["opponents"][9][-1], (12, 226))
        for row, key, value in ((cast[5][8], "hp", 322), (cast[3][0], "hp", 614),
                                (cast[9][9], "handle", 31), (players[12], 0, 0)):
            previous, row[key] = row[key], value
            with self.assertRaises(ValueError):
                check()
            row[key] = previous

    def test_seventh_removal_requires_a_dead_actor_then_disposal_and_live_followup(self):
        left = [322] * 5 + [310, 298, 274, 262, 250, 238] + [214] * 23 + [202, 190]
        right = [322] * 5 + list(range(310, 129, -12)) + list(range(106, 9, -12)) + [0] * 3
        self.assertEqual(right[-4], 10)
        players = {t: [[33, 28, 23, 19, 15][min(t, 4)] if t <= 30 else 1] for t in range(len(left))}
        cast = {t: {i: dict(room_epoch=7, handle=30+i, kind=0x204, dependency=0x227,
                            hp=615 if i < 2 else left[t] if i == 8 else right[t],
                            state=[2, 2, 4] if i == 9 and t == len(right)-1 else [0, 6, 1])
                    for i in (0, 1, 8, 9) if i != 9 or t < len(right)} for t in players}

        def check():
            return CHECK.check_reinforcement_hits(cast, players, 7, 0, len(left)-1, seventh=True)

        self.assertEqual(check()["defeat"], dict(stamp=9, handle=39, zero=30, removed=33))
        for row, key, value in ((cast[5][9], "hp", 322), (cast[30][9], "hp", 1),
                                (cast[32][9], "state", [2, 2, 3]), (cast[31][9], "handle", 42),
                                (cast[34][8], "hp", 0), (players[31], 0, 0)):
            previous, row[key] = row[key], value
            with self.assertRaises(ValueError):
                check()
            row[key] = previous
        cast[34][9] = cast[32][9]
        with self.assertRaises(ValueError):
            check()

    def test_standing_twins_need_both_credits_and_pickups_across_removal(self):
        survivor = [190, 166, 154, 142, 130, 118, 106, 94, 82, 70, 46, 34, 10, 0, 0, 0, 0]
        players = {t: [hp] for t, hp in enumerate([1] * 16 + [31, 31, 61, 56, 45, 15, 15, 15])}
        cast = {t: {i: dict(room_epoch=7, handle=30+i, kind=0x204, dependency=0x214+i,
                            hp=survivor[t] if i == 8 else 615 if t < 22 else 591 if t == 23 and not i else 603,
                            state=[2, 2, 4] if i == 8 and t == 16 else [0, 6, 1])
                    for i in (0, 1, 8) if i != 8 or t < len(survivor)} for t in players}
        events = [dict(event="dead_poll", dead=True, frame_clock=14, room_epoch=7, stamp=i,
                       dead_stamps_mask=mask) for i, mask in ((8, 0x1fc), (9, 0x3fc))]
        events.append(dict(event="boss_ready", wave=3, frame_clock=15, room_epoch=7,
                           dead_stamps_mask=0x3fc, observed_wave_calls_mask=31))
        pickups = [dict(kind=0x3c8, tick=t, before=hp, after=hp+30, maximum=100) for t, hp in ((16, 1), (18, 31))]

        def check():
            return CHECK.check_standing_twins(cast, players, 7, events, pickups, 0, 23)

        self.assertEqual(check()["removed"], 17)
        for row, key, value in ((cast[13][8], "hp", 5), (cast[16][8], "state", [2, 2, 3]),
                                (events[0], "dead", False), (events[1], "frame_clock", 15),
                                (events[2], "wave", 4), (pickups[0], "tick", 17), (players[19], 0, 0),
                                (cast[22][0], "hp", 615), (cast[23][1], "handle", 32)):
            previous, row[key] = row[key], value
            with self.assertRaises(ValueError):
                check()
            row[key] = previous

    def test_twin_heat_requires_synchronous_pulse_and_meter(self):
        players = list(zip((1, 2, 3, 4, 5, 6, 10, 15, 17), (1, 31, 61, 56, 45, 15, 4, 24, 9)))
        contacts = {
            0: list(zip((0, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 21, 95, 140, 276, 322, 442),
                        (615, 603, 591, 567, 543, 519, 507, 495, 483, 471, 459, 454, 436, 418, 400, 395, 383))),
            1: list(zip((0, 7, 9, 10, 11, 12, 13, 14, 15, 21, 95, 276, 442, 445),
                        (615, 603, 602, 590, 578, 566, 542, 530, 518, 513, 477, 459, 447, 435))),
        }
        controls = [dict(room=0x103, tick=18, pad=[0] * 7 + [255])]
        rosters = {t: {"resources": {"heat": dict(mode=int(20 <= t < 320), current_bits=min(300, 320-t),
                                                   max_bits=300)}} for t in range(19, 321)}

        def check():
            return CHECK.check_twin_heat(players, contacts, rosters, controls)

        self.assertEqual(check(), dict(start=20, end=320, pulse=21, exhaustion=322))
        branch = {0: contacts[0][:-1] + [(434, 371)], 1: contacts[1][:-2] + [(447, 458)]}
        self.assertEqual(CHECK.check_twin_heat(players, branch, rosters, controls, continued=True), check())
        with self.assertRaises(ValueError):
            CHECK.check_twin_heat(players, branch, rosters, controls)
        with self.assertRaises(ValueError):
            CHECK.check_twin_heat(players, {0: branch[0][:-2], 1: branch[1]}, rosters, controls,
                                  continued=True)
        for row, key, value in ((contacts[1], -5, (22, 513)), (contacts[0], -5, (95, 437)),
                                (contacts[0], -2, (321, 395)), (controls[0]["pad"], 7, 0),
                                (rosters[233]["resources"]["heat"], "mode", 0),
                                (rosters[320]["resources"]["heat"], "current_bits", 1)):
            previous, row[key] = row[key], value
            with self.assertRaises(ValueError):
                check()
            row[key] = previous

    def test_first_boss_needs_a_released_meter_retained_body_and_live_peer(self):
        health = list(enumerate((1, 31, 61, 56, 45, 15, 4, 24, 9)))
        health += [(430, 59), (441, 45), (442, 22), (465, 1)]
        changes = {0: [(11, 35), (15, 23), (407, 11), (410, 0)],
                   1: [(12, 218), (320, 200), (402, 195), (420, 171),
                       (423, 159), (445, 147), (451, 135), (454, 123)]}
        controls = [dict(room=0x103, tick=99, pad=[0]*7 + [255])]
        rosters = {t: {"resources": {"heat": dict(mode=int(100 <= t < 400),
                                                   current_bits=min(300, 400-t), max_bits=300)}}
                   for t in range(99, 401)}
        states = [[1, 7, 1], [2, 1, 0], [2, 1, 1], [2, 2, 0], [2, 2, 6]]
        occupants = {t: {0: {"state": states[min(4, (t-410)//3)]}} for t in range(410, 470)}

        def check():
            return CHECK.check_retained_twin(occupants, health, changes, rosters, controls, 10, 469)

        self.assertEqual(check(), dict(stamp=0, zero=410, retained=422, recovery=430,
                                       second_activation=100, second_exhaustion=402))
        for row, key, value in ((occupants[469][0], "state", [2, 2, 4]), (changes[0], -1, (410, 1)),
                                (changes[1], -1, (454, 0)), (health, 9, (420, 59)), (health, 9, (430, 58)),
                                (controls[0]["pad"], 7, 0), (rosters[399]["resources"]["heat"], "mode", 0)):
            previous, row[key] = row[key], value
            with self.assertRaises(ValueError):
                check()
            row[key] = previous

    def test_standing_pickup_needs_a_single_matching_live_hp_step(self):
        item = dict(kind=0x3c8, before=3, after=33, maximum=100, tick=12)
        players = {11: [3], 12: [33], 13: [33]}
        wave = dict(balcony=dict(ready=10), defeats={4: dict(removed=14)})
        self.assertEqual(CHECK.check_standing_recovery(players, [item], wave)["tick"], 12)
        for events in ([], [item, item], [dict(item, kind=0x3c9)], [dict(item, tick=13)]):
            with self.assertRaises(ValueError):
                CHECK.check_standing_recovery(players, events, wave)

    def test_double_knockouts_share_the_same_hit_and_require_both_exits(self):
        samples = [dict(room=0x103, tick=t, pad=[b, 0, 0, 0, 0, 1, 0, 0])
                   for t, b in ((200, 512), (201, 4096), (205, 512), (206, 4096))]
        prompts = [dict(tick=t, mode=3, phase=0, count=1, highlight=0, choices=[14],
                        confirmed=14, command=14, disabled=[0]) for t in (201, 206)]
        rosters, actors = {}, {}
        for tick in range(200, 211):
            rows = {a["stamp"]: dict(a, state=[0, 6]) for a in self.actors}
            for stamp, zero in ((2, 202), (3, 202), (6, 207), (7, 207)):
                if tick >= zero + 1 + stamp % 2:
                    del rows[stamp]
                elif tick >= zero:
                    rows[stamp]["hp"] = 0
            actors[tick] = rows
            rosters[tick] = dict(self.roster, count=len(rows))

        def check():
            return CHECK.check_arena_wave(samples, prompts, rosters, actors, 7, 210, paired=True)

        self.assertEqual(check()["defeats"][6]["removed"], 208)
        for row, key, bad in ((actors[202][3], "hp", 1), (actors[207][7], "hp", 1),
                              (actors[204][6], "hp", 0), (actors[210][5], "state", [0, 0]),
                              (samples[2], "tick", 203), (actors[203][3], "hp", 1)):
            with self.subTest(key=key, value=bad):
                good, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = good

    def test_third_pair_distinguishes_zero_hp_from_removal(self):
        controls = [dict(room=0x103, tick=2, pad=[32768, 0, 0, 0, 0, 1, 0, 0]),
                    dict(room=0x103, tick=3, pad=[0, 0, 0, 0, 0, 1, 0, 255])]
        a = [148, 128, 116, 104, 99, 75, 51, 39, 27]
        b = [148, 124, 100, 76, 52, 28, 23, 11, 0]
        rosters, actors, players = {}, {}, {}
        for tick in range(1, 120):
            rows = {i: dict(self.actors[i], state=[0, 6]) for i in (0, 1, 4, 5)}
            rows[4]["hp"] = a[min(tick - 1, 8)] if tick < 117 else [15, 3, 0][tick - 117]
            if tick == 119:
                rows[4]["state"] = [2, 2]
            if tick < 15:
                rows[5]["hp"] = b[min(tick - 1, 8)]
            else:
                del rows[5]
            actors[tick] = rows
            rosters[tick] = dict(self.roster, count=len(rows))
            players[tick] = [21, tick, 0x11baf8, 1, 8, 1] if 11 <= tick < 113 else [1, tick, 0, 0, 0, 0]

        def check():
            return CHECK.check_third_pair(controls, rosters, actors, players, 7, 1, 119)

        self.assertEqual(check()["defeats"][5]["removed"], 15)
        self.assertEqual(check()["defeats"][4], dict(zero=119, handle=14))
        for row, key, bad in ((players[12], 0, 0), (players[12], 2, 0), (players[112], 0, 1),
                              (rosters[70], "room_epoch", 8), (actors[9][5], "hp", 1),
                              (actors[118][4], "handle", 99), (actors[119][4], "state", [0, 6]),
                              (actors[119][4], "hp", 1), (controls[0]["pad"], 0, 512),
                              (controls[1]["pad"], 7, 0)):
            with self.subTest(key=key, value=bad):
                good, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = good

    def test_balcony_requires_both_landings_and_room_results(self):
        defeats = {i: dict(zero=10, handle=i + 10, removed=22 if i == 4 else 12) for i in range(2, 8)}
        events = [dict(event="wave_begin", room_epoch=7, wave=i) for i in range(3)]
        events += [dict(event="dead_poll", room_epoch=7, dead=True, stamp=i,
                        six_registered=6 if i == 5 else None, frame_clock=13 if i in (4, 5) else 11)
                   for i in (2, 3, 6, 7, 4, 5)]
        events.append(dict(event="reinforcements_ready", wave=4, room_epoch=7, frame_clock=21,
                           observed_wave_calls_mask=23, dead_stamps_mask=0xfc))
        actors = {tick: {i: self.actors[i] for i in (0, 1)} for tick in range(13, 24)}
        for stamp in (8, 9):
            for tick in range(6 + stamp, 24):
                phase = tick - 6 - stamp
                actors[tick][stamp] = dict(handle=stamp + 10, room_epoch=7, stamp=stamp,
                                          kind=0x204, dependency=0x227, hp=322,
                                          state=[0, 0x76, phase] if phase < 4 else [0, 6, 1])

        def check():
            return CHECK.check_reinforcements(events, actors, 7, 23, defeats)

        self.assertEqual(check()["arrivals"], {8: 14, 9: 15})
        for row, key, bad in ((actors[15][9], "handle", 18), (actors[18][9], "state", [0, 6, 1]),
                              (actors[19][8], "room_epoch", 8), (actors[23][9], "hp", 0),
                              (events[-1], "dead_stamps_mask", 0), (events[-2], "dead", False),
                              (defeats[4], "removed", 13), (events[-1], "frame_clock", 14)):
            with self.subTest(key=key, value=bad):
                good, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = good


class ExtraPairEvidence(unittest.TestCase):
    def setUp(self):
        self.rosters, self.actors, self.players = {}, {}, {}
        hp = {8: [322, 298, 286, 262, 250, 238, 226, 214, 202, 190, 178, 166, 154, 142, 130,
                  118, 106, 82, 58, 46, 34, 22, 10, 0],
              9: [322, 298, 286, 262, 250, 226, 202, 190, 178, 154, 130, 118, 106, 94, 70,
                  58, 46, 34, 22, 10, 0]}
        for t in range(1, 140):
            cast = self.actors[t] = {}
            for s in (0, 1, 8, 9):
                if (s == 8 and t >= 33) or (s == 9 and t >= 138):
                    continue
                index = t - (1 if s == 8 else 110)
                value = 618 if s < 2 else hp[s][min(max(index, 0), len(hp[s])-1)]
                cast[s] = dict(handle=s+100, stamp=s, room_epoch=2, kind=0x204, state=[0, 6, 1],
                               dependency=0x214+s if s < 2 else 0x227, hp=value)
            self.players[t] = [51 if 25 <= t < 109 else 1, t, 0x11c348, 1, 10]
            resources = dict(save=dict(money=2700 if t >= 136 else 2200),
                             last_award_kind={25: 0x3d1, 136: 0x3c3}.get(t, 0xffff))
            self.rosters[t] = dict(status=0, room_epoch=2, count=len(cast), resources=resources)
        self.events = [dict(event="dead_poll", room_epoch=2, frame_clock=t, stamp=s, dead=True)
                       for t, s in [(24, 8), (132, 9)]]
        self.events.append(dict(event="boss_ready", frame_clock=134, wave=3, room_epoch=2,
                                observed_wave_calls_mask=31, dead_stamps_mask=0x3fc))

    def verify(self):
        return CHECK.check_extra_pair(self.rosters, self.actors, self.players, self.events, 2, 1, 139, 2200)

    def test_distinct_confirmation_and_removal(self):
        result = self.verify()
        self.assertEqual(result["boss_ready"], 134)
        self.assertEqual(result["defeats"][9]["removed"], 138)
        self.assertEqual(result["money"], 2700)

    def test_pressure_route_requires_late_pickup_and_exact_damage(self):
        import copy
        removed = 138
        stop = removed + 1444
        late = [94, 82, 70, 58, 46, 34, 22, 0]
        for t in range(122, removed):
            self.actors[t][9]["hp"] = late[min(t - 122, len(late) - 1)]
        for t in range(136, 140):
            self.rosters[t]["resources"].update(save=dict(money=2200), last_award_kind=0xffff)
        damage = [
            {70: 594, 73: 582, 174: 558, 177: 546, 282: 522, 285: 510, 432: 505,
             507: 487, 1080: 475, 1128: 463, 1211: 451, 1313: 427, 1369: 415},
            {122: 594, 125: 582, 174: 570, 230: 558, 282: 534, 285: 522, 334: 510,
             337: 498, 432: 493, 1262: 481, 1313: 469},
        ]
        hp = 51
        for t in range(109, stop + 1):
            offset = t - removed
            hp = {567: 30, 625: 16, 717: 1}.get(offset, hp)
            self.players[t] = [hp, t, 0x11add8, 1, 3]
            if t <= 139:
                continue
            self.rosters[t] = copy.deepcopy(self.rosters[t - 1])
            if offset >= 37:
                self.rosters[t]["resources"].update(save=dict(money=2700),
                                                     last_award_kind=0x3c3 if offset == 37 else 0xffff)
            self.actors[t] = copy.deepcopy(self.actors[t - 1])
            for stamp, hits in enumerate(damage):
                if offset in hits:
                    self.actors[t][stamp]["hp"] = hits[offset]

        def verify(end=stop, **options):
            return CHECK.check_extra_pair(self.rosters, self.actors, self.players, self.events,
                                          2, 1, end, 2200, pressure=True, **options)
        self.assertEqual(verify()["pressure"][1][-1], (removed + 1313, 469))
        with self.assertRaises(ValueError):
            verify(stop - 1)
        with self.assertRaises(ValueError):
            verify(twin_hits=True)
        for row, key, bad in [(self.actors[removed + 70][0], "hp", 618),
                              (self.actors[removed + 1313][1], "hp", 481),
                              (self.players[removed + 717], 2, 0x11c348),
                              (self.players[removed + 625], 0, 30),
                              (self.rosters[removed + 37]["resources"], "last_award_kind", 0xffff)]:
            with self.subTest(key=key):
                old, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    verify()
                row[key] = old

    def test_arena_clear_needs_distinct_credits_then_jump(self):
        history = {0: [(1, 618), (31, 12), (50, 0)], 1: [(1, 618), (45, 25), (80, 0)]}
        cast = {s: dict(state=[2, 2, 6], hp=0) for s in history}
        drops = [(12, 0x3d1), (25, 0x3c3), (60, 0x3d1), (90, 0x3d7)]
        polls = [dict(stamp=0, frame_clock=54, known_stamps_mask=0x3fd, dead_stamps_mask=0x3fd,
                      six_registered=6, both_bosses_dead=None),
                 dict(stamp=1, frame_clock=86, known_stamps_mask=0x3ff, dead_stamps_mask=0x3ff,
                      six_registered=6, both_bosses_dead=True)]
        jump = dict(polls[1], event="return_jump_enabled", frame_clock=165)

        def verify(events):
            return CHECK.check_boss_clear(history, 20, cast, polls, events, 175, drops)

        self.assertEqual(verify([jump])["return_jump_enabled"], 165)
        for events in ([], [jump, jump], [dict(jump, frame_clock=86)], [dict(jump, dead_stamps_mask=255)]):
            with self.assertRaises(ValueError):
                verify(events)
        for row, key, bad in ((polls[1], "stamp", 0), (polls[0], "frame_clock", 49),
                              (polls[1], "six_registered", 5), (cast[0], "hp", 1),
                              (cast[1], "state", [2, 1, 1]), (history[0], 1, (31, 620))):
            with self.subTest(key=key):
                old, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    verify([jump])
                row[key] = old

    def test_return_keeps_the_wallet_and_requires_physical_continue_and_control(self):
        states, rosters, waits = {}, {}, []
        for tick in range(1, 457):
            room = 259 if tick < 16 else 258 if tick < 451 else 257
            phase = 5 if tick < 16 or 436 <= tick < 451 else 3 if tick < 30 or 451 <= tick < 453 else 4
            player = [1, min(tick, 34) if tick < 451 else tick - 419, 0x10be18, 0] if phase == 4 else [0] * 4
            states[tick] = dict(room=room, state=phase, phase=0, frontier="00000000", player=player)
            if phase == 4:
                rosters[tick] = dict(room=room, status=0, room_epoch=8 + 259 - room, count=9 if room == 258 else 6,
                                     resources=dict(save=dict(money=6400)))
        for room, start in ((259, 1), (258, 436)):
            waits.extend(dict(tick=start + 2 + i, room=room, next_room=room-1, accepted=1, raw_ready=int(i == 12))
                         for i in range(13))
        buttons = {0: 8192, 4: 8192, 8: 8192, 12: 8192, 371: 2}
        controls = [dict(tick=35+i, offset=i, room=258, move=34, pad=[4096 if i >= 381 else buttons.get(i, 0)])
                    for i in range(401)]
        clear = dict(return_jump_enabled=0, reward=dict(after=6400))

        def check():
            return CHECK.check_arena_return(states, rosters, waits, controls, 1, 456, 8, clear)

        self.assertEqual(check()["active_r101_ticks"], 3)
        for row, key, bad in ((states[435], "state", 5), (states[456]["player"], 1, 36),
                              (controls[381], "pad", [0]), (controls[21], "offset", 22),
                              (rosters[454]["resources"]["save"], "money", 5400),
                              (rosters[31], "room_epoch", 7), (rosters[31], "count", 10), (waits[-1], "accepted", 0),
                              (waits[11], "raw_ready", 1), (clear, "return_jump_enabled", 2)):
            with self.subTest(key=key):
                old, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = old

    def test_street_return_needs_retirement_and_a_same_frame_double_hit(self):
        states, casts, rosters, controls = {}, {}, {}, []
        hp = {0: 74, 5: 74, 9: 322, 12: 74, 13: 74, 15: 74}
        deps = {0: 515, 5: 514, 9: 551, 12: 512, 13: 515, 15: 512}
        for t in range(21):
            states[t] = dict(state=4, phase=0, room=257, scene=t, frontier="00000000", player=[1, t + 3])
            if 1 <= t < 20:
                controls.append(dict(tick=t, move=t + 3, scene=t, room=257, hp=1, offset=0))
            if 2 <= t <= 7:
                hp[13] = [50, 38, 26, 14, 2, 0][t - 2]
            if 5 <= t <= 10:
                hp[12] = [50, 38, 26, 14, 2, 0][t - 5]
            if t in (9, 12):
                del hp[13 if t == 9 else 12]
            if 14 <= t <= 16:
                hp[5] = [62, 50, 38][t - 14]
            if t in (16, 17):
                hp[15] = 50 if t == 16 else 38
            casts[t] = {s: dict(room=257, room_epoch=9, stamp=s, kind=514, dependency=deps[s],
                                hp=v, handle=100+s, state=[1, 7, 1] if v else [2, 2, 4])
                        for s, v in hp.items()}
            rosters[t] = dict(room=257, room_epoch=9, status=0, count=len(hp),
                              resources=dict(save=dict(money=6400)))

        def check():
            return CHECK.check_return_fight(states, rosters, casts, controls, 0, 20, 9, 6400)

        result = check()
        self.assertEqual(result["removed"], {13: 9, 12: 12})
        self.assertEqual(result["double_contact"], 16)
        for row, key, bad in ((casts[4][13], "hp", 25), (casts[8][13], "state", [1, 7, 1]),
                              (casts[9][12], "handle", 101), (casts[9][12], "room_epoch", 8),
                              (casts[15][5], "dependency", 512), (casts[16][15], "hp", 74),
                              (casts[16][5], "hp", 50), (casts[12][9], "hp", 300),
                              (rosters[14], "count", 5), (controls[11], "move", 12),
                              (controls[1], "tick", 3), (states[16], "state", 5),
                              (states[19]["player"], 0, 0), (rosters[18]["resources"]["save"], "money", 5400)):
            with self.subTest(key=key, value=bad):
                prior, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = prior
        del casts[10][12]
        rosters[10]["count"] -= 1
        with self.assertRaises(ValueError):
            check()

    @staticmethod
    def recovery_fixture():
        states, casts, rosters, controls = {}, {}, {}, []
        deps = {0: 515, 5: 514, 9: 551, 12: 512, 13: 515, 15: 512}
        items = [(b"QA_ITEM_RECOVERY", dict(tick=34, room=257, kind=968, before=1, after=31, maximum=100)),
                 (b"QA_ITEM_AWARD", dict(tick=34, room=257, kind=968, money=6400, bank=0, program=210))]
        hp = dict.fromkeys(deps, 74)
        hp[9] = 322
        for t in range(41):
            health = 31 if t >= 34 else 1
            states[t] = dict(state=4, phase=0, room=257, scene=t, frontier="00000000", player=[health, t + 3])
            if 1 <= t < 40:
                controls.append(dict(tick=t, move=t + 3, scene=t, room=257, hp=health, offset=0))
            for stamp, first in ((13, 2), (12, 6), (5, 14), (15, 24)):
                damage = [50, 38, 26, 14, 2, 0]
                if stamp in (5, 15):
                    damage.insert(0, 62)
                if first <= t < first + len(damage):
                    hp[stamp] = damage[t - first]
                if t == first + len(damage) + 1:
                    del hp[stamp]
            if t in (36, 38):
                hp[9] -= 12
            casts[t] = {s: dict(room=257, room_epoch=9, stamp=s, kind=514, dependency=deps[s],
                                hp=v, handle=100+s, state=[1, 7, 1] if v else [2, 2, 4])
                        for s, v in hp.items()}
            rosters[t] = dict(room=257, room_epoch=9, status=0, count=len(hp),
                              resources=dict(save=dict(money=6400)))

        return states, casts, rosters, controls, items

    def test_street_recovery_requires_both_item_records_and_each_hp_sample(self):
        states, casts, rosters, controls, items = self.recovery_fixture()

        def check(events):
            return CHECK.check_return_fight(states, rosters, casts, controls, 0, 40, 9, 6400, items=events)

        result = check(items)
        self.assertEqual(result["removed"], {13: 9, 12: 13, 5: 22, 15: 32})
        self.assertEqual(result["hits"][9], [(0, 322), (36, 310), (38, 298)])
        for events in (None, [], items[:1], items[::-1], items + items[1:]):
            with self.assertRaises(ValueError):
                check(events)
        for row, key, bad in ((items[0][1], "tick", 33), (items[1][1], "kind", 969),
                              (items[0][1], "after", 32), (items[1][1], "money", 6500),
                              (items[1][1], "program", 0), (states[33]["player"], 0, 31),
                              (states[35]["player"], 0, 1), (controls[33], "hp", 1),
                              (casts[31][15], "state", [1, 1, 1]), (casts[34][9], "hp", 310),
                              (casts[36][9], "handle", 7), (casts[38][9], "hp", 286)):
            with self.subTest(key=key, value=bad):
                prior, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check(items)
                row[key] = prior

    def test_street_keycard_requires_the_kill_pickup_and_retirement(self):
        states, casts, rosters, controls, items = self.recovery_fixture()
        items.append((b"QA_ITEM_AWARD", dict(tick=78, room=257, kind=995, money=6400, bank=0, program=211)))
        track = [274, 250, 238, 226, 214, 190, 178, 166, 154, 142, 130, 118, 106, 82, 58, 46, 34, 10, 0]
        cards = {}
        for t in range(83):
            cards[t] = dict(tick=t, continue_count=0, retry_ready=0, key_cards=int(t >= 78))
            if t >= 40:
                health = 31 if t < 43 else 11
                states[t] = dict(state=4, phase=0, room=257, scene=t, frontier="00000000", player=[health, t+3])
                if t < 82:
                    controls.append(dict(tick=t, move=t+3, scene=t, room=257, hp=health, offset=0))
                casts[t] = {0: dict(casts[39][0])}
                if t < 80:
                    hp = track[min((t-40)//2, len(track)-1)]
                    casts[t][9] = dict(casts[39][9], hp=hp, state=[1, 7, 1] if hp else [2, 2, 4])
                rosters[t] = dict(room=257, room_epoch=9, status=0, count=len(casts[t]),
                                  resources=dict(save=dict(money=6400)))
            rosters[t]["resources"]["last_award_kind"] = 968 if t == 34 else 995 if t == 78 else 65535

        def check(inventory):
            return CHECK.check_return_fight(states, rosters, casts, controls, 0, 82, 9, 6400,
                                            items=items, cards=inventory)

        result = check(cards)
        self.assertEqual((result["hurt"], result["keycard"]["tick"], result["removed"][9]), (43, 78, 80))
        for missing in (None, {}, {t: row for t, row in cards.items() if t != 74}):
            with self.assertRaises(ValueError):
                check(missing)
        for row, key, bad in ((items[2][1], "tick", 76), (items[2][1], "program", 210),
                              (items[2][1], "kind", 968), (cards[77], "key_cards", 1),
                              (cards[78], "key_cards", 0), (cards[82], "key_cards", 0),
                              (cards[56], "retry_ready", 1), (cards[40], "continue_count", 1),
                              (casts[74][9], "hp", 11), (casts[79][9], "state", [1, 7, 1]),
                              (states[49]["player"], 0, 31), (controls[43], "hp", 31),
                              (rosters[78]["resources"], "last_award_kind", 65535)):
            with self.subTest(key=key, value=bad):
                old, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check(cards)
                row[key] = old

    def test_standing_exit_requires_one_3d7_pickup_and_matching_balance(self):
        clear = dict(retained=10, return_jump_enabled=14)
        item = dict(tick=12, kind=0x3d7, price=1000, before=5400, after=6400)
        rosters = {t: dict(resources=dict(save=dict(money=5400 if t < 12 else 6400))) for t in range(10, 16)}

        def check(items):
            return CHECK.check_exit_reward(clear, items, rosters, 15)

        self.assertEqual(check([item]), item)
        for invalid in ([], [item, item], [dict(item, tick=10)], [dict(item, kind=0x3d1)],
                        [dict(item, tick=14)], [dict(item, price=200)], [dict(item, after=7400)]):
            with self.assertRaises(ValueError):
                check(invalid)
        rosters[15]["resources"]["save"]["money"] = 5400
        with self.assertRaises(ValueError):
            check([item])

    def test_standing_clear_needs_both_credits_and_the_full_last_fall(self):
        live = [(90, 1)]
        hits = [111, 99, 87, 75, 63, 51, 39, 27, 15, 3, 0]
        history = {0: [(1, 615), (31, 12), (50, 0)],
                   1: [(1, 615), (85, 123), *enumerate(hits, 91)]}
        states = [[1, 7, 1], [2, 1, 0], [2, 1, 1], [2, 2, 0], [2, 2, 6]]
        cast = {t: {1: dict(state=states[min(t - 101, 4)])} for t in range(101, 111)}
        polls = [dict(stamp=0, frame_clock=54, known_stamps_mask=0x3fd, dead_stamps_mask=0x3fd,
                      six_registered=6, both_bosses_dead=None),
                 dict(stamp=1, frame_clock=105, known_stamps_mask=0x3ff, dead_stamps_mask=0x3ff,
                      six_registered=6, both_bosses_dead=True)]
        jump = dict(polls[1], event="return_jump_enabled", frame_clock=109)

        def check():
            return CHECK.check_standing_clear(cast, live, history, polls, [jump], 110)

        self.assertEqual(check(), dict(stamp=1, zero=101, retained=105, return_jump_enabled=109))
        for row, key, bad in ((polls[1], "frame_clock", 106), (polls[1], "dead_stamps_mask", 0x3fd),
                              (jump, "frame_clock", 105), (cast[103][1], "state", [2, 1, 0]),
                              (cast[110][1], "state", [2, 2, 4]), (history[1], -2, (100, 6)),
                              (history[0], 1, (31, 618)), (live, 0, (90, 0))):
            with self.subTest(key=key, value=bad):
                old, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = old

    def test_twin_hits_require_both_damage_histories_after_release(self):
        import copy
        for t in range(140, 149):
            self.rosters[t] = copy.deepcopy(self.rosters[139])
            self.actors[t] = copy.deepcopy(self.actors[139])
            self.players[t] = [1, t, 0x10d3a8, 0, 11]
            if t >= 144:
                self.rosters[t]["resources"]["save"]["money"] = 2900
            if t == 144:
                self.rosters[t]["resources"]["last_award_kind"] = 0x3c4
            self.actors[t][0]["hp"] = (613, 577, 559, 541, 541, 529, 505, 493, 481)[t - 140]
            self.actors[t][1]["hp"] = (613, 595, 577, 559, 535, 523, 523, 523, 523)[t - 140]

        def verify(hits=True):
            return CHECK.check_extra_pair(self.rosters, self.actors, self.players, self.events,
                                          2, 1, 148, 2200, twin_hits=hits)
        self.assertEqual(verify()["twin_hits"][0][-1], (148, 481))
        with self.assertRaises(ValueError):
            verify(False)
        for row, key, bad in [(self.actors[140][1], "hp", 618), (self.actors[142][0], "hp", 541),
                              (self.actors[148][1], "hp", 535), (self.actors[144][0], "handle", 777),
                              (self.rosters[144]["resources"]["save"], "money", 2700),
                              (self.rosters[144]["resources"], "last_award_kind", 0x3c3),
                              (self.players[143], 0, 0)]:
            with self.subTest(key=key, value=bad):
                old, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    verify()
                row[key] = old
        for t in (138, 139):
            self.actors[t][0]["hp"] = self.actors[t][1]["hp"] = 613
        with self.assertRaisesRegex(ValueError, "early twin damage"):
            verify()

    def test_reject_incomplete_wave(self):
        for row, key, bad in [(self.actors[12][8], "handle", 900), (self.actors[8][8], "hp", 190),
                              (self.events[1], "dead", False), (self.events[2], "dead_stamps_mask", 0xfc),
                              (self.rosters[25]["resources"], "last_award_kind", 0xffff),
                              (self.rosters[136]["resources"]["save"], "money", 2200),
                              (self.players[30], 0, 0), (self.rosters[138], "count", 3),
                              (self.actors[139][0], "state", [0, 0x7d, 1])]:
            with self.subTest(key=key, value=bad):
                old, row[key] = row[key], bad
                with self.assertRaises(ValueError):
                    self.verify()
                row[key] = old


class StreetGateEvidence(unittest.TestCase):
    def setUp(self):
        self.room = {t: dict(epoch=7, defeats=6, dead2=True, dead16=True,
                              door_bit29=t >= 20, area15_known=True, area15_inside=t == 20)
                     for t in range(19, 73)}
        self.events = []
        self.actors = {19: {}, 20: {}}
        self.pads = [dict(room=0x102, tick=i + 20, move=3 + (i == 45), offset=i % 45) for i in range(46)]

        def log(event, tick, **fields):
            self.events.append(dict(event=event, frame_clock=tick, room_epoch=7, pc=0, result=0, **fields))

        def panels(n):
            def bits(x):
                return struct.unpack("<I", struct.pack("<f", x))[0]
            return dict(left_x_bits=bits(-n), right_x_bits=bits(n))

        log("trigger", 20, area_id=15, defeated=6, dead2=1, dead16=1, player_state=0x10200, player15f4=0)
        log("split_task_started", 20)
        for s, dep in ((25, 0x202), (26, 0x203), (10, 0x200), (19, 0x20a), (63, 0x2ad)):
            log("stamp_set", 20, stamp=s, actor_present=1)
            self.actors[20][s] = dict(stamp=s, kind=0x2ad if s == 63 else 0x202, dependency=dep)
        log("split_begin", 21)
        log("collision_disabled", 21, changed_triangles=1)
        log("panels_begin", 21, **panels(0))
        for n in range(1, 51):
            log("panels_move", 20 + n, step=n, **panels(n))
            if n == 44:
                log("gate_end", 64)
        log("panels_end", 71, step=50, **panels(50))
        log("retire_mark", 71)
        log("split_end", 71)

    def check(self):
        return CHECK.check_street_gate(self.events, self.room, self.actors, self.pads,
                                       [dict(credited=t) for t in range(10, 16)], 72)

    def test_transformed_gate_split_runs_in_trigger_tick(self):
        credits = [dict(stamp=stamp, credited=i+1, first_absent=i+2)
                   for i, stamp in enumerate([11, 16, 2, 8, 3, 255, 4])]
        def check():
            return CHECK.check_street_gate(self.events, self.room, self.actors, self.pads,
                                           credits, 72, transformed=True)
        with self.assertRaises(ValueError):
            check()
        for event in self.events[7:]:
            if event["event"] != "gate_end":
                event["frame_clock"] -= 1
        self.assertEqual(check()["panels_complete"], 70)
        with self.assertRaises(ValueError):
            self.check()
        credits[-1]["first_absent"] = 20
        with self.assertRaises(ValueError):
            check()

    def test_six_defeats_ending_with_pickup_owner_start_split_immediately(self):
        credits = [dict(stamp=s, credited=i+1, first_absent=i+2)
                   for i, s in enumerate([11, 16, 2, 8, 3, 4])]

        def check():
            return CHECK.check_street_gate(self.events, self.room, self.actors, self.pads,
                                           credits, 72, pickup=True)

        with self.assertRaises(ValueError):
            check()
        for event in self.events[7:]:
            if event["event"] != "gate_end":
                event["frame_clock"] -= 1
        self.assertEqual(check()["panels_complete"], 70)
        for row, key, bad in [(credits[-1], "stamp", 23), (credits[-1], "first_absent", 20),
                              (self.pads[13], "offset", 0), (self.events[8], "changed_triangles", 0)]:
            with self.subTest(key=key):
                good = row[key]
                row[key] = bad
                with self.assertRaises(ValueError):
                    check()
                row[key] = good

    def test_completed_gate_requires_both_tasks_and_every_panel_step(self):
        self.assertEqual(self.check()["panels_complete"], 71)
        for i, key, value in [(0, "defeated", 5), (0, "player_state", 0x10900), (2, "actor_present", 0), (8, "changed_triangles", 0),
                              (13, "step", 2), (29, "left_x_bits", 0), (59, "room_epoch", 8),
                              (61, "right_x_bits", 0), (63, "pc", 42)]:
            with self.subTest(i=i, key=key):
                old = self.events[i][key]
                self.events[i][key] = value
                with self.assertRaises(ValueError):
                    self.check()
                self.events[i][key] = old
        self.events.pop()
        with self.assertRaises(ValueError):
            self.check()

    def test_gate_rejects_unrelated_spawn_and_wrong_move_clock(self):
        for record, key, value in [(self.actors[20][26], "dependency", 0x202),
                                   (self.room[20], "area15_inside", False),
                                   (self.room[55], "door_bit29", False),
                                   (self.pads[40], "move", 4), (self.pads[45], "offset", 45)]:
            with self.subTest(key=key):
                old = record[key]
                record[key] = value
                with self.assertRaises(ValueError):
                    self.check()
                record[key] = old


if __name__ == "__main__":
    unittest.main()
