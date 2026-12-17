"""Rank presented world planes for manual review. No visual pass/fail inference."""
import argparse
import json
from pathlib import Path
from runpy import run_path


capture = run_path(str(Path(__file__).with_name("export-startup-capture.py")))


def measures(world):
    # Disregard alpha and the separately drawn HUD. Sample a horizontal
    # line from every 16x16 block to catch large uniform areas.
    rgb = bytearray(world)
    rgb[3::4] = bytes(len(rgb) // 4)
    pixels = memoryview(rgb).cast("I")
    width, height = capture["WIDTH"], capture["HEIGHT"]
    flat = sum(len(set(pixels[start:start+16])) == 1
               for y in range(0, height, 16)
               for start in range(y*width, (y+1)*width, 16))
    return dict(world_colors=len(set(pixels)), flat_samples=flat)


def review(directory, limit=4):
    proof = json.loads((directory / "paired-replay.json").read_bytes())
    if proof["status"] != "verified-device-replay" or "draw_skip" in proof:
        raise ValueError("expected a full device replay")
    if limit < 1:
        raise ValueError("limit must be positive")
    reader = capture["DeviceReplayReader"](proof, directory)
    if len(proof["capture_files"]) != 2 * len(reader.presented):
        raise ValueError("expected two planes per capture")
    # Recheck the log and actual Present sequence even for dense plans.
    if proof.get("capture_scenes") is None:
        capture["_capture_scenes_module"]().verify_evidence(reader.lines, list(reader.presented))
    results = []
    for scene in reader.presented:
        _, world = reader.capture("world", scene)
        _, composite = reader.capture("composite", scene)
        results.append(dict(scene=scene, composite_differs=world != composite, **measures(world)))
    return dict(scope="manual review only", checked_pairs=len(results),
                fewest_colors=sorted(results, key=lambda row: row["world_colors"])[:limit],
                most_flat_samples=sorted(results, key=lambda row: -row["flat_samples"])[:limit])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("device", type=Path)
    parser.add_argument("--limit", type=int, default=4)
    args = parser.parse_args()
    try:
        print(json.dumps(review(args.device, args.limit), indent=2))
    except (OSError, ValueError, KeyError, TypeError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
