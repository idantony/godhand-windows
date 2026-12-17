import hashlib
import json
from pathlib import Path
from runpy import run_path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[2]
TOOL = run_path(str(ROOT / "tools/export-startup-capture.py"))
FRAME_PIXELS = TOOL["WIDTH"] * TOOL["HEIGHT"]


class StartupCaptureTests(unittest.TestCase):
    def setUp(self):
        self.scratch = TemporaryDirectory()
        self.addCleanup(self.scratch.cleanup)
        self.directory = Path(self.scratch.name)
        self.receipt = self.directory / "verification.json"
        self.output = self.directory / "preview.png"

    def raw_frame(self, name, color):
        path = self.directory / name
        pixels = bytes(color) * FRAME_PIXELS
        path.write_bytes(pixels)
        return path, hashlib.sha256(pixels).hexdigest()

    def load_receipt(self, proof):
        self.receipt.write_text(json.dumps(proof), encoding="utf-8")

    def test_late_replay_exports_the_latest_presented_capture(self):
        _, actual = self.raw_frame("native.12.rgba", (50, 20, 10, 255))
        _, queued = self.raw_frame("native.13.rgba", (100, 30, 10, 255))
        self.load_receipt({
            "actual_presented": [{"scene": "12"}],
            "files": {"native.12.rgba": actual, "native.13.rgba": queued},
        })
        serial, digest = TOOL["export"](self.receipt, self.output, "composite", None)
        self.assertEqual(serial, 12)
        self.assertEqual(hashlib.sha256(self.output.read_bytes()).hexdigest(), digest)
        self.assertTrue(self.output.read_bytes().startswith(b"\x89PNG\r\n\x1a\n"))
        with self.assertRaisesRegex(ValueError, "No matching presented capture"):
            TOOL["export"](self.receipt, self.output, "composite", 13)

    def test_late_replay_preserves_capture_hash_validation(self):
        self.raw_frame("native.12.rgba.world.rgba", (50, 20, 10, 255))
        self.load_receipt({
            "actual_presented": [{"scene": 12}],
            "files": {"native.12.rgba.world.rgba": "0" * 64},
        })
        with self.assertRaisesRegex(ValueError, "SHA-256 differs"):
            TOOL["export"](self.receipt, self.output, "world", 12)
        self.assertFalse(self.output.exists())

    def test_device_receipt_selects_first_unnumbered_frame_and_latest_world(self):
        _, first = self.raw_frame("screen.rgba", (13, 15, 17, 1))
        _, world = self.raw_frame("screen.scene-72.rgba.world.rgba", (19, 21, 23, 2))
        _, first_world = self.raw_frame("screen.rgba.world.rgba", (0, 0, 0, 0))
        self.load_receipt({"status": "verified-device-replay", "captured_presentations": [71, 72],
                           "capture_files": {"screen.rgba": first, "screen.rgba.world.rgba": first_world,
                                             "screen.scene-72.rgba.world.rgba": world}})
        serial, _ = TOOL["export"](self.receipt, self.output, "composite", 71)
        self.assertEqual(serial, 71)
        serial, _ = TOOL["export"](self.receipt, self.directory / "world.png", "world", None)
        self.assertEqual(serial, 72)
        with self.assertRaisesRegex(ValueError, "No matching presented capture"):
            TOOL["export"](self.receipt, self.output, "world", 73)

    def test_device_capture_basename_matches_the_recorded_command(self):
        frame, digest = self.raw_frame("scene.rgba", (30, 20, 10, 255))
        proof = {"status": "verified-device-replay", "captured_presentations": [81],
                 "capture_basename": "scene", "capture_files": {frame.name: digest}}
        self.load_receipt(proof)
        serial, _ = TOOL["export"](self.receipt, self.output, "composite", 81)
        self.assertEqual(serial, 81)
        for invalid in ("..", "../scene", "C:/outside"):
            self.load_receipt(dict(proof, capture_basename=invalid))
            with self.assertRaisesRegex(ValueError, "Invalid capture basename"):
                TOOL["export"](self.receipt, self.directory / "unsafe.png", "composite", 81)

    def test_original_startup_receipt_preserves_explicit_selection(self):
        path, digest = self.raw_frame("candidate.rgba", (50, 20, 10, 255))
        self.load_receipt({
            "tool": "record-startup-frontier",
            "schema": 1,
            "captures": [{"scene_serial": 11, "presented": True,
                          "composite": {"path": str(path), "sha256": digest}}],
        })
        serial, _ = TOOL["export"](self.receipt, self.output, "composite", 11)
        self.assertEqual(serial, 11)


    def tail_receipt(self, captured=621):
        module=run_path(str(ROOT/'tools/qa_draw_skip.py'))
        rows=[('QA_DRAW_PRESENT ',dict(tick=799,scene=600,ordinal=1)),
              ('QA_DRAW_SKIP ',dict(tick=800,scene=601,ordinal=1,last_presented_scene=600)),
              ('QA_DRAW_SKIP ',dict(tick=801,scene=602,ordinal=2,last_presented_scene=600))]
        rows += [('QA_DRAW_PRESENT ',dict(tick=t,scene=t-199,ordinal=t-800)) for t in range(802,821)]
        rows += [('QA_DRAW_SKIP_END ',dict(first=800,end_exclusive=802,skipped=2,presented=20))]
        lines=[tag+json.dumps(row)+'\n' for tag,row in rows]
        trace=''.join(lines).encode();(self.directory/'stderr.log').write_bytes(trace)
        _,sha=self.raw_frame('screen.rgba',(100,50,20,255))
        draw=module['verify'](lines,(800,802),820,20)
        proof=dict(status='verified-device-tail-replay',draw_skip=draw,terminal=dict(tick=820),
                   scene_frames_presented=20,trace_sha256=hashlib.sha256(trace).hexdigest(),
                   captured_presentations=[captured],capture_files={'screen.rgba':sha})
        if captured==621:proof['tail_capture_presentations']=module['verify_captures'](lines,draw,[captured])
        return proof

    def test_verified_tail_export_is_bound_to_actual_resumed_scene(self):
        self.load_receipt(self.tail_receipt())
        serial,_=TOOL['export'](self.receipt,self.output,'composite',621)
        self.assertEqual(serial,621)

    def test_prefix_only_tail_capture_and_tick_as_scene_are_rejected(self):
        for captured in [600,820]:
            with self.subTest(captured=captured):
                self.load_receipt(self.tail_receipt(captured))
                with self.assertRaises(ValueError):TOOL['export'](self.receipt,self.output,'composite',None)
                self.assertFalse(self.output.exists())

    def test_tail_export_rejects_changed_trace_and_claimed_present(self):
        for altered in ['trace','association']:
            with self.subTest(altered=altered):
                proof=self.tail_receipt()
                if altered=='trace':(self.directory/'stderr.log').write_bytes(b'changed')
                else:proof['tail_capture_presentations'][0]['scene']=620
                self.load_receipt(proof)
                with self.assertRaises(ValueError):TOOL['export'](self.receipt,self.output,'composite',621)

    def test_previously_recorded_mixed_status_tail_remains_readable(self):
        proof=self.tail_receipt();proof['status']='verified-device-replay';proof.pop('tail_capture_presentations')
        self.load_receipt(proof)
        self.assertEqual(TOOL['export'](self.receipt,self.output,'composite',621)[0],621)

    def test_tail_export_revalidates_native_nonpublication_witness(self):
        fixture=run_path(str(ROOT/'tests/tools/test_qa_draw_skip.py'))['DrawSkipTests']()
        rows=fixture.idle_rows();lines=[tag+json.dumps(row)+'\n' for tag,row in rows]
        module=run_path(str(ROOT/'tools/qa_draw_skip.py'));trace=''.join(lines).encode()
        (self.directory/'stderr.log').write_bytes(trace)
        _,sha=self.raw_frame('screen.rgba',(100,50,20,255))
        draw=module['verify'](lines,(800,802),820,19)
        proof=dict(status='verified-device-tail-replay',draw_skip=draw,terminal=dict(tick=820),scene_frames_presented=19,trace_sha256=hashlib.sha256(trace).hexdigest(),captured_presentations=[620],capture_files={'screen.rgba':sha},tail_capture_presentations=module['verify_captures'](lines,draw,[620]))
        self.load_receipt(proof)
        serial,_=TOOL['export'](self.receipt,self.output,'composite',620)
        self.assertEqual(serial,620)
        proof['draw_skip']['native_nonpublication'][0]['scene']+=1
        self.load_receipt(proof)
        with self.assertRaises(ValueError):TOOL['export'](self.receipt,self.output,'composite',620)

    def sparse_receipt(self):
        proof=self.tail_receipt();proof['capture_scenes']=[610,621];proof['captured_presentations']=[610,621]
        _,sha=self.raw_frame('screen.scene-621.rgba',(70,80,90,255));proof['capture_files']['screen.scene-621.rgba']=sha
        module=run_path(str(ROOT/'tools/qa_draw_skip.py'));lines=(self.directory/'stderr.log').read_text().splitlines()
        for scene in [610,621]:
            lines += ['QA_WORLD_CAPTURE '+json.dumps(dict(scene_serial=scene,world_bytes=512*448*4,presentation_tracking=True)),f'QA scene capture: frame{scene}, 512x448 rawRGBA',f'QA_CAPTURE_PRESENTED {scene}']
        trace=('\n'.join(lines)+'\n').encode();(self.directory/'stderr.log').write_bytes(trace);proof['trace_sha256']=hashlib.sha256(trace).hexdigest()
        proof['tail_capture_presentations']=module['verify_captures'](lines,proof['draw_skip'],[610,621],requested_scenes=[610,621])
        return proof
    def test_sparse_export_maps_each_actual_present_and_hash(self):
        proof=self.sparse_receipt();self.load_receipt(proof)
        self.assertEqual(TOOL['export'](self.receipt,self.output,'composite',610)[0],610)
        self.assertEqual(TOOL['export'](self.receipt,self.directory/'second.png','composite',621)[0],621)
        (self.directory/'screen.scene-621.rgba').write_bytes(b'changed')
        with self.assertRaises(ValueError):TOOL['export'](self.receipt,self.output,'composite',621)
    def test_export_ticks_maps_real_presentations_once_and_checks_hashes(self):
        proof = self.sparse_receipt()
        proof.update(capture_ticks=[809, 820], capture_tick_mapping=[
            dict(tick=809, scene=610), dict(tick=820, scene=621)])
        self.load_receipt(proof)
        dest = self.directory / 'frames'
        rows = TOOL['export_ticks'](self.receipt, dest, 'composite', [809, 820])
        self.assertEqual([(row['tick'], row['scene']) for row in rows], [(809, 610), (820, 621)])
        for row in rows:
            self.assertEqual(hashlib.sha256((dest / row['file']).read_bytes()).hexdigest(), row['sha256'])
        with self.assertRaises(FileExistsError):
            TOOL['export_ticks'](self.receipt, dest, 'composite', [820])
        (self.directory / 'screen.scene-621.rgba').write_bytes(b'changed')
        with self.assertRaises(ValueError):
            TOOL['export_ticks'](self.receipt, self.output, 'composite', [809, 820])
        self.assertFalse(self.output.exists())

    def test_export_ticks_refuses_guesses_and_relabelled_receipts(self):
        proof = self.sparse_receipt()
        self.load_receipt(proof)
        for ticks in ([], [True], [621], [808], [820, 809], [809, 809]):
            with self.subTest(ticks=ticks), self.assertRaises(ValueError):
                TOOL['export_ticks'](self.receipt, self.output, 'composite', ticks)
        proof.update(capture_ticks=[810, 820], capture_tick_mapping=[
            dict(tick=810, scene=610), dict(tick=820, scene=621)])
        self.load_receipt(proof)
        with self.assertRaisesRegex(ValueError, 'disagree'):
            TOOL['export_ticks'](self.receipt, self.output, 'composite', [810])
        self.assertFalse(self.output.exists())

    def test_sparse_plan_required_and_cannot_relabel_actual_presentations(self):
        for kind in ['missing','different','reverse']:
            proof=self.sparse_receipt()
            if kind=='missing':proof.pop('capture_scenes')
            elif kind=='different':proof['capture_scenes']=[610,620]
            else:proof['capture_scenes']=[621,610];proof['captured_presentations']=[621,610]
            self.load_receipt(proof)
            with self.assertRaises(ValueError):TOOL['export'](self.receipt,self.output,'composite',621)

    def test_sparse_full_replay_requires_real_capture_protocol_even_with_rehashed_trace(self):
        proof=self.sparse_receipt();proof['status']='verified-device-replay';proof.pop('draw_skip');proof.pop('tail_capture_presentations')
        self.load_receipt(proof)
        self.assertEqual(TOOL['export'](self.receipt,self.output,'composite',621)[0],621)
        trace=(self.directory/'stderr.log').read_bytes().replace(b'QA_CAPTURE_PRESENTED 621\n',b'')
        (self.directory/'stderr.log').write_bytes(trace);proof['trace_sha256']=hashlib.sha256(trace).hexdigest();self.load_receipt(proof)
        with self.assertRaises(ValueError):TOOL['export'](self.receipt,self.directory/'bad.png','composite',621)

    def full_receipt(self):
        lines, world, files = [], [], {}
        pad = dict(held=1, pressed=0, released=0, analog_valid=1, axes=[0]*4)
        for tick, scene, before in [(1, 0, 0), (2, 7, 0), (3, 7, 1), (4, 8, 1)]:
            state = dict(tick=tick, scene=scene, phase=0, input=[1, 0, 0, 1, 0, 0, 0, 0])
            sample = dict(tick=tick, scene_serial=scene, scene_presents=before, host_phase=0, input=pad)
            lines += [f"QA_R200_APPLIED {tick-1} 1 0 0 0 0 0 0 1", "NATIVE_INPUT " + json.dumps(sample),
                      "QA_NATIVE_STATE " + json.dumps(state)]
            if tick not in (2, 4):
                continue
            world.append(dict(scene_serial=scene, world_bytes=FRAME_PIXELS*4, presentation_tracking=True))
            present = dict(tick=tick, scene_serial=scene, scene_presents=before+1, world_bytes=FRAME_PIXELS*4)
            lines += ["QA_WORLD_CAPTURE " + json.dumps(world[-1]),
                      f"QA scene capture: frame{scene}, 512x448 rawRGBA",
                      "QA_SCENE_PRESENT_WORLD " + json.dumps(present), f"QA_CAPTURE_PRESENTED {scene}"]
            base = 'screen.rgba' if tick == 2 else f'screen.scene-{scene}.rgba'
            for suffix in ('', '.world.rgba'):
                files[base+suffix] = self.raw_frame(base+suffix, (tick, scene, len(suffix), 255))[1]
        proof = dict(status='verified-device-replay', raw_samples=4, compared_gameplay_states=3,
                     terminal=state, scene_offset=0, scene_frames_presented=2, world_captures=world,
                     capture_sizes=[[7, 512, 448], [8, 512, 448]], captured_presentations=[7, 8],
                     capture_scenes=[7, 8], capture_files=files, capture_ticks=[2, 4],
                     capture_tick_mapping=[dict(tick=2, scene=7), dict(tick=4, scene=8)])
        self.full_trace(proof, lines)
        return proof, lines

    def test_review_ranks_world_only_but_validates_both_planes(self):
        review = run_path(str(ROOT / 'tools/review-device-captures.py'))['review']
        proof, _ = self.full_receipt()
        receipt = self.directory / 'paired-replay.json'
        world = self.directory / 'screen.rgba.world.rgba'
        data = bytes([1, 2, 3, 255, 7, 2, 3, 255]) * (FRAME_PIXELS // 2)
        world.write_bytes(data)
        proof['capture_files'][world.name] = hashlib.sha256(data).hexdigest()
        second = self.directory / 'screen.scene-8.rgba.world.rgba'
        data = bytes([1, 2, 3, 0, 1, 2, 3, 255]) * (FRAME_PIXELS // 2)
        second.write_bytes(data)
        proof['capture_files'][second.name] = hashlib.sha256(data).hexdigest()
        receipt.write_text(json.dumps(proof))
        result = review(self.directory, 1)
        self.assertEqual(result['checked_pairs'], 2)
        self.assertEqual(result['fewest_colors'], result['most_flat_samples'])
        self.assertEqual(result['fewest_colors'], [dict(scene=8, world_colors=1,
                         flat_samples=896, composite_differs=True)])
        for name in ('screen.rgba', 'screen.rgba.world.rgba', 'stderr.log'):
            path = self.directory / name
            saved = path.read_bytes()
            path.write_bytes(bytes(len(saved)))
            with self.assertRaises(ValueError):
                review(self.directory, 1)
            path.write_bytes(saved)
        proof.pop('capture_scenes')
        receipt.write_text(json.dumps(proof))
        self.assertEqual(review(self.directory, 1), result)
        proof['capture_scenes'] = [7, 9]
        receipt.write_text(json.dumps(proof))
        with self.assertRaises(ValueError):
            review(self.directory)

    def full_trace(self, proof, lines):
        trace = ('\n'.join(lines)+'\n').encode()
        (self.directory/'stderr.log').write_bytes(trace)
        proof['trace_sha256'] = hashlib.sha256(trace).hexdigest()
        self.load_receipt(proof)

    def test_full_ticks_export_sparse_including_final_present(self):
        self.full_receipt()
        for layer, ticks in [('composite', [2, 4]), ('world', [4])]:
            dest = self.directory/layer
            rows = TOOL['export_ticks'](self.receipt, dest, layer, ticks)
            self.assertEqual([r['tick'] for r in rows], ticks)
            for row in rows:
                scene = {2: 7, 4: 8}[row['tick']]
                self.assertEqual(row['scene'], scene)
                single = self.directory/f'{layer}-{scene}.png'
                TOOL['export'](self.receipt, single, layer, scene)
                self.assertEqual((dest/row['file']).read_bytes(), single.read_bytes())

    def test_full_ticks_reject_relabelled_plan_or_unauthenticated_pixels(self):
        for case in ('mapping', 'range', 'plan', 'unplanned', 'summary', 'trace', 'pixels', 'tail'):
            proof, lines = self.full_receipt()
            if case == 'mapping':
                proof['capture_tick_mapping'][0]['tick'] = proof['capture_ticks'][0] = 3
            elif case == 'range':
                proof['compared_gameplay_states'] = 2
            elif case == 'plan':
                proof.pop('capture_ticks')
            elif case == 'summary':
                proof['scene_frames_presented'] = 3
            elif case == 'trace':
                (self.directory/'stderr.log').write_bytes(b'changed')
            elif case == 'pixels':
                (self.directory/'screen.scene-8.rgba').write_bytes(b'changed')
            elif case == 'tail':
                proof['tail_capture_presentations'] = []
            self.load_receipt(proof)
            ticks = {'unplanned': [3], 'mapping': [3, 4]}.get(case, [2, 4])
            with self.subTest(case=case), self.assertRaises(ValueError):
                TOOL['export_ticks'](self.receipt, self.output, 'composite', ticks)
            self.assertFalse(self.output.exists())

    def test_full_ticks_recheck_trace_even_if_rehashed(self):
        proof, lines = self.full_receipt()
        # Attempt to invalidate even a capture omitted from the output subset.
        for index, old, new in [(3, 'APPLIED 1', 'APPLIED 2'), (4, '"tick": 2', '"tick": 3'),
                                (4, '"held": 1', '"held": 0'), (5, '"scene": 7', '"scene": 6'),
                                (5, '"phase": 0', '"phase": 1'), (8, '"tick": 2', '"tick": 3'),
                                (8, '"scene_serial": 7', '"scene_serial": 8'),
                                (8, '"scene_presents": 1', '"scene_presents": 2'),
                                (8, '"world_bytes": 917504', '"world_bytes": 0'),
                                (11, '"scene_presents": 1', '"scene_presents": 0')]:
            self.assertIn(old, lines[index])
            changed = lines.copy()
            changed[index] = changed[index].replace(old, new)
            self.full_trace(proof, changed)
            with self.subTest(change=(index, new)), self.assertRaises(ValueError):
                TOOL['export_ticks'](self.receipt, self.output, 'composite', [4])
        for changed in (lines[:8]+lines[9:], lines[:9]+lines[10:13]+[lines[9]]+lines[13:],
                        lines+['QA_DRAW_SKIP_END {}']):
            self.full_trace(proof, changed)
            with self.assertRaises(ValueError):
                TOOL['export_ticks'](self.receipt, self.output, 'composite', [4])
        self.assertFalse(self.output.exists())

    def test_reader_reuses_sparse_snapshot_but_rechecks_pixel_bytes(self):
        proof=self.sparse_receipt()
        for name,sha in list(proof['capture_files'].items()):
            if name.endswith('.world.rgba'):continue
            path=self.directory/(name+'.world.rgba');path.write_bytes((self.directory/name).read_bytes());proof['capture_files'][path.name]=sha
        original=Path.read_bytes;reads=[]
        def tracked(path):
            if path.name=='stderr.log':reads.append(path)
            return original(path)
        policy=TOOL['_capture_scenes_module']()
        with patch.object(Path,'read_bytes',tracked),patch.object(policy,'verify_evidence',wraps=policy.verify_evidence) as verify:
            reader=TOOL['DeviceReplayReader'](proof,self.directory)
            for scene in [610,621]:
                for layer in ['world','composite']:self.assertEqual(reader.capture(layer,scene)[0],scene)
        self.assertEqual(len(reads),1);self.assertEqual(verify.call_count,1)
        proof['capture_files']['screen.rgba']='0'*64 # Caller metadata cannot alter the validated snapshot.
        self.assertEqual(reader.capture('composite',610)[0],610)
        (self.directory/'screen.rgba.world.rgba').write_bytes(b'changed')
        with self.assertRaises(ValueError):reader.capture('world',610)
    def test_compatibility_api_validates_each_new_recording_snapshot(self):
        proof=self.sparse_receipt()
        self.assertEqual(TOOL['device_replay_capture'](proof,self.directory,'composite',621)[0],621)
        (self.directory/'stderr.log').write_bytes(b'changed')
        with self.assertRaises(ValueError):TOOL['device_replay_capture'](proof,self.directory,'composite',621)

if __name__ == "__main__":
    unittest.main()
