import copy
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]

def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    result = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(result)
    return result

helper = load("ordinary_lifecycle", ROOT/"tools/ordinary_window_report.py")
exporter = load("ordinary_export", ROOT/"tools/export-ordinary-input-tape.py")
fixtures = load("ordinary_export_fixtures", Path(__file__).with_name("test_export_ordinary_input_tape.py"))


class WindowReport(unittest.TestCase):
    def recording(self, root):
        case = fixtures.OrdinaryInputTape()
        manifest, proc, terminal, rows = case.close_tail_window(root, observed=4, extra=1)
        proc.update(route_trace_rows=2, trace_rows=5,
            route_outcome=dict(status="attack-lifecycle-unfinished", last_tick=2),
            ordinary_window_lifecycle=dict(schema=1, route_tick=2, close_observed_tick=4,
                terminal_ticks=5, route_status="attack-lifecycle-unfinished"))
        directory = root/"capture";directory.mkdir()
        metadata = dict(status="captured", source="swapchain-backbuffer-before-present",
            token=1, present_serial=4, width=1, height=1, format="RGBA8", bytes=4)
        raw = directory/"backbuffer-1.rgba";raw.write_bytes(b"RGBA")
        (directory/"request.txt").write_bytes(b"1\n")
        (directory/"backbuffer-1.json").write_text(json.dumps(metadata))
        proc["environment_overrides"] = dict(GODHAND_WINDOW_CAPTURE_DIR=str(directory))
        proc["backbuffer_capture"] = dict(metadata=metadata, path=str(raw),
            rgba_sha256=hashlib.sha256(raw.read_bytes()).hexdigest())
        lines = []
        for row in rows:
            lines.append("NATIVE_INPUT "+json.dumps(row))
            if row["tick"] == 3:
                lines.append("NATIVE_WINDOW_CAPTURE "+json.dumps({k:metadata[k] for k in
                    ("status","source","token","present_serial","width","height")}))
        (root/"stderr.log").write_text("\n".join(lines)+"\n")
        self.sync(manifest, proc)
        return manifest, proc, terminal, rows

    def sync(self, manifest, proc):
        for name in ("stdout.log","stderr.log"):
            proc[name+"_sha256"] = hashlib.sha256((manifest.parent/name).read_bytes()).hexdigest()
        manifest.write_text(json.dumps(proc))

    def test_capture_and_close_observations_all_exported_with_failed_route_preserved(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);manifest,proc,_,_=self.recording(root)
            result=exporter.export(manifest,root/"out")
            proof=result["ordinary_window_lifecycle"]
            self.assertEqual(result["ticks"],5)
            self.assertEqual(proof["capture"]["observation_ticks"],[3,4])
            self.assertEqual((proof["route_tick"],proof["close_observed_tick"],proof["terminal_ticks"]),(2,4,5))
            self.assertEqual(proof["route_status"],"attack-lifecycle-unfinished")
            self.assertEqual(len((root/"out/input.txt").read_text().splitlines()),5)

    def test_missing_witness_early_close_wrong_owner_and_rewritten_result_rejected(self):
        changes=[lambda p:p.pop("ordinary_window_lifecycle"),
            lambda p:p["ordinary_window_lifecycle"].update(close_observed_tick=2),
            lambda p:p["window_owner_checks"][-1].update(pid=999),
            lambda p:p["ordinary_window_lifecycle"].update(route_status="passed"),
            lambda p:p.update(returncode=4),lambda p:p.update(forced_cleanup=True)]
        for change in changes:
            with self.subTest(change=change), tempfile.TemporaryDirectory() as tmp:
                root=Path(tmp);manifest,proc,terminal,rows=self.recording(root);change(proc)
                self.sync(manifest,proc)
                with self.assertRaises((ValueError,KeyError)):
                    if "ordinary_window_lifecycle" not in proc:
                        helper.validate(proc,terminal,rows,root)
                    else:exporter.export(manifest,root/"out")
                self.assertFalse((root/"out").exists())

    def test_finalize_reads_every_exit_row_without_changing_route_result(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);_,proc,_,_=self.recording(root)
            proc["trace_rows"]=4
            outcome=copy.deepcopy(proc["route_outcome"])
            helper.finalize(proc,root,2,4)
            self.assertEqual(proc["trace_rows"],5)
            self.assertEqual(proc["route_trace_rows"],2)
            self.assertEqual(proc["route_outcome"],outcome)

    def test_image_ack_before_next_completed_input_is_not_ready_to_close(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);_,_,_,rows=self.recording(root)
            path=root/"stderr.log";lines=path.read_bytes().splitlines(keepends=True)
            marker=next(i for i,line in enumerate(lines) if line.startswith(b"NATIVE_WINDOW_CAPTURE "))
            path.write_bytes(b"".join(lines[:marker+1])+b'NATIVE_INPUT {"tick":4')
            self.assertIsNone(helper.capture_observations(path,1))
            path.write_bytes(b"".join(lines[:marker+2]))
            self.assertEqual(helper.capture_observations(path,1),rows[:4])
            self.assertIsNone(helper.capture_observations(path,2))

    def test_old_capture_receipt_cannot_claim_post_capture_observation(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);manifest,proc,_,_=self.recording(root)
            proc.pop("ordinary_window_lifecycle");proc.pop("route_trace_rows")
            proc["trace_rows"]=4
            self.sync(manifest,proc)
            with self.assertRaisesRegex(ValueError,"capture-time"):
                exporter.export(manifest,root/"out")

    def test_live_partial_line_is_not_a_final_observation(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);manifest,proc,_,rows=self.recording(root)
            with (root/"stderr.log").open("ab") as out:out.write(b'NATIVE_INPUT {"tick":6')
            self.assertEqual(helper.observe(root/"stderr.log"),rows)
            self.sync(manifest,proc)
            with self.assertRaises((ValueError,json.JSONDecodeError)):
                exporter.export(manifest,root/"out")

    def test_non_neutral_tail_and_tampered_capture_rejected(self):
        for fault in ("input","image"):
            with self.subTest(fault=fault),tempfile.TemporaryDirectory() as tmp:
                root=Path(tmp);manifest,proc,terminal,rows=self.recording(root)
                if fault=="input":
                    data=(root/"stderr.log").read_text();old=json.dumps(rows[-1]);rows[-1]["input"]["digital"]=1
                    (root/"stderr.log").write_text(data.replace(old,json.dumps(rows[-1])))
                else:(root/"capture/backbuffer-1.rgba").write_bytes(b"FAIL")
                self.sync(manifest,proc)
                with self.assertRaises(ValueError):exporter.export(manifest,root/"out")


if __name__ == "__main__":unittest.main()
