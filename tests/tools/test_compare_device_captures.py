"""Offline device-pair protocol fixtures: real temporary bytes, no device/mocks."""
import copy
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2] / "tools"
CAP = 820
SCENES = [819, 820]
PIXELS = 512 * 448


def load_module(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def digest(data):
    return hashlib.sha256(data).hexdigest()


def read(path):
    return json.loads(path.read_bytes())


def write(path, value):
    path.write_text(json.dumps(value), encoding="utf-8")


def record(tag, value):
    return tag + " " + json.dumps(value) + "\n"


class CompareDeviceCaptureTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="device-capture-pair-")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.baseline, self.candidate = self.root / "baseline", self.root / "candidate"
        self.tool = load_module("compare_device_fixture", TOOLS / "compare-device-captures.py")
        self.draw = load_module("draw_skip_fixture", TOOLS / "qa_draw_skip.py")
        self.make_case(self.baseline)
        self.make_case(self.candidate)

    @staticmethod
    def state(tick):
        return dict(tick=tick, phase=0, room=259, state=4, scene=tick,
                    frontier="00000000", rng=[tick % 624, 123456],
                    player=[100, tick, 0, 0, 0, 0], xyz=[0, 0, 0],
                    input=[0, 0, 0, 1, 0, 0, 0, 0])

    def make_case(self, directory, *, tail=False, sparse=False, skip_end=802):
        scenes = [803,811,820] if sparse else SCENES
        directory.mkdir(exist_ok=True)
        movie = "".join(f"{n}\n" for n in range(91)).encode("ascii")
        sound = b"556 1 32 258 5 2 1 7 0\n"
        (directory / "movie0-polls.txt").write_bytes(movie)
        (directory / "sound-exit-waits.txt").write_bytes(sound)
        # These bytes are test inputs only, never original media or executable code.
        media = {"iso_sha256": b"synthetic disc", "ffmpeg_sha256": b"synthetic codec",
                 "tape_sha256": "".join(f"{i} 0 0 0 0 0 0 0 1\n" for i in range(CAP)).encode("ascii")}
        for field, data in media.items():
            (directory / (field + ".input")).write_bytes(data)
        profile = b"unchanged synthetic profile record"
        (directory / "profile-record.input").write_bytes(profile)
        launch = dict(timing_mode="measured-cpu", **{k: digest(v) for k, v in media.items()},
            movie_poll_schedule=str(directory / "movie0-polls.txt"), movie_poll_schedule_sha256=digest(movie),
            sound_exit_schedule=str(directory / "sound-exit-waits.txt"), sound_exit_schedule_sha256=digest(sound),
            profile_before={"slot/record": digest(profile)},
            exe_sha256=digest(directory.name.encode("ascii")))
        files = {}
        for index, scene in enumerate(scenes):
            name = "screen.rgba" if index == 0 else f"screen.scene-{scene}.rgba"
            for world in (False, True):
                filename = name + (".world.rgba" if world else "")
                pixels = bytes((scene % 251, 37 if world else 19, 91, 255)) * PIXELS
                (directory / filename).write_bytes(pixels)
                files[filename] = digest(pixels)
        lines = []
        presented = skipped = 0
        for tick in range(1, CAP + 1):
            lines.append(f"QA_R200_APPLIED {tick - 1} 0 0 0 0 0 0 0 1\n")
            omit = tail and 800 <= tick < skip_end
            if not omit:
                presented += 1
            native = dict(tick=tick, scene_presents=presented, scene_serial=tick,
                          input=dict(held=0, pressed=0, released=0, analog_valid=1, axes=[0, 0, 0, 0]))
            lines.append(record("NATIVE_INPUT", native))
            lines.append(record("QA_NATIVE_STATE", self.state(tick)))
            if tail:
                if omit:
                    skipped += 1
                    lines.append(record("QA_DRAW_SKIP", dict(tick=tick, scene=tick, ordinal=skipped, last_presented_scene=799)))
                else:
                    lines.append(record("QA_DRAW_PRESENT", dict(tick=tick, scene=tick, ordinal=presented)))
            if tick in scenes:
                lines += [record("QA_WORLD_CAPTURE", dict(scene_serial=tick, world_bytes=PIXELS * 4, presentation_tracking=True)),
                          f"QA scene capture: frame{tick}, 512x448 rawRGBA\n", f"QA_CAPTURE_PRESENTED {tick}\n"]
        lines.append(record("QA_MOVIE0_READ_POLLS", list(range(91))))
        lines.append(record("QA_SOUND_EXIT_WAIT", dict(tick=556, epoch=1, room=32, next_room=258,
            state=5, phase=2, bgm_ready=1, se_nodes=7, exposed_ready=0, raw_ready=0, accepted=1)))
        lines.append(record("QA_SOUND_EXIT_TAPE_END", dict(enabled=1, expected=1, matched=1, extra=0, complete=1, extend=0)))
        if tail:
            lines.append(record("QA_DRAW_SKIP_END", dict(first=800, end_exclusive=skip_end, skipped=skip_end-800, presented=presented)))
        trace = "".join(lines).encode("utf-8")
        (directory / "stderr.log").write_bytes(trace)
        proof = dict(status="verified-device-tail-replay" if tail else "verified-device-replay",
            raw_samples=CAP, compared_gameplay_states=CAP, terminal=self.state(CAP), scene_offset=0,
            trace_sha256=digest(trace), captured_presentations=scenes.copy(), capture_basename="screen",
            capture_files=files, scene_frames_presented=presented)
        if sparse:
            proof["capture_scenes"] = scenes.copy()
        if tail:
            proof["draw_skip"] = self.draw.verify(trace.decode().splitlines(), (800, skip_end), CAP, presented)
            proof["tail_capture_presentations"] = self.draw.verify_captures(trace.decode().splitlines(), proof["draw_skip"], scenes,requested_scenes=scenes if sparse else None)
        write(directory / "launch.json", launch)
        write(directory / "verification.json", proof)

    def compare(self, **kwargs):
        return self.tool.compare(self.baseline, self.candidate, **kwargs)

    def reject(self):
        with self.assertRaises((ValueError, KeyError, OSError)):
            self.compare()

    def change_proof(self, **changes):
        p = self.candidate / "verification.json"
        proof = read(p)
        proof.update(changes)
        write(p, proof)

    def change_trace(self, change, *, seal=True):
        p = self.candidate / "stderr.log"
        original = p.read_text(encoding="utf-8")
        changed = change(original)
        self.assertNotEqual(changed, original)
        p.write_text(changed, encoding="utf-8")
        if seal:
            self.change_proof(trace_sha256=digest(p.read_bytes()))

    def test_full_pair_accepts_different_builds_and_checks_every_plane(self):
        result = self.compare()
        self.assertEqual(result["status"], "matched")
        self.assertEqual(result["input_state_pairs"], CAP)
        self.assertEqual(result["captured_scenes"], SCENES)
        self.assertEqual(result["verified_planes"], 4)

    def test_full_and_authenticated_draw_skip_tail_match(self):
        self.make_case(self.candidate, tail=True)
        result = self.compare()
        self.assertEqual(result["status"], "matched")
        self.assertEqual(result["input_state_pairs"], CAP)
        self.assertEqual(result["verified_planes"], 4)

    def test_explicit_same_draw_plan_tail_pair_matches_with_bounded_pixel_scope(self):
        self.make_case(self.baseline,tail=True,sparse=True)
        self.make_case(self.candidate,tail=True,sparse=True)
        result=self.compare(same_draw_plan=True)
        self.assertEqual(result['comparison_mode'],'same-draw-plan')
        self.assertEqual(result['verified_planes'],6)
        for scope in result['replay_scopes']:
            self.assertEqual(scope['input_ticks'],[1,CAP])
            self.assertEqual(scope['draw_skip_intervals'],[[800,802]])
            self.assertEqual(scope['actual_presentations'],CAP-2)
        self.assertIn('no claim',result['pixel_scope'])
        self.reject()  # opt-in must not weaken the default full-baseline policy

    def test_same_draw_plan_rejects_full_or_different_valid_plan(self):
        with self.assertRaisesRegex(ValueError,'two verified device tail'):
            self.compare(same_draw_plan=True)
        self.make_case(self.baseline,tail=True)
        self.make_case(self.candidate,tail=True,skip_end=803)
        with self.assertRaisesRegex(ValueError,'intervals differ'):
            self.compare(same_draw_plan=True)

    def test_same_draw_plan_reauthenticates_both_receipts_and_each_counter(self):
        self.make_case(self.baseline,tail=True)
        self.make_case(self.candidate,tail=True)
        self.change_trace(lambda text:text.replace('"tick": 2, "scene_presents": 2',
                                                   '"tick": 2, "scene_presents": 1',1))
        with self.assertRaisesRegex(ValueError,'presentation counters'):
            self.compare(same_draw_plan=True)
        self.make_case(self.candidate,tail=True)
        proof=read(self.baseline/'verification.json');proof['draw_skip']['skipped']+=1
        write(self.baseline/'verification.json',proof)
        with self.assertRaises(ValueError):self.compare(same_draw_plan=True)

    def test_same_draw_plan_rejects_actual_audio_release_and_state_or_plane_changes(self):
        self.make_case(self.baseline,tail=True)
        self.make_case(self.candidate,tail=True)
        self.change_trace(lambda text:text.replace('"tick": 556, "epoch": 1','"tick": 557, "epoch": 1',1))
        with self.assertRaises(ValueError):self.compare(same_draw_plan=True)
        self.make_case(self.candidate,tail=True)
        self.change_trace(lambda text:text.replace('QA_R200_APPLIED 0 0 ','QA_R200_APPLIED 0 1 ',1))
        with self.assertRaises(ValueError):self.compare(same_draw_plan=True)
        self.make_case(self.candidate,tail=True)
        path=self.candidate/'screen.rgba.world.rgba';raw=bytearray(path.read_bytes());raw[0]^=1;path.write_bytes(raw)
        proof=read(self.candidate/'verification.json');proof['capture_files'][path.name]=digest(raw)
        write(self.candidate/'verification.json',proof)
        with self.assertRaisesRegex(ValueError,'pixel mismatch'):self.compare(same_draw_plan=True)

    def test_same_directory_and_unverified_receipts_are_rejected(self):
        with self.assertRaises((ValueError, KeyError, OSError)):
            self.tool.compare(self.baseline, self.baseline / ".")
        self.change_proof(status="matched-prefix-only")
        self.reject()

    def test_baseline_must_be_full_device_replay(self):
        self.make_case(self.baseline, tail=True)
        self.reject()

    def test_pixel_difference_rejected_even_with_correct_updated_receipt_hash(self):
        for filename in ("screen.rgba", "screen.scene-820.rgba.world.rgba"):
            with self.subTest(filename=filename):
                self.make_case(self.candidate)
                path = self.candidate / filename
                data = bytearray(path.read_bytes())
                data[100] ^= 1
                path.write_bytes(data)
                proof = read(self.candidate / "verification.json")
                proof["capture_files"][filename] = digest(data)
                write(self.candidate / "verification.json", proof)
                self.reject()

    def test_unsealed_pixel_or_trace_change_is_rejected(self):
        (self.candidate / "screen.rgba").write_bytes(b"tampered")
        self.reject()
        self.make_case(self.candidate)
        self.change_trace(lambda text: text + "unsealed new text\n", seal=False)
        self.reject()

    def test_missing_world_plane_short_rgba_and_foreign_frame_rejected(self):
        (self.candidate / "screen.rgba.world.rgba").unlink()
        self.reject()
        self.make_case(self.candidate)
        path = self.candidate / "screen.rgba"
        path.write_bytes(path.read_bytes()[:-4])
        proof = read(self.candidate / "verification.json")
        proof["capture_files"][path.name] = digest(path.read_bytes())
        write(self.candidate / "verification.json", proof)
        self.reject()
        self.make_case(self.candidate)
        self.change_proof(captured_presentations=[818, 820])
        self.reject()

    def test_changed_media_schedule_or_profile_pins_rejected(self):
        original = read(self.candidate / "launch.json")
        for field in ("iso_sha256", "ffmpeg_sha256", "tape_sha256", "movie_poll_schedule_sha256", "sound_exit_schedule_sha256", "profile_before"):
            with self.subTest(field=field):
                value = copy.deepcopy(original)
                value[field] = {"slot/record": digest(b"other profile")} if field == "profile_before" else digest(b"other media")
                write(self.candidate / "launch.json", value)
                self.reject()
        write(self.candidate / "launch.json", original)

    def test_sound_physical_nodes_may_differ_with_each_local_hash_verified(self):
        path = self.candidate / "sound-exit-waits.txt"
        path.write_bytes(b"556 1 32 258 5 2 1 8 0\n")
        launch = read(self.candidate / "launch.json")
        launch["sound_exit_schedule_sha256"] = digest(path.read_bytes())
        write(self.candidate / "launch.json", launch)
        self.assertEqual(self.compare()["status"], "matched")

    def test_sound_context_or_release_difference_rejected_even_when_resealed(self):
        for payload in (b"557 1 32 258 5 2 1 7 0\n", b"556 1 32 258 5 2 1 0 1\n"):
            with self.subTest(payload=payload):
                path = self.candidate / "sound-exit-waits.txt"
                path.write_bytes(payload)
                launch = read(self.candidate / "launch.json")
                launch["sound_exit_schedule_sha256"] = digest(payload)
                write(self.candidate / "launch.json", launch)
                self.reject()

    def test_required_media_hashes_profile_and_measured_mode_are_not_inferred(self):
        original = read(self.candidate / "launch.json")
        for key in ("iso_sha256", "ffmpeg_sha256", "tape_sha256", "movie_poll_schedule_sha256", "sound_exit_schedule_sha256"):
            with self.subTest(missing=key):
                value = copy.deepcopy(original)
                del value[key]
                write(self.candidate / "launch.json", value)
                self.reject()
        for changes in (dict(profile_before={}), dict(timing_mode="legacy-title-hold"), dict(iso_sha256="not-sha256")):
            value = dict(original, **changes)
            write(self.candidate / "launch.json", value)
            self.reject()
        write(self.candidate / "launch.json", original)

    def test_distinct_safe_capture_basenames_preserve_scene_and_layer_identity(self):
        proof = read(self.candidate / "verification.json")
        renamed = {}
        for name, sha in proof["capture_files"].items():
            new_name = name.replace("screen", "scene", 1)
            (self.candidate / name).rename(self.candidate / new_name)
            renamed[new_name] = sha
        proof.update(capture_basename="scene", capture_files=renamed)
        write(self.candidate / "verification.json", proof)
        self.assertEqual(self.compare()["verified_planes"], 4)
        proof["capture_basename"] = "../scene"
        write(self.candidate / "verification.json", proof)
        self.reject()

    def test_local_movie_and_sound_files_must_match_pinned_hashes(self):
        for filename in ("movie0-polls.txt", "sound-exit-waits.txt"):
            with self.subTest(filename=filename):
                self.make_case(self.candidate)
                with (self.candidate / filename).open("ab") as stream:
                    stream.write(b"99\n")
                self.reject()

    def test_early_raw_and_rng_differences_are_not_ignored(self):
        self.change_trace(lambda text: text.replace("QA_R200_APPLIED 0 0 ", "QA_R200_APPLIED 0 1 ", 1))
        self.reject()
        self.make_case(self.candidate)
        original = record("QA_NATIVE_STATE", self.state(1))
        changed = self.state(1)
        changed["rng"][0] += 1
        self.change_trace(lambda text: text.replace(original, record("QA_NATIVE_STATE", changed), 1))
        self.reject()

    def test_missing_or_reordered_raw_state_records_rejected(self):
        marker = record("QA_NATIVE_STATE", self.state(2))
        self.change_trace(lambda text: text.replace(marker, "", 1))
        self.reject()
        self.make_case(self.candidate)
        raw = "QA_R200_APPLIED 1 0 0 0 0 0 0 0 1\n"
        self.change_trace(lambda text: text.replace(raw, "", 1).replace(marker, marker + raw, 1))
        self.reject()

    def test_full_present_counts_must_match_at_every_tick(self):
        original = '"tick": 2, "scene_presents": 2'
        self.change_trace(lambda text: text.replace(original, '"tick": 2, "scene_presents": 1', 1))
        self.reject()

    def test_verified_prefix_cannot_hide_extra_input_or_state(self):
        self.change_trace(lambda text: text + f"QA_R200_APPLIED {CAP} 0 0 0 0 0 0 0 1\n"
                          + record("QA_NATIVE_STATE", self.state(CAP + 1)))
        self.reject()
        self.make_case(self.candidate)
        terminal = self.state(CAP)
        terminal["player"][0] -= 1
        self.change_proof(terminal=terminal)
        self.reject()

    def test_missing_presented_capture_and_receipt_coverage_rejected(self):
        self.change_trace(lambda text: text.replace("QA_CAPTURE_PRESENTED 819\n", "", 1))
        self.reject()
        self.make_case(self.candidate)
        self.change_proof(compared_gameplay_states=CAP - 1)
        self.reject()
        self.make_case(self.candidate)
        self.change_proof(scene_offset=1)
        self.reject()

    def test_tail_needs_real_resumed_present_and_its_sealed_summary(self):
        self.make_case(self.candidate, tail=True)
        self.change_proof(tail_capture_presentations=[])
        self.reject()
        self.make_case(self.candidate, tail=True)
        proof = read(self.candidate / "verification.json")
        proof["draw_skip"]["skipped"] += 1
        write(self.candidate / "verification.json", proof)
        self.reject()


    def test_sparse_many_frames_both_planes_read_and_verify_each_trace_once(self):
        self.make_case(self.baseline,sparse=True);self.make_case(self.candidate,sparse=True,tail=True)
        reads={};original=Path.read_bytes
        def tracked(path):
            if path.name=='stderr.log':reads[str(path.resolve())]=reads.get(str(path.resolve()),0)+1
            return original(path)
        policy=self.tool.capture._capture_scenes_module()
        with patch.object(Path,'read_bytes',tracked),patch.object(policy,'verify_evidence',wraps=policy.verify_evidence) as verify:
            result=self.compare()
        self.assertEqual(result['captured_scenes'],[803,811,820]);self.assertEqual(result['verified_planes'],6)
        self.assertEqual(reads,{str((self.baseline/'stderr.log').resolve()):1,str((self.candidate/'stderr.log').resolve()):1})
        self.assertEqual(verify.call_count,2)
    def test_sparse_reader_rejects_fake_present_and_changed_world_pixels(self):
        self.make_case(self.baseline,sparse=True);self.make_case(self.candidate,sparse=True)
        self.change_trace(lambda t:t.replace('QA_CAPTURE_PRESENTED 811\n','',1))
        self.reject()
        self.make_case(self.candidate,sparse=True)
        path=self.candidate/'screen.scene-811.rgba.world.rgba';raw=bytearray(path.read_bytes());raw[0]^=1;path.write_bytes(raw)
        self.reject()

    def test_in_memory_comparison_retains_bounded_incremental_chunks(self):
        sizes=[];original=self.tool.watch.Comparison.feed
        def tracked(comparison,data):
            sizes.append(len(data));return original(comparison,data)
        with patch.object(self.tool.watch.Comparison,'feed',tracked):self.compare()
        self.assertGreater(len(sizes),1);self.assertLessEqual(max(sizes),64*1024)

if __name__ == "__main__":
    unittest.main()
