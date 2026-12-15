"""Check selected project C files with Zig without compiling or linking outputs."""

import argparse
import os
from pathlib import Path
import subprocess
import sys
import time

from compiled_objects import ENV_OVERRIDES, LOCAL_INCLUDE, c_driver


PROJECT = Path(__file__).resolve().parents[1]


def sibling_includes(directory):
    """Reverse literal local .inc edges without walking unrelated source trees."""
    owners = {}
    for path in directory.iterdir():
        if path.suffix not in (".c", ".inc") or path.is_symlink() or not path.is_file():
            continue
        data = path.read_bytes()
        if b".inc" not in data:
            continue
        for name in LOCAL_INCLUDE.findall(data.decode("utf-8-sig")):
            include = Path(name)
            if include.parent == Path(".") and include.suffix == ".inc":
                owners.setdefault(include, set()).add(Path(path.name))
    return owners


def sources(project, names):
    result, directories = {}, {}
    for name in names:
        path = (project / name).resolve()
        relative = path.relative_to(project)
        if (not relative.parts or relative.parts[0] not in ("src", "tests", "tools")
                or path.suffix not in (".c", ".inc") or not path.is_file()):
            raise ValueError(f"expected an existing .c or .inc under src, tests or tools: {name}")
        if path.suffix == ".c":
            result[relative] = None
            continue
        if path.parent not in directories:
            directories[path.parent] = sibling_includes(path.parent)
        edges = directories[path.parent]
        pending, visited, found = [Path(path.name)], set(), set()
        while pending:
            child = pending.pop()
            if child in visited:
                continue
            visited.add(child)
            for owner in edges.get(child, ()):
                if owner.suffix == ".c":
                    found.add(relative.parent / owner)
                else:
                    pending.append(owner)
        if not found:
            raise ValueError(f"no sibling .c includes {relative}, specify the owning .c explicitly")
        result.update(dict.fromkeys(sorted(found)))
    return list(result)


def syntax_command(compiler, path):
    # Zig 0.17.1 cc always adds -c and tries to cache a nonexistent .obj
    # after -fsyntax-only. Use its own Clang front end with the same MinGW
    # headers and defines, without parsing or executing compiler trace output.
    command = c_driver(compiler)
    command[1] = "clang"
    lib = compiler.parent / "lib"
    command.extend(["--no-default-config", "-nostdinc", "-isystem", lib / "include",
                    "-isystem", lib / "libc/include/any-windows-any",
                    "-D__MSVCRT_VERSION__=0xE00", "-D_WIN32_WINNT=0x0a00",
                    "-D__CRT__NO_INLINE", "-DNDEBUG", "-Werror=date-time"])
    if path.parts[0] == "tests":
        command.extend(["-UNDEBUG", "-Isrc/core", "-Isrc/platform", "-Isrc/rooms", "-Isrc/assets"])
    return [*command, "-fsyntax-only", path.as_posix()]


def check(project, names):
    started = time.monotonic()
    files = sources(project, names)
    installed = (project / ".tools").resolve()
    compiler = installed / "zig-x86_64-windows-0.17.1" / "zig.exe"
    if not compiler.is_file():
        raise ValueError(f"missing project compiler: {compiler}")
    cache = installed.parent / ".work/cache"
    env = os.environ.copy()
    for key in (*ENV_OVERRIDES, "CCC_OVERRIDE_OPTIONS"):
        env.pop(key, None)
    for path, keys in (("tmp", ("TMP", "TEMP", "TMPDIR")),
                       ("zig-global", ("ZIG_GLOBAL_CACHE_DIR",)),
                       ("zig-local", ("ZIG_LOCAL_CACHE_DIR",))):
        directory = cache / path
        directory.mkdir(parents=True, exist_ok=True)
        env.update(dict.fromkeys(keys, str(directory)))
    for path in files:
        print(f"Checking {path.as_posix()}", flush=True)
        result = subprocess.run(syntax_command(compiler, path), cwd=project, env=env)
        if result.returncode:
            return result.returncode
    print(f"Syntax OK ({len(files)} checked, {time.monotonic() - started:.2f}s)")
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="+", help=(
        "Project .c files or .inc fragments. Only quoted includes through sibling .c/.inc "
        "files are followed. Specify .c directly for other include layouts."))
    try:
        return check(PROJECT, parser.parse_args().paths)
    except (ValueError, OSError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    sys.exit(main())
