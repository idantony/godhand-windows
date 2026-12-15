"""Run one fresh hidden native R103 trial, then check its original logs.

Only a new child and an independent copy of a verification card are allowed.
The tool has no foreground, global keyboard, live save or audio mixer controls.
See hidden-r103.md for CLI examples and limits.
"""
import argparse
import ctypes
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time

import check_hidden_r103 as check
from check_hidden_r103 import require, private


def save(path, value):
    with path.open("x", encoding="utf-8") as stream:
        json.dump(value, stream, indent=2)


def prepare(args):
    inputs = check.proof.Inputs()
    case, ref = private(args.case), private(args.reference)
    receipt, snapshot = private(args.receipt), private(args.snapshot)
    require(not case.exists() and case.parent.is_dir() and 1 <= args.forward_ticks <= 90,
            "use a fresh case in an existing directory and 1..90 forward ticks")
    require(not any(p == case or p in case.parents for p in
                    (ref, receipt.parent, snapshot.parent.parent)), "case overlaps input directory")
    inputs.checked(receipt, args.receipt_sha256)
    exe, digest, source = check.archived_native(inputs, receipt, snapshot)
    expected = check.card(inputs, ref)
    iso, ffmpeg = args.iso.resolve(strict=True), args.ffmpeg.resolve(strict=True)
    require(iso.is_file() and iso.suffix.lower() == ".iso" and ffmpeg.is_file() and
            ffmpeg.name.lower() == "ffmpeg.exe", "provide local ISO and FFmpeg files")
    case.mkdir()
    (case / "capture").mkdir()
    # Refuse links during source enumeration and verify fresh distinct files.
    shutil.copytree(ref / "profile", case / "profile", symlinks=True)
    check.check_copy(inputs, case, ref, expected)
    launch = dict(schema=1, pinned={str(p): inputs.checked(p) for p in (receipt, snapshot, ref / "launch.json")},
                  source=source, reference=str(ref), exe_sha256=digest, driver_sha256=inputs.checked(check.DRIVER),
                  keyboard_sha256=inputs.checked(check.PROJECT / "skill/ps2-source-port/scripts/win32_keyboard.py"),
                  argv=check.command(exe, case, iso, ffmpeg), cwd=str(case),
                  environment_overrides=check.settings(case), profile_before=expected, forward_ticks=args.forward_ticks,
                  first_hit=args.first_hit)
    save(case / "launch.json", launch)
    inputs.recheck()
    return case, launch


class Route:
    """One outstanding key. Wait for the actual edge and release before advancing."""
    def __init__(self, forward_ticks, post, request, first_hit=False):
        self.forward_ticks, self.post, self.request = forward_ticks, post, request
        self.pending = self.control = self.attack = self.requested = None
        self.first_hit, self.target = first_hit, None
        self.wait_until = 0

    def press(self, key, tag, hold=2):
        self.pending = self.post(256, key)
        self.pending.update(tag=tag, hold=hold)

    def observe(self, row, group, captured):
        tick, player, pad = row["tick"], row["player"], row["input"]
        require(pad["synthetic"] is False and row["frontier"] == "00000000", "unexpected QA input or frontier")
        p = self.pending
        if p:
            key = p["key"]
            bit = check.BUTTONS.get(key, 0)
            require(pad["digital"] in (0, bit) and (pad["axes"] == [0]*4 or
                    (key == 87 and pad["axes"] == [0, 127, 0, 0])), "unexpected peripheral input")
            if "received" not in p:
                require(tick - p["tick"] < 30, "no press acknowledged")
                if not (pad["axes"] == [0, 127, 0, 0] if key == 87 else pad["pressed"] & bit):
                    return
                p.update(received=tick, sample=row)
                if key == 67:
                    self.attack = tick
            if "keyup" not in p and tick >= p["received"] + p["hold"] - 1:
                self.post(257, key)
                p["keyup"] = tick
            if "keyup" in p and tick > p["keyup"]:
                require(tick - p["keyup"] < 30, "no release acknowledged")
                if (pad["axes"] == [0]*4 if key == 87 else pad["released"] & bit):
                    p["released"] = tick
                    self.wait_until = max(p["tick"]+6, tick+2)
                    self.pending = None
            return
        if not pad["focused"] or tick < self.wait_until:
            return
        require(not pad["digital"] and pad["axes"] == [0]*4, "unexpected peripheral input")
        if row["room"] != 0x103:
            require(self.control is None, "left R103")
            action = check.menu(row)
            if action:
                self.press(*action)
            return
        if not check.active(row) or not group:
            return
        if self.control is None and player["state_entry"] == check.IDLE:
            self.control = tick
            self.press(87, "forward", self.forward_ticks)
        elif (self.control and tick >= self.control + 27 and not self.attack and
              player["state_entry"] == check.IDLE and not pad["held"]):
            if self.first_hit:
                self.target = check.approach(row, group)
                if self.target is None:
                    return
            self.press(67, "square")
        elif self.attack:
            ready = tick >= self.attack+5
            if self.first_hit:
                ready = any(check.identity(e) == check.identity(self.target) and
                            e["hp"] < self.target["hp"] for e in group)
                require(self.requested or tick <= self.attack+25, "no opening hit in the Square window")
            if not self.requested and ready and player["state"][1] == 11:
                self.request(tick)
                self.requested = tick
            return self.requested and captured and tick >= self.attack+25 and not pad["held"]


def monitor(child, case, record):
    # Import the repository helper only on the launch path, never from a receipt.
    sys.path.insert(0, str(check.PROJECT / "skill/ps2-source-port/scripts"))
    try:
        from win32_keyboard import HiddenWindowKeyboard
    finally:
        sys.path.pop(0)
    keyboard = HiddenWindowKeyboard(child, "GodHandNativeWindowHost", timeout=60)
    user = keyboard.user
    user.GetForegroundWindow.restype = ctypes.c_void_p
    tick = 0

    def post(message, key=0):
        require(child.poll() is None and keyboard.hwnd and keyboard._matches(keyboard.hwnd)
                and user.GetForegroundWindow() != keyboard.hwnd, "lost hidden child ownership")
        if message == 16:
            require(user.PostMessageW(keyboard.hwnd, 16, 0, 0), "WM_CLOSE failed")
        else:
            keyboard.post(message, key)
        event = dict(pid=child.pid, hwnd=keyboard.hwnd, tick=tick, message=message, key=key)
        record["events"].append(event)
        return event

    def request(t):
        tmp = case / "capture/request.tmp"
        with tmp.open("xb") as stream:
            stream.write(b"1\n")
        tmp.rename(case / "capture/request.txt")
        record["capture_request_tick"] = t

    start = last = time.monotonic()
    route = Route(record["forward_ticks"], post, request, record["first_hit"])
    group = []
    complete = True
    try:
        post(7)
        with (case / "stderr.log").open("rb") as stream:
            while time.monotonic()-start < 300 and time.monotonic()-last < 75:
                pos = stream.tell()
                line = stream.readline()
                if not line.endswith(b"\n"):
                    require(child.poll() is None, "child exited before controlled close")
                    stream.seek(pos)
                    time.sleep(.003)
                    continue
                tag, _, payload = line.partition(b" ")
                if tag == b"NATIVE_INPUT":
                    row = json.loads(payload)
                    require(complete and row["tick"] == tick+1, "missing input or roster")
                    complete = False
                    tick = row["tick"]
                    last = time.monotonic()
                elif tag == b"NATIVE_ENEMY_STATE":
                    group.append(json.loads(payload))
                elif tag == b"NATIVE_ENEMY_ROSTER":
                    require(not complete, "duplicate roster")
                    require(user.GetForegroundWindow() != keyboard.hwnd, "foreground game window")
                    check.roster(row, group, json.loads(payload))
                    complete = True
                    if route.observe(row, group, record["captures"]):
                        post(16)
                        record.update(close_observed_tick=tick, trace_rows_observed=tick,
                                      close_reason="route-owned-WM_CLOSE")
                        child.wait(timeout=20)
                        return
                    group = []
                elif tag == b"NATIVE_WINDOW_CAPTURE":
                    info = json.loads(payload)
                    require(route.requested and info["status"] == "captured", "backbuffer unavailable")
                    record["captures"].append(dict(after_tick=tick, info=info))
                elif tag == b"NATIVE_TEST_SESSION_VOLUME":
                    v = json.loads(payload)
                    require(v["status"] == "applied" and v["pid"] == child.pid and v["requested_percent"] == 10,
                            "missing volume protection")
                    record["volume"].append(v)
        raise TimeoutError("R103 route watchdog")
    finally:
        if child.poll() is None and not record.get("close_reason"):
            post(16)
            child.wait(timeout=10)


def run(args):
    require(os.name == "nt", "the native application requires Windows")
    case, launch = prepare(args)
    record = dict(launch, events=[], captures=[], volume=[])
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith("GODHAND_")}
    env.update(launch["environment_overrides"])
    get_foreground = ctypes.WinDLL("user32").GetForegroundWindow
    get_foreground.restype = ctypes.c_void_p
    record["foreground_before"] = get_foreground()
    start = time.monotonic()
    with (case / "stdout.log").open("xb") as out, (case / "stderr.log").open("xb") as err:
        child = subprocess.Popen(launch["argv"], cwd=case, env=env, stdin=subprocess.DEVNULL,
                                 stdout=out, stderr=err, creationflags=subprocess.CREATE_NO_WINDOW)
    try:
        record["pid"] = child.pid
        save(case / "pid.json", dict(pid=child.pid, argv=launch["argv"]))
        monitor(child, case, record)
        record["pixels_sha256"] = check.proof.digest(case / "capture/backbuffer-1.rgba")
    except BaseException as error:
        record["error"] = str(error)
        raise
    finally:
        if child.poll() is None:
            child.terminate()
            child.wait(timeout=10)
            record["forced_cleanup"] = True
        record.update(returncode=child.returncode, elapsed_seconds=round(time.monotonic()-start, 3),
                      foreground_after=get_foreground(),
                      output_sha256={name: check.proof.digest(case / name) for name in ("stdout.log", "stderr.log")})
        for name, root in (("profile_after", case), ("reference_after", Path(launch["reference"]))):
            record[name] = check.ordinary.disk_manifest(root / "profile", check.proof.Inputs())
        save(case / "process.json", record)
    result = check.verify(case, require_first_hit=args.first_hit)
    save(case / "checked.json", result)
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("case", type=Path)
    for name in ("receipt", "snapshot", "reference", "iso", "ffmpeg"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--receipt-sha256", required=True, help="trusted archived native receipt digest")
    parser.add_argument("--forward-ticks", type=int, default=12, help="hold W for 1..90 observed ticks")
    parser.add_argument("--first-hit", action="store_true", help="wait for an incoming enemy and verify a Square hit")
    args = parser.parse_args()
    try:
        print(json.dumps(run(args), indent=2))
    except (ValueError, TimeoutError, OSError, KeyError, TypeError, IndexError, subprocess.TimeoutExpired) as error:
        parser.error(str(error))
