"""Ordinary observation exports use existing QA readers without QA controls."""
import importlib.util
import os
from pathlib import Path
import subprocess
import tempfile
import unittest
PROJECT=Path(__file__).resolve().parents[2]

@unittest.skipUnless(os.name=='nt','Windows platform compilation')
class OrdinaryMediaObservationTests(unittest.TestCase):
 def test_compilation_and_observed_protocol(self):
  compiler=Path('E:/godhand_windows/.tools/zig-x86_64-windows-0.17.1/zig.exe')
  if not compiler.is_file(): self.skipTest('Project Zig missing')
  scratch=Path('E:/godhand_windows/.work/tool-tests');scratch.mkdir(exist_ok=True)
  with tempfile.TemporaryDirectory(prefix='ordinary-media-',dir=scratch) as d:
   d=Path(d);env=os.environ.copy()
   env['ZIG_GLOBAL_CACHE_DIR']='E:/godhand_windows/.work/cache/zig-global'
   env['ZIG_LOCAL_CACHE_DIR']=str(d/'cache')
   for key in ('TEMP','TMP','TMPDIR'):env[key]=str(d)
   fixture=d/'fixture.c';exe=d/'fixture.exe'
   fixture.write_text('#include "native_media_observation.h"\nint main(void){unsigned long p[91];for(unsigned i=0;i<91;i++)p[i]=i*2;if(gh_native_media_observation_enabled()){gh_native_media_observe_wait(459,1,0,256,5,2,1,5,0);gh_native_media_observe_wait(471,1,0,256,5,2,1,0,1);gh_native_media_observe_movie(p,91);}return 0;}\n')
   def compile(args):
    r=subprocess.run([str(compiler),'cc','-Wall','-Werror=format',*args],env=env,capture_output=True,text=True,timeout=60)
    self.assertEqual(r.returncode,0,r.stderr)
   compile(['-I',str(PROJECT/'src/platform'),str(fixture),'-o',str(exe)])
   for mode in ([],['-DGH_NATIVE_STARTUP_QA=1']):
    for name in ('startup_host','video_player'):
     compile([*mode,'-c',str(PROJECT/f'src/platform/{name}.c'),'-o',str(d/(name+str(len(mode))+'.obj'))])
   for name in ('startup_host','video_player'):
    r=subprocess.run([str(compiler),'cc','-E',str(PROJECT/f'src/platform/{name}.c')],env=env,capture_output=True,text=True,timeout=60)
    self.assertEqual(r.returncode,0,r.stderr)
    self.assertNotIn('GODHAND_QA_SOUND_EXIT_TAPE',r.stdout)
    self.assertNotIn('GODHAND_QA_MOVIE0_POLL_SCHEDULE',r.stdout)
   for value in (None,'0','true','1'):
    runenv=env.copy();runenv.pop('GODHAND_TRACE_NATIVE_INPUT',None)
    # Even injected QA paths must not be read by the ordinary observer.
    runenv['GODHAND_QA_SOUND_EXIT_TAPE']='missing-file'
    runenv['GODHAND_QA_MOVIE0_POLL_SCHEDULE']='missing-file'
    if value is not None:runenv['GODHAND_TRACE_NATIVE_INPUT']=value
    r=subprocess.run([str(exe)],env=runenv,capture_output=True,timeout=10)
    self.assertEqual(r.returncode,0,r.stderr)
    if value!='1':self.assertEqual(r.stderr,b'');continue
    log=d/'observed.log';log.write_bytes(r.stderr)
    spec=importlib.util.spec_from_file_location('sound_exit',PROJECT/'tools/sound_exit_schedule.py')
    module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
    rows=module.records(log)
    self.assertEqual(rows,[(459,1,0,256,5,2,1,5,0),(471,1,0,256,5,2,1,0,1)])
    spec=importlib.util.spec_from_file_location('movie0',PROJECT/'tools/movie0_polls.py')
    movie=importlib.util.module_from_spec(spec);spec.loader.exec_module(movie)
    self.assertEqual(movie.recorded_movie_polls(log),''.join(f'{n}\n' for n in range(0,182,2)).encode())
if __name__=='__main__':unittest.main()
