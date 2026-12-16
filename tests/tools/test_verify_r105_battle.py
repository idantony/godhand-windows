"""Unit tests for the physical menu route. No game data is required."""
import importlib.util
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


if __name__ == "__main__":
    unittest.main()
