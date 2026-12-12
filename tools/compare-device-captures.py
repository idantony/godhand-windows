"""Compare two measured Direct3D replays and the pixels of every captured scene."""

import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import re
from types import SimpleNamespace


def sibling(name):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(name + ".py"))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


capture = sibling("export-startup-capture")
watch = sibling("watch-replay-prefix")
audio = sibling("sound_exit_schedule")
INPUT_HASHES = ("iso_sha256", "ffmpeg_sha256", "tape_sha256", "movie_poll_schedule_sha256",
                "sound_exit_schedule_sha256")


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def sha256_value(value):
    return isinstance(value, str) and re.fullmatch(r"[0-9a-f]{64}", value) is not None


def draw_intervals(proof):
    draw = proof.get("draw_skip")
    if draw is None:
        return []
    return [[row["first"], row["end_exclusive"]] for row in draw.get("intervals", [draw])]


def read_case(directory, *, baseline, same_draw_plan=False):
    proof = json.loads((directory / "verification.json").read_bytes())
    launch = json.loads((directory / "launch.json").read_bytes())
    kind = proof["status"]
    full = kind == "verified-device-replay"
    require(full or ((not baseline or same_draw_plan) and kind == "verified-device-tail-replay"),
            "baseline must be a full device replay and candidate must be verified")
    require(full == ("draw_skip" not in proof), "draw scope disagrees with the receipt")
    require(launch["timing_mode"] == "measured-cpu", "expected measured media timing")
    inputs = {key: launch[key] for key in INPUT_HASHES}
    require(all(sha256_value(v) for v in inputs.values()), "missing or malformed input hash")
    card = launch["profile_before"]
    require(isinstance(card, dict) and card and all(sha256_value(v) for v in card.values()),
            "missing or malformed initial card hashes")
    require(digest(directory / "movie0-polls.txt") == inputs["movie_poll_schedule_sha256"],
            "movie0-polls.txt differs from the launch record")
    inputs["audio_release_schedule"] = audio.release_schedule(directory / "sound-exit-waits.txt",
                                                             inputs.pop("sound_exit_schedule_sha256"))
    inputs["profile_before"] = card

    count = proof["raw_samples"]
    require(type(count) is int and 0 < count == proof["compared_gameplay_states"]
            == proof["terminal"]["tick"] and proof["scene_offset"] == 0,
            "device receipt must cover every input and game state from the start")
    reader = capture.DeviceReplayReader(proof,directory)
    # Reuse the same verified immutable log for evidence, counters and exact
    # raw/state comparison. Every pixel read still validates its file/hash.
    lines = reader.lines

    captures, counters, waits = [], [], []
    sound_end = None
    raw_count = state_count = 0
    final_state_line = None
    raw_rows, state_rows = {}, {}
    order = watch.PairOrder()
    for number,line in enumerate(lines,1):
        if line.startswith("NATIVE_INPUT "):
            row = json.loads(line.split(" ", 1)[1])
            counter = row["scene_presents"]
            require(row["tick"] == len(counters) + 1 and type(counter) is int and counter >= 0,
                    "missing or invalid native presentation counter")
            counters.append(counter)
        elif line.startswith("QA_R200_APPLIED "):
            raw_count += 1
            tick,sample = watch.raw_record(line)
            require(line.endswith('\n') and tick == raw_count and tick <= count,'raw sequence differs from complete verified range')
            order.accept('raw',tick)
            raw_rows[tick] = (sample,number)
        elif line.startswith("QA_NATIVE_STATE "):
            state_count += 1
            row = watch.state_record(line)
            require(line.endswith('\n') and row['tick'] == state_count and state_count <= count,'state sequence differs from complete verified range')
            order.accept('state',row['tick'])
            state_rows[row['tick']] = (row,number)
            final_state_line = line
        elif line.startswith("QA_SOUND_EXIT_TAPE_ERROR"):
            raise ValueError("audio exit tape rejected by host")
        elif line.startswith("QA_SOUND_EXIT_WAIT "):
            require(line.endswith('\n') and sound_end is None, "truncated or late audio wait")
            row = json.loads(line.split(" ", 1)[1], object_pairs_hook=audio._unique)
            wait = audio._validate(tuple(row[key] for key in audio.FIELDS))
            require(type(row["raw_ready"]) is int and row["raw_ready"] == int(bool(wait[6]) and wait[7] == 0)
                    and type(row.get("accepted", 1)) is int and row.get("accepted", 1) == 1, "invalid audio readiness witness")
            require(not waits or (wait[0] > waits[-1][0] and wait[1] >= waits[-1][1]), "audio waits out of order")
            waits.append(wait)
        elif line.startswith("QA_SOUND_EXIT_TAPE_END "):
            require(line.endswith('\n') and sound_end is None, "duplicate or truncated audio completion")
            sound_end = json.loads(line.split(" ", 1)[1], object_pairs_hook=audio._unique)
            require(all(type(sound_end.get(k)) is int and sound_end[k] >= 0 for k in
                        ("enabled", "expected", "matched", "extra", "complete", "extend"))
                    and sound_end["complete"] == 1, "invalid audio completion")
        elif line.startswith("QA_CAPTURE_PRESENTED "):
            captures.append(int(line.removeprefix("QA_CAPTURE_PRESENTED ")))
    require(len(counters) == raw_count == state_count == count, "trace length differs from the verified range")
    require(watch.state_record(final_state_line) == proof["terminal"], "terminal state differs from its receipt")
    # NATIVE_INPUT may precede the final Present in the same host update.
    require(proof["scene_frames_presented"] > 0 and proof["scene_frames_presented"] - counters[-1] in (0, 1),
            "terminal presentation count differs from the trace")
    require(captures and captures == proof["captured_presentations"], "actual presented captures differ")
    require(len(proof["capture_files"]) == 2 * len(captures), "expected both capture planes for every scene")
    require(order.pending is None,'final state lacks its raw pair')
    visible_waits = audio.visible(waits)
    planned = inputs["audio_release_schedule"]
    require(visible_waits[:len(planned)] == planned and
            (launch.get("sound_exit_extend") or len(waits) == len(planned)), "actual audio release schedule differs")
    audio._consumed(sound_end, launch, len(planned), len(waits) - len(planned))
    inputs["actual_audio_release_schedule"] = visible_waits
    baseline_rows = SimpleNamespace(start=1,end=count,raw_start=1,fields=(),ignore_scene=False,
                                    raw=raw_rows,states=state_rows)
    return proof, inputs, counters, reader, baseline_rows


def compare(baseline_dir, candidate_dir, *, same_draw_plan=False):
    baseline, candidate = Path(baseline_dir).resolve(), Path(candidate_dir).resolve()
    require(baseline != candidate, "choose two separate replay directories")
    left, left_inputs, left_counts, left_reader, left_rows = read_case(baseline, baseline=True, same_draw_plan=same_draw_plan)
    right, right_inputs, right_counts, right_reader, _ = read_case(candidate, baseline=False)
    if same_draw_plan:
        require(left["status"] == right["status"] == "verified-device-tail-replay",
                "same-draw-plan requires two verified device tail replays")
        plan = draw_intervals(left)
        require(plan == draw_intervals(right), "draw skip intervals differ")
    for key, value in left_inputs.items():
        require(right_inputs[key] == value, f"replay input differs: {key}")
    require(left["raw_samples"] == right["raw_samples"], "verified input ranges differ")
    scenes = left["captured_presentations"]
    require(scenes == right["captured_presentations"], "captured scene sequences differ")
    if same_draw_plan or right["status"] == "verified-device-replay":
        require(left_counts == right_counts and left["scene_frames_presented"] == right["scene_frames_presented"],
                "replay presentation counters differ at an input tick or terminal")
    comparison = watch.Comparison(left_rows)
    content = right_reader.trace_bytes
    # The incremental checker slices its pending buffer per line. Bound that
    # buffer even when the verified recording is already fully in memory.
    for offset in range(0,len(content),64*1024):
        comparison.feed(content[offset:offset+64*1024])
        if comparison.outcome:
            break
    match = comparison.report(final=True)
    pairs = left["raw_samples"]
    require(match["status"] == "matched" and match["matched"] == {"raw": pairs, "state": pairs},
            f"raw input or game state differs: {match.get('first_difference', match['status'])}")

    for scene in scenes:
        for layer in ("world", "composite"):
            _, original = left_reader.capture(layer,scene)
            _, current = right_reader.capture(layer,scene)
            if original != current:
                index = next(i for i, (a, b) in enumerate(zip(original, current)) if a != b)
                x, y = (index // 4) % capture.WIDTH, (index // 4) // capture.WIDTH
                raise ValueError(f"pixel mismatch at scene {scene}, {layer}, ({x}, {y}), channel {'RGBA'[index % 4]}")
    ranges = [dict(status=proof["status"], input_ticks=[1, proof["raw_samples"]],
                   terminal_scene=proof["terminal"]["scene"], actual_presentations=proof["scene_frames_presented"],
                   captured_scenes=proof["captured_presentations"], draw_skip_intervals=draw_intervals(proof))
              for proof in (left, right)]
    return dict(status="matched", comparison_mode="same-draw-plan" if same_draw_plan else "full-baseline",
                replay_scopes=ranges, pixel_scope="captured world/composite planes only; no claim about undrawn or uncaptured frames",
                audio_scope="actual game-visible exit wait/release schedule; not waveform or physical voice equivalence", input_state_pairs=pairs, captured_scenes=scenes,
                verified_planes=2 * len(scenes), candidate_scope=right["status"],
                scene_presentations=[left["scene_frames_presented"], right["scene_frames_presented"]],
                receipt_sha256=[digest(path / "verification.json") for path in (baseline, candidate)])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path, help="verified full-draw device replay")
    parser.add_argument("candidate", type=Path, help="verified full-draw or accelerated device replay")
    parser.add_argument("--same-draw-plan", action="store_true", help="explicitly compare two authenticated tail replays with identical draw omissions and per-tick Present counters")
    parser.add_argument("--output", type=Path, help="write JSON to a fresh path")
    args = parser.parse_args()
    try:
        result = compare(args.baseline, args.candidate, same_draw_plan=args.same_draw_plan)
        if args.output:
            with args.output.open("x", encoding="utf8") as out:
                json.dump(result, out, indent=2)
                out.write("\n")
        print(json.dumps(result))
    except (KeyError, TypeError, ValueError, OSError) as error:
        parser.exit(1, f"Device comparison failed: {error}\n")


if __name__ == "__main__":
    main()
