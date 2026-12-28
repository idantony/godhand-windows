import hashlib
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch
if __package__:
    from .environment_test_support import isolated_environment
else:
    from environment_test_support import isolated_environment


SPEC = importlib.util.spec_from_file_location('ordinary_cpu', Path(__file__).resolve().parents[2] /
                                            'tools/replay-ordinary-input-cpu.py')
tool = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(tool)


class OrdinaryReplay(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.original = self.root / 'ordinary'
        self.original.mkdir()
        self.main = self.root / 'native'
        self.main.mkdir()
        self.game = self.main / 'game.exe'
        self.game.write_bytes(b'ordinary executable fixture')
        controls = dict(synthetic=False, focused=1, connected=1, analog_valid=1,
                        digital=0, wire=[128]*4, axes=[0]*4, held=0, pressed=0, released=0)
        rows = []
        for tick in range(1, 4):
            rows.append(dict(tick=tick, host_phase=1 if tick == 3 else 0, room=256,
                game_state=4, rng=[6, tick], scene_presents=tick, scene_serial=tick,
                frontier='002CBF78' if tick == 3 else '00000000', input=controls,
                title=dict.fromkeys(('live', 'mode', 'phase', 'subphase', 'timer', 'selection'), 0),
                card=dict.fromkeys(('phase', 'subphase', 'load_mode', 'load_phase', 'present_mask'), 0),
                player=dict(hp=78, updates=tick, state_entry=8, state=[1, 2, 3], position_bits=[4, 5, 6])))
        self.movie = 'QA_MOVIE0_READ_POLLS ' + json.dumps(list(range(91))) + '\n'
        (self.original / 'stderr.log').write_text(self.movie + ''.join('NATIVE_INPUT ' + json.dumps(row) + '\n' for row in rows))
        end = dict(ticks=3, frontier='002CBF78', synthetic_input=False, hidden=False,
                   prefix_mode=False, exit_code=4, scene_frames_presented=3)
        (self.original / 'stdout.log').write_text(json.dumps(end))
        process = dict(argv=[str(self.game)], resource_root=str(self.main), returncode=4, trace_rows=3,
                       profile_existed_before=False, profile_before={}, profile_after={})
        for file, key in ((self.game, 'exe'), (self.original/'stderr.log', 'stderr.log'),
                          (self.original/'stdout.log', 'stdout.log')):
            process[key+'_sha256'] = tool.cpu.digest(file)
        self.process = self.original / 'process.json'
        self.process.write_text(json.dumps(process))
        self.ref = self.root / 'export'
        tool.exporter.export(self.process, self.ref)
        self.cpu = self.root / 'cpu'
        self.cpu.mkdir()
        self.executable = self.cpu / Path(sys._base_executable).name
        # Use the actual Python binary as the authenticated child executable.
        self.executable = Path(sys._base_executable)
        for directory, target, exe in ((self.main, 'native', self.game),
                                        (self.cpu, 'startup-cpu-qa', self.executable)):
            report = dict(target=target, status='built', executable_sha256=tool.cpu.digest(exe),
                          source_sha256={'src/shared.c': 'abc'})
            (directory/'build-report.json').write_text(json.dumps(report))
            receipt = dict(target=target, returncode=0, report_fresh=True,
                           archived_executable=str(exe), executable_sha256=report['executable_sha256'],
                           report_sha256=tool.cpu.digest(directory/'build-report.json'))
            (directory/'receipt.json').write_text(json.dumps(receipt))
        # pinned_build requires the archive beside its receipt.
        self.cpu_archive = self.cpu / self.executable.name
        import shutil
        shutil.copyfile(self.executable, self.cpu_archive)
        self.snapshot = self.root/'snapshot.json'
        self.snapshot.write_text(json.dumps(dict(source_sha256={'src/shared.c': 'abc'})))
        self.iso, self.ffmpeg = self.root/'disc.iso', self.root/'ffmpeg.exe'
        self.iso.write_bytes(b'iso fixture'); self.ffmpeg.write_bytes(b'decoder fixture')
        (self.main/'game.iso').write_bytes(self.iso.read_bytes())
        (self.main/'ffmpeg.exe').write_bytes(self.ffmpeg.read_bytes())
        # Functional real-child fixtures use the production idle budget;
        # dedicated timeout checks below set their own short deadline.
        self.args = SimpleNamespace(reference=self.ref, cpu_receipt=self.cpu/'receipt.json',
            main_receipt=self.main/'receipt.json', snapshot=self.snapshot, iso=self.iso,
            ffmpeg=self.ffmpeg, destination=self.root/'result', idle_timeout=90, window_cadence=True)

    def use_nonempty_card(self, *, files=True):
        self.source_card = self.main/'saves'/'slot0'
        self.source_card.mkdir(parents=True)
        self.card_bytes = {'system.bin': b'system\x00\xff', 'slot.bin': b'actual save fixture',
                           'nested/metadata.bin': b'nonempty nested record'}
        if not files:
            self.card_bytes = {}
        for name, data in self.card_bytes.items():
            path = self.source_card/name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        (self.source_card/'empty-directory').mkdir()
        self.expected_card = {name: hashlib.sha256(data).hexdigest()
                              for name, data in self.card_bytes.items()}
        record = json.loads(self.process.read_text())
        record.update(profile_existed_before=True, profile_before=self.expected_card,
                      profile_after=self.expected_card)
        self.process.write_text(json.dumps(record))
        self.ref = self.root/'nonempty-export'
        tool.exporter.export(self.process, self.ref)
        self.args.reference = self.ref

    def launch(self, change=None, audio='', port_report='', child_action='', startup_delay=0):
        text = (self.ref/'comparison-reference.log').read_text()
        if change:
            text = change(text)
        fixture = self.root/'fixture.py'
        card = getattr(self, 'card_bytes', {})
        child_card_check = ('from pathlib import Path\np=Path(sys.argv[1])\nassert p.is_dir()\n'
                            + 'expected='+repr(card)+'\n'
                            + 'for name,data in expected.items():\n assert (p/name).read_bytes()==data\n')
        if hasattr(self, 'source_card'):
            child_card_check += ('source=Path('+repr(str(self.source_card))+')\n'
                'assert not p.samefile(source)\n'
                'for name in expected:\n assert not (p/name).samefile(source/name)\n'
                'assert (p/"empty-directory").is_dir()\n')
        fixture.write_text('import sys,os,time\n'+'time.sleep('+repr(startup_delay)+')\n'+child_card_check+'assert os.environ["GODHAND_TEST_VOLUME_PERCENT"]=="10"\n'
            'assert os.environ["GODHAND_QA_CPU_WINDOW_CADENCE"]=="1"\n'
            + ('assert "GODHAND_QA_SOUND_EXIT_TAPE" in os.environ\n' if audio else
               'assert "GODHAND_QA_SOUND_EXIT_TAPE" not in os.environ\n')
            + 'assert "GODHAND_QA_WINDOW_PORT_TAPE" in os.environ\n'
            + 'sys.stderr.write('+repr(text+self.movie+audio+(port_report if port_report is not None else '')+
              'QA_CPU_WINDOW_CADENCE {"numerator":30000,"denominator":1001,"ticks":3,"seconds":0.1}\n')+')\n'
            + child_action + '\n'
            + 'print('+repr(json.dumps(dict(ticks=3, frontier='00000000' if change else '002CBF78')))+')\n'
            'sys.exit('+('3' if change else '4')+')\n')
        popen = subprocess.Popen
        def start(cmd, **kwargs):
            self.assertEqual(cmd[5], '--raw-window-tape' if hasattr(self, 'source_card') else '--raw-new-game-tape')
            self.assertTrue(Path(cmd[3]).is_dir())
            if hasattr(self, 'source_card'):
                self.assertNotEqual(Path(cmd[3]).resolve(), self.source_card.resolve())
                for name, data in card.items():
                    self.assertEqual((Path(cmd[3])/name).read_bytes(), data)
                    self.assertFalse((Path(cmd[3])/name).samefile(self.source_card/name))
            else:
                self.assertEqual(list(Path(cmd[3]).iterdir()), [])
            self.assertEqual(Path(kwargs['env']['GODHAND_QA_MOVIE0_POLL_SCHEDULE']).read_text(),
                             ''.join(str(i)+'\n' for i in range(91)))
            return popen([str(self.executable), str(fixture), cmd[3]], **kwargs)
        with patch.object(tool.subprocess, 'Popen', side_effect=start):
            return tool.run(self.args)

    def test_enemy_window_verified_in_same_replay(self):
        self.args.observe_enemies = [2, 3]
        rows = ['QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}']
        for tick in (2, 3):
            common = dict(tick=tick, room=256, room_epoch=1)
            actor = dict(common, handle=4, kind=515, dependency=592, stamp=0,
                         hp=100 if tick == 2 else 97, yaw_bits=0, actor_flags=0,
                         cooldown_bits=0, state=[0, 35, 1], position_bits=[0, 0, 0])
            rows.append('NATIVE_ENEMY_STATE ' + json.dumps(actor))
            rows.append('NATIVE_ENEMY_ROSTER ' + json.dumps(
                dict(common, status=0, count=1, player_yaw_bits=0)))
        result = self.launch(port_report='\n'.join(rows) + '\n')
        self.assertEqual(result['status'], 'matched', result)
        self.assertEqual(result['comparison']['matched'], {'raw': 3, 'state': 3})
        observation = result['enemy_observation']
        self.assertTrue(observation['complete'])
        self.assertEqual((observation['observed_ticks'], observation['enemy_rows']), (2, 2))
        launch = json.loads((self.args.destination/'launch.json').read_text())
        self.assertEqual(launch['argv'][-3:], ['--observe-enemies', '2', '3'])
        self.assertEqual(launch['enemy_observation_requested']['first_tick'], 2)

    def test_missing_roster_fails_even_when_raw_and_state_match(self):
        self.args.observe_enemies = [1, 2]
        result = self.launch(port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
        self.assertEqual(result['comparison']['matched'], {'raw': 3, 'state': 3})
        self.assertEqual(result['status'], 'validation-failed')
        self.assertIn('missing enemy roster rows', result['errors'])

    def test_out_of_range_roster_fails_before_copying_profile(self):
        self.args.observe_enemies = [1, 4]
        with self.assertRaisesRegex(ValueError, 'outside replay tick limit'):
            self.launch()
        self.assertFalse(self.args.destination.exists())

    def test_real_child_strict_match_frontier_and_empty_card(self):
        with isolated_environment( {'GODHAND_QA_SOUND_EXIT_TAPE': 'another-case',
                                     'GODHAND_TEST_VOLUME_PERCENT': '99'}):
            result = self.launch(port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
        self.assertEqual(result['status'], 'matched')
        self.assertEqual(result['errors'], [])
        self.assertNotIn('enemy_observation', result)
        self.assertTrue(result['empty_card_directory_unchanged'])
        self.assertTrue(result['card_profile_unchanged'])
        self.assertEqual(result['card_files_after'], {})
        self.assertEqual(result['profile_identity_after'],
                         json.loads((self.args.destination/'launch.json').read_text())['profile_identity_before'])
        self.assertEqual(result['comparison']['matched'], {'raw': 3, 'state': 3})
        self.assertEqual(result['exit_reason'], 'native-frontier')

    def test_real_child_delayed_start_retains_full_functional_validation(self):
        # A real child may start slowly under a full native/Python gate.
        # This is not an idle-timeout test: all three input/state rows and
        # the actual movie/cadence/window-port readbacks must still match.
        result = self.launch(startup_delay=6,
            port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
        self.assertEqual(result['status'], 'matched', result)
        self.assertEqual(result['errors'], [])
        self.assertEqual(result['comparison']['matched'], {'raw': 3, 'state': 3})

    def test_explicit_short_idle_deadline_still_rejects_unstarted_child(self):
        self.args.idle_timeout = 0.05
        result = self.launch(startup_delay=1,
            port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
        self.assertEqual(result['status'], 'validation-failed')
        self.assertEqual(result['comparison']['live']['status'], 'pending')
        self.assertEqual(result['comparison']['matched'], {'raw': 0, 'state': 0})
        self.assertTrue(result['comparison']['live']['owned_child']['stopped_by_runner'])

    def test_existing_card_with_only_empty_directories_keeps_its_layout(self):
        self.use_nonempty_card(files=False)
        result = self.launch(port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
        self.assertEqual(result['status'], 'matched')
        self.assertTrue(result['card_profile_unchanged'])
        self.assertTrue((self.args.destination/'profile'/'empty-directory').is_dir())

    def test_real_child_mounts_independent_nonempty_card_copy(self):
        self.use_nonempty_card()
        result = self.launch(port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
        self.assertEqual(result['status'], 'matched')
        self.assertEqual(result['errors'], [])
        self.assertTrue(result['card_profile_unchanged'])
        self.assertEqual(result['card_files_after'], self.expected_card)
        self.assertNotIn('empty_card_directory_unchanged', result)
        launch = json.loads((self.args.destination/'launch.json').read_text())
        self.assertEqual(launch['profile_mount'], 'private-copy')
        self.assertEqual(launch['card_before'], self.expected_card)
        self.assertEqual(launch['argv'][5], '--raw-window-tape')
        for name, data in self.card_bytes.items():
            self.assertEqual((self.source_card/name).read_bytes(), data)
            self.assertEqual((self.args.destination/'profile'/name).read_bytes(), data)

    def test_real_child_card_copy_and_original_mutations_fail_independently(self):
        self.use_nonempty_card()
        for index, target in enumerate(('copy', 'original', 'missing-copy-file', 'extra-copy-file')):
            with self.subTest(target=target):
                self.args.destination = self.root/f'card-mutated-{index}'
                mounted = self.args.destination/'profile'
                path = self.source_card/'slot.bin' if target == 'original' else mounted/'slot.bin'
                action = ('from pathlib import Path\np=Path('+repr(str(path))+')\n'
                          + ('p.unlink()' if target == 'missing-copy-file' else
                             '(p.parent/"extra.bin").write_bytes(b"extra")' if target == 'extra-copy-file' else
                             'p.write_bytes(b"changed by real child")'))
                result = self.launch(child_action=action,
                    port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
                self.assertEqual(result['status'], 'validation-failed')
                self.assertFalse(result['card_profile_unchanged'])
                self.assertTrue(any('profile' in error for error in result['errors']))
                if target == 'original':
                    self.assertEqual((mounted/'slot.bin').read_bytes(), self.card_bytes['slot.bin'])
                    (self.source_card/'slot.bin').write_bytes(self.card_bytes['slot.bin'])
                else:
                    for name, data in self.card_bytes.items():
                        self.assertEqual((self.source_card/name).read_bytes(), data)

    def test_nonempty_card_missing_changed_and_extra_sources_fail_before_launch(self):
        self.use_nonempty_card()
        for index, target in enumerate(('missing', 'changed', 'extra')):
            with self.subTest(target=target):
                self.args.destination = self.root/f'source-bad-{index}'
                path = self.source_card/'slot.bin'
                if target == 'missing':
                    path.unlink()
                elif target == 'changed':
                    path.write_bytes(b'other save')
                else:
                    (self.source_card/'extra.bin').write_bytes(b'extra')
                with patch.object(tool.subprocess, 'Popen') as child:
                    with self.assertRaisesRegex(ValueError, 'recorded card differs'):
                        tool.run(self.args)
                    child.assert_not_called()
                self.assertFalse(self.args.destination.exists())
                path.write_bytes(self.card_bytes['slot.bin'])
                if target == 'extra':
                    (self.source_card/'extra.bin').unlink()

    def test_nonempty_card_reparse_entries_and_missing_directory_reject(self):
        self.use_nonempty_card()
        real_lstat = Path.lstat
        for victim in (self.source_card/'slot.bin', self.source_card/'nested',
                       self.source_card, self.source_card.parent):
            with self.subTest(reparse=str(victim)):
                def reparse(path, *args, **kwargs):
                    info = real_lstat(path, *args, **kwargs)
                    if path == victim:
                        return SimpleNamespace(st_mode=info.st_mode, st_file_attributes=0x400)
                    return info
                with patch.object(Path, 'lstat', reparse), patch.object(tool.subprocess, 'Popen') as child:
                    with self.assertRaisesRegex(ValueError, 'reparse point|link in card profile'):
                        tool.run(self.args)
                    child.assert_not_called()
                self.assertFalse(self.args.destination.exists())
        retired = self.source_card.with_name('retired-card')
        self.source_card.rename(retired)
        with patch.object(tool.subprocess, 'Popen') as child:
            with self.assertRaises(OSError):
                tool.run(self.args)
            child.assert_not_called()
        self.assertFalse(self.args.destination.exists())

    def test_nonempty_card_actual_symlink_rejected_before_copy(self):
        self.use_nonempty_card()
        victim = self.source_card/'slot.bin'
        outside = self.root/'outside-save.bin'
        outside.write_bytes(victim.read_bytes())
        victim.unlink()
        try:
            victim.symlink_to(outside)
        except OSError as error:
            self.skipTest('file symlink unavailable: '+str(error))
        with patch.object(tool.subprocess, 'Popen') as child:
            with self.assertRaisesRegex(ValueError, 'link in card profile'):
                tool.run(self.args)
            child.assert_not_called()
        self.assertEqual(outside.read_bytes(), self.card_bytes['slot.bin'])
        self.assertFalse(self.args.destination.exists())

    def test_only_terminal_changed_is_reported_with_first_difference(self):
        result = self.launch(lambda s: s.replace('"frontier": "002CBF78"', '"frontier": "00000000"'),
                             port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
        self.assertEqual(result['status'], 'old-terminal-changed')
        self.assertEqual(result['comparison']['first_difference']['tick'], 3)
        self.assertEqual(result['errors'], [])
        self.assertEqual(result['exit_reason'], 'tick-cap')

    def test_rng_scene_and_start_tick_are_not_ignored(self):
        baseline = self.ref/'comparison-reference.log'
        for before, after in [('"rng": [6, 1]', '"rng": [9, 1]'),
                              ('"scene": 1', '"scene": 9'), ('"tick": 1', '"tick": 2')]:
            replay = self.root/'changed.log'
            replay.write_text(baseline.read_text().replace(before, after))
            comparison, status = tool.compare(baseline, replay, '002CBF78')
            self.assertEqual(status, 'earlier-divergence')
            self.assertNotEqual(comparison['status'], 'matched')

    def test_export_tampering_and_source_mismatch_rejected_before_launch(self):
        self.snapshot.write_text(json.dumps(dict(source_sha256={'src/shared.c': 'wrong'})))
        with self.assertRaisesRegex(ValueError, 'frozen source'):
            tool.run(self.args)
        self.assertFalse(self.args.destination.exists())
        (self.ref/'input.txt').write_text('0 1 0 0 0 0 0 0 1\n')
        with self.assertRaisesRegex(ValueError, 'export differs'):
            tool.checked_export(self.ref)

    def test_real_wait_tape_requires_consumption_and_complete_count(self):
        row = dict(tick=1, epoch=1, room=32, next_room=256, state=5, phase=2,
                   bgm_ready=1, se_nodes=0, exposed_ready=1, raw_ready=1)
        wait = 'QA_SOUND_EXIT_WAIT '+json.dumps(row)+'\n'
        path = self.original/'stderr.log'
        path.write_text(wait+path.read_text())
        process = json.loads(self.process.read_text())
        process['stderr.log_sha256'] = tool.cpu.digest(path)
        self.process.write_text(json.dumps(process))
        self.ref = self.root/'wait-export'
        tool.exporter.export(self.process, self.ref)
        self.args.reference = self.ref
        end = 'QA_SOUND_EXIT_TAPE_END '+json.dumps(dict(enabled=1, expected=1, matched=1,
                extra=0, complete=1, extend=1))+'\n'
        result = self.launch(audio=wait+end, port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
        self.assertEqual(result['errors'], [])
        self.assertEqual(result['sound_exit_waits']['status'], 'matched')
        self.args.destination = self.root/'wait-not-consumed'
        result = self.launch(audio=wait)
        self.assertTrue(any('consumption' in error for error in result['errors']))
        self.args.destination = self.root/'wait-extra'
        row['tick'] = 2
        extra = 'QA_SOUND_EXIT_WAIT '+json.dumps(row)+'\n'
        result = self.launch(audio=wait+extra+end)
        self.assertTrue(any('poll count' in error for error in result['errors']))

    def test_window_port_readback_unique_ticks_and_transitions(self):
        original_export = tool.exporter.export
        def with_ports(process, destination):
            record = original_export(process, destination)
            path = destination/'window-port.txt'
            path.write_bytes(b'0 0 1\n1 1 1\n2 1 1\n')
            record['window-port.txt_sha256'] = tool.cpu.digest(path)
            (destination/'source.json').write_text(json.dumps(record))
            return record
        with patch.object(tool.exporter, 'export', side_effect=with_ports):
            self.ref = self.root/'port-export'
            with_ports(self.process, self.ref)
            self.args.reference = self.ref
            for index, (record, accepted) in enumerate([
                    ('QA_WINDOW_PORT_TAPE {"ticks":3,"changes":2}\n', True),
                    ('QA_WINDOW_PORT_TAPE {"ticks":2,"changes":2}\n', False),
                    ('QA_WINDOW_PORT_TAPE {"ticks":3,"changes":1}\n', False),
                    ('QA_WINDOW_PORT_TAPE {"ticks":3,"changes":2}\n'*2, False),
                    ('', False)]):
                self.args.destination = self.root/f'port-result-{index}'
                result = self.launch(port_report=record)
                self.assertEqual(result['errors'] == [], accepted)
            (self.ref/'window-port.txt').write_bytes(b'0 1 1\n1 1 1\n2 1 1\n')
            with self.assertRaisesRegex(ValueError, 'export differs'):
                tool.checked_export(self.ref)

    def test_window_port_rows_reject_bad_index_value_and_tail(self):
        path = self.root/'window-port.txt'
        for data in (b'1 1 1\n', b'0 2 1\n', b'0 1 1', b'0 1 1\n1 1 1\n'):
            path.write_bytes(data)
            with self.assertRaises(ValueError):
                tool.window_ports(path, 1)

    def test_profile_requires_same_real_empty_directory(self):
        path = self.root/'profile'
        path.mkdir()
        initial = tool.empty_profile_identity(path)
        (path/'slot').write_bytes(b'changed')
        with self.assertRaisesRegex(ValueError, 'remain empty'):
            tool.empty_profile_identity(path)
        (path/'slot').unlink()
        path.rename(self.root/'original-profile')
        path.mkdir()
        self.assertNotEqual(initial, tool.empty_profile_identity(path))
        path.rmdir()
        with self.assertRaises(OSError):
            tool.empty_profile_identity(path)
        path.write_bytes(b'not a directory')
        with self.assertRaisesRegex(ValueError, 'real directory'):
            tool.empty_profile_identity(path)
        with patch.object(Path, 'lstat', return_value=SimpleNamespace(
                st_mode=0o40755, st_file_attributes=0x400, st_dev=1, st_ino=2)):
            with self.assertRaisesRegex(ValueError, 'reparse point'):
                tool.empty_profile_identity(path)

    def test_child_cannot_replace_or_write_mounted_empty_profile(self):
        for index, action in enumerate(('write', 'replace')):
            self.args.destination = self.root/f'profile-changed-{index}'
            profile = str(self.args.destination/'profile')
            code = ('from pathlib import Path\np=Path('+repr(profile)+')\n' +
                    ('(p/"save").write_bytes(b"changed")' if action == 'write' else
                     'p.rename(p.with_name("retired-profile"))\np.mkdir()'))
            result = self.launch(child_action=code,
                                 port_report='QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n')
            self.assertEqual(result['status'], 'validation-failed')
            self.assertFalse(result['empty_card_directory_unchanged'])
            self.assertTrue(any('profile' in error for error in result['errors']))

    def test_resource_swap_ambiguity_and_recorded_root_rejected(self):
        process = json.loads(self.process.read_text())
        for path, role in ((self.iso, 'iso'), (self.ffmpeg, 'ffmpeg')):
            before = path.read_bytes()
            path.write_bytes(b'other resource')
            with self.assertRaisesRegex(ValueError, 'CPU '+role+' differs'):
                tool.bind_resources(process, self.iso, self.ffmpeg)
            path.write_bytes(before)
        extra = self.main/'other.ISO'
        extra.write_bytes(b'other disc')
        with self.assertRaisesRegex(ValueError, 'ambiguous'):
            tool.bind_resources(process, self.iso, self.ffmpeg)
        extra.unlink()
        with self.assertRaisesRegex(ValueError, 'resource_root'):
            tool.bind_resources(dict(process, resource_root=str(self.root)), self.iso, self.ffmpeg)

    def test_portable_samefile_and_verified_copy(self):
        process = json.loads(self.process.read_text())
        binding = tool.bind_resources(process, self.main/'game.iso', self.main/'ffmpeg.exe')
        self.assertEqual(binding['selection']['layout'], 'portable')
        self.assertEqual([v['method'] for v in binding['files'].values()], ['samefile', 'samefile'])
        binding = tool.bind_resources(process, self.iso, self.ffmpeg)
        self.assertEqual([v['method'] for v in binding['files'].values()], ['sha256-equal', 'sha256-equal'])

    def test_recorded_finite_wait_tracks_title_selection_per_window(self):
        log = self.root/'audio-checkpoint.log'
        def frame(tick, state, next_room):
            return 'NATIVE_INPUT ' + json.dumps(dict(tick=tick, room=32, game_state=state,
                                                     next_room=next_room)) + '\n'
        def wait(tick, room=32):
            return 'QA_SOUND_EXIT_WAIT ' + json.dumps(dict(tick=tick, epoch=1 if room==32 else 2,
                room=room, next_room=256, state=5, phase=2, bgm_ready=1, se_nodes=0,
                exposed_ready=1, raw_ready=1, accepted=1)) + '\n'
        for selected in (445, 446):
            rows = frame(selected-1,4,0) + frame(selected,4,256)
            exit_rows = ''.join(frame(selected+i,5,256) for i in (1,2,3))
            log.write_text(rows + exit_rows + wait(selected+3) + wait(selected+100,256))
            self.assertEqual(tool.recorded_finite_checkpoint(log),(selected,256))
            log.write_text(frame(selected-1,4,256) + frame(selected,4,256) + exit_rows + wait(selected+3))
            with self.assertRaisesRegex(ValueError, 'unique pre-exit'):
                tool.recorded_finite_checkpoint(log)
            log.write_text(rows + exit_rows + wait(selected+2) + wait(selected+3))
            with self.assertRaisesRegex(ValueError, 'single title audio poll'):
                tool.recorded_finite_checkpoint(log)

    def completed_load_trace(self, card=None, title=None):
        destination=0x101
        finished=dict(load_mode=1,load_phase=5,present_mask=1)
        if card is not None:
            finished.update(card)
        closed=dict(live=0)
        if title is not None:
            closed.update(title)
        rows=[]
        for tick in range(464,525):
            row=dict(tick=tick,room=32,next_room=0 if tick==464 else destination,
                     game_state=4 if tick<=521 else 5,
                     card=finished if tick>=521 else dict(load_mode=1,load_phase=4,present_mask=1),
                     title=closed if tick>=521 else dict(live=1))
            rows.append('NATIVE_INPUT '+json.dumps(row)+'\n')
        wait=dict(tick=524,epoch=1,room=32,next_room=destination,state=5,phase=2,
                  bgm_ready=1,se_nodes=0,exposed_ready=1,raw_ready=1,accepted=1)
        return ''.join(rows)+'QA_SOUND_EXIT_WAIT '+json.dumps(wait)+'\n'

    def test_completed_multiframe_card_load_uses_last_state4_before_teardown(self):
        log=self.root/'completed-load.log';log.write_text(self.completed_load_trace())
        self.assertEqual(tool.recorded_finite_checkpoint(log),(521,0x101))

    def test_card_load_can_close_the_title_at_the_release_poll(self):
        log = self.root/'late-close.log'
        trace = self.completed_load_trace().splitlines()
        frames = [json.loads(line.split(' ', 1)[1]) for line in trace[:-1]]
        for row in frames:
            tick = row['tick']
            phase = 3 if tick < 518 else 4 if tick == 518 else 5
            row['card'].update(load_phase=phase, present_mask=8)
            row['title'] = (dict(live=1, mode=3, phase=2) if tick < 524
                            else dict(live=0, mode=0, phase=0))

        def write(rows):
            log.write_text(''.join('NATIVE_INPUT ' + json.dumps(r) + '\n' for r in rows)
                           + trace[-1] + '\n')

        write(frames)
        self.assertEqual(tool.recorded_finite_checkpoint(log), (521, 0x101))
        for tick, field, change in [
                (518, 'card', dict(load_phase=3)), (519, 'card', dict(load_mode=0)),
                (521, 'card', dict(present_mask=0)), (522, 'card', dict(present_mask=1)),
                (523, 'title', dict(phase=1)), (524, 'title', dict(live=1))]:
            with self.subTest(tick=tick, change=change):
                bad = json.loads(json.dumps(frames))
                next(row for row in bad if row['tick'] == tick)[field].update(change)
                write(bad)
                with self.assertRaisesRegex(ValueError, 'unique pre-exit'):
                    tool.recorded_finite_checkpoint(log)

    def test_incomplete_multiframe_card_load_does_not_relax_newgame_uniqueness(self):
        log=self.root/'incomplete-load.log'
        for card,title in [(dict(load_mode=0),None),(dict(load_phase=4),None),
                           (dict(present_mask=0),None),(None,dict(live=1))]:
            with self.subTest(card=card,title=title):
                log.write_text(self.completed_load_trace(card,title))
                with self.assertRaisesRegex(ValueError,'unique pre-exit'):
                    tool.recorded_finite_checkpoint(log)
        # A completed record before/after the boundary does not authorize an
        # unfinished final state4. Evidence must belong to that exact frame.
        rows=self.completed_load_trace().splitlines()
        for index,line in enumerate(rows):
            if not line.startswith('NATIVE_INPUT '):
                continue
            row=json.loads(line.split(' ',1)[1])
            if row['tick']==520:
                row.update(card=dict(load_mode=1,load_phase=5,present_mask=1),title=dict(live=0))
            elif row['tick']==521:
                row['card']['load_phase']=4
            rows[index]='NATIVE_INPUT '+json.dumps(row)
        log.write_text('\n'.join(rows)+'\n')
        with self.assertRaisesRegex(ValueError,'unique pre-exit'):
            tool.recorded_finite_checkpoint(log)

    def test_verified_static_hashes_are_reused_only_until_the_file_changes(self):
        port = 'QA_WINDOW_PORT_TAPE {"ticks":3,"changes":0}\n'
        first = self.launch(port_report=port)
        self.assertEqual(first['status'], 'matched')
        # The portable and CPU resources are four separate files in this fixture.
        total = 2 * (self.iso.stat().st_size + self.ffmpeg.stat().st_size)
        self.assertEqual(first['static_hash_bytes_read'], total)
        self.args.static_reference = self.args.destination
        self.args.destination = self.root/'reuse'
        second = self.launch(port_report=port)
        self.assertEqual(second['status'], 'matched')
        reusable = sum(record['identity']['st_size'] for record in first['static_inputs'].values()
                       if record['change_time'] and record['identity']['st_dev'] and record['identity']['st_ino'])
        self.assertEqual(second['static_hash_bytes_read'], total - reusable)
        self.args.destination = self.root/'changed-disc'
        self.iso.write_bytes(b'new disc content')
        with self.assertRaisesRegex(ValueError, 'CPU iso differs'):
            self.launch(port_report=port)
        self.assertFalse((self.args.destination/'stdout.log').exists())
        launch = self.args.static_reference/'launch.json'
        launch.write_bytes(launch.read_bytes() + b' ')
        with self.assertRaisesRegex(ValueError, 'verified launch'):
            tool.verified_static_inputs(self.args.static_reference)

    def test_project_layout_and_decoder_ambiguity(self):
        project = self.root/'project'
        directory = project/'.work'/'builds'/'main'/'build'/'windows-native'
        directory.mkdir(parents=True)
        exe = directory/'game.exe'; exe.write_bytes(b'exe')
        (project/'game.iso').write_bytes(self.iso.read_bytes())
        decoder = project/'.tools'/'ffmpeg-one'/'bin'/'ffmpeg.exe'
        decoder.parent.mkdir(parents=True); decoder.write_bytes(self.ffmpeg.read_bytes())
        process = dict(argv=[str(exe)], resource_root=str(project))
        selected = tool.bind_resources(process, self.iso, self.ffmpeg)
        self.assertEqual(selected['selection']['layout'], 'project')
        second = project/'.tools'/'ffmpeg-two'/'bin'/'ffmpeg.exe'
        second.parent.mkdir(parents=True); second.write_bytes(b'other decoder')
        with self.assertRaisesRegex(ValueError, 'ambiguous'):
            tool.bind_resources(process, self.iso, self.ffmpeg)

    def test_portable_file_links_resolve_to_same_evidence(self):
        for name, target in (('game.iso', self.iso), ('ffmpeg.exe', self.ffmpeg)):
            path = self.main/name
            path.unlink()
            try:
                path.symlink_to(target)
            except OSError as error:
                self.skipTest('file links unavailable: '+str(error))
        process = json.loads(self.process.read_text())
        binding = tool.bind_resources(process, self.iso, self.ffmpeg)
        self.assertEqual([v['method'] for v in binding['files'].values()], ['samefile', 'samefile'])
        self.assertEqual(binding['files']['iso']['ordinary_resolved'], str(self.iso))

    def test_resource_resolution_requires_an_existing_target(self):
        with self.assertRaises(FileNotFoundError):
            tool.local_path(self.root/'missing.iso')


if __name__ == '__main__':
    unittest.main()


class FiniteTitleReadback(unittest.TestCase):
    def test_explicit_checkpoint(self):
        self.assertEqual(tool.finite_title_checkpoint(['445','0x100'],2115),(445,256))
        self.assertIsNone(tool.finite_title_checkpoint(None,2115))
        for value in (['0','256'],['445','32'],['2115','256'],['-1','256'],['445','65536']):
            with self.assertRaises(ValueError): tool.finite_title_checkpoint(value,2115)
        with self.assertRaises(ValueError): tool.finite_title_checkpoint(['445','256'],2115,True)

    def test_physical_readback_and_rejections(self):
        text='QA_REAL_FINITE_AUDIO_GATE tick=445 room=32 next=256 state=4 phase=0 sound_exit_begun=0\nQA_REAL_FINITE_AUDIO_WAIT tick=445 status=0 sources=5 pending=0 elapsed_ms=1875 timed_out=0 engine_nodes_before=5 engine_nodes_after=5\n'
        with tempfile.TemporaryDirectory() as d:
            log=Path(d)/'stderr.log';log.write_text(text)
            self.assertEqual(tool.finite_title_readback(log,(445,256))['wait']['pending'],0)
            for bad in ('',text+text,text.replace('pending=0 ',''),text.replace('pending=0','pending=0 pending=0'),text.replace('pending=0','pending=1'),text.replace('timed_out=0','timed_out=1'),text.replace('status=0','status=5'),text.replace('elapsed_ms=1875','elapsed_ms=3001'),text.replace('engine_nodes_after=5','engine_nodes_after=0'),text.replace('sources=5','sources=0'),text.replace('state=4','state=5')):
                log.write_text(bad)
                with self.assertRaises(ValueError): tool.finite_title_readback(log,(445,256))
