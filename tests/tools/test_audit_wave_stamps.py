"""Check that a replay can flag partial C lists without editing any source."""
from importlib.util import module_from_spec, spec_from_file_location
import json
from pathlib import Path
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[2] / "tools/audit-wave-stamps.py"
SPEC = spec_from_file_location("audit_wave_stamps", SCRIPT)
audit = module_from_spec(SPEC)
SPEC.loader.exec_module(audit)


def record(stamp, tick=500, room=0x101, dependency=0x20f, epoch=2, handle=None):
    row = dict(tick=tick, room=room, room_epoch=epoch, dependency=dependency,
               stamp=stamp, handle=stamp + 20 if handle is None else handle)
    return audit.PREFIX + json.dumps(row).encode() + b"\n"


class StampLists(unittest.TestCase):
    def test_scope_and_existing_forms(self):
        lines = [b"unrelated\n", record(2, 501), record(3, room=0x102),
                 record(6, dependency=0x200)]
        lines.extend(record(n) for n in (26, 27, 28, 29, 34, 35, 36, 37))
        active = audit.active_stamps(lines, 0x101, 0x20f, 500)
        self.assertEqual(active, {26, 27, 28, 29, 34, 35, 36, 37})
        cases = [
            "stamp==26||stamp==27||stamp==34||stamp==35",
            "side_stamp==0x1aU||side_stamp==27||side_stamp==34||side_stamp==35",
            "h(root->bytes+0x640)!=26 && h(root->bytes+0x640)!=27 &&\n"
            " h(root->bytes+0x640)!=34 && h(root->bytes+0x640)!=35",
            "actor[0x640]==26 || actor[0x640]==27 /* note */ || "
            "actor[0x640]==34 || actor[0x640]==35",
        ]
        with tempfile.TemporaryDirectory() as folder:
            src = Path(folder)
            for i, test in enumerate(cases):
                (src / f"test{i}.c").write_text("// first\n" + test, encoding="utf-8")
            rows = list(audit.audit(src, active))
        self.assertEqual(len(rows), len(cases))
        for row in rows:
            self.assertEqual(row["line"], 2)
            self.assertEqual(row["missing"], [28, 29, 36, 37])
            self.assertEqual(row["listed"], [26, 27, 34, 35])
        self.assertEqual(rows[2]["operator"], "!=")

    def test_no_spurious_or_split_lists(self):
        source = """
        // stamp==1||stamp==2
        /* stamp==1||stamp==2 */ "stamp==1||stamp==2"
        stamp==1||stamp==2||stamp==3
        stamp==1||stamp==2||stamp==4
        stamp==1&&stamp==2
        stamp==1||other_stamp==2
        x==1||x==2
        """
        self.assertEqual(list(audit.partial_lists(source, {1, 2, 3})), [])

    def test_missing_or_ambiguous_frame(self):
        for records in ([], [record(26), record(26)], [record(26), record(27, epoch=3)],
                        [record(26), record(27, handle=46)], [record(26, handle=0)]):
            with self.assertRaises(ValueError):
                audit.active_stamps(records, 0x101, 0x20f, 500)


if __name__ == "__main__":
    unittest.main()
