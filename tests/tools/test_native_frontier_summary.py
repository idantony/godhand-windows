"""Ordinary (non-QA) frontier evidence: opt-in, unknown fields, and stable state."""
import json
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

PROJECT = Path(__file__).resolve().parents[2]


class NativeFrontierSummaryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        roots = [PROJECT, *PROJECT.parents]
        cls.canonical = next((root for root in roots if (root / '.tools/zig-x86_64-windows-0.17.1/zig.exe').is_file()), None)
        if cls.canonical is None:
            raise unittest.SkipTest('Project Zig toolchain is not installed')
        scratch = cls.canonical / '.work/tool-tests'
        scratch.mkdir(parents=True, exist_ok=True)
        cls.temporary = tempfile.TemporaryDirectory(prefix='native-frontier-', dir=scratch)
        cls.addClassCleanup(cls.temporary.cleanup)
        cls.exe = Path(cls.temporary.name) / 'fixture.exe'
        environment = os.environ.copy()
        environment['ZIG_GLOBAL_CACHE_DIR'] = str(cls.canonical / '.work/cache/zig-global')
        environment.update({key: cls.temporary.name for key in ('TEMP', 'TMP', 'TMPDIR')})
        command = [str(cls.canonical / '.tools/zig-x86_64-windows-0.17.1/zig.exe'), 'cc',
                   '-std=c11', '-target', 'x86_64-windows-gnu', '-O2', '-Wall', '-Wextra', '-Werror',
                   '-ffunction-sections', '-Wl,--gc-sections', str(PROJECT / 'tests/core/test_native_frontier_summary.c'),
                   str(PROJECT / 'src/core/game_init.c'), '-o', str(cls.exe)]
        result = subprocess.run(command, env=environment, capture_output=True, text=True)
        if result.returncode:
            raise AssertionError(result.stderr)
        for mode, defines in [('ordinary', []), ('qa', ['-DGH_NATIVE_STARTUP_QA'])]:
            for module in ('game_enemy_damage', 'game_enemy_move'):
                production = [command[0], 'cc', '-std=c11', '-target', 'x86_64-windows-gnu',
                              '-O2', '-Wall', '-Wextra', '-Werror', '-ffp-contract=off', '-fno-fast-math',
                              *defines, '-c', str(PROJECT / ('src/core/' + module + '.c')),
                              '-o', str(Path(cls.temporary.name) / (module + '-' + mode + '.o'))]
                compiled = subprocess.run(production, env=environment, capture_output=True, text=True)
                if compiled.returncode:
                    raise AssertionError(compiled.stderr)

    def run_fixture(self, case='direct', switch='1', mt_switch=None):
        environment = {key: value for key, value in os.environ.items() if key not in ('GODHAND_TRACE_NATIVE_INPUT', 'GODHAND_TRACE_NATIVE_MT')}
        if switch is not None:
            environment['GODHAND_TRACE_NATIVE_INPUT'] = switch
        if mt_switch is not None:
            environment['GODHAND_TRACE_NATIVE_MT'] = mt_switch
        result = subprocess.run([str(self.exe), case], env=environment, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.strip(), 'PASS unchanged actor/contact bytes and errno')
        return result.stderr

    def record(self, case):
        text = self.run_fixture(case)
        self.assertEqual(len(text.splitlines()), 1)
        tag, body = text.strip().split(' ', 1)
        self.assertEqual(tag, 'NATIVE_FRONTIER')
        return json.loads(body)

    def test_bounded_decision_preview_is_optional_and_read_only(self):
        default = json.loads(self.run_fixture('decision').split(' ', 1)[1])
        self.assertIsNone(default['random_snapshot'])
        observed = json.loads(self.run_fixture('decision', mt_switch='1').split(' ', 1)[1])
        self.assertEqual(observed['decision_fields']['room_weapon_handle'], 7)
        self.assertEqual(observed['random_snapshot']['index'], 624)
        self.assertEqual(len(observed['random_snapshot']['preview_words']), 4)
        self.assertNotIn('words', observed['random_snapshot'])
        self.assertLess(len(self.run_fixture('decision', mt_switch='1')), 4096)
        self.assertEqual(self.run_fixture('decision', switch=None, mt_switch='1'), '')

    def test_effect_call_is_bounded_and_does_not_infer_unknown_values(self):
        text = self.run_fixture('effect', mt_switch='1')
        observed = json.loads(text.split(' ', 1)[1])
        self.assertEqual(observed['effect_call']['bank'], 0x58)
        self.assertEqual(observed['effect_call']['index'], 0x2b)
        self.assertEqual(observed['effect_call']['selector'], -1)
        self.assertEqual(observed['effect_call']['sequence_offset'], 1742464)
        self.assertEqual(len(observed['random_snapshot']['preview_words']), 4)
        self.assertLess(len(text), 4096)
        self.assertIsNone(self.record('unknown')['effect_call'])

    def test_default_and_non_one_switch_are_silent(self):
        for value in (None, '0', 'true', '2'):
            with self.subTest(switch=value):
                self.assertEqual(self.run_fixture(switch=value), '')

    def test_same_pc_has_distinct_guards_and_true_actor_layout(self):
        direct, reaction = self.record('direct'), self.record('reaction')
        self.assertEqual(direct['pc'], reaction['pc'])
        self.assertNotEqual(direct['guard'], reaction['guard'])
        self.assertEqual(direct['receiver']['handle'], 253)
        self.assertEqual(direct['receiver']['stamp'], 19)
        self.assertEqual(direct['receiver']['dependency'], 0x203)
        self.assertEqual(direct['receiver']['state'], 0x6900)
        self.assertEqual(direct['receiver']['phase'], 1)
        self.assertEqual(direct['receiver']['position_bits'], [0x3f800000, 0, 0])
        self.assertTrue(direct['source_is_player'])
        self.assertIsNone(direct['source']['handle'])
        self.assertIsNone(direct['source']['stamp'])
        self.assertIsNone(direct['source']['dependency'])
        self.assertEqual(direct['contact']['effect'], 7)
        self.assertEqual(direct['contact']['power'], 4)
        self.assertEqual(direct['call_effect'], 0x12)
        self.assertEqual(direct['manager'], 0)
        self.assertEqual(direct['receiver_guard_fields']['item560'], 0x11223344)
        self.assertEqual(direct['receiver_guard_fields']['yaw_bits'], 0xbf800000)
        self.assertEqual(direct['receiver_guard_fields']['facing_bits'], 0x3f000000)
        self.assertEqual(direct['receiver_guard_fields']['counter_selector'], 2)

    def test_short_and_absent_views_stay_unknown(self):
        short = self.record('short')
        for key in ('handle', 'kind', 'state', 'stamp', 'dependency', 'hp', 'position_bits'):
            self.assertIsNone(short['receiver'][key])
        self.assertIsNone(short['room'])
        self.assertIsNone(short['call_effect'])
        self.assertIsNone(short['manager'])
        self.assertIsNone(short['receiver_guard_fields']['item560'])
        self.assertIsNone(short['receiver_guard_fields']['facing_bits'])
        self.assertIsNone(short['receiver_guard_fields']['counter_selector'])
        self.assertTrue(all(value is None for value in short['contact'].values()))
        missing = self.record('unknown')
        self.assertIsNone(missing['source_is_player'])
        self.assertIsNone(missing['receiver']['state'])

    def test_success_never_emits_and_names_are_json_escaped(self):
        self.assertEqual(self.run_fixture('success'), '')
        self.assertEqual(self.run_fixture('stale'), '')
        self.assertEqual(self.record('escaped')['guard'], 'guard"with\\quote')

    def test_external_enemy_source_has_its_own_layout(self):
        record = self.record('enemy_source')
        self.assertFalse(record['source_is_player'])
        self.assertEqual(record['source']['kind'], 0x202)
        self.assertEqual(record['source']['dependency'], 0x200)
        self.assertEqual(record['source']['stamp'], 16)
        self.assertIsNone(record['source']['handle'])
        prop = self.record('prop_source')
        self.assertEqual(prop['source']['kind'], 0x303)
        self.assertIsNone(prop['source']['dependency'])
        self.assertIsNone(prop['source']['stamp'])

    def test_short_source_and_unbounded_position_stay_unknown(self):
        record = self.record('short_source')
        self.assertIsNone(record['source']['kind'])
        self.assertIsNone(record['source']['dependency'])
        self.assertIsNone(record['source']['stamp'])
        self.assertIsNone(self.record('bad_position')['receiver']['position_bits'])


if __name__ == '__main__':
    unittest.main()
