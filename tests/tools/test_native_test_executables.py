from pathlib import Path
import hashlib
import sys
import tempfile
import unittest
from unittest.mock import patch
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'tools'))
from compiled_objects import ObjectCache
from native_test_executables import NativeTestExecutables,dependencies

class ExistingTestExecutable(unittest.TestCase):
 def setUp(self):
  scratch=Path(__file__).resolve().parents[2]/'.work/tests/native-exe-reuse';scratch.mkdir(parents=True,exist_ok=True)
  self.temp=tempfile.TemporaryDirectory(dir=scratch);self.addCleanup(self.temp.cleanup)
  self.root=Path(self.temp.name);self.project=self.root/'project';self.output=self.root/'build/native';self.output.mkdir(parents=True)
  self.compiler=self.root/'tool/zig.exe';self.compiler.parent.mkdir();self.compiler.write_bytes(b'compiler');(self.compiler.parent/'lib').mkdir()
  self.source=self.project/'tests/case.c';self.source.parent.mkdir(parents=True);self.source.write_bytes(b'#include "h.h"\n')
  self.header=self.project/'src/h.h';self.header.parent.mkdir();self.header.write_bytes(b'#include "nested.inc"\n')
  self.inc=self.project/'src/nested.inc';self.inc.write_bytes(b'raw ABI bytes\n')
  self.archive=self.output/'native-modules.a';self.archive.write_bytes(b'archive')
  self.transport=self.output/'recording.o';self.transport.write_bytes(b'transport')
  self.target=self.output/'test_case.exe';self.command=[self.compiler,'cc','-UNDEBUG','-I','src','tests/case.c',self.transport,self.archive,'-o',self.target,'-lwinmm']
 def cache(self,project=None,toolchain='tool'):
  project=project or self.project
  hashes={p.relative_to(project).as_posix():hashlib.sha256(p.read_bytes()).hexdigest() for p in project.rglob('*') if p.is_file()}
  return NativeTestExecutables(project,self.output,self.compiler,{},ObjectCache(self.root/'objects',toolchain),hashes)
 def publish(self):
  (self.output/'.test-executables/test_case.exe.json').unlink(missing_ok=True)
  c=self.cache();p=c.plan(self.command);self.assertFalse(p['hit']);self.target.write_bytes(b'compiled executable')
  p['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc\n')
  c.record(p);self.assertEqual(len(c.pending),1)
  with patch('native_test_executables.toolchain_key',return_value='tool'):c.finish()
  return p
 def test_unchanged_reuses_only_existing_authenticated_executable(self):
  self.publish();c=self.cache();p=c.plan(self.command);self.assertTrue(p['hit'])
  self.assertEqual(list(self.output.glob('*.exe')),[self.target])
 def test_raw_source_include_inc_library_and_transport_changes(self):
  for file in ('source','header','inc','archive','transport'):
   with self.subTest(file=file):
    self.publish();p=getattr(self,file);original=p.read_bytes();p.write_bytes(original+b'X')
    self.assertFalse(self.cache().plan(self.command)['hit']);p.write_bytes(original)
  self.publish();self.source.write_bytes(self.source.read_bytes().replace(b'\n',b'\r\n'))
  self.assertFalse(self.cache().plan(self.command)['hit'])
 def test_same_size_time_preserved_damage_is_not_reused(self):
  self.publish();info=self.target.stat();data=self.target.read_bytes();self.target.write_bytes(b'X'+data[1:])
  import os;os.utime(self.target,ns=(info.st_atime_ns,info.st_mtime_ns))
  c=self.cache();p=c.plan(self.command);self.assertFalse(p['hit'])
  self.target.write_bytes(data);p['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc\n');c.record(p)
  with patch('native_test_executables.toolchain_key',return_value='tool'):c.finish()
 def test_abi_recipe_toolchain_and_old_worktree_do_not_reuse(self):
  self.publish();self.assertFalse(self.cache().plan([*self.command,'-DABI=2'])['hit'])
  self.assertFalse(self.cache(toolchain='other').plan(self.command)['hit'])
  import shutil;other=self.root/'old-worktree';shutil.copytree(self.project,other)
  self.assertFalse(self.cache(other).plan(self.command)['hit'])
 def test_new_search_shadow_and_unknown_dependencies_rebuild(self):
  self.publish();(self.source.parent/'h.h').write_bytes(self.header.read_bytes())
  self.assertFalse(self.cache().plan(self.command)['hit'])
  c=self.cache();p=c.plan(self.command);self.target.write_bytes(b'new');outside=self.root/'private.inc';outside.write_bytes(b'not source')
  p['depfile'].write_text('gh-test-output: tests/case.c '+outside.as_posix()+'\n');c.record(p)
  self.assertEqual(c.pending,[])
 def test_unknown_macro_parent_fallback_and_embedded_inputs_rebuild(self):
  for data in (b'#include HEADER_MACRO\n',b'#include "../h.h"\n',b'__has_include("optional.h")',b'.incbin "hidden.bin"'):
   self.source.write_bytes(data);c=self.cache();p=c.plan(self.command);self.target.write_bytes(b'compiled executable')
   p['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc\n')
   c.record(p);self.assertEqual(c.pending,[],p.get('reason'))

 def test_parent_I_fallback_tracks_new_earlier_sibling_header(self):
  self.source=self.project/'tests/core/case.c';self.source.parent.mkdir();self.source.write_bytes(b'#include "../platform/h.h"\n')
  header=self.project/'src/platform/h.h';header.parent.mkdir();header.write_bytes(b'original header')
  (self.project/'src/core').mkdir()
  self.command=[self.compiler,'cc','-Isrc/core','tests/core/case.c','-o',self.target,'-lwinmm']
  c=self.cache();p=c.plan(self.command);self.target.write_bytes(b'compiled executable')
  p['depfile'].write_text('gh-test-output: tests/core/case.c src/platform/h.h\n');c.record(p)
  self.assertEqual(len(c.pending),1,p['reason'])
  with patch('native_test_executables.toolchain_key',return_value='tool'):c.finish()
  self.assertTrue(self.cache().plan(self.command)['hit'])
  shadow=self.project/'tests/platform/h.h';shadow.parent.mkdir();shadow.write_bytes(b'new earlier header')
  self.assertFalse(self.cache().plan(self.command)['hit'])

 def test_time_macros_and_changed_inputs_never_publish_receipt(self):
  self.source.write_bytes(b'__DATE__');c=self.cache();p=c.plan(self.command);self.target.write_bytes(b'new')
  p['depfile'].write_text('gh-test-output: tests/case.c\n');c.record(p);self.assertFalse(c.pending)
  self.source.write_bytes(b'stable');c=self.cache();p=c.plan(self.command);p['depfile'].write_text('gh-test-output: tests/case.c\n');c.record(p)
  self.source.write_bytes(b'changed')
  with patch('native_test_executables.toolchain_key',return_value='tool'):
   with self.assertRaises(ValueError):c.finish()
 def test_optional_receipt_write_failure_does_not_fail_passed_build(self):
  c=self.cache();p=c.plan(self.command);self.target.write_bytes(b'compiled executable')
  p['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc\n');c.record(p)
  with patch('native_test_executables.toolchain_key',return_value='tool'),patch.object(Path,'replace',side_effect=PermissionError('cache unavailable')):
   result=c.finish()
  self.assertEqual(result['publication_failures'],1);self.assertFalse(p['receipt'].exists())

 def test_stale_dependency_output_is_removed_or_collection_disabled(self):
  c=self.cache();p=c.plan(self.command);p['depfile'].write_bytes(b'old stale dependency graph')
  c.compiler_command(p,self.command);self.assertFalse(p['depfile'].exists())
  p['depfile'].mkdir()
  self.assertEqual(c.compiler_command(p,self.command),self.command)
  self.target.write_bytes(b'compiled executable');c.record(p);self.assertFalse(c.pending)

 def test_real_compiler_records_include_search_system_headers_and_inc(self):
  import os,subprocess
  compiler=Path('E:/godhand_windows/.tools/zig-x86_64-windows-0.17.1/zig.exe')
  if os.name!='nt' or not compiler.is_file():self.skipTest('installed Windows Zig required')
  self.source.write_bytes(b'#include <stdio.h>\n#include <h.h>\nint main(void){printf("PASS %d\\n",VALUE);return 0;}\n')
  self.header.write_bytes(b'#include "nested.inc"\n');self.inc.write_bytes(b'#define VALUE 7\n')
  from compiled_objects import ObjectCache
  environment=os.environ.copy();environment['ZIG_GLOBAL_CACHE_DIR']='E:/godhand_windows/.work/cache/zig-global'
  cache=ObjectCache.for_build(self.root/'objects',compiler,environment)
  if cache is None:self.skipTest('unverified compiler environment')
  self.compiler=compiler
  hashes={p.relative_to(self.project).as_posix():hashlib.sha256(p.read_bytes()).hexdigest() for p in self.project.rglob('*') if p.is_file()}
  c=NativeTestExecutables(self.project,self.output,compiler,environment,cache,hashes)
  cmd=[compiler,'cc','-target','x86_64-windows-gnu','-O2','-UNDEBUG','-I','src','tests/case.c','-o',self.target,'-lwinmm']
  plan=c.plan(cmd);result=subprocess.run([str(p) for p in c.compiler_command(plan,cmd)],cwd=self.project,env=environment,capture_output=True,text=True,timeout=60)
  self.assertEqual(result.returncode,0,result.stderr);c.record(plan)
  self.assertEqual(len(c.pending),1,plan['reason']);c.finish()
  graph=c.pending[0][1]['dependencies'];self.assertIn(str(self.inc.resolve()),graph)
  self.assertTrue(any(str(compiler.parent/'lib') in p for p in graph))
  next_cache=NativeTestExecutables(self.project,self.output,compiler,environment,cache,hashes)
  self.assertTrue(next_cache.plan(cmd)['hit'])
  for _ in range(2):
   run=subprocess.run([str(self.target)],capture_output=True,text=True,timeout=10)
   self.assertEqual(run.returncode,0,run.stderr);self.assertIn('PASS 7',run.stdout)

 def test_depfile_escapes_continuations_and_unknown_rules(self):
  self.assertEqual(dependencies(b'gh-test-output: a\\ b.h \\\n c\\:x.inc dollar$$.h\n'),['a b.h','c:x.inc','dollar$.h'])
  for data in (b'wrong: a.h',b'gh-test-output: $(unknown)',b'gh-test-output:',b'gh-test-output: a\\q'):
   with self.assertRaises(ValueError):dependencies(data)
if __name__=='__main__':unittest.main()
