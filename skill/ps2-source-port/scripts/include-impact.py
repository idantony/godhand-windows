"""Estimate the reach of a C/C++ change in the current working tree.

Use tracked sources and project-local quoted includes only. Conditional
includes count as possible edges. This estimate never selects or skips tests.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import posixpath
import re
import subprocess

SOURCE = (".c", ".cpp", ".cc", ".cxx")
TEXT = SOURCE + (".h", ".hpp", ".inc", ".inl")
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"\r\n]+)"', re.M)


def graph(root, paths, search):
    parents = defaultdict(set)
    for child in sorted(paths):
        if not child.endswith(TEXT):
            continue
        path = root / child
        if not path.is_file() or path.is_symlink():
            continue
        with path.open(encoding="utf-8", errors="replace") as stream:
            names = INCLUDE.findall(stream.read())
        for name in names:
            for base in [posixpath.dirname(child), *search]:
                key = posixpath.normpath(posixpath.join(base, name.replace("\\", "/")))
                if key in paths:
                    parents[key].add(child)
                    break
    return parents


def reach(parents, changed):
    pending = [changed]
    seen = set()
    while pending:
        path = pending.pop()
        if path in seen:
            continue
        seen.add(path)
        pending.extend(parents.get(path, ()))
    return {key for key in seen if key.endswith(SOURCE)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="+", help="Project-relative files to compare")
    parser.add_argument("-I", dest="includes", action="append", help="Project-relative search path, repeatable")
    parser.add_argument("--list", action="store_true", help="Print every affected translation unit")
    args = parser.parse_args()
    root = Path(subprocess.check_output(["git", "rev-parse", "--show-toplevel"], text=True).strip())
    inventory = subprocess.check_output(["git", "ls-files", "-z", "--", "src", "tests"], cwd=root)
    paths = set(inventory.decode("utf-8").split("\0")) - {""}
    queries = list(dict.fromkeys(posixpath.normpath(k.replace("\\", "/")) for k in args.paths))
    unknown = set(queries) - paths
    if unknown:
        parser.error("Expected tracked files in src or tests, got " + ", ".join(sorted(unknown)))
    parents = graph(root, paths, args.includes or ["src/core", "src/platform", "src/assets", "src/rooms"])
    impacts = {key: reach(parents, key) for key in queries}
    affected = set().union(*impacts.values())
    print("units  unique  changed file")
    for key, clients in impacts.items():
        others = set().union(*(hits for name, hits in impacts.items() if name != key))
        print(f"{len(clients):5}  {len(clients - others):6}  {key}")
    tests = sum(path.startswith("tests/") for path in affected)
    print(f"{len(affected)} possible recompiles across {len(affected) - tests} source and {tests} test units")
    if args.list:
        print("\n".join(sorted(affected)))


if __name__ == "__main__":
    main()
