"""Export RGB PNG pixels from a hash-linked, presented startup capture."""

import argparse
import copy
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import struct
import zlib


WIDTH, HEIGHT = 512, 448


def png_chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))


def checked_rgba(path, sha256):
    raw = path.read_bytes()
    if len(raw) != WIDTH * HEIGHT * 4 or hashlib.sha256(raw).hexdigest() != sha256:
        raise ValueError("Capture size or SHA-256 differs from the receipt")
    return raw


def startup_capture(proof, layer, scene):
    candidates = [frame for frame in proof.get("captures", [])
                  if frame["presented"] is True and (scene is None or frame["scene_serial"] == scene)
                  and (scene is not None or frame[layer]["nonblack_rgb_pixels"])]
    if not candidates:
        raise ValueError("No matching presented capture")
    frame = max(candidates, key=lambda item: item["scene_serial"])
    source = frame[layer]
    return frame["scene_serial"], checked_rgba(Path(source["path"]), source["sha256"])


def late_replay_capture(proof, directory, layer, scene):
    files = proof.get("files")
    presented = proof.get("actual_presented")
    if not isinstance(files, dict) or not isinstance(presented, list):
        raise ValueError("Expected a startup capture or late replay receipt")
    presented_scenes = {int(frame["scene"]) for frame in presented}
    candidates = {}
    for name, sha256 in files.items():
        match = re.fullmatch(r"[A-Za-z0-9_.-]+\.([0-9]+)\.rgba(\.world\.rgba)?", name)
        if not match or bool(match[2]) != (layer == "world"):
            continue
        serial = int(match[1])
        if serial not in presented_scenes or (scene is not None and serial != scene):
            continue
        if serial in candidates:
            raise ValueError("Multiple captures for the same presented scene")
        candidates[serial] = name, sha256

    return read_presented_capture(directory, candidates, scene)


def _read_verified_trace(proof, directory):
    trace = (directory / 'stderr.log').read_bytes()
    if hashlib.sha256(trace).hexdigest() != proof.get('trace_sha256'):
        raise ValueError('capture trace differs from receipt')
    return trace


def _capture_scenes_module():
    # Cache executable policy code, never a recording's evidence or pixels.
    if not hasattr(_capture_scenes_module,'module'):
        spec = importlib.util.spec_from_file_location('export_capture_scenes',Path(__file__).with_name('qa_capture_scenes.py'))
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        _capture_scenes_module.module = module
    return _capture_scenes_module.module


class DeviceReplayReader:
    """One verified receipt/trace snapshot; pixel files are checked on every read.

    A reader never reopens the log or trusts a mutated caller-owned receipt.
    Create a new reader to observe a different recording or a changed trace.
    """
    def __init__(self, proof, directory):
        self._proof = copy.deepcopy(proof)
        self.directory = Path(directory).resolve()
        self._trace = None
        self._lines = None
        module = _capture_scenes_module()
        self.presented = tuple(module.presented(self._proof))
        self.base = self._proof.get('capture_basename', 'screen')
        if (not isinstance(self.base,str) or self.base in ('','.','..') or
                any(c in self.base for c in ('/','\\',':','\x00'))):
            raise ValueError('Invalid capture basename')
        if self._proof.get('capture_scenes') is not None:
            module.verify_evidence(self.lines, list(self.presented))
        if self._proof.get('status') == 'verified-device-tail-replay' or 'draw_skip' in self._proof:
            _verify_tail_lines(self._proof, self.lines)

    @property
    def trace_bytes(self):
        if self._trace is None:
            self._trace = _read_verified_trace(self._proof,self.directory)
        return self._trace

    @property
    def lines(self):
        if self._lines is None:
            self._lines = tuple(self.trace_bytes.decode('utf-8').splitlines(keepends=True))
        return self._lines

    def capture(self, layer, scene):
        if layer not in ('world','composite'):
            raise ValueError('Invalid capture layer')
        candidates = {}
        for index,serial in enumerate(self.presented):
            if scene is not None and serial != scene:
                continue
            name = f'{self.base}.rgba' if index == 0 else f'{self.base}.scene-{serial}.rgba'
            if layer == 'world':
                name += '.world.rgba'
            candidates[serial] = name,self._proof['capture_files'][name]
        return read_presented_capture(self.directory,candidates,scene)


def device_replay_capture(proof, directory, layer, scene):
    """Compatibility API: each standalone call verifies its own receipt snapshot."""
    return DeviceReplayReader(proof,directory).capture(layer,scene)


def read_presented_capture(directory, candidates, scene):
    for serial in sorted(candidates, reverse=True):
        name, sha256 = candidates[serial]
        path = (directory / name).resolve(strict=True)
        if path.parent != directory:
            raise ValueError("Capture points outside the receipt directory")
        raw = checked_rgba(path, sha256)
        if scene is not None or any(raw[0::4]) or any(raw[1::4]) or any(raw[2::4]):
            return serial, raw
    raise ValueError("No matching presented capture")


def verify_tail_receipt(proof, directory):
    """Compatibility API for validating one complete tail receipt."""
    trace = _read_verified_trace(proof,Path(directory))
    _verify_tail_lines(proof,trace.decode('utf-8').splitlines(keepends=True))


def _verify_tail_lines(proof, lines):
    spec = importlib.util.spec_from_file_location('capture_draw_skip', Path(__file__).with_name('qa_draw_skip.py'))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    draw = proof['draw_skip']
    plan = (tuple((row['first'],row['end_exclusive']) for row in draw['intervals'])
            if 'intervals' in draw else (draw['first'],draw['end_exclusive']))
    observed = module.verify(lines, plan,
                             proof['terminal']['tick'], proof['scene_frames_presented'])
    if observed != draw:
        raise ValueError('tail draw summary differs from actual Present records')
    captures = module.verify_captures(lines, observed, proof['captured_presentations'],requested_scenes=proof.get('capture_scenes'))
    if (proof.get('status') == 'verified-device-tail-replay' or 'tail_capture_presentations' in proof):
        if proof.get('tail_capture_presentations') != captures:
            raise ValueError('tail captures differ from actual resumed Present records')


def _full_replay_ticks(proof, reader):
    """Bind sparse readbacks to their own applied input and successful Present."""
    if (any(key in proof for key in ("draw_skip", "tail_capture_presentations")) or
            any(proof.get(key) is None for key in ("capture_scenes", "capture_ticks", "capture_tick_mapping"))):
        raise ValueError("Full replay requires a tick capture plan and no draw skips")

    def require(ok, event):
        if not ok:
            raise ValueError(f"Inconsistent full replay {event} at input tick {tick}")

    def matches(row, **expected):
        return isinstance(row, dict) and all(type(row.get(k)) is int and row[k] == v
                                             for k, v in expected.items())

    # DeviceReplayReader already checks sparse world/dimensions/Present order
    # and the trace hash. Here no capture may cross an input or be relabelled
    # as a different occurrence of the same published scene.
    tick = scene = presents = 0
    stage = "ready"
    mapping, world = [], []
    for line in reader.lines:
        tag, _, payload = line.partition(" ")
        if tag.startswith("QA_DRAW_"):
            raise ValueError("Draw-skip evidence in full replay")
        if tag == "QA_R200_APPLIED":
            raw = payload.split()
            require(stage in ("ready", "state", "presented") and len(raw) == 9 and
                    all(re.fullmatch(r"-?[0-9]+", x) for x in raw) and int(raw[0]) == tick, tag)
            tick += 1
            stage = "applied"
        elif tag == "NATIVE_INPUT":
            native = json.loads(payload)
            serial = native.get("scene_serial") if isinstance(native, dict) else None
            require(stage == "applied" and matches(native, tick=tick, scene_presents=presents) and
                    type(serial) is int and scene <= serial < 2**64, tag)
            first = serial > scene
            scene, stage = serial, "input"
        elif tag == "QA_NATIVE_STATE":
            state = json.loads(payload)
            require(stage == "input" and matches(state, tick=tick, scene=scene), tag)
            pad = native.get("input")
            require(isinstance(pad, dict) and isinstance(pad.get("axes"), list), "native input")
            require(state["input"] == [pad[k] for k in ("held", "pressed", "released", "analog_valid")]
                    + pad["axes"], "mapped input")
            stage = "state"
        elif tag == "QA_WORLD_CAPTURE":
            capture = json.loads(payload)
            require(stage == "state" and first and matches(state, phase=0) and
                    matches(native, host_phase=0) and matches(capture, scene_serial=scene), tag)
            world.append(capture)
            stage = "world"
        elif line.startswith("QA scene capture:"):
            require(stage == "world", "capture dimensions")
            stage = "readback"
        elif tag == "QA_SCENE_PRESENT_WORLD":
            row = json.loads(payload)
            require(stage in ("state", "readback") and matches(row, tick=tick, scene_serial=scene,
                    scene_presents=presents + 1), tag)
            presents += 1
            if stage == "readback":
                require(matches(row, world_bytes=WIDTH * HEIGHT * 4), "presented world size")
                stage = "captured"
            else:
                stage = "presented"
        elif tag == "QA_CAPTURE_PRESENTED":
            require(stage == "captured" and int(payload) == scene, tag)
            mapping.append(dict(tick=tick, scene=scene))
            stage = "presented"
    require(stage in ("state", "presented") and proof.get("terminal") == state and
            matches(proof, raw_samples=tick, scene_offset=0, scene_frames_presented=presents) and
            proof.get("world_captures") == world and
            proof.get("capture_sizes") == [[serial, WIDTH, HEIGHT] for serial in reader.presented],
            "receipt summary")
    compared = proof.get("compared_gameplay_states")
    require(type(compared) is int and 0 < compared <= tick and mapping and
            tick - compared < mapping[0]["tick"], "verified tick range")
    return mapping


def export_ticks(proof_path, output, layer, ticks):
    """Read a verified device replay once, then export only exact Present ticks."""
    if (not isinstance(ticks, list) or not 1 <= len(ticks) <= 120 or
            any(type(t) is not int or not 0 < t < 2**64 for t in ticks) or
            any(b <= a for a, b in zip(ticks, ticks[1:]))):
        raise ValueError("Expected 1..120 increasing positive capture ticks")
    proof = json.loads(proof_path.read_text(encoding="utf-8-sig"))
    status = proof.get("status")
    if status not in ("verified-device-replay", "verified-device-tail-replay"):
        raise ValueError("Tick selection requires a verified device replay")
    reader = DeviceReplayReader(proof, proof_path.resolve().parent)
    if status == "verified-device-replay":
        mapping = _full_replay_ticks(proof, reader)
    else:
        mapping = []
        for row in proof["tail_capture_presentations"]:
            tick, scene = row["tick"], row["scene"]
            if type(tick) is not int or type(scene) is not int:
                raise ValueError("Invalid tick or scene in captured presentations")
            mapping.append(dict(tick=tick, scene=scene))
    if "capture_tick_mapping" in proof or "capture_ticks" in proof:
        recorded = proof.get("capture_tick_mapping")
        planned = proof.get("capture_ticks")
        if (mapping != recorded or [row["tick"] for row in mapping] != planned or
                any(type(t) is not int for t in planned) or
                any(type(r["tick"]) is not int or type(r["scene"]) is not int for r in recorded)):
            raise ValueError("Requested ticks disagree with the verified presentations")
    scenes = {row["tick"]: row["scene"] for row in mapping}
    if len(scenes) != len(mapping) or tuple(scenes.values()) != reader.presented:
        raise ValueError("Ambiguous device capture mapping")
    missing = [tick for tick in ticks if tick not in scenes]
    if missing:
        raise ValueError(f"No matching presented capture at ticks {missing}")
    # Check all source pixel hashes before creating any output files.
    images = []
    for tick in ticks:
        scene, raw = reader.capture(layer, scenes[tick])
        png = rgba_png(raw, WIDTH, HEIGHT)
        name = f"tick-{tick}-scene-{scene}-{layer}.png"
        images.append((dict(tick=tick, scene=scene, layer=layer, file=name,
                            sha256=hashlib.sha256(png).hexdigest()), png))
    output.mkdir()
    for info, png in images:
        with (output / info["file"]).open("xb") as stream:
            stream.write(png)
    return [info for info, _ in images]


def export(proof_path, output, layer, scene):
    proof = json.loads(proof_path.read_text(encoding="utf-8-sig"))
    if proof.get("tool") == "record-startup-frontier" and proof.get("schema") == 1:
        serial, raw = startup_capture(proof, layer, scene)
    elif proof.get("status") in ("verified-device-replay", "verified-device-tail-replay"):
        serial, raw = DeviceReplayReader(proof,proof_path.resolve().parent).capture(layer,scene)
    else:
        serial, raw = late_replay_capture(proof, proof_path.resolve().parent, layer, scene)

    png = rgba_png(raw, WIDTH, HEIGHT)
    with output.open("xb") as stream:
        stream.write(png)
    return serial, hashlib.sha256(png).hexdigest()


def rgba_png(raw, width, height):
    if type(width) is not int or type(height) is not int or not 0 < width <= 4096 or not 0 < height <= 4096 or len(raw) != width * height * 4:
        raise ValueError("Invalid RGBA dimensions/size")
    stride = width * 4
    pixels = bytearray(height * (1 + width * 3))
    for y in range(height):
        row = raw[y * stride:(y + 1) * stride]
        first = y * (1 + width * 3) + 1
        for channel in range(3):
            pixels[first + channel:first + width * 3:3] = row[channel::4]
    header = struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)
    return (b"\x89PNG\r\n\x1a\n" + png_chunk(b"IHDR", header)
            + png_chunk(b"IDAT", zlib.compress(pixels, 9)) + png_chunk(b"IEND", b""))


def export_backbuffer(proof_path, output):
    proof = json.loads(proof_path.read_text(encoding="utf-8"))
    token = proof.get("token")
    if (proof.get("status") != "captured" or proof.get("source") != "swapchain-backbuffer-before-present"
            or type(token) is not int or not 0 < token <= 2**64-1
            or proof_path.name != f"backbuffer-{token}.json" or proof.get("format") != "RGBA8"
            or type(proof.get("present_serial")) is not int or proof["present_serial"] <= 0):
        raise ValueError("Invalid backbuffer capture provenance")
    raw = proof_path.with_suffix(".rgba").read_bytes()
    if type(proof.get("bytes")) is not int or proof["bytes"] != len(raw):
        raise ValueError("Backbuffer byte count differs")
    png = rgba_png(raw, proof.get("width"), proof.get("height"))
    with output.open("xb") as stream:
        stream.write(png)
    return token, hashlib.sha256(raw).hexdigest(), hashlib.sha256(png).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--proof", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--layer", choices=("composite", "world"), default="composite")
    parser.add_argument("--window-backbuffer", action="store_true", help="Export an opt-in actual swapchain capture; no presented-screen claim")
    select = parser.add_mutually_exclusive_group()
    select.add_argument("--scene", type=int, help="Default is the latest nonblack presented scene")
    select.add_argument("--ticks", type=int, nargs="+",
                        help="Exact verified full or tail device replay ticks. --output must be a new directory")
    args = parser.parse_args()
    try:
        if args.window_backbuffer:
            if args.scene is not None or args.ticks is not None or args.layer != "composite":
                raise ValueError("Backbuffer mode does not accept scene/layer selection")
            token, raw_sha, sha256 = export_backbuffer(args.proof, args.output)
            print(f"Backbuffer token {token}, raw SHA256 {raw_sha}, PNG SHA256 {sha256}")
            return
        if args.ticks is not None:
            print(json.dumps(export_ticks(args.proof, args.output, args.layer, args.ticks)))
            return
        scene, sha256 = export(args.proof, args.output, args.layer, args.scene)
    except (OSError, KeyError, TypeError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(f"Scene {scene}, {args.layer}, {sha256}")


if __name__ == "__main__":
    main()
