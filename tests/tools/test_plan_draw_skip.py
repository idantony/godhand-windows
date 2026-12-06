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

    def test_sealed_case_identity_and_coverage(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            states = self.states()
            trace = root / 'stderr.log'
            trace.write_text(''.join('QA_NATIVE_STATE '+json.dumps(r)+'\n' for r in states.values()))
            report = dict(status='verified-prefix', trace_sha256=planner.digest(trace), terminal=states[1000])
            (root/'verification.json').write_text(json.dumps(report))
            self.assertEqual(planner.from_case(root,800,950)['skip_draw_intervals'], ['800:950'])
            trace.write_text(trace.read_text()+'changed bytes\n')
            with self.assertRaisesRegex(ValueError,'hash-bound'):
                planner.from_case(root,800,950)


if __name__ == '__main__':
    unittest.main()
