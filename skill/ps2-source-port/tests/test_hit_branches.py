import json
from pathlib import Path
import runpy
import unittest

MODULE = runpy.run_path(str(Path(__file__).resolve().parents[1] /
                           "scripts" / "compare-hit-branches.py"))
compare = MODULE["compare"]


def log(hp, first, stop=False, changed=None):
    def record(prefix, **fields):
        return prefix + b" " + json.dumps(fields).encode("ascii")

    for t in range(3):
        life = hp if t < 2 else max(0, hp - 3)
        mode = 0 if t < 2 else 1 if life else 2
        step = first + t
        if stop and t == 2:
            yield record(b"QA_ENEMY_STOP", room=7, stamp=1, runtime_dependency=512,
                         hp=life, state=mode, pc="FOO", death_context=dict(saved_hp=hp, retained_power=3))
        else:
            actor = dict(room=7, room_epoch=3, tick=step, stamp=1, handle=42, kind=522, dependency=512,
                         hp=life, state=[mode, 2, 0], position_bits=[1, 2, 3], yaw_bits=0)
            if changed and t == 1:
                actor.update(changed)
            yield record(b"NATIVE_ENEMY_STATE", **actor)
        yield record(b"QA_NATIVE_STATE", room=7, tick=step, phase=int(stop and t == 2),
                     frontier="FOO" if stop and t == 2 else "00000000", rng=[5, 20],
                     xyz=[4, 5, 6], input=[0] * 8, player=[100, step, 1, 2, 3, 4])


class HitBranchTests(unittest.TestCase):
    def test_matches_different_origins_and_reports_incomplete_update(self):
        result = compare(log(100, 10), log(1, 50, stop=True), 7, 1, 100, 1, 3, 2)
        self.assertEqual(result["normal"]["tick"], 12)
        self.assertEqual(result["normal"]["after"], 97)
        self.assertEqual(result["low"]["tick"], 52)
        self.assertEqual(result["low"]["evidence"], "interrupted update")

    def test_refuses_reused_actors_and_different_histories(self):
        for field in ("handle", "room_epoch", "yaw_bits", "dependency", "hp", "tick"):
            with self.subTest(field=field), self.assertRaises(ValueError):
                compare(log(100, 10), log(1, 10, changed={field: 27}), 7, 1, 100, 1, 3, 2)

    def test_refuses_unrelated_stop_or_wrong_damage(self):
        for key, bad in (("pc", "BAR"), ("runtime_dependency", 888), ("retained_power", 5)):
            def mutate(line):
                if not line.startswith(b"QA_ENEMY_STOP "):
                    return line
                row = json.loads(line.split(b" ", 1)[1])
                target = row["death_context"] if key == "retained_power" else row
                target[key] = bad
                return b"QA_ENEMY_STOP " + json.dumps(row).encode("ascii")
            with self.subTest(field=key), self.assertRaises(ValueError):
                compare(log(100, 10), map(mutate, log(1, 50, stop=True)), 7, 1, 100, 1, 3, 2)
