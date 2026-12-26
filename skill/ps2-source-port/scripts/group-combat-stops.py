"""Group native replay stops by receiver, motion, effect and failing code."""
import argparse
import json
import re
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


def guard_offsets(header):
    """Read offsets from the project's own structured diagnostic producer."""
    text = header.read_text(encoding="utf8")
    fields = re.findall(
        r'gh_frontier_named_field\(\s*&out,\s*view,\s*"(\w+)",\s*(0x[\da-fA-F]+),\s*1,\s*1\s*\)',
        text)
    offsets = {}
    for name, raw in fields:
        if offsets.setdefault(name, int(raw, 16)) != int(raw, 16):
            raise ValueError(f"ambiguous receiver offset for {name}")
    return offsets


def observe(folder, details=None, offsets=None):
    receipt = json.loads((folder / "receipt.json").read_bytes())
    compact = None
    if receipt.get("output"):
        # The scheduler can emit initialization messages before its final JSON.
        result = json.loads(receipt["output"].strip().splitlines()[-1])
    elif (folder / "compact-result.json").is_file():
        path = folder / "compact-result.json"
        if path.stat().st_size > TAIL_BYTES:
            raise ValueError("oversize compact result")
        compact = json.loads(path.read_bytes())
        if compact.get("receipt") != receipt:
            raise ValueError("stale compact result")
        state = compact["last_state"]
        result = dict(ticks=state["tick"], room=hex(state["room"]), frontier=state["frontier"])
    else:
        return ("unfinished",), None
    tick = result["ticks"]
    pc = int(result["frontier"], 16)
    room = int(result["room"], 16)
    if not pc:
        return ("no-frontier", room, receipt["code"]), tick
    path = folder / ("stderr-summary.log" if compact else "stderr.log")
    if not path.is_file():
        return ("no-log", room, pc), tick
    with path.open("rb") as stream:
        stop, event = last_attempt(stream, tick)
    if (stop.get("room") != room or int(stop.get("pc", hex(pc)), 16) != pc or
            (compact and stop != compact.get("enemy_stop"))):
        return ("no-receiver", room, pc), tick
    receiver = event.get("receiver") or {}
    same = (event.get("room") == room and int(event.get("pc", "0"), 16) == pc
            and all(receiver.get(k) == stop.get(k) for k in ("stamp", "dependency", "state")))
    packet = (event.get("contact") or {}) if same else {}
    if details is not None and same:
        details.update(stamp=stop.get("stamp"), power=packet.get("power"))
        guard = event.get("receiver_guard_fields") or {}
        details["selectors"] = {
            f"{name}@{offset:#x}": guard[name]
            for name, offset in sorted((offsets or {}).items(), key=lambda item: item[1])
            if name in guard and name.endswith("_selector")
        }
    clip = stop.get("death_context") or {}
    key = ("stop", room, pc, stop.get("dependency"), stop.get("state"),
           clip.get("motion_offset"), clip.get("sequence_offset"), packet.get("effect"))
    return key, tick


def group(folders, offsets=None):
    groups = {}
    for folder in folders:
        try:
            details = {} if offsets is not None else None
            key, tick = observe(folder, details, offsets)
        except (OSError, ValueError, TypeError, KeyError, AttributeError) as exc:
            key, tick = ("unreadable", type(exc).__name__), None
            details = None
        groups.setdefault(key, []).append({"run": folder.name, "tick": tick, **(details or {})})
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
    parser.add_argument("--fields-header", type=Path, help="Resolve selector offsets from a native frontier header")
    args = parser.parse_args()
    fields = guard_offsets(args.fields_header) if args.fields_header else None
    for result in group(args.folders, fields):
        print(json.dumps(result, ensure_ascii=False))
