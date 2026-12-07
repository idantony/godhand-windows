import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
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
        self.assertEqual(r['zero_room_epoch_rosters']['count'],1)
        self.assertEqual(r['zero_room_epoch_rosters']['first_tick'],2)
        self.assertIn('not proof',r['zero_room_epoch_rosters']['meaning'])
        self.assertEqual(r['nonzero_room_epoch_ticks'],0)

    def test_streams_long_prefix_without_read_text(self):
        self.rows()
        records=self.path.read_text()
        self.path.write_text('UNRELATED_REPLAY_LINE {}\n'*10000+records)
        with patch.object(Path,'read_text',side_effect=AssertionError('whole log read forbidden')):
            result=M.verify(self.path,self.request,3)['enemy_observation']
        self.assertEqual(result['observed_ticks'],2)
        self.assertEqual(result['enemy_rows'],2)

    def test_truncated_actual_line_rejected_even_after_window(self):
        self.rows()
        with self.path.open('a') as stream:
            stream.write('UNRELATED_INCOMPLETE_LINE')
        with self.assertRaisesRegex(ValueError,'incomplete'):
            M.verify(self.path,self.request,3)

    def test_duplicate_handle_rejected_while_streaming_current_roster(self):
        self.rows(lambda rows: rows.insert(1, ('NATIVE_ENEMY_STATE', dict(rows[0][1]))))
        with self.assertRaisesRegex(ValueError, 'duplicate enemy handle'):
            M.verify(self.path, self.request, 3)

    def test_resource_snapshots_are_optional_raw_and_strict(self):
        known=dict(known=True, heat=dict(max_bits=0x7fa01234, current_bits=0, peak_bits=0x80000000, mode=0, level=0),
                   save=dict(money=0, ledger_count=0xffffffff), last_award_kind=0,
                   player_known=True, player=dict(event4f0=0, flags15f4=0))
        unknown=dict(known=False, heat=None, save=None, last_award_kind=None, player_known=False, player=None)
        self.rows(lambda rows: [rows[i][1].update(resources=value) for i,value in ((1,known),(3,unknown))])
        result=M.verify(self.path,self.request,3)['enemy_observation']['resources']
        self.assertEqual((result['rows'],result['known'],result['unknown']),(2,1,1))
        import copy
        changes=(lambda r:r.update(known=1),lambda r:r['heat'].update(mode=256),
                 lambda r:r['heat'].update(current_bits=1.0),lambda r:r['save'].update(money=True),
                 lambda r:r['player'].update(event4f0=-1),lambda r:r.update(player_known=False),
                 lambda r:r.update(known=False),lambda r:r.update(extra=0))
        for change in changes:
            bad=copy.deepcopy(known);change(bad)
            with self.assertRaises(ValueError):M._resources(bad)
        bad=dict(unknown,heat=0)
        with self.assertRaises(ValueError):M._resources(bad)
        self.rows(lambda rows:rows[1][1].update(resources=known))
        with self.assertRaisesRegex(ValueError,'missing resource'):M.verify(self.path,self.request,3)

