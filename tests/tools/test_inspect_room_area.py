"""Synthetic room bytes only; no original resources, game or external dependencies."""
import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2]/'tools'
sys.path.insert(0, str(TOOLS))
spec = importlib.util.spec_from_file_location('inspect_room_area', TOOLS/'inspect-room-area.py')
tool = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tool)


class AreaTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.iso, self.index = self.root/'sample.iso', self.root/'index.json'
        self.units = []
        for identity in (0x44, 0x0f):
            unit = bytearray(0x9c)
            unit[5] = 1
            unit[0x35] = 0
            struct.pack_into('<H', unit, 0x36, identity)
            struct.pack_into('<2f', unit, 8, -1, 3)
            struct.pack_into('<8f', unit, 0x14, -2, -3, -2, 3, 2, 3, 2, -3)
            self.units.append(unit)
        self.seal()

    def seal(self, version=0x100):
        sca = bytearray(16)
        struct.pack_into('<HH', sca, 4, version, len(self.units))
        # Two actual bundle entries; SCA is not at a hard-coded room address.
        raw = struct.pack('<3I', 2, 20, 24)+b'PAD\0SCA\0'+b'junk'+sca+b''.join(self.units)
        self.iso.write_bytes(b'prefix!'+raw+b'ignored trailing ISO payload')
        self.index.write_text(json.dumps(dict(entries=[dict(path='st1/r102.dat', iso_offset=7,
            size=len(raw), sha256=hashlib.sha256(raw).hexdigest())])), encoding='utf8')

    def inspect(self, identity=15, point=None):
        return tool.inspect(self.iso, self.index, 0x102, identity, point)

    def test_id_not_record_index_or_enemy_kind_and_only_room_extent_hashed(self):
        seen=[]; original=tool.hashlib.sha256
        def tracked(data):
            seen.append(len(data));return original(data)
        with patch.object(tool.hashlib,'sha256',tracked):result=self.inspect(point=[0,0,0])
        self.assertEqual(result['area_id'],15)
        self.assertEqual(result['record_index'],1)
        self.assertEqual(result['unit_kind'],0)
        self.assertIn('not enemy',result['namespace'])
        self.assertEqual(result['geometry']['vertex_mean_xz'],[0,0])
        self.assertEqual(result['source']['unit_room_offset'],24+16+0x9c)
        self.assertEqual(result['source']['unit_iso_offset'],7+24+16+0x9c)
        self.assertEqual(seen,[24+16+2*0x9c])
        self.assertTrue(result['point_relation']['geometric_inside'])
        with self.assertRaisesRegex(ValueError,'found 0'):self.inspect(identity=1)

    def test_edges_height_outside_and_binary32_point(self):
        for point,inside in [([2,2,3],True),([0,-1,0],True),([3,0,0],False),([0,3,0],False)]:
            with self.subTest(point=point):
                self.assertEqual(self.inspect(point=point)['point_relation']['geometric_inside'],inside)
        self.assertEqual(self.inspect(point=[.1,0,0])['point_relation']['xyz_binary32'][0],tool.f32(.1))

    def test_unknown_shape_has_no_invented_geometry_or_relation(self):
        self.units[1][5]=9;self.seal()
        result=self.inspect(point=[0,0,0])
        self.assertIsNone(result['geometry']);self.assertIsNone(result['point_relation'])
        self.assertIn('unsupported shape 9',result['diagnostic'])

    def test_wrong_hash_extent_and_duplicate_index_rejected(self):
        original=self.iso.read_bytes();self.iso.write_bytes(original[:40]+bytes([original[40]^1])+original[41:])
        with self.assertRaisesRegex(ValueError,'SHA256'):self.inspect()
        self.seal();index=json.loads(self.index.read_bytes());index['entries'][0]['size']=10**9
        self.index.write_text(json.dumps(index))
        with self.assertRaisesRegex(ValueError,'bounds'):self.inspect()
        self.seal();index=json.loads(self.index.read_bytes());index['entries']*=2;self.index.write_text(json.dumps(index))
        with self.assertRaisesRegex(ValueError,'unique'):self.inspect()

    def test_duplicate_id_bad_header_nonfinite_and_invalid_arguments(self):
        struct.pack_into('<H',self.units[0],0x36,15);self.seal()
        with self.assertRaisesRegex(ValueError,'found 2'):self.inspect()
        self.units[0][0x36]=0x44;self.seal(version=2)
        with self.assertRaisesRegex(ValueError,'version'):self.inspect()
        struct.pack_into('<f',self.units[1],0x14,float('nan'));self.seal()
        with self.assertRaisesRegex(ValueError,'nonfinite'):self.inspect()
        for identity in (True,-1,65536):
            with self.assertRaises(ValueError):self.inspect(identity)
        with self.assertRaises(ValueError):self.inspect(point=[float('inf'),0,0])

    def test_malformed_bundle_and_truncated_sca(self):
        for change in ('directory','record_count'):
            self.seal();raw=bytearray(self.iso.read_bytes())
            struct.pack_into('<I' if change=='directory' else '<H',raw,7+4 if change=='directory' else 7+24+6,
                             0 if change=='directory' else 100)
            self.iso.write_bytes(raw);index=json.loads(self.index.read_bytes());entry=index['entries'][0]
            entry['sha256']=hashlib.sha256(raw[7:7+entry['size']]).hexdigest();self.index.write_text(json.dumps(index))
            with self.assertRaises(ValueError):self.inspect()

    def test_cli_explicit_id_and_json(self):
        result=subprocess.run([sys.executable,'-B',str(TOOLS/'inspect-room-area.py'),'--iso',str(self.iso),
            '--asset-index',str(self.index),'--room','R102','--area-id','0x0f','--point','0','0','0'],
            capture_output=True,text=True)
        self.assertEqual(result.returncode,0,result.stderr)
        self.assertEqual(json.loads(result.stdout)['record_index'],1)

    def test_missing_and_duplicate_sca_directory_not_guessed(self):
        for duplicate in (False,True):
            self.seal();raw=bytearray(self.iso.read_bytes())
            raw[7+12:7+16]=b'SCA\0' if duplicate else b'PAD\0'
            if not duplicate:raw[7+16:7+20]=b'NONE'
            self.iso.write_bytes(raw)
            index=json.loads(self.index.read_bytes());entry=index['entries'][0]
            entry['sha256']=hashlib.sha256(raw[7:7+entry['size']]).hexdigest()
            self.index.write_text(json.dumps(index))
            with self.assertRaises(ValueError):self.inspect()


if __name__ == '__main__':
    unittest.main()
