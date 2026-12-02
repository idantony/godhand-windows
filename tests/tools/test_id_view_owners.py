import importlib.util
import json
from pathlib import Path
import unittest
SPEC=importlib.util.spec_from_file_location('id_views',Path(__file__).resolve().parents[2]/'tools/summarize-id-view-owners.py')
MODULE=importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MODULE)
class IdViewTests(unittest.TestCase):
    def test_all_slots_and_parts_retained(self):
        rows=[dict(slot=s,part=p,bytes=13,classification=c) for s,p,c in
              [(1,'data','contained'),(29,'data','unmatched'),(29,'texture','out-of-bounds')]]
        result=MODULE.summarize(['other\n']+['QA_ID_VIEW_OWNER '+json.dumps(r) for r in rows])
        self.assertEqual(result['records'],rows)
        self.assertEqual(result['classification_counts'],{'contained':1,'unmatched':1,'out-of-bounds':1})
    def test_no_observation_is_not_success(self):
        with self.assertRaises(ValueError):MODULE.summarize(['old log'])
    def test_invalid_observation_rejected(self):
        with self.assertRaises(ValueError):MODULE.summarize(['QA_ID_VIEW_OWNER '+json.dumps(dict(slot=32,part='data',bytes=0,classification='empty'))])
    def test_join_existing_heap_snapshot_without_inventing_owner(self):
        row=dict(slot=29,part='data',bytes=13,pointer='1010',classification='unmatched')
        heap=dict(call_stacks=[dict(frames=['0x1=?'],allocations=[dict(pointer='0x1000',bytes=32)])])
        r=MODULE.summarize(['QA_ID_VIEW_OWNER '+json.dumps(row)],heap)['records'][0]
        self.assertEqual(r['classification'],'unmatched')
        self.assertEqual(r['live_heap_matches'][0]['offset'],16)
        self.assertEqual(r['live_heap_matches'][0]['bytes'],32)
        row['bytes']=17
        self.assertEqual(MODULE.summarize(['QA_ID_VIEW_OWNER '+json.dumps(row)],heap)['records'][0]['live_heap_matches'],[])
