"""Synthetic MIPS ELF32 sites only. No game assets or instruction dumps."""
import contextlib
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import runpy
import struct
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch


SCRIPT = Path(__file__).resolve().parents[2] / "tools/audit-switch-table.py"
SPEC = importlib.util.spec_from_file_location("switch_audit", SCRIPT)
audit = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(audit)
Elf = runpy.run_path(str(SCRIPT.with_name("function-context.py")))["Elf"]


def immediate(opcode, rs, rt, value):
    return opcode << 26 | rs << 21 | rt << 16 | (value & 0xffff)


def special(rs, rt, rd, shift, function):
    return rs << 21 | rt << 16 | rd << 11 | shift << 6 | function


def fixture(changes=None):
    # A backward default and a base whose lower half is negative. The last
    # valid slot aliases the default to distinguish a hit from a bounds miss.
    data = bytearray(0x800)
    data[:7] = b"\x7fELF\x01\x01\x01"
    struct.pack_into("<H", data, 18, 8)
    struct.pack_into("<I", data, 28, 52)
    struct.pack_into("<HH", data, 42, 32, 1)
    struct.pack_into("<8I", data, 52, 1, 0, 0xf000, 0xf000, len(data), len(data), 7, 4)
    for offset in (0x200, 0x300):
        words = [immediate(9, 9, 10, -3), immediate(11, 10, 11, 2),
                 immediate(4, 11, 0, (0x100 - offset - 12) // 4),
                 immediate(15, 0, 12, 1), special(0, 10, 13, 2, 0),
                 immediate(9, 12, 12, -0xc00), special(13, 12, 14, 0, 33),
                 immediate(35, 14, 15, 0), special(15, 0, 0, 0, 8), 0]
        if offset == 0x300:
            words.insert(3, special(0, 0, 17, 0, 45))
            words.insert(0, special(8, 0, 16, 0, 45))
        words.insert(0, immediate(33, 8, 9, 0x46))
        struct.pack_into(f"<{len(words)}I", data, offset - (8 if offset == 0x300 else 4), *words)
    struct.pack_into("<2I", data, 0x400, 0xf500, 0xf100)
    for offset, word in (changes or {}).items():
        struct.pack_into("<I", data, offset, word)
    return bytes(data)


class SwitchAuditTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.elf = self.root / "fixture.elf"
        self.elf.write_bytes(fixture())
        self.output = self.root / "report.json"

    def invoke(self, *arguments):
        command = [str(SCRIPT), "--elf", str(self.elf), "--output", str(self.output), *arguments]
        with patch.object(sys, "argv", command), contextlib.redirect_stdout(io.StringIO()) as stdout:
            self.assertEqual(audit.main(), 0)
        return stdout.getvalue(), json.loads(self.output.read_bytes())

    def test_multiple_values_and_sites_include_both_edges_and_defaults(self):
        text, result = self.invoke("--give", "2,3,0x4", "--give", "5",
                                   "--dispatch", "one:f080:f200", "--dispatch", "two:f080:f300")
        self.assertEqual(len(text.splitlines()), 2)
        self.assertIn("2[-1]@default->0000f100", text)
        self.assertIn("4[1]@0000f404->0000f100", text)
        self.assertEqual(result["elf_sha256"], hashlib.sha256(fixture()).hexdigest())
        self.assertEqual([t["name"] for t in result["tables"]], ["one", "two"])
        for row in result["tables"]:
            self.assertEqual((row["first"], row["count"], row["address"]), (3, 2, "0000f400"))
            self.assertEqual(row["default_target"], "0000f100")
            self.assertEqual([e["index"] for e in row["entries"]], [-1, 0, 1, 2])
            self.assertEqual([e["out_of_range"] for e in row["entries"]], [True, False, False, True])
            self.assertEqual([e["slot"] for e in row["entries"]], [None, "0000f400", "0000f404", None])
            self.assertEqual(row["entries"][1]["target"], "0000f500")
            self.assertNotIn("prefix_direct_edges", row["entries"][1])
            self.assertEqual(row["sha256"], hashlib.sha256(fixture()[0x400:0x408]).hexdigest())

    def test_rejects_wrong_registers_delay_slots_and_targets(self):
        for offset, word in [(0x1fc, immediate(33, 8, 9, 0x44)), (0x204, immediate(11, 9, 11, 2)),
                             (0x204, immediate(11, 10, 11, 2049)), (0x208, immediate(4, 11, 0, 900)),
                             (0x210, special(0, 10, 12, 2, 0)), (0x224, 1),
                             (0x400, 0), (0x404, 0xf101), (0x404, 0xf7f0)]:
            with self.subTest(offset=offset, word=word), self.assertRaises(ValueError):
                audit.give_dispatch("bad", 0xf080, 0xf200, [3], Elf(fixture({offset: word})).read)

    def test_invalid_configuration_never_writes(self):
        site = ["--dispatch", "test:f080:f200"]
        for args in [["--give", v, *site] for v in ("", "-1", "1,", "7,0x7", "0x8000", "foo")] + [
                ["--give", "3", *site, *site], ["--give", "3", "--dispatch", "bad:f080:f201"],
                ["--give", "3", "--dispatch", "bad:f080"], ["--give", "3", "--dispatch", ":f080:f200"]]:
            with self.subTest(args=args), self.assertRaises(ValueError):
                self.invoke(*args)
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
            self.invoke("--give", "3", "--table", "test:f400:2")
        self.assertFalse(self.output.exists())

    def test_presets_require_matching_boot_hash(self):
        fake_script = self.root / "tools/audit-switch-table.py"
        baseline = self.root / "analysis/disc-baseline.json"
        baseline.parent.mkdir()
        baseline.write_text(json.dumps({"boot": {"sha256": "0"*64}}), encoding="utf-8")
        with patch.object(audit, "__file__", str(fake_script)), self.assertRaisesRegex(ValueError, "boot ELF"):
            audit.give_rows(SimpleNamespace(give=["3"], dispatch=[]), Elf(fixture()), "1"*64)
        self.assertFalse(self.output.exists())

    def test_full_table_mode_and_exclusive_output(self):
        text, result = self.invoke("--table", "all:f400:2")
        self.assertEqual(json.loads(text)["tables"], 1)
        self.assertIn("prefix_direct_edges", result["tables"][0]["entries"][0])
        saved = self.output.read_bytes()
        with self.assertRaises(FileExistsError):
            self.invoke("--give", "3", "--dispatch", "example:f080:f200")
        self.assertEqual(saved, self.output.read_bytes())


if __name__ == "__main__":
    unittest.main()
