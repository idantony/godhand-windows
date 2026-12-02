import subprocess
import tempfile
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
HARNESS = r'''#include "src/platform/startup_qa_peripheral_input.h"
#include <cstring>
#define C(x) do{if(!(x))return __LINE__;}while(0)
int main(int argc,char **argv){
 C(argc==2);unsigned char mapping[256]={};mapping[28*4]=0x40;
 gh_native_input_config config;gh_native_input_defaults(&config);gh_native_input input={};
 gh_native_input_map map={mapping,sizeof(mapping)};C(gh_native_input_init(&input,&config,map));gh_native_input_focus(&input,1);
 QAPeripheralInput q;const char *path=std::strcmp(argv[1],"-")?argv[1]:nullptr;
 if(!q.load(&input,path))return 3;
 gh_boot_work work={};gh_native_input_snapshot out={};gh_native_input before=input;
 C(QAPeripheralInput::poll(&q,99999,0,&work,&out)==GH_INPUT_POLL_UNAVAILABLE);
 C(q.cursor==0&&!std::memcmp(&input,&before,sizeof(input)));
 if(!path||q.rows.empty()){C(q.finish());return 0;}
 C(!q.finish());
 for(size_t i=0;i<q.rows.size();i++){
  const auto tick=q.rows[i].tick;
  C(QAPeripheralInput::poll(&q,tick,i+1,&work,&out)==GH_INPUT_POLL_UNAVAILABLE);
  C(QAPeripheralInput::poll(&q,tick,i,&work,&out)==GH_INPUT_POLL_OK);
  C(out.focused==int(q.rows[i].focused)&&out.connected==int(q.rows[i].connected));
  C(gh_native_input_store_work(&work,&out));
 }
 C(q.finish());before=input;
 C(QAPeripheralInput::poll(&q,100000,q.rows.size(),&work,&out)==GH_INPUT_POLL_UNAVAILABLE);
 C(!std::memcmp(&input,&before,sizeof(input)));return 0;
}
'''


class QAPeripheralInputTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = ROOT / '.tools/zig-x86_64-windows-0.17.1/zig.exe'
        if not compiler.is_file():
            raise unittest.SkipTest('portable Windows Zig compiler is unavailable')
        scratch = ROOT / '.work/tests'
        scratch.mkdir(parents=True, exist_ok=True)
        cls.temporary = tempfile.TemporaryDirectory(prefix='qa-peripheral-', dir=scratch)
        cls.addClassCleanup(cls.temporary.cleanup)
        cls.root = Path(cls.temporary.name)
        objects = []
        for source in ('src/platform/native_input.c', 'src/core/game_pad_analog.c'):
            output = cls.root / (Path(source).stem + '.o')
            command = [str(compiler), 'cc', '-target', 'x86_64-windows-gnu', '-std=c11',
                       '-O2', '-Wall', '-Wextra', '-Werror', '-c', str(ROOT/source), '-o', str(output)]
            result = subprocess.run(command, capture_output=True, text=True)
            if result.returncode:
                raise RuntimeError(result.stderr)
            objects.append(str(output))
        harness = cls.root/'harness.cpp'
        harness.write_bytes(HARNESS.encode())
        cls.exe = cls.root/'harness.exe'
        result = subprocess.run([str(compiler), 'c++', '-target', 'x86_64-windows-gnu',
                                 '-std=c++17', '-O2', '-Wall', '-Wextra', '-Werror',
                                 '-I'+str(ROOT), str(harness), *objects, '-o', str(cls.exe)],
                                capture_output=True, text=True)
        if result.returncode:
            raise RuntimeError(result.stderr)

    def run_case(self, name, text, expected):
        path = self.root/(name+'.txt')
        if text is not None:
            path.write_bytes(text.encode('ascii'))
        result = subprocess.run([str(self.exe), str(path) if text is not None else '-'],
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, expected, result.stderr)

    def test_absent_extra_sample_is_unavailable(self):
        self.run_case('absent', None, 0)
        self.run_case('explicit-empty', '', 0)

    def test_explicit_samples_share_mapping_and_enforce_coverage(self):
        self.run_case('one', '100 0 1 1 4096 0 0 0 0 0 0 1\n', 0)
        self.run_case('two', '100 0 1 1 4096 0 0 0 0 0 0 1\n'
                      '101 1 0 1 0 -32768 32767 0 0 255 255 0\n', 0)

    def test_invalid_extra_recording_is_rejected(self):
        cases = {
            'ordinal': '100 1 1 1 0 0 0 0 0 0 0 1\n',
            'focus': '100 0 2 1 0 0 0 0 0 0 0 1\n',
            'axis': '100 0 1 1 0 32768 0 0 0 0 0 1\n',
            'truncated': '100 0 1 1 0 0 0 0 0 0 0\n',
            'trailing': '100 0 1 1 0 0 0 0 0 0 0 1\nextra',
        }
        for name, text in cases.items():
            with self.subTest(name=name):
                self.run_case(name, text, 3)
