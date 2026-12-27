"""Replay a verified CPU controller case on Direct3D and compare the device trace."""
import argparse
import importlib.util
import json
import hashlib
import math
import os
import re
from pathlib import Path
import shutil
import subprocess
import sys

SPEC = importlib.util.spec_from_file_location(
    "cpu_case", Path(__file__).with_name("replay-startup-cpu-case.py"))
cpu = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(cpu)
DRAW_SPEC = importlib.util.spec_from_file_location('device_draw_skip', Path(__file__).with_name('qa_draw_skip.py'))
draw_skip = importlib.util.module_from_spec(DRAW_SPEC)
DRAW_SPEC.loader.exec_module(draw_skip)
CAPTURE_SPEC = importlib.util.spec_from_file_location('device_capture_scenes',Path(__file__).with_name('qa_capture_scenes.py'))
capture_scenes_module = importlib.util.module_from_spec(CAPTURE_SPEC)
CAPTURE_SPEC.loader.exec_module(capture_scenes_module)
ERROR_FIELDS = ("renderer_error", "world_gpu_error", "effect_post_error", "window_error")


def checked(condition, message):
    if not condition:
        raise ValueError(message)


def physical_cpu_argv(argv):
    """Validate CPU-only observation ranges and retain the physical launch arguments."""
    keys = {'--observe-enemies': 'cpu_readonly_enemy_observation',
            '--observe-r102-room': 'cpu_readonly_r102_room_observation'}
    checked(isinstance(argv, list) and all(isinstance(v, str) for v in argv)
            and len(argv) in (7, 10, 13) and argv[5] == '--raw-r200-tape'
            and not any(arg in keys for arg in argv[:7]), 'expected a physical-pad CPU load')
    metadata = {}
    for i in range(7, len(argv), 3):
        option, first, last = argv[i:i + 3]
        checked(option in keys and keys[option] not in metadata and
                all(re.fullmatch(r'[0-9]+', value) for value in (argv[4], first, last)),
                'invalid inherited CPU observation tail')
        checked(1 <= int(argv[4]) < 2**64, 'invalid inherited CPU tick limit')
        bounds = [int(first), int(last)]
        if option == '--observe-enemies':
            metadata[keys[option]] = cpu.enemy_observation.prepare(bounds, int(argv[4]), [])
        else:
            metadata[keys[option]] = cpu.r102_room_observation.prepare(bounds, int(argv[4]), []).request
    return argv[:7], metadata


def read(path):
    return json.loads(path.read_bytes())


def write(path, value):
    with path.open("x", encoding="utf-8") as stream:
        json.dump(value, stream, indent=2)
        stream.write("\n")


save_clock = cpu.save_cards.save_clock
compare_slot_writes = cpu.save_cards.compare_slot_writes


def verify_tick_cap(end, native, state, summary):
    """Cross-check the native drain against the pre-display trace and final counters."""
    counts = ("tick", "cap", "scene", "prepared_scene", "scene_presents", "mc_presents", "exit")
    checked(isinstance(end, dict) and all(type(end.get(k)) is int and end[k] >= 0 for k in counts)
            and type(end.get("drained")) is bool, "invalid tick-cap record")
    checked(isinstance(native, dict) and isinstance(state, dict) and isinstance(summary, dict),
            "tick-cap record requires a native trace, final state and display summary")
    checked(end["tick"] == end["cap"] == state["tick"] == native["tick"] == summary["ticks"]
            and end["exit"] == summary["exit_code"] == 3, "tick-cap boundary differs")
    checked(end["scene"] == state["scene"] == native["scene_serial"] == summary["scene_frame_serial"]
            and end["scene_presents"] == summary["scene_frames_presented"]
            and end["mc_presents"] == summary["mc_frames_presented"], "tick-cap display counters differ")
    before = native["scene_presents"]
    checked(type(before) is int and before >= 0, "invalid pre-display scene counter")
    delta = end["scene_presents"] - before
    checked(delta in (0, 1) and (not delta or end["drained"] and end["prepared_scene"] == end["scene"]),
            "tick-cap pending scene did not match successful presentation")
    return dict(**end, scene_presents_before_display=before, terminal_scene_presented=bool(delta))


def verify_trace(reference, device, tape, first, last, *, summary=None, require_tick_cap=False):
    """Require contiguous CPU/device observations, including the constant scene offset."""
    baseline = cpu.watch.Baseline(reference, first, last, ignore_scene=False, raw_from_index=0)
    observer = cpu.inventory_module.InventoryObserver()
    input_ticks = 0
    offset = None
    last_state = None
    presented = []
    capture_sizes = []
    world_captures = []
    ready_events = []
    native = None
    terminal_native = None
    cap_end = None
    with device.open(encoding="utf-8") as stream:
        for line in stream:
            checked(line.endswith("\n"), "incomplete device trace line")
            if line.startswith("QA_R200_APPLIED "):
                tick, sample = cpu.watch.raw_record(line)
                observer.raw(tick)
                checked(tick <= last and tick <= len(tape) and
                        sample == baseline.raw[tick][0] and tape[tick - 1] == [tick - 1, *sample],
                        f"controller sample differs at tick {tick}")
            elif line.startswith("QA_NATIVE_STATE "):
                row = cpu.watch.state_record(line)
                tick = row["tick"]
                observer.state(row)
                checked(native is not None and native["tick"] == tick, f"missing native input at tick {tick}")
                pad = native["input"]
                mapped = [pad[k] for k in ("held", "pressed", "released", "analog_valid")] + pad["axes"]
                checked(mapped == row["input"], f"typed controller state differs at tick {tick}")
                native = None
                if tick >= first:
                    wanted = baseline.states[tick][0]
                    checked(type(row.get("scene")) is int and type(wanted.get("scene")) is int,
                            f"missing integer scene serial at tick {tick}")
                    delta = row["scene"] - wanted["scene"]
                    if offset is None:
                        offset = delta
                    checked(delta == offset, f"scene offset changed at tick {tick}")
                    difference = cpu.watch.CORE.first_field_difference(wanted, dict(row, scene=wanted["scene"]))
                    checked(not difference, f"gameplay differs at tick {tick}: {difference}")
                last_state = row
            elif line.startswith("NATIVE_INPUT "):
                sample = json.loads(line.split(" ", 1)[1])
                checked(native is None and observer.pending == sample["tick"], "native input out of sequence")
                native = sample
                if sample["tick"] == last:
                    terminal_native = sample
                input_ticks += 1
                checked(type(sample.get("tick")) is int and sample["tick"] == input_ticks,
                        f"native input sequence at tick {input_ticks}")
            elif line.startswith("QA_TICK_CAP_END "):
                checked(cap_end is None and last_state and last_state["tick"] == last,
                        "duplicate or premature tick-cap record")
                cap_end = json.loads(line.split(" ", 1)[1])
                checked(isinstance(cap_end, dict), "invalid tick-cap record")
            elif line.startswith("QA_REAL_TITLE_READY"):
                match = re.fullmatch(r"QA_REAL_TITLE_READY tick=(\d+) real_ready=1 expose=([01]) hold_until=(\d+) next=([0-9A-Fa-f]{4})", line.rstrip())
                checked(match is not None, "malformed real title-ready event")
                tick, exposed, hold, room = match.groups()
                ready_events.append((int(tick), int(exposed), int(hold), int(room, 16)))
            elif line.startswith("QA scene capture:"):
                size = re.fullmatch(r"QA scene capture: frame(\d+), (\d+)x(\d+) rawRGBA", line.rstrip())
                checked(size is not None, "malformed scene capture dimensions")
                dimensions = tuple(map(int, size.groups()))
                checked(len(world_captures) == len(capture_sizes) + 1 and
                        world_captures[-1]["scene_serial"] == dimensions[0], "world capture must precede its dimensions")
                capture_sizes.append(dimensions)
            elif line.startswith("QA_WORLD_CAPTURE "):
                checked(len(world_captures) == len(presented), "previous capture has not been presented")
                world_captures.append(json.loads(line.split(" ", 1)[1]))
            elif line.startswith("QA_CAPTURE_PRESENTED "):
                serial = int(line.split()[1])
                checked(len(capture_sizes) == len(presented) + 1 and
                        capture_sizes[-1][0] == serial, "capture must be read before presentation")
                presented.append(serial)
            observer.line(line)
    inventory = observer.finish()
    checked(input_ticks == inventory["completed_ticks"] == last, "incomplete device trace")
    result = dict(terminal=last_state, raw_samples=last, compared_gameplay_states=last-first+1,
                scene_offset=offset, inventory=inventory, captured_presentations=presented,
                ready_events=ready_events, world_captures=world_captures, capture_sizes=capture_sizes)
    checked(not require_tick_cap or cap_end is not None, "missing tick-cap record from instrumented build")
    if cap_end is not None:
        result["tick_cap"] = verify_tick_cap(cap_end, terminal_native, last_state, summary)
    return result


def verify_device_outputs(trial, result, hold, room, capture_frame=None, capture_count=1, stem="screen", *, capture_scenes=None):
    events = result["ready_events"]
    if hold is None:
        checked(not events, "manual title hold is forbidden in measured timing mode")
    else:
        checked(events and tuple(events[-1]) == (hold, 1, hold, room), "real title readiness was not released on the recorded tick")
        for i, (tick, exposed, target, destination) in enumerate(events):
            checked(target == hold and destination == room and (i == 0 or events[i - 1][0] < tick) and
                    (tick == hold if exposed else tick < hold), "inconsistent real title-ready sequence")
    serials = capture_scenes_module.validate(capture_scenes) if capture_scenes is not None else (list(range(capture_frame, capture_frame + capture_count)) if capture_frame is not None else [])
    checked(result["captured_presentations"] == serials, "device did not present the requested captures")
    checked(result["capture_sizes"] == [(serial, 512, 448) for serial in serials], "capture dimensions or scene differ")
    captures = result["world_captures"]
    checked([row["scene_serial"] for row in captures] == serials and
            all(row["world_bytes"] == 512*448*4 and row["presentation_tracking"] is True for row in captures),
            "world capture records do not match the presentations")
    expected = set()
    for i, serial in enumerate(serials):
        name = f"{stem}.rgba" if i == 0 else f"{stem}.scene-{serial}.rgba"
        expected.update((name, name + ".world.rgba"))
    files = {path.name: path for path in trial.glob("*.rgba")}
    checked(set(files) == expected and all(path.stat().st_size == 512*448*4 for path in files.values()),
            "captured color or world image is missing or incomplete")
    return {name: cpu.digest(files[name]) for name in sorted(files)}


def measured_movie(reference, launch, destination, env):
    """Replay this verified CPU trace's measured decoder reads, never a title hold."""
    data = cpu.movie0.recorded_movie_polls(reference / "stderr.log")
    sha = hashlib.sha256(data).hexdigest()
    if launch.get("movie_poll_schedule_sha256") is not None:
        checked(launch["movie_poll_schedule_sha256"] == sha, "CPU movie schedule differs from measured reads")
        checked(cpu.digest(Path(launch["movie_poll_schedule"])) == sha, "CPU movie schedule file changed")
    path = destination / "movie0-polls.txt"
    path.write_bytes(data)
    env["GODHAND_QA_MOVIE0_POLL_SCHEDULE"] = str(path)
    return dict(movie_poll_schedule=str(path), movie_poll_schedule_sha256=sha,
                movie_poll_source="verified-cpu-read-trace")


def verify_cpu_receipt(path, launch, device_report, snapshot=None):
    receipt = read(path)
    report_path = path.parent / "build-report.json"
    checked(receipt.get("target") == "startup-cpu-qa" and receipt.get("report_fresh") is True
            and receipt.get("returncode") == 0 and cpu.digest(report_path) == receipt["report_sha256"],
            "CPU build receipt or report differs")
    checked(receipt["executable_sha256"] == launch.get("exe_sha256")
            and cpu.digest(Path(receipt["archived_executable"])) == receipt["executable_sha256"],
            "CPU reference executable differs from its receipt")
    def sources(report):
        return {k: v for k, v in report.get("source_sha256", {}).items() if k.startswith("src/")}
    cpu_report = read(report_path)
    if snapshot is None:
        left, right = sources(cpu_report), sources(device_report)
        checked(left and left == right, "CPU/device source manifests differ")
        return dict(cpu_build_receipt_sha256=cpu.digest(path), source_comparison="all-src-hashes-equal")
    snapshot = snapshot.resolve()
    manifest_path = snapshot / "analysis" / "source-snapshot.json"
    manifest = read(manifest_path)["source_sha256"]
    counts = {}
    for label, report in (("cpu", cpu_report), ("device", device_report)):
        inputs = report.get("source_sha256")
        checked(isinstance(inputs, dict) and inputs, f"missing {label} build inputs")
        for name, sha in inputs.items():
            relative = Path(name)
            checked(not relative.is_absolute() and ".." not in relative.parts,
                    f"invalid {label} input path")
            checked(manifest.get(name) == sha and cpu.digest(snapshot / relative) == sha,
                    f"{label} input differs from frozen snapshot: {name}")
        counts[label] = len(inputs)
    return dict(cpu_build_receipt_sha256=cpu.digest(path), source_comparison="each-build-input-matches-snapshot",
                source_snapshot=str(snapshot), source_snapshot_sha256=cpu.digest(manifest_path),
                source_input_counts=counts)


def validate_capture_ticks(ticks):
    if ticks is None:
        return None
    checked(isinstance(ticks, list) and 1 <= len(ticks) <= 120 and
            all(type(t) is int and 0 < t < 2**64 for t in ticks) and
            all(b > a for a, b in zip(ticks, ticks[1:])),
            'capture ticks require1..120 strictly increasing positive uint64 CPU ticks')
    return list(ticks)


def capture_ticks_to_scenes(ticks, states, first, last, skip_interval=None):
    """Resolve only first-publication CPU samples; never round, sort or infer ticks."""
    ticks = validate_capture_ticks(ticks)
    checked(ticks is not None, 'capture ticks are required')
    first_by_scene = {}
    previous = -1
    for tick, (row, _) in sorted(states.items()):
        scene = row.get('scene')
        checked(row.get('tick') == tick and type(scene) is int and 0 <= scene < 2**64,
                f'conflicting CPU tick/scene record at tick {tick}')
        checked(scene >= previous, f'conflicting reversed CPU scene {scene} at tick {tick}')
        previous = scene
        first_by_scene.setdefault(scene, tick)
    scene_range = f"{min(first_by_scene, default=0)}..{max(first_by_scene, default=0)}"
    scenes, mapping = [], []
    for tick in ticks:
        checked(first <= tick <= last,
                f'capture tick {tick} outside verified CPU tick range {first}..{last} (scene range {scene_range})')
        checked(tick in states, f'capture tick {tick} missing from verified CPU states ({first}..{last})')
        row = states[tick][0]
        scene = row['scene']
        checked(scene > 0 and row.get('phase') == 0,
                f'capture tick {tick} has no capturable scene (scene={scene}, phase={row.get("phase")})')
        checked(first_by_scene[scene] == tick,
                f'capture tick {tick} is not first CPU tick {first_by_scene[scene]} for scene {scene}')
        if skip_interval:
            omitted = any(a <= tick < b for a, b in draw_skip.intervals(skip_interval))
            checked(not omitted, f'capture tick {tick} / scene {scene} lies in a draw-skip interval')
            end = draw_skip.intervals(skip_interval)[-1][1]
            checked(tick >= end,
                    f'capture tick {tick} / scene {scene} precedes the resumed capture tick range {end}..{last}')
        checked(not scenes or scene > scenes[-1],
                f'capture tick {tick} conflicts with prior capture scene {scenes[-1] if scenes else None}')
        scenes.append(scene)
        mapping.append(dict(tick=tick, scene=scene))
    return scenes, mapping


def world_capture_candidate(row):
    """Map and results screens can publish a scene without a pre-UI world frame."""
    return row.get('state') == 4 and row.get('room') not in (0x20, 0x21)


def stable_state4_windows(states, first, last, minimum, skip=None):
    """Independent alternatives only. The device still has to supply the world layer."""
    windows, first_by_scene = [], {}
    window = start = previous = previous_room = None
    for tick, (row, _) in sorted(states.items()):
        scene = row['scene']
        first_by_scene.setdefault(scene, tick)
        if (not first <= tick <= last or row.get('phase') != 0 or not world_capture_candidate(row) or
                row.get('frontier', '00000000') != '00000000'):
            continue
        if previous != tick - 1 or previous_room != row.get('room'):
            start, window = tick, None
        previous, previous_room = tick, row.get('room')
        if window is not None:
            window['state4_range'][1] = tick
        if tick - start + 1 < minimum or first_by_scene[scene] != tick:
            continue
        try:
            capture_ticks_to_scenes([tick], {tick: states[tick]}, first, last, skip)
        except ValueError:
            continue
        if window is None:
            window = dict(state4_range=[start, tick], capture_tick_ranges=[],
                          candidate_count=0, world_frame_proven=False)
            windows.append(window)
        ranges = window['capture_tick_ranges']
        if ranges and ranges[-1][1] == tick - 1:
            ranges[-1][1] = tick
        else:
            ranges.append([tick, tick])
        window['candidate_count'] += 1
    return dict(minimum_consecutive_state4_ticks=minimum, alternatives_only=True,
                world_frame_warning='State4 stability does not prove a matching pre-UI world frame; runner must recheck.',
                windows=windows)


def capture_tick_warnings(ticks, states, first, last, skip=None):
    """Advisory only. CPU scene publication has no renderer world/depth information."""
    risky = [t for t in ticks if not world_capture_candidate(states[t][0])]
    if not risky:
        return []
    windows = stable_state4_windows(states, first, last, 32, skip)['windows']
    warnings = []
    for tick in risky:
        row = states[tick][0]
        ranges = [pair for window in windows for pair in window['capture_tick_ranges']
                  if states[pair[0]][0].get('room') == row.get('room')]
        before = max((hi for lo, hi in ranges if hi < tick), default=None)
        after = min((lo for lo, hi in ranges if lo > tick), default=None)
        warnings.append(dict(tick=tick, scene=row['scene'], state=row.get('state'),
                             nearby_state4_ticks=[t for t in (before, after) if t is not None],
                             world_frame_proven=False))
    return warnings


def run(args):
    actor_trace = getattr(args, "actor_draw_trace", None)
    if actor_trace is not None:
        checked(re.fullmatch(r"[0-9]+:[0-9]+:[0-9]+:[0-9]+", actor_trace), "invalid actor draw trace tuple")
        lo, hi, actor_a, actor_b = map(int, actor_trace.split(":"))
        checked(0 < lo <= hi < 2**64 and hi-lo < 64 and 0 < actor_a < 2**32 and 0 < actor_b < 2**32, "invalid actor draw trace bounds")
    warp_range = getattr(args, "warp_trace_scenes", None)
    if warp_range is not None:
        checked(re.fullmatch(r"[0-9]+:[0-9]+", warp_range), "invalid warp trace scene range")
        first_scene, last_scene = map(int, warp_range.split(":"))
        checked(first_scene <= last_scene < 2**64, "invalid warp trace scene endpoints")
    capture_ticks = validate_capture_ticks(getattr(args, 'capture_ticks', None))
    capture_scenes = capture_scenes_module.validate(getattr(args,'capture_scenes',None))
    checked(capture_ticks is None or capture_scenes is None, 'capture ticks and capture scenes are exclusive')
    if capture_ticks is not None:
        checked(args.capture_frame is None and getattr(args,'capture_count',None) is None,
                'capture ticks cannot mix a capture frame/count')
    if capture_scenes is not None:
        checked(args.capture_frame is None and getattr(args,'capture_count',None) is None,
                'capture scenes cannot mix a capture frame/count')
    capture_count = len(capture_ticks) if capture_ticks is not None else len(capture_scenes) if capture_scenes is not None else (1 if getattr(args,'capture_count',None) is None else args.capture_count)
    checked(math.isfinite(args.idle_timeout) and args.idle_timeout > 0, "positive finite idle timeout required")
    checked(1 <= capture_count <= 120 and (capture_ticks is not None or capture_scenes is not None or args.capture_frame is not None or capture_count == 1),
            "capture count requires a valid capture frame")
    ref = args.reference.resolve()
    proof = read(ref / "verification.json")
    launch = cpu.recorded_launch(ref)
    original, inherited_observation = physical_cpu_argv(launch["argv"])
    checked(proof["status"] == "verified-prefix" and proof["trace_sha256"] == cpu.digest(ref / "stderr.log"),
            "CPU trace does not match its successful verification")
    last = proof["terminal"]["tick"]
    checked(1 <= args.from_tick <= last and proof["applied_samples"] == last and
            proof["exit"] in (3, 4), "invalid reference range or exit")
    measured = getattr(args, "match_movie_polls", False)
    checked((capture_scenes is None and capture_ticks is None) or measured,
            'sparse scenes/ticks require measured timing and zero scene offset')
    skip_interval = draw_skip.validate(getattr(args, 'skip_draw_ticks', None), last,
        measured=measured, first_tick=args.from_tick, capture=args.capture_frame is not None or capture_scenes is not None or capture_ticks is not None)
    if getattr(args, 'skip_draw_intervals', None) is not None:
        checked(skip_interval is None,'single and multiple draw skip options are exclusive')
        skip_interval = draw_skip.validate_many(args.skip_draw_intervals,last,
            measured=measured,first_tick=args.from_tick,capture=args.capture_frame is not None or capture_scenes is not None or capture_ticks is not None)
    baseline = cpu.watch.Baseline(ref / "stderr.log", 1 if capture_ticks is not None else args.from_tick, last, ignore_scene=not measured, raw_from_index=0)
    capture_mapping = None
    if capture_ticks is not None:
        capture_scenes, capture_mapping = capture_ticks_to_scenes(
            capture_ticks, baseline.states, args.from_tick, last, skip_interval)
    if skip_interval:
        draw_skip.validate_gameplay_window(skip_interval, baseline.states)
    warnings = capture_tick_warnings(capture_ticks or [], baseline.states, args.from_tick, last, skip_interval)
    for warning in warnings:
        nearby = ', '.join(str(t) + (' (already requested)' if t in capture_ticks else '')
                           for t in warning['nearby_state4_ticks'])
        options = (f"Nearby candidates with 32 consecutive gameplay ticks include {nearby}." if nearby else
                   "No eligible nearby candidates with 32 consecutive gameplay ticks in this room.")
        print(f"Capture tick {warning['tick']} / scene {warning['scene']} (state {warning['state']}) "
              f"may lack a pre-UI world frame. {options} "
              "World availability unproven. Capture plan unchanged.", file=sys.stderr, flush=True)
    media_path = getattr(args, "media_manifest", None) or getattr(args, "device_launch", None)
    checked(media_path is not None, "media manifest or legacy device launch required")
    checked(not getattr(args, "media_manifest", None) or measured,
            "--media-manifest requires --match-movie-polls")
    checked(not getattr(args, "snapshot", None) or measured,
            "--snapshot requires --match-movie-polls")
    timing = read(media_path)
    hold, room = None, None
    if not measured:
        clock = timing["argv"]
        checked("--qa-load" in clock and "--qa-hold-title-audio-ready" in clock, "missing recorded title timing")
        i = clock.index("--qa-hold-title-audio-ready")
        hold, room = int(clock[i + 1]), int(clock[i + 2], 0)
        checked(0 < hold <= last and 0 <= room <= 65535, "invalid recorded title timing")
    iso, codec = Path(original[1]), Path(original[2])
    for path, field in ((iso, "iso_sha256"), (codec, "ffmpeg_sha256")):
        checked(cpu.digest(path) == timing[field], f"{field} differs from the device reference")
    receipt = read(args.receipt)
    exe = Path(receipt["archived_executable"])
    checked(receipt["target"] == "startup-qa" and receipt["report_fresh"] and receipt["returncode"] == 0
            and cpu.digest(exe) == receipt["executable_sha256"]
            and cpu.digest(args.receipt.parent / "build-report.json") == receipt["report_sha256"],
            "device executable or report differs from its successful build receipt")
    source_proof = {}
    device_report = read(args.receipt.parent / "build-report.json")
    if measured:
        checked(getattr(args, "cpu_receipt", None) is not None, "measured timing requires --cpu-receipt")
        source_proof = verify_cpu_receipt(args.cpu_receipt, launch, device_report,
                                          getattr(args, "snapshot", None))
    profile, pad = Path(original[3]), Path(original[6])
    save_slot = launch.get("expected_save_slot")
    if save_slot is not None:
        checked(type(save_slot) is int and 0 <= save_slot < 20 and
                measured and args.from_tick == 1 and proof.get("slot_write", {}).get("slot") == save_slot,
                "save replay requires the same verified CPU slot and a full measured input/state comparison")
        profile = ref / "profile"
    elif not profile.is_absolute() and profile.name == "profile":
        profile = ref / "profile"
    checked(launch["tape_sha256"] == cpu.digest(pad), "controller tape hash differs")
    samples = cpu.tape_samples(pad)
    cards = {Path(name).as_posix(): value for name, value in launch["card_before"].items()}
    checked(cards and cards == cpu.card_files(profile), "CPU reference profile changed")
    # On Windows Python 3.9 resolve() can return a relative path for a
    # nonexistent leaf. The child changes cwd to this fresh directory.
    trial = args.destination.absolute().resolve()
    checked(trial != ref and ref not in trial.parents and profile not in trial.parents,
            "choose a fresh destination outside the reference")
    trial.mkdir(parents=True, exist_ok=False)
    initial_profile = trial / "profile"
    shutil.copytree(profile, initial_profile)
    copied = initial_profile
    if save_slot is not None:
        copied = trial / "written-profile"
        shutil.copytree(initial_profile, copied)
    checked(cards == cpu.card_files(copied), "profile copy differs")
    checked(len(samples) >= last, "input tape ends before the CPU terminal tick")
    cap = last if proof["exit"] == 3 else min(len(samples), last + 1)
    cmd = [str(exe), "--iso", str(iso), "--ffmpeg", str(codec), "--profile", str(copied), "--hidden",
           "--muted", "--max-ticks", str(cap), "--qa-load", "--qa-raw-r200-tape", str(pad),
           "--trace-native-input"]
    if not measured:
        cmd.extend(["--qa-hold-title-audio-ready", str(hold), hex(room)])
    if capture_scenes is not None:
        cmd.extend(['--qa-capture',str(trial/'screen.rgba'),'--qa-capture-scenes',','.join(map(str,capture_scenes))])
    elif args.capture_frame is not None:
        checked(args.capture_frame > 0 and 1 <= capture_count <= 120, "invalid capture range")
        cmd.extend(["--qa-capture", str(trial / "screen.rgba"), "--qa-capture-frame",
                    str(args.capture_frame), "--qa-capture-count", str(capture_count)])
    if skip_interval:
        for pair in draw_skip.intervals(skip_interval):
            cmd.extend(['--qa-skip-draw-ticks', *map(str, pair)])
    recorded = dict(argv=cmd, exe_sha256=receipt["executable_sha256"],
          iso_sha256=timing["iso_sha256"], ffmpeg_sha256=timing["ffmpeg_sha256"],
          tape_sha256=launch["tape_sha256"], profile_before=cards, cpu_reference=str(ref),
          build_receipt_sha256=cpu.digest(args.receipt), media_manifest_sha256=cpu.digest(media_path),
          timing_mode="measured-cpu" if measured else "legacy-title-hold", **source_proof)
    if capture_scenes is not None:
        recorded['capture_scenes'] = capture_scenes
    if capture_mapping is not None:
        recorded.update(capture_ticks=capture_ticks, capture_tick_mapping=capture_mapping)
        if warnings:
            recorded['capture_tick_warnings'] = warnings
    recorded.update(inherited_observation)
    if save_slot is not None:
        # verify_trace below compares all of these states to the device, including
        # the save task phase and slot mask on both sides of card verification.
        card_rows = [baseline.states[tick][0] for tick in range(1, last + 1)]
        cpu_write = cpu.verify_written_slot(cards, ref / "written-profile", save_slot, card_rows)
        checked(cpu_write == proof["slot_write"], "CPU saved profile differs from its verified write")
        recorded["expected_save_slot"] = save_slot
    if capture_scenes is not None:
        tick_by_scene = {}
        for tick,row in sorted(baseline.states.items()):
            tick_by_scene.setdefault(row[0]['scene'],tick)
        checked(all(scene in tick_by_scene for scene in capture_scenes),'requested sparse scene is outside the verified CPU range')
        checked(not skip_interval or all(tick_by_scene[scene]>=draw_skip.intervals(skip_interval)[-1][1] for scene in capture_scenes),
                'draw-skip sparse captures must all be in the actually resumed tail')
    env = {k: v for k, v in os.environ.items() if not k.startswith("GODHAND_QA_")}
    sound_exit_metadata = cpu.sound_exit_schedule.prepare(
        ref, trial, launch, env, through_tick=last, extend=False)
    if measured:
        recorded.update(measured_movie(ref, launch, trial, env))
        checked(sound_exit_metadata, "measured timing requires real CPU sound-exit WAIT records")
    recorded.update(sound_exit_metadata)
    if warp_range is not None:
        env["GODHAND_QA_WARP_TRACE_SCENES"] = warp_range
        recorded["warp_trace_scenes"] = warp_range
    if actor_trace is not None:
        env["GODHAND_QA_ACTOR_DRAW_TRACE"] = actor_trace
        recorded["actor_draw_trace"] = actor_trace
    # Test-process protection is applied after schedule/environment filtering.
    env["GODHAND_TEST_VOLUME_PERCENT"] = "10"
    recorded["test_volume_percent"] = 10
    if not measured:
        recorded["device_launch_sha256"] = cpu.digest(media_path)
    write(trial / "launch.json", recorded)
    stderr = trial / "stderr.log"
    with cpu.replay_trace.new_log(stderr) as err, (trial / "stdout.log").open("xb") as out:
        child = subprocess.Popen(cmd, cwd=trial, stdin=subprocess.DEVNULL, stdout=out, stderr=err, env=env,
                                 creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        try:
            comparison = cpu.watch.observe(baseline, stderr, child=child, idle_timeout=args.idle_timeout,
                                           stop_on_difference=True)
        finally:
            if child.poll() is None:
                child.terminate()
                child.wait()
    write(trial / "comparison.json", comparison)
    checked(not comparison.get("owned_child", {}).get("stopped_by_runner"), "device child was terminated by runner")
    checked(comparison["status"] == "matched" and child.returncode == proof["exit"],
            f"device comparison {comparison['status']}, process exit {child.returncode}")
    summary = read(trial / "stdout.log")
    cap_build = "src/platform/startup_qa_tick_cap.h" in device_report.get("source_sha256", {})
    result = verify_trace(ref / "stderr.log", stderr, samples, args.from_tick, last, summary=summary,
                          require_tick_cap=cap_build and child.returncode == 3)
    checked(summary["ticks"] == last and summary["frontier"] == proof["terminal"]["frontier"]
            and int(summary["room"], 16) == proof["terminal"]["room"] and summary["scene_frames_presented"] > 0
            and all(summary[k] == 0 for k in ERROR_FIELDS), "device presentation or terminal mismatch")
    if measured:
        checked(result["scene_offset"] == 0, "measured replay scene serial differs")
        checked(cpu.movie0.recorded_movie_polls(stderr) == (trial / "movie0-polls.txt").read_bytes(),
                "device Movie0 reads differ from CPU measurements")
        checked(cpu.digest(trial / "movie0-polls.txt") == recorded["movie_poll_schedule_sha256"],
                "movie schedule changed during replay")
    if capture_scenes is not None:
        result['capture_scenes'] = capture_scenes
    if capture_mapping is not None:
        result.update(capture_ticks=capture_ticks, capture_tick_mapping=capture_mapping)
    if skip_interval:
        draw_lines = stderr.read_text(encoding='utf-8').splitlines()
        # Distinguish isolated host nonpublication using independent state/Present counters.
        # Missing QA_DRAW_PRESENT alone is never sufficient evidence.
        result['draw_skip'] = draw_skip.verify(draw_lines, skip_interval, last, summary['scene_frames_presented'])
        result['tail_capture_presentations'] = draw_skip.verify_captures(draw_lines, result['draw_skip'],
            result['captured_presentations'],requested_scenes=capture_scenes)
    observed_inventory = result["inventory"]
    reference_inventory = proof["inventory"]
    # Older CPU recordings lack some optional observations. Require a match
    # for everything they recorded, including all recorded room entries.
    comparable_inventory = observed_inventory.copy()
    for lane in ("game_over", "room_item_loads"):
        if lane not in reference_inventory and lane in comparable_inventory:
            del comparable_inventory[lane]
            result[lane + "_comparison"] = "device-only-observation"
    checked(comparable_inventory == reference_inventory, "inventory coverage or amounts differ")
    checked(cards == cpu.card_files(profile) == cpu.card_files(initial_profile) and
            cpu.digest(pad) == launch["tape_sha256"],
            "reference profile or tape changed during replay")
    if save_slot is None:
        checked(cards == cpu.card_files(copied), "device profile changed during replay")
        result["profile_files_unchanged"] = len(cards)
    else:
        result["slot_write"] = cpu.verify_written_slot(cards, copied, save_slot, card_rows)
        result["slot_write_comparison"] = compare_slot_writes(
            cpu_write, result["slot_write"], ref / "written-profile", copied)
        result["source_profile_files_unchanged"] = len(cards)
    images = verify_device_outputs(trial, result, hold, room, args.capture_frame, capture_count,capture_scenes=capture_scenes)
    result.update(status="verified-device-tail-replay" if skip_interval else "verified-device-replay", exit=child.returncode, scene_frames_presented=summary["scene_frames_presented"],
                  renderer_errors={k: summary[k] for k in ERROR_FIELDS},
                  trace_sha256=cpu.digest(stderr), cpu_trace_sha256=proof["trace_sha256"],
                  capture_files=images)
    # Device replay requires the exact verified CPU terminal and exit, including
    # the frontier attempt allowed by its last+1 cap, rather than a prefix.
    result.update(cpu.sound_exit_schedule.verify(trial, sound_exit_metadata, complete=True))
    write(trial / "verification.json", result)
    print(f"{last} matched controller samples, {summary['scene_frames_presented']} Direct3D presentations")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--reference", required=True, type=Path, help="verified CPU case with original input and profile")
    cli.add_argument("--receipt", required=True, type=Path, help="archived startup-qa build receipt")
    media = cli.add_mutually_exclusive_group(required=True)
    media.add_argument("--device-launch", type=Path, help="legacy device media hashes and explicit title hold")
    media.add_argument("--media-manifest", type=Path, help="pinned ISO/ffmpeg hashes; no title timing borrowed")
    cli.add_argument("--match-movie-polls", action="store_true", help="no hold: pin measured CPU Movie0 reads and sound-exit waits")
    cli.add_argument("--snapshot", type=Path, help="frozen source root: validate every actual CPU/device build input against its manifest")
    cli.add_argument("--cpu-receipt", type=Path, help="archived CPU link receipt; required with --match-movie-polls")
    cli.add_argument("--destination", required=True, type=Path)
    cli.add_argument("--from-tick", required=True, type=int, help="first gameplay state to compare; all inputs are checked")
    cli.add_argument("--idle-timeout", type=float, default=90)
    cli.add_argument("--capture-frame", type=int)
    cli.add_argument("--capture-count", type=int, default=None)
    cli.add_argument("--actor-draw-trace", metavar="FIRST:LAST:ACTOR1:ACTOR2",
                     help="opt-in bounded QA actor geometry submission records; at most64 scenes")
    cli.add_argument("--warp-trace-scenes", metavar="FIRST:LAST",
                     help="record the QA warp source for this inclusive range of scene serials")
    cli.add_argument("--capture-ticks", nargs="+", type=int,
                     help="map first-published CPU scenes in measured replay and warn about world-layer risk outside gameplay. Exclusive with scenes/frame/count")
    cli.add_argument("--capture-scenes", nargs="+", type=int, help="measured replay: strictly increasing exact scene serials; exclusive with frame/count")
    cli.add_argument('--skip-draw-ticks', nargs=2, type=int, metavar=('FIRST','END_EXCLUSIVE'),
                     help='experimental measured QA only: omit middle drawing, retain16 drawn tail ticks')
    cli.add_argument('--skip-draw-intervals',nargs='+',metavar='FIRST:END_EXCLUSIVE',
                     help='one to eight sorted disjoint QA omissions; retain32 drawn ticks between intervals')
    args = cli.parse_args()
    try:
        run(args)
    except (ValueError, KeyError, OSError) as err:
        cli.exit(1, f"Device replay failed: {err}\n")
