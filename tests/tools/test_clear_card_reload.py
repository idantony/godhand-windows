"""Fast offline clear-card reload contract tests; no executable is run."""
import gzip
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SPEC = importlib.util.spec_from_file_location('clear_card_reload', ROOT/'tools/check-clear-card-reload.py')
AUDIT = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(AUDIT)


def write_json(path, value):
    path.write_text(json.dumps(value), encoding='utf-8')


def digest(data):
    return hashlib.sha256(data).hexdigest()


class ClearCardReloadTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='clear-card-', dir=Path(__file__).resolve().parent)
        self.root = Path(self.temp.name)
        self.addCleanup(self.temp.cleanup)
        self.case = self.root/'case'
        self.case.mkdir()
        self.source = self.root/'source'
        self.source.mkdir()
        self.slot = 'BASLUS-21503GODHD019'
        self.record = self.slot+'/'+self.slot
        data = bytearray(0xb400)
        struct.pack_into('<II', data, 0, 0x3dcccccd, 1)
        struct.pack_into('<H', data, 0xc, 0x100)
        struct.pack_into('<HH', data, 0x2c, 0x100, 0x22)
        checksum = 0x9be6fa3b72afda1d
        for offset in range(0, 0xb108, 8):
            checksum ^= struct.unpack_from('<Q', data, offset)[0]
        struct.pack_into('<Q', data, 0xb110, checksum)
        self.files = {self.slot:bytes(data), 'icon.sys':b'icon-header', 'godh0.ico':b'icon-bytes'}
        for profile in (self.source, self.case/'profile'):
            folder = profile/self.slot
            folder.mkdir(parents=True)
            for name, value in self.files.items():
                (folder/name).write_bytes(value)
        self.exe = self.root/'fixture.exe'
        self.exe.write_bytes(b'not executed: only executable identity is audited')
        self.plan = {'command':[str(self.exe),'--iso','unused.iso','--ffmpeg','unused-ffmpeg',
                                '--profile',str(self.case/'profile'),'--hidden','--muted','--max-ticks','14',
                                '--qa-load','--trace-native-input'],
                     'slot':19,'exe':digest(self.exe.read_bytes()),
                     'inputs':{name:digest(value) for name,value in self.files.items()}}
        self.rows = []
        for tick in range(1,15):
            phase = min(max(tick-2,0),5)
            room = 0x100 if tick>=8 else 0x20
            self.rows.append({'tick':tick,'room':room,'next_room':0x100 if phase>=3 else 0,
                              'game_state':0 if tick==1 else 4,'host_phase':0,'frontier':'00000000',
                              'scene_serial':tick,'scene_presents':tick,
                              'title':{'live':0 if tick==1 or room==0x100 else 1,'mode':3,'phase':2},
                              'card':{'load_mode':int(phase>0),'load_phase':phase,'present_mask':1<<19 if phase>=3 else 0},
                              'player':{'ready':int(room==0x100),'hp':100},'input':{'synthetic':True}})
        self.summary = {'ticks':14,'host_phase':0,'host_error':0,'subsystem_error':0,'frontier':'00000000',
                        'game_state':4,'room':'0100','next_room':'0100','mc_load_mode':1,'mc_load_phase':5,
                        'exit_code':3,'hidden':True,'muted':True,'prefix_mode':False,
                        'renderer_error':0,'world_gpu_error':0,'effect_post_error':0,'window_error':0,
                        'world_frontier':'00000000','renderer_frontier':'00000000'}
        self.save()

    def save(self, prefix=b''):
        raw = prefix+b''.join(('NATIVE_INPUT '+json.dumps(row)+'\n').encode() for row in self.rows)
        with gzip.open(self.case/'stderr.full.log.gz','wb') as stream:
            stream.write(raw)
        write_json(self.case/'plan.json',self.plan)
        write_json(self.case/'result.json',{'code':3,'same':True,'log':digest(raw)})
        write_json(self.case/'stdout.log',self.summary)

    def audit(self):
        return AUDIT.verify(self.case,self.source,minimum_frames=3)

    def test_complete_cold_load(self):
        result = self.audit()
        self.assertEqual(result['status'],'verified-clear-card-cold-reload')
        self.assertEqual(result['load_phases'],[1,2,3,4,5])
        self.assertEqual(result['slot'],19)
        self.assertGreater(result['scene_serial_delta'],0)

    def test_side_load_option_is_rejected(self):
        self.plan['command'].append('--qa-new-game')
        self.save()
        with self.assertRaisesRegex(ValueError,'non-whitelisted'):
            self.audit()

    def test_missing_load_phase_is_rejected(self):
        self.rows[5]['card']['load_phase'] = 5
        self.save()
        with self.assertRaisesRegex(ValueError,'phases1'):
            self.audit()

    def test_checksum_corruption_even_with_matching_hashes_is_rejected(self):
        changed = bytearray(self.files[self.slot])
        changed[0x100] ^= 1
        for profile in (self.source,self.case/'profile'):
            (profile/self.record).write_bytes(changed)
        self.plan['inputs'][self.slot] = digest(changed)
        self.save()
        with self.assertRaisesRegex(ValueError,'checksum'):
            self.audit()

    def test_contiguous_ticks_are_required(self):
        self.rows[8]['tick'] += 1
        self.save()
        with self.assertRaisesRegex(ValueError,'gap or duplicate'):
            self.audit()

    def test_side_load_log_is_rejected_even_with_valid_hash(self):
        self.save(prefix=b'PRIVATE_SIDE_READY {}\n')
        with self.assertRaisesRegex(ValueError,'side-load'):
            self.audit()

    def test_extra_slot_file_is_rejected(self):
        (self.case/'profile'/'unrelated').write_bytes(b'x')
        with self.assertRaisesRegex(ValueError,'only the unchanged source slot'):
            self.audit()


if __name__ == '__main__':
    unittest.main()
