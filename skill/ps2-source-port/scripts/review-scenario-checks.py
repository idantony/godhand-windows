"""Review changes to room and placement checks or inventory a single revision.

This is a prompt for source review. Some original scripts really do branch on
these fields. Counts alone cannot distinguish them from replay-specific code.
"""
import argparse
import bisect
import collections
import re
import subprocess
from pathlib import PurePosixPath

EXTENSIONS = (".h", ".c", ".inc", ".cpp", ".hpp")
IGNORE = re.compile(r'''//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*' ''', re.S | re.X)
NUMBER = r"(?:0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*\b"
MEMBER = r"(?:->|\.)\s*(?P<field>[a-zA-Z_]\w*)"
READ = rf"\b[a-zA-Z_]\w*\s*\(\s*[a-zA-Z_]\w*\s*\+\s*(?P<offset>{NUMBER})\s*\)"
CHECK = re.compile(rf"(?:{MEMBER}|{READ})\s*(?P<op>==|!=)\s*(?P<value>{NUMBER})")


def integer(value):
    value = value.rstrip("uUlL")
    return int(value, 8 if re.fullmatch(r"0[0-7]+", value) else 0)


def local_checks(source, names, clean, breaks):
    """Recognize selected bare identifiers after C line splicing, without a parser."""
    # Phase-two splicing precedes comments and strings. Retain original lines.
    # Track removed newlines by offset in the joined text. Most translation
    # units contain no splices. Avoid a Python loop and two lists per character.
    removed, width = [], 0
    for splice in re.finditer(r"\\\r?\n", source):
        removed.append(splice.start() - width)
        width += len(splice[0])
    if removed:
        joined = re.sub(r"\\\r?\n", "", source)
        # Only spliced sources need length-preserving masks.
        clean = IGNORE.sub(lambda m: re.sub(r"[^\n]+", lambda x: " " * len(x[0]), m[0]), joined)
        breaks = [m.start() for m in re.finditer("\n", clean)]
    local = "|".join(re.escape(name) for name in sorted(names))
    pattern = re.compile(rf"\b(?P<name>{local})\s*(?P<op>==|!=)\s*(?P<value>{NUMBER})(?![\w.])")
    for match in pattern.finditer(clean):
        end = match.start()
        while end and clean[end - 1].isspace():
            end -= 1
        if (end and clean[end - 1] == ".") or clean[max(0, end - 2):end] in ("->", "::"):
            continue
        line = 1 + bisect.bisect_left(breaks, match.start()) + bisect.bisect_right(removed, match.start())
        yield ("local:" + match["name"], match["op"], integer(match["value"])), line


def identifier(value):
    if not re.fullmatch(r"[a-zA-Z_]\w*", value):
        raise argparse.ArgumentTypeError("local must be one identifier")
    return value


def checks(source, fields, offsets, locals=()):
    """Yield (field, comparison, value) and line for direct literal checks."""
    clean = IGNORE.sub(lambda m: "\n" * m[0].count("\n") + " ", source)
    breaks = [m.start() for m in re.finditer("\n", clean)]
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
    if locals:
        yield from local_checks(source, set(locals), clean, breaks)


def changes(before, after, fields, offsets, locals=()):
    old = collections.Counter(key for key, _ in checks(before, fields, offsets, locals))
    current = collections.defaultdict(list)
    for key, line in checks(after, fields, offsets, locals):
        current[key].append(line)
    for key in sorted(old.keys() | current.keys()):
        delta = len(current[key]) - old[key]
        if delta:
            yield key, delta, current[key]


def git(*args):
    return subprocess.check_output(["git", *args])


def sources_at(revision, paths):
    """Stream tracked source blobs without checkout or one Git process per file."""
    rows = git("ls-tree", "-rz", revision, "--", *paths).split(b"\0")
    with subprocess.Popen(["git", "cat-file", "--batch"], stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE) as proc:
        for row in filter(None, rows):
            meta, raw = row.split(b"\t", 1)
            mode, kind, oid = meta.split()
            path = raw.decode("utf-8", errors="replace")
            if kind != b"blob" or not mode.startswith(b"100") or PurePosixPath(path).suffix not in EXTENSIONS:
                continue
            proc.stdin.write(oid + b"\n")
            proc.stdin.flush()
            header = proc.stdout.readline().split()
            if len(header) != 3 or header[:2] != [oid, kind]:
                raise RuntimeError(f"Unexpected blob header for {path}")
            size = int(header[2])
            data = proc.stdout.read(size)
            if len(data) != size or proc.stdout.read(1) != b"\n":
                raise RuntimeError(f"Incomplete blob for {path}")
            yield path, data.decode(errors="replace")
        proc.stdin.close()
        if proc.wait():
            raise RuntimeError("git cat-file failed")


# A lexical ranking for projects with names like r203_walk or gh_r601_step.
# It deliberately does not try to resolve macros, indirect calls or includes.
ROOM_CALL = re.compile(r"\b(?P<name>(?:[A-Za-z_]\w*_)?r(?P<room>[0-9a-fA-F]{3})_\w+)\s*\(")
FUNCTION = re.compile(r"\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*$")


def function_bodies(sources):
    """Yield lexical C functions without comments, strings or directives."""
    for path, source in sources:
        clean = IGNORE.sub(lambda m: "\n" * m[0].count("\n") + " ", source)
        clean = re.sub(r"^[ \t]*\#(?:[^\n\\]|\\[^\n]|\\\n)*",
                       lambda m: "\n" * m[0].count("\n"), clean, flags=re.M)
        depth = start = 0
        breaks = [m.start() for m in re.finditer("\n", clean)]
        for token in re.finditer(r"[{};]", clean):
            if token[0] == "{":
                if not depth:
                    signature = FUNCTION.search(clean, start, token.start())
                    body = token.end()
                depth += 1
            elif token[0] == "}" and depth:
                depth -= 1
                if not depth and signature:
                    line = 1 + bisect.bisect_left(breaks, signature.start(1))
                    yield path, line, signature[1], clean[body:token.start()]
            if not depth:
                start = token.end()


def room_callers(sources):
    """Yield distinct room/helper counts and call sites per C function."""
    for path, line, name, body in function_bodies(sources):
        calls = list(ROOM_CALL.finditer(body))
        rooms = {m["room"].lower() for m in calls}
        if rooms:
            yield len(rooms), len({m["name"] for m in calls}), len(calls), path, line, name


def ranked_functions(sources, fields, offsets, locals=()):
    """Rank operations that mix literal comparisons with room-specific calls.

    Keep these two signals distinct. A helper may implement genuine level logic.
    This estimate is for review and never decides coverage or correctness.
    """
    for path, line, name, body in function_bodies(sources):
        direct = sum(1 for _ in checks(body, fields, offsets, locals))
        calls = list(ROOM_CALL.finditer(body))
        rooms = len({m["room"].lower() for m in calls})
        if direct or calls:
            yield direct + len(calls), direct, len(calls), rooms, path, line, name


def function_delta(path, before, after, fields, offsets, locals=()):
    """Compare lexical sites by function. Keep both sides of a move visible.

    Combine same-name conditional definitions within a file. Source locations
    are deliberately excluded from identity so inserting lines creates no churn.
    """
    def sites(source):
        table = collections.defaultdict(collections.Counter)
        for _, _, name, body in function_bodies([(path, source)]):
            table[name].update(key for key, _ in checks(body, fields, offsets, locals))
            table[name].update(m["name"] for m in ROOM_CALL.finditer(body))
        return table

    def counts(counter):
        calls = sum(n for key, n in counter.items() if isinstance(key, str))
        return sum(counter.values()) - calls, calls

    old, new = sites(before), sites(after)
    for name in sorted(old.keys() | new.keys()):
        left, right = old[name], new[name]
        plus, minus = sum((right - left).values()), sum((left - right).values())
        if plus or minus:
            yield plus, minus, path, name, counts(left), counts(right)


# Use functions named by the recovered address. A lexical match is
# evidence to read both callers, never proof that their arguments agree.
RECOVERED_CALL = re.compile(r"\b([A-Za-z_]\w*_[0-9a-fA-F]{8})\s*\(")


def shared_calls(sources):
    """Find repeated sequences of two to six recovered calls in distinct functions."""
    groups = collections.defaultdict(set)
    for path, line, name, body in function_bodies(sources):
        calls = RECOVERED_CALL.findall(body)
        for start in range(len(calls) - 1):
            for count in range(2, min(6, len(calls) - start) + 1):
                seq = tuple(calls[start:start + count])
                if len(set(seq)) > 1:
                    groups[seq].add((path, line, name))
    # A common prefix may occur in more functions than the longer sequence.
    # Suppress shorter runs only when no additional caller would be hidden.
    covered = set()
    rows = []
    for seq, sites in groups.items():
        if len(sites) < 2:
            continue
        for size in range(2, len(seq)):
            for start in range(len(seq) - size + 1):
                short = seq[start:start + size]
                if groups.get(short) == sites:
                    covered.add(short)
        rows.append((seq, tuple(sorted(sites))))
    rows.sort(key=lambda row: (-(len(row[1]) - 1) * len(row[0]), -len(row[1]), row[0]))
    for seq, sites in rows:
        if seq not in covered:
            yield seq, sites


def inventory(sources, fields, offsets, locals=()):
    counts = collections.Counter()
    files = collections.Counter()
    for path, source in sources:
        for (name, _, _), _line in checks(source, fields, offsets, locals):
            counts[name] += 1
            files[path] += 1
    return counts, files


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", help="earlier commit, e.g. HEAD~1")
    parser.add_argument("head", nargs="?")
    parser.add_argument("--inventory", action="store_true", help="rank files in the base revision by direct checks")
    parser.add_argument("--functions", action="store_true",
                        help="rank C functions by direct checks plus calls to room-named helpers")
    parser.add_argument("--shared-calls", action="store_true",
                        help="rank repeated sequences of address-named calls across functions")
    parser.add_argument("--room-callers", action="store_true",
                        help="rank callers by distinct room prefixes in helper names (r123_name)")
    parser.add_argument("--function-delta", action="store_true",
                        help="diff direct checks and room-named calls per function")
    parser.add_argument("--top", type=int, default=12, help="maximum rows in the inventory")
    parser.add_argument("--path", action="append", help="Git path filter, repeatable (default src)")
    parser.add_argument("--field", action="append", help="member name (default room and entry_number)")
    parser.add_argument("--offset", action="append", type=integer, help="offset used by a scalar reader")
    parser.add_argument("--local", action="append", type=identifier, help="bare local identifier, repeatable (opt-in)")
    args = parser.parse_args()
    fields = set(args.field or ("room", "entry_number"))
    offsets = set(args.offset or ())
    locals = set(args.local or ())
    if args.function_delta and (args.functions or args.inventory or args.room_callers
                                or args.shared_calls or args.top < 1):
        parser.error("--function-delta needs a positive limit and no inventory ranking")
    if args.functions and (args.inventory or args.room_callers):
        parser.error("--functions takes one revision and uses its own ranking")
    if args.shared_calls and (args.functions or args.inventory or args.room_callers or args.head or args.top < 1):
        parser.error("--shared-calls requires one revision, a positive limit and no other ranking")
    if args.inventory or args.room_callers or args.functions or args.shared_calls:
        if args.head or args.top < 1:
            parser.error("inventory requires one revision and a positive row limit")
        revision = git("rev-parse", "--verify", "--end-of-options", args.base + "^{commit}").strip().decode()
        if args.shared_calls:
            rows = shared_calls(sources_at(revision, args.path or ["src"]))
            print(f"{revision[:12]} repeated calls, in source order")
            for index, (seq, sites) in enumerate(rows):
                if index == args.top:
                    break
                print(f"{len(sites):4d} callers  " + " -> ".join(seq))
                for path, line, name in sites[:6]:
                    print(f"    {path}:{line} {name}")
                if len(sites) > 6:
                    print(f"    +{len(sites) - 6} more")
            return
        if args.functions:
            rows = ranked_functions(sources_at(revision, args.path or ["src"]), fields, offsets, locals)
            print(f"{revision[:12]} total direct calls rooms  function")
            for total, direct, calls, rooms, path, line, name in sorted(
                    rows, key=lambda r: (-r[0], -r[3], r[4], r[5], r[6]))[:args.top]:
                print(f"{total:6d} {direct:6d} {calls:5d} {rooms:5d}  {path}:{line} {name}")
            return
        if args.room_callers:
            rows = sorted(room_callers(sources_at(revision, args.path or ["src"])),
                          key=lambda r: (-r[0], -r[1], -r[2], r[3], r[4]))
            print(f"{revision[:12]} rooms helpers calls  caller")
            for rooms, names, calls, path, line, caller in rows[:args.top]:
                print(f"{rooms:18d} {names:7d} {calls:5d}  {path}:{line} {caller}")
            return
        counts, files = inventory(sources_at(revision, args.path or ["src"]), fields, offsets, locals)
        print(f"{revision[:12]} direct literal checks {sum(counts.values())} in {len(files)} files")
        for name, total in sorted(counts.items()):
            print(f"{name} {total}")
        for path, count in sorted(files.items(), key=lambda pair: (-pair[1], pair[0]))[:args.top]:
            print(f"{count:6d} {path}")
        return
    base, head = [git("rev-parse", "--verify", "--end-of-options", ref + "^{commit}").strip().decode()
                  for ref in (args.base, args.head or "HEAD")]
    diff = git("diff", "--no-ext-diff", "--no-renames", "--name-status", "-z", base, head, "--",
               *(args.path or ["src"])).decode("utf-8").split("\0")
    added = removed = 0
    rows = []
    for status, path in zip(diff[::2], diff[1::2]):
        if PurePosixPath(path).suffix not in EXTENSIONS:
            continue
        before = "" if status == "A" else git("show", f"{base}:{path}").decode(errors="replace")
        after = "" if status == "D" else git("show", f"{head}:{path}").decode(errors="replace")
        if args.function_delta:
            rows.extend(function_delta(path, before, after, fields, offsets, locals))
            continue
        for (name, op, value), count, lines in changes(before, after, fields, offsets, locals):
            added += max(count, 0)
            removed += max(-count, 0)
            if count > 0:
                sites = ",".join(map(str, lines))
                print(f"{path} +{count} {name} {op} {value:#x} (matching lines {sites})")
    if args.function_delta:
        print(f"{base[:12]}..{head[:12]}  functions changed {len(rows)}")
        print("   added removed    direct     calls  file and function")
        for plus, minus, path, name, old, new in sorted(
                rows, key=lambda r: (-(r[0] + r[1]), -r[0], r[2], r[3]))[:args.top]:
            print(f"{plus:8d}{minus:8d} {old[0]:4d}->{new[0]:<4d} {old[1]:4d}->{new[1]:<4d} {path} {name}")
        return
    print(f"Direct literal checks added {added}, removed {removed}")


if __name__ == "__main__":
    main()
