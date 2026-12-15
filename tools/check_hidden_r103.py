"""Offline verification of a hidden, muted native R103 keyboard trial.

Local receipts are unsigned. This command never executes a supplied path or
starts the application. See hidden-r103.md for the scope and invocation.
"""
import argparse
import json
import math
from pathlib import Path
import struct

import ordinary_window_report
from workspace_paths import work_root

ordinary = ordinary_window_report.checker()
proof = ordinary.proof
require = proof.require
PROJECT = Path(__file__).resolve().parents[1]
DRIVER = Path(__file__).with_name("run-hidden-r103.py")
IDLE = 0x10BE18
BUTTONS = {90: 64, 39: 8192, 40: 16384, 67: 128}


def private(path):
    """Keep case evidence under the active verification root, without links."""
    path = Path(path).absolute()
    root = work_root(PROJECT) / "verification"
    require(root in path.parents and ".." not in path.parts, "expected a private verification path")
    for item in (path, *path.parents):
        if item.exists():
            ordinary.regular(item)
        if item == root:
            break
    require(path.resolve() == path, "linked verification path")
    return path


def archived_native(inputs, receipt_path, snapshot):
    receipt, _ = inputs.report(private(receipt_path))
    report_path = private(receipt_path.parent / "build-report.json")
    inputs.checked(report_path, receipt["report_sha256"])
    report, _ = inputs.report(report_path)
    source, _ = inputs.report(private(snapshot))
    exe = private(receipt_path.parent / "godhand-windows.exe")
    require(receipt["target"] == report["target"] == "native" and
            receipt["report_fresh"] is True and type(receipt["returncode"]) is int and
            receipt["returncode"] == 0 and report["status"] == "built" and
            Path(receipt["archived_executable"]) == Path(report["archived_executable"]) == exe and
            inputs.checked(exe, receipt["executable_sha256"]) == report["executable_sha256"],
            "not a successful archived native build")
    steps = proof.steps(report, "native")
    require("link" in steps and "compile-cxx-main" in steps and
            all(isinstance(s["command"], list) and s["command"] and
                all(isinstance(a, str) and "GH_NATIVE_STARTUP_QA" not in a and
                    "GH_STARTUP_CPU_QA" not in a for a in s["command"]) for s in report["steps"]),
            "missing ordinary driver or QA build")
    require(source["clean_git_head"]["verified"] is True and
            Path(receipt["command"][2]) == snapshot.parent.parent / "tools/build-windows.py" and
            report["source_sha256"] and all(source["source_sha256"].get(k) == v
                                           for k, v in report["source_sha256"].items()),
            "build differs from clean snapshot")
    require(b"NATIVE_TEST_SESSION_VOLUME" in exe.read_bytes(), "missing process volume protection")
    return exe, receipt["executable_sha256"], source["clean_git_head"]["head"]


def card(inputs, ref):
    launch, _ = inputs.report(private(ref / "launch.json"))
    expected = ordinary.manifest(launch["card_before"], "reference card")
    require(ordinary.disk_manifest(private(ref / "profile"), inputs) == expected,
            "private reference card changed")
    return expected


def check_copy(inputs, case, ref, expected):
    directory = private(case / "profile")
    require(ordinary.disk_manifest(directory, inputs) == expected and
            all(not (directory / name).samefile(ref / "profile" / name) for name in expected),
            "missing, changed or shared card copy")


def command(exe, case, iso, ffmpeg):
    return [str(exe), "--iso", str(iso), "--ffmpeg", str(ffmpeg), "--profile", str(case / "profile"),
            "--hidden", "--muted", "--max-ticks", "2700", "--trace-native-input"]


def settings(case):
    return dict(GODHAND_TEST_VOLUME_PERCENT="10", GODHAND_TRACE_NATIVE_INPUT="1",
                GODHAND_TRACE_NATIVE_ENEMIES="1", GODHAND_WINDOW_CAPTURE_DIR=str(case / "capture"))


def menu(row):
    """Load a prepared two-slot card. Never select format, overwrite or save."""
    save, c, title = row["save_map"], row["card"], row["title"]
    if save["active"]:
        if save["phase"] == 5:
            require(save["selected"] in (0, 1), "unexpected map choice")
            return (40 if save["selected"] == 0 else 90), "map-continue"
    elif c["load_mode"]:
        if c["load_phase"] == 2 and c["phase"] in (3, 4) and c["subphase"] in (1, 2):
            require(c["present_mask"] == 3, "expected two prepared slots")
            return 90, "card-load-" + str(c["phase"])
    elif title["live"]:
        if title["mode"] == 1:
            return 90, "title-start"
        if (title["mode"] == 3 and title["phase"] in (1, 2, 3) and title["subphase"] == 1
                and (title["phase"] == 1 or title["timer"] >= 5)):
            return (39 if title["phase"] == 2 and title["selection"] == 0 else 90), "title-choice"


def active(row):
    return (row["room"] == 0x103 and row["game_state"] == 4 and not row["event_state"]
            and row["player"]["ready"] and row["player"]["updates"] >= 8)


def actions(record, rows):
    events = record["events"]
    require(events[0]["message"] == 7 and events[0]["key"] == events[0]["tick"] == 0 and
            events[-1]["message"] == 16 and events[-1]["tick"] == record["close_observed_tick"] and
            events[0]["hwnd"] and all(e["hwnd"] == events[0]["hwnd"] and e["pid"] == record["pid"]
                                     for e in events), "wrong window or close")
    downs = events[1:-1:2]
    require(len(events) == 2 + 2 * len(downs) and
            [e["tag"] for e in downs[-2:]] == ["forward", "square"], "incomplete route")
    previous = 0
    expected_keys = {}
    for down, up in zip(downs, events[2:-1:2]):
        key, a, b = down["key"], down["received"], down["released"]
        tick = down["tick"]
        require(down["message"] == 256 and up["message"] == 257 and key == up["key"] and
                previous < tick < a <= down["keyup"] == up["tick"] < b <= record["close_observed_tick"]
                and down["sample"] == rows[a-1], "wrong input order or received sample")
        context = rows[tick-1]
        require(context["input"]["focused"], "key posted without focus")
        if down["tag"] in ("forward", "square"):
            require(active(context) and context["player"]["state_entry"] == IDLE and
                    key == (87 if down["tag"] == "forward" else 67), "unexpected action")
        else:
            require(context["room"] != 0x103 and menu(context) == (key, down["tag"]), "menu mismatch")
        first, last = rows[a-1]["input"], rows[b-1]["input"]
        if key == 87:
            require(first["axes"] == [0, 127, 0, 0] and last["axes"] == [0]*4 and
                    all(r["input"]["axes"] == first["axes"] for r in rows[a-1:b-1]), "forward not received")
        else:
            bit = BUTTONS[key]
            require(first["pressed"] & bit and last["released"] & bit, "missing actual key edge")
        expected_keys.update(dict.fromkeys(range(a, b), key))
        previous = b
    # Compare every sampled button and both sticks, including idle gaps.
    # Game-side D-pad synthesis can affect 'held', so use 'digital' here.
    for r in rows:
        key, pad = expected_keys.get(r["tick"]), r["input"]
        require(pad["digital"] == BUTTONS.get(key, 0) and
                pad["axes"] == ([0, 127, 0, 0] if key == 87 else [0]*4),
                "unexplained input or missing held sample")
    loads = [e["tag"] for e in downs if e["tag"].startswith("card-load")]
    require(loads == ["card-load-3", "card-load-4"] and downs[-3]["tag"] == "map-continue" and
            downs[-3]["key"] == 90, "missing load or continue")
    return downs


def roster(row, group, summary):
    require(summary["tick"] == row["tick"] and summary["room"] == row["room"] and
            summary["status"] == 0 and summary["count"] == len(group) == len({e["handle"] for e in group})
            and all(all(e[k] == summary[k] for k in ("tick", "room", "room_epoch")) for e in group),
            "mismatched enemy roster")


def observations(trace, rows):
    data = trace.read_bytes()
    require(data.endswith(b"\n"), "truncated trace")
    group, rosters, captures = [], [], []
    tick = 0
    for line in data.splitlines():
        tag, _, payload = line.partition(b" ")
        if tag == b"NATIVE_INPUT":
            require(tick == len(rosters) and not group, "missing roster")
            tick += 1
        elif tag == b"NATIVE_ENEMY_STATE":
            require(tick > len(rosters), "orphan enemy")
            group.append(json.loads(payload))
        elif tag == b"NATIVE_ENEMY_ROSTER":
            require(tick == len(rosters)+1, "duplicate roster")
            roster(rows[tick-1], group, json.loads(payload))
            rosters.append(group)
            group = []
        elif tag == b"NATIVE_WINDOW_CAPTURE":
            captures.append(dict(after_tick=tick, info=json.loads(payload)))
    require(tick == len(rosters) == len(rows) and len(captures) == 1, "missing roster or ambiguous capture")
    return rosters, captures


def capture(inputs, case, record, rows, captures, attack):
    directory = private(case / "capture")
    request = private(directory / "request.txt")
    inputs.checked(request)
    require(request.read_bytes() == b"1\n", "bad capture request")
    meta, _ = inputs.report(private(directory / "backbuffer-1.json"))
    raw = private(directory / "backbuffer-1.rgba")
    digest = inputs.checked(raw, record["pixels_sha256"])
    require(meta == dict(status="captured", source="swapchain-backbuffer-before-present", token=1,
                         present_serial=meta["present_serial"], width=640, height=480, format="RGBA8",
                         bytes=640*480*4) and raw.stat().st_size == meta["bytes"] and
            type(meta["present_serial"]) is int and meta["present_serial"] > 0 and
            captures == record["captures"] and captures[0]["info"] ==
            {k: meta[k] for k in ("status", "source", "token", "present_serial", "width", "height")},
            "inconsistent native backbuffer evidence")
    t = captures[0]["after_tick"]
    require(attack <= record["capture_request_tick"] <= t < record["close_observed_tick"] and
            rows[t-1]["scene_presents"] + 1 == rows[t]["scene_presents"] and
            all(r["player"]["state"][1] == 11 for r in rows[t-1:t+1]), "capture outside Square presentation")
    return dict(ticks=[t, t+1], present_serial=meta["present_serial"], sha256=digest)


def terminal_state(record, rows, result):
    close = record["close_observed_tick"]
    require(record["close_reason"] == "route-owned-WM_CLOSE" and not record.get("forced_cleanup") and
            not record.get("error") and record["returncode"] == result["exit_code"] == 0 and
            result["window_error"] == 4 and result["ticks"] == len(rows) and
            close == record["trace_rows_observed"] and len(rows) in (close, close+1) and
            result["hidden"] is True and result["muted"] is True and result["synthetic_input"] is False
            and result["prefix_mode"] is False and result["room"] == "0103" and result["game_state"] == 4 and
            result["frontier"] == "00000000" and result["world_packets_submitted"] > 0 and
            all(result[k] == 0 for k in ("host_error", "subsystem_error", "renderer_error",
                                        "world_gpu_error", "effect_post_error", "host_phase")),
            "not a clean hidden native close")
    require(all(r["input"]["synthetic"] is False for r in rows) and
            all(not any(r["input"][k] for k in ("held", "pressed", "released")) and
                r["input"]["axes"] == [0]*4 for r in rows[close-1:]), "synthetic or active close tail")


def position(actor):
    return struct.unpack("<3f", struct.pack("<3I", *actor["position_bits"]))


def approach(row, group):
    """Choose a running first-wave actor for input timing only."""
    candidates = []
    for e in group:
        if (e["kind"] == 0x204 and e["dependency"] == 0x200 and e["stamp"] in (2, 3)
                and e["state"] == [0, 6, 1] and e["hp"] > 0):
            distance = math.dist(position(row["player"]), position(e))
            if distance <= 3.4:
                candidates.append((distance, e))
    return min(candidates, key=lambda item: item[0], default=(None, None))[1]


def identity(e):
    return tuple(e[k] for k in ("room_epoch", "handle", "kind", "dependency", "stamp"))


def opening_hit(rows, rosters, first, square, request_tick, frame):
    """Require an observed drop, reaction and presentation for the approached actor."""
    posted, attack = square["tick"], square["received"]
    target = approach(rows[posted-1], rosters[posted-1])
    require(target and type(request_tick) is int and first < posted < attack < request_tick <= attack+25 and
            request_tick <= frame["ticks"][0] <= request_tick+1, "missing approach or late hit capture")
    key = identity(target)
    require(all(type(v) is int for v in key) and key[0] > 0 and key[1] > 0, "invalid enemy identity")
    hp = target["hp"]
    after = prior_state = None
    for tick in range(first, frame["ticks"][1]+1):
        group = rosters[tick-1]
        same = [e for e in group if e["stamp"] == target["stamp"]]
        require(len(same) == 1 and identity(same[0]) == key, "first wave target changed or disappeared")
        e = same[0]
        require(type(e["hp"]) is int and e["hp"] >= 0, "invalid enemy HP")
        player = rows[tick-1]["player"]
        if tick > attack:
            require(player["state"] == [0, 11, 1] and player["hp"] == rows[attack-1]["player"]["hp"] > 0,
                    "interrupted Square or simultaneous player damage")
        if tick < request_tick:
            require(e["hp"] == hp, "earlier HP change")
        elif tick == request_tick:
            distance = math.dist(position(player), position(e))
            require(e["hp"] < hp and distance <= 2 and prior_state and prior_state[0] == 0 and e["state"][0] == 1 and
                    rows[tick-2]["scene_presents"] + 1 == rows[tick-1]["scene_presents"],
                    "no close enemy HP drop and reaction during Square")
            after = e["hp"]
        else:
            require(e["hp"] == after, "HP changed again before capture")
        prior_state = e["state"]
    return dict(tick=request_tick, room_epoch=key[0], handle=key[1], kind=key[2], dependency=key[3],
                stamp=key[4], hp_before=hp, hp_after=after, distance=distance)


def verify(case, legacy_driver=None, require_first_hit=False):
    case = private(case)
    inputs = proof.Inputs()
    launch, _ = inputs.report(private(case / "launch.json"))
    record, _ = inputs.report(private(case / "process.json"))
    require(all((v == [] if k in ("events", "volume", "captures") else record[k] == v)
                for k, v in launch.items()), "launch changed")
    if "schema" in launch:
        require(launch["schema"] == 1, "unsupported hidden run schema")
        inputs.checked(PROJECT / "skill/ps2-source-port/scripts/win32_keyboard.py", launch["keyboard_sha256"])
    else:
        require(legacy_driver and "first_hit" not in launch, "pre-schema receipt requires the original driver")
    driver = private(legacy_driver) if legacy_driver else DRIVER
    inputs.checked(driver, launch["driver_sha256"])
    hit_mode = launch.get("first_hit", False)
    require(type(hit_mode) is bool and (hit_mode or not require_first_hit), "missing first-hit route")
    pins = {private(k): v for k, v in launch["pinned"].items()}
    require(len(launch["pinned"]) == len(pins) == 3 and
            {p.name for p in pins} == {"receipt.json", "source-snapshot.json", "launch.json"},
            "missing evidence pins")
    for f, digest in pins.items():
        inputs.checked(f, digest)
    paths = {f.name: f for f in pins}
    exe, digest, source = archived_native(inputs, paths["receipt.json"], paths["source-snapshot.json"])
    ref = private(launch["reference"])
    require(paths["launch.json"] == ref / "launch.json" and digest == record["exe_sha256"] and
            source == record["source"], "wrong frozen source, EXE or reference")
    expected = card(inputs, ref)
    check_copy(inputs, case, ref, expected)
    require(expected == record["profile_before"] == record["profile_after"] == record["reference_after"] and
            record.get("user_saves_before") == record.get("user_saves_after"), "card changed")
    argv = launch["argv"]
    child, _ = inputs.report(private(case / "pid.json"))
    require(launch["cwd"] == str(case) and launch["environment_overrides"] == settings(case) and
            argv == command(exe, case, argv[2], argv[4]) and child == dict(pid=record["pid"], argv=argv)
            and type(record["pid"]) is int and record["pid"] > 0, "unexpected launch contract")
    trace, stdout = private(case / "stderr.log"), private(case / "stdout.log")
    for path in (trace, stdout):
        inputs.checked(path, record["output_sha256"][path.name])
    result, _ = ordinary.capture_terminal(stdout)
    rows = ordinary.trace_rows(trace)
    terminal_state(record, rows, result)
    require(record["foreground_before"] != record["events"][0]["hwnd"] and
            record["foreground_after"] != record["events"][0]["hwnd"], "foreground game window")
    volumes = ordinary.test_volume_evidence(trace, record)["records"]
    require({v["backend"] for v in volumes} == {"xaudio2", "movie", "adx"} and
            volumes == record["volume"], "incomplete process gain evidence")
    rosters, captures = observations(trace, rows)
    downs = actions(record, rows)
    move, square = downs[-2:]
    first, attack = move["tick"], square["received"]
    require(move["hold"] == launch.get("forward_ticks", 12) and 1 <= move["hold"] <= 90 and
            move["keyup"] == move["received"] + move["hold"] - 1 and
            all(active(r) for r in rows[first-1:]) and rows[attack-1]["player"]["state"][1:] == [11, 0] and
            rows[attack]["player"]["state"][1:] == [11, 1] and
            result["scene_frames_presented"] >= rows[-1]["scene_presents"] > rows[first-1]["scene_presents"],
            "R103 control, Square action or scene missing")

    distance = math.dist(position(rows[first-1]["player"]), position(rows[move["released"]-1]["player"]))
    require(math.isfinite(distance) and distance > 0, "no measured movement")
    frame = capture(inputs, case, record, rows, captures, attack)
    initial = rosters[first-1]
    require(all(any(e["stamp"] == i and e["dependency"] == 0x214+i and e["kind"] == 0x204
                    for e in initial) for i in (0, 1)), "missing opening twins")
    def health(group):
        return sorted((e["handle"], e["kind"], e["stamp"], e["dependency"], e["hp"]) for e in group)
    extra = {}
    if hit_mode:
        extra["first_hit"] = opening_hit(rows, rosters, first, square, record["capture_request_tick"], frame)
    inputs.recheck()
    return dict(status="verified", source=source, exe_sha256=digest, ticks=len(rows), key_pairs=len(downs),
                room_entry=next(r["tick"] for r in rows if r["room"] == 259), control=first,
                forward=move["received"], movement=distance, square=attack, capture=frame,
                roster_and_hp_unchanged=all(health(g) == health(initial) for g in rosters[first-1:]),
                volume_samples=len(volumes), scene_presents=result["scene_frames_presented"], exit_code=0,
                foreground_same_at_end=record["foreground_before"] == record["foreground_after"], **extra)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("case", type=Path)
    parser.add_argument("--legacy-driver", type=Path, help="hash the original private driver without importing it")
    parser.add_argument("--require-first-hit", action="store_true", help="reject ordinary movement/attack trials")
    args = parser.parse_args()
    try:
        print(json.dumps(verify(args.case, args.legacy_driver, args.require_first_hit), indent=2))
    except (OSError, ValueError, KeyError, TypeError, IndexError, OverflowError, struct.error) as error:
        parser.error(str(error))
