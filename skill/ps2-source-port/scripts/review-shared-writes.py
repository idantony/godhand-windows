"""Find repeated ordered guest writes for review in a committed C/C++ tree.

A match means the same helpers write the same offsets consecutively on
one base. Values may differ. Inspect control flow and callees before sharing.
"""
import argparse
from collections import defaultdict, deque
from pathlib import Path, PurePosixPath
import re
import runpy

review = runpy.run_path(str(Path(__file__).with_name("review-scenario-checks.py")))
NUMBER = review["NUMBER"]
WRITE = re.compile(
    rf"\b(?P<helper>[a-zA-Z_]\w*)\s*\(\s*(?P<base>[a-zA-Z_]\w*)\s*"
    rf"\+\s*(?P<offset>{NUMBER})\s*,\s*[^;{{}}]+?\)\s*;"
)


def repeated_writes(sources, helpers, size):
    """Group consecutive writes by function and byte offset, retaining source lines."""
    if size < 2:
        raise ValueError("a sequence needs at least two writes")
    groups = defaultdict(list)
    for path, source in sources:
        text = review["IGNORE"].sub(lambda m: "\n" * m[0].count("\n") + " ", source)
        recent = deque(maxlen=size)
        end, line, base = 0, 1, None
        for m in WRITE.finditer(text):
            line += text.count("\n", end, m.start())
            if m["base"] != base or text[end:m.start()].strip() or m["helper"] not in helpers:
                recent.clear()
            base = m["base"]
            if m["helper"] in helpers:
                recent.append((line, m["helper"], review["integer"](m["offset"])))
                if len(recent) == size:
                    key = tuple((writer, off) for _, writer, off in recent)
                    groups[key].append((path, recent[0][0]))
            line += text.count("\n", m.start(), m.end())
            end = m.end()
    return {key: sites for key, sites in groups.items() if len(sites) > 1}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("revision")
    parser.add_argument("--path", action="append", help="Git path filter, repeatable (default src)")
    parser.add_argument("--match", default="*", help="select matching files within the path, e.g. game_enemy*")
    parser.add_argument("--helper", action="append", help="write helper, repeatable (default put and put_half)")
    parser.add_argument("--size", type=int, default=3)
    parser.add_argument("--top", type=int, default=10)
    args = parser.parse_args()
    if args.size < 2 or args.top < 1:
        parser.error("use --size >= 2 and --top >= 1")
    sources = review["sources_at"](args.revision, args.path or ["src"])
    def selected():
        matched = False
        for path, source in sources:
            if PurePosixPath(path).match(args.match):
                matched = True
                yield path, source
        if not matched:
            parser.error("no matching source files in that revision")

    groups = repeated_writes(selected(), set(args.helper or ["put", "put_half"]), args.size)
    for key, sites in sorted(groups.items(), key=lambda pair: (-len(pair[1]), pair[0]))[:args.top]:
        print(len(sites), " ".join(f"{name}(+{offset:#x})" for name, offset in key))
        for path, line in sites:
            print(f"  {path}:{line}")


if __name__ == "__main__":
    main()
