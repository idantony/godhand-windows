import runpy
import unittest
from pathlib import Path


SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "find-build-consumers.py"
consumers = runpy.run_path(str(SCRIPT))["consumers"]


class IncludeConsumers(unittest.TestCase):
    def test_nested_fragment_uses_actual_parent(self):
        files = {
            "audio.c": '#include "bank.inc"',
            "bank.inc": '# include "wait.inc"',
            "wait.inc": '#include "move.h"',
            "move.h": '#include "wait.inc"',
            "move.c": '#include "move.h"',
        }
        result = consumers(files, ["wait.inc"])["wait.inc"]
        self.assertEqual(result, {
            "audio.c": ["audio.c", "bank.inc", "wait.inc"],
            "move.c": ["move.c", "move.h", "wait.inc"],
        })

    def test_source_directory_precedes_include_path(self):
        files = {"host/a.cpp": '#include "alias.h"', "host/alias.h": "",
                 "shared/alias.h": "", "game/unit.c": '#include "alias.h"'}
        result = consumers(files, ["shared/alias.h", "host/alias.h"], ["shared"])
        self.assertEqual(list(result["host/alias.h"]), ["host/a.cpp"])
        self.assertEqual(list(result["shared/alias.h"]), ["game/unit.c"])

    def test_relative_overlay_fanout_and_orphan(self):
        files = {"ui/menu.c": '#include "../core/pose.h"', "core/pose.h": "",
                 "ui/extra.h": "", "core/pose.c": '#include "pose.h"'}
        result = consumers(files, files)
        self.assertEqual(set(result["core/pose.h"]), {"core/pose.c", "ui/menu.c"})
        self.assertEqual(result["ui/extra.h"], {})
        self.assertEqual(result["ui/menu.c"], {"ui/menu.c": ["ui/menu.c"]})

    def test_missing_and_outside_rejected(self):
        for name in ("missing.h", "../outside.h", "/tmp/input.c", "D:\\external.c"):
            with self.subTest(name=name), self.assertRaises(ValueError):
                consumers({}, [name])
