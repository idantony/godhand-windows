"""Small regression tests for the independent replay-window comparison script."""
import copy
import gzip
import tempfile
import importlib.util
import io
import json
from pathlib import Path
import unittest

SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "compare-replay-window.py"
SPEC = importlib.util.spec_from_file_location("replay_window", SCRIPT)
MOD = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MOD)


def row(tick, **changes):
    value = dict(tick=tick, phase=0, room=0x200, state=4, scene=10 + tick, frontier="00000000",
                 rng=[tick % 624, 42], player=[100, 10, 0x108000, 0, 1, 0], xyz=[1, 2, 3],
                 title=[0] * 6, card=[0] * 5, input=[0, 0, 0, 1, 0, 0, 0, 0])
    value.update(changes)
    return value


def stream(rows):
    return io.BytesIO(b"ordinary noise\n" + b"".join(b"QA_NATIVE_STATE " + json.dumps(v).encode() + b"\n" for v in rows))


class ArchivedLogTests(unittest.TestCase):
    def test_mixed_archives(self):
        with tempfile.TemporaryDirectory() as root:
            plain, packed = Path(root) / "cpu.log", Path(root) / "windows.log.GZ"
            data = stream([row(4), row(5)]).getvalue()
            plain.write_bytes(data)
            packed.write_bytes(gzip.compress(data))
            with MOD.open_log(plain) as left, MOD.open_log(packed) as right:
                self.assertEqual(MOD.compare(left, right, 4, 4, 2)["status"], "matched")
            packed.write_bytes(gzip.compress(data)[:12])
            with self.assertRaises(EOFError), MOD.open_log(packed) as right:
                right.read()


def offset_rows():
    left = [row(i) for i in range(3)]
    right = [dict(copy.deepcopy(v), tick=v["tick"] + 100) for v in left]
    return left, right


class ReplayWindow(unittest.TestCase):
    def test_relative_updates_detects_dropped_update(self):
        left, right = offset_rows()
        for i, (a, b) in enumerate(zip(left, right)):
            a["player"][1] = 12300 + i
            b["player"][1] = i
        self.assertEqual(self.run_pair(left, right)["status"], "different")
        result = self.run_pair(left, right, relative_player_counter=True)
        self.assertEqual(result["status"], "matched")
        self.assertEqual(result["player_counter_origins"], [12300, 0])
        right[1]["player"][1] = 0
        self.assertEqual(self.run_pair(left, right, relative_player_counter=True)["status"], "different")
        with self.assertRaises(ValueError):
            self.run_pair(left, right, ignore_player_counter=True, relative_player_counter=True)

    def run_pair(self, left=None, right=None, **options):
        if left is None:
            left, right = offset_rows()
        return MOD.compare(stream(left), stream(right), 0, 100, 3, **options)

    def test_enemy_window(self):
        def trace(start, epoch, handles, *, hp=145, duplicate=False):
            buf = io.BytesIO()
            for n, handle in enumerate(handles):
                tick = start + n
                if handle is not None:
                    actor = dict(tick=tick, room=0x200, room_epoch=epoch, handle=handle, kind=528,
                                 dependency=584, stamp=0, hp=hp, state=[1, 0, 0],
                                 position_bits=[0, 1, 2], yaw_bits=0)
                    buf.write((b"NATIVE_ENEMY_STATE " + json.dumps(actor).encode() + b"\n") * (2 if duplicate else 1))
                buf.write(stream([dict(row(n), tick=tick)]).getvalue())
            buf.seek(0)
            return buf

        def run(handles, **kw):
            return MOD.compare(trace(0, 22, [280, 280, 280]), trace(100, 2, handles, **kw),
                               0, 100, 3, enemies=True)

        equal = run([4, 4, 4])
        self.assertEqual(equal["status"], "matched")
        self.assertEqual(equal["enemy_records"], [3, 3])
        self.assertEqual(run([4, 4, 5])["matched_prefix"]["length"], 2)
        self.assertEqual(run([4, 4, 4], hp=144)["status"], "different")
        self.assertEqual(run([4, None, 4])["status"], "different")
        self.assertEqual(run([None] * 3)["status"], "invalid")
        self.assertEqual(run([4, 4, 4], duplicate=True)["status"], "invalid")

    def test_explicit_offsets_and_full_prefix(self):
        result = self.run_pair()
        self.assertEqual(result["status"], "matched")
        self.assertEqual(result["matched_prefix"]["fixture_last"], 102)
        self.assertEqual(result["compared_ticks"], 3)

    def test_first_difference_per_field_and_contiguous_prefix(self):
        left, right = offset_rows()
        right[1]["player"][0] = 99
        right[2]["player"][0] = 98
        right[2]["state"] = 5
        result = self.run_pair(left, right)
        self.assertEqual(result["status"], "different")
        self.assertEqual(result["matched_prefix"]["length"], 1)
        self.assertEqual(result["field_first_differences"]["player[0]"]["offset"], 1)
        self.assertEqual(result["field_first_differences"]["state"]["offset"], 2)

    def test_only_explicit_player_counter_can_be_ignored(self):
        left, right = offset_rows()
        right[0]["player"][1] += 1000
        self.assertEqual(self.run_pair(left, right)["status"], "different")
        self.assertEqual(self.run_pair(left, right, ignore_player_counter=True)["status"], "matched")
        right[0]["player"][0] = 0
        right[1]["player"][3] = 1
        result = self.run_pair(left, right, ignore_player_counter=True)
        self.assertIn("player[0]", result["field_first_differences"])
        self.assertIn("player[3]", result["field_first_differences"])

    def test_card_and_input_are_independent_and_strict_by_default(self):
        left, right = offset_rows()
        right[0]["card"][0] = 1
        right[1]["input"][0] = 16
        self.assertEqual(self.run_pair(left, right)["status"], "different")
        result = self.run_pair(left, right, card="ignore")
        self.assertNotIn("card[0]", result["field_first_differences"])
        self.assertIn("input[0]", result["field_first_differences"])
        result = self.run_pair(left, right, input="ignore")
        self.assertIn("card[0]", result["field_first_differences"])
        self.assertNotIn("input[0]", result["field_first_differences"])
        self.assertEqual(self.run_pair(left, right, card="ignore", input="ignore")["status"], "matched")

    def test_relative_scene_requires_explicit_option_and_preserves_increments(self):
        left, right = offset_rows()
        for v in right:
            v["scene"] += 700
        self.assertEqual(self.run_pair(left, right)["status"], "different")
        self.assertEqual(self.run_pair(left, right, relative_scene=True)["status"], "matched")
        right[2]["scene"] += 1
        self.assertEqual(self.run_pair(left, right, relative_scene=True)["status"], "different")

    def test_missing_first_middle_or_last_is_invalid(self):
        left, right = offset_rows()
        for missing in range(3):
            with self.subTest(missing=missing):
                self.assertEqual(self.run_pair(left, right[:missing] + right[missing + 1:])["status"], "invalid")

    def test_duplicate_backward_and_duplicate_after_window_are_invalid(self):
        left, right = offset_rows()
        for bad in ([right[0], right[0], *right[1:]], [right[1], right[0], right[2]], [*right, right[1]]):
            self.assertEqual(self.run_pair(left, bad)["status"], "invalid")

    def test_zero_window_and_invalid_starts_are_rejected(self):
        for first, length in ((0, 0), (0, -1), (-1, 3), (True, 3)):
            with self.assertRaises(ValueError):
                MOD.compare(stream([]), stream([]), first, 0, length)

    def test_malformed_tail_cannot_turn_a_matched_prefix_into_success(self):
        left, right = offset_rows()
        for tail in (b'QA_NATIVE_STATE {broken}\n', b'QA_NATIVE_STATE{}\n',
                     b'QA_NATIVE_STATE {"tick":103,"tick":104}\n', b'QA_NATIVE_STATE NaN\n'):
            ref = stream(left)
            fixture = io.BytesIO(stream(right).getvalue() + tail)
            result = MOD.compare(ref, fixture, 0, 100, 3)
            self.assertEqual(result["status"], "invalid")
            self.assertEqual(result["matched_prefix"]["length"], 3)

    def test_damaged_vectors_missing_fields_and_boolean_numbers_are_invalid(self):
        for change in (lambda v: v.pop("rng"), lambda v: v.update(player=[100]),
                       lambda v: v["player"].__setitem__(0, True), lambda v: v.update(frontier="bad"),
                       lambda v: v.update(tick=True), lambda v: v.update(input=[0] * 9)):
            left, right = offset_rows()
            change(right[1])
            self.assertEqual(self.run_pair(left, right)["status"], "invalid")

    def test_unknown_fields_are_compared_with_type_identity(self):
        left, right = offset_rows()
        left[0]["extra"] = True
        right[0]["extra"] = 1
        self.assertEqual(self.run_pair(left, right)["status"], "different")

    def test_native_input_adapter_keeps_hp_state_card_and_input(self):
        left, right = offset_rows()
        natives = []
        for v in right:
            natives.append(dict(tick=v["tick"], host_phase=v["phase"], room=v["room"], game_state=v["state"],
                                scene_serial=v["scene"], frontier=v["frontier"], rng=v["rng"],
                                player=dict(hp=v["player"][0], updates=v["player"][1], state_entry=v["player"][2], state=v["player"][3:], position_bits=v["xyz"]),
                                title=dict(zip(("mode", "phase", "subphase", "timer", "selection", "level"), v["title"])),
                                card=dict(zip(("phase", "subphase", "load_mode", "load_phase", "present_mask"), v["card"])),
                                input=dict(held=0, pressed=0, released=0, focused=1, axes=[0] * 4)))
        def compare():
            native = io.BytesIO(b"".join(b"NATIVE_INPUT " + json.dumps(v).encode() + b"\n" for v in natives))
            return MOD.compare(stream(left), native, 0, 100, 3, fixture_format="native-input")
        self.assertEqual(compare()["status"], "matched")
        natives[1]["input"]["held"] = 32
        self.assertIn("input[0]", compare()["field_first_differences"])
        natives[0]["player"]["hp"] = 0
        self.assertIn("player[0]", compare()["field_first_differences"])

    def test_float_overflow_is_invalid_even_in_an_extra_field(self):
        left, right = offset_rows()
        for extra in (b'{"tick":103,"extra":1e999}', b'{"tick":103,"extra":Infinity}'):
            fixture = io.BytesIO(stream(right).getvalue() + b"QA_NATIVE_STATE " + extra + b"\n")
            self.assertEqual(MOD.compare(stream(left), fixture, 0, 100, 3)["status"], "invalid")

    def test_streaming_does_not_use_read_or_readlines(self):
        class OnlyLines(io.BytesIO):
            def read(self, *args):
                raise AssertionError("whole-file read forbidden")
            def readlines(self, *args):
                raise AssertionError("whole-file readlines forbidden")
        left, right = offset_rows()
        result = MOD.compare(OnlyLines(stream(left).getvalue()), OnlyLines(stream(right).getvalue()), 0, 100, 3)
        self.assertEqual(result["status"], "matched")


if __name__ == "__main__":
    unittest.main()
