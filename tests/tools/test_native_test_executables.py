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
 def test_nested_inc_depfile_tracks_leaf_and_rejects_volatile_leaf(self):
  self.inc.write_bytes(b'#include "leaf.inc"\n')
  leaf=self.inc.with_name('leaf.inc')
  leaf.write_bytes(b'#define SIZE 1\n')
  def publish():
   cache=self.cache();plan=cache.plan(self.command);self.assertFalse(plan['hit'])
   self.target.write_bytes(b'compiled executable')
   plan['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc src/leaf.inc\n')
   cache.record(plan)
   with patch('native_test_executables.toolchain_key',return_value='tool'):cache.finish()
  publish();self.assertTrue(self.cache().plan(self.command)['hit'])
  leaf.write_bytes(b'#define SIZE 2\n')
  self.assertFalse(self.cache().plan(self.command)['hit'])
  leaf.write_bytes(b'const char *stamp=__TIME__;\n')
  publish();self.assertFalse(self.cache().plan(self.command)['hit'])
 def test_raw_source_include_inc_library_and_transport_changes(self):
  for file in ('source','header','inc','archive','transport'):
   with self.subTest(file=file):
    self.publish();p=getattr(self,file);original=p.read_bytes();p.write_bytes(original+b'X')
    self.assertFalse(self.cache().plan(self.command)['hit']);p.write_bytes(original)
  self.publish();self.source.write_bytes(self.source.read_bytes().replace(b'\n',b'\r\n'))
  self.assertFalse(self.cache().plan(self.command)['hit'])
 def test_mismatch_component_diagnostics_do_not_change_acceptance(self):
  cases=(('header','dependencies'),('archive','binary_inputs'),('transport','binary_inputs'))
  for name,component in cases:
   with self.subTest(name=name):
    self.publish();path=getattr(self,name);original=path.read_bytes();path.write_bytes(original+b'X')
    plan=self.cache().plan(self.command)
    self.assertFalse(plan['hit']);self.assertEqual(plan['mismatch']['components'],[component])
    self.assertRegex(plan['previous_receipt_sha256'],r'^[0-9a-f]{64}$');path.write_bytes(original)
  self.publish();plan=self.cache().plan([*self.command,'-DABI=2'])
  self.assertFalse(plan['hit']);self.assertEqual(plan['mismatch']['components'],['recipe'])
  self.publish();extra=self.source.parent/'unrelated.h';extra.write_bytes(b'not included')
  plan=self.cache().plan(self.command);self.assertFalse(plan['hit'])
  self.assertEqual(plan['mismatch']['components'],['include_catalogs'])
  self.assertEqual(plan['mismatch']['changed_inputs']['include_catalogs']['count'],1)

 def test_old_missing_diagnostics_and_executable_tamper_remain_safe(self):
  import json
  self.publish();receipt=self.output/'.test-executables/test_case.exe.json'
  value=json.loads(receipt.read_text());value.pop('fingerprint_summary');receipt.write_text(json.dumps(value))
  self.assertTrue(self.cache().plan(self.command)['hit'])
  self.header.write_bytes(self.header.read_bytes()+b'X');plan=self.cache().plan(self.command)
  self.assertFalse(plan['hit']);self.assertEqual(plan['mismatch']['status'],'previous-summary-unavailable')
  self.publish();self.target.write_bytes(b'tampered');plan=self.cache().plan(self.command)
  self.assertFalse(plan['hit']);self.assertEqual(plan['reason'],'existing executable content differs')

 def test_miss_statistics_are_nonexclusive_and_recorded_before_execution(self):
  self.publish();self.header.write_bytes(self.header.read_bytes()+b'X')
  self.archive.write_bytes(self.archive.read_bytes()+b'X');cache=self.cache();plan=cache.plan(self.command)
  self.assertFalse(plan['hit'])
  self.assertEqual(plan['mismatch']['components'],['dependencies','binary_inputs'])
  with patch('native_test_executables.toolchain_key',return_value='tool'):result=cache.finish()
  self.assertEqual(result['miss_reasons'],{'command or dependency content differs':1})
  self.assertEqual(result['mismatch_components'],{'binary_inputs':1,'dependencies':1})
  self.assertTrue(result['mismatch_counts_nonexclusive'])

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

 def test_project_relative_names_preserve_case_and_root_boundaries(self):
  c=self.cache()
  self.assertEqual(c.project_path(self.header),'src/h.h')
  self.assertEqual(c.project_path(str(self.header)),'src/h.h')
  self.assertEqual(c.project_path(self.header.with_name('H.h')),'src/H.h')
  self.assertIsNone(c.project_path(self.project.with_name('project-other')/'src/h.h'))
  self.assertEqual(c._project_relative.cache_info().hits,1)
  self.assertEqual(self.cache()._project_relative.cache_info().currsize,0)

 def test_shared_include_syntax_still_checks_each_lookup_context(self):
  other=self.project/'tests/other/fixture.c';other.parent.mkdir()
  source=self.project/'tests/core/fixture.c';source.parent.mkdir()
  local=self.project/'tests/platform/h.h';local.parent.mkdir();local.write_bytes(b'local')
  fallback=self.project/'src/platform/h.h';fallback.parent.mkdir();fallback.write_bytes(b'fallback')
  for path in (source,other):
   path.write_bytes(b'#include "../platform/h.h"\n#include <../extra/header.h>\n')
  root1=self.project/'src/core';root2=self.project/'tests/core'
  root1.mkdir();(self.project/'src/extra').mkdir();(self.project/'tests/extra').mkdir()
  c=self.cache()
  for path in (source,other):c.digest(path)
  self.assertEqual(c.validate_include_search([source],{root1}),{local.parent,self.project/'src/extra'})
  self.assertEqual(c.validate_include_search([other],{root2}),{local.parent,self.project/'tests/extra'})
  self.assertEqual(c._parent_includes.cache_info().misses,1)
  # Identical bytes can lose the quoted first lookup within this build.
  local.unlink()
  self.assertEqual(c.validate_include_search([source],{root1}),
                   {local.parent,fallback.parent,self.project/'src/extra'})
  self.assertEqual(c._parent_includes.cache_info().hits,2)

 def test_frozen_only_literal_clang_shadow_diagnostics_are_path_independent(self):
  parse=self.cache()._parent_includes
  code=(b'#pragma clang diagnostic push\n'
        b'#pragma clang diagnostic error "-Wshadow"\n'
        b'#include "../same.h"\n#pragma clang diagnostic pop\n')
  self.assertEqual(parse(code,True),((True,'../same.h'),))
  self.assertEqual(parse(code.replace(b'\n',b'\r\n'),True),((True,'../same.h'),))
  self.assertEqual(parse(b' \t# pragma clang diagnostic error "-Wshadow" \t\n',True),())
  rejected=(b'#pragma clang diagnostic ignored "-Wshadow"\n',
   b'#pragma clang diagnostic error "-Wunused"\n',b'#pragma GCC diagnostic push\n',
   b'#pragma clang diagnostic error WARNING_NAME\n',b'#pragma clang diagnostic push extra\n',
   b'#pragma clang diagnostic push /* not an exact literal */\n',
   b'#pragma clang diagnostic push\\\n hidden\n',b'#pragma comment(lib,"hidden")\n',
   b'_Pragma("clang diagnostic push")\n',b'__pragma(clang diagnostic push)\n',
   b'#define JOIN(a,b) a ## b\n',b'#line 1 "hidden"\n',b'__has_include("hidden")\n')
  for unsafe in rejected:
   with self.subTest(unsafe=unsafe):
    with self.assertRaises(ValueError):parse(code+unsafe,True)
  with self.assertRaisesRegex(ValueError,'unresolved project include'):
   parse(code+b'#include HEADER_MACRO\n',True)

 def test_include_syntax_cache_is_per_build_and_exact_bytes_and_policy(self):
  c=self.cache();parse=c._parent_includes
  self.assertEqual(parse(b'#include "../ok.h"\n',False),((True,'../ok.h'),))
  with self.assertRaisesRegex(ValueError,'unresolved project include'):
   parse(b'#include HEADER\n',False)
  code=b'#line 1 "name.c"\n'
  self.assertEqual(parse(code,False),())
  with self.assertRaisesRegex(ValueError,'unsupported macro'):
   parse(code,True)
  self.assertEqual(self.cache()._parent_includes.cache_info().currsize,0)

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

 def test_recipe_volatile_macros_never_reuse_or_publish_default(self):
  self.publish()
  for macro in ('__DATE__','__TIME__','__TIMESTAMP__'):
   c=self.cache();p=c.plan([*self.command,'-DNOW='+macro]);self.assertFalse(p['hit'])
   p['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc\n');c.record(p)
   self.assertFalse(c.pending);self.assertIn('time-dependent compiler recipe',p['reason'])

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

  self.source.write_bytes(b'#include <stdio.h>\nint main(void){puts(NOW);return 0;}\n')
  hashes['tests/case.c']=hashlib.sha256(self.source.read_bytes()).hexdigest()
  for macro in ('__DATE__','__TIME__','__TIMESTAMP__'):
   volatile=NativeTestExecutables(self.project,self.output,compiler,environment,cache,hashes)
   recipe=[*cmd,'-Wno-date-time','-DNOW='+macro];vp=volatile.plan(recipe)
   built=subprocess.run([str(p) for p in volatile.compiler_command(vp,recipe)],cwd=self.project,env=environment,capture_output=True,text=True,timeout=60)
   self.assertEqual(built.returncode,0,built.stderr);volatile.record(vp)
   self.assertFalse(volatile.pending);self.assertIn('time-dependent compiler recipe',vp['reason'])
   self.assertTrue(subprocess.check_output([str(self.target)],text=True).strip())

 def test_depfile_escapes_continuations_and_unknown_rules(self):
  self.assertEqual(dependencies(b'gh-test-output: a\\ b.h \\\n c\\:x.inc dollar$$.h\n'),['a b.h','c:x.inc','dollar$.h'])
  for data in (b'wrong: a.h',b'gh-test-output: $(unknown)',b'gh-test-output:',b'gh-test-output: a\\q'):
   with self.assertRaises(ValueError):dependencies(data)
class FrozenEquivalentExecutable(unittest.TestCase):
 def setUp(self):
  ExistingTestExecutable.setUp(self)
  self.count=0
  self.attributes=(b'* text=auto\n*.c text eol=lf\n*.h text eol=lf\n*.cpp text eol=lf\n'
   b'*.py text eol=lf\n*.java text eol=lf\n*.json text eol=lf\n*.md text eol=lf\n*.ps1 text eol=crlf\n')
  (self.project/'.gitattributes').write_bytes(self.attributes)
  (self.project/'tools').mkdir();(self.project/'tools/freeze-source.py').write_bytes((Path(__file__).resolve().parents[2]/'tools/freeze-source.py').read_bytes())
  self.git('init','-q')
 def git(self,*args):
  import subprocess
  return subprocess.check_output(['git','-C',str(self.project),*args],stderr=subprocess.DEVNULL)
 def freeze(self):
  import shutil,json
  self.git('add','-A');self.git('-c','user.name=Fixture','-c','user.email=fixture@example.invalid','commit','-q','--allow-empty','-m','snapshot')
  self.count+=1;root=self.root/('freeze'+str(self.count))
  shutil.copytree(self.project,root,ignore=shutil.ignore_patterns('.git'))
  hashes={};blobs={}
  for row in self.git('ls-tree','-r','-z','HEAD').split(b'\0'):
   if not row:continue
   meta,name=row.split(b'\t',1);name=name.decode();blobs[name]=meta.split()[2].decode()
   hashes[name]=hashlib.sha256((root/name).read_bytes()).hexdigest()
  (root/'analysis').mkdir()
  value=dict(snapshot=str(root),source_project=str(self.project),source_sha256=hashes,
   freezer=dict(sha256=hashes['tools/freeze-source.py']),clean_git_head=dict(verified=True,
    head=self.git('rev-parse','HEAD').decode().strip(),tree=self.git('rev-parse','HEAD^{tree}').decode().strip(),
    source_file_count=len(hashes),authored_git_blobs=blobs))
  (root/'analysis/source-snapshot.json').write_text(json.dumps(value))
  return root
 def cache(self,root,toolchain='tool',equivalent=True):
  import json
  hashes=json.loads((root/'analysis/source-snapshot.json').read_text())['source_sha256']
  return NativeTestExecutables(root,self.output,self.compiler,{},ObjectCache(self.root/'objects',toolchain),hashes,frozen_equivalence=equivalent)
 def command_for(self,root):
  return [*self.command,'-ffile-prefix-map='+str(root)+'=.']
 def publish(self,root,dependency='src/nested.inc'):
  c=self.cache(root);p=c.plan(self.command_for(root));self.target.write_bytes(b'compiled executable')
  p['depfile'].write_text(f'gh-test-output: tests/case.c src/h.h {dependency}\n');c.record(p)
  self.assertEqual(len(c.pending),1,p['reason'])
  with patch('native_test_executables.toolchain_key',return_value='tool'):c.finish()
  return c,p
 def test_two_authored_freezes_reuse_only_new_mapped_receipt(self):
  first=self.freeze();second=self.freeze();self.publish(first)
  c=self.cache(second);p=c.plan(self.command_for(second));self.assertTrue(p['hit'],p['reason'])
  self.assertFalse(self.cache(second,equivalent=False).plan(self.command_for(second))['hit'])
  self.assertEqual(list(self.output.glob('*.exe')),[self.target])
  with patch('native_test_executables.toolchain_key',return_value='tool'):c.finish()
 def test_current_exact_inc_attributes_authenticate_but_other_rules_reject(self):
  current=self.attributes.replace(b'*.h text eol=lf\n',b'*.h text eol=lf\nsrc/core/*.inc text eol=lf\n')
  (self.project/'.gitattributes').write_bytes(current)
  first=self.freeze();self.publish(first)
  second=self.freeze();p=self.cache(second).plan(self.command_for(second))
  self.assertTrue(p['hit'],p['reason'])
  (self.project/'.gitattributes').write_bytes(current+b'*.inc -text\n')
  bad=self.freeze();c=self.cache(bad)
  self.assertIn('unsupported Git text attributes',c.equivalence_error)
  self.assertFalse(c.plan(self.command_for(bad))['hit'])
 def test_platform_and_core_inc_rules_reuse_only_the_exact_policy(self):
  current=self.attributes.replace(b'*.h text eol=lf\n',
   b'*.h text eol=lf\nsrc/core/*.inc text eol=lf\nsrc/platform/*.inc text eol=lf\n')
  policy=self.project/'.gitattributes'
  policy.write_bytes(current)
  inc=self.project/'src/platform/test.inc'
  inc.parent.mkdir(exist_ok=True)
  inc.write_bytes(b'/* platform include */\n')
  self.header.write_bytes(b'#include "platform/test.inc"\n')
  first=self.freeze();self.publish(first, 'src/platform/test.inc')
  second=self.freeze();plan=self.cache(second).plan(self.command_for(second))
  self.assertTrue(plan['hit'],plan['reason'])
  inc.write_bytes(b'/* changed platform code */\n')
  changed=self.freeze()
  self.assertFalse(self.cache(changed).plan(self.command_for(changed))['hit'])
  inc.write_bytes(b'/* platform include */\n')
  policy.write_bytes(current.replace(b'src/platform/*.inc text eol=lf',b'src/platform/*.inc text eol=crlf'))
  other=self.freeze();cache=self.cache(other)
  self.assertIn('unsupported Git text attributes',cache.equivalence_error)
  self.assertFalse(cache.plan(self.command_for(other))['hit'])
 def test_fingerprint_mismatch_skips_only_original_authentication(self):
  first=self.freeze();self.publish(first)
  self.header.write_bytes(self.header.read_bytes()+b'changed')
  second=self.freeze();c=self.cache(second)
  with patch.object(c,'authenticate_snapshot',wraps=c.authenticate_snapshot) as authenticate:
   p=c.plan(self.command_for(second))
  self.assertFalse(p['hit']);self.assertEqual(p['reason'],'command or dependency content differs')
  self.assertNotIn(first,[call.args[0] for call in authenticate.call_args_list])
  self.assertEqual(c.snapshot_auth_skipped_fingerprint_mismatches,1)
  self.assertNotIn(first,c.snapshots)
  with patch('native_test_executables.toolchain_key',return_value='tool'):
   report=c.finish()
  self.assertEqual(report['snapshot_auth_skipped_fingerprint_mismatches'],1)
 def test_matching_fingerprint_authenticates_original_before_executable(self):
  first=self.freeze();second=self.freeze();self.publish(first)
  c=self.cache(second)
  with patch.object(c,'_authenticate_snapshot',wraps=c._authenticate_snapshot) as authenticate:
   p=c.plan(self.command_for(second))
  self.assertTrue(p['hit'],p['reason']);authenticate.assert_called_once_with(first)
  self.assertEqual(c.snapshot_auth_skipped_fingerprint_mismatches,0)
  # A matching fingerprint must still reject original evidence corruption.
  (first/'src/nested.inc').write_bytes(b'tampered')
  c=self.cache(second)
  with patch.object(c,'digest',wraps=c.digest) as digest:
   p=c.plan(self.command_for(second))
  self.assertFalse(p['hit']);self.assertNotIn(first,c.snapshots)
  self.assertFalse(any(call.args[0]==self.target for call in digest.call_args_list))
  self.assertFalse(c.pending)
 def test_freezer_mismatch_rejects_before_git_and_authored_file_checks(self):
  import json
  import subprocess
  receipt_mismatch=self.freeze()
  receipt=receipt_mismatch/'analysis/source-snapshot.json'
  value=json.loads(receipt.read_bytes())
  value['freezer']['sha256']='0'*64
  receipt.write_text(json.dumps(value))
  (self.project/'tools/freeze-source.py').write_bytes(b'# earlier freezer\n')
  previous_freezer=self.freeze()
  for root in (receipt_mismatch,previous_freezer):
   with self.subTest(root=root):
    cache=self.cache(root,equivalent=False)
    with patch('native_test_executables.subprocess.check_output',wraps=subprocess.check_output) as git, \
         patch.object(cache,'snapshot_namespace',wraps=cache.snapshot_namespace) as namespace, \
         patch.object(cache,'digest',wraps=cache.digest) as digest:
     with self.assertRaisesRegex(ValueError,'freezer identity differs'):
      cache.authenticate_snapshot(root)
     git.assert_not_called()
     namespace.assert_not_called()
     digest.assert_called_once_with(root/'analysis/source-snapshot.json')
    self.assertNotIn(root,cache.snapshots)
    self.assertNotIn(root,cache.snapshot_names)
 def test_legacy_receipt_is_never_promoted(self):
  first=self.freeze();second=self.freeze();c=self.cache(first,equivalent=False)
  p=c.plan(self.command);self.target.write_bytes(b'old executable')
  p['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc\n');c.record(p)
  with patch('native_test_executables.toolchain_key',return_value='tool'):c.finish()
  self.assertFalse(self.cache(second).plan(self.command_for(second))['hit'])
 def test_dependency_inc_binary_and_shadow_changes_rebuild(self):
  first=self.freeze()
  for path in (self.header,self.inc,self.archive,self.transport,self.source.parent/'h.h'):
   with self.subTest(path=path):
    old=path.read_bytes() if path.exists() else None
    self.publish(first);path.write_bytes((old or b'')+b'changed')
    second=self.freeze();p=self.cache(second).plan(self.command_for(second));self.assertFalse(p['hit'],p['reason'])
    if old is None:path.unlink()
    else:path.write_bytes(old)
 def test_changed_executable_flags_toolchain_and_unmapped_options_reject(self):
  first=self.freeze();second=self.freeze();self.publish(first)
  data=self.target.read_bytes();info=self.target.stat();self.target.write_bytes(b'X'+data[1:])
  import os;os.utime(self.target,ns=(info.st_atime_ns,info.st_mtime_ns))
  self.assertFalse(self.cache(second).plan(self.command_for(second))['hit']);self.target.write_bytes(data)
  self.assertFalse(self.cache(second,toolchain='other').plan(self.command_for(second))['hit'])
  for extra in ('-DABI=2','-DROOT="'+str(second)+'"','-g','-ffile-prefix-map=other=.','-fmacro-prefix-map=other=.','-frecord-gcc-switches'):
   p=self.cache(second).plan([*self.command_for(second),extra]);self.assertFalse(p['hit'],extra)
 def test_fake_or_changed_current_and_original_snapshot_fail_closed(self):
  import json
  first=self.freeze();second=self.freeze();self.publish(first)
  for root in (first,second):
   path=root/'src/nested.inc';data=path.read_bytes();path.write_bytes(data+b'X')
   self.assertFalse(self.cache(second).plan(self.command_for(second))['hit']);path.write_bytes(data)
   manifest=root/'analysis/source-snapshot.json';original=manifest.read_bytes();value=json.loads(original)
   value['source_sha256']['src/nested.inc']='0'*64;manifest.write_text(json.dumps(value))
   self.assertFalse(self.cache(second).plan(self.command_for(second))['hit']);manifest.write_bytes(original)
  manifest=second/'analysis/source-snapshot.json';value=json.loads(manifest.read_bytes());value['clean_git_head']['verified']=False
  manifest.write_text(json.dumps(value));self.assertFalse(self.cache(second).plan(self.command_for(second))['hit'])
 def test_literal_shadow_diagnostic_fixture_reuses_only_exact_authenticated_bytes(self):
  code=(b'#pragma clang diagnostic push\n'
        b'#pragma clang diagnostic error "-Wshadow"\n'
        b'int stable_fixture;\n#pragma clang diagnostic pop\n')
  self.inc.write_bytes(code)
  first=self.freeze();second=self.freeze();self.publish(first)
  plan=self.cache(second).plan(self.command_for(second))
  self.assertTrue(plan['hit'],plan['reason'])
  # Accepted diagnostics never remove raw source bytes from the fingerprint.
  self.inc.write_bytes(code.replace(b'stable_fixture',b'changed_fixture'))
  changed=self.freeze();plan=self.cache(changed).plan(self.command_for(changed))
  self.assertFalse(plan['hit']);self.assertIn('dependencies',plan['mismatch']['components'])
  # Reuse also still authenticates the previous frozen file, not just its claim.
  (first/'src/nested.inc').write_bytes(code+b'tampered')
  self.assertFalse(self.cache(second).plan(self.command_for(second))['hit'])

 def test_unknown_macros_directives_volatile_and_changed_after_check_never_publish(self):
  for code in (b'#include HEADER_MACRO\n',b'__DATE__',b'#line 8 "elsewhere"\n',b'__has_include("x")',b'.incbin "hidden"',b'#define JOIN(a,b) a ## b\n',b'_Pragma("once")',b'# embed "asset.bin"\n'):
   self.source.write_bytes(code);root=self.freeze();c=self.cache(root);p=c.plan(self.command_for(root));self.target.write_bytes(b'exe')
   p['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc\n');c.record(p)
   self.assertFalse(c.pending,code)
  self.source.write_bytes(b'stable');root=self.freeze();c,p=self.publish(root)
  (root/'src/h.h').write_bytes(b'changed')
  with patch('native_test_executables.toolchain_key',return_value='tool'):
   with self.assertRaises(ValueError):c.finish()
 def test_concurrent_jobs_authenticate_each_snapshot_only_once(self):
  from concurrent.futures import ThreadPoolExecutor
  import time
  first=self.freeze();second=self.freeze();c=self.cache(first)
  original=c._authenticate_snapshot
  def delayed(root):
   time.sleep(.02)
   return original(root)
  with patch.object(c,'_authenticate_snapshot',side_effect=delayed) as check:
   with ThreadPoolExecutor(max_workers=4) as workers:
    result=list(workers.map(c.authenticate_snapshot,[second]*4))
   self.assertEqual(check.call_count,1)
  self.assertEqual(len(set(result)),1);self.assertEqual(c.snapshot_auth_calls,2)
 def test_recipe_volatile_macros_never_reuse_or_publish_frozen(self):
  first=self.freeze();second=self.freeze();self.publish(first)
  for macro in ('__DATE__','__TIME__','__TIMESTAMP__'):
   c=self.cache(second);p=c.plan([*self.command_for(second),'-DNOW='+macro]);self.assertFalse(p['hit'])
   p['depfile'].write_text('gh-test-output: tests/case.c src/h.h src/nested.inc\n');c.record(p)
   self.assertFalse(c.pending);self.assertIn('time-dependent compiler recipe',p['reason'])
 def test_untracked_namespace_forged_tree_and_missing_mapping_reject(self):
  import json
  first=self.freeze();second=self.freeze();self.publish(first)
  self.assertFalse(self.cache(second).plan(self.command)['hit'])
  extra=second/'tools/unknown.py';extra.write_bytes(b'not in manifest')
  self.assertFalse(self.cache(second).plan(self.command_for(second))['hit']);extra.unlink()
  manifest=second/'analysis/source-snapshot.json';original=manifest.read_bytes();value=json.loads(original)
  value['clean_git_head']['tree']='0'*40;manifest.write_text(json.dumps(value))
  self.assertFalse(self.cache(second).plan(self.command_for(second))['hit']);manifest.write_bytes(original)
  c=self.cache(second);p=c.plan(self.command_for(second));self.assertTrue(p['hit'],p['reason'])
  extra.write_bytes(b'namespace changed after check')
  with patch('native_test_executables.toolchain_key',return_value='tool'):
   with self.assertRaises(ValueError):c.finish()
 def test_real_compiler_file_macros_and_absolute_prefix_mapping(self):
  import os,subprocess
  compiler=Path('E:/godhand_windows/.tools/zig-x86_64-windows-0.17.1/zig.exe')
  if os.name!='nt' or not compiler.is_file():self.skipTest('installed Windows Zig required')
  self.source.write_bytes(b'#include <stdio.h>\n#include "h.h"\nint main(void){printf("%s|%s|%s\\n",__FILE__,__BASE_FILE__,header_file());return 0;}\n')
  self.header.write_bytes(b'#include "nested.inc"\nstatic const char *header_file(void){return __FILE__;}\n');self.inc.write_bytes(b'#define VALUE 7\n')
  first=self.freeze();second=self.freeze();self.compiler=compiler
  environment=os.environ.copy();environment['ZIG_GLOBAL_CACHE_DIR']='E:/godhand_windows/.work/cache/zig-global'
  objects=ObjectCache.for_build(self.root/'objects',compiler,environment)
  self.assertIsNotNone(objects)
  def real_cache(root):
   import json
   return NativeTestExecutables(root,self.output,compiler,environment,objects,json.loads((root/'analysis/source-snapshot.json').read_bytes())['source_sha256'],frozen_equivalence=True)
  base=[compiler,'cc','-target','x86_64-windows-gnu','-O2','-UNDEBUG','-I','src','tests/case.c','-o',self.target,'-lwinmm']
  cmd=[*base,'-ffile-prefix-map='+str(first)+'=.'];c=real_cache(first);p=c.plan(cmd)
  built=subprocess.run([str(x) for x in c.compiler_command(p,cmd)],cwd=first,env=environment,capture_output=True,text=True,timeout=60)
  self.assertEqual(built.returncode,0,built.stderr);c.record(p);self.assertEqual(len(c.pending),1,p['reason']);c.finish()
  result=subprocess.check_output([str(self.target)],text=True)
  self.assertEqual(result.strip().replace('\\','/'),'tests/case.c|tests/case.c|src/h.h')
  c=real_cache(second);p=c.plan([*base,'-ffile-prefix-map='+str(second)+'=.']);self.assertTrue(p['hit'],p['reason'])
  self.assertEqual(subprocess.check_output([str(self.target)],text=True),result);c.finish()
  # Independently make the mapping observable using an absolute input. That
  # command is deliberately NOT eligible for executable equivalence receipts.
  for root in (first,second):
   command=[str(compiler),'cc','-Isrc',str(root/'tests/case.c'),'-o',str(self.target)]
   built=subprocess.run(command,cwd=root,env=environment,capture_output=True,text=True,timeout=60)
   self.assertEqual(built.returncode,0,built.stderr)
   raw=subprocess.check_output([str(self.target)],text=True).replace('\\','/')
   self.assertIn(root.as_posix()+'/tests/case.c',raw)
   built=subprocess.run([*command,'-ffile-prefix-map='+str(root)+'=.'],cwd=root,env=environment,capture_output=True,text=True,timeout=60)
   self.assertEqual(built.returncode,0,built.stderr)
   self.assertEqual(subprocess.check_output([str(self.target)],text=True).strip().replace('\\','/'),'tests/case.c|tests/case.c|src/h.h')

if __name__=='__main__':unittest.main()
