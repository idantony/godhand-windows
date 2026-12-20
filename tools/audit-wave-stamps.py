"""Find repeated, partial stamp lists against one native replay frame.

Review candidates manually. Equal stamp numbers can be unrelated across
rooms. A subset may intentionally describe a different role or trigger.
This is a source search, not a C parser or an automatic admission rule.
"""
import argparse
import json
from pathlib import Path
import re


SKIP = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)
# Local stamp names, simple halfword readers and byte array accesses.
OWNER = r"[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)*"
LEFT = (rf"(?:{OWNER}\s*\(\s*{OWNER}\s*\+\s*0[xX]640[uU]?\s*\)"
        rf"|{OWNER}\s*\[\s*0[xX]640[uU]?\s*\]|(?:\w+_)?stamp)")
COMPARE = re.compile(rf"(?<![\w.>])(?P<left>{LEFT})\s*(==|!=)\s*"
                     r"(0[xX][0-9a-fA-F]+|0|[1-9][0-9]*)[uU]?\b")
PREFIX = b"NATIVE_ENEMY_STATE "


def active_stamps(lines, room, dependency, tick):
    stamps = {}
    epochs = set()
    for line in lines:
        if not line.startswith(PREFIX):
            continue
        row = json.loads(line[len(PREFIX):])
        if (row["room"], row["dependency"], row["tick"]) != (room, dependency, tick):
            continue
        stamp, handle = row["stamp"], row["handle"]
        epochs.add(row["room_epoch"])
        if type(stamp) is not int or not 0 <= stamp <= 255 or type(handle) is not int or handle <= 0:
            raise ValueError("invalid actor identity")
        if stamp in stamps or handle in stamps.values() or len(epochs) != 1:
            raise ValueError("ambiguous replay frame")
        stamps[stamp] = handle
    if not stamps:
        raise ValueError("no matching actors in this frame")
    return set(stamps)


def partial_lists(source, active):
    # Mask comments/literals without changing offsets, including multiline comments.
    source = SKIP.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), source)
    previous = None
    values = set()
    for match in [*COMPARE.finditer(source), None]:
        if match:
            owner = re.sub(r"\s", "", match[1])
        if previous:
            join = "||" if previous[2] == "==" else "&&"
            if (not match or owner != first or match[2] != previous[2]
                    or source[previous.end():match.start()].strip() != join):
                if len(values) >= 2 and values < active:
                    yield {"line": line, "expression": first, "operator": previous[2],
                           "listed": sorted(values), "missing": sorted(active - values)}
                values = set()
        if match:
            if not values:
                first = owner
                line = source.count("\n", 0, match.start()) + 1
            values.add(int(match[3], 0))
        previous = match


def audit(root, active):
    for path in sorted(root.rglob("*")):
        if path.suffix not in {".c", ".inc", ".h"} or not path.is_file():
            continue
        source = path.read_text(encoding="utf-8")
        if "stamp" in source or "0x640" in source:
            for entry in partial_lists(source, active):
                yield {"file": path.relative_to(root).as_posix(), **entry}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--src", type=Path, default=Path(__file__).resolve().parents[1] / "src")
    for name in ("room", "dependency", "tick"):
        parser.add_argument("--" + name, type=lambda value: int(value, 0), required=True)
    args = parser.parse_args()
    if not args.src.is_dir():
        parser.error("missing source directory")
    try:
        with args.log.open("rb") as lines:
            active = active_stamps(lines, args.room, args.dependency, args.tick)
        candidates = list(audit(args.src, active))
    except (ValueError, KeyError, TypeError, OSError) as exc:
        parser.error(str(exc))
    print(json.dumps({"tick": args.tick, "room": args.room, "dependency": args.dependency,
                      "active": sorted(active), "review": candidates}, indent=2))


if __name__ == "__main__":
    main()
