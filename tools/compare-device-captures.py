"""Compare two measured Direct3D replays and the pixels of every captured scene."""

import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import re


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


def read_case(directory, *, baseline):
    proof = json.loads((directory / "verification.json").read_bytes())
    launch = json.loads((directory / "launch.json").read_bytes())
    kind = proof["status"]
    full = kind == "verified-device-replay"
    require(full or (not baseline and kind == "verified-device-tail-replay"),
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
    trace = directory / "stderr.log"
    require(digest(trace) == proof["trace_sha256"], "device trace differs from its receipt")
    if not full:
        capture.verify_tail_receipt(proof, directory)

    captures, counters = [], []
    raw_count = state_count = 0
    final_state_line = None
    with trace.open(encoding="utf8") as stream:
        for line in stream:
            if line.startswith("NATIVE_INPUT "):
                row = json.loads(line.split(" ", 1)[1])
                counter = row["scene_presents"]
                require(row["tick"] == len(counters) + 1 and type(counter) is int and counter >= 0,
                        "missing or invalid native presentation counter")
                counters.append(counter)
            elif line.startswith("QA_R200_APPLIED "):
                raw_count += 1
            elif line.startswith("QA_NATIVE_STATE "):
                state_count += 1
                final_state_line = line
            elif line.startswith("QA_CAPTURE_PRESENTED "):
                captures.append(int(line.removeprefix("QA_CAPTURE_PRESENTED ")))
    require(len(counters) == raw_count == state_count == count, "trace length differs from the verified range")
    require(watch.state_record(final_state_line) == proof["terminal"], "terminal state differs from its receipt")
    # NATIVE_INPUT may precede the final Present in the same host update.
    require(proof["scene_frames_presented"] > 0 and proof["scene_frames_presented"] - counters[-1] in (0, 1),
            "terminal presentation count differs from the trace")
    require(captures and captures == proof["captured_presentations"], "actual presented captures differ")
    require(len(proof["capture_files"]) == 2 * len(captures), "expected both capture planes for every scene")
    return proof, inputs, counters


def compare(baseline_dir, candidate_dir):
    baseline, candidate = Path(baseline_dir).resolve(), Path(candidate_dir).resolve()
    require(baseline != candidate, "choose two separate replay directories")
    left, left_inputs, left_counts = read_case(baseline, baseline=True)
    right, right_inputs, right_counts = read_case(candidate, baseline=False)
    for key, value in left_inputs.items():
        require(right_inputs[key] == value, f"replay input differs: {key}")
    require(left["raw_samples"] == right["raw_samples"], "verified input ranges differ")
    scenes = left["captured_presentations"]
    require(scenes == right["captured_presentations"], "captured scene sequences differ")
    if right["status"] == "verified-device-replay":
        require(left_counts == right_counts and left["scene_frames_presented"] == right["scene_frames_presented"],
                "full replay presentation counters differ")
    reference = watch.Baseline(baseline / "stderr.log")
    match = watch.observe(reference, candidate / "stderr.log")
    pairs = left["raw_samples"]
    require(match["status"] == "matched" and match["matched"] == {"raw": pairs, "state": pairs},
            f"raw input or game state differs: {match.get('first_difference', match['status'])}")

    for scene in scenes:
        for layer in ("world", "composite"):
            _, original = capture.device_replay_capture(left, baseline, layer, scene)
            _, current = capture.device_replay_capture(right, candidate, layer, scene)
            if original != current:
                index = next(i for i, (a, b) in enumerate(zip(original, current)) if a != b)
                x, y = (index // 4) % capture.WIDTH, (index // 4) // capture.WIDTH
                raise ValueError(f"pixel mismatch at scene {scene}, {layer}, ({x}, {y}), channel {'RGBA'[index % 4]}")
    return dict(status="matched", input_state_pairs=pairs, captured_scenes=scenes,
                verified_planes=2 * len(scenes), candidate_scope=right["status"],
                scene_presentations=[left["scene_frames_presented"], right["scene_frames_presented"]],
                receipt_sha256=[digest(path / "verification.json") for path in (baseline, candidate)])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path, help="verified full-draw device replay")
    parser.add_argument("candidate", type=Path, help="verified full-draw or accelerated device replay")
    parser.add_argument("--output", type=Path, help="write JSON to a fresh path")
    args = parser.parse_args()
    try:
        result = compare(args.baseline, args.candidate)
        if args.output:
            with args.output.open("x", encoding="utf8") as out:
                json.dump(result, out, indent=2)
                out.write("\n")
        print(json.dumps(result))
    except (KeyError, TypeError, ValueError, OSError) as error:
        parser.exit(1, f"Device comparison failed: {error}\n")


if __name__ == "__main__":
    main()
