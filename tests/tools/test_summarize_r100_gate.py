"""Only synthetic authenticated standard cases; never launch a game."""
import copy
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

SCRIPT=Path(__file__).resolve().parents[2]/'tools/summarize-r100-gate.py'
SPEC=importlib.util.spec_from_file_location('r100_gate_summary',SCRIPT)
summary=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(summary)


def sample(tick, defeated=0, **extra):
    door=dict(name='gate00',handle=223,state=0,flags5a0=0,flags5b8=66,flags620=2,
              yaw_bits=0,target_yaw_bits=0,geometry_known=1,geometry_complete=1,box_present=0)
    row=dict(tick=tick,sample_phase='post_tick',defeated=defeated,counter=12,flagged=0,alive=12-defeated,
             at10_flags=0,scenario=7,battle_stage=0,spawn_index=0,tail_stage=0,frontier=0,
             h03_collision=dict(known=1,triangle_count=1,disabled_count=0),doors=[door])
    row.update(extra);return row


class GateTests(unittest.TestCase):
    def setUp(self):
        temp=tempfile.TemporaryDirectory();self.addCleanup(temp.cleanup);self.case=Path(temp.name)
        self.terminal=dict(scope='native scheduler and packets, no graphics presentation',ticks=10,
                           frontier='00000000',phase=0,room='0100',game_state=4,actor_stamp=30,actor_dependency=515)
        baseline=dict(self.terminal,ticks=20)
        projection=lambda r:{k:r[k] for k in ('ticks','frontier','actor_stamp','actor_dependency')}
        self.comparison=dict(right_samples=2,left_samples=3,shared_updates=2,first_shared_update=1,last_shared_update=2,
                             right_covers_left_prefix=False,first_difference_by_field={},timeline_offsets=dict(scene={}),
                             replay_observation=dict(replay_terminal=projection(self.terminal),reference_terminal=projection(baseline),
                                                     reference_sample_prefix_reproduced=False,scene_offset={} ))
        self.launch=dict(command=['probe-startup-cpu.exe','iso','ffmpeg','absent-card','10','--pad-tape','pad.csv',
                                  '--after-victory-frames','9'],reference='reference',receipt_sha256='a'*64,
                         report_sha256='b'*64,tape_sha256='c'*64,requested_tick_cap=10)
        self.proof=dict(status='replayed-evidence-only',timed_out=False,input_identity_unchanged=True,
                        absent_card_remained_absent=True,child_exit=3,terminal=self.terminal,baseline_terminal=baseline)
        self.rows=[sample(1),sample(2,1),sample(3,1)]
        self.write()

    def write(self, raw=None):
        if raw is None:
            raw=''.join('QA_R100_GATE '+json.dumps(r)+'\n' for r in self.rows)
            raw+='QA_R100_PAD_STATE '+json.dumps(dict(move=1,tick=1,hp=[21,0,0]))+'\n'
            raw+='QA_R100_PAD_STATE '+json.dumps(dict(move=2,tick=3,hp=[20,0,0]))+'\n'
        for name,data in [('launch.json',self.launch),('stdout.log',self.terminal),('comparison.json',self.comparison)]:
            (self.case/name).write_text(json.dumps(data))
        (self.case/'stderr.log').write_bytes(raw.encode())
        for name,key in [('launch.json','launch_sha256'),('stdout.log','stdout_sha256'),
                         ('stderr.log','stderr_sha256'),('comparison.json','comparison_sha256')]:
            self.proof[key]=hashlib.sha256((self.case/name).read_bytes()).hexdigest()
        (self.case/'verification.json').write_text(json.dumps(self.proof))

    def test_count_changes_are_not_records_or_player_kills(self):
        result=summary.summarize(self.case)
        self.assertEqual([r['tick'] for r in result['changes']],[1,2])
        self.assertIsNone(result['changes'][0]['observed_counter_increase'])
        self.assertEqual(result['changes'][1]['observed_counter_increase'],1)
        self.assertEqual(result['changes'][0]['player_hp'],21)
        self.assertNotIn('player_hp',result['changes'][1])
        self.assertEqual(result['latest_gate']['tick'],3)
        self.assertEqual(result['latest_gate']['player_hp'],20)
        self.assertEqual(result['latest_gate']['doors'][0]['flags620'],2)
        self.assertNotIn('opened',result);self.assertNotIn('kills',result)

    def test_initial_existing_counts_stage_changes_and_decreases_are_not_increments(self):
        self.rows=[sample(1,4),sample(2,7,scenario=8),sample(3,2,scenario=8),sample(4,3,scenario=8),
                   sample(5,4,scenario=8,counter=10),sample(6,4,scenario=8,counter=10,alive=7)]
        self.write();changes=summary.summarize(self.case)['changes']
        self.assertEqual([r['observed_counter_increase'] for r in changes],[None,None,None,1,None,None])
        self.assertEqual([r['reason'] for r in changes],['initial','stage_change','counter_decrease',
                                                       'counter_increase','counter_decrease','population_change'])

    def test_frontier_records_never_bridge_an_increment(self):
        self.rows=[sample(1,2),sample(2,5,frontier=1),sample(3,6)]
        self.write();r=summary.summarize(self.case)
        self.assertEqual([v['observed_counter_increase'] for v in r['changes']],[None,None])
        self.assertEqual(r['latest_gate']['frontier'],0)

    def test_each_fixed_file_hash_is_mandatory(self):
        for name in ['launch.json','stdout.log','stderr.log','comparison.json']:
            with self.subTest(name=name):
                self.write();p=self.case/name;p.write_bytes(p.read_bytes()+b'\n')
                with self.assertRaisesRegex(ValueError,'hash differs'):summary.summarize(self.case)

    def test_no_gate_records_is_explicit(self):
        self.rows=[];self.write();r=summary.summarize(self.case)
        self.assertEqual(r['status'],'no-gate-observations');self.assertEqual(r['changes'],[])
        self.assertIsNone(r['latest_gate'])

    def test_half_frame_duplicate_reverse_missing_and_noninteger_samples(self):
        original=copy.deepcopy(self.rows)
        invalid=[dict(sample(1),sample_phase='pre_tick'),dict(sample(1),defeated=True),
                 dict(sample(1),counter=1.5),dict(sample(1),alive='3'),dict(sample(1),tick=True),
                 dict(sample(1),frontier=False),dict(sample(1),battle_stage=None)]
        for row in invalid:
            with self.subTest(row=row):
                self.rows=[row];self.write()
                with self.assertRaises(ValueError):summary.summarize(self.case)
        for rows in [[sample(2),sample(2)],[sample(2),sample(1)],[sample(11)]]:
            self.rows=rows;self.write()
            with self.assertRaises(ValueError):summary.summarize(self.case)
        row=sample(1);del row['doors'];self.rows=[row];self.write()
        with self.assertRaises(KeyError):summary.summarize(self.case)
        self.rows=original;self.write(raw='QA_R100_GATE '+json.dumps(sample(1)))
        with self.assertRaisesRegex(ValueError,'partial'):summary.summarize(self.case)
        self.write(raw='QA_R100_GATE {"tick":1,"tick":2}\n')
        with self.assertRaisesRegex(ValueError,'duplicate JSON'):summary.summarize(self.case)

    def test_strict_standard_receipt_comparison_and_terminal(self):
        mutations=[lambda:self.proof.update(status='observed'),lambda:self.proof.update(timed_out=True),
                   lambda:self.proof.update(input_identity_unchanged=False),lambda:self.proof.update(child_exit=True),
                   lambda:self.proof.update(terminal=dict(self.terminal,ticks=9)),
                   lambda:self.launch.update(command=['run-observed.py']),
                   lambda:self.comparison.update(right_samples=3),
                   lambda:self.comparison['replay_observation']['replay_terminal'].update(frontier='00123456')]
        for change in mutations:
            with self.subTest(change=change):
                self.setUp();change();self.write()
                with self.assertRaises(ValueError):summary.summarize(self.case)

    def test_same_stderr_bytes_are_opened_once(self):
        original=Path.open;opens=[]
        def tracked(path,*args,**kw):
            if path==self.case/'stderr.log':opens.append(args[0] if args else kw.get('mode'))
            return original(path,*args,**kw)
        with patch.object(Path,'open',tracked):summary.summarize(self.case)
        self.assertEqual(opens,['rb'])


if __name__=='__main__':unittest.main()
