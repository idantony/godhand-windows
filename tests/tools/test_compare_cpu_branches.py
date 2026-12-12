"""Synthetic CPU branch receipts; no game or original assets required."""
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

PATH = Path(__file__).resolve().parents[2] / 'tools/compare-cpu-branches.py'
SPEC = importlib.util.spec_from_file_location('branches', PATH)
TOOL = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def write(path, value):
    path.write_text(json.dumps(value), encoding='utf-8')


def state(tick):
    return dict(tick=tick, room=258, state=4, scene=tick, phase=0, frontier='00000000',
                rng=[0, 1], player=[1, 0, 0, 0, 0, 1], xyz=[0, 0, 0],
                title=[0]*6, card=[0]*5, input=[0]*8)


class BranchTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.reference = self.root / 'reference'
        self.reference.mkdir()
        baseline = ''.join(self.frame(t, state(t), [0]*8) for t in range(1, 7)).encode()
        (self.reference / 'stderr.log').write_bytes(baseline)
        self.baseline_sha = sha(baseline)

    def frame(self, tick, row, control, observations=''):
        return ('QA_R200_APPLIED ' + ' '.join(map(str, [tick-1] + control)) + '\n' + observations +
                'QA_NATIVE_STATE ' + json.dumps(row) + '\n')

    def make(self, name, change=False, observations=False, end=6, unknown=False):
        path = self.root / name
        path.mkdir()
        text, tape = '', ''
        room = TOOL.ROOM.Observer(4, end) if observations else TOOL.ROOM.Observer()
        for tick in range(1, end+1):
            row = state(tick)
            control = [0]*8
            if change and tick >= 4:
                control[0] = 8192
            if change and tick >= 5:
                row['player'][0] = 2
                row['xyz'][0] = 123
            observed = ''
            if observations and tick >= 4:
                epoch = 0 if unknown else 1
                actor = dict(tick=tick, room=258, room_epoch=epoch, handle=7, kind=0x220, dependency=0x220,
                             stamp=4, hp=99 if change else 100, yaw_bits=0, actor_flags=0, cooldown_bits=0,
                             state=[1, 0, 0], position_bits=[0]*3)
                if epoch:
                    observed += 'NATIVE_ENEMY_STATE ' + json.dumps(actor) + '\n'
                observed += 'NATIVE_ENEMY_ROSTER ' + json.dumps(dict(tick=tick, room=258, room_epoch=epoch,
                            count=int(bool(epoch)), status=0, player_yaw_bits=0)) + '\n'
                observed += TOOL.ROOM.TAG + json.dumps(dict(tick=tick, room=258, completed=True, room_known=True,
                            epoch=1, defeats=int(change), dead2=True, dead16=True, door_bit29=False,
                            area15_known=True, area15_inside=False)) + '\n'
            fragment = self.frame(tick, row, control, observed)
            for line in fragment.splitlines():
                room.feed(line)
            text += fragment
            tape += ' '.join(map(str, [tick-1] + control)) + '\n'
        text += 'CPU replay host cleanup complete\n'
        (path / 'stderr.log').write_bytes(text.encode())
        (path / 'tape.txt').write_bytes(tape.encode())
        launch = dict(reference=str(self.reference), baseline_sha256=self.baseline_sha, through_tick=3,
                      reference_tape_sha256='same', exe_sha256='same', card_before={},
                      argv=['exe', '--raw-r200-tape', str(path/'tape.txt')], tape_sha256=sha(tape.encode()))
        comparison = dict(status='matched', from_tick=1, through_tick=3, raw_from_index=0, raw_through_index=2,
                          matched={'raw':3,'state':3}, selected_fields='all JSON fields', explicitly_ignored_fields=[],
                          baseline_sha256=self.baseline_sha, buffered_unconsumed_bytes=0, child_exit=0,
                          owned_child={'returncode':0,'stopped_by_runner':False}, consumed_prefix_sha256=sha(text.encode()),
                          consumed_complete_bytes=len(text.encode()))
        write(path/'comparison.json', comparison)
        proof = dict(status='verified-prefix', through_tick=3, compared={'raw':3,'state':3}, applied_samples=end,
                     terminal=row, exit=0, host_cleanup={'status':'complete'}, trace_sha256=sha(text.encode()),
                     comparison_sha256=sha((path/'comparison.json').read_bytes()))
        if observations:
            request = dict(first_tick=4,last_tick=end,sampling='post-tick read-only host roster')
            launch['enemy_observation_requested'] = request
            launch['r102_room_observation_requested'] = dict(first_tick=4,last_tick=end)
            proof.update(TOOL.ENEMY.verify(path/'stderr.log', request, end))
            proof.update(TOOL.ROOM.finalize(room, end))
        write(path/'launch.json', launch)
        write(path/'verification.json', proof)
        return path

    def reseal(self, path, text):
        data = text.encode()
        (path/'stderr.log').write_bytes(data)
        c = TOOL.load(path/'comparison.json')
        c.update(consumed_prefix_sha256=sha(data), consumed_complete_bytes=len(data))
        write(path/'comparison.json', c)
        p = TOOL.load(path/'verification.json')
        p.update(trace_sha256=sha(data), comparison_sha256=sha((path/'comparison.json').read_bytes()))
        write(path/'verification.json', p)

    def test_first_differences_and_unequal_ranges(self):
        a, b = self.make('a', observations=True), self.make('b', True, True, end=7)
        report = TOOL.compare(a, b)
        self.assertEqual(report['common_prefix'], [1,3])
        self.assertEqual(report['completed_state_comparison_range'], [1,6])
        for name, tick in [('controls',4),('player',5),('xyz',5),('game_state',5),('enemy_observation',4),('room_observation',4)]:
            self.assertEqual(report['first_differences'][name]['tick'], tick)
        self.assertIsNone(report['first_differences']['other_state'])
        self.assertEqual(report['observation_ranges']['enemy'], [[4,6]])

    def test_unobserved_and_unknown_are_not_empty_world(self):
        for obs in (False, True):
            with self.subTest(observations=obs):
                a, b = self.make('a'+str(obs), observations=obs, unknown=True), self.make('b'+str(obs), observations=obs, unknown=True)
                result = TOOL.compare(a,b)
                self.assertEqual(result['observation_ranges']['enemy'], [])
                self.assertIsNone(result['first_differences']['enemy_observation'])

    def test_hash_tamper(self):
        a,b=self.make('a'),self.make('b')
        with (b/'stderr.log').open('ab') as stream:
            stream.write(b'changed\n')
        with self.assertRaisesRegex(ValueError,'hash'):
            TOOL.compare(a,b)

    def test_comparison_hash_and_missing_file(self):
        a,b=self.make('a'),self.make('b')
        (b/'comparison.json').write_text('{}')
        with self.assertRaisesRegex(ValueError,'comparison hash'):
            TOOL.compare(a,b)
        (b/'comparison.json').unlink()
        with self.assertRaises(OSError):
            TOOL.compare(a,b)

    def test_resealed_discontinuities_and_noninteger(self):
        a,b=self.make('a'),self.make('b')
        original=(b/'stderr.log').read_text()
        for old,new in [('QA_R200_APPLIED 3 ','QA_R200_APPLIED 2 '), ('"tick": 4','"tick": true'),
                        ('"tick": 4','"tick": 5'), ('"player": [1,','"player": [false,')]:
            with self.subTest(new=new):
                self.reseal(b,original.replace(old,new,1))
                with self.assertRaises(ValueError):
                    TOOL.compare(a,b)
        self.reseal(b,original[:-1])
        with self.assertRaisesRegex(ValueError,'incomplete'):
            TOOL.compare(a,b)

    def test_fake_prefix_and_tape(self):
        a,b=self.make('a'),self.make('b')
        original=(b/'stderr.log').read_text()
        self.reseal(b, original.replace('"scene": 2','"scene": 999'))
        with self.assertRaisesRegex(ValueError,'common prefix'):
            TOOL.compare(a,b)
        self.reseal(b,original)
        (b/'tape.txt').write_text('')
        with self.assertRaisesRegex(ValueError,'tape'):
            TOOL.compare(a,b)

    def test_missing_observation_and_terminal_mismatch(self):
        a,b=self.make('a',observations=True),self.make('b',observations=True)
        text=(b/'stderr.log').read_text()
        self.reseal(b,'\n'.join(line for line in text.split('\n') if not (line.startswith('NATIVE_ENEMY_ROSTER ') and '"tick": 4' in line)))
        with self.assertRaises(ValueError):
            TOOL.compare(a,b)
        self.reseal(b,text)
        proof=TOOL.load(b/'verification.json')
        proof['terminal']['scene']=123
        write(b/'verification.json',proof)
        with self.assertRaisesRegex(ValueError,'terminal'):
            TOOL.compare(a,b)

    def test_resealed_false_full_prefix_claim(self):
        a,b=self.make('a'),self.make('b')
        c=TOOL.load(b/'comparison.json')
        c['explicitly_ignored_fields']=['xyz']
        write(b/'comparison.json',c)
        p=TOOL.load(b/'verification.json')
        p['comparison_sha256']=sha((b/'comparison.json').read_bytes())
        write(b/'verification.json',p)
        with self.assertRaisesRegex(ValueError,'complete prefix'):
            TOOL.compare(a,b)

    def test_partial_terminal_is_not_compared_as_complete_state(self):
        a,b=self.make('a'),self.make('b')
        text=(b/'stderr.log').read_text()
        rows=text.splitlines()
        for index,line in enumerate(rows):
            if line.startswith('QA_NATIVE_STATE ') and '"tick": 6' in line:
                row=json.loads(line.split(' ',1)[1])
                row.update(phase=1,frontier='12345678',xyz=[999,0,0])
                rows[index]='QA_NATIVE_STATE '+json.dumps(row)
        self.reseal(b,'\n'.join(rows)+'\n')
        proof=TOOL.load(b/'verification.json')
        proof['terminal']=row
        write(b/'verification.json',proof)
        result=TOOL.compare(a,b)
        self.assertEqual(result['completed_state_comparison_range'],[1,5])
        self.assertIsNone(result['first_differences']['xyz'])
        self.assertEqual(result['cases'][1]['terminal']['xyz'],[999,0,0])

    def test_bad_reference_and_cleanup_order(self):
        a,b=self.make('a'),self.make('b')
        (self.reference/'stderr.log').write_bytes(b'changed\n')
        with self.assertRaisesRegex(ValueError,'baseline'):
            TOOL.compare(a,b)

    def test_duplicate_state_and_missing_cleanup(self):
        a,b=self.make('a'),self.make('b')
        text=(b/'stderr.log').read_text()
        line=next(line for line in text.splitlines(True) if line.startswith('QA_NATIVE_STATE ') and '"tick": 4' in line)
        self.reseal(b,text.replace(line,line+line))
        with self.assertRaises(ValueError):
            TOOL.compare(a,b)
        self.reseal(b,text.replace('CPU replay host cleanup complete\n',''))
        with self.assertRaisesRegex(ValueError,'cleanup'):
            TOOL.compare(a,b)

    def test_output_cannot_replace_input_evidence(self):
        a, b = self.make('left'), self.make('right')
        log = a / 'stderr.log'
        original = log.read_bytes()
        with patch('sys.argv', [str(PATH), str(a), str(b), '--output', str(log)]), patch('sys.stderr'):
            with self.assertRaises(SystemExit) as caught:
                TOOL.main()
        self.assertEqual(caught.exception.code, 2)
        self.assertEqual(log.read_bytes(), original)

    def test_each_large_log_opened_once(self):
        a,b=self.make('a'),self.make('b')
        counts={}
        original=Path.open
        def opened(path,*args,**kwargs):
            if path.name == 'stderr.log':
                counts[path]=counts.get(path,0)+1
            return original(path,*args,**kwargs)
        with patch.object(Path,'open',opened):
            TOOL.compare(a,b)
        self.assertEqual(counts,{self.reference/'stderr.log':1,a/'stderr.log':1,b/'stderr.log':1})


if __name__ == '__main__':
    unittest.main()
