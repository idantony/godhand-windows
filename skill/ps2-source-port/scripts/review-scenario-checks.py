"""Review changed C source for new room and placement checks in a Git commit.

This is a prompt for source review. Some original scripts really do branch on
these fields. Counts alone cannot distinguish them from replay-specific code.
"""
import argparse
import bisect
import collections
import re
import subprocess
from pathlib import PurePosixPath

IGNORE = re.compile(r'''//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*' ''', re.S | re.X)
NUMBER = r"(?:0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*\b"
MEMBER = r"(?:->|\.)\s*(?P<field>[a-zA-Z_]\w*)"
READ = rf"\b[a-zA-Z_]\w*\s*\(\s*[a-zA-Z_]\w*\s*\+\s*(?P<offset>{NUMBER})\s*\)"
CHECK = re.compile(rf"(?:{MEMBER}|{READ})\s*(?P<op>==|!=)\s*(?P<value>{NUMBER})")


def integer(value):
    value = value.rstrip("uUlL")
    return int(value, 8 if re.fullmatch(r"0[0-7]+", value) else 0)


def checks(source, fields, offsets):
    """Yield (field, comparison, value) and line for direct literal checks."""
    clean = IGNORE.sub(lambda m: "\n" * m[0].count("\n") + " ", source)
    breaks = [i for i, c in enumerate(clean) if c == "\n"]
    for match in CHECK.finditer(clean):
        name = match["field"]
        if name is None:
            address = integer(match["offset"])
            if address not in offsets:
                continue
            name = f"+{address:#x}"
        elif name not in fields:
            continue
        key = (name, match["op"], integer(match["value"]))
        yield key, 1 + bisect.bisect_left(breaks, match.start())


def changes(before, after, fields, offsets):
    old = collections.Counter(key for key, _ in checks(before, fields, offsets))
    current = collections.defaultdict(list)
    for key, line in checks(after, fields, offsets):
        current[key].append(line)
    for key in sorted(old.keys() | current.keys()):
        delta = len(current[key]) - old[key]
        if delta:
            yield key, delta, current[key]


def git(*args):
    return subprocess.check_output(["git", *args])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", help="earlier commit, e.g. HEAD~1")
    parser.add_argument("head", nargs="?", default="HEAD")
    parser.add_argument("--path", action="append", help="Git path filter, repeatable (default src)")
    parser.add_argument("--field", action="append", help="member name (default room and entry_number)")
    parser.add_argument("--offset", action="append", type=integer, help="offset used by a scalar reader")
    args = parser.parse_args()
    fields = set(args.field or ("room", "entry_number"))
    offsets = set(args.offset or ())
    base, head = [git("rev-parse", "--verify", "--end-of-options", ref + "^{commit}").strip().decode()
                  for ref in (args.base, args.head)]
    diff = git("diff", "--no-ext-diff", "--no-renames", "--name-status", "-z", base, head, "--",
               *(args.path or ["src"])).decode("utf-8").split("\0")
    added = removed = 0
    for status, path in zip(diff[::2], diff[1::2]):
        if PurePosixPath(path).suffix not in (".h", ".c", ".inc", ".cpp", ".hpp"):
            continue
        before = "" if status == "A" else git("show", f"{base}:{path}").decode(errors="replace")
        after = "" if status == "D" else git("show", f"{head}:{path}").decode(errors="replace")
        for (name, op, value), count, lines in changes(before, after, fields, offsets):
            added += max(count, 0)
            removed += max(-count, 0)
            if count > 0:
                sites = ",".join(map(str, lines))
                print(f"{path} +{count} {name} {op} {value:#x} (matching lines {sites})")
    print(f"Direct literal checks added {added}, removed {removed}")


if __name__ == "__main__":
    main()
