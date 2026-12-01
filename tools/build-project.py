"""Build the main program and inspection tools in two stable, shared-cache roots."""
import argparse
from pathlib import Path
import subprocess
import sys

from compiled_objects import OBJECT_CACHE_DIRECTORY
from workspace_paths import work_root

PROJECT = Path(__file__).resolve().parents[1]
TOOL_TARGETS = ("startup-qa", "startup-cpu-qa", "mc-frame", "title-ui", "model-qa",
                "world-qa", "scene-message-qa", "save-map-qa")


def build_commands(args, project=PROJECT):
    root = work_root(project)
    main_root = root / "builds/main"
    tools_root = root / "builds/test-tools"
    compiler = args.compiler or (project / ".tools").resolve() / "zig-x86_64-windows-0.17.1/zig.exe"
    common = ["--compiler", str(compiler.resolve()), "--jobs", str(args.jobs),
              "--compiler-cache", str((args.compiler_cache or root / "cache/zig-global").resolve()),
              "--object-cache", str((args.object_cache or root / OBJECT_CACHE_DIRECTORY).resolve())]
    verification = [sys.executable, "-B", str(project / "tools/build-native.py"),
                    "--scratch", str(tools_root), *common]
    if args.hardware_audio:
        verification.append("--hardware-audio")
    if args.archive_report is not None:
        verification.extend(["--archive-report", str(args.archive_report.resolve())])
    for name in ("movie_codec", "adx_reference_wave", "event_adx_reference_wave"):
        value = getattr(args, name)
        if value is not None:
            verification.extend(["--" + name.replace("_", "-"), str(value.resolve())])
    commands = [verification] if args.only in ("all", "test-tools") else []
    targets = []
    if args.only in ("all", "main"):
        targets.append(("native", main_root))
    if args.only in ("all", "test-tools"):
        targets.extend((target, tools_root) for target in TOOL_TARGETS)
    for target, scratch in targets:
        command = [sys.executable, "-B", str(project / "tools/build-windows.py"),
                   "--target", target, "--scratch", str(scratch), *common]
        if args.sdk_lib:
            command.extend(["--sdk-lib", str(args.sdk_lib.resolve())])
        commands.append(command)
    return commands


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--only", choices=("all", "main", "test-tools"), default="all")
    parser.add_argument("--jobs", type=int, default=4)
    for name in ("compiler", "compiler-cache", "object-cache", "sdk-lib", "movie-codec",
                 "adx-reference-wave", "event-adx-reference-wave"):
        parser.add_argument("--" + name, type=Path)
    parser.add_argument("--hardware-audio", action="store_true")
    parser.add_argument("--archive-report", type=Path, metavar="FRESH_PATH",
                        help="preserve the native verification report in a new file (never overwrite)")
    args = parser.parse_args(argv)
    if not 1 <= args.jobs <= 16:
        parser.error("--jobs must be in 1..16")
    if args.archive_report is not None:
        if args.only == "main":
            parser.error("--archive-report requires native verification; use --only all or test-tools")
        if args.archive_report.exists():
            parser.error("--archive-report must be a new file; existing evidence is preserved")
    for command in build_commands(args):
        print(subprocess.list2cmdline(command), flush=True)
        result = subprocess.run(command, cwd=PROJECT)
        if result.returncode:
            return result.returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
