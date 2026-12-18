"""Store new, potentially long replay logs with transparent compression when available."""
from contextlib import contextmanager
import ctypes
from ctypes import wintypes
import os


def _compress_windows_file(stream):
    import msvcrt

    # FSCTL_SET_COMPRESSION requires both read and write access. The child
    # inherits this same handle, and the live verifier reads ordinary bytes.
    ioctl = ctypes.WinDLL("kernel32", use_last_error=True).DeviceIoControl
    ioctl.restype = wintypes.BOOL
    ioctl.argtypes = [wintypes.HANDLE, wintypes.DWORD, wintypes.LPVOID, wintypes.DWORD,
                      wintypes.LPVOID, wintypes.DWORD, ctypes.POINTER(wintypes.DWORD),
                      wintypes.LPVOID]
    default = wintypes.WORD(1)
    count = wintypes.DWORD()
    return bool(ioctl(msvcrt.get_osfhandle(stream.fileno()), 0x0009C040, ctypes.byref(default),
                      ctypes.sizeof(default), None, 0, ctypes.byref(count), None))


@contextmanager
def new_log(path):
    """Create once. An unsupported filesystem leaves the new file uncompressed."""
    with path.open("x+b" if os.name == "nt" else "xb") as stream:
        if os.name == "nt":
            try:
                _compress_windows_file(stream)
            except OSError:
                pass
        yield stream
