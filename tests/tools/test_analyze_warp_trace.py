import copy
import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

SPEC=importlib.util.spec_from_file_location('warp_analysis',Path(__file__).resolve().parents[2]/'tools/analyze-warp-trace.py')
tool=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(tool)


def bits(value):return f'{struct.unpack("<I",struct.pack("<f",value))[0]:08X}'


def packet(width=512,height=512):
    xy=[(50,50),(0,0),(100,0),(100,100),(0,100),(0,0)]
    vertices=[dict(xy=[x*16,y*16],stq_bits=[bits(x/100),bits(y/100),bits(1)]) for x,y in xy]
    return dict(stage='source_trace',scene_serial=7,slot=2,serial=3,pc='00000004',
                tex0=f'{((width.bit_length()-1)<<26)|((height.bit_length()-1)<<30):016X}',vertices=vertices)


def source():return dict(scene=7,slot=2,serial=3,pc='00000004',ot_known=True,ot_rank=8,source_kind='authored-test')


class WarpAnalysis(unittest.TestCase):
    def trace(self,root,src=None,pkt=None):
        path=root/'trace.log';path.write_text('QA_WARP_SOURCE '+json.dumps(src or source())+'\nQA_WARP_BOUNDS '+json.dumps(pkt or packet())+'\n');return path

    def test_two_recorded_texture_domains_project_without_assuming_buffer_height(self):
        a=tool.project(packet(),[0,0],[75,25])['samples'][0]
        b=tool.project(packet(256,256),[0,0],[75,25])['samples'][0]
        self.assertAlmostEqual(a['u_texels'],384);self.assertAlmostEqual(a['v_texels'],128)
        self.assertAlmostEqual(b['u_texels'],192);self.assertAlmostEqual(b['v_texels'],64)
        self.assertEqual(tool.texture('2000000664120000')['height'],512)
        self.assertEqual(tool.texture('2000000620113C00')['height'],256)

    def test_perspective_q_origin_and_uncovered_point(self):
        p=packet()
        for v in p['vertices']:
            v['xy']=[n+32 for n in v['xy']];v['stq_bits'][2]=bits(2)
        self.assertAlmostEqual(tool.project(p,[32,32],[75,25])['samples'][0]['u_texels'],192)
        self.assertFalse(tool.project(p,[32,32],[-1,-1])['covered_by_fan'])

    def test_shared_fan_boundary_keeps_all_candidate_triangles(self):
        self.assertEqual(len(tool.project(packet(),[0,0],[50,50])['samples']),4)

    def test_stream_pairs_and_hashes_unchanged_input(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=self.trace(Path(tmp));before=path.read_bytes();result=tool.analyze(path,[7],[[75,25]],[0,0])
            self.assertEqual(result['paired_calls_in_trace'],1)
            self.assertEqual(result['calls'][0]['source']['ot_rank'],8)
            self.assertEqual(path.read_bytes(),before)
            self.assertEqual(len(result['trace_sha256']),64)
            with self.assertRaisesRegex(ValueError,'no paired'):tool.analyze(path,[8],[[1,2]],[0,0])

    def test_mismatched_missing_duplicate_unknown_and_truncated_evidence_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            for key,value in [('slot',99),('pc','00000005'),('scene_serial',8)]:
                p=packet();p[key]=value
                with self.subTest(key=key),self.assertRaisesRegex(ValueError,'identity'):
                    tool.analyze(self.trace(root,pkt=p),[7],[[1,2]],[0,0])
            src=source();src['ot_known']=False
            with self.assertRaisesRegex(ValueError,'unknown'):tool.analyze(self.trace(root,src=src),[7],[[1,2]],[0,0])
            for text in ['QA_WARP_SOURCE '+json.dumps(source())+'\n',
                         'QA_WARP_BOUNDS '+json.dumps(packet())+'\n',
                         'QA_WARP_SOURCE '+json.dumps(source()),
                         'QA_WARP_SOURCE '+json.dumps(source())+'\nQA_WARP_SOURCE '+json.dumps(source())+'\n']:
                path=root/'trace.log';path.write_text(text)
                with self.assertRaises(ValueError):tool.analyze(path,[7],[[1,2]],[0,0])

    def test_existing_output_refused_before_opening_missing_trace(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);output=root/'retained.json';output.write_text('retained')
            result=subprocess.run([sys.executable,'-B',str(Path(tool.__file__)),
                '--trace',str(root/'missing.log'),'--scene','7','--point','1','2',
                '--origin','0','0','--output',str(output)],capture_output=True,text=True)
            self.assertNotEqual(result.returncode,0)
            self.assertIn('output already exists',result.stderr)
            self.assertEqual(output.read_text(),'retained')

    def test_nonfinite_or_zero_q_does_not_make_a_mapping(self):
        for value in (float('nan'),0):
            p=packet()
            for v in p['vertices']:v['stq_bits'][2]=bits(value)
            with self.assertRaises(ValueError):tool.project(p,[0,0],[75,25])


if __name__=='__main__':unittest.main()
