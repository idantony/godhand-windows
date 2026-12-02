import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import time
import unittest
from types import SimpleNamespace
from unittest.mock import Mock


SCRIPT = Path(__file__).resolve().parents[2] / "skill/ps2-source-port/scripts/win32_keyboard.py"
SPEC = importlib.util.spec_from_file_location("win32_keyboard", SCRIPT)
tool = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(tool)

WINDOW_FIXTURE = r'''
import ctypes as c
from ctypes import wintypes as w
import json

user = c.WinDLL("user32", use_last_error=True)
kernel = c.WinDLL("kernel32", use_last_error=True)
kernel.GetModuleHandleW.argtypes = [w.LPCWSTR]
kernel.GetModuleHandleW.restype = w.HINSTANCE
window_proc = c.WINFUNCTYPE(c.c_ssize_t, w.HWND, w.UINT, w.WPARAM, w.LPARAM)
user.DefWindowProcW.argtypes = [w.HWND, w.UINT, w.WPARAM, w.LPARAM]
user.DefWindowProcW.restype = c.c_ssize_t
events = []

@window_proc
def receive(hwnd, message, key, flags):
    if message in (7, 256, 257):
        events.append([message, key, flags & 0xFFFFFFFF])
        if message == 257:
            user.PostQuitMessage(0)
        return 0
    return user.DefWindowProcW(hwnd, message, key, flags)

class WindowClass(c.Structure):
    _fields_ = [
        ("style", w.UINT), ("proc", window_proc), ("class_extra", c.c_int),
        ("window_extra", c.c_int), ("instance", w.HINSTANCE), ("icon", w.HICON),
        ("cursor", w.HANDLE), ("background", w.HBRUSH), ("menu", w.LPCWSTR),
        ("name", w.LPCWSTR),
    ]

entry = WindowClass(proc=receive, instance=kernel.GetModuleHandleW(None), name="PortKeyboardFixture")
user.RegisterClassW.argtypes = [c.POINTER(WindowClass)]
user.RegisterClassW.restype = w.ATOM
if not user.RegisterClassW(c.byref(entry)):
    raise c.WinError(c.get_last_error())
user.CreateWindowExW.argtypes = [
    w.DWORD, w.LPCWSTR, w.LPCWSTR, w.DWORD, c.c_int, c.c_int,
    c.c_int, c.c_int, w.HWND, w.HMENU, w.HINSTANCE, c.c_void_p,
]
user.CreateWindowExW.restype = w.HWND
if not user.CreateWindowExW(0, entry.name, "Hidden test fixture", 0,
                            0, 0, 64, 64, None, None, entry.instance, None):
    raise c.WinError(c.get_last_error())
message = w.MSG()
status = user.GetMessageW(c.byref(message), None, 0, 0)
while status > 0:
    user.DispatchMessageW(c.byref(message))
    status = user.GetMessageW(c.byref(message), None, 0, 0)
if status < 0:
    raise c.WinError(c.get_last_error())
print(json.dumps(events))
'''


def event(seconds, message, key):
    return {"seconds": seconds, "message": message, "key": key}


class KeyboardTimeline(unittest.TestCase):
    def test_canonical_receipt_preserves_focus_and_key_order(self):
        events = [event(0, 7, 0), event(0.2, 256, 90), event(0.3, 257, 90)]
        self.assertEqual(tool.checked_timeline(events), [(0, 7, 0), (0.2, 256, 90), (0.3, 257, 90)])

    def test_arbitrary_messages_and_invalid_keys_are_rejected(self):
        for row in (event(0, 0x0010, 0), event(0, 7, 7), event(0, 256, 0), event(0, 257, 255)):
            with self.subTest(row=row), self.assertRaisesRegex(ValueError, "Only focus and virtual-key"):
                tool.checked_timeline([row])

    def test_invalid_or_out_of_order_times_are_rejected(self):
        for seconds in (float("nan"), float("inf"), -1, 1, "4", True, 10 ** 400):
            with self.subTest(seconds=seconds), self.assertRaises(ValueError):
                tool.checked_timeline([event(2, 7, 0), event(seconds, 256, 90)])

    @unittest.skipUnless(os.name == "nt", "requires an actual Win32 window")
    def test_real_hidden_window_receives_only_owned_extended_key(self):
        # Windows venv python.exe redirects to a different PID. Start the base
        # interpreter so the fixture HWND is owned by this exact Popen child.
        with subprocess.Popen([sys._base_executable, "-B", "-c", WINDOW_FIXTURE],
                              stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                              creationflags=subprocess.CREATE_NO_WINDOW) as child:
            try:
                with self.assertRaisesRegex(RuntimeError, "No matching hidden window"):
                    tool.HiddenWindowKeyboard(child, "OtherWindowClass", timeout=0.15)
                keyboard = tool.HiddenWindowKeyboard(child, "PortKeyboardFixture", timeout=4)
                keyboard.post(7)
                keyboard.replay([event(0.05, 256, 39), event(0.1, 257, 39)], time.monotonic())
                stdout, stderr = child.communicate(timeout=4)
            except RuntimeError as error:
                fixture_returncode = child.poll()
                if fixture_returncode is None:
                    child.terminate()
                failed_stdout, failed_stderr = child.communicate(timeout=4)
                raise RuntimeError(f"{error}; fixture exit before cleanup={fixture_returncode}; "
                                   f"stdout={failed_stdout!r}; stderr={failed_stderr!r}") from error
            finally:
                if child.poll() is None:
                    child.terminate()
                    child.wait(timeout=4)
        self.assertEqual(child.returncode, 0, stderr)
        received = json.loads(stdout)
        self.assertEqual([row[:2] for row in received], [[7, 0], [256, 39], [257, 39]])
        self.assertEqual(received[1][2] & 0xC1000000, 0x01000000)
        self.assertEqual(received[2][2] & 0xC1000000, 0xC1000000)


class StateAnchorKeyboard(unittest.TestCase):
    def plan(self):
        return {"anchor": {"room": 258, "player.ready": 1}, "end_offset": 5,
                "events": [{"offset": 2, "keys": [87]}, {"offset": 4, "keys": []}]}

    def test_first_exact_anchor_and_next_update_edges(self):
        planner = tool.AnchorKeyboard(self.plan())
        self.assertEqual(planner.observe({"tick": 20, "room": 0}), [])
        self.assertEqual(planner.observe({"tick": 21, "room": 258, "player": {"ready": 1}}), [])
        self.assertEqual(planner.anchor_tick, 21)
        self.assertEqual(planner.observe({"tick": 22}), [(256, 87)])
        self.assertEqual(planner.observe({"tick": 23}), [])
        self.assertEqual(planner.observe({"tick": 24}), [(257, 87)])
        planner.observe({"tick": 25})
        planner.observe({"tick": 26})
        planner.finish()

    def test_anchor_requires_exact_type_and_present_path(self):
        planner = tool.AnchorKeyboard(self.plan())
        self.assertFalse(planner.matches({"room": 258, "player": {"ready": True}}))
        self.assertFalse(planner.matches({"room": 258}))
        self.assertFalse(planner.matches({"room": 258.0, "player": {"ready": 1}}))

    def test_tick_gaps_duplicates_and_invalid_rows_are_errors(self):
        for tick in (1, 3, True, -1, "2"):
            with self.subTest(tick=tick), self.assertRaises(ValueError):
                planner = tool.AnchorKeyboard(self.plan())
                planner.observe({"tick": 1})
                planner.observe({"tick": tick})
        with self.assertRaises(ValueError):
            tool.AnchorKeyboard(self.plan()).observe([])

    def test_invalid_plan_is_rejected_before_posting(self):
        bad = [None, {}, {**self.plan(), "anchor": {}},
               {**self.plan(), "anchor": {"player..ready": 1}},
               {**self.plan(), "anchor": {"room": []}},
               {**self.plan(), "end_offset": True}, {**self.plan(), "events": None}]
        for event in (None, {}, {"offset": 2, "keys": [87, 87]},
                      {"offset": 0, "keys": []}, {"offset": 5, "keys": []},
                      {"offset": 1, "keys": [True]}, {"offset": 1, "keys": [255]},
                      {"offset": 1, "keys": "W"}):
            bad.append({**self.plan(), "events": [event]})
        bad.append({**self.plan(), "events": [{"offset": 3, "keys": []},
                                              {"offset": 2, "keys": []}]})
        for plan in bad:
            with self.subTest(plan=plan), self.assertRaises(ValueError):
                tool.AnchorKeyboard(plan)

    def test_plan_is_copied_and_simultaneous_edges_are_stable(self):
        plan = self.plan()
        plan["events"] = [{"offset": 1, "keys": [87, 65]}, {"offset": 2, "keys": [90, 65]}]
        planner = tool.AnchorKeyboard(plan)
        plan["events"][0]["keys"].clear()
        self.assertEqual(planner.observe({"tick": 0, "room": 258, "player": {"ready": 1}}),
                         [(256, 65), (256, 87)])
        self.assertEqual(planner.observe({"tick": 1}), [(257, 87), (256, 90)])
        for tick in range(2, 5):
            planner.observe({"tick": tick})
        self.assertEqual(planner.observe({"tick": 5}), [(257, 65), (257, 90)])
        self.assertEqual(planner.observe({"tick": 6}), [])
        planner.finish()

    def test_eof_requires_a_real_anchor_and_complete_plan(self):
        planner = tool.AnchorKeyboard(self.plan())
        with self.assertRaisesRegex(ValueError, "No matching"):
            planner.finish()
        planner.observe({"tick": 0, "room": 258, "player": {"ready": 1}})
        with self.assertRaisesRegex(ValueError, "before.*completed"):
            planner.finish()

    def keyboard(self):
        keyboard = object.__new__(tool.HiddenWindowKeyboard)
        keyboard.process = SimpleNamespace(poll=Mock(return_value=None))
        keyboard.hwnd = 123
        keyboard._matches = Mock(return_value=True)
        keyboard.user = SimpleNamespace(MapVirtualKeyW=Mock(return_value=17),
                                        PostMessageW=Mock(return_value=True))
        return keyboard

    def test_state_entry_reuses_owned_window_post_for_each_edge(self):
        plan = self.plan()
        plan["events"] = [{"offset": 1, "keys": [87, 65]}]
        keyboard = self.keyboard()
        actions = keyboard.post_state_plan(tool.AnchorKeyboard(plan),
                                           {"tick": 0, "room": 258, "player": {"ready": 1}})
        self.assertEqual(actions, [(256, 65), (256, 87)])
        self.assertEqual(keyboard._matches.call_count, 2)
        self.assertEqual([call.args[:3] for call in keyboard.user.PostMessageW.call_args_list],
                         [(123, 256, 65), (123, 256, 87)])

    def test_vanished_or_exited_owned_window_never_receives_keys(self):
        for exited in (False, True):
            keyboard = self.keyboard()
            if exited:
                keyboard.process.poll.return_value = 0
            else:
                keyboard._matches.return_value = False
            plan = self.plan()
            plan["events"] = [{"offset": 1, "keys": [87]}]
            with self.subTest(exited=exited), self.assertRaisesRegex(RuntimeError, "owned hidden window"):
                keyboard.post_state_plan(tool.AnchorKeyboard(plan),
                                         {"tick": 0, "room": 258, "player": {"ready": 1}})
            keyboard.user.PostMessageW.assert_not_called()


if __name__ == "__main__":
    unittest.main()
