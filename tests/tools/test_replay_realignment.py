import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
SCRIPT=Path(__file__).resolve().parents[2]/'tools/diagnose-replay-realignment.py'
SPEC=importlib.util.spec_from_file_location('realign',SCRIPT)
MODULE=importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MODULE)

class RealignmentTests(unittest.TestCase):
    def rows(self,values):
        return ['STATE '+json.dumps(dict(tick=i+1,**r))+'\n' for i,r in enumerate(values)]
    def fixture(self):
        left=self.rows([dict(scene=0,rng=[1]),dict(scene=1,rng=[2]),dict(scene=2,rng=[3])])
        right=self.rows([dict(scene=0,rng=[9]),dict(scene=3,rng=[2]),dict(scene=4,rng=[4])])
        return left,right
    def compare(self,left,right,**kw):
        return MODULE.diagnose(left,right,tag='STATE',before_tick=4,checkpoint_tick=2,**kw)
    def test_first_projected_checkpoint_and_later_nested_difference(self):
        l,r=self.fixture();result=self.compare(l,r,ignore_fields=['scene'])
        self.assertEqual(result['first_difference']['tick'],1)
        self.assertEqual(result['checkpoint']['strict_difference']['field'],'$["scene"]')
        self.assertTrue(result['checkpoint']['projected_match'])
        self.assertEqual(result['checkpoint']['records'][0]['replay']['scene'],3)
        self.assertEqual(result['first_post_alignment_difference']['field'],'$["rng"][0]')
        self.assertEqual(result['first_post_alignment_difference']['tick'],3)
        self.assertFalse(result['strict_full_match'])
        strict=MODULE.CORE.compare_continuous(l,r,'STATE',4)
        self.assertEqual(result['first_difference'],strict['first_difference'])
    def test_no_implicit_ignoring_or_success_when_anchor_differs(self):
        l,r=self.fixture();result=self.compare(l,r)
        self.assertFalse(result['checkpoint']['projected_match'])
        self.assertIsNone(result['first_post_alignment_difference'])
    def test_stability_requires_every_tick_in_requested_span(self):
        l,r=self.fixture();result=self.compare(l,r,stable_span=2,ignore_fields=['scene'])
        self.assertFalse(result['checkpoint']['projected_match'])
        self.assertEqual(result['checkpoint']['projected_difference']['tick'],3)
    def test_tail_gaps_duplicates_truncation_and_nonfinite_reject(self):
        l,r=self.fixture()
        for bad in [r[:-1],r[:2]+r[1:],r[:2]+[r[2].rstrip()],r[:2]+['STATE {"tick":3,"rng":NaN}\n']]:
            with self.subTest(bad=bad):
                with self.assertRaises(ValueError):self.compare(l,bad,ignore_fields=['scene'])
    def test_projection_preserves_exact_types(self):
        l=self.rows([dict(value=1),dict(value=True),dict(value=1)])
        r=self.rows([dict(value=1),dict(value=1),dict(value=1)])
        self.assertEqual(self.compare(l,r)['checkpoint']['projected_difference']['kind'],'type')
    def test_invalid_span_and_field_names_reject(self):
        l,r=self.fixture()
        for kw in [dict(stable_span=0),dict(stable_span=3),dict(ignore_fields=['tick']),dict(ignore_fields=['typo'])]:
            with self.subTest(kw=kw):
                with self.assertRaises(ValueError):self.compare(l,r,**kw)
    def test_cli_mismatch_keeps_failure_exit_and_hashes_captured_logs(self):
        l,r=self.fixture()
        with tempfile.TemporaryDirectory() as tmp:
            a,b=Path(tmp)/'a',Path(tmp)/'b';a.write_text(''.join(l));b.write_text(''.join(r))
            p=subprocess.run([sys.executable,'-B',str(SCRIPT),str(a),str(b),'--tag','STATE',
                              '--before-tick','4','--checkpoint-tick','2','--ignore-field','scene'],capture_output=True,text=True)
            self.assertEqual(p.returncode,1)
            result=json.loads(p.stdout)
            self.assertTrue(result['checkpoint']['projected_match'])
            self.assertEqual(len(result['sources']['baseline']['sha256']),64)
