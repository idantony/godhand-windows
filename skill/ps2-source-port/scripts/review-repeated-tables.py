"""Find repeated ordered integer tables in authored C and C++ sources.

This is a review aid. Preserve order and repeated values, which may encode
probability. Verify the source dispatch, resources and side effects separately.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import re

IGNORE = re.compile(r'''//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*' ''', re.S | re.X)
ARRAY = re.compile(r"\b([A-Za-z_]\w*)\s*(?:\[[^\];{}]*\]\s*)+=\s*\{([^;{}]*)\}\s*;")
NUMBER = re.compile(r"(?:0[xX][0-9a-fA-F]+|0[0-7]*|[1-9][0-9]*)[uUlL]*")


def tables(text, minimum):
    def mask(match):
        token = match[0]
        # Keep strings distinct from comments. An initializer with a string is not numeric.
        return ("\n" * token.count("\n")) + (" " if token[0] == "/" else "?")

    clean = IGNORE.sub(mask, text)
    for match in ARRAY.finditer(clean):
        parts = [s.strip() for s in match[2].strip().removesuffix(",").split(",")]
        if len(parts) < minimum or not all(NUMBER.fullmatch(s) for s in parts):
            continue
        values = []
        for part in parts:
            value = part.rstrip("uUlL")
            values.append(int(value, 8 if re.fullmatch(r"0[0-7]+", value) else 0))
        if len(set(values)) > 1:
            yield tuple(values), match[1], 1 + clean.count("\n", 0, match.start())


def repeated(files, minimum=6):
    groups = defaultdict(list)
    for name, text in files:
        for values, symbol, line in tables(text, minimum):
            groups[values].append((name, line, symbol))
    matches = [(values, sorted(sites)) for values, sites in groups.items() if len(sites) > 1]
    return sorted(matches, key=lambda item: (-len(item[1]), -len(item[0]), item[1]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="One authored source directory, e.g. src/core")
    parser.add_argument("--minimum", type=int, default=6)
    parser.add_argument("--limit", type=int, default=12)
    args = parser.parse_args()
    if not args.source.is_dir() or args.minimum < 2 or args.limit < 1:
        parser.error("Provide a directory, minimum length >= 2, and positive result limit")
    files = ((p.relative_to(args.source).as_posix(), p.read_text(encoding="utf-8"))
             for p in args.source.rglob("*")
             if p.suffix in (".c", ".h", ".cpp", ".hpp", ".inc") and p.is_file() and not p.is_symlink())
    matches = repeated(files, args.minimum)
    print(f"{len(matches)} repeated tables, {sum(len(m) for _, m in matches)} definitions")
    for values, sites in matches[:args.limit]:
        prefix = " ".join(hex(n) for n in values[:12])
        print(f"{len(sites)} copies of {len(values)} entries  {prefix}{' ...' if len(values) > 12 else ''}")
        for name, line, symbol in sites:
            print(f"  {name}:{line}  {symbol}")


if __name__ == "__main__":
    main()
