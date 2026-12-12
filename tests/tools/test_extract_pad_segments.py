import contextlib
import io
from unittest.mock import patch
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SPEC=importlib.util.spec_from_file_location('extract',Path(__file__).resolve().parents[2]/'tools/extract-pad-segments.py')
TOOL=importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)


class ExtractPadSegmentsTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)
        self.source=self.root/'raw.txt'
        self.samples=[[0,0,0,0,0,0,0,0], [65535,-32768,32767,-1,2,255,1,1],
                      [65535,-32768,32767,-1,2,255,1,1], [0,0,0,0,0,0,0,0]]
        self.text='\n'.join(' '.join(map(str,[i,*row])) for i,row in enumerate(self.samples))+'\n'
        self.source.write_bytes(self.text.encode())

    def test_half_open_range_compression_and_roundtrip(self):
        plan=TOOL.extract(self.source,1,4,hashlib.sha256(self.text.encode()).hexdigest(),20)
        self.assertEqual([s['frames'] for s in plan['segments']],[2,1])
        self.assertEqual(plan['segments'][1]['connected'],0)
        rows,end=TOOL.REPLAY.segment_samples([],0,plan)
        self.assertEqual([r[1:] for r in rows],self.samples[1:4])
        self.assertEqual(end,3)
        self.assertEqual(plan['source']['index_range_half_open'],[1,4])
        self.assertEqual(plan['source']['state_tick_range_inclusive'],[2,4])
        self.assertEqual(plan['source']['replay']['state_tick_range_inclusive'],[21,23])

    def test_first_and_last_single_samples(self):
        for first,end in [(0,1),(3,4),(0,4)]:
            plan=TOOL.extract(self.source,first,end,after_tick=0)
            rows,_=TOOL.REPLAY.segment_samples([],0,plan)
            self.assertEqual([r[1:] for r in rows],self.samples[first:end])

    def test_range_and_destination_limits(self):
        for first,end in [(-1,2),(0,0),(3,2),(0,5),(True,2),(0,100001)]:
            with self.subTest(first=first,end=end),self.assertRaises(ValueError):
                TOOL.extract(self.source,first,end)
        for after in (-1,True,99999,100001):
            with self.subTest(after=after),self.assertRaises(ValueError):
                TOOL.extract(self.source,0,4,after_tick=after)
        self.assertEqual(TOOL.extract(self.source,0,4,after_tick=99996)['source']['replay']['state_tick_range_inclusive'],[99997,100000])

    def test_hash_pin_rejects_mismatch_and_bad_shape(self):
        for value in ('0'*64,'bad',True):
            with self.subTest(value=value),self.assertRaises(ValueError):
                TOOL.extract(self.source,0,1,value)

    def test_strict_existing_tape_parser_and_whitespace_format(self):
        self.source.write_text(self.text.replace('\n','\t'))
        self.assertEqual(sum(s['frames'] for s in TOOL.extract(self.source,0,4)['segments']),4)
        for text in ('',self.text.replace('1 65535','2 65535'),self.text+'1',
                     self.text.replace('-32768','-32769'),self.text.replace('65535','0xff'),
                     self.text.replace('255','256'),self.text.replace('0 0 0 0 0 0 0 0 0','0 0 0 0 0 0 0 0 2')):
            self.source.write_text(text)
            with self.subTest(text=text[:40]),self.assertRaises(ValueError):
                TOOL.extract(self.source,0,1)

    def test_fresh_output_and_comparison(self):
        plan=TOOL.extract(self.source,1,4)
        output=self.root/'segments.json'
        TOOL.write_fresh(output,plan)
        checked=TOOL.extract(self.source,1,4,compare_segments=output)
        self.assertEqual(checked['source']['comparison']['status'],'identical-expanded-samples')
        before=output.read_bytes()
        with self.assertRaises(FileExistsError):
            TOOL.write_fresh(output,plan)
        self.assertEqual(output.read_bytes(),before)
        plan['segments'][0]['frames']=1
        output.write_text(json.dumps(plan))
        with self.assertRaisesRegex(ValueError,'expand differently'):
            TOOL.extract(self.source,1,4,compare_segments=output)
        output.write_text('{"segments":[],"segments":[]}')
        with self.assertRaises(ValueError):
            TOOL.extract(self.source,1,4,compare_segments=output)

    def test_cli_writes_usable_json_and_distinct_source_output_hashes(self):
        output=self.root/'cli.json'
        stdout=io.StringIO()
        with patch('sys.argv',['extract',str(self.source),'--first','0','--end','4','--output',str(output)]),contextlib.redirect_stdout(stdout):
            TOOL.main()
        report=json.loads(stdout.getvalue())
        self.assertEqual(report['output_sha256'],hashlib.sha256(output.read_bytes()).hexdigest())
        self.assertEqual(report['source']['sha256'],hashlib.sha256(self.source.read_bytes()).hexdigest())
        rows,end=TOOL.REPLAY.segment_samples([],0,json.loads(output.read_bytes()))
        self.assertEqual(end,4)
        self.assertEqual([r[1:] for r in rows],self.samples)


if __name__ == '__main__':
    unittest.main()
