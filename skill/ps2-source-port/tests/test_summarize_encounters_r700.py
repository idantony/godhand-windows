from pathlib import Path
import runpy
import unittest

audit = runpy.run_path(str(Path(__file__).resolve().parents[1] / "scripts" / "summarize-encounters.py"))["audit"]


class TowerControls(unittest.TestCase):
    hp = b"QA_R700_REAL_TOWER_HP1 clock=40 selected=2 handle=30 D98=1 fake=0 position=1,2,3"
    attack = b"QA_R700_REAL_TOWER_SQUARE clock=40 target=2 handle=30 D98=1 state=00000000 xyz=1,2,3"
    button = b"QA_R700_SECOND_TOWER_AREA13_CIRCLE clock=90 handle=12 previous=0 flags=70000000 work=00000000 xyz=1,2,3"

    def test_controls_are_not_evidence_of_completion(self):
        result = audit([self.hp, self.attack, self.button])
        self.assertFalse(result["r700_tower_hp_controls"][0]["fake"])
        self.assertEqual(result["r700_tower_inputs"][0]["handle"], 30)
        self.assertEqual(result["r700_exit_inputs"][0]["flags"], 0x70000000)
        self.assertEqual(result["door_attempts"], 0)
        self.assertEqual(result["consecutive_zero_hp"], 0)
        self.assertEqual(result["room_flag_writes"], [])
        self.assertEqual(result["legacy_route_bypass_requests"], [])

    def test_unmodified_tower_does_not_imply_hp_edit(self):
        result = audit([self.attack.replace(b"D98=1", b"D98=200")])
        self.assertEqual(result["r700_tower_inputs"][0]["hp"], 200)
        self.assertEqual(result["r700_tower_hp_controls"], [])

    def test_invalid_controls_are_rejected(self):
        for line in (self.hp.replace(b"fake=0", b"fake=2"), self.attack.replace(b"handle=30", b"handle=0"),
                     self.button.replace(b"flags=70000000", b"flags=x")):
            with self.subTest(line=line), self.assertRaises(ValueError):
                audit([line])
