"""Cross-room CPU observation summaries, using synthetic sealed evidence."""
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location('combat', Path(__file__).resolve().parents[2] / 'tools/summarize-cpu-combat.py')
TOOL = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)


class CombatRoomTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.case = Path(self.temp.name)

    def make(self, room=259, mutate=None, missing=None, entry=False):
        state = dict(tick=2, room=room, phase=0, frontier='00000000', xyz=[0,0,0], player=[10])
        enemy = dict(tick=2, room=room, room_epoch=4, handle=7, stamp=0, hp=74, position_bits=[0,0,0])
        roster = dict(tick=2, room=room, room_epoch=4, count=1, status=0, player_yaw_bits=0)
        post = dict(tick=2, room=room, completed=True, room_known=False, epoch=None,
                    defeats=None, dead2=None, dead16=None, door_bit29=None, area15_known=False, area15_inside=None)
        if room == 258:
            post.update(room_known=True, epoch=4, defeats=6, dead2=True, dead16=True, door_bit29=True)
        rows = {'NATIVE_ENEMY_STATE':enemy, 'NATIVE_ENEMY_ROSTER':roster, 'QA_R102_ROOM_POST':post, 'QA_NATIVE_STATE':state}
        if mutate:
            mutate(rows)
        lines=[]
        if entry:
            # A real R102 observation preceding the new room, never carried into R103.
            for tag,row in rows.items():
                old=dict(row,tick=1,room=258)
                if tag in ('NATIVE_ENEMY_STATE','NATIVE_ENEMY_ROSTER'):
                    old['room_epoch']=3
                if tag == 'QA_R102_ROOM_POST':
                    old.update(room_known=True,epoch=3,defeats=6,dead2=True,dead16=True,door_bit29=True)
                lines.append(tag+' '+json.dumps(old)+'\n')
        lines += [tag+' '+json.dumps(row)+'\n' for tag,row in rows.items() if tag != missing]
        data=''.join(lines).encode()
        (self.case/'stderr.log').write_bytes(data)
        comparison=json.dumps({'status':'matched'}).encode()
        (self.case/'comparison.json').write_bytes(comparison)
        (self.case/'verification.json').write_text(json.dumps(dict(status='verified-prefix',
            trace_sha256=hashlib.sha256(data).hexdigest(), comparison_sha256=hashlib.sha256(comparison).hexdigest(), terminal=state)))
        (self.case/'launch.json').write_text(json.dumps({'r102_room_observation_requested':{'first_tick':1 if entry else 2,'last_tick':2}}))
        return TOOL.summarize(self.case,[2])

    def test_r103_and_other_room_sample_without_claiming_r102(self):
        for room in (259,260,512):
            with self.subTest(room=room):
                report=self.make(room)
                self.assertEqual(report['missing_ticks'],[])
                self.assertEqual(report['positions'][0]['room'],room)
                self.assertEqual(report['positions'][0]['epoch'],4)
                self.assertIsNone(report['last_complete_r102'])
                self.assertEqual(report['integrity']['status'],'verified')

    def test_last_complete_r102_is_retained_not_replaced(self):
        report=self.make(entry=True)
        self.assertEqual(report['positions'][0]['room'],259)
        self.assertEqual(report['last_complete_r102']['tick'],1)
        self.assertEqual(report['last_complete_r102']['epoch'],3)

    def test_r102_still_requires_actual_owner(self):
        report=self.make(258)
        self.assertEqual(report['last_complete_r102']['tick'],2)
        for patch in ({'epoch':None}, {'epoch':5}, {'room_known':False}, {'defeats':None}):
            with self.subTest(patch=patch):
                report=self.make(258,lambda r:r['QA_R102_ROOM_POST'].update(patch))
                self.assertEqual(report['missing_ticks'],[2])
                self.assertIsNone(report['last_complete_r102'])

    def test_false_non_r102_owner_and_incomplete_rejected(self):
        for tag,patch in [('QA_R102_ROOM_POST',{'room':258}),('QA_R102_ROOM_POST',{'epoch':4}),
                          ('QA_R102_ROOM_POST',{'room_known':True}),('QA_R102_ROOM_POST',{'defeats':6}),
                          ('QA_R102_ROOM_POST',{'completed':False}),('QA_R102_ROOM_POST',{'area15_known':True}),
                          ('QA_NATIVE_STATE',{'phase':1,'frontier':'12345678'}),
                          ('NATIVE_ENEMY_STATE',{'room_epoch':5}),('NATIVE_ENEMY_STATE',{'room':258}),
                          ('QA_NATIVE_STATE',{'room':258}),('NATIVE_ENEMY_ROSTER',{'room_epoch':0})]:
            with self.subTest(tag=tag,patch=patch):
                report=self.make(mutate=lambda r:r[tag].update(patch))
                self.assertEqual(report['missing_ticks'],[2])

    def test_declared_missing_observation_does_not_gain_evidence(self):
        for tag in ('QA_R102_ROOM_POST','QA_NATIVE_STATE','NATIVE_ENEMY_STATE','NATIVE_ENEMY_ROSTER'):
            with self.subTest(tag=tag):
                report=self.make(missing=tag)
                self.assertEqual(report['missing_ticks'],[2])
                self.assertIsNone(report['last_complete_r102'])

    def test_tampered_trace_discards_positions(self):
        self.make()
        with (self.case/'stderr.log').open('ab') as stream:
            stream.write(b'changed\n')
        result=TOOL.summarize(self.case,[2])
        self.assertEqual(result['integrity']['status'],'failed')
        self.assertEqual(result['missing_ticks'],[2])

    def test_duplicate_json_and_truncated_record_fail_integrity(self):
        for suffix in (b'QA_R102_ROOM_POST {"tick":2,"tick":2}\n', b'QA_R102_ROOM_POST {"tick":2'):
            self.make()
            with (self.case/'stderr.log').open('ab') as stream:
                stream.write(suffix)
            data=(self.case/'stderr.log').read_bytes()
            proof=json.loads((self.case/'verification.json').read_text())
            proof['trace_sha256']=hashlib.sha256(data).hexdigest()
            (self.case/'verification.json').write_text(json.dumps(proof))
            result=TOOL.summarize(self.case,[2])
            self.assertEqual(result['integrity']['status'],'failed')
            self.assertEqual(result['missing_ticks'],[2])


if __name__ == '__main__':
    unittest.main()
