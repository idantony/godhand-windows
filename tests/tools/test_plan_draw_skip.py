import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest

TOOLS = Path(__file__).resolve().parents[2] / 'tools'
sys.path.insert(0, str(TOOLS))
spec = importlib.util.spec_from_file_location('draw_skip_planner', TOOLS / 'plan-draw-skip.py')
planner = importlib.util.module_from_spec(spec)
spec.loader.exec_module(planner)


class DrawPlanTests(unittest.TestCase):
    def states(self, cap=1000):
        return {t: dict(tick=t, room=257, state=4, phase=0, frontier='00000000')
                for t in range(1, cap+1)}

    def test_card_window_is_retained_and_original_validators_pass(self):
        states = self.states()
        for tick in range(820, 829):
            states[tick]['state'] = 5
        with self.assertRaisesRegex(ValueError, 'non-gameplay.*820'):
            planner.qa_draw_skip.validate_gameplay_window((800, 950),
                {t: (r,) for t, r in states.items()})
        result = planner.plan(states, 800, 950, 1000)
        self.assertEqual(result['non_gameplay_ranges'], [[820,829]])
        self.assertEqual(result['skip_draw_intervals'], ['800:804','845:950'])
        self.assertEqual(result['omitted_ticks'], 109)

    def test_gameplay_handoff_without_a_fresh_scene(self):
        states = self.states(2200)
        for t, row in states.items():
            row['scene'] = t - min(21, max(0, t - 1725))
        plan = planner.plan(states, 800, 2100, 2200)
        self.assertEqual(plan['non_gameplay_ranges'], [])
        self.assertEqual(plan['scene_discontinuities'], [[1726, 1747]])
        self.assertEqual(plan['skip_draw_intervals'], ['800:1710', '1763:2100'])
        # A skip starting on the first repeated scene also needs its predecessor.
        plan = planner.plan(states, 1726, 2100, 2200, retain_draw_intervals=['1730:1780'])
        self.assertEqual(plan['retained_draw_ranges'], [[1726, 1780]])
        self.assertEqual(plan['skip_draw_intervals'], ['1780:2100'])

    def test_partial_serials_fail_before_planning(self):
        for t, bad in ((799, None), (800, -1), (801, True), (830, '1')):
            states = self.states()
            for row in states.values():
                row['scene'] = row['tick']
            states[t]['scene'] = bad
            with self.subTest(t=t), self.assertRaisesRegex(ValueError, 'scene'):
                planner.plan(states, 800, 950, 1000)

    def test_title_is_retained_and_close_windows_merge(self):
        states = self.states()
        states[830]['room'] = 0x20
        states[850]['state'] = 5
        result = planner.plan(states, 800, 950, 1000)
        self.assertEqual(result['retained_draw_ranges'], [[814,867]])
        self.assertEqual(result['skip_draw_intervals'], ['800:814','867:950'])

    def test_missing_unknown_and_partial_update_reject(self):
        for mutation in ('missing','unknown','partial','frontier'):
            states = self.states()
            if mutation == 'missing':
                del states[820]
            elif mutation == 'unknown':
                states[820]['state'] = None
            elif mutation == 'partial':
                states[820]['phase'] = 1
            else:
                states[820]['frontier'] = '0020A178'
            with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                planner.plan(states, 800, 950, 1000)

    def test_short_warmup_and_too_many_intervals_reject(self):
        states = self.states(2000)
        with self.assertRaises(ValueError):
            planner.plan(states, 800, 950, 1000, padding=15)
        with self.assertRaises(ValueError):
            planner.plan(states, 799, 950, 1000)
        for tick in range(850, 1750, 100):
            states[tick]['state'] = 5
        with self.assertRaisesRegex(ValueError, 'one to eight'):
            planner.plan(states, 800, 1900, 2000)

    def test_resume_draws_back_up_through_display_reads(self):
        reads = {tick: 1 for tick in [802, 803, 830, 831, 832, 949, 950]}
        plan = planner.plan(self.states(), 800, 950, 1000,
                            retain_draw_intervals=['832:862'], display_reads=reads)
        self.assertEqual(plan['skip_draw_intervals'], ['800:829', '862:948'])
        self.assertEqual(plan['retained_draw_ranges'], [[829, 862], [948, 950]])
        self.assertEqual(plan['restored_for_display_reads'], [[829, 832], [948, 950]])
        self.assertEqual(plan['omitted_ticks'], 115)
        with self.assertRaisesRegex(ValueError, 'no eligible'):
            planner.plan(self.states(), 800, 950, 1000,
                         display_reads={t: 2 for t in range(801, 951)})

    def test_display_reads_bridge_retained_ranges(self):
        result = planner.plan(self.states(), 800, 950, 1000,
                              retain_draw_intervals=['820:830', '835:860'],
                              display_reads={t: 7 for t in range(831, 836)})
        self.assertEqual(result['retained_draw_ranges'], [[820, 860]])
        self.assertEqual(result['skip_draw_intervals'], ['800:820', '860:950'])

    def test_display_read_is_bound_to_its_state(self):
        for row in ([], {}, dict(tick=801, mask=1), dict(tick=True, mask=2),
                    dict(tick=800, mask=True), dict(tick=800, mask=8)):
            with self.subTest(row=row), self.assertRaisesRegex(ValueError, 'display read'):
                planner.add_display_read({}, row, 800)
        with self.assertRaisesRegex(ValueError, 'display read'):
            planner.add_display_read({800: 3}, dict(tick=800, mask=2), 800)

    def test_sealed_case_identity_and_coverage(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            states = self.states()
            trace = root / 'stderr.log'
            trace.write_text(''.join('QA_NATIVE_STATE '+json.dumps(r)+'\n' for r in states.values()))
            report = dict(status='verified-prefix', trace_sha256=planner.digest(trace), terminal=states[1000])
            (root/'verification.json').write_text(json.dumps(report))
            self.assertEqual(planner.from_case(root,800,950)['skip_draw_intervals'], ['800:950'])
            trace.write_text(''.join('QA_NATIVE_STATE '+json.dumps(r)+'\n' +
                ('QA_DISPLAY_BASE0 '+json.dumps(dict(tick=t, mask=4))+'\n' if t==950 else '')
                for t,r in states.items()))
            report['trace_sha256'] = planner.digest(trace)
            (root/'verification.json').write_text(json.dumps(report))
            result = planner.from_case(root,800,950)
            self.assertEqual(result['display_read_ticks'], 1)
            self.assertEqual(result['skip_draw_intervals'], ['800:949'])
            trace.write_text(trace.read_text()+'changed bytes\n')
            with self.assertRaisesRegex(ValueError,'hash-bound'):
                planner.from_case(root,800,950)

    def test_explicit_retention_clips_merges_and_records_requests(self):
        states = self.states()
        states[850]['state'] = 5
        requested = ['860:900', '890:1001', '1:810']
        result = planner.plan(states,800,950,1000,retain_draw_intervals=requested)
        self.assertEqual(result['explicit_retain_draw_intervals'],
                         [[860,900],[890,1001],[1,810]])
        self.assertEqual(result['retained_draw_ranges'], [[800,810],[834,950]])
        self.assertEqual(result['skip_draw_intervals'], ['810:834'])

    def test_explicit_retention_rejects_bad_bounds_and_no_omission(self):
        for value in ['0:810','900:900','950:900','900:1002','-1:820',
                      '8.0:900','８００:900','800','800:900:950',None]:
            with self.subTest(value=value), self.assertRaises(ValueError):
                planner.plan(self.states(),800,950,1000,retain_draw_intervals=[value])
        with self.assertRaises(ValueError):
            planner.plan(self.states(),800,950,1000,retain_draw_intervals=[])
        with self.assertRaisesRegex(ValueError,'no eligible interval'):
            planner.plan(self.states(),800,950,1000,retain_draw_intervals=['1:1001'])

    def test_explicit_retention_preserves_existing_gap_and_tail_checks(self):
        with self.assertRaisesRegex(ValueError,'32 actual drawn ticks'):
            planner.plan(self.states(),800,950,1000,retain_draw_intervals=['850:860'])
        with self.assertRaisesRegex(ValueError,'16 final drawn ticks'):
            planner.plan(self.states(),800,990,1000,retain_draw_intervals=['850:900'])
        plain = planner.plan(self.states(),800,950,1000)
        outside = planner.plan(self.states(),800,950,1000,retain_draw_intervals=['1:799'])
        outside.pop('explicit_retain_draw_intervals')
        self.assertEqual(plain,outside)
        self.assertNotIn('explicit_retain_draw_intervals',plain)


    def test_capture_windows_merge_explicit_ranges_and_remain_32_draws(self):
        result = planner.plan(self.states(2000),800,1900,2000,
            retain_draw_intervals=['940:980'],capture_ticks=[920,960])
        self.assertEqual(result['capture_draw_ranges'],[[904,936],[944,976]])
        self.assertEqual(result['retained_draw_ranges'],[[904,936],[940,980]])
        # The short omission between the windows is legal: both retained gaps
        # are at least32. No rounding away an actual safe interval.
        self.assertEqual(result['skip_draw_intervals'],['800:904','936:940','980:1900'])
        self.assertEqual(result['capture_ticks'],[920,960])

    def test_capture_overlap_clipping_and_default_equivalence(self):
        states=self.states(2000)
        result=planner.plan(states,800,1900,2000,capture_ticks=[805,820,1900])
        self.assertEqual(result['retained_draw_ranges'],[[800,836],[1884,1900]])
        self.assertEqual(result['skip_draw_intervals'],['836:1884'])
        plain=planner.plan(states,800,1900,2000)
        self.assertEqual(plain,planner.plan(states,800,1900,2000,capture_ticks=None))
        outside=planner.plan(states,800,1900,2000,capture_ticks=[40])
        outside.pop('capture_ticks');outside.pop('capture_draw_ranges')
        self.assertEqual(plain,outside)

    def test_capture_bounds_types_and_short_retain_gaps_still_reject(self):
        for value in ([],[True],['900'],[900.0],[16],[1986],900):
            with self.subTest(value=value),self.assertRaisesRegex(ValueError,'capture tick'):
                planner.plan(self.states(2000),800,1900,2000,capture_ticks=value)
        with self.assertRaisesRegex(ValueError,'32 actual drawn ticks'):
            planner.plan(self.states(2000),800,1900,2000,
                retain_draw_intervals=['1000:1010'],capture_ticks=[900])

    def test_capture_selects_longest_after_scene_and_display_fallback(self):
        states=self.states(4000)
        for t,row in states.items(): row['scene']=t-(1 if t>=1200 else 0)
        captures=list(range(1000,3001,200))
        reads={t:1 for t in range(974,985)}
        result=planner.plan(states,800,3800,4000,capture_ticks=captures,display_reads=reads)
        # Display fallback shortens the leading omission to174 ticks. The
        # scene fallback shortens one interior range to167;168 tick ties
        # keep their earliest ranges.
        expected=['800:973','1016:1184','1416:1584','1616:1784',
                  '1816:1984','2016:2184','2216:2384','3016:3800']
        self.assertEqual(result['skip_draw_intervals'],expected)
        self.assertEqual(result['restored_for_display_reads'],[[973,984]])
        self.assertEqual(result['scene_discontinuities'],[[1200,1201]])
        self.assertEqual(len(result['skip_draw_intervals']),8)
        for tick in captures:
            self.assertTrue(all(b<=tick-16 or a>=tick+16
                for a,b in (map(int,v.split(':')) for v in expected)))

    def test_capture_from_case_and_cli_share_planner(self):
        import subprocess
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);states=self.states(2000)
            trace=root/'stderr.log'
            trace.write_text(''.join('QA_NATIVE_STATE '+json.dumps(r)+'\n' for r in states.values()))
            (root/'verification.json').write_text(json.dumps(dict(status='verified-prefix',
                trace_sha256=planner.digest(trace),terminal=states[2000])))
            expected=planner.from_case(root,800,1900,capture_ticks=[1000,1200])
            output=root/'plan.json'
            run=subprocess.run([sys.executable,str(TOOLS/'plan-draw-skip.py'),
                '--reference',str(root),'--range','800','1900','--capture-ticks','1000','1200',
                '--output',str(output)],capture_output=True,text=True)
            self.assertEqual(run.returncode,0,run.stderr)
            self.assertEqual(json.loads(output.read_text()),expected)


if __name__ == '__main__':
    unittest.main()
