import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
SPEC=importlib.util.spec_from_file_location('enemy_observation',Path(__file__).resolve().parents[2]/'tools/enemy_observation.py')
M=importlib.util.module_from_spec(SPEC);SPEC.loader.exec_module(M)
class EnemyObservation(unittest.TestCase):
    def setUp(self):
        temp=tempfile.TemporaryDirectory();self.addCleanup(temp.cleanup);self.path=Path(temp.name)/'stderr.log'
        self.request={'first_tick':2,'last_tick':3}
    def rows(self,change=None):
        rows=[]
        for tick in (2,3):
            actor=dict(tick=tick,room=257,room_epoch=7,handle=526,kind=514,dependency=515,stamp=13,hp=68,state=[0,108,1],position_bits=[1,2,3],yaw_bits=4,actor_flags=0,cooldown_bits=0)
            roster=dict(tick=tick,room=257,room_epoch=7,count=1,status=0,player_yaw_bits=5)
            rows.extend([('NATIVE_ENEMY_STATE',actor),('NATIVE_ENEMY_ROSTER',roster)])
        if change:change(rows)
        self.path.write_text(''.join(tag+' '+json.dumps(row)+'\n' for tag,row in rows))
    def test_disabled_and_explicit_bounded_command(self):
        cmd=['cpu'];self.assertIsNone(M.prepare(None,3,cmd));self.assertEqual(cmd,['cpu'])
        M.prepare([2,3],3,cmd);self.assertEqual(cmd,['cpu','--observe-enemies','2','3'])
        for request in ([0,3],[3,2],[2,4],[True,3],[2]):
            with self.assertRaises(ValueError):M.prepare(request,3,[])
        self.assertEqual(M.strip_argv(cmd),['cpu'])
    def test_complete_identity_counts_and_player_yaw(self):
        self.rows();r=M.verify(self.path,self.request,3)['enemy_observation']
        self.assertTrue(r['complete']);self.assertEqual((r['observed_ticks'],r['enemy_rows']),(2,2))
    def test_missing_duplicate_and_outside_window_reject(self):
        for change in (lambda r:r.pop(),lambda r:r.extend(r[:2]),lambda r:r[0][1].update(tick=1),lambda r:r[1][1].update(count=2),lambda r:r[1][1].update(status=1),lambda r:r[0][1].update(room_epoch=8)):
            self.rows(change)
            with self.assertRaises(ValueError):M.verify(self.path,self.request,3)
    def test_zero_roster_and_early_stop_are_honest(self):
        self.path.write_text('NATIVE_ENEMY_ROSTER '+json.dumps(dict(tick=2,room=257,room_epoch=7,count=0,status=0,player_yaw_bits=1))+'\n')
        r=M.verify(self.path,self.request,2)['enemy_observation'];self.assertFalse(r['complete']);self.assertEqual(r['enemy_rows'],0)

    def test_zero_epoch_does_not_claim_live_empty_world(self):
        self.path.write_text('NATIVE_ENEMY_ROSTER '+json.dumps(dict(tick=2,room=257,room_epoch=0,count=0,status=0,player_yaw_bits=1))+'\n')
        r=M.verify(self.path,self.request,2)['enemy_observation']
        self.assertEqual(r['zero_room_epoch_ticks'],[2])
        self.assertEqual(r['nonzero_room_epoch_ticks'],0)
