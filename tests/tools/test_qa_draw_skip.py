import importlib.util
import json
from pathlib import Path
import unittest
SPEC=importlib.util.spec_from_file_location('draw_skip',Path(__file__).resolve().parents[2]/'tools/qa_draw_skip.py')
M=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(M)
class DrawSkipTests(unittest.TestCase):
    def rows(self):
        return [('QA_DRAW_PRESENT ',dict(tick=799,scene=600,ordinal=1)),
                ('QA_DRAW_SKIP ',dict(tick=800,scene=601,ordinal=1,last_presented_scene=600)),
                ('QA_DRAW_SKIP ',dict(tick=801,scene=602,ordinal=2,last_presented_scene=600))]+[
                ('QA_DRAW_PRESENT ',dict(tick=t,scene=t-199,ordinal=t-800)) for t in range(802,821)]+[
                ('QA_DRAW_SKIP_END ',dict(first=800,end_exclusive=802,skipped=2,presented=20))]
    def verify(self,rows):return M.verify([t+json.dumps(r) for t,r in rows],(800,802),820,20)
    def test_exact_skip_and_actual_terminal_present(self):
        d=self.verify(self.rows());self.assertEqual(d['skipped'],2);self.assertEqual(d['terminal']['tick'],820)
    def test_missing_terminal_or_summary_is_not_pass(self):
        r=self.rows()
        for bad in [r[:-1],r[:4]+r[5:],r[:1]+r[2:]]:
            with self.subTest(bad=bad):
                with self.assertRaises(ValueError):self.verify(bad)
    def test_fake_present_inside_skip_rejected(self):
        r=self.rows();r[3][1]['tick']=801
        with self.assertRaises(ValueError):self.verify(r)
    def test_skip_cannot_advance_presented_serial(self):
        r=self.rows();r[2][1]['last_presented_scene']=602
        with self.assertRaises(ValueError):self.verify(r)
    def test_options_require_media_full_prefix_and_drawn_tail(self):
        self.assertEqual(M.validate((800,8750),9012,measured=True,first_tick=1,capture=True),(800,8750))
        for interval,cap,measured,first,capture in [((799,8750),9012,True,1,True),((800,9000),9012,True,1,True),
                ((800,8750),9012,False,1,True),((800,8750),9012,True,625,True),((800,8750),9012,True,1,False)]:
            with self.subTest(interval=interval,cap=cap):
                with self.assertRaises(ValueError):M.validate(interval,cap,measured=measured,first_tick=first,capture=capture)
    def test_default_does_not_enable_skip(self):
        self.assertIsNone(M.validate(None,3,measured=False,first_tick=2,capture=False))
    def test_tail_captures_use_actual_scene_serials_not_ticks(self):
        lines=[t+json.dumps(r) for t,r in self.rows()]
        draw=M.verify(lines,(800,802),820,20)
        captures=M.verify_captures(lines,draw,[620,621])
        self.assertEqual([r['scene'] for r in captures],[620,621])
        self.assertEqual([r['tick'] for r in captures],[819,820])
        for serials in ([600],[819],[621,620],[]):
            with self.subTest(serials=serials):
                with self.assertRaises(ValueError):M.verify_captures(lines,draw,serials)
