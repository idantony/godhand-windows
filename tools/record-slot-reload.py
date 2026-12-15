"""Record a title reload from a verified CPU writer, then replay every sample independently.

The destination must be new. Use its proof/ as a short replay reference only after
reload.json exists. A saved-and-reloaded route does not prove uninterrupted play.
"""
import argparse
import importlib.util
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time


def sibling(name):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(name + ".py"))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


cpu = sibling("replay-startup-cpu-case")
cards = sibling("check-ordinary-save-reload")
watch = cpu.watch


def require(ok, message):
    if not ok:
        raise ValueError(message)


def read(path):
    return json.loads(path.read_bytes(), object_pairs_hook=watch.CORE.unique_object,
                      parse_constant=watch.CORE.invalid_constant)


def write(path, data):
    with path.open("x", encoding="utf-8") as stream:
        json.dump(data, stream, indent=2)
        stream.write("\n")


def check_slot(directory, write_info, slot, room):
    require(write_info["slot"] == slot and write_info["header_room"] == write_info["target_room"] == room,
            "wrong written slot or destination room")
    # The mask reports presence, not the cursor. Require a unique loadable destination.
    for i in range(20):
        name = f"BASLUS-21503GODHD{i:03d}"
        record = directory / name / name
        if i != slot and record.exists():
            other = cards.record_info(record.read_bytes())
            require(other["target_room"] != room, f"ambiguous destination in slot {i}")


def check_trace(directory, samples, slot, room, hp):
    """Validate a first observation without manufacturing a verified-prefix receipt."""
    trace = directory / "stderr.log"
    baseline = watch.Baseline(trace)
    ticks = len(samples)
    require(baseline.end == ticks, "incomplete or overlong baseline")
    cleanup = []
    with trace.open(encoding="utf-8") as stream:
        for line in stream:
            require(line.endswith("\n"), "truncated CPU trace")
            if line.startswith(("CPU replay host cleanup", "Native game services cleanup failed")):
                cleanup.append(line.strip())
    require(cleanup == ["CPU replay host cleanup complete"], "missing or failed CPU cleanup")
    first = baseline.states[1][0]
    title = first["room"]
    require(title != room and first["state"] == 0 and first["title"][0] == 0
            and first["card"] == [0] * 5, "not a cold startup")
    saw_menu = False
    phases = []
    entered = active = None
    for tick, sample in enumerate(samples, 1):
        row = baseline.states[tick][0]
        require(baseline.raw[tick][0] == sample[1:], f"physical input mismatch at {tick}")
        require(row["phase"] == 0 and row["frontier"] == "00000000", f"incomplete state at {tick}")
        mode, phase, mask = row["card"][2:]
        if mode == 0:
            require(not phases and not phase, "load reset")
            saw_menu |= row["state"] == 4 and row["title"][:3] == [1, 3, 2]
        else:
            require(saw_menu and mode == 1 and type(phase) is int and 1 <= phase <= 5,
                    "missing title menu or invalid load phase")
            if not phases or phases[-1] != phase:
                require(phase == len(phases) + 1, "out-of-order title load")
                phases.append(phase)
            if phase >= 3:
                require(type(mask) is int and mask & (1 << slot), "slot absent during load")
        if row["room"] != title or entered:
            require(row["room"] == room and phase == 5, "not a direct load of the expected room")
            entered = entered or tick
            if row["state"] == 4 and not active:
                require(row["player"][0] == hp, "unexpected entry HP")
                active = tick
    require(active and row["state"] == 4 and row["player"][0] == hp, "missing active room or wrong HP")
    return dict(terminal=row, trace_sha256=baseline.sha256, room_tick=entered, active_tick=active,
                load_phases=phases, host_cleanup={"status": "complete"})


def check_exit(directory, ticks, room):
    report = read(directory / "stdout.log")
    require(report["ticks"] == ticks and report["game_state"] == 4 and int(report["room"], 16) == room
            and report["frontier"] == "00000000" and report["phase"] == 0, "unexpected CPU stop")


def record(args):
    writer, root, receipt = (path.resolve() for path in (args.writer, args.destination, args.receipt))
    require(not root.exists() and not root.is_relative_to(writer), "destination must be new and outside writer")
    n = args.ticks
    require(0 <= args.slot < 20 and 0 < args.room <= 0xffff and args.hp > 0
            and 0 <= args.sound_through_tick <= n and 1 <= n <= 100000, "invalid slot, room, HP or ticks")
    launch_hash = cpu.digest(writer / "launch.json")
    info, source, writer_hash = cpu.certified_write(writer)
    check_slot(source, info, args.slot, args.room)
    original = cpu.check_reference(writer)
    launch = cpu.recorded_launch(writer)
    argv = launch["argv"]
    comparison = original["recorded_comparison"]
    require(original["completed_trace"]["verification_sha256"] == writer_hash and
            original["host_cleanup"] == {"status": "complete"} and comparison["from_tick"] == 1 and
            comparison["raw_from_index"] == 0 and comparison["through_tick"] >= n and
            comparison["selected_fields"] == "all JSON fields" and not comparison["explicitly_ignored_fields"]
            and launch["expected_save_slot"] == args.slot, "writer lacks a verified complete input prefix")
    receipt = receipt / "receipt.json" if receipt.is_dir() else receipt
    receipt_hash = cpu.digest(receipt)
    build = read(receipt)
    exe = cpu.require_private_cpu_executable(receipt.parent / Path(build["archived_executable"]).name)
    require(build["target"] == "startup-cpu-qa" and build["report_fresh"] is True and build["returncode"] == 0
            and cpu.digest(exe) == build["executable_sha256"] == launch["exe_sha256"],
            "writer and archived CPU executable receipt disagree")
    tape_source = Path(argv[6])
    prefix = b"".join(tape_source.read_bytes().splitlines(keepends=True)[:n])
    samples = cpu.parse_tape(prefix.decode("ascii"))
    require(len(samples) == n, "expected one physical sample per line in writer prefix")
    schedule = writer / "movie0-polls.txt"
    movie_hash = launch["movie_poll_schedule_sha256"]
    require(Path(launch["movie_poll_schedule"]).resolve() == schedule.resolve() and
            cpu.digest(schedule) == movie_hash and
            cpu.movie0.recorded_movie_polls(writer / "stderr.log") == schedule.read_bytes(),
            "writer movie polls missing or altered")
    trial, proof = root / "baseline", root / "proof"
    profile, tape, polls = trial / "profile", trial / "title.txt", trial / schedule.name
    command = [str(exe), *argv[1:3], str(profile), str(n), "--raw-r200-tape", str(tape)]
    window = [args.observe_from, n] if args.observe_from is not None else None
    observer = cpu.enemy_observation.prepare(window, n, command)
    root.mkdir(parents=True)
    trial.mkdir()
    expected = info["profile_after"]
    shutil.copytree(source, profile)
    shutil.copyfile(schedule, polls)
    tape.write_bytes(prefix)
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith("GODHAND_") or k == "GODHAND_WORK_ROOT"}
    env.update(GODHAND_TEST_VOLUME_PERCENT="10", GODHAND_TRACE_NATIVE_INPUT="1")
    first_env = dict(env, GODHAND_QA_MOVIE0_POLL_SCHEDULE=str(polls))
    if observer:
        first_env["GODHAND_QA_CPU_FRONTIER"] = "1"
    sound = cpu.sound_exit_schedule.prepare(writer, trial, launch, first_env,
                                            through_tick=args.sound_through_tick, extend=True)
    meta = dict(argv=command, card_before=expected, tape_sha256=cpu.digest(tape), writer=str(writer),
                writer_sha256=writer_hash, writer_slot=args.slot, exe_sha256=launch["exe_sha256"],
                receipt_sha256=receipt_hash, writer_launch_sha256=launch_hash, movie_poll_schedule=str(polls),
                movie_poll_schedule_sha256=movie_hash, test_volume_percent=10,
                sound_through_tick=args.sound_through_tick, **sound)
    write(trial / "launch.json", meta)
    pins = {writer / "verification.json": writer_hash, writer / "stderr.log": original["completed_trace"]["trace_sha256"],
            writer / "launch.json": launch_hash, tape_source: launch["tape_sha256"],
            receipt: meta["receipt_sha256"], exe: meta["exe_sha256"], schedule: movie_hash, polls: movie_hash,
            trial / "launch.json": cpu.digest(trial / "launch.json"), tape: meta["tape_sha256"]}
    if sound:
        pins[Path(sound["sound_exit_schedule"])] = sound["sound_exit_schedule_sha256"]

    def unchanged():
        for path, sha in pins.items():
            require(cpu.digest(path) == sha, f"changed input: {path}")
        for card in (source, profile):
            require(cards.disk_manifest(card, cards.proof.Inputs()) == expected, "card changed")

    with cpu.CpuPermit() as permit, (trial / "stdout.log").open("xb") as out, (trial / "stderr.log").open("xb") as err:
        unchanged()
        start = time.perf_counter()
        child = permit.popen(command, env=first_env, stdout=out, stderr=err)
        status = child.wait()
        seconds = time.perf_counter() - start
    require(status in (0, 3), f"cold CPU exit {status}")
    check_exit(trial, n, args.room)
    trace = trial / "stderr.log"
    cold = check_trace(trial, samples, args.slot, args.room, args.hp)
    pins[trace] = cold["trace_sha256"]
    unchanged()
    require(cpu.movie0.recorded_movie_polls(trace, verify_fast=False) == polls.read_bytes(), "movie reads differ")
    cold.update(cpu.sound_exit_schedule.verify(trial, sound, complete=False))
    cold.update(cpu.enemy_observation.verify(trace, observer, n))
    cold.update(scope="cold observation only; comparison pending", exit=status, seconds=seconds,
                slot=args.slot, writer_sha256=writer_hash, files=len(expected))
    write(trial / "cold.json", cold)
    pins[trial / "cold.json"] = cpu.digest(trial / "cold.json")

    # The normal runner takes its own CPU permit, after the first one is released.
    verify = [sys.executable, "-B", str(Path(cpu.__file__).resolve()), "--reference", str(trial),
              "--receipt", str(receipt), "--destination", str(proof), "--from-tick", "1",
              "--through-tick", str(n), "--tick-cap", str(n), "--match-movie-polls"]
    if window:
        verify.extend(["--observe-enemies", *map(str, window)])
    subprocess.run(verify, env=env, check=True)
    check_exit(proof, n, args.room)
    checked = cpu.check_reference(proof)
    matched = checked["recorded_comparison"]
    require(matched == dict(from_tick=1, through_tick=n, raw_from_index=0, matched={"raw": n, "state": n},
                            selected_fields="all JSON fields", explicitly_ignored_fields=[])
            and checked["terminal"] == cold["terminal"] and checked["host_cleanup"] == {"status": "complete"}
            and read(proof / "comparison.json")["baseline_sha256"] == cold["trace_sha256"]
            and checked["input"]["sha256"] == meta["tape_sha256"]
            and checked["recorded_executable_sha256"] == meta["exe_sha256"]
            and checked["schedules"]["movie_poll_schedule"]["sha256"] == movie_hash
            and cpu.card_files(proof / "profile") == expected, "second run was not a strict full match")
    unchanged()
    result = dict(status="verified-slot-reload", writer_sha256=writer_hash, room=args.room, slot=args.slot,
                  ticks=n, hp=args.hp, baseline=str(trial), reference=str(proof),
                  cold_sha256=pins[trial / "cold.json"], proof_sha256=checked["completed_trace"]["verification_sha256"])
    write(root / "reload.json", result)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("writer", "receipt", "destination"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--room", type=lambda s: int(s, 0), required=True, help="expected saved destination")
    parser.add_argument("--slot", type=int, required=True, help="written slot index (0..19)")
    parser.add_argument("--ticks", type=int, required=True, help="number of original physical samples to replay")
    parser.add_argument("--hp", type=int, required=True, help="required entry and final HP")
    parser.add_argument("--sound-through-tick", type=int, required=True, help="pin writer sound waits before this tick")
    parser.add_argument("--observe-from", type=int, help="optional first tick of read-only enemy observations")
    args = parser.parse_args()
    try:
        print(json.dumps(record(args), indent=2))
    except (OSError, ValueError, KeyError, TypeError, IndexError, subprocess.CalledProcessError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
