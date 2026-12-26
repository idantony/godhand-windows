"""Group native replay stops by receiver, motion, effect and failing code."""
import argparse
import json
from pathlib import Path

TAIL_BYTES = 256 * 1024


def last_attempt(stream, tick=None):
    """Inspect only the last attempt. Never attribute a prior hit to a later stop."""
    size = stream.seek(0, 2)
    start = max(0, size - TAIL_BYTES)
    stream.seek(start)
    lines = stream.read(TAIL_BYTES).splitlines()
    if start:
        lines = lines[1:]
    stop = contact = None
    for line in reversed(lines):
        if line.startswith(b"QA_NATIVE_STATE "):
            if tick is not None and stop is None and json.loads(line.split(None, 1)[1]).get("tick") == tick:
                tick = None
                continue
            break
        if line.startswith(b"QA_ENEMY_STOP "):
            if stop is not None:
                break
            stop = json.loads(line.split(None, 1)[1])
        elif stop is not None and line.startswith(b"NATIVE_FRONTIER "):
            contact = json.loads(line.split(None, 1)[1])
            break
    return stop or {}, contact or {}


def observe(folder):
    receipt = json.loads((folder / "receipt.json").read_bytes())
    if not receipt.get("output"):
        return ("unfinished",), None
    # The scheduler can emit initialization messages before its final JSON.
    result = json.loads(receipt["output"].strip().splitlines()[-1])
    tick = result["ticks"]
    pc = int(result["frontier"], 16)
    room = int(result["room"], 16)
    if not pc:
        return ("no-frontier", room, receipt["code"]), tick
    path = folder / "stderr.log"
    if not path.is_file():
        return ("no-log", room, pc), tick
    with path.open("rb") as stream:
        stop, event = last_attempt(stream, tick)
    if stop.get("room") != room:
        return ("no-receiver", room, pc), tick
    receiver = event.get("receiver") or {}
    same = (event.get("room") == room and int(event.get("pc", "0"), 16) == pc
            and all(receiver.get(k) == stop.get(k) for k in ("stamp", "dependency", "state")))
    packet = (event.get("contact") or {}) if same else {}
    clip = stop.get("death_context") or {}
    key = ("stop", room, pc, stop.get("dependency"), stop.get("state"),
           clip.get("motion_offset"), clip.get("sequence_offset"), packet.get("effect"))
    return key, tick


def group(folders):
    groups = {}
    for folder in folders:
        try:
            key, tick = observe(folder)
        except (OSError, ValueError, TypeError, KeyError, AttributeError) as exc:
            key, tick = ("unreadable", type(exc).__name__), None
        groups.setdefault(key, []).append({"run": folder.name, "tick": tick})
    names = ("status", "room", "pc", "dependency", "state", "motion", "sequence", "effect")
    for key, runs in sorted(groups.items(), key=lambda item: -len(item[1])):
        fields = names
        if key[0] == "no-frontier":
            fields = ("status", "room", "exit_code")
        elif key[0] == "unreadable":
            fields = ("status", "error")
        row = dict(zip(fields, key))
        for name in names[1:]:
            if row.get(name) is not None:
                row[name] = hex(row[name])
        yield dict(row, runs=runs)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folders", type=Path, nargs="+")
    for result in group(parser.parse_args().folders):
        print(json.dumps(result, ensure_ascii=False))
