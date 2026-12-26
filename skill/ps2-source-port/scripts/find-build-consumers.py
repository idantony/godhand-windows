"""Find C/C++ entry files which include a changed local header or fragment."""
import argparse
from collections import defaultdict, deque
import json
from pathlib import Path, PurePosixPath
import posixpath
import re
import subprocess


UNITS = {".c", ".cc", ".cpp", ".cxx"}
EXTENSIONS = UNITS | {".inc", ".h", ".hpp", ".inl", ".hh"}
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"\r\n]+)"', re.M)


def local_name(name):
    path = PurePosixPath(str(name).replace("\\", "/"))
    if path.is_absolute() or not path.parts or ".." in path.parts or ":" in str(path):
        raise ValueError(f"Expected a project-relative path, got {name!r}")
    return str(path)


def tracked_sources(root, folders):
    paths = subprocess.check_output(
        ["git", "-C", str(root), "ls-files", "-z", "--cached", "--others",
         "--exclude-standard", "--", *map(local_name, folders)]
    )
    for entry in paths.split(b"\0"):
        if entry:
            name = local_name(entry.decode("utf-8"))
            if PurePosixPath(name).suffix.lower() in EXTENSIONS:
                yield name


def consumers(files, changed, include_dirs=()):
    """Return a shortest quoted-include chain per changed path and consuming unit.

    Input is a mapping of POSIX paths to source strings, so a caller can
    inspect staged edits before the working tree contains them.
    """
    changed = sorted(set(map(local_name, changed)))
    missing = set(changed).difference(files)
    if missing:
        raise ValueError("Missing changed sources " + ", ".join(sorted(missing)))
    search = [local_name(folder) for folder in include_dirs]
    reverse = defaultdict(set)
    for name, body in files.items():
        parent = posixpath.dirname(name)
        for literal in INCLUDE.findall(body):
            for folder in [parent, *search]:
                target = posixpath.normpath(posixpath.join(folder, literal.replace("\\", "/")))
                if target in files:
                    reverse[target].add(name)
                    break
    results = {}
    for name in changed:
        found = {}
        pending = deque([[name]])
        seen = {name}
        while pending:
            chain = pending.popleft()
            here = chain[-1]
            if PurePosixPath(here).suffix.lower() in UNITS:
                found[here] = list(reversed(chain))
            for consumer in sorted(reverse[here] - seen):
                seen.add(consumer)
                pending.append(chain + [consumer])
        results[name] = found
    return results


def inspect(root, changed, folders=("src",), include_dirs=(), overlay=None):
    root = Path(root).resolve(strict=True)
    files = dict(overlay or {})
    for name in tracked_sources(root, folders):
        if name in files:
            continue
        path = root / name
        if not path.is_file() or path.is_symlink():
            continue
        if not path.resolve().is_relative_to(root):
            raise ValueError("Source outside repository " + name)
        files[name] = path.read_text(encoding="utf-8-sig")
    return consumers(files, changed, include_dirs)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("changed", nargs="+")
    parser.add_argument("--root", type=Path, default=Path.cwd())
    parser.add_argument("--folder", action="append", help="Git source folder, defaults to src")
    parser.add_argument("-I", dest="includes", action="append", default=[])
    args = parser.parse_args()
    report = inspect(args.root, args.changed, args.folder or ["src"], args.includes)
    print(json.dumps(report, indent=2, ensure_ascii=False))
    return 0 if all(report.values()) else 1


if __name__ == "__main__":
    raise SystemExit(main())
