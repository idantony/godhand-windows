import importlib.util
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))


def module(name, filename):
    spec = importlib.util.spec_from_file_location(name, ROOT / 'tools' / filename)
    result = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(result)
    return result


builder = module('waypoint_windows_builder', 'build-windows.py')
project = module('waypoint_project_builder', 'build-project.py')
recorder = module('waypoint_recorder', 'record-waypoint-pad.py')


class WaypointBuildTests(unittest.TestCase):
    def test_only_cpu_driver_recipe_gets_pilot_define(self):
        base = ['-O2', '-DGH_NATIVE_STARTUP_QA=1']
        define = '-DGH_QA_WAYPOINT_PAD=1'
        self.assertIn('startup-waypoint-qa', project.TOOL_TARGETS)
        self.assertEqual(builder.cpp_compile_flags('startup-waypoint-qa', 'tools/probe-startup-cpu.cpp', base), base + [define])
        for target, source in [('startup-cpu-qa', 'tools/probe-startup-cpu.cpp'),
                               ('native', 'src/main.cpp'), ('startup-waypoint-qa', 'src/platform/model_renderer.cpp')]:
            self.assertEqual(builder.cpp_compile_flags(target, source, base), base)
        self.assertEqual(base, ['-O2', '-DGH_NATIVE_STARTUP_QA=1'])

    def test_target_and_recorded_translation_unit_macro(self):
        for target in ('startup-cpu-qa', 'startup-waypoint-qa'):
            command = ['zig', 'c++'] + (['-DGH_QA_WAYPOINT_PAD=1'] if target.endswith('waypoint-qa') else [])
            report = dict(target=target, steps=[dict(name='compile-cxx-probe-startup-cpu', command=command),
                                                dict(name='compile-game_player_frame', command=['zig', 'cc'])])
            recorder.validate_variant(dict(target=target), report, target)
            with self.assertRaises(ValueError):
                recorder.validate_variant(dict(target='wrong'), report, target)
            report['steps'][1]['command'].append('-DGH_QA_WAYPOINT_PAD=1')
            with self.assertRaisesRegex(ValueError, 'escaped'):
                recorder.validate_variant(dict(target=target), report, target)
        for flags in ([], ['-DGH_QA_WAYPOINT_PAD=0'], ['-DGH_QA_WAYPOINT_PAD=1'] * 2):
            report = dict(target='startup-waypoint-qa', steps=[dict(name='compile-cxx-probe-startup-cpu', command=flags)])
            with self.assertRaisesRegex(ValueError, 'macro'):
                recorder.validate_variant(dict(target='startup-waypoint-qa'), report, 'startup-waypoint-qa')

    def test_stock_environment_has_no_controller_settings(self):
        env = dict(PATH='keep', GODHAND_TEST_VOLUME_PERCENT='10', GODHAND_QA_WAYPOINT_FROM='20',
                   GODHAND_QA_R101_NAVIGATE='1', GODHAND_QA_R101_CONTROLLER_FROM='10', other_controller='x')
        self.assertEqual(recorder.stock_environment(env), dict(PATH='keep', GODHAND_TEST_VOLUME_PERCENT='10'))
        self.assertIn('GODHAND_QA_WAYPOINT_FROM', env)

    def test_output_cannot_recursively_copy_its_reference_profile(self):
        ref = ROOT / '.work' / 'waypoint-reference'
        for output in (ref, ref / 'profile' / 'trial', ref.parent):
            with self.assertRaisesRegex(ValueError, 'overlaps'):
                recorder.independent_destination(output, ref)
        output = ref.parent / 'independent-trial'
        self.assertEqual(recorder.independent_destination(output, ref),
                         (output.resolve(), ref.resolve()))


if __name__ == '__main__':
    unittest.main()
