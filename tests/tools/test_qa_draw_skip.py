import importlib.util
import json
from pathlib import Path
import unittest
from unittest.mock import patch
SPEC=importlib.util.spec_from_file_location('draw_skip',Path(__file__).resolve().parents[2]/'tools/qa_draw_skip.py')
M=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(M)
class DrawSkipTests(unittest.TestCase):
    def test_multiple_plan_bounds_order_and_gameplay(self):
        kw=dict(measured=True,first_tick=1,capture=True)
        plan=M.validate_many(['800:802','834:836'],860,**kw)
        self.assertEqual(plan,((800,802),(834,836)))
        self.assertEqual(M.validate_many(['800:802'],860,**kw),(800,802))
        for bad in [[],['800:802']*9,['800:802','833:835'],['900:902','800:802'],['800:0x900']]:
            with self.subTest(bad=bad),self.assertRaises(ValueError):M.validate_many(bad,1000,**kw)
        rows={t:({'state':4,'room':257},0) for t in range(800,836)}
        rows[810]=({'state':3,'room':257},0)
        M.validate_gameplay_window(plan,rows)
        rows[834]=({'state':3,'room':257},0)
        with self.assertRaises(ValueError):M.validate_gameplay_window(plan,rows)

    def multiple_rows(self):
        rows=[];presented=0;omitted=0;scene=1;last=0
        for tick in range(799,861):
            rows.append(('NATIVE_INPUT ',dict(tick=tick,scene_serial=scene,scene_presents=presented)))
            if tick in (800,801,834,835):
                omitted+=1
                rows.append(('QA_DRAW_SKIP ',dict(tick=tick,scene=scene,ordinal=omitted,last_presented_scene=last)))
            else:
                presented+=1;last=scene
                rows.append(('QA_DRAW_PRESENT ',dict(tick=tick,scene=scene,ordinal=presented)))
            scene+=1
        rows.append(('QA_DRAW_SKIP_END ',dict(intervals=[[800,802],[834,836]],skipped=4,presented=presented)))
        return rows,presented

    def test_multiple_actual_counters_and_capture_warmup(self):
        rows,count=self.multiple_rows();lines=[tag+json.dumps(row) for tag,row in rows]
        proof=M.verify(lines,((800,802),(834,836)),860,count)
        self.assertEqual(proof['skipped'],4)
        self.assertEqual(M.verify_captures(lines,proof,[61])[0]['tick'],859)
        with self.assertRaises(ValueError):M.verify_captures(lines,proof,[40])
        for kind in ('counter','retained','totals','missing'):
            bad=[(tag,dict(row)) for tag,row in rows]
            if kind=='missing':bad=[(tag,row) for tag,row in bad if not(tag=='NATIVE_INPUT ' and row['tick']==840)]
            for tag,row in bad:
                if kind=='counter' and tag=='NATIVE_INPUT ' and row['tick']==840:row['scene_presents']+=1
                if kind=='retained' and tag=='QA_DRAW_SKIP ' and row['tick']==834:row['last_presented_scene']+=1
                if kind=='totals' and tag=='QA_DRAW_SKIP_END ':row['skipped']+=1
            with self.subTest(kind=kind),self.assertRaises(ValueError):
                M.verify([tag+json.dumps(row) for tag,row in bad],((800,802),(834,836)),860,count)
    def test_skip_requires_a_fresh_scene_even_when_gameplay_stays_active(self):
        rows = {t: ({'room': 0x700, 'state': 4, 'scene': t - 158}, 0)
                for t in range(1599, 1712)}
        for t in range(1637, 1657):
            rows[t][0]['scene'] = rows[1636][0]['scene']
        for t in range(1657, 1712):
            rows[t][0]['scene'] -= 20
        M.validate_gameplay_window(((1600, 1620), (1673, 1712)), rows)
        for start in (1600, 1637, 1656):
            with self.subTest(start=start), self.assertRaisesRegex(ValueError, 'scene discontinuity'):
                M.validate_gameplay_window((start, 1712), rows)
        for value in (None, True, -1, 2000):
            rows[1672][0]['scene'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'tick 1673'):
                M.validate_gameplay_window((1673, 1712), rows)

    def test_gameplay_window_ends_before_room_exit(self):
        rows = {n: ({'room': 0x102, 'state': state}, 0)
                for n, state in ((11039, 4), (11040, 5))}
        M.validate_gameplay_window((11039, 11040), rows)
        with self.assertRaisesRegex(ValueError, 'tick 11040'):
            M.validate_gameplay_window((11039, 11041), rows)
        with self.assertRaisesRegex(ValueError, 'tick 800'):
            M.validate_gameplay_window((800, 801), {800: ({'room': 0x20, 'state': 4}, 0)})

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

    def idle_rows(self):
        rows=[(tag,dict(r)) for tag,r in self.rows() if not(tag=='QA_DRAW_PRESENT ' and r['tick']==810)]
        ordinal=0
        for tag,r in rows:
            if tag=='QA_DRAW_PRESENT ':
                ordinal+=1;r['ordinal']=ordinal
                if r['tick']>810:r['scene']-=1
            elif tag=='QA_DRAW_SKIP_END ':r['presented']=19
        for tick,scene,count in [(809,610,8),(810,610,9),(811,611,9),(812,612,10)]:
            state=3 if tick==809 else 4
            rows.append(('QA_NATIVE_STATE ',dict(tick=tick,room=259,state=state,scene=scene,rng=[1,2],frontier='00000000',phase=0,xyz=[0,0,0],player=[100,3,0,0,0,0])))
            rows.append(('NATIVE_INPUT ',dict(tick=tick,room=259,next_room=259,game_state=state,scene_serial=scene,scene_presents=count,rng=[1,2],frontier='00000000',host_phase=0,player=dict(position_bits=[0,0,0],hp=100,updates=3,state_entry=0,state=[0,0,0]))))
        return rows
    def verify_idle(self,rows):
        return M.verify([tag+json.dumps(r) for tag,r in rows],(800,802),820,19)
    def test_independent_native_unpublished_step_is_not_a_present(self):
        draw=self.verify_idle(self.idle_rows())
        self.assertEqual(draw['native_nonpublication'][0]['tick'],810)
        self.assertEqual(draw['actually_presented'],19)
        lines=[tag+json.dumps(r) for tag,r in self.idle_rows()]
        self.assertEqual(M.verify_captures(lines,draw,[619,620])[-1]['tick'],820)
        with self.assertRaises(ValueError):M.verify_captures(lines,draw,[810])
    def test_nonpublication_rejects_missing_or_disagreeing_independent_witness(self):
        for kind in ['no-native','no-state','duplicate','counter','new-scene','player','frontier','no-neighbor']:
            rows=self.idle_rows()
            if kind in ['no-native','no-state']:
                tag='NATIVE_INPUT ' if kind=='no-native' else 'QA_NATIVE_STATE '
                rows=[(t,r) for t,r in rows if not(t==tag and r['tick']==810)]
            elif kind=='duplicate':rows.append(next((t,r) for t,r in rows if t=='NATIVE_INPUT ' and r['tick']==810))
            elif kind=='no-neighbor':rows=[(t,r) for t,r in rows if not(t=='QA_DRAW_PRESENT ' and r['tick']==811)]
            else:
                for tag,r in rows:
                    if r.get('tick')!=810:continue
                    if kind=='counter' and tag=='NATIVE_INPUT ':r['scene_presents']=8
                    if kind=='new-scene' and tag=='NATIVE_INPUT ':r['scene_serial']+=1
                    if kind=='new-scene' and tag=='QA_NATIVE_STATE ':r['scene']+=1
                    if kind=='player' and tag=='NATIVE_INPUT ':r['player']['hp']=99
                    if kind=='frontier' and tag in ['NATIVE_INPUT ','QA_NATIVE_STATE ']:r['frontier']='12345678'
            with self.subTest(kind=kind):
                with self.assertRaises(ValueError):self.verify_idle(rows)

    def test_many_isolated_gaps_parse_independent_traces_once(self):
        gaps=set(range(810,6810,3));cap=6812
        rows=self.rows()[:3];scene=602;ordinal=1;count=1
        for tick in range(802,cap+1):
            if tick not in gaps:
                scene+=1;ordinal+=1
                rows.append(('QA_DRAW_PRESENT ',dict(tick=tick,scene=scene,ordinal=ordinal)))
            rows.append(('QA_NATIVE_STATE ',dict(tick=tick,room=259,state=4,scene=scene,rng=[1,2],frontier='00000000',phase=0,xyz=[0,0,0],player=[100,3,0,0,0,0])))
            rows.append(('NATIVE_INPUT ',dict(tick=tick,room=259,next_room=259,game_state=4,scene_serial=scene,scene_presents=count,rng=[1,2],frontier='00000000',host_phase=0,player=dict(position_bits=[0,0,0],hp=100,updates=3,state_entry=0,state=[0,0,0]))))
            if tick not in gaps:count+=1
        rows.append(('QA_DRAW_SKIP_END ',dict(first=800,end_exclusive=802,skipped=2,presented=ordinal)))
        lines=[tag+json.dumps(row) for tag,row in rows]
        with patch.object(M.json,'loads',wraps=json.loads) as parse:
            draw=M.verify(lines,(800,802),cap,ordinal)
            self.assertLessEqual(parse.call_count,len(lines))
        self.assertEqual(len(draw['native_nonpublication']),2000)
    def test_consecutive_gaps_rejected_before_independent_trace_parsing(self):
        rows=self.idle_rows();rows=[(tag,r) for tag,r in rows if not(tag=='QA_DRAW_PRESENT ' and r['tick']==811)]
        ordinal=0
        for tag,r in rows:
            if tag=='QA_DRAW_PRESENT ':ordinal+=1;r['ordinal']=ordinal
            if tag=='QA_DRAW_SKIP_END ':r['presented']=ordinal
        lines=[tag+json.dumps(r) for tag,r in rows]
        with patch.object(M,'_index_native_witnesses',side_effect=AssertionError('must reject before indexing')):
            with self.assertRaises(ValueError):M.verify(lines,(800,802),820,ordinal)
