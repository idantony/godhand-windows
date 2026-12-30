import importlib.util
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
path = Path(__file__).resolve().parents[2] / 'tools/ordinary-combat-policy.py'
if not path.exists():
    path = Path(__file__).with_name('ordinary-combat-policy.py')
spec = importlib.util.spec_from_file_location('combat_policy', path)
bot = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bot)


def ready(tick=1, hp=100, entry=0x10be18, enemies=None):
    if enemies is None:
        enemies=[dict(stamp=7,hp=100,xyz=[0.,0.,1.])]
    return dict(tick=tick,remaining=6000,segment=0,preset=False,
                preview=dict(room=0x104,room_epoch=3,game_state=4,frontier='00000000',player=[hp,tick,entry,0,0,1],xyz=[0.,0.,0.],yaw=0.,enemies=enemies))


class CombatPolicy(unittest.TestCase):
    def test_ko_and_room_exit_never_press_continue(self):
        self.assertEqual(bot.Policy(0x104).decide(ready(hp=0)), ({'finish':True},'ko'))
        r=ready();r['preview']['room']=0x105
        self.assertTrue(bot.Policy(0x104).decide(r)[0]['finish'])

    def test_nearest_and_state_wait_and_no_health_writes(self):
        p=bot.Policy(0x104)
        step,_=p.decide(ready(enemies=[dict(stamp=1,hp=100,xyz=[8.,0.,0.]),dict(stamp=2,hp=100,xyz=[3.,0.,0.])]))
        self.assertEqual(step['walk'],[3.,0.])
        step,reason=p.decide(ready(13,entry=123))
        self.assertEqual(step,{'frames':10})
        self.assertEqual(reason,'wait-noncontrollable-entry')
        self.assertEqual(p.decide(ready(25))[0]['buttons'],0x4000)
        self.assertIn('walk',p.decide(ready(37))[0])

    def test_clear_requires_live_then_continuous_complete_roster(self):
        p=bot.Policy(0x104,clear_ticks=24)
        self.assertEqual(p.decide(ready(enemies=[]))[1],'wait-first-live-enemy')
        p.decide(ready(13));p.decide(ready(25,enemies=[]))
        r=ready(37);del r['preview']['enemies'];p.decide(r)
        p.decide(ready(49,enemies=[]))
        self.assertFalse(p.decide(ready(61,enemies=[]))[0].get('finish',False))
        self.assertTrue(p.decide(ready(73,enemies=[]))[0]['finish'])

    def test_actual_combat_entries_and_preview(self):
        roster = dict(tick=32, room=0x104, room_epoch=3, status=0, count=1, player_yaw_bits=0)
        mob = dict(tick=32, room=0x104, room_epoch=3, hp=16, state=[0,4,1],
                   stamp=6, position_bits=[0x3f800000,0,0])
        for entry in (0x10be18, 0x10c5a8, 0x10d3a8):
            line = dict(tick=32, room=0x104, state=4, player=[72,15,entry,0,11,1],
                        xyz=[0,0,0], frontier='00000000')
            trace = [('QA_NATIVE_STATE', line), ('NATIVE_ENEMY_ROSTER', roster),
                     ('NATIVE_ENEMY_STATE', mob)]
            preview = bot.session.reading([(tag+' '+json.dumps(row)).encode() for tag,row in trace], 32)
            step, why = bot.Policy(0x104).decide(dict(preview=preview,tick=32,remaining=40))
            self.assertEqual(why, 'square')
            self.assertEqual(bot.session.command(step, 40).split()[:3], ['pad','10','16384'])

    def test_stall_budget_bad_boundary(self):
        p=bot.Policy(0x104,stall_ticks=24)
        p.decide(ready());self.assertTrue(p.decide(ready(25))[0]['finish'])
        with self.assertRaises(ValueError):p.decide(ready(25))
        self.assertEqual(bot.Policy(0x104,max_ticks=1).decide(ready(1))[0]['frames'],1)
        r=ready();r['remaining']=0
        self.assertTrue(bot.Policy(0x104).decide(r)[0]['finish'])

    def test_reload_frontier_and_gameplay_wait(self):
        p=bot.Policy(0x104);p.decide(ready())
        r=ready(13);r['preview']['room_epoch']=4
        self.assertEqual(p.decide(r)[1],'room-epoch-changed')
        r=ready();r['preview']['frontier']='00123456'
        self.assertTrue(bot.Policy(0x104).decide(r)[0]['finish'])
        r=ready();r['preview']['game_state']=2
        self.assertEqual(bot.Policy(0x104).decide(r)[0],{'frames':10})

    def test_six_field_prefix_and_extensions(self):
        r=ready();r['preview']['player'].append({'future': 'metadata'})
        self.assertEqual(bot.Policy(0x104).decide(r)[1],'square')
        r=ready();r['preview']['player']=r['preview']['player'][:5]
        self.assertTrue(bot.Policy(0x104).decide(r)[0]['finish'])

    def test_native_ko_without_next_ready(self):
        with tempfile.TemporaryDirectory() as d:
            root=Path(d)
            (root/'stderr.log').write_text('QA_ROUTE_STOP {"tick":13,"segments":0,"reason":"player_dead"}\n')
            self.assertEqual(bot.attach(root,bot.Policy(0x104),timeout=1),'native-player_dead')
            self.assertFalse((root/'input-000.json').exists())
            self.assertFalse(json.loads((root/'policy-terminal.json').read_text())['controller_finished'])

    def test_native_stop_requires_complete_line_and_matching_segments(self):
        with tempfile.TemporaryDirectory() as d:
            root=Path(d);log=root/'stderr.log'
            row='QA_ROUTE_STOP {"tick":13,"segments":0,"reason":"room_changed"}'
            log.write_text(row)
            self.assertIsNone(bot.native_stop(root,1))
            log.write_text(row+'\n')
            self.assertEqual(bot.native_stop(root,1)['reason'],'native-room_changed')
            with self.assertRaises(ValueError):bot.native_stop(root,2)

    def test_protocol_finish_and_immutable_records(self):
        with tempfile.TemporaryDirectory() as d:
            root=Path(d);r=ready(hp=0)
            (root/'ready-000.json').write_text(json.dumps(r))
            self.assertEqual(bot.attach(root,bot.Policy(0x104),timeout=1),'ko')
            command=json.loads((root/'input-000.json').read_text())
            self.assertEqual(command,dict(segment=0,tick=1,step={'finish':True}))
            with self.assertRaises(FileExistsError):bot.attach(root,bot.Policy(0x104),timeout=1)


if __name__ == '__main__':
    unittest.main()
