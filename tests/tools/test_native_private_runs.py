"""Private copies preserve build/execution bindings before shared lock release."""
import importlib.util
import hashlib
import tempfile
import threading
import unittest
from pathlib import Path
from unittest.mock import patch
import sys
import json
TOOLS=Path(__file__).resolve().parents[2]/'tools'
sys.path.insert(0,str(TOOLS))
spec=importlib.util.spec_from_file_location('private_native_build',TOOLS/'build-native.py')
build=importlib.util.module_from_spec(spec);spec.loader.exec_module(build)
from native_build_evidence import NativeBuildEvidence,verified_test_output
from windows_link_inputs import BuildDirectoryLock

class PrivateRuns(unittest.TestCase):
 def setUp(self):
  self.tmp=tempfile.TemporaryDirectory();self.addCleanup(self.tmp.cleanup)
  self.root=Path(self.tmp.name);self.exe=self.root/'test_case.exe';self.exe.write_bytes(b'linked current test')
  self.manifest={};self.archive=self.root/'receipt.json'
  self.evidence=NativeBuildEvidence(self.root,self.archive,self.manifest,{},lambda *a:{})
  self.evidence.compiled_output(['compiler','-o',str(self.exe)],[])
  self.case=sorted(build.PARALLEL_EXTRA_TESTS)[0]
 def prepare(self,case=None):
  return build.prepare_private_test_commands([case or self.case],lambda case:[self.exe],self.evidence,self.root/'private')
 def test_private_output_survives_shared_exe_overwrite_and_retains_source_binding(self):
  commands,artifacts=self.prepare();private=commands[0][0]
  self.exe.write_bytes(b'next build replaced shared executable')
  details=self.evidence.before('test-'+self.case[0],commands[0]);self.assertNotIn('identity_error',details)
  step=dict(name='test-'+self.case[0],command=[str(private)],cwd=str(private.parent),returncode=0,process_executed=True,**{k:v for k,v in details.items() if k!='cwd'})
  step.update(self.evidence.test_output(step,b'actual child output'))
  self.assertEqual(verified_test_output(step,{}),b'actual child output')
  self.assertEqual(artifacts[0]['sha256'],hashlib.sha256(private.read_bytes()).hexdigest())
  self.assertEqual(step['compiled_executable']['private_copy_of']['path'],str(self.exe.resolve()))
 def test_unreviewed_or_changed_manifest_contract_refused(self):
  with self.assertRaisesRegex(ValueError,'Unreviewed'):self.prepare((self.case[0],self.case[1],'scratch'))
 def test_shared_executable_tamper_refused_before_copy(self):
  self.exe.write_bytes(b'wrong shared executable')
  with self.assertRaisesRegex(ValueError,'authenticated'):self.prepare()
 def test_copy_corruption_refused(self):
  with patch.object(build.shutil,'copyfile',side_effect=lambda src,dst:Path(dst).write_bytes(b'bad')):
   with self.assertRaisesRegex(ValueError,'differs'):self.prepare()
  self.assertFalse((self.root/'private'/self.exe.name).exists())
 def test_cleanup_after_success_or_failed_child_preserves_only_evidence(self):
  commands,copies=self.prepare();private=commands[0][0]
  try:
   raise RuntimeError('failed test child')
  except RuntimeError:
   pass
  finally:
   stats=build.cleanup_private_test_commands(commands,copies,self.root/'private')
  self.assertFalse(private.exists());self.assertEqual(stats['retained_executable_bytes'],0)
  self.assertEqual(stats['removed_bytes'],len(b'linked current test'))
  self.assertTrue(self.exe.exists())
  self.assertEqual(build.cleanup_private_test_commands(commands,copies,self.root/'private')['retained_executable_bytes'],0)
 def test_cleanup_retries_only_windows_sharing_failures(self):
  commands,copies=self.prepare()
  private=commands[0][0]
  busy=PermissionError('still mapped');busy.winerror=32
  with patch('workspace_paths.sleep') as delay,patch.object(Path,'unlink',side_effect=busy) as remove:
   with self.assertRaises(PermissionError):
    build.cleanup_private_test_commands(commands,copies,self.root/'private')
   self.assertEqual((remove.call_count,delay.call_count),(5,4))
  self.assertTrue(private.exists())
  with patch.object(Path,'unlink',side_effect=PermissionError('unrelated')) as remove:
   with self.assertRaises(PermissionError):
    build.cleanup_private_test_commands(commands,copies,self.root/'private')
   self.assertEqual(remove.call_count,1)
  original=Path.unlink
  def transient(path,**opts):
   if not delay.call_count:raise busy
   return original(path,**opts)
  with patch('workspace_paths.sleep') as delay,patch.object(Path,'unlink',autospec=True,side_effect=transient) as remove:
   build.cleanup_private_test_commands(commands,copies,self.root/'private')
   self.assertEqual((remove.call_count,delay.call_count),(2,1))
  self.assertFalse(private.exists());self.assertTrue(self.exe.exists())
 def test_cleanup_rejects_path_outside_owned_run(self):
  with self.assertRaisesRegex(ValueError,'escaped'):
   build.cleanup_private_test_commands([[self.exe]],[],self.root/'private')
 def test_private_namespace_never_reused(self):
  self.prepare()
  with self.assertRaises(FileExistsError):self.prepare()
 def test_same_os_lock_can_be_acquired_after_sealing_private_copy(self):
  with BuildDirectoryLock(self.root/'locks') as writer:
   self.prepare();writer.__exit__(None,None,None)
   with BuildDirectoryLock(self.root/'locks'):
    self.exe.write_bytes(b'next compilation')
  self.assertEqual((self.root/'private'/self.exe.name).read_bytes(),b'linked current test')
 def test_build_source_verifier_accepts_cleaned_private_copy_and_rejects_wrong_cwd_or_origin(self):
  from native_build_evidence import identity
  source=self.root/self.case[1];source.parent.mkdir(parents=True);source.write_bytes(b'int main(void){return 0;}')
  policy=self.root/'tools/build-native.py';policy.parent.mkdir();policy.write_bytes((TOOLS/'build-native.py').read_bytes())
  hashes={self.case[1]:identity(source)['sha256'],'tools/build-native.py':identity(policy)['sha256']}
  manifest={};e=NativeBuildEvidence(self.root,self.archive,manifest,hashes,lambda *a:hashes)
  compiled=e.compiled_output(['cc',str(source),'-o',str(self.exe)],[identity(source)])
  commands,copies=build.prepare_private_test_commands([self.case],lambda c:[self.exe],e,Path(str(self.archive)+'.run'))
  command=commands[0];details=e.before('test-'+self.case[0],command)
  step=dict(name='test-'+self.case[0],command=[str(command[0])],returncode=0,seconds=0,process_executed=True,**details)
  step['cwd']=str(command[0].parent);step.update(e.test_output(step,b'real capture binding'))
  manifest.update(status='focused-passed',steps=[dict(name='compile-'+self.case[0]+'-tests',command=['cc',str(source),'-o',str(self.exe)],returncode=0,compiled_executable=compiled),step],
   private_test_execution=dict(directory=str(command[0].parent),tests=[self.case[0]],lock_released=True,shared_inputs_sealed=True))
  build.cleanup_private_test_commands(commands,copies,command[0].parent)
  spec=importlib.util.spec_from_file_location('private_verify',TOOLS/'verify-build-source.py');verify=importlib.util.module_from_spec(spec);spec.loader.exec_module(verify)
  self.archive.write_text(json.dumps(manifest));verify.native(self.archive,self.root,hashes)
  step['cwd']=str(self.root/'elsewhere');self.archive.write_text(json.dumps(manifest))
  with self.assertRaises(ValueError):verify.native(self.archive,self.root,hashes)
  step['cwd']=str(command[0].parent);step['compiled_executable']['private_copy_of']={**compiled,'sha256':'0'*64};self.archive.write_text(json.dumps(manifest))
  with self.assertRaises(ValueError):verify.native(self.archive,self.root,hashes)
 def test_actual_failed_private_child_preserves_capture_and_removes_executable(self):
  spec=importlib.util.spec_from_file_location('private_failure_fixture',TOOLS.parent/'tests/tools/test_native_build_evidence.py')
  fixture=importlib.util.module_from_spec(spec);spec.loader.exec_module(fixture)
  case=fixture.NativeFailureEvidence('test_two_source_cases_share_output_but_preserve_first_error_and_identity')
  case.setUp();self.addCleanup(case.doCleanups);project,_=case.case('private-failure')
  b=fixture.build;original=b.main
  def private_main():
   sys.argv.extend(['--keep-going','--private-independent-tests']);return original()
  with patch.object(b,'main',private_main),patch.object(b,'PARALLEL_EXTRA_TESTS',b.PARALLEL_EXTRA_TESTS|{('task-threads','tests/platform/test_task_threads.c','none')}):
   report=case.run_case(project)
  self.assertEqual(report['status'],'failed')
  self.assertEqual(report['private_test_execution']['cleanup']['retained_executable_bytes'],0)
  step=next(x for x in report['steps'] if x['name']=='test-task-threads')
  self.assertFalse(Path(step['command'][0]).exists())
  self.assertTrue(verified_test_output(step,report['initial_source_sha256']).startswith(b'FIRST-private-failure'))

if __name__=='__main__':unittest.main()
