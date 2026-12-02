"""Shared ordinary/QA failure detail: real stderr, bounds, silence and state invariance."""
import json
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

PROJECT = Path(__file__).resolve().parents[2]


class NativePlayerTakeSummaryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.canonical = next((p for p in [PROJECT, *PROJECT.parents]
                              if (p / '.tools/zig-x86_64-windows-0.17.1/zig.exe').is_file()), None)
        if cls.canonical is None:
            raise unittest.SkipTest('Project Zig toolchain is not installed')
        # Snapshots/worktrees borrow .tools; keep their CRT/compiler cache shared.
        cls.canonical = (cls.canonical / '.tools').resolve().parent
        scratch = cls.canonical / '.work/tool-tests'
        scratch.mkdir(parents=True, exist_ok=True)
        cls.temp = tempfile.TemporaryDirectory(prefix='player-take-', dir=scratch)
        cls.addClassCleanup(cls.temp.cleanup)
        cls.environment = os.environ.copy()
        cls.environment['ZIG_GLOBAL_CACHE_DIR'] = str(cls.canonical / '.work/cache/zig-global')
        cls.environment.update({key: cls.temp.name for key in ('TEMP', 'TMP', 'TMPDIR')})
        cls.executables = {}
        for mode, defines in [('ordinary', []), ('qa', ['-DGH_NATIVE_STARTUP_QA'])]:
            command = [str(cls.canonical / '.tools/zig-x86_64-windows-0.17.1/zig.exe'), 'cc',
                       '-std=c11', '-target', 'x86_64-windows-gnu', '-O2', '-Wall', '-Wextra', '-Werror',
                       '-ffp-contract=off', '-fno-fast-math', *defines]
            exe = Path(cls.temp.name) / (mode + '.exe')
            for tail in [[str(PROJECT / 'tests/core/test_native_player_take_summary.c'), '-o', str(exe)],
                         ['-c', str(PROJECT / 'src/core/game_player_frame.c'), '-o',
                          str(Path(cls.temp.name) / (mode + '.o'))]]:
                result = subprocess.run(command + tail, env=cls.environment, capture_output=True, text=True)
                if result.returncode:
                    raise AssertionError(result.stderr)
            cls.executables[mode] = exe

    def run_fixture(self, case='full', switch='1', mode='ordinary'):
        env = {k: v for k, v in self.environment.items() if k != 'GODHAND_TRACE_NATIVE_INPUT'}
        if switch is not None:
            env['GODHAND_TRACE_NATIVE_INPUT'] = switch
        result = subprocess.run([str(self.executables[mode]), case], env=env, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.strip(), 'PASS unchanged context, actor, Take and errno')
        return result.stderr

    def record(self, case='full', mode='ordinary', switch='1'):
        lines = self.run_fixture(case, switch=switch, mode=mode).splitlines()
        self.assertEqual(len(lines), 1)
        tag, body = lines[0].split(' ', 1)
        self.assertEqual(tag, 'QA_PLAYER_FRAME_STOP' if mode == 'qa' else 'NATIVE_PLAYER_TAKE_STOP')
        return json.loads(body)

    def test_default_and_non_one_switch_silent(self):
        for value in (None, '0', 'true', '2'):
            with self.subTest(value=value):
                self.assertEqual(self.run_fixture(switch=value), '')

    def test_pending_take_owner_source_and_stored_sound(self):
        r = self.record()
        self.assertEqual(r['function'], 'fixture"call')
        self.assertEqual((r['pc'], r['stage'], r['damage_stage']), ('0012C0F8', 10, 4))
        self.assertEqual((r['pending_damage'], r['residual'], r['pending_give']), (15, 5, 0x42))
        self.assertEqual((r['take_give'], r['take_power'], r['take_bank'], r['take_program'], r['take_flags']),
                         (0x42, 20, 0xf6, 7, 3))
        self.assertTrue(r['take_owner_is_player'])
        self.assertFalse(r['source_is_player'])
        self.assertEqual((r['source_stamp'], r['source_dependency'], r['source_state']), (19, 0x203, 0x11500))
        self.assertIsNone(r['owner']['stamp'])
        self.assertIsNone(r['source']['handle'])
        self.assertEqual((r['sound']['bank'], r['sound']['program']), (-1, 7))
        self.assertEqual((r['sound']['hurt_phase'], r['sound']['hurt_sample_phase']), (2, 1))

    def test_qa_uses_same_fields_without_ordinary_switch(self):
        self.assertEqual(self.record(mode='qa', switch=None), self.record())

    def test_actual_input_context_and_unknown_bounds(self):
        r = self.record()['input']
        self.assertEqual((r['pressed'], r['work_flags'], r['sequence'], r['flags']),
                         (0x12, 0x2000000, 0x70, 0x20))
        self.assertEqual([r[k] for k in ('direction', 'stick', 'buffer621', 'buffer622',
                                        'buffer623', 'buffer624', 'buffer627')], list(range(1, 8)))
        short = self.record('short')['input']
        self.assertTrue(all(short[k] is None for k in ('pressed', 'work_flags', 'sequence',
                                                     'flags', 'buffer621', 'buffer627')))

    def test_short_missing_failed_relations_are_unknown(self):
        short = self.record('short')
        for key in ('hp', 'state', 'residual', 'take_give', 'take_power', 'source_stamp', 'owner_status', 'room'):
            self.assertIsNone(short[key], key)
        self.assertFalse(short['sound']['request_present'])
        self.assertIsNone(short['sound']['bank'])
        for case in ('unknown', 'bad_relation'):
            r = self.record(case)
            self.assertIsNone(r['source_stamp'])
            self.assertIsNone(r['take_owner_is_player'])
        pending = self.record('not_pending')
        self.assertFalse(pending['pending_known'])
        self.assertIsNone(pending['pending_damage'])
        self.assertIsNone(pending['pending_give'])
        player = self.record('player_source')
        self.assertTrue(player['source_is_player'])
        self.assertIsNone(player['source_stamp'])
        self.assertIsNone(player['source_dependency'])

    def test_failed_sequence_effect_reports_only_the_current_readable_slot(self):
        self.assertIsNone(self.record()['sequence_effect'])
        self.assertEqual(self.record('effect')['sequence_effect'],
                         dict(count=2, index=1, parameter=0x58, kind=0x10, mode=0xffffffff, selector=255, flags=7))
        short = self.record('effect_outside')['sequence_effect']
        self.assertEqual((short['index'], short['count']), (1, 2))
        self.assertTrue(all(short[field] is None for field in ('parameter', 'kind', 'mode', 'selector', 'flags')))

    def test_success_and_no_frontier_are_silent_in_both_versions(self):
        for mode in ('ordinary', 'qa'):
            for case in ('success', 'no_pc'):
                with self.subTest(mode=mode, case=case):
                    self.assertEqual(self.run_fixture(case, mode=mode), '')
