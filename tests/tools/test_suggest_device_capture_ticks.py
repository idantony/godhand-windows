import contextlib
import importlib.util
import io
import json
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location('suggest_capture', Path(__file__).resolve().parents[2] / 'tools/suggest-device-capture-ticks.py')
TOOL = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)


class Suggestions(unittest.TestCase):
    def case(self, root, failed=False):
        rows = [dict(tick=i, scene=scene, phase=int(failed and i == 5),
                     frontier='00123456' if failed and i == 5 else '00000000')
                for i, scene in enumerate([0, 1, 1, 2, 3], 1)]
        trace = ''.join(f'QA_R200_APPLIED {i-1} 0 0 0 0 0 0 0 1\nQA_NATIVE_STATE {json.dumps(row)}\n'
                        for i, row in enumerate(rows, 1)) + 'CPU replay host cleanup complete\n'
        (root / 'stderr.log').write_text(trace)
        comparison = dict(status='matched', selected_fields='all JSON fields', explicitly_ignored_fields=[], matched={'raw':5,'state':5})
        (root / 'comparison.json').write_text(json.dumps(comparison))
        proof = dict(status='verified-prefix', terminal=rows[-1], applied_samples=5, exit=4 if failed else 3,
                     host_cleanup={'status':'complete'}, compared=comparison['matched'],
                     trace_sha256=TOOL.CPU.digest(root/'stderr.log'), comparison_sha256=TOOL.CPU.digest(root/'comparison.json'))
        (root / 'verification.json').write_text(json.dumps(proof))
        (root / 'launch.json').write_text(json.dumps({'argv':['exe','iso','ffmpeg','profile','5','--raw-r200-tape','pad']}))

    def test_verified_same_scene_and_aggregate(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);self.case(root)
            states,bound=TOOL.load(root)
            result=TOOL.suggest(states,['3','4'],1,bound['through_tick'])
            self.assertEqual(result['suggested_capture_ticks'],[2,4])
            result=TOOL.suggest(states,['1','2','3','99','0','bad','4','2'],1,5)
            self.assertEqual(len(result['requests']),8)
            self.assertIsNone(result['suggested_capture_ticks'])
            self.assertIn('duplicate-scene-request',result['requests'][2]['issues'])
            self.assertIn('capture-scene-order-conflict',result['requests'][-1]['issues'])

    def test_failed_terminal_excluded_and_cap_included(self):
        for failed in (False,True):
            with tempfile.TemporaryDirectory() as directory:
                root=Path(directory);self.case(root,failed)
                states,bound=TOOL.load(root)
                self.assertEqual(bound['through_tick'],4 if failed else 5)
                result=TOOL.suggest(states,['5'],1,bound['through_tick'])
                self.assertEqual(result['suggestion_is_runnable'],not failed)

    def test_outside_compare_range_and_draw_skip_never_change_scene(self):
        states={i:({'tick':i,'scene':10 if i in (800,801) else i,'phase':0},'') for i in (800,801,1200)}
        result=TOOL.suggest(states,['801','1200'],1,1200,(800,1100))
        self.assertEqual(result['requests'][0]['suggested_tick'],800)
        self.assertTrue(any('uncapturable:' in issue for issue in result['requests'][0]['issues']))
        self.assertEqual(result['requests'][1]['suggested_tick'],1200)
        result=TOOL.suggest(states,['801'],801,1200)
        self.assertFalse(result['suggestion_is_runnable'])

    def test_risk_is_not_world_absence_or_automatic_replacement(self):
        states={i:({'tick':i,'scene':scene,'phase':0,'state':state},'')
                for i,scene,state in ((1,1,4),(2,2,5),(3,2,5),(4,3,3),(5,4,4),(6,5,4),(7,5,4),(8,6,4))}
        result=TOOL.suggest(states,['2','3','4'],1,8)
        self.assertIsNone(result['suggested_capture_ticks'])
        for item in result['requests']:
            self.assertTrue(item['risks'])
            self.assertFalse(item['world_frame_proven'])
            self.assertIn('may be absent',item['risks'][0])
        stable=TOOL.stable_state4_windows(states,1,8,2)
        self.assertTrue(stable['alternatives_only'])
        self.assertEqual(stable['windows'][0]['state4_range'],[5,8])
        self.assertEqual(stable['windows'][0]['capture_tick_ranges'],[[6,6],[8,8]])
        self.assertEqual(result['requests'][1]['suggested_tick'],2)

    def test_results_screen_publication_keeps_explicit_request_but_warns(self):
        states = {t: (dict(tick=t, scene=t, phase=0, room=0x21, state=4), t) for t in range(1, 51)}
        result = TOOL.suggest(states, [40], 1, 50)
        self.assertEqual(result['suggested_capture_ticks'], [40])
        self.assertTrue(result['requests'][0]['risks'])
        self.assertEqual(result['capture_tick_warnings'], [
            dict(tick=40, scene=40, state=4, nearby_state4_ticks=[], world_frame_proven=False)])
        self.assertEqual(TOOL.DEVICE.stable_state4_windows(states, 1, 50, 32)['windows'], [])

    def test_reload_warns_with_first_publications_in_the_same_room_and_drawn_tail(self):
        states = {i: (dict(tick=i, scene=i, phase=0, room=259, state=4), i) for i in range(1, 103)}
        states[34][0]['state'] = 5
        states[35][0]['state'] = 3
        states[67][0]['scene'] = 66  # Stable for 32 ticks, but this scene is already published.
        plan = [33, 34, 35, 68]
        result = TOOL.suggest(states, plan, 1, 102)
        self.assertEqual(result['suggested_capture_ticks'], plan)
        self.assertTrue(result['suggestion_is_runnable'])
        self.assertEqual(result['capture_tick_warnings'], [
            dict(tick=t, scene=t, state=states[t][0]['state'], nearby_state4_ticks=[33, 68],
                 world_frame_proven=False) for t in (34, 35)])
        states[45][0]['room'] = 258
        self.assertEqual(TOOL.suggest(states, [35], 1, 102, (1, 34))['capture_tick_warnings'][0]
                         ['nearby_state4_ticks'], [77])
        self.assertEqual(TOOL.suggest(states, [35], 34, 76)['capture_tick_warnings'][0]
                         ['nearby_state4_ticks'], [])
        self.assertEqual(TOOL.suggest(states, [33, 68], 1, 102)['capture_tick_warnings'], [])

    def test_authentication_and_truncation_rejected(self):
        for fault in ('hash','truncated','comparison','duplicate','reversed','missing'):
            with self.subTest(fault=fault), tempfile.TemporaryDirectory() as directory:
                root=Path(directory);self.case(root)
                trace=root/'stderr.log';proof=root/'verification.json'
                if fault=='hash':trace.write_text(trace.read_text()+'extra\n')
                if fault=='truncated':trace.write_text(trace.read_text().rstrip())
                if fault=='comparison':(root/'comparison.json').write_text('{}')
                if fault in ('duplicate','reversed','missing'):
                    text=trace.read_text()
                    if fault=='duplicate':text=text.replace('"scene": 1','"scene": 1, "scene": 1',1)
                    if fault=='reversed':text=text.replace('"scene": 2','"scene": 0')
                    if fault=='missing':text=text.replace('QA_R200_APPLIED 1 0 0 0 0 0 0 0 1\n','')
                    trace.write_text(text);p=json.loads(proof.read_text());p['trace_sha256']=TOOL.CPU.digest(trace);proof.write_text(json.dumps(p))
                with self.assertRaises(ValueError):TOOL.load(root)

    def test_cli_reports_all_requests_without_launch(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);self.case(root)
            out=io.StringIO()
            with contextlib.redirect_stdout(out):status=TOOL.main(['--reference',str(root),'--ticks','3','99','0'])
            self.assertEqual(status,2)
            self.assertEqual(len(json.loads(out.getvalue())['requests']),3)


if __name__ == '__main__':unittest.main()
