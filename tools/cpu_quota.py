"""Two CPU replays by default, with an explicit third slot for silent batches.

Local mutexes use the default token DACL. The short allocator makes the live
CPU check and Popen atomic, so abandoned launcher slots cannot oversubscribe
still-running children. Existing/uninstrumented launches cannot be reserved.
"""
import ctypes
from ctypes import wintypes as W
import os
import hashlib
import subprocess
import time

NAMESPACE = r'Local\GodHand.NativeCpuQuota.v1'
CPU_NAMES = frozenset({'probe-startup-cpu.exe', 'probe-startup-waypoint.exe'})


def _api():
    if os.name != 'nt':
        raise OSError('CPU replay quota requires Windows')
    k = ctypes.WinDLL('kernel32', use_last_error=True)
    a = ctypes.WinDLL('advapi32', use_last_error=True)
    signatures = [(k, 'CreateMutexW', [W.LPVOID, W.BOOL, W.LPCWSTR], W.HANDLE),
        (k, 'WaitForSingleObject', [W.HANDLE, W.DWORD], W.DWORD),
        (k, 'ReleaseMutex', [W.HANDLE], W.BOOL), (k, 'CloseHandle', [W.HANDLE], W.BOOL),
        (k, 'CreateToolhelp32Snapshot', [W.DWORD, W.DWORD], W.HANDLE),
        (k, 'ProcessIdToSessionId', [W.DWORD, ctypes.POINTER(W.DWORD)], W.BOOL),
        (k, 'OpenProcess', [W.DWORD, W.BOOL, W.DWORD], W.HANDLE),
        (k, 'GetExitCodeProcess', [W.HANDLE, ctypes.POINTER(W.DWORD)], W.BOOL),
        (a, 'OpenProcessToken', [W.HANDLE, W.DWORD, ctypes.POINTER(W.HANDLE)], W.BOOL),
        (a, 'GetTokenInformation', [W.HANDLE, ctypes.c_int, W.LPVOID, W.DWORD, ctypes.POINTER(W.DWORD)], W.BOOL)]
    for dll, name, args, result in signatures:
        fn = getattr(dll, name); fn.argtypes = args; fn.restype = result
    return k, a


def _sid(k, a, process):
    token = W.HANDLE()
    if not a.OpenProcessToken(process, 8, ctypes.byref(token)):
        raise ctypes.WinError(ctypes.get_last_error())
    try:
        size = W.DWORD()
        a.GetTokenInformation(token, 1, None, 0, ctypes.byref(size))
        data = ctypes.create_string_buffer(size.value)
        if not a.GetTokenInformation(token, 1, data, size, ctypes.byref(size)):
            raise ctypes.WinError(ctypes.get_last_error())
        sid = ctypes.cast(data, ctypes.POINTER(ctypes.c_void_p))[0]
        head = ctypes.string_at(sid, 8)
        return ctypes.string_at(sid, 8 + 4 * head[1])
    finally:
        k.CloseHandle(token)


def _running(k, process):
    code = W.DWORD()
    if not k.GetExitCodeProcess(process, ctypes.byref(code)):
        raise ctypes.WinError(ctypes.get_last_error())
    return code.value == 259


def active_cpu_pids(names=CPU_NAMES):
    """Read only: count matching executables belonging to this token/session."""
    k, a = _api()
    class Entry(ctypes.Structure):
        _fields_ = [('size', W.DWORD), ('usage', W.DWORD), ('pid', W.DWORD),
            ('heap', ctypes.c_size_t), ('module', W.DWORD), ('threads', W.DWORD),
            ('parent', W.DWORD), ('priority', W.LONG), ('flags', W.DWORD), ('exe', W.WCHAR * 260)]
    for name in ('Process32FirstW', 'Process32NextW'):
        fn = getattr(k, name); fn.argtypes = [W.HANDLE, ctypes.POINTER(Entry)]; fn.restype = W.BOOL
    own = k.OpenProcess(0x1000, False, os.getpid())
    if not own:
        raise ctypes.WinError(ctypes.get_last_error())
    try:
        identity = _sid(k, a, own)
    finally:
        k.CloseHandle(own)
    session = W.DWORD()
    if not k.ProcessIdToSessionId(os.getpid(), ctypes.byref(session)):
        raise ctypes.WinError(ctypes.get_last_error())
    snapshot = k.CreateToolhelp32Snapshot(2, 0)
    if snapshot == ctypes.c_void_p(-1).value:
        raise ctypes.WinError(ctypes.get_last_error())
    pids = set()
    try:
        entry = Entry(); entry.size = ctypes.sizeof(entry)
        present = k.Process32FirstW(snapshot, ctypes.byref(entry))
        while present:
            if entry.exe.lower() in names:
                other = W.DWORD()
                if k.ProcessIdToSessionId(entry.pid, ctypes.byref(other)) and other.value == session.value:
                    process = k.OpenProcess(0x1000, False, entry.pid)
                    if process:
                        try:
                            if _running(k, process):
                                try:
                                    same_user = _sid(k, a, process) == identity
                                except OSError:
                                    if _running(k, process):
                                        raise
                                    same_user = False
                                if same_user and _running(k, process):
                                    pids.add(entry.pid)
                        finally:
                            k.CloseHandle(process)
            present = k.Process32NextW(snapshot, ctypes.byref(entry))
    finally:
        k.CloseHandle(snapshot)
    return pids


class _Mutex:
    def __init__(self, name):
        self.k, _ = _api(); self.owned = False
        self.handle = self.k.CreateMutexW(None, False, name)
        if not self.handle:
            raise ctypes.WinError(ctypes.get_last_error())

    def acquire(self, timeout=250):
        result = self.k.WaitForSingleObject(self.handle, timeout)
        if result in (0, 0x80):  # An abandoned mutex is now owned by this thread.
            self.owned = True
            return True
        if result == 258:
            return False
        raise ctypes.WinError(ctypes.get_last_error())

    def release(self):
        if self.owned:
            if not self.k.ReleaseMutex(self.handle):
                raise ctypes.WinError(ctypes.get_last_error())
            self.owned = False

    def close(self):
        try:
            self.release()
        finally:
            self.k.CloseHandle(self.handle)


class CpuPermit:
    """Thread-affine reservation; call popen once before leaving this context.

    Waiting precedes Popen and the caller's timeout clock. No argv/environment,
    process flags or simulation clocks are altered. No process is terminated.
    """
    def __init__(self, namespace=None, active=None, *, max_replays=2):
        # Share allocator, running-process check and slot names across versions.
        # Opting into a third slot must never create a separate quota pool.
        if type(max_replays) is not int or max_replays not in (2, 3):
            raise ValueError("max_replays must be 2 or 3")
        self.max_replays = max_replays
        if namespace is None:
            k, a = _api(); process = k.OpenProcess(0x1000, False, os.getpid())
            if not process:
                raise ctypes.WinError(ctypes.get_last_error())
            try:
                namespace = NAMESPACE + "." + hashlib.sha256(_sid(k, a, process)).hexdigest()[:24]
            finally:
                k.CloseHandle(process)
        self.namespace, self.active = namespace, active if active is not None else active_cpu_pids
        self.allocator = self.slot = self.child = None

    def __enter__(self):
        try:
            self.allocator = _Mutex(self.namespace + '.allocator')
            while True:
                if not self.allocator.acquire():
                    continue
                for number in range(self.max_replays):
                    slot = _Mutex(self.namespace + '.slot' + str(number))
                    if slot.acquire(0):
                        self.slot = slot
                        break
                    slot.close()
                if self.slot is not None and len(self.active()) < self.max_replays:
                    return self
                if self.slot is not None:
                    self.slot.close(); self.slot = None
                self.allocator.release()
                time.sleep(.1)
        except BaseException:
            self.__exit__(None, None, None)
            raise

    def popen(self, *args, **kwargs):
        if self.child is not None or self.allocator is None or not self.allocator.owned:
            raise RuntimeError('CPU permit must launch exactly once while reserved')
        try:
            self.child = subprocess.Popen(*args, **kwargs)
            return self.child
        finally:
            self.allocator.release()

    def __exit__(self, *_):
        try:
            # Preserve capacity during unwinding; the existing caller retains
            # its timeout/termination policy. Hard launcher exit abandons its
            # mutexes, and the next allocator checks surviving CPU processes.
            if self.child is not None and self.child.returncode is None:
                self.child.wait()
        finally:
            try:
                if self.slot is not None:
                    self.slot.close(); self.slot = None
            finally:
                if self.allocator is not None:
                    self.allocator.close(); self.allocator = None
