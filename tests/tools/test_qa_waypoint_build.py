import importlib.util
from pathlib import Path
import sys
import unittest
import subprocess
from unittest.mock import patch
import tempfile
import json
import hashlib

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
                   GODHAND_QA_ROUTE_FROM='3', godhand_qa_route_room='258',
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


class RecorderIdentityTests(unittest.TestCase):
    def test_archived_python_recorder_may_differ_from_exe_build_source(self):
        with tempfile.TemporaryDirectory() as folder:
            root=Path(folder);(root/'tools').mkdir();(root/'capture').mkdir()
            legacy=root/'tools/record-waypoint-pad.py';legacy.write_bytes(b'old frozen tool')
            archived=root/'capture/recorder-source.py';archived.write_bytes(b'new checked tool')
            meta=dict(recorder_source=archived.name,recorder_sha256=recorder.digest(archived))
            self.assertEqual(recorder.captured_recorder(root/'capture',meta,root),archived)
            with self.assertRaises(ValueError):
                recorder.captured_recorder(root/'capture',dict(meta,recorder_source='../escape.py'),root)
            with self.assertRaises(ValueError):
                recorder.captured_recorder(root/'capture',dict(meta,recorder_sha256='0'*64),root)
            self.assertEqual(recorder.captured_recorder(root/'capture',dict(recorder_sha256=recorder.digest(legacy)),root),legacy)


class WaypointRunnerTests(unittest.TestCase):
    def test_segmented_routes_reject_window_cadence_before_launch(self):
        meta = dict(window_cadence_from_tick_requested=1)
        with self.assertRaisesRegex(ValueError, 'window cadence'):
            recorder.validate_route_reference(dict(route=[]), meta)
        recorder.validate_route_reference(dict(points=[[0, 1]]), meta)
        recorder.validate_route_reference(dict(route=[]), {})

    def test_segmented_miss_and_successful_room_interrupt_are_distinct(self):
        session = dict(controller_finished=True, walks=[dict(at_target=False)])
        result = dict(controller_complete=True, first_player_zero=None, route_session=session,
                      terminal=dict(phase=0, frontier='00000000'))
        self.assertTrue(recorder.skip_missed_route(result))
        session['walks'][0]['at_target'] = True
        self.assertFalse(recorder.skip_missed_route(result))
        session.update(controller_finished=False, walks=[dict(at_target=False)])
        self.assertFalse(recorder.skip_missed_route(result))
        result['first_player_zero'] = 3
        self.assertTrue(recorder.skip_missed_route(result))
        result['terminal'].update(phase=1, frontier='0021151C')
        self.assertFalse(recorder.skip_missed_route(result))

    def test_no_frontier_or_non_running_phase_may_be_skipped(self):
        result = dict(controller_complete=False, first_player_zero=None,
                      terminal=dict(phase=0, frontier='00000000'))
        self.assertTrue(recorder.skip_missed_route(result))
        result['controller_complete'] = True
        self.assertFalse(recorder.skip_missed_route(result))
        result['first_player_zero'] = 54
        self.assertTrue(recorder.skip_missed_route(result))
        result['terminal']['frontier'] = '0012C0F8'
        self.assertFalse(recorder.skip_missed_route(result))
        result['terminal'].update(frontier='00000000', phase=1)
        self.assertFalse(recorder.skip_missed_route(result))

    def test_zero_hp_is_scoped_to_the_requested_room_after_the_prefix(self):
        states = [dict(tick=t, room=r, player=[hp]) for t, r, hp in
                  [(1,258,0), (2,257,0), (3,258,1), (4,258,0)]]
        self.assertEqual(recorder.first_player_zero(states, 1, 258), 4)
        self.assertEqual(recorder.first_player_zero(states, 1, 257), 2)
        self.assertIsNone(recorder.first_player_zero(states, 1, 259))
        self.assertEqual(recorder.stock_observations(258, 1, 4),
                         ['--observe-enemies', '1', '4', '--observe-r102-room', '1', '4'])
        self.assertEqual(recorder.stock_observations(257, 1, 4), [])

    def test_only_the_generator_holds_its_slot_and_reaps_its_own_timeout(self):
        for timeout in (False, True):
            with self.subTest(timeout=timeout), patch.object(recorder.cpu_quota, 'CpuPermit') as acquire:
                permit = acquire.return_value.__enter__.return_value
                child = permit.popen.return_value
                child.wait.side_effect = [subprocess.TimeoutExpired(['pilot'], 420), -1] if timeout else [3]
                if timeout:
                    with self.assertRaises(subprocess.TimeoutExpired):
                        recorder.run_generator(['pilot'], {}, None, None)
                    child.kill.assert_called_once_with()
                    self.assertEqual(child.wait.call_count, 2)
                else:
                    self.assertEqual(recorder.run_generator(['pilot'], {}, None, None).returncode, 3)
                    child.kill.assert_not_called()
                acquire.return_value.__exit__.assert_called_once()
                permit.popen.assert_called_once()
                self.assertEqual(child.wait.call_args_list[0].kwargs, dict(timeout=420))


class WaitContractTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)
        tape=self.root/'waits.txt';tape.write_text('1 1 257 0 5 2 1 1 0\n2 1 257 0 5 2 1 0 1\n')
        self.meta=dict(sound_exit_schedule=str(tape),sound_exit_schedule_sha256=recorder.digest(tape),
                       sound_exit_extend=True,sound_exit_polls=2)
        self.rows=[dict(zip(recorder.sound_exit_schedule.FIELDS,row)) for row in
                   [(1,1,257,0,5,2,1,0,0),(2,1,257,0,5,2,1,0,1)]]
        for row in self.rows:row.update(raw_ready=1,accepted=1)
        self.end=dict(enabled=1,expected=2,matched=2,extra=0,complete=1,extend=1)

    def write(self):
        (self.root/'stderr.log').write_text(''.join('QA_SOUND_EXIT_WAIT '+json.dumps(r)+'\n' for r in self.rows)+
            'QA_SOUND_EXIT_TAPE_END '+json.dumps(self.end)+'\n')

    def test_earlier_physical_readiness_is_reported_not_game_visible_change(self):
        self.write();proof=recorder.verify_wait_contract(self.root,self.meta)
        self.assertEqual(proof['sound_exit_waits']['matched'],2)
        physical=proof['sound_exit_physical']['matched_prefix']
        self.assertEqual(physical['different_polls'],1)
        self.assertTrue(physical['all_releases_clear'])

    def test_illegal_context_acceptance_readiness_and_completion_reject(self):
        original=json.loads(json.dumps(self.rows));end=dict(self.end)
        for mutation in ('context','accepted','missing-accepted','early-release','false-release','raw','count','end'):
            self.rows=json.loads(json.dumps(original));self.end=dict(end)
            if mutation=='context':self.rows[0]['room']=258
            if mutation=='accepted':self.rows[0]['accepted']=0
            if mutation=='missing-accepted':self.rows[0].pop('accepted')
            if mutation=='early-release':self.rows[0]['exposed_ready']=1
            if mutation=='false-release':self.rows[1].update(se_nodes=1,raw_ready=0)
            if mutation=='raw':self.rows[0]['raw_ready']=0
            if mutation=='count':self.rows.pop()
            if mutation=='end':self.end['matched']=1
            self.write()
            with self.subTest(mutation=mutation),self.assertRaises(ValueError):
                recorder.verify_wait_contract(self.root,self.meta)
        self.rows=original;self.end=end;self.write()
        with self.assertRaises(ValueError):
            recorder.verify_wait_contract(self.root,dict(self.meta,sound_exit_polls=3))


if __name__ == '__main__':
    unittest.main()
