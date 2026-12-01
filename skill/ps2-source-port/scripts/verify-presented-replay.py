"""Recheck a recorded native window capture without launching the replay."""

import argparse
from hashlib import sha256
import json
from pathlib import Path
import re
from runpy import run_path


CHECKPOINTS = run_path(str(Path(__file__).with_name("check-replay-checkpoints.py")))


def digest(path):
    hasher = sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            hasher.update(chunk)
    return hasher.hexdigest()


def read_pinned(path, expected):
    actual = digest(path)
    if actual != expected.lower():
        raise ValueError(f"hash changed for {path.name}: {actual}")
    return path


def contained_artifact(directory, name):
    if Path(name).name != name:
        raise ValueError(f"expected an artifact basename: {name}")
    path = (directory / name).resolve(strict=True)
    if path.parent != directory:
        raise ValueError(f"artifact points outside the receipt directory: {name}")
    return path


def check_presented_capture(lines, arguments, capture, scene, width, height):
    base = Path(arguments[arguments.index("--qa-capture") + 1]).name
    series_name = (base[:-5] if base.endswith(".rgba") else base) + f".scene-{scene}.rgba"
    if capture not in (base, series_name):
        raise ValueError("capture filename differs from the requested presentation")
    first_capture = None
    captured_scene = None
    world_scene = None
    for line in lines:
        row = line.rstrip(b"\r\n")
        if row.startswith(b"QA_WORLD_CAPTURE "):
            world = json.loads(row[len(b"QA_WORLD_CAPTURE "):])
            world_scene = world["scene_serial"] if (
                world.get("presentation_tracking") is True and
                world.get("world_bytes") == width * height * 4) else None
        match = re.fullmatch(rb"QA scene capture: frame([0-9]+), ([0-9]+)x([0-9]+) rawRGBA", row)
        if match:
            current, actual_width, actual_height = map(int, match.groups())
            if first_capture is None:
                first_capture = current
            captured_scene = current if (actual_width, actual_height) == (width, height) else None
        if row == f"QA_CAPTURE_PRESENTED {scene}".encode():
            if world_scene != scene or captured_scene != scene:
                raise ValueError("presentation has no matching world readback and capture dimensions")
            if capture == base and first_capture != scene:
                raise ValueError("base capture belongs to a different scene")
            if capture == series_name and first_capture == scene:
                raise ValueError("first capture uses the base filename")
            return
    raise ValueError(f"missing presentation marker for scene {scene}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("run", type=Path)
    parser.add_argument("--receipt-sha256", required=True)
    parser.add_argument("--receipt", default="process.json", help="receipt basename in the run directory")
    parser.add_argument("--capture", required=True, help="name of the raw RGBA window readback")
    parser.add_argument("--width", type=int, required=True)
    parser.add_argument("--height", type=int, required=True)
    parser.add_argument("--expect", type=CHECKPOINTS["checkpoint"], action="append")
    parser.add_argument("--presented-scene", type=int, help="also bind this capture to its real scene presentation")
    parser.add_argument("--check-inputs", action="store_true",
                        help="also recheck files recorded in inputs.json")
    args = parser.parse_args()
    if args.width <= 0 or args.height <= 0:
        parser.error("capture width and height must be positive")
    if not args.expect and args.presented_scene is None:
        parser.error("supply --expect or --presented-scene")
    if args.presented_scene is not None and args.presented_scene < 0:
        parser.error("presentation scene must be nonnegative")

    try:
        run = args.run.resolve(strict=True)
        receipt = read_pinned(contained_artifact(run, args.receipt), args.receipt_sha256)
        report = json.loads(receipt.read_bytes())
        artifacts = {name: read_pinned(contained_artifact(run, name), expected)
                     for name, expected in report["outputs"].items()}
        if report.get("mismatch") is not None:
            raise ValueError("recorded input prefix mismatch")
        if "prefix_expected" in report and (
                type(report["prefix_expected"]) is not int or report["prefix_expected"] < 0 or
                type(report.get("prefix_matched")) is not int or
                report["prefix_expected"] != report["prefix_matched"]):
            raise ValueError("recorded input prefix is incomplete")
        capture = artifacts[args.capture]
        if capture.stat().st_size != args.width * args.height * 4:
            raise ValueError("capture size differs from the requested RGBA dimensions")
        if args.expect:
            with artifacts["replay.stderr.log"].open("rb") as trace:
                CHECKPOINTS["check"](trace, args.expect)
        if args.presented_scene is not None:
            with artifacts["replay.stderr.log"].open("rb") as trace:
                check_presented_capture(trace, report["argv"], capture.name,
                                        args.presented_scene, args.width, args.height)
        input_count = 0
        if args.check_inputs:
            manifest = json.loads(artifacts["inputs.json"].read_bytes())["sha256"]
            for name, expected in manifest.items():
                read_pinned(Path(name), expected)
            input_count = len(manifest)
    except (OSError, ValueError, KeyError, AttributeError, TypeError, IndexError) as error:
        parser.error(str(error))

    print(json.dumps({
        "capture": capture.name,
        "capture_sha256": report["outputs"][capture.name],
        "dimensions": [args.width, args.height],
        "presented_scene": args.presented_scene,
        "recorded_prefix": {"expected": report.get("prefix_expected"), "matched": report.get("prefix_matched")},
        "archived_prefix_matches": report.get("prefix_matches", {}),
        "recipe_input_files_rechecked": input_count,
        "verified_artifacts": len(artifacts),
    }, indent=2))


if __name__ == "__main__":
    main()
