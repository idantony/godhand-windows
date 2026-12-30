"""Build the main program and inspection tools in two stable, shared-cache roots."""
import argparse
import datetime
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import threading

from compiled_objects import OBJECT_CACHE_DIRECTORY, source_hashes
from windows_link_inputs import archive_link_response
from workspace_paths import work_root, windows_build_report, overlaps_authored_tree

PROJECT = Path(__file__).resolve().parents[1]
TOOL_TARGETS = ("startup-qa", "startup-cpu-qa", "startup-waypoint-qa", "mc-frame", "title-ui", "model-qa",
                "world-qa", "scene-message-qa", "mc-groups-qa", "polygon-qa", "save-map-qa", "window-qa")


NATIVE_GROUPS = ("all", "test-tools", "native-tests")


def build_commands(args, project=None):
    project = PROJECT if project is None else project
    root = work_root(project)
    main_root = root / "builds/main"
    tools_root = root / "builds/test-tools"
    compiler = args.compiler or (project / ".tools").resolve() / "zig-x86_64-windows-0.17.1/zig.exe"
    common = ["--compiler", str(compiler.resolve()), "--jobs", str(args.jobs),
              "--compiler-cache", str((args.compiler_cache or root / "cache/zig-global").resolve()),
              "--object-cache", str((args.object_cache or root / OBJECT_CACHE_DIRECTORY).resolve())]
    verification = [sys.executable, "-B", str(project / "tools/build-native.py"),
                    "--scratch", str(tools_root), *common]
    verification.extend(["--test-jobs", str(getattr(args, "test_jobs", 1))])
    if getattr(args, "private_independent_tests", False):
        verification.append("--private-independent-tests")
    if getattr(args, "pipeline_native_tests", False):
        verification.append("--pipeline-native-tests")
    if getattr(args, "publish_modules_after_link", False):
        verification.append("--publish-modules-after-link")
    if getattr(args, "precompile_focus_on_wait", False):
        verification.append("--precompile-focus-on-wait")
    for name in args.focus:
        verification.extend(["--focus", name])
    if args.hardware_audio:
        verification.append("--hardware-audio")
    if getattr(args, "keep_going", False):
        verification.append("--keep-going")
    for option in ("reuse_test_executables", "reuse_frozen_test_executables", "no_test_executable_reuse"):
        if getattr(args, option, False):
            verification.append("--" + option.replace("_", "-"))
    if args.archive_report is not None:
        verification.extend(["--archive-report", str(args.archive_report.resolve())])
    for name in ("movie_codec", "adx_reference_wave", "event_adx_reference_wave"):
        value = getattr(args, name)
        if value is not None:
            verification.extend(["--" + name.replace("_", "-"), str(value.resolve())])
    commands = [verification] if args.only in NATIVE_GROUPS else []
    targets = []
    if args.only in ("all", "main"):
        targets.append(("native", main_root))
    if args.only in ("all", "test-tools", "windows-tools"):
        targets.extend((target, tools_root) for target in TOOL_TARGETS)
    elif args.only in TOOL_TARGETS:
        targets.append((args.only, tools_root))
    for target, scratch in targets:
        command = [sys.executable, "-B", str(project / "tools/build-windows.py"),
                   "--target", target, "--scratch", str(scratch), *common]
        if args.sdk_lib:
            command.extend(["--sdk-lib", str(args.sdk_lib.resolve())])
        commands.append(command)
    return commands


def file_sha256(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def verify_windows_report(data, target, build_directory=None, archived_directory=None):
    """Validate a built report without launching its executable."""
    if not isinstance(data, dict) or data.get("target") != target or data.get("status") != "built":
        raise ValueError("Windows report target/status mismatch")
    steps = data.get("steps")
    if not isinstance(steps, list) or not steps or any(not isinstance(step, dict) or step.get("returncode") != 0 for step in steps):
        raise ValueError("Windows report contains an invalid or failed step")
    executable = Path(data["executable"]).resolve()
    if build_directory is not None and executable.parent != build_directory.resolve():
        raise ValueError("Windows executable escaped its target build directory")
    verified = executable
    if archived_directory is not None and data.get("archived_executable"):
        verified = Path(data["archived_executable"]).resolve()
        if verified != (archived_directory / executable.name).resolve():
            raise ValueError("Archived executable escaped its private directory")
    if file_sha256(verified) != data["executable_sha256"]:
        raise ValueError("Windows executable SHA-256 mismatch")
    return {"executable": str(executable), "executable_sha256": data["executable_sha256"]}


def report_stamp(path):
    if not path.exists():
        return None
    stat = path.stat()
    return stat.st_mtime_ns, stat.st_ctime_ns, stat.st_size, file_sha256(path)


def keep_verified_executable(data, project, directory):
    sources = data["source_sha256"]
    if (not isinstance(sources, dict) or not sources
            or any(not name or Path(name).anchor or ".." in Path(name).parts for name in sources)):
        raise ValueError("Invalid Windows source manifest")
    if source_hashes(project, sources) != sources:
        raise ValueError("Windows report sources differ from the requested project")
    executable = Path(data["executable"])
    if data.get("archived_executable"):
        saved = Path(data["archived_executable"]).resolve()
        if saved != (directory / executable.name).resolve() or file_sha256(saved) != data["executable_sha256"]:
            raise ValueError("Archived executable path/SHA-256 mismatch")
        return str(saved)
    payload = executable.read_bytes()
    if hashlib.sha256(payload).hexdigest() != data["executable_sha256"]:
        raise ValueError("Windows executable changed before archiving")
    saved = directory / executable.name
    partial = saved.with_suffix(saved.suffix + ".partial")
    stream = partial.open("xb")
    try:
        with stream:
            stream.write(payload)
        partial.rename(saved)
    finally:
        partial.unlink(missing_ok=True)
    return str(saved)


def run_windows_archived(command, directory, project=None, keep_executable=False):
    project = PROJECT if project is None else project
    target = command[command.index("--target") + 1]
    scratch = Path(command[command.index("--scratch") + 1])
    fixed_report = windows_build_report(scratch, target)
    destination = directory / target
    destination.mkdir()
    private_report = destination / "build-report.json"
    command = [*command, "--archive-build-report", str(private_report)]
    if keep_executable:
        command.append("--keep-archive-executable")
    receipt = {"target": target, "command": command, "fixed_report": str(fixed_report),
               "started_utc": datetime.datetime.now(datetime.timezone.utc).isoformat()}
    print(f"Windows {target}: starting; logs in {destination}", flush=True)
    errors = []

    def tee(pipe, log, display):
        try:
            for line in iter(pipe.readline, b""):
                log.write(line)
                log.flush()
                display.write(line.decode("utf-8", errors="replace"))
                display.flush()
        except Exception as error:
            errors.append(str(error))
        finally:
            pipe.close()

    with (destination / "stdout.log").open("xb") as stdout, (destination / "stderr.log").open("xb") as stderr:
        try:
            child = subprocess.Popen(command, cwd=project, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            readers = [threading.Thread(target=tee, args=(pipe, log, display))
                       for pipe, log, display in ((child.stdout, stdout, sys.stdout),
                                                  (child.stderr, stderr, sys.stderr))]
            for reader in readers:
                reader.start()
            receipt["returncode"] = child.wait()
            for reader in readers:
                reader.join()
        except OSError as error:
            receipt.update(returncode=1, launch_error=str(error))
            stderr.write((str(error) + "\n").encode("utf-8"))
    receipt["report_fresh"] = private_report.exists()
    if receipt["report_fresh"]:
        report_bytes = private_report.read_bytes()
        receipt["report_sha256"] = hashlib.sha256(report_bytes).hexdigest()
    if not receipt["returncode"]:
        try:
            if errors:
                raise ValueError("Could not retain/display child output: " + "; ".join(errors))
            if not receipt["report_fresh"]:
                raise ValueError("No newly generated Windows build report")
            data = json.loads(report_bytes)
            created = datetime.datetime.fromisoformat(data["created_utc"])
            if created < datetime.datetime.fromisoformat(receipt["started_utc"]):
                raise ValueError("Windows report predates this child invocation")
            receipt.update(verify_windows_report(data, target, fixed_report.parent, destination))
            receipt["link_response"] = archive_link_response(data, destination)
            if keep_executable:
                receipt["archived_executable"] = keep_verified_executable(data, project, destination)
        except (KeyError, OSError, TypeError, ValueError) as error:
            receipt["validation_error"] = str(error)
            receipt["returncode"] = 1
    receipt["finished_utc"] = datetime.datetime.now(datetime.timezone.utc).isoformat()
    for name in ("stdout.log", "stderr.log"):
        receipt[name + "_sha256"] = file_sha256(destination / name)
    (destination / "receipt.json").write_text(json.dumps(receipt, indent=2) + "\n", encoding="utf-8")
    print(f"Windows {target}: exit {receipt['returncode']}", flush=True)
    return receipt["returncode"]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--only", choices=(*NATIVE_GROUPS, "main", "windows-tools", *TOOL_TARGETS),
                        default="all", help="choose the full build, a group, or a single Windows tool")
    parser.add_argument("--focus", action="append", default=[], metavar="TEST",
                        help="with --only native-tests, select a native test (repeatable)")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--test-jobs", type=int, default=1,
                        help="Reviewed native extra-test processes (1..4); >1 requires full --keep-going")
    for name in ("compiler", "compiler-cache", "object-cache", "sdk-lib", "movie-codec",
                 "adx-reference-wave", "event-adx-reference-wave"):
        parser.add_argument("--" + name, type=Path)
    parser.add_argument("--hardware-audio", action="store_true")
    parser.add_argument("--keep-going", action="store_true",
                        help="finish independent native tests after failures; still fail the report")
    parser.add_argument("--private-independent-tests", action="store_true",
                        help="run reviewed native tests privately after releasing the shared build lock")
    parser.add_argument("--pipeline-native-tests", action="store_true",
                        help="overlap serial tests with later links in focused or full non-device verification")
    parser.add_argument("--publish-modules-after-link", action="store_true",
                        help="share verified production objects while focused tests are still running")
    parser.add_argument("--precompile-focus-on-wait", action="store_true",
                        help="experimentally compile one split test object only on native writer contention")
    reuse = parser.add_mutually_exclusive_group()
    reuse.add_argument("--reuse-test-executables", action="store_true",
                       help="opt in to verified in-place native test EXE reuse; every test runs")
    reuse.add_argument("--reuse-frozen-test-executables", action="store_true",
                       help="opt in to authenticated clean-freeze equivalence and file prefix mapping")
    reuse.add_argument("--no-test-executable-reuse", action="store_true",
                       help="explicitly retain the default native compile/link path")
    parser.add_argument("--archive-report", type=Path, metavar="FRESH_PATH",
                        help="preserve the native verification report in a new file (never overwrite)")
    parser.add_argument("--windows-report-dir", type=Path, metavar="FRESH_DIR",
                        help="archive each Windows target report and live stdout/stderr in a new directory")
    parser.add_argument("--keep-executable", action="store_true",
                        help="also keep a verified Windows executable beside each archived target receipt")
    args = parser.parse_args(argv)
    if not 1 <= args.test_jobs <= 4:
        parser.error("--test-jobs must be in 1..4")
    if args.test_jobs > 1 and (args.only not in NATIVE_GROUPS or not args.keep_going or args.focus):
        parser.error("--test-jobs >1 requires full native verification with --keep-going")
    if args.focus and args.only != "native-tests":
        parser.error("--focus requires --only native-tests")
    if args.publish_modules_after_link and (not args.focus or not args.archive_report):
        parser.error("--publish-modules-after-link requires --focus and --archive-report")
    if args.precompile_focus_on_wait and not args.focus:
        parser.error("--precompile-focus-on-wait requires --only native-tests and --focus")
    if (args.reuse_test_executables or args.reuse_frozen_test_executables or args.no_test_executable_reuse) and args.only not in NATIVE_GROUPS:
        parser.error("test executable reuse options require native verification")
    if args.keep_going and args.only not in NATIVE_GROUPS:
        parser.error("--keep-going requires native verification")
    if args.private_independent_tests and (args.only not in NATIVE_GROUPS or not args.keep_going or not args.archive_report):
        parser.error("--private-independent-tests requires native verification, --keep-going and --archive-report")
    if args.pipeline_native_tests:
        focused_pipeline = (args.focus and args.keep_going and args.archive_report and
                            not args.private_independent_tests)
        full_pipeline = args.private_independent_tests and not args.focus and not args.hardware_audio
        if (not (focused_pipeline or full_pipeline) or not 2 <= args.jobs <= 4 or
                args.movie_codec or args.adx_reference_wave or args.event_adx_reference_wave):
            parser.error("--pipeline-native-tests requires 2..4 jobs, no movie/WAV inputs and either "
                         "--focus --keep-going --archive-report without private tests or "
                         "a full non-device --private-independent-tests run")
    if args.only == "native-tests" and args.windows_report_dir is not None:
        parser.error("use --archive-report for native-tests")
    if args.keep_executable and args.windows_report_dir is None:
        parser.error("--keep-executable requires --windows-report-dir")
    if not 1 <= args.jobs <= 16:
        parser.error("--jobs must be in 1..16")
    if args.archive_report is not None:
        if args.only not in NATIVE_GROUPS:
            parser.error("--archive-report requires native verification; use --only all, test-tools or native-tests")
        if args.archive_report.exists():
            parser.error("--archive-report must be a new file; existing evidence is preserved")
    if args.windows_report_dir is not None:
        args.windows_report_dir = args.windows_report_dir.resolve()
        if overlaps_authored_tree(args.windows_report_dir, PROJECT.resolve()):
            parser.error("Windows reports must stay outside authored source directories")
        try:
            args.windows_report_dir.mkdir(parents=True, exist_ok=False)
        except OSError as error:
            parser.error("--windows-report-dir must be a new directory: " + str(error))
    for command in build_commands(args):
        print(subprocess.list2cmdline(command), flush=True)
        if args.windows_report_dir is not None and "--target" in command:
            returncode = run_windows_archived(command, args.windows_report_dir, keep_executable=args.keep_executable)
        else:
            returncode = subprocess.run(command, cwd=PROJECT).returncode
        if returncode:
            return returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
