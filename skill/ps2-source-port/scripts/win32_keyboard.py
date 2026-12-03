"""Replay keyboard messages to a hidden window owned by a test subprocess."""

import ctypes
from copy import deepcopy
from ctypes import wintypes
from math import isfinite
import subprocess
import time


WM_SETFOCUS = 0x0007
WM_KEYDOWN = 0x0100
WM_KEYUP = 0x0101
# Some layouts return keypad scan codes for the separate navigation keys.
EXTENDED_KEYS = frozenset((*range(0x21, 0x29), 0x2C, 0x2D, 0x2E, 0x5B, 0x5C, 0x5D, 0x6F, 0xA3, 0xA5))


def check_message(message, key):
    if type(message) is not int or type(key) is not int:
        raise ValueError("Keyboard messages and keys require integers")
    if not ((message == WM_SETFOCUS and key == 0)
            or (message in (WM_KEYDOWN, WM_KEYUP) and 1 <= key <= 254)):
        raise ValueError("Only focus and virtual-key messages are supported")


def checked_timeline(events):
    timeline = []
    previous = 0
    for row in events:
        seconds, message, key = row["seconds"], row["message"], row["key"]
        if type(seconds) not in (int, float):
            raise ValueError("Keyboard event times must be numeric")
        try:
            seconds = float(seconds)
        except OverflowError as error:
            raise ValueError("Keyboard event time exceeds the available numeric range") from error
        if not isfinite(seconds) or seconds < previous:
            raise ValueError("Keyboard event times must be finite and nondecreasing")
        check_message(message, key)
        timeline.append((seconds, message, key))
        previous = seconds
    return timeline


class AnchorKeyboard:
    """Plan key edges from continuous, read-only ordinary state snapshots.

    Offset1 is posted after the anchor snapshot, for the next input update.
    This only plans messages: actual received input must be checked separately.
    """

    def __init__(self, plan):
        if not isinstance(plan, dict):
            raise ValueError("A dictionary plan is required")
        self.plan = deepcopy(plan)
        self.anchor_tick = self.previous_tick = None
        self.cursor = 0
        self.held = set()
        self.complete = False
        anchor = self.plan.get("anchor")
        if not isinstance(anchor, dict) or not anchor:
            raise ValueError("A nonempty explicit anchor is required")
        for path, expected in anchor.items():
            if not isinstance(path, str) or not all(path.split(".")):
                raise ValueError("Anchor paths require nonempty dictionary keys")
            if type(expected) not in (int, str, bool, type(None)):
                raise ValueError("Anchor values must be exact scalar values")
        end = self.plan.get("end_offset")
        if type(end) is not int or end < 1:
            raise ValueError("A positive end offset is required")
        previous = 0
        events = self.plan.get("events")
        if not isinstance(events, list):
            raise ValueError("An event list is required")
        for event in events:
            if not isinstance(event, dict) or not {"offset", "keys"} <= event.keys():
                raise ValueError("Each event requires offset and keys")
            offset, keys = event["offset"], event["keys"]
            if type(offset) is not int or not previous < offset < end:
                raise ValueError("Event offsets must be positive, ordered, and before the end")
            if not isinstance(keys, list):
                raise ValueError("Virtual keys must be a list")
            for key in keys:
                check_message(WM_KEYDOWN, key)
            if len(set(keys)) != len(keys):
                raise ValueError("Virtual keys must be unique")
            previous = offset

    def matches(self, row):
        for path, expected in self.plan["anchor"].items():
            actual = row
            for part in path.split("."):
                if not isinstance(actual, dict) or part not in actual:
                    return False
                actual = actual[part]
            if type(actual) is not type(expected) or actual != expected:
                return False
        return True

    def observe(self, row):
        tick = row.get("tick") if isinstance(row, dict) else None
        if type(tick) is not int or tick < 0:
            raise ValueError("Trace ticks must be nonnegative integers")
        if self.previous_tick is not None and tick != self.previous_tick + 1:
            raise ValueError("Duplicate or missing trace tick")
        self.previous_tick = tick
        if self.complete:
            return []
        if self.anchor_tick is None:
            if not self.matches(row):
                return []
            self.anchor_tick = tick
        offset = tick - self.anchor_tick
        if offset >= self.plan["end_offset"]:
            self.complete = True
            actions = [(WM_KEYUP, key) for key in sorted(self.held)]
            self.held.clear()
            return actions
        actions = []
        while self.cursor < len(self.plan["events"]):
            event = self.plan["events"][self.cursor]
            if event["offset"] > offset + 1:
                break
            if event["offset"] != offset + 1:
                raise ValueError("Missed key dispatch deadline")
            target = set(event["keys"])
            actions.extend((WM_KEYUP, key) for key in sorted(self.held - target))
            actions.extend((WM_KEYDOWN, key) for key in sorted(target - self.held))
            self.held = target
            self.cursor += 1
        return actions

    def finish(self):
        """Reject an empty/unanchored or truncated full-plan receipt at EOF."""
        if self.anchor_tick is None:
            raise ValueError("No matching startup state anchor was observed")
        if not self.complete:
            raise ValueError("Trace ended before the state plan completed")


_NO_SELECTION = object()


class PendingInputAction:
    """Observe a posted action's first real edge before dispatching the next UI state.

    The caller supplies its trace's mask and eligibility, never a UI subphase
    requirement. This class sends no input and cannot turn a post into a receipt.
    """

    def __init__(self, posted_tick, mask, *, selection_before=_NO_SELECTION):
        if type(posted_tick) is not int or posted_tick < 0 or type(mask) is not int or mask <= 0:
            raise ValueError("An action requires a nonnegative posted tick and positive input mask")
        self.posted_tick, self.mask = posted_tick, mask
        self.selection_before = deepcopy(selection_before) if selection_before is not _NO_SELECTION else _NO_SELECTION
        self.receipt = {}
        self.previous_tick = None
        self.previous_sample = None

    def observe(self, tick, pressed, released, *, eligible=True, selection=_NO_SELECTION):
        if (any(type(n) is not int or n < 0 for n in (tick, pressed, released))
                or type(eligible) is not bool):
            raise ValueError("Input observations require nonnegative integer fields and boolean eligibility")
        sample = (pressed, released, eligible, selection is not _NO_SELECTION,
                  deepcopy(selection) if selection is not _NO_SELECTION else None)
        if self.previous_tick is not None:
            if tick < self.previous_tick or (tick == self.previous_tick and sample != self.previous_sample):
                raise ValueError("Conflicting or out-of-order action observation")
            if tick == self.previous_tick:
                return deepcopy(self.receipt)
        self.previous_tick, self.previous_sample = tick, sample
        if tick <= self.posted_tick:
            return deepcopy(self.receipt)
        if eligible and pressed & self.mask:
            self.receipt.setdefault('received_tick', tick)
        if 'received_tick' in self.receipt:
            # The release may arrive after the action changed the UI context.
            if released & self.mask:
                self.receipt.setdefault('released_tick', tick)
            if (eligible and selection is not _NO_SELECTION and self.selection_before is not _NO_SELECTION
                    and selection != self.selection_before):
                self.receipt.setdefault('selection_changed_tick', tick)
                self.receipt.setdefault('selection_after', deepcopy(selection))
        return deepcopy(self.receipt)


class HiddenWindowKeyboard:
    def __init__(self, process, window_class, timeout=12):
        self.process = process
        self.window_class = window_class
        self.user = ctypes.WinDLL("user32", use_last_error=True)
        callback = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
        self.user.EnumWindows.argtypes = [callback, wintypes.LPARAM]
        self.user.GetWindowThreadProcessId.argtypes = [wintypes.HWND, ctypes.POINTER(wintypes.DWORD)]
        self.user.GetClassNameW.argtypes = [wintypes.HWND, wintypes.LPWSTR, ctypes.c_int]
        self.user.IsWindowVisible.argtypes = [wintypes.HWND]
        self.user.MapVirtualKeyW.argtypes = [wintypes.UINT, wintypes.UINT]
        self.user.PostMessageW.argtypes = [wintypes.HWND, wintypes.UINT, wintypes.WPARAM, wintypes.LPARAM]
        self.user.PostMessageW.restype = wintypes.BOOL

        matches = []

        @callback
        def find(hwnd, _):
            if self._matches(hwnd):
                matches.append(hwnd)
            return True

        deadline = time.monotonic() + timeout
        while process.poll() is None and time.monotonic() < deadline:
            matches.clear()
            if not self.user.EnumWindows(find, 0):
                raise ctypes.WinError(ctypes.get_last_error())
            if len(matches) > 1:
                raise RuntimeError("Multiple matching windows in the test process")
            if matches:
                self.hwnd = matches[0]
                return
            time.sleep(0.025)
        raise RuntimeError("No matching hidden window in the test process")

    def _matches(self, hwnd):
        pid = wintypes.DWORD()
        self.user.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
        if pid.value != self.process.pid or self.user.IsWindowVisible(hwnd):
            return False
        name = ctypes.create_unicode_buffer(256)
        return bool(self.user.GetClassNameW(hwnd, name, len(name))) and name.value == self.window_class

    def post(self, message, key=0):
        check_message(message, key)
        if self.process.poll() is not None or not self._matches(self.hwnd):
            raise RuntimeError("The owned hidden window vanished before the keyboard event")

        flags = 0
        if key:
            scan = self.user.MapVirtualKeyW(key, 4)
            flags = 1 | ((scan & 0xFF) << 16)
            if scan & 0xFF00 or key in EXTENDED_KEYS:
                flags |= 0x01000000
            if message == WM_KEYUP:
                flags |= 0xC0000000
        if not self.user.PostMessageW(self.hwnd, message, key, flags):
            raise ctypes.WinError(ctypes.get_last_error())

    def replay(self, events, started_at):
        for seconds, message, key in checked_timeline(events):
            remaining = started_at + seconds - time.monotonic()
            if remaining > 0:
                try:
                    self.process.wait(timeout=remaining)
                except subprocess.TimeoutExpired:
                    pass
            self.post(message, key)

    def post_state_plan(self, planner, row):
        """Post one snapshot's planned edges through the owned-window checks.

        Visible/private-desktop subclasses retain their existing _matches and
        discovery policy. A failed post raises; it is not an input receipt.
        """
        actions = planner.observe(row)
        for message, key in actions:
            self.post(message, key)
        return actions
