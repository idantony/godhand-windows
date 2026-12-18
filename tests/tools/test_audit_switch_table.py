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


def actor_fixture(changes=None):
    """Five synthetic dispatch shapes with a shared, signed-low-half table."""
    data = bytearray(fixture())
    for offset, shape in [(0x200, "plain"), (0x280, "sw"), (0x300, "float"),
                          (0x380, "resource"), (0x600, "guards")]:
        base, src = (4, 2) if shape == "guards" else (8, 9)
        words = []
        if shape == "guards":
            for i, field in enumerate((0x6ec, 0x6f0, 0x700, 0x704)):
                words.append(immediate(35, base, src, field))
                if i < 3:
                    words.extend([immediate(5, src, 0, 10-3*i), 0])
                else:
                    words.append(immediate(20, src, 0, 3))
        words.append(immediate(35, base, src, 0x564))
        if shape == "guards":
            words.extend([special(31, 0, 0, 0, 8), special(0, 0, 2, 0, 45)])
        if shape in ("sw", "float", "resource"):
            words.append(immediate(12, 2, 20, 0xffff))
        if shape == "float":
            words.extend([immediate(15, 0, 1, 0x3f80), immediate(17, 4, 1, 0)])
        index = offset + 4*len(words)
        words.extend([immediate(9, src, 10, -0x205), immediate(11, 10, 11, 3),
                      immediate(4, 11, 0, (0x100-index-12)//4)])
        if shape == "sw":
            words.append(immediate(43, base, 0, 0x5f4))
        if shape == "float":
            words.append(immediate(57, base, 0, 0x600))
        words.extend([immediate(15, 0, 12, 1), special(0, 10, 13, 2, 0),
                      immediate(9, 12, 12, -0xc00), special(13, 12, 14, 0, 33),
                      immediate(35, 14, 15, 0), special(15, 0, 0, 0, 8),
                      immediate(35, base, 5, 0x304) if shape == "resource" else 0])
        struct.pack_into(f"<{len(words)}I", data, offset, *words)
    struct.pack_into("<3I", data, 0x400, 0xf500, 0xf100, 0xf100)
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

    def test_give_presets_keep_independent_index_bases(self):
        names = [site[0] for site in audit.GIVE_SITES]
        self.assertEqual(names[:5], ["Heat", "amplification", "damage", "cooldown", "counter"])
        # The same hit can address a valid slot in one table and miss another.
        sites = [(names[1], 0xf080, 0xf200), (names[4], 0xf080, 0xf300)]
        raw = fixture({0x200: immediate(9, 9, 10, -28)})
        args = SimpleNamespace(give=["0x1c,3"], dispatch=[])
        with patch.object(audit, "GIVE_SITES", sites), patch.object(audit, "require_boot") as check:
            amp, counter = audit.give_rows(args, Elf(raw), "1"*64)
        check.assert_called_once_with("1"*64)
        self.assertEqual([e["slot"] for e in amp["entries"]], ["0000f400", None])
        self.assertEqual([e["slot"] for e in counter["entries"]], [None, "0000f400"])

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

    def test_actor_site_groups_bounds_delays_and_guarded_return(self):
        raw = actor_fixture()
        self.elf.write_bytes(raw)
        with patch.object(audit, "require_boot") as check:
            text, result = self.invoke("--site", "f200,0xf280,f300,f380", "--site", "F600",
                                       "--selector", "0x204,205,206,207,208", "--selector", "FFFFFFFF")
        check.assert_called_once_with(hashlib.sha256(raw).hexdigest())
        self.assertEqual(len(text.splitlines()), 5)
        self.assertIn("0x206[1]@0000f404,0x207[2]@0000f408", text)
        self.assertIn("if_zero(+6ec,+6f0,+700,+704) else@0000f630", text)
        self.assertEqual(result["tables"][-1]["selector_load"], "0000f62c")
        self.assertEqual(result["tables"][-1]["index_va"], "0000f638")
        for row in result["tables"]:
            self.assertEqual((row["address"], row["first"], row["last"]), ("0000f400", 0x205, 0x207))
            self.assertEqual(row["groups"], {"0000f500": [0x205], "0000f100": [0x206, 0x207]})
            self.assertEqual(row["default_target"], "0000f100")
            self.assertEqual([x["slot"] for x in row["entries"]],
                             [None, "0000f400", "0000f404", "0000f408", None, None])
            self.assertEqual([x["out_of_range"] for x in row["entries"]],
                             [True, False, False, False, True, True])
            start = int(row["dispatch_start"], 16) - 0xf000
            expected = raw[start:start+row["dispatch_bytes"]]
            self.assertEqual(row["dispatch_sha256"], hashlib.sha256(expected).hexdigest())

    def test_actor_rejects_unverified_load_adjust_delay_guard_or_slot(self):
        for start, edits in [
            (0x200, [(0x200, immediate(35, 8, 9, 0x560)), (0x204, immediate(9, 7, 10, -0x205)),
                     (0x208, immediate(11, 10, 11, -1)), (0x20c, immediate(4, 11, 0, 0x500)),
                     (0x210, immediate(15, 0, 10, 1)), (0x214, special(0, 10, 13, 1, 0)),
                     (0x220, immediate(35, 14, 15, 4)), (0x224, special(14, 0, 0, 0, 8)),
                     (0x228, immediate(35, 7, 5, 0x304)), (0x20c, immediate(4, 11, 0, 0)),
                     (0x408, 0xf224), (0x408, 0xf400), (0x408, 0xf7fc)]),
            (0x280, [(0x284, immediate(12, 2, 9, 0xffff)), (0x294, immediate(43, 8, 1, 0x5f4))]),
            (0x300, [(0x308, immediate(15, 0, 9, 0x3f80)), (0x30c, 0), (0x31c, immediate(57, 8, 1, 0x600))]),
            (0x380, [(0x3ac, immediate(35, 8, 5, 0x308))]),
            (0x600, [(0x604, immediate(5, 2, 0, 9)), (0x608, 1), (0x628, immediate(4, 2, 0, 3)),
                     (0x62c, immediate(35, 3, 2, 0x564)), (0x630, 0), (0x634, 0)])]:
            for offset, mutation in edits:
                with self.subTest(offset=offset, mutation=mutation), self.assertRaises(ValueError):
                    audit.actor_dispatch(0xf000+start, [0x205], Elf(actor_fixture({offset: mutation})).read)
        for invalid in ([], [-1], [0x100000000]):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                audit.actor_dispatch(0xf200, invalid, Elf(actor_fixture()).read)

    def test_actor_range_distinguishes_shared_entries_from_fallback(self):
        raw = actor_fixture()
        self.elf.write_bytes(raw)
        with patch.object(audit, "require_boot") as check:
            text, result = self.invoke("--actor-range", "f200:f380", "--selector", "206,207")
        check.assert_called_once_with(hashlib.sha256(raw).hexdigest())
        self.assertEqual(json.loads(text)["same"], 3)
        comparison = result["comparison"]
        self.assertEqual(comparison["same"], ["0000f200", "0000f280", "0000f300"])
        self.assertEqual(comparison["selectors"], [0x206, 0x207])
        self.assertFalse(comparison["skipped_loads"])
        for values, key in (([0x205, 0x206], "different"), ([0x206, 0x208], "out_of_range")):
            _, groups = audit.actor_range("f200:f280", values, Elf(raw).read)
            self.assertEqual(groups[key], ["0000f200"])
            self.assertFalse(groups["same"])
        _, groups = audit.actor_range("f200:f210", [0x206, 0x207], Elf(raw).read)
        self.assertEqual(groups["skipped_loads"], ["0000f200"])
        self.assertFalse(groups["same"])
        for spec in ("f208:f200", "f201:f380", "f200:f3800", "f200:"):
            with self.subTest(spec=spec), self.assertRaises(ValueError):
                audit.actor_range(spec, [0x205, 0x206], Elf(raw).read)
        with self.assertRaises(ValueError):
            audit.actor_range("f200:f380", [0x205], Elf(raw).read)

    def test_recovery_byte_clear_and_interleaved_grab_stores(self):
        raw = bytearray(actor_fixture())
        tail = list(struct.unpack_from("<7I", raw, 0x210))
        load = immediate(35, 8, 9, 0x564)
        adjust, limit = immediate(9, 9, 10, -0x205), immediate(11, 10, 11, 3)
        cases = [
            (0x480, [load, adjust, limit, immediate(4, 11, 0, (0x100-0x490)//4),
                     immediate(40, 8, 0, 0x1864)], [4]),
            (0x540, [load, immediate(43, 8, 0, 0x5f8), adjust, immediate(43, 8, 7, 0x5f0),
                     immediate(43, 8, 0, 0x580), limit, immediate(43, 8, 0, 0x584),
                     immediate(4, 11, 0, (0x100-0x560)//4), immediate(43, 8, 0, 0x588)],
             [1, 3, 4, 6, 8]),
        ]
        for start, prefix, stores in cases:
            site = 0xf000 + start
            words = prefix + tail
            struct.pack_into(f"<{len(words)}I", raw, start, *words)
            row = audit.actor_dispatch(site, [0x205, 0x206], Elf(bytes(raw)).read)
            self.assertEqual(row["default_target"], "0000f100")
            self.assertEqual(row["dispatch_bytes"], len(words)*4)
            self.assertEqual(row["entries"][0]["target"], "0000f500")
            for i in stores:
                for change in (4, 1 << 21, 7 << 16 if i == 3 else 1 << 16):
                    corrupt = bytearray(raw)
                    struct.pack_into("<I", corrupt, start+4*i, words[i] ^ change)
                    with self.subTest(site=site, i=i, change=change), self.assertRaises(ValueError):
                        audit.actor_dispatch(site, [0x205, 0x206], Elf(bytes(corrupt)).read)

    def test_actor_requires_hash_and_exclusive_mode(self):
        self.elf.write_bytes(actor_fixture())
        with self.assertRaisesRegex(ValueError, "boot ELF"):
            self.invoke("--site", "f200", "--selector", "205")
        for args in [("--site", "f200"), ("--selector", "205"), ("--give", "2", "--selector", "205"),
                     ("--site", "f200", "--selector", "205", "--dispatch", "test:f080:f200")]:
            with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                self.invoke(*args)
        with patch.object(audit, "require_boot"):
            for value in ("", "-1", "0x", "1,", "0x100000000", "227,0x227"):
                with self.subTest(value=value), self.assertRaises(ValueError):
                    self.invoke("--site", "f200", "--selector", value)
            for sites in ("f200,f200", "f200,f201", "f200,f204", "f200,f62c", "f200,f7fc"):
                with self.subTest(sites=sites), self.assertRaises(ValueError):
                    self.invoke("--site", sites, "--selector", "0x205")
        self.assertFalse(self.output.exists())


if __name__ == "__main__":
    unittest.main()
