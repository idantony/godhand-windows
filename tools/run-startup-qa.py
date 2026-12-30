"""Run one hidden/muted title probe from an exact frozen Windows build.

Writes fresh process/stdout/stderr receipts in the matching workspace. This
does not build, publish, certify gameplay, or replace record-native-milestone.
"""
import argparse
import datetime
import importlib.util
import json
import math
import os
from pathlib import Path, PureWindowsPath
import re
import stat
import subprocess

PROJECT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location("milestone_proof", PROJECT / "tools/record-native-milestone.py")
proof = importlib.util.module_from_spec(spec)
spec.loader.exec_module(proof)


MAX_CAPTURE_COUNT = 120
CONTROL_PROBES = ("walk", "run", "square", "approach-square", "repeat-square", "repeat-triangle", "repeat-triangle-pair", "repeat-triangle-pair-continue")


def now():
    return datetime.datetime.now(datetime.timezone.utc).isoformat()


def require_frozen_runner(snapshot):
    frozen = proof.source_path(Path(snapshot).resolve(), "tools/run-startup-qa.py")
    proof.require(proof.digest(frozen) == proof.digest(Path(__file__)),
                  "QA launcher differs from the frozen snapshot; freeze the current launcher before running")


def launch_project(snapshot):
    if PROJECT != snapshot:
        return PROJECT
    proof.require(proof.under(snapshot, proof.SCRATCH_ROOT), "frozen launcher must be below the active work root")
    receipt, _ = proof.Inputs().report(snapshot / "analysis/source-snapshot.json")
    source = Path(receipt.get("source_project", ""))
    proof.require(source.is_absolute() and source.resolve() != snapshot,
                  "frozen launcher has no original source project")
    return source.resolve()


def prepare(snapshot_arg, scratch_arg, iso_arg, ffmpeg_arg, max_ticks=1100, capture_frame=370,
            capture_count=1, control_probe=None, title_load=False, build_scratch=None, r003_controlled=False,
            game_over_retry=False, pad_tape=None, level_confirm_tick=None, after_victory_frames=None,
            *, trace_native_input=False, r102_walk=False, r102_punch=False):
    """Read-only preflight. No launch or output creation occurs on rejection."""
    snapshot, scratch = Path(snapshot_arg).resolve(), Path(scratch_arg).resolve()
    build_scratch = scratch if build_scratch is None else Path(build_scratch).resolve()
    proof.require(proof.under(snapshot, proof.SCRATCH_ROOT) and proof.under(scratch, proof.SCRATCH_ROOT),
                  "snapshot and scratch must be below the active work root")
    proof.require(type(max_ticks) is int and 1 <= capture_frame <= max_ticks <= 100000,
                  "require 1 <= capture-frame <= max-ticks <= 100000")
    proof.require(type(capture_count) is int and 1 <= capture_count <= MAX_CAPTURE_COUNT
                  and capture_frame + capture_count - 1 <= max_ticks,
                  f"require 1 <= capture-count <= {MAX_CAPTURE_COUNT} and range within max-ticks")
    proof.require(control_probe is None or control_probe in CONTROL_PROBES, "unknown control probe")
    proof.require(not (title_load and control_probe), "gameplay input requires NewGame")
    proof.require(not (r003_controlled and (title_load or control_probe)), "controlled R003 requires its own title run")
    proof.require(not (game_over_retry and title_load), "Game Over retry requires New Game")
    proof.require(pad_tape is None or not (title_load or r003_controlled or game_over_retry or control_probe),
                  "pad tape requires standalone New Game")
    proof.require(level_confirm_tick is None or (pad_tape is not None and type(level_confirm_tick) is int
                  and 1 <= level_confirm_tick < max_ticks), "level confirmation needs a pad tape and a later tick cap")
    proof.require(after_victory_frames is None or (pad_tape is not None and type(after_victory_frames) is int
                  and 1 <= after_victory_frames < max_ticks), "post-victory capture needs a pad tape and a later tick cap")
    proof.require(not r102_walk or not (title_load or r003_controlled or game_over_retry or control_probe or pad_tape),
                  "R102 walk uses its own controlled R105 exit route")
    proof.require(not r102_punch or not (r102_walk or r003_controlled or game_over_retry or control_probe or pad_tape),
                  "R102 punch uses its own Title Load route")
    proof.require(not r102_punch or capture_count == 32, "R102 punch requires 32 captured frames")
    title_load = title_load or r102_punch
    if pad_tape is not None:
        pad_tape = Path(pad_tape).resolve()
        proof.require(pad_tape.is_file(), "pad tape must be an existing file")
    project = launch_project(snapshot)
    iso = Path(iso_arg or project / "God Hand (USA)(Uncensor Patch v1.0).iso").resolve()
    ffmpeg = Path(ffmpeg_arg or project / ".tools/ffmpeg-9.0.2-essentials_build/bin/ffmpeg.exe").resolve()
    _, executable, exe_sha, receipt_fact, report_fact = proof.startup_build_inputs(snapshot, build_scratch, project)
    proof.require(iso.is_file() and ffmpeg.is_file(), "ISO and ffmpeg must be existing files")
    profile = scratch / ("profile-load" if title_load else "profile-absent")
    capture = scratch / "first-scene-candidate.rgba"
    outputs = [scratch / name for name in ("startup-run.lock", "startup-newgame.json", "startup-newgame.stderr.log", "startup-process.json")]
    if game_over_retry:
        outputs.extend(capture.with_suffix(suffix) for suffix in (".game-over.rgba", ".retry.rgba"))
    if pad_tape:
        outputs.extend(Path(str(capture) + suffix) for suffix in (".battle-won.rgba", ".battle-won.rgba.world.rgba"))
    if after_victory_frames:
        outputs.extend(Path(str(capture) + suffix) for suffix in (".post-victory.rgba", ".post-victory.rgba.world.rgba"))
    if title_load:
        proof.require(profile.is_dir() and profile.resolve() == profile, "QA Load requires the local scratch profile-load directory")
    else:
        proof.require(not profile.exists(), "QA profile must be absent; refusing to touch existing profile")
    proof.require(not capture.exists() and not Path(str(capture) + ".world.rgba").exists() and not any(p.exists() for p in outputs), "QA outputs already exist; use a fresh scratch cohort")
    mode = ("--qa-r102-walk" if r102_walk else "--qa-load" if title_load else
            "--qa-r003-controlled" if r003_controlled else "--qa-new-game")
    command = [str(executable), "--iso", str(iso), "--profile", str(profile), "--ffmpeg", str(ffmpeg),
               "--hidden", "--muted", mode, "--qa-capture", str(capture),
               "--qa-capture-frame", str(capture_frame), "--max-ticks", str(max_ticks)]
    if capture_count > 1:
        proof.require(not any(scratch.glob(capture.stem + ".scene-*.rgba")),
                      "QA range outputs already exist; use a fresh scratch cohort")
        command.extend(("--qa-capture-count", str(capture_count)))
    if control_probe:
        command.extend(("--qa-control", control_probe))
    if game_over_retry:
        command.append("--qa-game-over-retry")
    if r102_punch:
        command.append("--qa-r102-punch")
    if trace_native_input or r102_punch:
        command.append("--trace-native-input")
    if pad_tape:
        command.extend(("--qa-pad-tape", str(pad_tape)))
    if level_confirm_tick is not None:
        command.extend(("--qa-level-confirm-tick", str(level_confirm_tick)))
    if after_victory_frames is not None:
        command.extend(("--qa-after-victory-frames", str(after_victory_frames)))
    return {"command": command, "scratch": scratch, "build_scratch": build_scratch, "executable": executable,
            "executable_sha256": exe_sha, "source_snapshot": receipt_fact, "windows_build": report_fact,
            "control_probe": control_probe, "r003_controlled": r003_controlled, "game_over_retry": game_over_retry,
            "pad_tape": pad_tape, "pad_tape_sha256": proof.digest(pad_tape) if pad_tape else None,
            "after_victory_frames": after_victory_frames, "r102_walk": r102_walk,
            "capture_count": capture_count, "r102_punch": r102_punch}


def game_over_observations(log, capture, exit_code, terminal_room=None):
    marker = "QA_GAME_OVER_STATUS "
    records = log.splitlines()
    lines = [line[len(marker):] for line in records if line.startswith(marker)]
    proof.require(len(lines) == 1, "missing or duplicate Game Over retry status")
    status = json.loads(lines[0])
    fields = ("room", "menu_scene", "menu_epoch", "press_tick", "confirm_edge", "continue_tick",
              "continues_before", "continues_after", "handoff_tick", "first_reloaded_scene",
              "reloaded_scene", "reloaded_epoch", "player_hp")
    proof.require(isinstance(status, dict) and
                  all(type(status.get(key)) is int and status[key] >= 0 for key in fields),
                  "invalid Game Over retry status")
    room, menu, epoch, press, edge, count, before, after, handoff, first, reloaded, new_epoch, hp = (
        status[key] for key in fields)
    # The native probe records its observed menu room and only captures a
    # same-room reload. Validate those observations rather than a route list.
    proof.require(room <= 0xffff and (bool(epoch) if menu else room == 0) and edge in (0, 1) and
                  (not press or menu) and (not edge or press) and
                  (not count or (edge and count > press and after == ((before + 1) & 0xffffffff))) and
                  (not handoff or (count and handoff >= count)) and
                  (not first or (handoff and first > menu)) and
                  (not reloaded or (first and reloaded >= first and new_epoch > epoch and hp > 0)) and
                  bool(reloaded) == (exit_code == 0),
                  "Game Over retry lacks an ordered native input, continue, and new presentation")
    if terminal_room is not None and menu:
        proof.require(isinstance(terminal_room, str) and re.fullmatch(r"[0-9a-fA-F]{4}", terminal_room) is not None
                      and int(terminal_room, 16) == room,
                      "Game Over terminal room does not match observed menu/reload room")
    capture_rows = [line for line in records if line.startswith("QA_GAME_OVER_CAPTURE")]
    observed = []
    for line in capture_rows:
        match = re.fullmatch(r"QA_GAME_OVER_CAPTURE (menu|retry) scene=([0-9]+) room=([0-9a-fA-F]{4})", line)
        proof.require(match is not None, "invalid Game Over capture observation")
        observed.append((match[1], int(match[2]), int(match[3], 16)))
    expected = [(name, serial, room) for name, serial in (("menu", menu), ("retry", reloaded)) if serial]
    proof.require(observed == expected, "Game Over menu/retry capture room or order mismatch")
    for name, suffix, serial in (("menu", ".game-over.rgba", menu), ("retry", ".retry.rgba", reloaded)):
        path = capture.with_suffix(suffix)
        tag = f"QA_GAME_OVER_CAPTURE {name} scene={serial} room={room:04X}"
        proof.require(path.is_file() == bool(serial) and
                      (not serial or (path.stat().st_size == 512 * 448 * 4 and records.count(tag) == 1)),
                      f"Game Over {name} capture does not match a presented frame")
    return status


def pad_tape_observations(log, capture, qa, after_victory_frames=None):
    marker = "QA_R100_PAD_TAPE "
    records = [line[len(marker):] for line in log.splitlines() if line.startswith(marker)]
    proof.require(len(records) == 1, "missing or duplicate R100 pad tape status")
    status = json.loads(records[0])
    fields = ("sampled_moves", "victory_scene", "stamp19_scene", "stamp20_scene", "stamp19_handle",
              "stamp20_handle", "death_mask", "scenario_flags", "player_hp")
    proof.require(isinstance(status, dict) and all(type(status.get(key)) is int and status[key] >= 0 for key in fields),
                  "invalid R100 pad tape status")
    moves, scene, first, second, first_handle, second_handle, mask, flags, hp = (status[key] for key in fields)
    if not after_victory_frames or qa["exit_code"] == 0:
        proof.require(bool(scene) == (qa["exit_code"] == 0), "R100 pad tape victory and exit disagree")
    if scene:
        proof.require(0 < first <= scene <= qa["scene_frames_presented"] and 0 < second <= scene and
                      moves and first_handle and second_handle and first_handle != second_handle and
                      mask == 3 and flags & 0x01000000 and 0 < hp < 0x8000,
                      "R100 victory lacks original deaths, Scenario flag or visible scene")
        for suffix in (".battle-won.rgba", ".battle-won.rgba.world.rgba"):
            path = Path(str(capture) + suffix)
            proof.require(path.is_file() and path.stat().st_size == 512*448*4, "missing complete R100 victory capture")
        if not after_victory_frames:
            proof.require(qa.get("room") == "0100" and qa.get("game_state") == 4, "R100 victory left the initial room")
    if after_victory_frames:
        marker = "QA_R100_POST_VICTORY "
        records = [line[len(marker):] for line in log.splitlines() if line.startswith(marker)]
        proof.require(len(records) == 1, "missing or duplicate R100 post-victory status")
        tail = json.loads(records[0])
        fields = ("frames", "scene", "player_hp", "scenario_flags")
        proof.require(isinstance(tail, dict) and all(type(tail.get(key)) is int and tail[key] >= 0 for key in fields),
                      "invalid R100 post-victory status")
        proof.require(bool(tail["scene"]) == (qa["exit_code"] == 0), "R100 post-victory capture and exit disagree")
        if tail["scene"]:
            proof.require(qa.get("room") == "0100" and qa.get("game_state") == 4 and
                          scene < tail["scene"] == qa.get("scene_frame_serial") and
                          tail["frames"] == after_victory_frames and 0 < tail["player_hp"] < 0x8000,
                          "R100 post-victory capture lacks the requested presented frames or living player")
            for suffix in (".post-victory.rgba", ".post-victory.rgba.world.rgba"):
                path = Path(str(capture) + suffix)
                proof.require(path.is_file() and path.stat().st_size == 512*448*4,
                              "missing complete R100 post-victory capture")
        status["post_victory"] = tail
    return status


def r102_log_status(log, marker, fields):
    lines = re.findall(rf"^{marker} (.+)$", log, re.M)
    proof.require(len(lines) == 1, "missing or repeated " + marker)
    data = json.loads(lines[0])
    proof.require(isinstance(data, dict) and all(type(data.get(key)) is int and data[key] >= 0 for key in fields),
                  "invalid " + marker)
    return data


def r102_walk_observations(log, capture, count, qa, output_hashes):
    """Validate the existing saved-open R105 fixture through a presented R102 walk."""
    proof.require(qa.get("exit_code") == 0 and qa.get("room") == "0102" and qa.get("game_state") == 4
                  and qa.get("frontier") == "00000000" and qa.get("effect_post_error") == 0,
                  "controlled walk did not finish in active R102")
    rooms = proof.controlled_room_ranges(log, qa)
    r002 = rooms.get("controlled_r002_ev04")
    proof.require(r002 is not None, "missing the presented R002 EV04 range")
    cuts = [tuple(map(int, row)) for row in
            re.findall(r"^QA_R002_PRESENTED event=4 cut=(\d+) scene=(\d+) tick=(\d+)$", log, re.M)]
    proof.require([row[0] for row in cuts] == list(range(24)) and cuts[0][1] == r002["first_cut_scene"] and
                  all(r002["first_scene"] <= scene <= r002["last_scene"] and 0 < tick <= qa["ticks"]
                      for _, scene, tick in cuts) and
                  all(a[1] < b[1] and a[2] < b[2] for a, b in zip(cuts, cuts[1:])),
                  "missing or unordered EV04 cut presentations")

    continue_steps = []
    for marker in (r"QA_SAVE_MAP_PAD room=0002 buttons=0002", r"QA_SAVE_MAP room=0002 phase=5 choice=1",
                   r"QA_SAVE_MAP_PAD room=0002 buttons=1000", r"QA_SAVE_MAP room=0002 phase=21 choice=1"):
        rows = re.findall(rf"^{marker} tick=(\d+) scene=(\d+)$", log, re.M)
        proof.require(len(rows) == 1, "missing or repeated original R002 Continue step")
        continue_steps.append(tuple(map(int, rows[0])))
    proof.require(all(cuts[-1][2] < tick <= qa["ticks"] and cuts[-1][1] <= scene <= r002["last_scene"]
                      for tick, scene in continue_steps) and
                  all(a[0] < b[0] and a[1] <= b[1] for a, b in zip(continue_steps, continue_steps[1:])),
                  "unordered original R002 Continue steps")

    r102 = r102_log_status(log, "QA_R102_STATUS", ("first_scene", "last_scene", "frames"))
    first, last = r102["first_scene"], r102["last_scene"]
    proof.require(r002["last_scene"] < first <= last <= qa["scene_frames_presented"] and
                  last == qa.get("scene_frame_serial") and r102["frames"] == last - first + 1,
                  "invalid R102 presentation range")
    walk = r102_log_status(log, "QA_R102_WALK", ("first_scene", "last_scene", "first_room_frame", "last_room_frame",
                                                "inputs", "moving_frames", "hp_before", "hp_after"))
    distance = walk.get("distance_squared")
    coords = [walk.get(key) for key in ("start_xz", "end_xz")]
    proof.require(walk.get("complete") is True and walk["inputs"] == 24 and
                  8 <= walk["first_room_frame"] and walk["last_room_frame"] == r102["frames"] and
                  walk["last_room_frame"] >= walk["first_room_frame"] + 28 and
                  walk["first_scene"] == first + walk["first_room_frame"] - 1 and walk["last_scene"] == last and
                  3 <= walk["moving_frames"] <= walk["last_room_frame"] - walk["first_room_frame"] and
                  0 < walk["hp_before"] == walk["hp_after"] < 0x8000 and
                  type(distance) in (int, float) and math.isfinite(distance) and distance >= 0.0625 and
                  all(isinstance(pair, list) and len(pair) == 2 and
                      all(type(x) in (int, float) and math.isfinite(x) for x in pair) for pair in coords) and
                  math.isclose(sum((b-a)**2 for a, b in zip(*coords)), distance, rel_tol=1e-5, abs_tol=1e-5),
                  "R102 walk lacks the complete input, movement and HP observations")

    serials = r102_capture_series(log, capture, first, last, count, output_hashes)
    return {**rooms, "ev04_presented_cuts": len(cuts), "r002_continue_tick": continue_steps[2][0],
            "controlled_r102": r102, "r102_walk": walk, "r102_capture_serials": serials}


def r102_capture_series(log, capture, first, last, count, output_hashes):
    serials = list(map(int, re.findall(r"^QA_CAPTURE_PRESENTED (\d+)$", log, re.M)))
    proof.require(serials == list(range(first, first + count)) and first + count - 1 <= last,
                  "R102 captures are missing or out of presentation order")
    for index, serial in enumerate(serials):
        raster = capture if index == 0 else capture.with_name(f"{capture.stem}.scene-{serial}.rgba")
        for path in (raster, Path(str(raster) + ".world.rgba")):
            proof.require(path.name in output_hashes and path.is_file() and path.stat().st_size == 512*448*4
                          and proof.digest(path) == output_hashes[path.name],
                          "missing or mismatched R102 capture: " + path.name)
    return serials


def r102_punch_observations(log, capture, qa, output_hashes):
    """Validate Title Load, the native Square edge, and the rendered hit and tail."""
    proof.require(qa.get("exit_code") == 0 and qa.get("room") == "0102" and qa.get("game_state") == 4 and
                  qa.get("frontier") == "00000000" and qa.get("assets_loaded") is True and
                  qa.get("effect_post_error") == 0 and qa.get("mc_load_mode") == 1 and qa.get("mc_load_phase") == 5,
                  "R102 punch did not finish after the original Title Load")

    room = r102_log_status(log, "QA_R102_STATUS", ("first_scene", "last_scene", "frames"))
    hit = r102_log_status(log, "QA_R102_PUNCH", ("press_tick", "press_room_frame", "hit_tick", "hit_scene", "target",
                                              "stamp", "hp_before", "hp_after", "reaction", "reaction_phase"))
    first, last, frames = (room[key] for key in ("first_scene", "last_scene", "frames"))
    start = first + hit["press_room_frame"]
    proof.require(0 < first <= last == qa.get("scene_frame_serial") and frames == last - first + 1 and
                  hit["press_room_frame"] > 0 and start + 31 == last and
                  0 < hit["press_tick"] < hit["hit_tick"] <= qa["ticks"] and
                  start < hit["hit_scene"] <= last - 10 and hit["target"] > 0 and
                  0 <= hit["hp_after"] < hit["hp_before"] < 0x8000,
                  "R102 punch lacks ordered target damage and presented follow-through")
    loaded = re.findall(r"^QA Title Load tick(\d+) mode-phase5 control\d+/\d+ slots([0-9A-Fa-f]{8}) done1$",
                       log, re.M)
    proof.require(len(loaded) == 1 and 0 < int(loaded[0][0]) < hit["press_tick"] and int(loaded[0][1], 16) != 0,
                  "missing completed original Title Load slot")
    press_and_hit = {}
    for line in log.splitlines():
        if line.startswith("NATIVE_INPUT "):
            state = json.loads(line[len("NATIVE_INPUT "):])
            if isinstance(state, dict) and state.get("tick") in (hit["press_tick"], hit["hit_tick"]):
                tick = state["tick"]
                proof.require(tick not in press_and_hit, "duplicate R102 native input tick")
                press_and_hit[tick] = state
    for tick, serial in ((hit["press_tick"], start), (hit["hit_tick"], hit["hit_scene"])):
        state = press_and_hit.get(tick, {})
        controls = state.get("input")
        proof.require(state.get("room") == 0x102 and state.get("game_state") == 4 and
                      state.get("scene_serial") == serial and isinstance(controls, dict) and
                      controls.get("synthetic") is True and
                      (tick != hit["press_tick"] or
                       (type(controls.get("pressed")) is int and controls["pressed"] & 0x80)),
                      "missing mapped Square edge or native R102 hit state")
    serials = r102_capture_series(log, capture, start, last, 32, output_hashes)
    return {"title_load_tick": int(loaded[0][0]), "r102": room, "r102_punch": hit,
            "r102_capture_serials": serials}


def last_logged_observations(path):
    """Collect complete observations for diagnostics before validating the run."""
    markers = {
        b"NATIVE_INPUT": "last_native_input",
        b"QA_GAME_OVER_STATUS": "game_over_status",
    }
    observations = {}
    with path.open("rb") as stream:
        for line in stream:
            marker, _, payload = line.partition(b" ")
            if marker not in markers or not line.endswith(b"\n"):
                continue
            try:
                record = json.loads(payload)
            except (ValueError, UnicodeError):
                continue
            if not isinstance(record, dict):
                continue
            if marker == b"NATIVE_INPUT" and (type(record.get("tick")) is not int or record["tick"] < 0):
                continue
            observations[markers[marker]] = record
    return observations


def run(prepared, *, expected_tick_limit=None, wall_timeout=None):
    proof.require(wall_timeout is None or (type(wall_timeout) is int and wall_timeout > 0),
                  "wall-timeout must be a positive number of seconds")
    scratch = prepared["scratch"]
    scratch.mkdir(parents=True, exist_ok=True)
    # Exclusive reservation prevents two agents from replacing one QA receipt.
    with (scratch / "startup-run.lock").open("x", encoding="utf-8") as lock:
        lock.write(json.dumps({"created_utc": now(), "command": prepared["command"]}) + "\n")
    receipt = {"created_utc": now(), "command": prepared["command"],
               "executable_sha256_before": prepared["executable_sha256"],
               "source_snapshot": prepared["source_snapshot"], "windows_build": prepared["windows_build"],
               "runner_sha256": proof.digest(Path(__file__)), "scope": "actual QA execution; unfinished source port"}
    if prepared["build_scratch"] != scratch:
        receipt["build_scratch"] = str(prepared["build_scratch"])
    pad_tape = prepared.get("pad_tape")
    if pad_tape:
        proof.require(proof.digest(pad_tape) == prepared["pad_tape_sha256"], "pad tape changed before launch")
        receipt["pad_tape_sha256_before"] = prepared["pad_tape_sha256"]
    stdout_path = scratch / "startup-newgame.json"
    stderr_path = scratch / "startup-newgame.stderr.log"
    environment = {**os.environ, "GODHAND_TEST_VOLUME_PERCENT": "10"}
    receipt["test_volume_percent"] = 10
    wait_options = {"env": environment}
    if wall_timeout is not None:
        wait_options["timeout"] = wall_timeout
        receipt["wall_timeout_seconds"] = wall_timeout
    with stdout_path.open("xb") as out, stderr_path.open("xb") as err:
        try:
            child = subprocess.run(prepared["command"], stdout=out, stderr=err, **wait_options)
            receipt["exit_code"] = child.returncode
            if wall_timeout is not None:
                receipt["wait_outcome"] = "exited"
        except subprocess.TimeoutExpired:
            # subprocess.run terminates and waits for this child on timeout.
            # The child's normal exit status and terminal state are unknown.
            receipt["wait_outcome"] = "timed_out"
        except OSError as error:
            receipt["launch_error"] = str(error)
            if wall_timeout is not None:
                receipt["wait_outcome"] = "launch_error"
    # Fingerprint even if the child reports a renderer failure below.
    capture = Path(prepared["command"][prepared["command"].index("--qa-capture") + 1])
    captures = [capture, Path(str(capture) + ".world.rgba")]
    game_over_retry = prepared.get("game_over_retry", False)
    if game_over_retry:
        captures.extend(capture.with_suffix(suffix) for suffix in (".game-over.rgba", ".retry.rgba"))
    if pad_tape:
        receipt["pad_tape_sha256_after"] = proof.digest(pad_tape)
        captures.extend(Path(str(capture) + suffix) for suffix in (".battle-won.rgba", ".battle-won.rgba.world.rgba"))
    after_victory_frames = prepared.get("after_victory_frames")
    if after_victory_frames:
        captures.extend(Path(str(capture) + suffix) for suffix in (".post-victory.rgba", ".post-victory.rgba.world.rgba"))
    captures.extend(sorted(scratch.glob(capture.stem + ".scene-*.rgba")))
    outputs = [stdout_path, stderr_path]
    outputs.extend(path for path in captures if path.is_file() and path.resolve().parent == scratch)
    receipt["outputs_sha256"] = {path.name: proof.digest(path) for path in outputs}
    if wall_timeout is not None or "--trace-native-input" in prepared["command"]:
        receipt["observations_unvalidated"] = last_logged_observations(stderr_path)
    receipt["finished_utc"] = now()
    receipt["executable_sha256_after"] = proof.digest(prepared["executable"])
    with (scratch / "startup-process.json").open("x", encoding="utf-8") as stream:
        json.dump(receipt, stream, indent=2)
        stream.write("\n")
    proof.require("launch_error" not in receipt, "QA launch failed; inspect process receipt")
    proof.require(receipt.get("wait_outcome") != "timed_out", "QA wall-timeout expired; inspect process receipt")
    proof.require(receipt["executable_sha256_before"] == receipt["executable_sha256_after"], "QA executable changed during execution")
    if pad_tape:
        proof.require(receipt["pad_tape_sha256_before"] == receipt["pad_tape_sha256_after"],
                      "pad tape changed during execution")
    return validate_run(prepared, receipt, capture, expected_tick_limit=expected_tick_limit)


def validate_run(prepared, receipt, capture, *, expected_tick_limit=None):
    scratch = prepared["scratch"]
    game_over_retry = prepared.get("game_over_retry", False)
    pad_tape = prepared.get("pad_tape")
    after_victory_frames = prepared.get("after_victory_frames")
    qa = json.loads((scratch / "startup-newgame.json").read_text(encoding="utf-8-sig"))
    proof.require(isinstance(qa, dict), "invalid QA terminal JSON")
    proof.require(qa.get("hidden") is True and qa.get("muted") is True and qa.get("synthetic_input") is True
                  and qa.get("prefix_mode") is False, "QA did not confirm expected execution flags")
    control = prepared.get("control_probe")
    r003_controlled = prepared.get("r003_controlled", False)
    continue_after_pair = control == "repeat-triangle-pair-continue"
    pair = continue_after_pair or control == "repeat-triangle-pair"
    repeated_attack = pair or control in ("repeat-square", "repeat-triangle")
    allow_bounded = repeated_attack or r003_controlled or game_over_retry or pad_tape or expected_tick_limit is not None
    valid_exit_codes = (0, 3, 4) if allow_bounded else (0, 4)
    proof.require(qa.get("exit_code") == receipt["exit_code"] and receipt["exit_code"] in valid_exit_codes,
                  "unexpected child exit; inspect QA output")
    for field in ("renderer_error", "world_gpu_error", "window_error"):
        proof.require(qa.get(field) == 0, "QA reported " + field)
    summary = {"exit_code": receipt["exit_code"], "frontier": qa.get("frontier"), "ticks": qa.get("ticks"),
               "world_packets_submitted": qa.get("world_packets_submitted"), "receipt": str(scratch / "startup-process.json")}
    if expected_tick_limit is not None:
        command = prepared["command"]
        proof.require_clean_startup_tick_limit(
            qa, receipt["exit_code"], command[command.index("--max-ticks") + 1], expected_tick_limit)
        summary["classification"] = "tick-limit"
    if prepared.get("r102_punch"):
        log = (scratch / "startup-newgame.stderr.log").read_text(encoding="utf-8-sig")
        summary.update(r102_punch_observations(log, capture, qa, receipt["outputs_sha256"]))
    if prepared.get("r102_walk"):
        log = (scratch / "startup-newgame.stderr.log").read_text(encoding="utf-8-sig")
        summary.update(r102_walk_observations(log, capture, prepared["capture_count"], qa,
                                             receipt["outputs_sha256"]))
    if r003_controlled:
        proof.require(qa.get("effect_post_error") == 0, "controlled R003 reported effect_post_error")
        log = (scratch / "startup-newgame.stderr.log").read_text(encoding="utf-8-sig")
        summary.update(proof.controlled_room_observations(log, qa))
    if game_over_retry:
        log = (scratch / "startup-newgame.stderr.log").read_text(encoding="utf-8-sig")
        summary["game_over_retry"] = game_over_observations(log, capture, receipt["exit_code"], qa.get("room", ""))
    if pad_tape:
        log = (scratch / "startup-newgame.stderr.log").read_text(encoding="utf-8-sig")
        summary["pad_tape"] = pad_tape_observations(log, capture, qa, after_victory_frames)
    if repeated_attack:
        marker = "QA_REPEAT_STATUS "
        with (scratch / "startup-newgame.stderr.log").open(encoding="utf-8", errors="replace") as stream:
            status_lines = [line[len(marker):] for line in stream if line.startswith(marker)]
        proof.require(len(status_lines) == 1, "missing or duplicate repeated attack status")
        status = json.loads(status_lines[0])
        proof.require(isinstance(status, dict), "invalid repeated attack status")
        defeat_scene = status.get("defeat_scene")
        proof.require(type(defeat_scene) is int and defeat_scene >= 0
                      and (game_over_retry or continue_after_pair or bool(defeat_scene) == (receipt["exit_code"] == 0)),
                      "repeated attack exit and presented defeat disagree")
        if pair and defeat_scene:
            first, second = (status.get(key) for key in ("stamp19_scene", "stamp20_scene"))
            first_handle, second_handle = (status.get(key) for key in ("stamp19_handle", "stamp20_handle"))
            proof.require(type(first) is int and type(second) is int and 0 < first < second < defeat_scene
                          and type(first_handle) is int and type(second_handle) is int
                          and first_handle > 0 and second_handle > 0 and first_handle != second_handle
                          and status.get("room_dead_mask") == 3,
                          "pair success lacks two ordered presented defeats")
        if continue_after_pair:
            with (scratch / "startup-newgame.stderr.log").open(encoding="utf-8", errors="replace") as stream:
                marker = "QA_R100_EXIT_STATUS "
                exit_lines = [line[len(marker):] for line in stream if line.startswith(marker)]
            proof.require(len(exit_lines) == 1, "missing or duplicate R100 exit status")
            exit_status = json.loads(exit_lines[0])
            fields = ("door_tick", "continue_scene", "state5_tick", "room3_scene",
                      "door_presses", "continue_presses", "route_index", "battle_gate_waiting")
            proof.require(isinstance(exit_status, dict) and
                          all(type(exit_status.get(k)) is int and exit_status[k] >= 0 for k in fields),
                          "invalid R100 exit status")
            door, menu, state5, room3 = (exit_status[k] for k in fields[:4])
            proof.require((not door or (defeat_scene and exit_status["door_presses"])) and
                          (not menu or (door and menu > defeat_scene)) and
                          (not state5 or (door and menu and state5 > door and exit_status["continue_presses"])) and
                          (not room3 or (state5 and room3 > menu)) and
                          (game_over_retry or bool(room3) == (receipt["exit_code"] == 0)),
                          "R100 continuation lacks ordered A38, presented Continue, state5 and R003 proof")
            status["r100_exit"] = exit_status
        summary[control.replace("-", "_")] = status
    return summary


def verify_archive(scratch, receipt_sha256):
    """Verify a successful Retry or pad replay using only contained evidence."""
    def is_sha256(value):
        return isinstance(value, str) and re.fullmatch(r"[0-9a-fA-F]{64}", value) is not None

    def contained_file(name):
        path = scratch / name
        info = path.lstat()
        proof.require(stat.S_ISREG(info.st_mode) and
                      not (getattr(info, "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT),
                      "archive evidence must be a contained regular file: " + name)
        return path

    proof.require(is_sha256(receipt_sha256), "invalid pinned process receipt SHA256")
    scratch = Path(scratch).resolve()
    proof.require(proof.under(scratch, proof.SCRATCH_ROOT), "scratch must be below the active work root")
    receipt_path = contained_file("startup-process.json")
    proof.require(proof.digest(receipt_path) == receipt_sha256.lower(), "process receipt SHA256 mismatch")
    receipt = json.loads(receipt_path.read_text(encoding="utf-8-sig"))
    proof.require(isinstance(receipt, dict) and "launch_error" not in receipt and
                  receipt.get("wait_outcome", "exited") == "exited" and
                  type(receipt.get("exit_code")) is int and receipt["exit_code"] == 0,
                  "archive requires a successful completed QA process")
    executable_sha256 = receipt.get("executable_sha256_before")
    proof.require(is_sha256(executable_sha256) and executable_sha256 == receipt.get("executable_sha256_after"),
                  "invalid or changed archived executable fingerprint")
    command = receipt.get("command")
    proof.require(isinstance(command, list) and command and all(isinstance(arg, str) for arg in command),
                  "invalid archived command")
    retry_count = command.count("--qa-game-over-retry")
    pad_count = command.count("--qa-pad-tape")
    proof.require(retry_count + pad_count == 1, "archive requires exactly one supported Retry or pad-tape mode")
    retry, pad = bool(retry_count), bool(pad_count)

    def option(flag):
        proof.require(command.count(flag) == 1 and command.index(flag) + 1 < len(command),
                      "invalid archived option " + flag)
        value = command[command.index(flag) + 1]
        proof.require(bool(value) and not value.startswith("--"), "missing archived argument for " + flag)
        return value

    # Archived executable, ISO, profile, tape and build paths are metadata only.
    capture = scratch / "first-scene-candidate.rgba"
    proof.require(PureWindowsPath(option("--qa-capture")).name == capture.name,
                  "unexpected archived capture name")
    required = {"startup-newgame.json", "startup-newgame.stderr.log"}
    control = option("--qa-control") if "--qa-control" in command else None
    proof.require(control is None or (retry and control in CONTROL_PROBES), "invalid archived control probe")
    after_victory = None
    if retry:
        required.update(capture.with_suffix(suffix).name for suffix in (".game-over.rgba", ".retry.rgba"))
    if pad:
        option("--qa-pad-tape")
        pad_sha256 = receipt.get("pad_tape_sha256_before")
        proof.require(is_sha256(pad_sha256) and pad_sha256 == receipt.get("pad_tape_sha256_after"),
                      "invalid or changed archived pad tape fingerprint")
        required.update(capture.name + suffix for suffix in (".battle-won.rgba", ".battle-won.rgba.world.rgba"))
        if "--qa-after-victory-frames" in command:
            count = option("--qa-after-victory-frames")
            proof.require(re.fullmatch(r"[1-9][0-9]{0,5}", count) is not None,
                          "invalid archived post-victory frame count")
            after_victory = int(count)
            required.update(capture.name + suffix for suffix in (".post-victory.rgba", ".post-victory.rgba.world.rgba"))

    outputs = receipt.get("outputs_sha256")
    proof.require(isinstance(outputs, dict) and required <= outputs.keys(), "archive is missing required output fingerprints")
    optional = {capture.name, capture.name + ".world.rgba"}
    for name, digest in outputs.items():
        proof.require((name in required or name in optional or
                      re.fullmatch(r"first-scene-candidate\.scene-[0-9]+\.rgba(?:\.world\.rgba)?", name)) and is_sha256(digest),
                      "invalid archived output name or fingerprint")
        proof.require(proof.digest(contained_file(name)) == digest.lower(), "archived output SHA256 mismatch: " + name)

    summary = validate_run({"scratch": scratch, "command": command, "game_over_retry": retry,
                            "r003_controlled": "--qa-r003-controlled" in command,
                            "control_probe": control, "pad_tape": pad, "after_victory_frames": after_victory},
                           receipt, capture)
    proof.require(type(summary["ticks"]) is int and summary["ticks"] > 0 and
                  summary["frontier"] == "00000000", "invalid successful archive terminal observation")
    return dict(summary, archive_verified=True, receipt_sha256=receipt_sha256.lower())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--snapshot", type=Path)
    parser.add_argument("--verify-archive", metavar="SHA256",
                        help="verify a pinned successful Retry or pad-tape receipt under scratch without launching")
    parser.add_argument("--scratch", type=Path, required=True)
    parser.add_argument("--build-scratch", type=Path, help="reuse the exact build in this workspace cohort")
    parser.add_argument("--iso", type=Path)
    parser.add_argument("--ffmpeg", type=Path)
    parser.add_argument("--max-ticks", type=int, help="maximum ticks (default 1100, or 7120 for R102 walk)")
    parser.add_argument("--expect-tick-limit", action="store_true",
                        help="require a clean bounded exit at max-ticks with presented scene frames")
    parser.add_argument("--capture-frame", type=int, default=370)
    parser.add_argument("--capture-count", type=int,
                        help=f"capture up to {MAX_CAPTURE_COUNT} ready scene frames (default 1, or 16 for R102 walk)")
    parser.add_argument("--control-probe", choices=CONTROL_PROBES,
                        help="send original pad input after EV01 and two neutral player updates")
    parser.add_argument("--title-load", action="store_true", help="select Load Game using the scratch profile-load directory")
    parser.add_argument("--r003-controlled", action="store_true", help="isolate R003 using the original A38 destination at title handoff")
    parser.add_argument("--r102-punch", action="store_true",
                        help="load a private R102 card via the title and verify a 32-frame Square hit capture")
    parser.add_argument("--r102-walk", action="store_true",
                        help="verify the saved-open R105 fixture through EV04, Continue and a presented R102 walk")
    parser.add_argument("--game-over-retry", action="store_true", help="confirm the presented Game Over panel and capture the reloaded room")
    parser.add_argument("--trace-native-input", action="store_true", help="record native input and simulation observations per tick")
    parser.add_argument("--wall-timeout", type=int, metavar="SECONDS",
                        help="terminate the QA child after this positive wall-clock limit and retain its partial evidence")
    parser.add_argument("--pad-tape", type=Path, help="replay recorded R100 gamepad samples by completed player Move")
    parser.add_argument("--level-confirm-tick", type=int,
                        help="delay the original New Game difficulty confirmation to this replay tick")
    parser.add_argument("--after-victory-frames", type=int,
                        help="keep replaying R100 for this many presented frames after both opening enemies die")
    args = parser.parse_args()
    try:
        if args.verify_archive is not None:
            print(json.dumps(verify_archive(args.scratch, args.verify_archive)), flush=True)
            return
        if args.snapshot is None:
            parser.error("--snapshot is required when launching a replay")
        if (args.r102_walk or args.r102_punch) and args.expect_tick_limit:
            parser.error("the R102 probe finishes on completion, before the tick limit")
        max_ticks = args.max_ticks if args.max_ticks is not None else (7120 if args.r102_walk else 1400 if args.r102_punch else 1100)
        capture_count = args.capture_count if args.capture_count is not None else (16 if args.r102_walk else 32 if args.r102_punch else 1)
        prepared = prepare(args.snapshot, args.scratch, args.iso, args.ffmpeg, max_ticks, args.capture_frame,
                           capture_count, args.control_probe, args.title_load, args.build_scratch, args.r003_controlled,
                           args.game_over_retry, args.pad_tape, args.level_confirm_tick, args.after_victory_frames,
                           trace_native_input=args.trace_native_input, r102_walk=args.r102_walk, r102_punch=args.r102_punch)
        require_frozen_runner(args.snapshot)
        expected = max_ticks if args.expect_tick_limit else None
        print(json.dumps(run(prepared, expected_tick_limit=expected, wall_timeout=args.wall_timeout)), flush=True)
    except (proof.ProofError, OSError, ValueError) as error:
        parser.exit(1, str(error) + "\n")


if __name__ == "__main__":
    main()
