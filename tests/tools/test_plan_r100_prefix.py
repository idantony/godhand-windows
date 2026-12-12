import importlib.util,json,tempfile,unittest
from pathlib import Path
S=importlib.util.spec_from_file_location('prefix',Path(__file__).parents[2]/'tools/plan-r100-prefix.py')
m=importlib.util.module_from_spec(S);S.loader.exec_module(m)
class Prefix(unittest.TestCase):
 def setUp(self):
  self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup);self.p=Path(self.temp.name)
  self.driver=self.p/'driver.py';self.driver.write_text('# old driver\n')
  self.tape=self.p/'pad-tape.csv';self.tape.write_text('tick,move,buttons,left_x,left_y,right_x,right_y,connected\n10,1,0,0,0,0,0,1\n11,2,0,0,0,0,0,1\n12,3,0,0,0,0,0,1\n')
  self.rows=[dict(move=i,tick=i,scene=i,pad=[0,0,0,0,0,1],hp=[100,0,0],state=[0x02010000,0,0],position_bits=[0]*9,yaw_bits=0,scenario=0,dead=0,target=0,skill=0) for i in range(1,4)]
  self.terminal=dict(ticks=4,phase=0,frontier='00000000')
  self.write()
 def write(self,failed=False):
  self.terminal.update(phase=int(failed),frontier='00292650' if failed else '00000000')
  lines=[]
  for i in range(1,5):
   lines.append('QA_NATIVE_STATE '+json.dumps(dict(tick=i,phase=int(failed and i==4),frontier='00292650' if failed and i==4 else '00000000',player=[100,i,0,0,0,1],xyz=[0]*3)))
   if i<4:lines.append(m.compare.PREFIX+json.dumps(self.rows[i-1]))
  self.trace='\n'.join(lines)+'\nCPU replay host cleanup complete\n'
  (self.p/'stderr.log').write_text(self.trace)
  (self.p/'stdout.log').write_text(json.dumps(self.terminal))
  (self.p/'launch.json').write_text(json.dumps(dict(command=['exe','iso','ffmpeg','absent','4','--pad-tape',str(self.tape),'--after-victory-frames','3'],tape_sha256=m.runner.digest(self.tape),driver_sha256=m.runner.digest(self.driver))))
  self.proof=dict(status='observed',timed_out=False,child_exit=3,input_identity_unchanged=True,absent_card_remained_absent=True,cleanup_complete=True,strict_prefix_matched=True,terminal=self.terminal,last_sample=self.rows[-1])
  self.proof_write()
 def proof_write(self): (self.p/'verification.json').write_text(json.dumps(self.proof))
 def plan(self,**kw):return m.plan_prefix(self.p,legacy_driver=self.driver,**kw)
 def test_complete_cap_gap(self):
  self.assertEqual(self.plan()['through_tick'],3)
  self.assertEqual(self.plan(cap=2)['through_tick'],2)
 def test_failed_tick_excluded(self):
  self.write(True);self.assertEqual(self.plan()['through_tick'],3)
 def test_reject_wrong_requested(self):
  with self.assertRaisesRegex(ValueError,'complete pad prefix 3'):self.plan(requested_through_tick=4)
 def test_explicit_legacy_required(self):
  with self.assertRaisesRegex(ValueError,'legacy'):m.plan_prefix(self.p)
 def test_pinned_trace(self):
  self.proof['trace_sha256']=m.runner.digest(self.p/'stderr.log');self.proof_write()
  self.assertEqual(m.plan_prefix(self.p)['authenticity'],'trace-hash-bound')
  self.proof['trace_sha256']='0'*64;self.proof_write()
  with self.assertRaisesRegex(ValueError,'trace hash'):self.plan()
 def test_wrong_tape(self):
  candidate=self.p/'other.csv';candidate.write_text('wrong')
  with self.assertRaisesRegex(ValueError,'differs'):self.plan(tape=candidate)
 def test_wrong_driver(self):
  self.driver.write_text('changed')
  with self.assertRaisesRegex(ValueError,'legacy'):self.plan()
 def test_failed_verification(self):
  self.proof['timed_out']=True;self.proof_write()
  with self.assertRaisesRegex(ValueError,'verification failed'):self.plan()
 def test_bad_terminal(self):
  (self.p/'stdout.log').write_text(json.dumps(dict(self.terminal,ticks=5)))
  with self.assertRaisesRegex(ValueError,'terminal'):self.plan()
 def test_bad_last_sample(self):
  self.proof['last_sample']=dict(self.rows[-1],tick=9);self.proof_write()
  with self.assertRaisesRegex(ValueError,'last sample'):self.plan()
 def test_truncated(self):
  (self.p/'stderr.log').write_text(self.trace.rstrip())
  with self.assertRaisesRegex(ValueError,'truncated'):self.plan()
 def test_native_gap(self):
  (self.p/'stderr.log').write_text(self.trace.replace('"tick": 2, "phase"','"tick": 9, "phase"'))
  with self.assertRaisesRegex(ValueError,'discontinuous'):self.plan()
 def test_pad_duplicate(self):
  (self.p/'stderr.log').write_text(self.trace+m.compare.PREFIX+json.dumps(self.rows[-1])+'\n')
  with self.assertRaisesRegex(ValueError,'increasing'):self.plan()
 def test_native_mismatch(self):
  (self.p/'stderr.log').write_text(self.trace.replace('"player": [100','"player": [99',1))
  with self.assertRaisesRegex(ValueError,'witness mismatch'):self.plan()
 def test_control_mismatch(self):
  self.rows[0]['pad'][0]=1;self.write()
  with self.assertRaisesRegex(ValueError,'pinned tape'):self.plan()
 def test_missing_verification(self):
  (self.p/'verification.json').unlink()
  with self.assertRaises(FileNotFoundError):self.plan()
 def test_missing_cleanup(self):
  (self.p/'stderr.log').write_text(self.trace.replace('CPU replay host cleanup complete\n',''))
  with self.assertRaisesRegex(ValueError,'cleanup'):self.plan()
 def test_duplicate_json(self):
  (self.p/'stderr.log').write_text(self.trace.replace('"phase": 0','"phase": 0, "phase": 0',1))
  with self.assertRaisesRegex(ValueError,'duplicate JSON'):self.plan()
 def test_observed_is_only_evidence(self):
  result=self.plan(observed_case=self.p)['observed_comparison']
  self.assertTrue(result['strict_match'])
  self.assertIn('not-reference-authentication',result['evidence_status'])
if __name__=='__main__':unittest.main()
