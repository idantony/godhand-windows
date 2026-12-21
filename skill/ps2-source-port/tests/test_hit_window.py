import json
from pathlib import Path
import runpy
import unittest


window = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" /
                            "check-hit-window.py"))["window"]


def rows(hp, damage):
    for tick in (13, 14, 15):
        after = tick >= 14 and damage
        left = max(0, hp - damage) if after else hp
        yield dict(room=514, stamp=0, room_epoch=7, handle=12, kind=515, dependency=593,
                   tick=tick, hp=left, state=[(1 if left else 2) if after else 0, 0, 1])


def check(data, hp=4, damage=3):
    return window((b"NATIVE_ENEMY_STATE " + json.dumps(row).encode() for row in data),
                  514, 0, 14, hp, damage)


class ContactTests(unittest.TestCase):
    def test_hp_boundary(self):
        for hp in (1, 2, 3, 4, 1583):
            self.assertEqual(check(rows(hp, 3), hp)["after"], max(0, hp - 3))
        self.assertEqual(check(rows(4, 0), damage=0)["after"], 4)

    def test_bad_samples(self):
        for field, value in (("room_epoch", 8), ("handle", 13), ("tick", 13), ("kind", 516),
                             ("stamp", 1), ("dependency", 594), ("state", [2, 0, 0]),
                             ("hp", True), ("hp", 0)):
            with self.subTest(field=field), self.assertRaises(ValueError):
                data = list(rows(4, 3))
                data[1][field] = value
                check(data)

    def test_wrong_edge(self):
        for index in (0, 2):
            data = list(rows(4, 3))
            data[index]["hp"] = 2
            with self.assertRaises(ValueError):
                check(data)
        data = list(rows(4, 0))
        data[1]["state"][0] = 1
        with self.assertRaises(ValueError):
            check(data, damage=0)
