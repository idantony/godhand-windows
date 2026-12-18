"""Run an existing physical-pad CPU replay against a pinned Windows build."""
import argparse
import hashlib
import importlib.util
import json
import math
import os
import re
from pathlib import Path
import shutil
import subprocess
import sys
import time

QUOTA_SPEC = importlib.util.spec_from_file_location('cpu_replay_quota', Path(__file__).with_name('cpu_quota.py'))
cpu_quota = importlib.util.module_from_spec(QUOTA_SPEC)
QUOTA_SPEC.loader.exec_module(cpu_quota)
CpuPermit = cpu_quota.CpuPermit
TRACE_SPEC = importlib.util.spec_from_file_location('replay_trace', Path(__file__).with_name('replay_trace.py'))
replay_trace = importlib.util.module_from_spec(TRACE_SPEC)
TRACE_SPEC.loader.exec_module(replay_trace)

DEFAULT_IDLE_TIMEOUT = 90.0
ENEMY_SPEC = importlib.util.spec_from_file_location('replay_enemy_observation', Path(__file__).with_name('enemy_observation.py'))
enemy_observation = importlib.util.module_from_spec(ENEMY_SPEC)
ENEMY_SPEC.loader.exec_module(enemy_observation)
ROOM_SPEC = importlib.util.spec_from_file_location(
    'r102_room_observation', Path(__file__).with_name('r102_room_observation.py'))
r102_room_observation = importlib.util.module_from_spec(ROOM_SPEC)
ROOM_SPEC.loader.exec_module(r102_room_observation)


WATCH = Path(__file__).with_name("watch-replay-prefix.py")
SPEC = importlib.util.spec_from_file_location("live_replay_prefix", WATCH)
watch = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(watch)
INVENTORY_SPEC = importlib.util.spec_from_file_location(
    'replay_inventory', Path(__file__).with_name('replay_inventory.py'))
inventory_module = importlib.util.module_from_spec(INVENTORY_SPEC)
INVENTORY_SPEC.loader.exec_module(inventory_module)
SOUND_EXIT_SPEC = importlib.util.spec_from_file_location(
    'replay_sound_exit_schedule', Path(__file__).with_name('sound_exit_schedule.py'))
sound_exit_schedule = importlib.util.module_from_spec(SOUND_EXIT_SPEC)
SOUND_EXIT_SPEC.loader.exec_module(sound_exit_schedule)
DISPLAY_FIELD_SPEC = importlib.util.spec_from_file_location('replay_display_field', Path(__file__).with_name('display_field_schedule.py'))
display_field = importlib.util.module_from_spec(DISPLAY_FIELD_SPEC)
DISPLAY_FIELD_SPEC.loader.exec_module(display_field)
MOVIE_SPEC = importlib.util.spec_from_file_location('startup_movie_polls', Path(__file__).with_name('movie0_polls.py'))
movie0 = importlib.util.module_from_spec(MOVIE_SPEC)
MOVIE_SPEC.loader.exec_module(movie0)
PERIPHERAL_SPEC = importlib.util.spec_from_file_location('startup_peripheral_tape', Path(__file__).with_name('peripheral_input_tape.py'))
peripheral_module = importlib.util.module_from_spec(PERIPHERAL_SPEC)
PERIPHERAL_SPEC.loader.exec_module(peripheral_module)
CARD_SPEC = importlib.util.spec_from_file_location('replay_save_cards', Path(__file__).with_name('replay_save_cards.py'))
save_cards = importlib.util.module_from_spec(CARD_SPEC)
CARD_SPEC.loader.exec_module(save_cards)


def digest(path):
    result = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            result.update(chunk)
    return result.hexdigest()


def card_files(directory):
    return {path.relative_to(directory).as_posix(): digest(path)
            for path in directory.rglob("*") if path.is_file()}


def verify_written_slot(before, directory, slot, rows):
    """Verify the actual memory-card completion and the resulting on-disk record."""
    if type(slot) is not int or not 0 <= slot < 20:
        raise ValueError("save slot must be in 0..19")
    spec = importlib.util.spec_from_file_location(
        "ordinary_slot_validator", Path(__file__).with_name("check-ordinary-save-reload.py"))
    validator = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(validator)
    after = validator.disk_manifest(directory, validator.proof.Inputs())
    name = f"BASLUS-21503GODHD{slot:03d}"
    record = f"{name}/{name}"
    changed = sorted(path for path in before.keys() | after.keys() if before.get(path) != after.get(path))
    new_slot = record not in before
    if new_slot:
        validator.check_created_slot(dict(before=before, after=after), record, changed)
        if any((directory / name / icon).stat().st_size == 0 for icon in ("icon.sys", "godh0.ico")):
            raise ValueError("new save slot has an empty icon")
    elif changed != [record] or record not in after:
        raise ValueError(f"overwrite must change only slot {slot}: {changed}")
    saved = validator.record_info((directory / record).read_bytes())
    bit = 1 << slot
    for previous, current in zip(rows, rows[1:]):
        old, new = previous.get("card"), current.get("card")
        if (not isinstance(old, list) or not isinstance(new, list) or
                len(old) != 5 or len(new) != 5 or old[:3] != [14, 0, 0] or new[:3] != [14, 1, 0]):
            continue
        if type(old[4]) is not int or type(new[4]) is not int:
            continue
        if bool(old[4] & bit) != (not new_slot) or new[4] != (old[4] | bit):
            continue
        return dict(slot=slot, operation="create" if new_slot else "overwrite",
                    verified_tick=current["tick"], record=record, changed_files=changed,
                    profile_after=after, **saved)
    raise ValueError(f"missing completed card verification for slot {slot}")


def certified_write(directory):
    """Recheck the writer's on-disk files and its original card-completion frames."""
    receipt_path = directory / "verification.json"
    receipt_bytes = receipt_path.read_bytes()
    result = json.loads(receipt_bytes)
    write = result.get("slot_write")
    if result.get("status") != "verified-prefix" or not isinstance(write, dict):
        raise ValueError("expected a completed CPU slot-write receipt")
    before = json.loads((directory / "launch.json").read_bytes())["card_before"]
    if before != card_files(directory / "profile") or digest(directory / "comparison.json") != result["comparison_sha256"]:
        raise ValueError("writer's starting card or comparison has changed")
    tick = write["verified_tick"]
    if type(tick) is not int or tick < 2:
        raise ValueError("invalid slot-write completion tick")
    trace = hashlib.sha256()
    frames = []
    with (directory / "stderr.log").open("rb") as lines:
        for line in lines:
            trace.update(line)
            if line.startswith(b"QA_NATIVE_STATE "):
                state = json.loads(line.split(b" ", 1)[1])
                if state["tick"] in (tick - 1, tick):
                    frames.append(state)
    profile = directory / "written-profile"
    if (trace.hexdigest() != result["trace_sha256"] or len(frames) != 2
            or [row["tick"] for row in frames] != [tick - 1, tick]
            or verify_written_slot(before, profile, write["slot"], frames) != write):
        raise ValueError("slot write no longer matches the writer's trace or card")
    return write, profile, hashlib.sha256(receipt_bytes).hexdigest()


def replacement_card(paths, reference_files):
    original_case, fresh_case = [path.resolve() for path in paths]
    original, original_profile, original_sha = certified_write(original_case)
    fresh, fresh_profile, fresh_sha = certified_write(fresh_case)
    if original["profile_after"] != reference_files:
        raise ValueError("recorded load did not start from the specified original write")
    compared = save_cards.compare_slot_writes(original, fresh, original_profile, fresh_profile)
    provenance = dict(recorded_write=str(original_case), recorded_verification_sha256=original_sha,
                      fresh_write=str(fresh_case), fresh_verification_sha256=fresh_sha,
                      slot=fresh["slot"], byte_identical=compared["byte_identical"])
    if not compared["byte_identical"]:
        provenance.update(recorded_local_time=compared["cpu_local_time"],
                          fresh_local_time=compared["device_local_time"])
    return fresh_profile, fresh["profile_after"], provenance


def recorded_launch(directory):
    """Recover locally owned inputs from older receipts with relative paths."""
    launch = json.loads((directory / "launch.json").read_bytes())
    for field, filename in (("movie_poll_schedule", "movie0-polls.txt"),
                            ("sound_exit_schedule", "sound-exit-waits.txt")):
        value = launch.get(field)
        local = directory / filename
        if value and not Path(value).is_absolute() and Path(value).name == filename and local.is_file():
            launch[field] = str(local)
    argv = launch.get("argv", launch.get("command"))
    if isinstance(argv, list) and len(argv) >= 7:
        path = Path(argv[6])
        local = directory / "segments-pad.txt"
        if not path.is_absolute() and path.name == local.name and local.is_file():
            argv[6] = str(local)
    return launch


def tape_samples(path):
    return parse_tape(path.read_text(encoding="ascii"))


def parse_tape(text):
    # fscanf consumes whitespace-separated decimal fields, not physical lines.
    tokens = text.split()
    if not tokens or len(tokens) % 9:
        raise ValueError("tape requires complete groups of nine decimal integers")
    rows = []
    for offset in range(0, len(tokens), 9):
        fields = tokens[offset:offset + 9]
        if any(re.fullmatch(r"[+-]?[0-9]+", field) is None for field in fields):
            raise ValueError("invalid decimal tape integer")
        tick, sample = watch.raw_record("QA_R200_APPLIED " + " ".join(fields))
        if tick != len(rows) + 1 or tick > 100000:
            raise ValueError("tape indices must be continuous from zero and below 100000")
        rows.append([tick - 1, *sample])
    return rows


def segment_samples(original, start, plan):
    """Replace samples after the compared prefix; retain any untouched tail."""
    segments = plan.get("segments") if isinstance(plan, dict) else None
    if not isinstance(segments, list) or not segments:
        raise ValueError('segments must be a nonempty list in a JSON object {"segments": [...]}')
    if type(start) is not int or not 0 <= start <= len(original):
        raise ValueError("segment prefix must exist in the original tape")
    fields = ("buttons", "x", "y", "rx", "ry", "left", "right", "connected")
    allowed = set(fields) | {"frames", "pulse_every"}
    rows = [list(row) for row in original]
    cursor = start
    for segment in segments:
        if not isinstance(segment, dict) or set(segment) - allowed:
            raise ValueError("unknown segment field")
        if any(type(value) is not int for value in segment.values()):
            raise ValueError("segment values must be integers; connected is 0 or 1, not a JSON boolean")
        frames = segment.get("frames", 0)
        pulse = segment.get("pulse_every")
        if not 1 <= frames <= 100000 or cursor + frames > 100000:
            raise ValueError("segments require finite positive frames, at most 100000 samples")
        if pulse is not None and pulse <= 0:
            raise ValueError("pulse_every must be positive")
        sample = [segment.get(field, int(field == "connected")) for field in fields]
        # Reuse the recorder's exact raw ranges, including triggers/connection.
        watch.raw_record("QA_R200_APPLIED " + " ".join(map(str, [cursor, *sample])))
        for frame in range(frames):
            row = [cursor, *sample]
            if pulse is not None and frame % pulse:
                row[1] = 0
            if cursor < len(rows):
                rows[cursor] = row
            else:
                rows.append(row)
            cursor += 1
    return rows, cursor


def last_complete_bound(reference):
    """Authenticate the complete original raw/state trace before deriving a bound."""
    bound, _ = _complete_bound(reference, require_cleanup=True)
    return bound


def _complete_bound(reference, *, require_cleanup, samples=None, collect_state=None):
    """Read the paired trace once, optionally checking each recorded pad sample."""
    reference = Path(reference)
    proof_path = reference / "verification.json"
    proof_bytes = proof_path.read_bytes()
    proof = json.loads(proof_bytes, object_pairs_hook=watch.CORE.unique_object,
                       parse_constant=watch.CORE.invalid_constant)
    if not isinstance(proof, dict) or proof.get("status") != "verified-prefix":
        raise ValueError("last-complete requires verified-prefix verification")
    terminal = proof.get("terminal")
    if not isinstance(terminal, dict):
        raise ValueError("last-complete verification lacks terminal state")
    digest = hashlib.sha256()
    order = watch.PairOrder()
    count = 0
    raw_count = 0
    last = None
    cleanup_count = 0
    cleanup_failed = False
    with (reference / "stderr.log").open("rb") as stream:
        for raw in stream:
            digest.update(raw)
            if not raw.endswith(b"\n"):
                raise ValueError("last-complete trace has a truncated line")
            line = raw.decode("utf-8-sig")
            if line.strip() == "CPU replay host cleanup complete":
                cleanup_count += 1
            elif line.strip() == "CPU replay host cleanup failed":
                cleanup_failed = True
            if line.startswith(watch.RAW + " "):
                tick, sample = watch.raw_record(line)
                if tick != raw_count + 1 or (last and last["phase"]):
                    raise ValueError("last-complete trace has discontinuous raw ticks")
                if samples is not None and (tick > len(samples) or samples[tick - 1][1:] != sample):
                    raise ValueError("recorded trace input differs from the physical input tape")
                raw_count += 1
                order.accept("raw", tick)
            elif line.startswith(watch.STATE + " "):
                row = watch.state_record(line)
                if (row["tick"] != count + 1 or type(row.get("phase")) is not int or
                        row["phase"] not in (0, 1) or
                        not re.fullmatch(r"[0-9A-Fa-f]{8}", str(row.get("frontier", ""))) or
                        (row["phase"] == 0 and row["frontier"] != "00000000") or
                        (last and last["phase"])):
                    raise ValueError("last-complete trace has invalid or discontinuous states")
                order.accept("state", row["tick"])
                count += 1
                last = row
                if collect_state is not None and not row["phase"]:
                    collect_state(row)  # caller must discard observations on verification failure
    cleanup = proof.get("host_cleanup")
    cleanup_ok = cleanup == {"status": "complete"} and cleanup_count == 1
    if not require_cleanup and "host_cleanup" not in proof and cleanup_count == 0:
        cleanup_ok = True  # Older recorded references predate the cleanup diagnostic.
    if (not last or order.pending is not None or raw_count != count or
            type(proof.get("applied_samples")) is not int or proof["applied_samples"] != count or
            not cleanup_ok or cleanup_failed or
            json.dumps(last, sort_keys=True) != json.dumps(terminal, sort_keys=True) or
            proof.get("trace_sha256") != digest.hexdigest()):
        raise ValueError("last-complete trace/verification binding failed")
    through = last["tick"] - last["phase"]
    if through < 1:
        raise ValueError("last-complete trace has no completed tick")
    return dict(mode="last-complete", through_tick=through,
                terminal_tick=last["tick"], terminal_phase=last["phase"],
                trace_sha256=digest.hexdigest(),
                verification_sha256=hashlib.sha256(proof_bytes).hexdigest()), proof


def check_reference(reference):
    """Check existing small CPU evidence only; do not open a build or launch anything."""
    reference = Path(reference).resolve()
    launch = recorded_launch(reference)
    original = launch.get("argv", launch.get("command"))
    if not isinstance(original, list) or len(original) < 7 or original[5] != "--raw-r200-tape":
        raise ValueError("expected startup CPU arguments with a physical-pad tape")
    spec = importlib.util.spec_from_file_location(
        "reference_slot_validator", Path(__file__).with_name("check-ordinary-save-reload.py"))
    validator = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(validator)
    expected = validator.manifest(launch.get("card_before", launch.get("profile_before")), "starting card")
    if validator.disk_manifest(reference / "profile", validator.proof.Inputs()) != expected:
        raise ValueError("reference card differs from the recorded starting card")
    slots = {}
    for name in expected:
        parts = Path(name).parts
        if len(parts) == 2 and parts[0] == parts[1] and re.fullmatch(r"BASLUS-21503GODHD0(?:0[0-9]|1[0-9])", parts[0]):
            slots[name] = validator.record_info((reference / "profile" / name).read_bytes())
    tape = Path(original[6])
    tape_bytes = tape.read_bytes()
    tape_hash = hashlib.sha256(tape_bytes).hexdigest()
    if launch.get("tape_sha256") != tape_hash:
        raise ValueError("physical input tape lacks a matching recorded hash")
    samples = parse_tape(tape_bytes.decode("ascii"))
    bound, proof = _complete_bound(reference, require_cleanup=False, samples=samples)
    comparison_bytes = (reference / "comparison.json").read_bytes()
    if hashlib.sha256(comparison_bytes).hexdigest() != proof.get("comparison_sha256"):
        raise ValueError("reference comparison has changed")
    comparison = json.loads(comparison_bytes, object_pairs_hook=watch.CORE.unique_object,
                            parse_constant=watch.CORE.invalid_constant)
    if not isinstance(comparison, dict) or not isinstance(comparison.get("matched"), dict):
        raise ValueError("reference comparison lacks matched counts")
    first, last = comparison.get("from_tick"), comparison.get("through_tick")
    raw_first = comparison.get("raw_from_index")
    if (comparison.get("status") != "matched" or type(first) is not int or type(last) is not int
            or not 1 <= first <= last <= bound["through_tick"] or type(raw_first) is not int
            or not 0 <= raw_first < last or comparison.get("matched") != proof.get("compared")
            or any(type(n) is not int for n in comparison["matched"].values())
            or comparison["matched"] != {"raw": last - raw_first, "state": last - first + 1}):
        raise ValueError("reference comparison does not describe a matched completed prefix")
    schedules = {}
    for field in ("movie_poll_schedule", "sound_exit_schedule"):
        expected_hash = launch.get(field + "_sha256")
        if launch.get(field) or expected_hash:
            if not isinstance(launch.get(field), str) or not expected_hash:
                raise ValueError(f"reference {field} requires a path and hash")
            path = Path(launch[field])
            if digest(path) != expected_hash:
                raise ValueError(f"reference {field} has changed")
            schedules[field] = {"path": str(path), "sha256": expected_hash}
    if "sound_exit_schedule" in schedules:
        sound_exit_schedule.release_schedule(launch["sound_exit_schedule"], launch["sound_exit_schedule_sha256"])
        sound_exit_schedule.verify(reference, launch, complete=False)
    fast_movie = movie0.fast_movie_request(launch, proof)
    if "movie_poll_schedule" in schedules:
        measured = movie0.recorded_movie_polls(reference / "stderr.log", required=fast_movie, verify_fast=fast_movie)
        if measured is not None and hashlib.sha256(measured).hexdigest() != launch["movie_poll_schedule_sha256"]:
            raise ValueError("movie schedule differs from the recorded movie reads")
        if fast_movie and proof["movie_read_timing"] != dict(
                status="matched", reads=len(measured.splitlines()), skipped_sleeps=int(measured.splitlines()[-1]),
                schedule_sha256=launch["movie_poll_schedule_sha256"]):
            raise ValueError("fast Movie0 timing differs from the recorded movie reads")
    if digest(reference / "verification.json") != bound["verification_sha256"]:
        raise ValueError("reference changed during offline check")
    bound = dict(bound, mode="existing-trace-completed-bound")
    return dict(status="existing-reference-checked", reference=str(reference),
                scope="Unsigned local recorded evidence only; does not verify a new build, another room/path, "
                      "PS2 parity, rendering, physical input or audible playback equivalence. "
                      "Original comparison source/build and writer provenance are not reauthenticated.",
                starting_card=dict(files=len(expected), validated_slots=slots),
                input=dict(path=str(tape), sha256=tape_hash, samples=len(samples), matched_trace_samples=bound["terminal_tick"]),
                completed_trace=bound, recorded_comparison=dict(from_tick=first, through_tick=last,
                    raw_from_index=raw_first, matched=comparison["matched"],
                    selected_fields=comparison.get("selected_fields"),
                    explicitly_ignored_fields=comparison.get("explicitly_ignored_fields", [])),
                terminal=proof["terminal"], host_cleanup=proof.get("host_cleanup", {"status": "not-recorded"}),
                recorded_executable_sha256=launch.get("exe_sha256"), schedules=schedules)


def replay(args):
    peripheral = peripheral_module.PeripheralTape(watch.raw_record)
    try:
        return _replay(args, peripheral)
    finally:
        peripheral.close()


def require_private_cpu_executable(executable):
    executable = Path(executable).resolve()
    if (executable.parent.name.lower() == 'windows-startup-cpu-qa' and
            executable.parent.parent.name.lower() == 'build'):
        raise ValueError('CPU replay cannot run the shared linker output; rebuild with '
                         '--keep-executable and use its archived receipt/executable')
    return executable


def _replay(args, peripheral):
    if not args.idle_timeout > 0:
        raise ValueError("positive idle timeout required")
    save_slot = getattr(args, "expect_save_slot", None)
    if save_slot is not None and (type(save_slot) is not int or not 0 <= save_slot < 20):
        raise ValueError("save slot must be in 0..19")
    ref = args.reference.resolve()
    bound = None
    if getattr(args, "through_last_complete", False):
        if args.through_tick is not None:
            raise ValueError("choose through-tick or through-last-complete")
        args = argparse.Namespace(**vars(args))
        bound = last_complete_bound(ref)
        args.through_tick = bound["through_tick"]
    launch = recorded_launch(ref)
    original = launch.get("argv", launch.get("command"))
    if not original or len(original) < 7 or original[5] != "--raw-r200-tape":
        raise ValueError("expected startup CPU arguments with a physical-pad tape")
    receipt_path = args.receipt.resolve()
    if receipt_path.is_dir():
        receipt_path = receipt_path / "receipt.json"
    receipt = json.loads(receipt_path.read_bytes())
    if receipt_path.name == "build-report.json" and "steps" in receipt:
        raise ValueError("pass the target directory or its receipt.json to --receipt")
    if args.executable is None:
        saved = receipt.get("archived_executable")
        if not saved or not Path(saved).name:
            raise ValueError("this receipt has no archived executable; supply --executable")
        exe = (receipt_path.parent / Path(saved).name).resolve()
    else:
        exe = args.executable.resolve()
    exe = require_private_cpu_executable(exe)
    if (receipt.get("target") != "startup-cpu-qa" or not receipt.get("report_fresh")
            or receipt.get("returncode") != 0 or digest(exe) != receipt["executable_sha256"]):
        raise ValueError("CPU executable does not match the fresh successful link receipt")
    card = ref / "profile"
    recorded_card = launch.get("card_before", launch.get("profile_before"))
    if not isinstance(recorded_card, dict):
        raise ValueError("recording lacks starting card hashes")
    expected = {Path(name).as_posix(): value for name, value in recorded_card.items()}
    if not expected or card_files(card) != expected:
        raise ValueError("reference card differs from the recorded starting card")
    recorded_files = expected
    source_writes = getattr(args, "profile_from_writes", None)
    written_source = None
    if source_writes is not None:
        card, expected, written_source = replacement_card(source_writes, expected)
    tape = Path(original[6])
    tape_hash = digest(tape)
    tape_rows = tape_samples(tape)
    if launch.get("tape_sha256", tape_hash) != tape_hash:
        raise ValueError("physical input tape has changed since the recording")
    reference_tape_hash = tape_hash
    variant_tick = None
    variant_path = getattr(args, "variant_tape", None)
    segments_path = getattr(args, "segments", None)
    generated = None
    variant = None
    if segments_path is not None:
        if variant_path is not None:
            raise ValueError("choose either --segments or --variant-tape")
        segment_bytes = segments_path.read_bytes()
        segments_hash = hashlib.sha256(segment_bytes).hexdigest()
        generated, segment_end = segment_samples(tape_rows, args.through_tick, json.loads(segment_bytes))
        if args.tick_cap is not None and args.tick_cap < segment_end:
            raise ValueError("tick cap must cover all segment frames")
        variant = generated
    elif variant_path is not None:
        tape = variant_path.resolve()
        variant = tape_samples(tape)
        tape_hash = digest(tape)
    if variant is not None:
        variant_tick = next((i for i, (a, b) in enumerate(zip(tape_rows, variant), 1) if a != b), None)
        if variant_tick is None and len(variant) != len(tape_rows):
            variant_tick = min(len(variant), len(tape_rows)) + 1
        if variant_tick is None or variant_tick <= args.through_tick:
            raise ValueError("variant must first change an input after the compared prefix")
        tape_rows = variant
    limit = args.tick_cap
    if limit is None:
        limit = segment_end if generated is not None else int(original[4])
    if not args.through_tick <= limit <= len(tape_rows):
        raise ValueError(f"tick cap {limit} must cover comparison tick {args.through_tick} "
                         f"and fit the {len(tape_rows)}-sample input tape")
    polls = args.movie_polls
    pinned_polls = launch.get("movie_poll_schedule_sha256")
    fast_movie = getattr(args, "fast_movie_polls", False)
    if fast_movie and (getattr(args, "window_cadence", False) or
                       getattr(args, "window_cadence_from_tick", None) is not None or
                       getattr(args, "qa_refresh_native", False) or getattr(args, "qa_refresh_recorded", None) or
                       "--qa-refresh-native" in original or "--qa-refresh-recorded" in original):
        raise ValueError("fast Movie0 polls exclude window cadence and display refresh")
    match_movie = fast_movie or getattr(args, "match_movie_polls", False)
    measured = movie0.recorded_movie_polls(ref / "stderr.log", required=fast_movie) if match_movie else None
    if polls is None and pinned_polls and measured is None:
        if not launch.get("movie_poll_schedule"):
            raise ValueError("this recording pins a movie schedule; supply its file with --movie-polls")
        polls = Path(launch["movie_poll_schedule"])
    polls = polls.resolve() if polls else None
    schedule_hash = digest(polls) if polls else None
    if measured is not None:
        measured_hash = hashlib.sha256(measured).hexdigest()
        if polls and schedule_hash != measured_hash:
            raise ValueError("explicit movie schedule differs from the reference movie read trace")
        schedule_hash = measured_hash
    if pinned_polls and pinned_polls != schedule_hash:
        raise ValueError("movie schedule differs from the recording")
    baseline = watch.Baseline(ref / "stderr.log", args.from_tick, args.through_tick,
                              ignore_scene=args.ignore_scene, raw_from_index=0)
    if bound and (baseline.sha256 != bound["trace_sha256"] or
                  digest(ref / "verification.json") != bound["verification_sha256"]):
        raise ValueError("last-complete reference changed during preflight")
    trial = args.destination.absolute().resolve()
    if trial == ref or ref in trial.parents:
        raise ValueError("choose an independent, fresh destination for the new run")
    if source_writes and any(p.resolve() == trial or p.resolve() in trial.parents for p in source_writes):
        raise ValueError("choose a destination outside the source write cases")
    trial.mkdir(parents=True, exist_ok=False)
    if measured is not None and polls is None:
        polls = trial / "movie0-polls.txt"
        polls.write_bytes(measured)
    initial_profile = trial / "profile"
    shutil.copytree(card, initial_profile)
    run_profile = initial_profile
    if save_slot is not None:
        run_profile = trial / "written-profile"
        shutil.copytree(initial_profile, run_profile)
    if generated is not None:
        tape = trial / "segments-pad.txt"
        tape.write_text("".join(" ".join(map(str, row)) + "\n" for row in generated),
                        encoding="ascii")
        tape_hash = digest(tape)
    original = enemy_observation.strip_argv(original)
    cmd = [str(exe), *original[1:3], str(run_profile), *original[4:]]
    cmd[6] = str(tape)
    cmd[4] = str(limit)
    enemy_metadata = enemy_observation.prepare(getattr(args,"observe_enemies",None),limit,cmd)
    room_observer = r102_room_observation.prepare(getattr(args, "observe_r102_room", None), limit, cmd)
    environment = os.environ.copy()
    environment.pop("GODHAND_TRACE_NATIVE_ENEMIES",None)
    environment.pop("GODHAND_QA_CPU_FRONTIER", None)
    heap_origins = getattr(args, "heap_origins", False)
    environment.pop("GODHAND_QA_HEAP_ORIGINS", None)
    if heap_origins:
        environment["GODHAND_QA_HEAP_ORIGINS"] = "1"
    window_cadence = getattr(args, "window_cadence", False)
    cadence_from = getattr(args, "window_cadence_from_tick", None)
    cadence_through = getattr(args, "window_cadence_through_tick", None)
    if cadence_from is not None and (window_cadence or cadence_from < 1 or cadence_from > limit):
        raise ValueError("cadence start tick must be within the replay and excludes full cadence")
    if cadence_through is not None and (cadence_from is None or
            not cadence_from <= cadence_through <= limit):
        raise ValueError("invalid Windows cadence end tick")
    environment.pop("GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK", None)
    environment.pop("GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK", None)
    environment.pop("GODHAND_QA_CPU_WINDOW_CADENCE", None)
    if window_cadence:
        environment["GODHAND_QA_CPU_WINDOW_CADENCE"] = "1"
    if cadence_from is not None:
        environment["GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK"] = str(cadence_from)
    if cadence_through is not None:
        environment["GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK"] = str(cadence_through)
    variable = "GODHAND_QA_MOVIE0_POLL_SCHEDULE"
    environment.pop(variable, None)
    if polls:
        environment[variable] = str(polls)
    recorded = {"argv": cmd, "reference": str(ref), "baseline_sha256": baseline.sha256,
                "card_before": expected, "exe_sha256": receipt["executable_sha256"],
                "tape_sha256": tape_hash, "movie_poll_schedule": str(polls) if polls else None,
                "movie_poll_schedule_sha256": schedule_hash}
    environment.pop("GODHAND_QA_CPU_FAST_MOVIE_POLLS", None)
    if fast_movie:
        environment["GODHAND_QA_CPU_FAST_MOVIE_POLLS"] = "1"
        recorded["fast_movie_polls_requested"] = True
    recorded["through_tick"] = args.through_tick
    if bound is not None:
        recorded["comparison_bound"] = bound
    if enemy_metadata is not None:
        recorded["enemy_observation_requested"] = enemy_metadata
        environment["GODHAND_QA_CPU_FRONTIER"] = "1"
        recorded["native_frontier_requested"] = True
    if room_observer.request is not None:
        recorded["r102_room_observation_requested"] = room_observer.request
    if save_slot is not None:
        recorded["expected_save_slot"] = save_slot
    if written_source:
        recorded["written_card_source"] = written_source
    if generated is not None:
        recorded.update(segments=str(segments_path.resolve()),
                        segments_sha256=segments_hash,
                        segment_start_index=args.through_tick, segment_end_index=segment_end)
    if variant_tick is not None:
        recorded.update(reference_tape_sha256=reference_tape_hash, first_changed_input_tick=variant_tick)
    recorded["peripheral_input"] = peripheral.prepare(args, trial, environment, limit)
    # WAIT N runs inside GlobalTask before ticks advances to state N+1.
    # A changed frame sample V precedes that task (exclude WAIT V-1);
    # reset-tail peripheral poll P follows it (retain WAIT P-1).
    # Cut at the first actual changed input, not the comparison window.
    sound_exit_through = int(cmd[4])
    if variant_tick is not None:
        sound_exit_through = min(sound_exit_through, variant_tick - 1)
    if peripheral.first_changed_tick is not None:
        sound_exit_through = min(sound_exit_through, peripheral.first_changed_tick)
    sound_exit_metadata = sound_exit_schedule.prepare(
        ref, trial, launch, environment, through_tick=sound_exit_through, extend=True)
    recorded.update(sound_exit_metadata)
    if heap_origins:
        recorded["heap_origins_requested"] = True
    peripheral.apply_environment(environment)
    if window_cadence:
        recorded["window_cadence_requested"] = True
    if cadence_from is not None:
        recorded["window_cadence_from_tick_requested"] = cadence_from
    if cadence_through is not None:
        recorded["window_cadence_through_tick_requested"] = cadence_through
    # Test-process protection is applied after schedule/environment filtering.
    environment["GODHAND_TEST_VOLUME_PERCENT"] = "10"
    recorded["test_volume_percent"] = 10
    refresh_metadata = display_field.prepare(getattr(args, "qa_refresh_native", False),
        getattr(args, "qa_refresh_recorded", None), trial, cmd)
    recorded.update(refresh_metadata)
    (trial / "launch.json").write_text(json.dumps(recorded, indent=2) + "\n", encoding="utf-8")
    stderr = trial / "stderr.log"
    check = trial / "comparison.json"
    queued = time.perf_counter()
    with CpuPermit() as permit:
        permit_wait = time.perf_counter() - queued
        with replay_trace.new_log(stderr) as err, (trial / "stdout.log").open("xb") as out:
            peripheral.unchanged()
            child = permit.popen(cmd, env=environment, stdout=out, stderr=err)
            try:
                comparison = watch.observe(baseline, stderr, child=child,
                                           idle_timeout=args.idle_timeout, stop_on_difference=True)
            finally:
                if child.poll() is None:
                    child.terminate()
                    child.wait()
                peripheral.unchanged()
    comparison.update(baseline_sha256=baseline.sha256, child_exit=child.returncode)
    check.write_text(json.dumps(comparison, indent=2) + "\n", encoding="utf-8")
    if comparison["status"] != "matched":
        status = comparison["status"]
        if status == "pending":
            matches = comparison["matched"]
            raise ValueError(f"prefix comparison pending after {args.idle_timeout:g}s without new data "
                             f"({matches['raw']} input and {matches['state']} state samples matched), see {check}")
        raise ValueError(f"prefix comparison {status}, see {check}")
    status = child.returncode
    if status not in (0, 3, 4):
        raise ValueError(f"unexpected CPU exit {status}, see {stderr}")
    output_rows = []
    physical_rows = []
    cadence_reports = []
    cadence_tail_reports = []
    cadence_range_reports = []
    heap_rows = []
    heap_stops = []
    cleanup = {"status": "unreported"}
    order = watch.PairOrder()
    stop_records = []
    inventory = inventory_module.InventoryObserver()
    with stderr.open(encoding="utf-8") as stream:
        for line in stream:
            if not line.endswith('\n'):
                raise ValueError('incomplete final replay log line')
            if room_observer.request is not None:
                room_observer.feed(line)
            if line.startswith("Native game services cleanup failed ("):
                detail = re.fullmatch(r"Native game services cleanup failed \((-?\d+), detail (-?\d+) at ([0-9A-F]{8})\)\n", line)
                if not detail or "services" in cleanup or cleanup["status"] != "unreported":
                    raise ValueError("invalid game services cleanup diagnostic")
                cleanup["services"] = {"status": int(detail[1]), "detail": int(detail[2]),
                                       "address": detail[3]}
            elif line in ("CPU replay host cleanup failed\n", "CPU replay host cleanup complete\n"):
                result = "failed" if line.endswith("failed\n") else "complete"
                if cleanup["status"] != "unreported" or (result == "complete" and "services" in cleanup):
                    raise ValueError("conflicting host cleanup diagnostics")
                cleanup["status"] = result
            if heap_origins:
                if line.startswith("QA_TITLE_SOFT_RESET_STOP "):
                    heap_stops.append(json.loads(line.split(" ", 1)[1])["tick"])
                elif line.startswith(("QA_HEAP_LIVE ", "QA_HEAP_TOTAL ")):
                    if len(heap_stops) != 1:
                        raise ValueError("heap records require a single observed reset stop")
                    heap_rows.append(line.rstrip("\n"))
            if line.startswith("QA_NATIVE_STATE "):
                row = watch.state_record(line)
                order.accept('state', row['tick'])
                inventory.state(row)
                output_rows.append(row)
            elif line.startswith("QA_R200_APPLIED "):
                tick, sample = watch.raw_record(line)
                order.accept('raw', tick)
                inventory.raw(tick)
                stop_records.clear()
                physical_rows.append([tick - 1, *sample])
            elif order.pending is not None and line.startswith(
                    ("QA_PLAYER_FRAME_STOP ", "QA_ENEMY_STOP ", "QA_PLAYER_TAKE_REJECT ",
                     "QA_ENEMY_DAMAGE_STOP ", "QA_ENEMY_HIT_STATE ", "QA_ITEM_CONTACT_STOP ",
                     "QA_ROOM_SETUP_STOP ", "QA_SAVED_ITEM_SPAWN_STOP ")):
                tag, payload = line.split(" ", 1)
                stop_records.append((tag, json.loads(payload)))
            if line.startswith("QA_CPU_WINDOW_CADENCE "):
                cadence_reports.append(json.loads(line.split(" ", 1)[1]))
            if line.startswith("QA_CPU_WINDOW_CADENCE_RANGE "):
                cadence_range_reports.append(json.loads(line.split(" ", 1)[1]))
            if line.startswith("QA_CPU_WINDOW_CADENCE_TAIL "):
                cadence_tail_reports.append(json.loads(line.split(" ", 1)[1]))
            peripheral.observe(line, order.pending)
            inventory.line(line)
    if (len(physical_rows) != len(output_rows) or
            physical_rows != tape_rows[:len(physical_rows)] or
            any(s["tick"] != i for i, s in enumerate(output_rows, 1)) or
            not output_rows or order.pending is not None):
        raise ValueError("consumed input or simulation ticks differ from the original tape")
    if card_files(card) != expected or card_files(initial_profile) != expected:
        raise ValueError("the input card or its replay copy changed")
    if written_source and card_files(ref / "profile") != recorded_files:
        raise ValueError("recorded load's starting card changed during replay")
    summary = {"status": "verified-prefix", "compared": comparison["matched"],
               "terminal": output_rows[-1], "applied_samples": len(physical_rows),
               "host_cleanup": cleanup, "permit_wait_seconds": permit_wait,
               "exit": status, "seconds": comparison["elapsed_seconds"],
               "trace_sha256": digest(stderr), "comparison_sha256": digest(check)}
    summary["through_tick"] = args.through_tick
    if bound is not None:
        summary["comparison_bound"] = bound
    if written_source:
        summary["written_card_source"] = dict(written_source, input_card_files=len(expected),
                                              launch_sha256=digest(trial / "launch.json"))
    if save_slot is None:
        summary["card_files_unchanged"] = len(expected)
    else:
        summary["source_card_files_unchanged"] = len(expected)
        summary["slot_write"] = verify_written_slot(expected, run_profile, save_slot, output_rows)
    summary['inventory'] = inventory.finish()
    if heap_origins:
        if heap_stops != [output_rows[-1]["tick"]]:
            raise ValueError("missing terminal soft-reset heap snapshot")
        origins = summarize_heap_origins(heap_rows)
        path = trial / "heap-origins.json"
        path.write_text(json.dumps(origins, indent=2) + "\n", encoding="utf-8")
        summary["heap_origins"] = {"blocks": origins["blocks"], "bytes": origins["bytes"],
                                   "sha256": digest(path)}
    summary['peripheral_input'] = peripheral.verify()
    if window_cadence or cadence_from is not None:
        if len(cadence_reports) != 1:
            raise ValueError("the executable did not confirm the requested Windows cadence")
        pace = cadence_reports[0]
        measured_seconds, measured_ticks = pace["seconds"], pace["ticks"]
        if cadence_from is not None:
            if len(cadence_tail_reports) != 1:
                raise ValueError("the executable did not confirm the requested cadence tail")
            tail = cadence_tail_reports[0]
            if (tail["from_tick"] != cadence_from or
                    tail["paced_ticks"] != max(0, min(len(physical_rows), cadence_through or len(physical_rows)) - cadence_from + 1)):
                raise ValueError("incomplete Windows-cadence tail observation")
            measured_seconds, measured_ticks = tail["seconds"], tail["paced_ticks"]
            summary["window_cadence_tail"] = tail
        if ((pace["numerator"], pace["denominator"], pace["ticks"]) != (30000, 1001, len(physical_rows))
                or not math.isfinite(measured_seconds)
                or measured_seconds < (measured_ticks - 1) * pace["denominator"] / pace["numerator"]):
            raise ValueError("incomplete Windows-cadence observation")
        if cadence_through is not None:
            if len(cadence_range_reports) != 1:
                raise ValueError("the executable did not confirm the requested cadence range")
            bounded = cadence_range_reports[0]
            expected_first = cadence_from if measured_ticks else 0
            expected_last = min(len(physical_rows), cadence_through) if measured_ticks else 0
            if (bounded != dict(from_tick=cadence_from, through_tick=cadence_through,
                    first_paced_tick=expected_first, last_paced_tick=expected_last,
                    paced_ticks=measured_ticks, seconds=measured_seconds)
                    or measured_seconds < 0 or (not measured_ticks and measured_seconds != 0)):
                raise ValueError("incomplete Windows-cadence range observation")
            summary["window_cadence_range"] = bounded
        summary["window_cadence"] = pace
    if match_movie:
        if measured is None:
            summary["movie_read_timing"] = {"status": "not-recorded"}
        else:
            if movie0.recorded_movie_polls(stderr, verify_fast=fast_movie) != measured or digest(polls) != schedule_hash:
                raise ValueError("observed movie reads differ from the reference schedule")
            summary["movie_read_timing"] = {"status": "matched", "reads": len(measured.splitlines()),
                                            "schedule_sha256": schedule_hash}
            if fast_movie:
                summary["movie_read_timing"]["skipped_sleeps"] = int(measured.splitlines()[-1])
    if variant_tick is not None:
        summary["changed_input_reached"] = len(physical_rows) >= variant_tick
    matching_stops = [dict(tag=tag, **record) for tag, record in stop_records
                      if record.get("pc") == summary["terminal"]["frontier"]]
    if matching_stops:
        summary["terminal_source_stops"] = matching_stops
    # This runner permits a shorter prefix or an extended/variant route.
    # Every shared sound-exit context must still match the reference.
    summary.update(sound_exit_schedule.verify(trial, sound_exit_metadata, complete=False))
    summary.update(display_field.verify(trial, refresh_metadata))
    summary.update(enemy_observation.verify(stderr,enemy_metadata,summary["terminal"]["tick"]))
    summary.update(r102_room_observation.finalize(room_observer, summary["terminal"]["tick"]))
    (trial / "verification.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(f"{len(physical_rows)} samples, terminal {output_rows[-1]['frontier']}, exit {status}")


def summarize_heap_origins(lines):
    groups = {}
    pointers = set()
    total = None
    size_sum = 0
    for line in lines:
        if total is not None:
            raise ValueError("extra records after heap snapshot")
        if line.startswith("QA_HEAP_TOTAL "):
            match = re.fullmatch(r"QA_HEAP_TOTAL blocks=(\d+) bytes=(\d+) heap_used=(\d+)", line)
            if not match:
                raise ValueError("invalid heap total")
            total = tuple(map(int, match.groups()))
            continue
        head, *frames = line.split("\t")
        match = re.fullmatch(r"QA_HEAP_LIVE ([0-9a-fA-F]+) ([1-9]\d*)", head)
        if not match or any(not re.fullmatch(r"0x[0-9a-fA-F]+=.+", frame) for frame in frames):
            raise ValueError("invalid live heap record")
        pointer, size = int(match[1], 16), int(match[2])
        if not pointer or pointer in pointers:
            raise ValueError("invalid or duplicate live heap pointer")
        pointers.add(pointer)
        size_sum += size
        group = groups.setdefault(tuple(frames), {"frames": frames, "allocations": [], "bytes": 0})
        group["allocations"].append({"pointer": hex(pointer), "bytes": size})
        group["bytes"] += size
    if total != (len(pointers), size_sum, size_sum):
        raise ValueError("missing or inconsistent live heap total")
    return {"blocks": len(pointers), "bytes": size_sum, "call_stacks": list(groups.values())}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path, required=True)
    parser.add_argument("--check-reference", action="store_true",
                        help="check only existing card/input/trace/comparison evidence; print JSON, never launch or build")
    for name in ("receipt", "destination"):
        parser.add_argument("--" + name, type=Path)
    parser.add_argument("--executable", type=Path, help="override the executable kept beside the link receipt")
    parser.add_argument("--from-tick", type=int)
    through = parser.add_mutually_exclusive_group()
    through.add_argument("--through-tick", type=int)
    through.add_argument("--through-last-complete", action="store_true",
                         help="derive comparison end from the authenticated reference trace/verification")
    parser.add_argument("--tick-cap", type=int)
    parser.add_argument("--expect-save-slot", type=int, metavar="N",
                        help="require an actual write in slot 0..19 of a separate replay card")
    parser.add_argument("--profile-from-writes", type=Path, nargs=2, metavar=("RECORDED_WRITE", "FRESH_WRITE"),
                        help="reopen the fresh writer's actual card after checking both verified slot writes")
    parser.add_argument("--movie-polls", type=Path)
    parser.add_argument("--fast-movie-polls", action="store_true",
                        help="require and match recorded Movie0 reads without the CPU pacing sleeps")
    parser.add_argument("--match-movie-polls", action="store_true",
                        help="Replay and check this recording's measured Movie0 reads when present")
    parser.add_argument("--variant-tape", type=Path,
                        help="try alternative physical inputs after an unchanged comparison prefix")
    parser.add_argument("--segments", type=Path,
                        help='JSON object {"segments": [...]} replaces inputs after --through-tick; preserve prefix/tail. '
                             "Fields: frames, x/y (left stick), rx/ry, buttons, left/right "
                             "(triggers), connected; all values are integers, connected is 0 or 1. "
                             "Defaults neutral/connected. pulse_every "
                             "presses buttons on segment frames 0,N,2N. Cap defaults to segment end.")
    parser.add_argument("--peripheral-input-tape", type=Path,
                        help="explicit independent extra-poll tape; never inherited from the old launch")
    parser.add_argument("--peripheral-input-origin", choices=("ordinary-window", "authored-test"))
    parser.add_argument("--peripheral-input-source", type=Path,
                        help="ordinary-window process.json authenticating its observed extra polls")
    refresh = parser.add_mutually_exclusive_group()
    refresh.add_argument("--qa-refresh-native", action="store_true",
                         help="explicit NEW local desktop DWM measurement at each real field-latch call; no window")
    refresh.add_argument("--qa-refresh-recorded", type=Path,
                         help="explicit observed DWM sample tape; never inferred/inherited from historical pad input")
    parser.add_argument("--observe-enemies",nargs=2,type=int,metavar=("FIRST_TICK","LAST_TICK"),
                        help="read-only post-tick enemy roster window; default disabled")
    parser.add_argument("--observe-r102-room", nargs=2, type=int, metavar=("FIRST_TICK", "LAST_TICK"),
                        help="record R102 defeat count, door, saved deaths and AT0F after each tick in range")
    parser.add_argument("--ignore-scene", action="store_true")
    parser.add_argument("--idle-timeout", type=float, default=DEFAULT_IDLE_TIMEOUT)
    parser.add_argument("--heap-origins", action="store_true",
                        help="capture live native allocations at a soft-reset stop and check their total")
    cadence = parser.add_mutually_exclusive_group()
    cadence.add_argument("--window-cadence", action="store_true",
                        help="pace CPU ticks at the ordinary Windows frame rate for real audio callbacks")
    parser.add_argument("--window-cadence-through-tick", type=int,
                        help="inclusive last paced tick; requires --window-cadence-from-tick")
    cadence.add_argument("--window-cadence-from-tick", type=int,
                         help="run fast before this 1-based tick, then pace at the Windows frame rate")
    args = parser.parse_args()
    if args.check_reference:
        supplied = {value.split("=", 1)[0] for value in sys.argv[1:] if value.startswith("--")}
        if supplied - {"--reference", "--check-reference"}:
            parser.error("--check-reference accepts only --reference; replay options do not apply")
        try:
            print(json.dumps(check_reference(args.reference), indent=2))
        except (OSError, ValueError, KeyError) as error:
            parser.exit(1, f"{error}\n")
        return
    if (args.receipt is None or args.destination is None or args.from_tick is None or
            (args.through_tick is None and not args.through_last_complete)):
        parser.error("replay requires --receipt, --destination, --from-tick and a through-tick mode")
    if args.tick_cap is not None and args.through_tick is not None and args.tick_cap < args.through_tick:
        parser.error("tick cap must cover the comparison window")
    try:
        replay(args)
    except (OSError, ValueError, KeyError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
