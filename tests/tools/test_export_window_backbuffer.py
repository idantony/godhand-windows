import importlib.util
import json
from pathlib import Path
import struct
import tempfile
import unittest

spec = importlib.util.spec_from_file_location("capture_export", Path(__file__).resolve().parents[2] / "tools/export-startup-capture.py")
mod = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mod)

class BackbufferExport(unittest.TestCase):
    def test_exact_dimensions_and_no_overwrite(self):
        with tempfile.TemporaryDirectory() as temp:
            p=Path(temp)/"backbuffer-7.json";out=Path(temp)/"frame.png"
            row=dict(status="captured",source="swapchain-backbuffer-before-present",token=7,present_serial=9,width=2,height=1,format="RGBA8",bytes=8)
            p.write_text(json.dumps(row));p.with_suffix(".rgba").write_bytes(bytes([1,2,3,255,4,5,6,255]))
            self.assertEqual(mod.export_backbuffer(p,out)[0],7)
            self.assertEqual(struct.unpack(">II",out.read_bytes()[16:24]),(2,1))
            with self.assertRaises(FileExistsError):mod.export_backbuffer(p,out)
            for key,value in [("source","queued_pixels"),("token",True),("bytes",4),("width",0),("present_serial",0)]:
                bad=dict(row);bad[key]=value;p.write_text(json.dumps(bad))
                with self.assertRaises(ValueError):mod.export_backbuffer(p,Path(temp)/"bad.png")
            p.write_text(json.dumps(row));p.with_suffix(".rgba").write_bytes(b"short")
            with self.assertRaises(ValueError):mod.export_backbuffer(p,Path(temp)/"short.png")

if __name__=="__main__":unittest.main()
