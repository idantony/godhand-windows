"""Windows kernel quota tests using only short Python tasks and fake children."""
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time
import unittest
from unittest.mock import patch
if __package__:
    from .environment_test_support import isolate_fake_replay_quota, isolated_environment
else:
    from environment_test_support import isolate_fake_replay_quota, isolated_environment
import uuid

TOOLS = Path(__file__).resolve().parents[2] / 'tools'
SPEC = importlib.util.spec_from_file_location('tested_cpu_quota', TOOLS / 'cpu_quota.py')
quota = importlib.util.module_from_spec(SPEC); SPEC.loader.exec_module(quota)

# Keep child imports out of the authored namespace during a frozen native
# build. The parent's -B flag is not inherited by subprocesses.
WORKER = r"""
import sys, time, json, os
from pathlib import Path
sys.path.insert(0,sys.argv[1])
import cpu_quota as q
name, mode = sys.argv[2:4]
if mode == 'abandon':
    with q.CpuPermit(name, active=lambda:set()): os._exit(0)
if mode == 'orphan':
    counter=Path(sys.argv[4])
    class Fake:
        def __init__(self,*a,**kw):
            self.returncode=None
            time.sleep(.03)
            counter.write_text(str(int(counter.read_text())+1))
            print(json.dumps(['start',time.monotonic()]),flush=True)
        def wait(self):
            if self.returncode is None:
                time.sleep(.15)
                temp=counter.with_suffix('.'+str(os.getpid()))
                temp.write_text(str(int(counter.read_text())-1));os.replace(temp,counter)
                self.returncode=0
                print(json.dumps(['end',time.monotonic()]),flush=True)
            return self.returncode
    q.subprocess.Popen=Fake
    active=lambda:set(range(int(counter.read_text())))
else: active=lambda:set()
with q.CpuPermit(name,active=active,max_replays=3 if mode=='three' else 2) as permit:
    child=permit.popen([sys.executable,'-c','import time; time.sleep(.15)'])
    if mode != 'orphan': print(json.dumps(['start',time.monotonic()]),flush=True)
    child.wait()
    if mode != 'orphan': print(json.dumps(['end',time.monotonic()]),flush=True)
"""


@unittest.skipUnless(os.name == 'nt', 'Windows Local kernel mutex protocol')
class CpuQuotaTests(unittest.TestCase):
    def name(self):
        return r'Local\GodHand.CpuQuota.Test.' + uuid.uuid4().hex

    def workers(self, mode, count=6, extra=()):
        name = self.name()
        children = [subprocess.Popen([sys.executable, '-B', '-c', WORKER, str(TOOLS), name, mode, *extra],
                    stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True) for _ in range(count)]
        events=[]
        for child in children:
            out, err = child.communicate(timeout=20)
            self.assertEqual(child.returncode, 0, err)
            events.extend(json.loads(line) for line in out.splitlines())
        level=peak=0
        for kind, _ in sorted(events,key=lambda e:(e[1],e[0]=='start')):
            level += 1 if kind=='start' else -1
            self.assertGreaterEqual(level,0);peak=max(peak,level)
        self.assertEqual(level,0)
        return peak

    def test_fake_launch_permits_never_share_the_live_slot_names(self):
        original_namespace, inventory = quota.NAMESPACE, quota.active_cpu_pids
        private = unittest.TestCase()
        try:
            isolate_fake_replay_quota(private, quota)
            permit = quota.CpuPermit()
            self.assertFalse(permit.namespace.startswith(original_namespace))
            self.assertEqual(permit.active(), set())
            with permit:
                self.assertIsNotNone(permit.slot)
        finally:
            private.doCleanups()
        self.assertEqual(quota.NAMESPACE, original_namespace)
        self.assertIs(quota.active_cpu_pids, inventory)

    def test_six_processes_share_only_two_slots(self):
        self.assertEqual(self.workers('normal'),2)

    def test_three_slots_require_explicit_selection(self):
        self.assertEqual(self.workers('three'),3)
        for invalid in (True, 0, 1, 2.5, 3.0, 4, '3', None):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                quota.CpuPermit(self.name(),active=lambda:set(),max_replays=invalid)

    def test_surviving_orphan_count_and_atomic_launch_allow_only_one_more(self):
        with tempfile.TemporaryDirectory() as root:
            path=Path(root)/'active';path.write_text('1')
            self.assertEqual(self.workers('orphan',extra=(str(path),)),1)
            self.assertEqual(path.read_text(),'1')

    def test_abandoned_allocator_and_slot_are_recovered(self):
        name=self.name()
        # Keep handles alive so the worker really abandons existing objects.
        allocator=quota._Mutex(name+'.allocator');slot=quota._Mutex(name+'.slot0')
        try:
            result=subprocess.run([sys.executable,'-B','-c',WORKER,str(TOOLS),name,'abandon'],timeout=10)
            self.assertEqual(result.returncode,0)
            with quota.CpuPermit(name,active=lambda:set()): pass
        finally:
            slot.close();allocator.close()

    def test_exception_and_failed_creation_release_both_locks(self):
        name=self.name()
        with self.assertRaisesRegex(RuntimeError,'fixture'):
            with quota.CpuPermit(name,active=lambda:set()): raise RuntimeError('fixture')
        with self.assertRaises(OSError):
            with quota.CpuPermit(name,active=lambda:set()) as permit:
                permit.popen(['__missing_cpu_quota_python_fixture__.exe'])
        def failed_inventory(): raise RuntimeError('inventory')
        with self.assertRaisesRegex(RuntimeError,'inventory'):
            with quota.CpuPermit(name,active=failed_inventory): pass
        with quota.CpuPermit(name,active=lambda:set()): pass

    def test_exception_waits_for_own_child_without_termination(self):
        begin=time.monotonic()
        with self.assertRaises(RuntimeError):
            with quota.CpuPermit(self.name(),active=lambda:set()) as permit:
                child=permit.popen([sys.executable,'-c','import time;time.sleep(.15)'])
                raise RuntimeError('fixture')
        self.assertEqual(child.returncode,0)
        self.assertGreaterEqual(time.monotonic()-begin,.15)

    def test_readonly_inventory_identifies_current_token_and_session(self):
        self.assertIn(os.getpid(),quota.active_cpu_pids({Path(sys.executable).name.lower()}))
        child=subprocess.Popen([sys.executable,'-c','pass']);child.wait(timeout=10)
        k,_=quota._api()
        self.assertFalse(quota._running(k,child._handle))

    def test_default_namespace_ignores_worktree_and_work_root_override(self):
        first=quota.CpuPermit().namespace
        with tempfile.TemporaryDirectory() as root, isolated_environment({'GODHAND_WORK_ROOT':root}):
            old=os.getcwd()
            try:
                os.chdir(root)
                self.assertEqual(quota.CpuPermit().namespace,first)
                frozen=Path(root)/'frozen'/'tools'/'cpu_quota.py';frozen.parent.mkdir(parents=True)
                frozen.write_bytes((TOOLS/'cpu_quota.py').read_bytes())
                spec=importlib.util.spec_from_file_location('frozen_quota_fixture',frozen)
                module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
                self.assertEqual(module.CpuPermit().namespace,first)
            finally: os.chdir(old)
        self.assertTrue(first.startswith('Local\\'))
        with patch.object(quota,'_sid',return_value=b'another-user-token'):
            self.assertNotEqual(quota.CpuPermit().namespace,first)


if __name__=='__main__': unittest.main()
