import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location(
    "summarize_device_actors",
    Path(__file__).resolve().parents[2] / "tools/summarize-device-actors.py",
)
MOD = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MOD)


def record(scene=12, handle=418, kind=0, ordinal=1, succeeded=True, raw=None):
    return {
        "tick": scene + 100,
        "scene": scene,
        "ordinal": ordinal,
        "handle": handle,
        "kind": kind,
        "draw_succeeded": succeeded,
        "raw_fields": raw or {
            "24C": "3F800000",
            "1704": "B59F0000",
            "250": "00000024",
            "16D0": "04200502",
        },
    }


class DeviceActorSummaryTests(unittest.TestCase):
    def make_case(self, root, *, selector="10:20:418:490", records=None,
                  verification_overrides=None, launch_overrides=None,
                  raw_log=None):
        case = Path(root)
        case.mkdir()
        log = raw_log
        if log is None:
            log = b"".join(
                b"QA_ACTOR_SUBMISSION "
                + json.dumps(item, separators=(",", ":")).encode()
                + b"\n"
                for item in (records or [])
            )
        (case / "stderr.log").write_bytes(log)
        verification = {
            "status": "verified-device-tail-replay",
            "raw_samples": 10,
            "compared_gameplay_states": 9,
            "scene_frames_presented": 4,
            "captured_presentations": [15, 16],
            "capture_scenes": [15, 16],
            "tick_cap": {
                "tick": 20, "cap": 20, "drained": True,
                "scene": 20, "scene_presents": 4, "mc_presents": 1,
                "scene_presents_before_display": 3,
                "terminal_scene_presented": True, "exit": 3,
            },
            "renderer_errors": {"renderer_error": 0},
            "world_captures": [{"scene_serial": 16}],
            "capture_files": {"screen.rgba": "a" * 64},
            "trace_sha256": MOD.hash_bytes(log),
        }
        verification.update(verification_overrides or {})
        launch = {
            "argv": ["E:/case/probe.exe"],
            "exe_sha256": "b" * 64,
            "source_snapshot": "E:/case/source",
            "source_snapshot_sha256": "c" * 64,
            "source_comparison": "each-build-input-matches-snapshot",
            "source_input_counts": {"device": 10},
            "actor_draw_trace": selector,
        }
        launch.update(launch_overrides or {})
        (case / "verification.json").write_text(json.dumps(verification), encoding="utf-8")
        (case / "launch.json").write_text(json.dumps(launch), encoding="utf-8")
        return case


class TraceAggregationTests(DeviceActorSummaryTests):
    def test_success_counts_and_raw_field_stability_are_per_scene_group(self):
        rows = [
            record(12, 418, 0, 1),
            record(12, 418, 0, 2),
            record(12, 418, 0, 3, succeeded=False,
                   raw={"24C": "3F000000", "1704": "B59F0000",
                        "250": "00000024", "16D0": "04200502"}),
            record(13, 418, 0, 4),
        ]
        with tempfile.TemporaryDirectory() as temp:
            result = MOD.summarize(self.make_case(Path(temp) / "case", records=rows))
        trace = result["actor_draw_trace"]
        self.assertEqual(trace["status"], "observed")
        self.assertEqual(trace["recorded_draw_succeeded_true"], 3)
        self.assertEqual(len(trace["groups"]), 2)
        first = trace["groups"][0]
        self.assertEqual(first["scene"], 12)
        self.assertEqual(first["submission_records"], 3)
        self.assertEqual(first["draw_succeeded_true"], 2)
        self.assertEqual(first["draw_succeeded_false"], 1)
        self.assertEqual(first["raw_fields_within_scene"]["24C"]["distinct_values"],
                         ["3F800000"])
        self.assertEqual(first["raw_fields_within_scene"]["24C"]["status"], "stable")
        self.assertFalse(result["claims"]["pixel_attribution"])
        self.assertFalse(result["claims"]["complete_model"])
        self.assertFalse(result["claims"]["audible_playback"])

    def test_failed_draw_missing_raw_fields_do_not_affect_success_field_coverage(self):
        rows = [
            record(12, 418, 0, 1),
            record(12, 418, 0, 2, succeeded=False, raw=None),
        ]
        rows[1].pop("raw_fields")
        with tempfile.TemporaryDirectory() as temp:
            result = MOD.summarize(self.make_case(Path(temp) / "case", records=rows))
        fields = result["actor_draw_trace"]["groups"][0]["raw_fields_within_scene"]
        for item in fields.values():
            self.assertEqual(item["observed_records"], 1)
            self.assertEqual(item["missing_records"], 0)
            self.assertEqual(item["malformed_records"], 0)
            self.assertTrue(item["complete_for_successful_records"])

    def test_captures_schema_keeps_scene_presented_and_nested_layer_hashes(self):
        captures = [{
            "scene_serial": 33,
            "presented": True,
            "composite": {"path": "screen.rgba", "sha256": "a" * 64},
            "world": {"path": "screen.rgba.world.rgba", "sha256": "b" * 64},
        }]
        with tempfile.TemporaryDirectory() as temp:
            case = self.make_case(
                Path(temp) / "case", records=[],
                verification_overrides={"captures": captures},
            )
            capture = MOD.summarize(case)["proof"]["capture"]
        self.assertEqual(capture["source_schema"], "captures")
        item = capture["records"][0]
        self.assertEqual(item["scene_serial"]["value"], 33)
        self.assertTrue(item["presented"]["value"])
        self.assertEqual(item["composite"]["sha256"], "a" * 64)
        self.assertEqual(item["world"]["sha256"], "b" * 64)
        self.assertFalse(capture["capture_file_contents_read"])

    def test_device1_legacy_capture_fields_correlate_six_presented_scenes(self):
        case_path = Path(
            "E:/godhand_windows/.work/verification/post-transform-lifecycle-integrated-dec07/device1"
        )
        if not case_path.is_dir():
            self.skipTest("device1 evidence is not present")
        capture = MOD.summarize(case_path)["proof"]["capture"]
        self.assertEqual(capture["source_schema"], "legacy_fields")
        self.assertEqual(len(capture["records"]), 6)
        self.assertTrue(all(row["presented"]["value"] for row in capture["records"]))
        self.assertTrue(all(row["world"]["status"] == "recorded" for row in capture["records"]))

    def test_no_selector_is_explicitly_unknown_not_zero_successes(self):
        with tempfile.TemporaryDirectory() as temp:
            case = self.make_case(Path(temp) / "case", selector=None, records=[])
            result = MOD.summarize(case)
        trace = result["actor_draw_trace"]
        self.assertEqual(trace["status"], "unknown")
        self.assertIsNone(trace["recorded_draw_succeeded_true"])
        self.assertEqual(trace["groups"], [])

    def test_malformed_selector_and_malformed_trace_rows_are_explicit(self):
        with tempfile.TemporaryDirectory() as temp:
            bad_selector_case = self.make_case(
                Path(temp) / "bad-selector", selector="10:20:418", records=[record()]
            )
            bad_selector = MOD.summarize(bad_selector_case)["actor_draw_trace"]
            self.assertEqual(bad_selector["status"], "malformed")
            self.assertEqual(bad_selector["valid_records"], 0)

            bad_row_case = self.make_case(
                Path(temp) / "bad-row", records=[],
                raw_log=b'QA_ACTOR_SUBMISSION {"tick":true,"tick":1}\n',
            )
            bad_row = MOD.summarize(bad_row_case)["actor_draw_trace"]
            self.assertEqual(bad_row["status"], "observed_with_malformed_or_out_of_contract_rows")
            self.assertEqual(bad_row["malformed_records"], 1)
            self.assertEqual(bad_row["recorded_draw_succeeded_true"], 0)

    def test_wrong_proof_hash_is_reported_without_claiming_authentication(self):
        with tempfile.TemporaryDirectory() as temp:
            case = self.make_case(
                Path(temp) / "case", records=[record()],
                verification_overrides={"trace_sha256": "0" * 64},
            )
            result = MOD.summarize(case)
        self.assertEqual(result["proof_integrity"]["stderr_trace_sha256"]["status"], "mismatch")
        self.assertFalse(result["claims"]["gameplay_acceptance"])

    def test_boolean_is_not_accepted_as_integer_proof_or_trace_field(self):
        bad = record()
        bad["scene"] = True
        with tempfile.TemporaryDirectory() as temp:
            case = self.make_case(
                Path(temp) / "case", records=[bad],
                verification_overrides={"raw_samples": True,
                                        "tick_cap": {"cap": True}},
            )
            result = MOD.summarize(case)
        proof = result["proof"]
        self.assertEqual(proof["raw_samples"]["status"], "invalid_type")
        self.assertEqual(proof["tick_cap"]["fields"]["cap"]["status"], "invalid_type")
        self.assertEqual(result["actor_draw_trace"]["malformed_records"], 1)
        self.assertEqual(result["actor_draw_trace"]["recorded_draw_succeeded_true"], 0)

    def test_record_limit_is_possible_truncation_not_proven_truncation(self):
        with tempfile.TemporaryDirectory() as temp:
            result = MOD.summarize(self.make_case(
                Path(temp) / "case", records=[record(12, 418, 0, MOD.TRACE_CAP)]
            ))
        self.assertEqual(result["actor_draw_trace"]["record_limit_status"],
                         "last_allowed_ordinal_seen; truncation_possible_not_proven")

    def test_output_refuses_to_overwrite(self):
        with tempfile.TemporaryDirectory() as temp:
            output = Path(temp) / "summary.json"
            output.write_text("existing", encoding="utf-8")
            with self.assertRaises(FileExistsError):
                MOD.write_fresh(output, {})


if __name__ == "__main__":
    unittest.main()
