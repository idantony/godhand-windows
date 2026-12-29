import hashlib
import copy
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[2] / "tools/export-ordinary-input-tape.py"
SPEC = importlib.util.spec_from_file_location("ordinary_input_tape", SCRIPT)
tool = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(tool)


def controls():
    return dict(synthetic=False, focused=1, connected=1, analog_valid=1,
                digital=0, wire=[128] * 4, axes=[0] * 4, held=0, pressed=0, released=0)


class OrdinaryInputTape(unittest.TestCase):
    def close_tail_window(self, root, observed=2, extra=1):
        manifest, record = self.recorded_window(root)
        template = json.loads((root/'stderr.log').read_text().split(' ', 1)[1])
        rows = []
        for tick in range(1, observed + extra + 1):
            row = copy.deepcopy(template)
            row.update(tick=tick, host_phase=0, frontier='00000000',
                       scene_serial=tick, scene_presents=tick)
            rows.append(row)
        terminal = dict(ticks=len(rows), frontier='00000000', synthetic_input=False,
                        hidden=False, prefix_mode=False, exit_code=0, scene_frames_presented=len(rows),
                        host_phase=0, host_error=0, subsystem_error=0, renderer_error=0,
                        world_gpu_error=0, effect_post_error=0, window_error=4)
        record.update(returncode=0, trace_rows=observed, normal_close_posted=True,
                      close_reason='route-owned-WM_CLOSE', pid=100, hwnd=200,
                      visible=True, child_token_is_elevated=0, desktop='private-test')
        common = dict(pid=100, hwnd=200, visible=True, desktop='private-test',
                      **{'class': 'GodHandNativeWindowHost'})
        record['events'] = [dict(message=message, key=90, trace_tick=1) for message in (256, 257)]
        record['window_owner_checks'] = [dict(common, reason='keyboard-post', phase=rows[0], **event)
                                         for event in record['events']]
        record['window_owner_checks'].append(dict(common, reason='route-close',
            trace_tick=observed, phase=rows[observed-1], message=None, key=None))
        self.sync_window(root, manifest, record, terminal, rows)
        return manifest, record, terminal, rows

    def sync_window(self, root, manifest, record, terminal, rows):
        (root/'stdout.log').write_text(json.dumps(terminal))
        (root/'stderr.log').write_text(''.join('NATIVE_INPUT '+json.dumps(row)+'\n' for row in rows))
        for name in ('stdout.log', 'stderr.log'):
            record[name+'_sha256'] = hashlib.sha256((root/name).read_bytes()).hexdigest()
        manifest.write_text(json.dumps(record))

    def test_normal_owned_close_exports_all_1757_observations_without_claiming_driver_saw_tail(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            manifest, _, _, _ = self.close_tail_window(root, observed=1756)
            result=tool.export(manifest,root/'export')
            self.assertEqual(result['ticks'],1757)
            self.assertEqual(result['driver_observed_ticks'],1756)
            self.assertEqual(result['normal_close_tail']['extra_ticks'],1)
            self.assertEqual(result['source_frontier'],'00000000')
            self.assertEqual(len((root/'export/input.txt').read_text().splitlines()),1757)

    def test_close_tail_rejects_missing_or_inconsistent_ownership_and_abnormal_exit(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            manifest, record, terminal, rows = self.close_tail_window(root)
            mutations = [
                lambda p,t,r: p.update(normal_close_posted=False),
                lambda p,t,r: p.update(close_reason='watchdog-WM_CLOSE'),
                lambda p,t,r: p.update(window_owner_checks=[]),
                lambda p,t,r: p['window_owner_checks'][-1].update(pid=101),
                lambda p,t,r: p['window_owner_checks'][-1].update(
                    phase=dict(p['window_owner_checks'][-1]['phase'],room=257)),
                lambda p,t,r: p['window_owner_checks'].append(copy.deepcopy(p['window_owner_checks'][-1])),
                lambda p,t,r: p.update(child_token_is_elevated=1),
                lambda p,t,r: p['events'][-1].update(trace_tick=2),
                lambda p,t,r: t.update(window_error=0),
                lambda p,t,r: t.update(host_error=1),
                lambda p,t,r: (t.update(exit_code=4),p.update(returncode=4)),
                lambda p,t,r: p.update(trace_rows=True),
                lambda p,t,r: p.update(returncode=False),
            ]
            for index,mutate in enumerate(mutations):
                with self.subTest(index=index):
                    p,t,r=copy.deepcopy((record,terminal,rows));mutate(p,t,r)
                    self.sync_window(root,manifest,p,t,r)
                    destination=root/f'rejected-{index}'
                    with self.assertRaises(ValueError):tool.export(manifest,destination)
                    self.assertFalse(destination.exists())

    def test_close_tail_rejects_active_input_port_changes_and_long_or_discontinuous_tails(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            manifest, record, terminal, rows = self.close_tail_window(root)
            mutations = [
                lambda p,t,r: r[-1]['input'].update(held=64,pressed=64,digital=64),
                lambda p,t,r: r[-1]['input'].update(wire=[129,128,128,128]),
                lambda p,t,r: r[-1]['input'].update(axes=[1,0,0,0]),
                lambda p,t,r: r[-1]['input'].update(focused=0),
                lambda p,t,r: r[-1]['input'].update(connected=0),
                lambda p,t,r: r[-2]['input'].update(held=64,digital=64),
                lambda p,t,r: r[-1].update(tick=4),
                lambda p,t,r: r[-1].update(host_phase=1),
            ]
            for index,mutate in enumerate(mutations):
                p,t,r=copy.deepcopy((record,terminal,rows));mutate(p,t,r)
                self.sync_window(root,manifest,p,t,r)
                with self.subTest(index=index), self.assertRaises(ValueError):
                    tool.export(manifest,root/f'rejected-{index}')
            manifest,_,_,_=self.close_tail_window(root,extra=2)
            with self.assertRaises(ValueError):tool.export(manifest,root/'long-tail')

    def recorded_window(self, root, card=None, existed=False):
        card = {} if card is None else card
        exe = root/'game.exe';exe.write_bytes(b'ordinary executable')
        terminal = dict(ticks=1, frontier='00160020', synthetic_input=False, hidden=False,
                        prefix_mode=False, exit_code=4, scene_frames_presented=1)
        row = dict(tick=1, host_phase=1, room=32, game_state=4, rng=[6, 7], scene_presents=1,
                   scene_serial=1, frontier=terminal['frontier'], input=controls(),
                   title=dict.fromkeys(('live', 'mode', 'phase', 'subphase', 'timer', 'selection'), 0),
                   card=dict.fromkeys(('phase', 'subphase', 'load_mode', 'load_phase', 'present_mask'), 0),
                   player=dict(hp=78, updates=9, state_entry=8, state=[1, 2, 3], position_bits=[4, 5, 6]))
        log=root/'stderr.log';log.write_text('NATIVE_INPUT '+json.dumps(row)+'\n')
        out=root/'stdout.log';out.write_text(json.dumps(terminal))
        record=dict(argv=[str(exe)],resource_root=str(root),returncode=4,trace_rows=1,
                    profile_existed_before=existed,profile_before=card,profile_after=card)
        for path,key in ((exe,'exe'),(log,'stderr.log'),(out,'stdout.log')):
            record[key+'_sha256']=hashlib.sha256(path.read_bytes()).hexdigest()
        manifest=root/'process.json';manifest.write_text(json.dumps(record))
        return manifest,record

    def test_silent_export_requires_both_reports_and_preserves_recording(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest, record, terminal, rows = self.close_tail_window(root)
            with self.assertRaisesRegex(ValueError, "test mute"):
                tool.export(manifest, root/'legacy', require_muted=True)
            record.update(muted=True, environment_overrides={'GODHAND_TEST_MUTED': '1'})
            terminal['muted'] = True
            self.sync_window(root, manifest, record, terminal, rows)
            silent = tool.export(manifest, root/'silent', require_muted=True)
            self.assertEqual(silent, tool.export(manifest, root/'derived'))
            for i, (override, driver, reported) in enumerate([
                    ('1', True, False), ('1', False, True), ('1', True, 1),
                    ('1', None, True), ('0', True, True), (True, True, True)]):
                with self.subTest(override=override, driver=driver, reported=reported):
                    record.update(muted=driver, environment_overrides={'GODHAND_TEST_MUTED': override})
                    terminal['muted'] = reported
                    self.sync_window(root, manifest, record, terminal, rows)
                    dest = root/f'reject-{i}'
                    with self.assertRaisesRegex(ValueError, "test mute"):
                        tool.export(manifest, dest)
                    self.assertFalse(dest.exists())

    def test_nonempty_unchanged_card_metadata_is_preserved_exactly(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            card={}
            for name,data in {'system.bin':b'system\x00\xff','slot.bin':b'nonempty save'}.items():
                path=root/'saves'/'slot0'/name;path.parent.mkdir(parents=True,exist_ok=True)
                path.write_bytes(data);card[name]=hashlib.sha256(data).hexdigest()
            manifest,_=self.recorded_window(root,card,True)
            exported=tool.export(manifest,root/'export')
            self.assertEqual(exported['card_files'],card)
            self.assertEqual(json.loads((root/'export/source.json').read_text())['card_files'],card)
            self.assertEqual(exported['source_frontier'],'00160020')
            for name,digest in card.items():
                self.assertEqual(hashlib.sha256((root/'saves'/'slot0'/name).read_bytes()).hexdigest(),digest)

    def test_old_empty_card_manifest_stays_compatible(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            for existed in (False,True):
                manifest,_=self.recorded_window(root,{},existed)
                record=tool.export(manifest,root/('existed' if existed else 'new'))
                self.assertNotIn('card_files',record)
                self.assertNotIn('driver_observed_ticks',record)
                self.assertNotIn('normal_close_tail',record)
                self.assertEqual((root/('existed' if existed else 'new')/'window-port.txt').read_text(),'0 1 1\n')

    def test_changed_missing_or_unproven_nonempty_card_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);card={'slot.bin':hashlib.sha256(b'save').hexdigest()}
            manifest,record=self.recorded_window(root,card,True)
            cases=[dict(profile_after={}),dict(profile_after={'slot.bin':'0'*64}),
                   dict(profile_existed_before=False),dict(profile_existed_before=1),
                   dict(profile_before={'slot.bin':'bad'},profile_after={'slot.bin':'bad'})]
            for index,change in enumerate(cases):
                with self.subTest(change=change):
                    manifest.write_text(json.dumps(dict(record,**change)))
                    destination=root/f'bad-{index}'
                    with self.assertRaisesRegex(ValueError,'unchanged card'):
                        tool.export(manifest,destination)
                    self.assertFalse(destination.exists())
            for key in ('profile_before','profile_after','profile_existed_before'):
                with self.subTest(missing=key):
                    missing=dict(record);del missing[key];manifest.write_text(json.dumps(missing))
                    destination=root/('missing-'+key)
                    with self.assertRaises((KeyError,ValueError)):
                        tool.export(manifest,destination)
                    self.assertFalse(destination.exists())

    def test_every_wire_byte_round_trips_through_axis_quantization(self):
        for wire in range(256):
            c = controls()
            c["wire"] = [wire, 255-wire, (wire+19) % 256, (wire+93) % 256]
            _, lx, ly, rx, ry, _, _, _ = tool.sample(c)
            self.assertEqual(c["wire"], [(rx+32768) >> 8, (min(32767, -ry)+32768) >> 8,
                                         (lx+32768) >> 8, (min(32767, -ly)+32768) >> 8])

    def test_physical_buttons_and_digital_triggers(self):
        # Raw button bits, in ascending order, map to the default adapter's XInput values.
        expected = [0, 0, 256, 512, 32768, 8192, 4096, 16384,
                    32, 64, 128, 16, 1, 8, 2, 4]
        for i, buttons in enumerate(expected):
            c = dict(controls(), digital=1 << i)
            out = tool.sample(c)
            self.assertEqual((out[0], out[5], out[6]), (buttons, 255*(i == 0), 255*(i == 1)))

    def test_capture_fails_closed_on_incomplete_input(self):
        for changes in (dict(wire=[0]*3), dict(digital=True), dict(connected=2), dict(synthetic=True),
                        dict(focused=0, digital=64), dict(connected=0, wire=[0]*4)):
            with self.assertRaises(ValueError):
                tool.sample(dict(controls(), **changes))
        c = controls()
        del c["wire"]
        with self.assertRaisesRegex(ValueError, "predates"):
            tool.sample(c)

    def test_window_with_an_actual_frontier_can_be_exported_and_pinned(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            c = dict(controls(), focused=0)
            end = dict(ticks=1, frontier="002CBF78", synthetic_input=False, hidden=False,
                       prefix_mode=False, exit_code=4, scene_frames_presented=0)
            row = dict(tick=1, host_phase=1, room=256, game_state=4, rng=[6, 7], scene_presents=0,
                       scene_serial=5, frontier=end["frontier"], input=c,
                       title=dict.fromkeys(("live", "mode", "phase", "subphase", "timer", "selection"), 0),
                       card=dict.fromkeys(("phase", "subphase", "load_mode", "load_phase", "present_mask"), 0),
                       player=dict(hp=78, updates=9, state_entry=8, state=[1, 2, 3], position_bits=[4, 5, 6]))
            exe = root / "game.exe"
            exe.write_bytes(b"test")
            log = root / "stderr.log"
            log.write_bytes(("NATIVE_INPUT " + json.dumps(row) + "\n").encode("ascii"))
            stdout = root / "stdout.log"
            stdout.write_text(json.dumps(end), encoding="ascii")
            proc = dict(argv=[str(exe)], returncode=4, trace_rows=1,
                        profile_existed_before=False, profile_before={}, profile_after={})
            for path, key in ((exe, "exe"), (log, "stderr.log"), (stdout, "stdout.log")):
                proc[key + "_sha256"] = hashlib.sha256(path.read_bytes()).hexdigest()
            manifest = root / "process.json"
            manifest.write_text(json.dumps(proc), encoding="ascii")
            receipt = tool.export(manifest, root / "out")
            self.assertEqual(receipt["source_frontier"], end["frontier"])
            pair = (root / "out/comparison-reference.log").read_text().splitlines()
            self.assertEqual((root / "out/window-port.txt").read_text(), "0 0 1\n")
            self.assertEqual(pair[0], "QA_R200_APPLIED 0 0 0 0 0 0 0 0 1")
            state = json.loads(pair[1].split(" ", 1)[1])
            self.assertEqual(state["player"], [78, 9, 8, 1, 2, 3])
            self.assertEqual(state["rng"], [6, 7])
            log.write_bytes(b"changed")
            with self.assertRaisesRegex(ValueError, "SHA-256"):
                tool.export(manifest, root / "tampered")
            self.assertFalse((root / "tampered").exists())
