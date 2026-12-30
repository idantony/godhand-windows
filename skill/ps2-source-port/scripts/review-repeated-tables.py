"""Find repeated ordered integer tables in authored C and C++ sources.

This is a review aid. Preserve order and repeated values, which may encode
probability. Verify the source dispatch, resources and side effects separately.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import re

IGNORE = re.compile(r'''//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*' ''', re.S | re.X)
ARRAY = re.compile(r"\b([A-Za-z_]\w*)\s*(?:\[[^\];{}]*\]\s*)+=\s*\{([^;{}]*)\}\s*(?=[,;])")
NUMBER = re.compile(r"(?:0[xX][0-9a-fA-F]+|0[0-7]*|[1-9][0-9]*)[uUlL]*")


def tables(text, minimum):
    def mask(match):
        token = match[0]
        # Keep strings distinct from comments. An initializer with a string is not numeric.
        return ("\n" * token.count("\n")) + (" " if token[0] == "/" else "?")

    clean = IGNORE.sub(mask, text)
    line, cursor = 1, 0
    for match in ARRAY.finditer(clean):
        parts = [s.strip() for s in match[2].strip().removesuffix(",").split(",")]
        if len(parts) < minimum or not all(NUMBER.fullmatch(s) for s in parts):
            continue
        values = []
        for part in parts:
            value = part.rstrip("uUlL")
            values.append(int(value, 8 if re.fullmatch(r"0[0-7]+", value) else 0))
        if len(set(values)) > 1:
            line += clean.count("\n", cursor, match.start())
            cursor = match.start()
            yield tuple(values), match[1], line


def repeated(files, minimum=6):
    groups = defaultdict(list)
    for name, text in files:
        for values, symbol, line in tables(text, minimum):
            groups[values].append((name, line, symbol))
    matches = [(values, sorted(sites)) for values, sites in groups.items() if len(sites) > 1]
    return sorted(matches, key=lambda item: (-len(item[1]), -len(item[0]), item[1]))


def shared_runs(files, minimum=6):
    """Find ordered runs in different tables, even with extra rows at either end.

    Index fixed-size windows, then extend a common run once per distinct
    starting group. No pairwise table comparison or reordering of values.
    """
    if minimum < 2:
        raise ValueError("a run needs at least two entries")
    groups = defaultdict(list)
    for name, text in files:
        for values, symbol, line in tables(text, minimum):
            for start in range(len(values) - minimum + 1):
                key = values[start:start + minimum]
                if len(set(key)) > 1:
                    groups[key].append((values, start, name, line, symbol))
    matches = []
    for key, hits in groups.items():
        if len(hits) < 2 or all(h[0] == hits[0][0] for h in hits[1:]):
            continue
        # A preceding window already represents the same group, unless
        # that window was constant and therefore excluded.
        if all(start for values, start, *_ in hits):
            left = {values[start - 1] for values, start, *_ in hits}
            if len(left) == 1:
                previous = (next(iter(left)),) + key[:-1]
                if len(groups.get(previous, ())) == len(hits):
                    continue
        width = minimum
        while all(start + width < len(values) for values, start, *_ in hits):
            if len({values[start + width] for values, start, *_ in hits}) != 1:
                break
            width += 1
        base, offset = hits[0][:2]
        sites = sorted((name, line, f"{symbol}[{start}:{start + width}]")
                       for _, start, name, line, symbol in hits)
        matches.append((base[offset:offset + width], sites))
    return sorted(matches, key=lambda item: (-len(item[1]), -len(item[0]), item[1]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="One authored source directory, e.g. src/core")
    parser.add_argument("--minimum", type=int, default=6)
    parser.add_argument("--limit", type=int, default=12)
    parser.add_argument("--shared-runs", action="store_true",
                        help="Look for ordered fragments shared by distinct tables. "
                             "Positions are zero-based, end exclusive. Constant windows are ignored.")
    args = parser.parse_args()
    if not args.source.is_dir() or args.minimum < 2 or args.limit < 1:
        parser.error("Provide a directory, minimum length >= 2, and positive result limit")
    files = ((p.relative_to(args.source).as_posix(), p.read_text(encoding="utf-8"))
             for p in args.source.rglob("*")
             if p.suffix in (".c", ".h", ".cpp", ".hpp", ".inc") and p.is_file() and not p.is_symlink())
    if args.shared_runs:
        matches = shared_runs(files, args.minimum)
        print(f"{len(matches)} shared runs, {sum(len(m) for _, m in matches)} occurrences")
    else:
        matches = repeated(files, args.minimum)
        print(f"{len(matches)} repeated tables, {sum(len(m) for _, m in matches)} definitions")
    for values, sites in matches[:args.limit]:
        prefix = " ".join(hex(n) for n in values[:12])
        print(f"{len(sites)} copies of {len(values)} entries  {prefix}{' ...' if len(values) > 12 else ''}")
        for name, line, symbol in sites:
            print(f"  {name}:{line}  {symbol}")


if __name__ == "__main__":
    main()
