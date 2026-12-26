import json
import unittest
from pathlib import Path
from runpy import run_path

check = run_path(str(Path(__file__).resolve().parents[1] / "scripts/check-native-retry.py"))["check"]


class NativeRetry(unittest.TestCase):
    def rows(self, start=31, room=12, before=7):
        rows = []
        for i, state in enumerate((4, 4, 5, 3, 3, 4)):
            rows.append(("QA_NATIVE_STATE", dict(tick=start+i, room=room, state=state, phase=0,
                        frontier="00000000", player=[23 if i >= 4 else 0],
                        input=[64, 64] if i == 1 else [0, 0])))
            rows.append(("QA_REPLAY_RESOURCES", dict(tick=start+i, continue_count=before+(i > 0),
                                                   retry_ready=int(i == 0))))
            if i == 0:
                rows.append(("REQUEST", start))
        return rows

    def lines(self, rows):
        for tag, row in rows:
            if tag == "REQUEST":
                yield ("QA_R700_REQUEST_RETRY tick=%d buttons=1000\n" % row).encode()
            else:
                yield tag.encode() + b" " + json.dumps(row).encode() + b"\n"

    def test_success_arbitrary_room_tick_counter(self):
        result = check(self.lines(self.rows()))[0]
        self.assertEqual((result["room"], result["request_tick"], result["continue_after"],
                          result["restored_hp"]), (12, 31, 8, 23))

    def test_independent_retries(self):
        self.assertEqual(len(check(self.lines(self.rows() + self.rows(90, 99, 20)))), 2)

    def test_generic_label_and_invalid_masks(self):
        lines = list(self.lines(self.rows()))
        lines[2] = lines[2].replace(b"R700_", b"")
        self.assertEqual(check(lines)[0]["continue_after"], 8)
        for mask in (0, -1, True):
            with self.assertRaises(ValueError):
                check(lines, input_mask=mask)
        with self.assertRaises(ValueError):
            check([lines[0]] + lines)

    def test_invalid_contracts(self):
        changes = ((0, "player", [1]), (0, "phase", 1),
                   (0, "frontier", "0020A178"), (1, "retry_ready", 0),
                   (3, "input", [0, 0]), (4, "continue_count", 9),
                   (5, "room", 13), (5, "state", 3),
                   (7, "state", 4), (11, "player", [0]),
                   (3, "phase", 1), (3, "frontier", "0020A178"),
                   (3, "tick", 50))
        for index, field, value in changes:
            with self.subTest(field=field, index=index):
                rows = self.rows()
                rows[index][1][field] = value
                with self.assertRaises(ValueError):
                    check(self.lines(rows))

    def test_missing_reordered_duplicate_truncated(self):
        original = self.rows()
        cases = (original[:-1], original[3:], original[:2] + original[3:],
                 original[:4] + original[5:], original[:5] + [original[4]] + original[5:])
        for rows in cases:
            with self.assertRaises(ValueError):
                check(self.lines(rows))

    def test_bad_request(self):
        for request in (b"QA_R700_REQUEST_RETRY tick=31 buttons=2000\n",
                        b"QA_R700_REQUEST_RETRY corrupt\n"):
            lines = list(self.lines(self.rows()))
            lines[2] = request
            with self.assertRaises(ValueError):
                check(iter(lines))


if __name__ == "__main__":
    unittest.main()
