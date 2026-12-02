"""Run an existing physical-pad CPU replay against a pinned Windows build."""
import argparse
import hashlib
import importlib.util
import json
import os
import re
from pathlib import Path
import shutil
import subprocess

WATCH = Path(__file__).with_name("watch-replay-prefix.py")
SPEC = importlib.util.spec_from_file_location("live_replay_prefix", WATCH)
watch = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(watch)
INVENTORY_SPEC = importlib.util.spec_from_file_location(
    'replay_inventory', Path(__file__).with_name('replay_inventory.py'))
inventory_module = importlib.util.module_from_spec(INVENTORY_SPEC)
INVENTORY_SPEC.loader.exec_module(inventory_module)


def digest(path):
    result = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            result.update(chunk)
    return result.hexdigest()


def card_files(directory):
    return {path.relative_to(directory).as_posix(): digest(path)
            for path in directory.rglob("*") if path.is_file()}


def tape_samples(path):
    # fscanf consumes whitespace-separated decimal fields, not physical lines.
    tokens = path.read_text(encoding="ascii").split()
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


def replay(args):
    if not args.idle_timeout > 0:
        raise ValueError("positive idle timeout required")
    ref = args.reference.resolve()
    launch = json.loads((ref / "launch.json").read_bytes())
    original = launch.get("argv", launch.get("command"))
    if not original or len(original) < 7 or original[5] != "--raw-r200-tape":
        raise ValueError("expected startup CPU arguments with a physical-pad tape")
    receipt = json.loads(args.receipt.read_bytes())
    if args.executable is None:
        saved = receipt.get("archived_executable")
        if not saved or not Path(saved).name:
            raise ValueError("this receipt has no archived executable; supply --executable")
        exe = (args.receipt.resolve().parent / Path(saved).name).resolve()
    else:
        exe = args.executable.resolve()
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
    tape = Path(original[6])
    tape_hash = digest(tape)
    tape_rows = tape_samples(tape)
    if launch.get("tape_sha256", tape_hash) != tape_hash:
        raise ValueError("physical input tape has changed since the recording")
    reference_tape_hash = tape_hash
    variant_tick = None
    variant_path = getattr(args, "variant_tape", None)
    if variant_path is not None:
        tape = variant_path.resolve()
        variant = tape_samples(tape)
        variant_tick = next((i for i, (a, b) in enumerate(zip(tape_rows, variant), 1) if a != b), None)
        if variant_tick is None and len(variant) != len(tape_rows):
            variant_tick = min(len(variant), len(tape_rows)) + 1
        if variant_tick is None or variant_tick <= args.through_tick:
            raise ValueError("variant must first change an input after the compared prefix")
        tape_rows = variant
        tape_hash = digest(tape)
    polls = args.movie_polls
    pinned_polls = launch.get("movie_poll_schedule_sha256")
    if polls is None and pinned_polls:
        if not launch.get("movie_poll_schedule"):
            raise ValueError("this recording pins a movie schedule; supply its file with --movie-polls")
        polls = Path(launch["movie_poll_schedule"])
    polls = polls.resolve() if polls else None
    schedule_hash = digest(polls) if polls else None
    if pinned_polls and pinned_polls != schedule_hash:
        raise ValueError("movie schedule differs from the recording")
    baseline = watch.Baseline(ref / "stderr.log", args.from_tick, args.through_tick,
                              ignore_scene=args.ignore_scene, raw_from_index=0)
    trial = args.destination.resolve()
    if trial == ref or ref in trial.parents:
        raise ValueError("choose an independent, fresh destination for the new run")
    trial.mkdir(parents=True, exist_ok=False)
    shutil.copytree(card, trial / "profile")
    cmd = [str(exe), *original[1:3], str(trial / "profile"), *original[4:]]
    cmd[6] = str(tape)
    if args.tick_cap is not None:
        cmd[4] = str(args.tick_cap)
    environment = os.environ.copy()
    variable = "GODHAND_QA_MOVIE0_POLL_SCHEDULE"
    environment.pop(variable, None)
    if polls:
        environment[variable] = str(polls)
    recorded = {"argv": cmd, "reference": str(ref), "baseline_sha256": baseline.sha256,
                "card_before": expected, "exe_sha256": receipt["executable_sha256"],
                "tape_sha256": tape_hash, "movie_poll_schedule": str(polls) if polls else None,
                "movie_poll_schedule_sha256": schedule_hash}
    if variant_tick is not None:
        recorded.update(reference_tape_sha256=reference_tape_hash, first_changed_input_tick=variant_tick)
    (trial / "launch.json").write_text(json.dumps(recorded, indent=2) + "\n", encoding="utf-8")
    stderr = trial / "stderr.log"
    check = trial / "comparison.json"
    with stderr.open("xb") as err, (trial / "stdout.log").open("xb") as out:
        child = subprocess.Popen(cmd, env=environment, stdout=out, stderr=err)
        try:
            comparison = watch.observe(baseline, stderr, child=child,
                                       idle_timeout=args.idle_timeout, stop_on_difference=True)
        finally:
            if child.poll() is None:
                child.terminate()
                child.wait()
    comparison.update(baseline_sha256=baseline.sha256, child_exit=child.returncode)
    check.write_text(json.dumps(comparison, indent=2) + "\n", encoding="utf-8")
    if comparison["status"] != "matched":
        raise ValueError(f"prefix comparison {comparison['status']}, see {check}")
    status = child.returncode
    if status not in (0, 3, 4):
        raise ValueError(f"unexpected CPU exit {status}, see {stderr}")
    output_rows = []
    physical_rows = []
    order = watch.PairOrder()
    stop_records = []
    inventory = inventory_module.InventoryObserver()
    with stderr.open(encoding="utf-8") as stream:
        for line in stream:
            if not line.endswith('\n'):
                raise ValueError('incomplete final replay log line')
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
                     "QA_ENEMY_DAMAGE_STOP ", "QA_ENEMY_HIT_STATE ", "QA_ITEM_CONTACT_STOP ")):
                tag, payload = line.split(" ", 1)
                stop_records.append((tag, json.loads(payload)))
            inventory.line(line)
    if (len(physical_rows) != len(output_rows) or
            physical_rows != tape_rows[:len(physical_rows)] or
            any(s["tick"] != i for i, s in enumerate(output_rows, 1)) or
            not output_rows or order.pending is not None):
        raise ValueError("consumed input or simulation ticks differ from the original tape")
    if card_files(card) != expected or card_files(trial / "profile") != expected:
        raise ValueError("the input card or its replay copy changed")
    summary = {"status": "verified-prefix", "compared": comparison["matched"],
               "terminal": output_rows[-1], "applied_samples": len(physical_rows),
               "exit": status, "seconds": comparison["elapsed_seconds"],
               "trace_sha256": digest(stderr), "comparison_sha256": digest(check),
               "card_files_unchanged": len(expected)}
    summary['inventory'] = inventory.finish()
    if variant_tick is not None:
        summary["changed_input_reached"] = len(physical_rows) >= variant_tick
    matching_stops = [dict(tag=tag, **record) for tag, record in stop_records
                      if record.get("pc") == summary["terminal"]["frontier"]]
    if matching_stops:
        summary["terminal_source_stops"] = matching_stops
    (trial / "verification.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(f"{len(physical_rows)} samples, terminal {output_rows[-1]['frontier']}, exit {status}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("reference", "receipt", "destination"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--executable", type=Path, help="override the executable kept beside the link receipt")
    parser.add_argument("--from-tick", type=int, required=True)
    parser.add_argument("--through-tick", type=int, required=True)
    parser.add_argument("--tick-cap", type=int)
    parser.add_argument("--movie-polls", type=Path)
    parser.add_argument("--variant-tape", type=Path,
                        help="try alternative physical inputs after an unchanged comparison prefix")
    parser.add_argument("--ignore-scene", action="store_true")
    parser.add_argument("--idle-timeout", type=float, default=90)
    args = parser.parse_args()
    if args.tick_cap is not None and args.tick_cap < args.through_tick:
        parser.error("tick cap must cover the comparison window")
    try:
        replay(args)
    except (OSError, ValueError, KeyError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
