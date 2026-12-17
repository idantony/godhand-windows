"""Copy authored source into an immutable verification workspace.

Workers can continue editing E: while a complete build/tests run on this copy.
The receipt identifies exact bytes; this is not a verification result itself.
Original game data/tool installations are borrowed through read-only usage.
"""
import argparse
import datetime
import hashlib
import importlib.util
import json
import os
import stat
from pathlib import Path, PurePosixPath
import shutil
import subprocess
import tempfile

from workspace_paths import work_root

PROJECT = Path(__file__).resolve().parents[1]
SCRATCH = work_root(PROJECT)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def dependency_records(value):
    """Accept the original digest map or worker file/size records."""
    if isinstance(value, dict):
        rows = [{"path": path, "sha256": sha} for path, sha in value.items()]
    elif isinstance(value, list):
        rows = value
    else:
        raise ValueError("dependency_files must be a digest map or file records")
    result = []
    seen = set()
    for row in rows:
        if not isinstance(row, dict):
            raise ValueError("Invalid dependency file record")
        name, sha, size = row.get("path"), row.get("sha256"), row.get("bytes")
        if (not isinstance(name, str) or not name or name in seen
                or not isinstance(sha, str) or len(sha) != 64
                or any(c not in "0123456789abcdef" for c in sha)
                or ("bytes" in row and (type(size) is not int or size < 0))):
            raise ValueError("Invalid or duplicate dependency file record")
        seen.add(name)
        result.append((name, sha, size))
    return result


def overlay_receipt(value):
    """Read worker digest pairs without rewriting their frozen receipt."""
    entries = value.get("files") if isinstance(value, dict) else None
    if isinstance(entries, list) and value.get("schema", 1) == 1:
        declared = value.get("supersedes", {})
        if not isinstance(declared, dict):
            raise ValueError("Invalid overlay predecessor map")
        rows = []
        for entry in entries:
            if not isinstance(entry, dict):
                raise ValueError("Invalid overlay file record")
            name = entry.get("relative", entry.get("path"))
            if not isinstance(name, str) or not name:
                raise ValueError("Invalid overlay file path")
            row = {"path": name, "overlay": entry.get("sha256", entry.get("overlay_sha256"))}
            if "relative" in entry:
                if "supersedes" not in entry:
                    raise ValueError("Missing worker overlay predecessor")
                previous = entry["supersedes"]
                if previous is not None and (not isinstance(previous, dict) or not isinstance(previous.get("sha256"), str)):
                    raise ValueError("Invalid worker overlay predecessor")
                row["base"] = None if previous is None else previous["sha256"]
            elif "base_sha256" in entry:
                row["base"] = entry["base_sha256"]
            if name in declared:
                if "base" in row and normalized_hash(row["base"], name, optional=True) != normalized_hash(
                        declared[name], name, optional=True):
                    raise ValueError("Conflicting overlay predecessors for " + name)
                row["base"] = declared[name]
            if "bytes" in entry:
                row["bytes"] = entry["bytes"]
            rows.append(row)
        if set(declared) - {row["path"] for row in rows}:
            raise ValueError("Unmatched predecessor in overlay receipt")
    elif isinstance(value, list):
        rows = value
    elif isinstance(value, dict) and isinstance(value.get("files"), dict):
        rows = []
        for name, pair in value["files"].items():
            if not isinstance(pair, dict) or "base_sha256" not in pair:
                raise ValueError("Invalid overlay hash pair")
            rows.append({"path": name, "base": pair.get("base_sha256"), "overlay": pair.get("overlay_sha256")})
    else:
        raise ValueError("Unsupported overlay bundle receipt")
    files, predecessors, seen = [], {}, set()
    for row in rows:
        if not isinstance(row, dict) or ("base" not in row and not isinstance(entries, list)):
            raise ValueError("Invalid overlay hash pair")
        name = row.get("path")
        if not isinstance(name, str) or not name or name in seen:
            raise ValueError("Invalid or duplicate overlay file path")
        seen.add(name)
        if "base" in row:
            predecessors[name] = normalized_hash(row["base"], name, optional=True)
        files.append({"path": name, "sha256": normalized_hash(row.get("overlay"), name)})
        if "bytes" in row:
            if type(row["bytes"]) is not int or row["bytes"] < 0:
                raise ValueError("Invalid overlay byte count for " + name)
            files[-1]["bytes"] = row["bytes"]
    dependencies = value.get("dependency_files", {}) if isinstance(value, dict) else {}
    return {"schema": 1, "files": files, "dependency_files": dependencies}, predecessors


def normalized_hash(value, name, *, optional=False):
    if value is None and optional:
        return None
    if (not isinstance(value, str) or len(value) != 64
            or any(char not in "0123456789abcdefABCDEF" for char in value)):
        raise ValueError("Invalid predecessor or replacement SHA-256 for " + name)
    return value.lower()


def clean_head_inputs(project, raw_hashes=None):
    """Inventory only Git-visible paths; never recurse into ignored resources."""
    def git(*args, **kwargs):
        return subprocess.check_output(['git', *args], cwd=project, **kwargs)
    head = git('rev-parse', '--verify', 'HEAD').decode().strip()
    tree = git('rev-parse', 'HEAD^{tree}').decode().strip()
    if git('status', '--porcelain=v1', '-z', '--untracked-files=all', '--ignore-submodules=none'):
        raise ValueError('Clean Git HEAD mode requires no tracked changes or nonignored untracked files')
    spec = importlib.util.spec_from_file_location('freeze_public_scope', Path(__file__).with_name('check-public-tree.py'))
    scope = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(scope)
    paths, blobs, borrowed = {}, {}, []
    for row in git('ls-tree', '-r', '-z', head).split(b'\0'):
        if not row:
            continue
        meta, encoded = row.split(b'\t', 1)
        mode, kind, oid = meta.split()
        name = encoded.decode('utf-8')
        relative = PurePosixPath(name)
        if name == 'reference/.gitkeep':
            borrowed.append(name)
            continue
        if (mode not in (b'100644', b'100755') or kind != b'blob'
                or not (name in scope.ROOT_FILES or relative.parts[0] in scope.PREFIXES)
                or relative.suffix.lower() in scope.BINARY_SUFFIXES
                or name.endswith(('_evidence.json', '/validation.json'))
                or relative.is_absolute() or '..' in relative.parts or '\\' in name):
            raise ValueError('Non-authored tracked input in clean Git HEAD: ' + name)
        path = project / name
        if not path.is_file() or project not in path.resolve().parents:
            raise ValueError('Missing or escaped authored input: ' + name)
        if path.stat().st_size > 1024 * 1024:
            raise ValueError('Binary or oversized authored input: ' + name)
        data = path.read_bytes()
        if len(data) > 1024 * 1024 or b'\0' in data:
            raise ValueError('Binary or oversized authored input: ' + name)
        if raw_hashes is not None:
            raw_hashes[path] = hashlib.sha256(data).hexdigest()
        paths[name] = path
        blobs[name] = oid.decode()
    names = sorted(paths)
    # Git's clean/EOL rules bind worktree bytes to HEAD, including files marked
    # assume-unchanged. A single batch avoids spawning once per source file.
    hashed = git('hash-object', '--stdin-paths', input=(''.join(
        json.dumps(name, ensure_ascii=False) + '\n' for name in names)).encode('utf-8')).decode().splitlines()
    if hashed != [blobs[name] for name in names]:
        raise ValueError('Authored worktree bytes do not match clean Git HEAD')
    return paths, dict(head=head, tree=tree, authored_git_blobs=blobs,
                       borrowed_tracked_paths=borrowed)


def compress_staging(staging):
    """Set NTFS inheritance before copying any files or borrowing directories."""
    if os.name != "nt" or not os.environ.get("SystemRoot"):
        return False
    if staging.resolve() != staging or any(staging.iterdir()):
        raise ValueError("Expected an empty, local snapshot staging directory")
    compact = Path(os.environ["SystemRoot"]) / "System32" / "compact.exe"
    try:
        result = subprocess.run([str(compact), "/C", "/Q", str(staging)], capture_output=True,
                                creationflags=subprocess.CREATE_NO_WINDOW, timeout=10)
    except (OSError, subprocess.TimeoutExpired):
        return False
    return result.returncode == 0 and bool(staging.stat().st_file_attributes & stat.FILE_ATTRIBUTE_COMPRESSED)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--destination", type=Path, required=True)
    parser.add_argument("--compress", action="store_true",
                        help="Request transparent NTFS compression on the new snapshot only")
    parser.add_argument("--clean-git-head", action="store_true",
                        help="Freeze exactly the current clean tracked authored HEAD; reject dirty/untracked inputs")
    parser.add_argument("--resources-from", type=Path, metavar="PROJECT",
                        help="Borrow the disc baseline, reference and tools from this project's checkout for a clean HEAD freeze")
    parser.add_argument("--base-snapshot", type=Path, help="Reuse exact authored inputs from an immutable snapshot")
    parser.add_argument("--overlay", action="append", default=[], help="Explicit authored E: path replacing/adding a base input; repeatable")
    parser.add_argument("--overlay-bundle", type=Path, action="append", default=[],
                        help="Immutable delta directory with receipt.json or sha256.json; repeatable")
    parser.add_argument("--rebase-dependency", nargs=3, metavar=("BUNDLE", "SOURCE", "FINAL_SHA256"),
                        action="append", default=[],
                        help="Pin a reviewed replacement for one bundle dependency in a new, untested composition")
    args = parser.parse_args()
    if args.resources_from and not args.clean_git_head:
        parser.error("--resources-from requires --clean-git-head")
    destination = args.destination.resolve()
    resource_project = args.resources_from.resolve() if args.resources_from else None
    scratch = work_root(resource_project) if resource_project else SCRATCH
    if scratch not in destination.parents or destination.exists():
        parser.error("Destination must be a new directory below the project's active work root")
    frozen_files = {}
    git_head = None
    if args.clean_git_head:
        if args.base_snapshot or args.overlay or args.overlay_bundle or args.rebase_dependency:
            parser.error('--clean-git-head cannot be combined with base/overlay/rebase options')
        try:
            head_paths, git_head = clean_head_inputs(PROJECT, frozen_files)
        except (ValueError, subprocess.CalledProcessError) as error:
            parser.error(str(error))

    def require_frozen(observed):
        for source, expected in frozen_files.items():
            if source in observed:
                actual = observed[source]
            else:
                actual = digest(source) if source.is_file() else None
            if actual != expected:
                raise SystemExit("Frozen input changed while composing snapshot: " + str(source))

    if args.base_snapshot:
        base = args.base_snapshot.resolve()
        if SCRATCH not in base.parents:
            parser.error("Base snapshot must be below the project's active work root")
        base_receipt = base / "analysis/source-snapshot.json"
        base_receipt_bytes = base_receipt.read_bytes()
        base_receipt_sha256 = hashlib.sha256(base_receipt_bytes).hexdigest()
        frozen_files[base_receipt] = base_receipt_sha256
        receipt = json.loads(base_receipt_bytes.decode("utf-8-sig"))
        paths = {}
        for name, expected in receipt["source_sha256"].items():
            relative = PurePosixPath(name)
            source = (base / name).resolve()
            if relative.is_absolute() or ".." in relative.parts or "\\" in name or base not in source.parents:
                parser.error("Base input escaped snapshot: " + name)
            paths[name] = source
            frozen_files[source] = expected
        if any(digest(paths[name]) != expected for name, expected in receipt["source_sha256"].items()):
            raise SystemExit("Base snapshot source was modified; refusing to reuse it")
        for value in args.overlay:
            candidate = (PROJECT / value).resolve()
            try:
                name = candidate.relative_to(PROJECT).as_posix()
            except ValueError:
                parser.error("Overlay escaped project source")
            if name.startswith(("reference/", ".tools/", "analysis/")) or not candidate.is_file():
                parser.error("Overlay must be an existing authored input")
            paths[name] = candidate
    elif args.clean_git_head:
        paths = head_paths
    else:
        if args.overlay or args.overlay_bundle:
            parser.error("Overlays require --base-snapshot")
        names = subprocess.check_output(
            ["git", "ls-files", "--cached", "--others", "--exclude-standard", "-z"], cwd=PROJECT
        ).decode("utf-8").split("\0")
        paths = {name: PROJECT / name for name in names if name and not name.startswith(("reference/", ".tools/"))
                 and (PROJECT / name).is_file()}
    rebases = {}
    for bundle_name, source_name, sha in args.rebase_dependency:
        key = (bundle_name, source_name)
        if key in rebases or len(sha) != 64 or any(c not in "0123456789abcdef" for c in sha):
            parser.error("Duplicate or invalid dependency rebase: " + str(key))
        rebases[key] = sha
    bundles, dependencies, rebased = [], [], []
    for value in args.overlay_bundle:
        bundle = value.resolve()
        if SCRATCH not in bundle.parents:
            parser.error("Overlay bundle must be below the project's active work root")
        manifest_path = bundle / "receipt.json"
        if not manifest_path.is_file():
            manifest_path = bundle / "sha256.json"
        manifest_path = manifest_path.resolve()
        if bundle not in manifest_path.parents or not manifest_path.is_file():
            parser.error("Missing overlay receipt within " + str(bundle))
        manifest_bytes = manifest_path.read_bytes()
        manifest_sha256 = hashlib.sha256(manifest_bytes).hexdigest()
        frozen_files[manifest_path] = manifest_sha256
        try:
            manifest, predecessors = overlay_receipt(json.loads(manifest_bytes.decode("utf-8-sig")))
            dependencies.extend((bundle.name, *row) for row in dependency_records(manifest.get("dependency_files", {})))
        except ValueError as error:
            parser.error(str(error) + ": " + str(manifest_path))
        seen, authored, private = set(), set(), []
        for entry in manifest["files"]:
            name = entry["path"]
            relative = PurePosixPath(name)
            is_private = bool(relative.parts and relative.parts[0] == "analysis" and relative.suffix == ".json")
            if (relative.is_absolute() or ".." in relative.parts or "\\" in name
                    or not relative.parts or (relative.parts[0] not in ("src", "tests", "tools", "docs", "skill") and not is_private)
                    or relative.suffix not in (".c", ".h", ".inc", ".cpp", ".py", ".ps1", ".java", ".md", ".json")
                    or name in seen):
                parser.error("Refusing duplicate or non-authored bundle input: " + name)
            if name in predecessors:
                previous = paths.get(name)
                expected = predecessors[name]
                actual = digest(previous) if previous is not None and previous.is_file() else None
                if actual != expected:
                    raise SystemExit("Frozen overlay predecessor does not match current source: " + bundle.name + ": " + name)
                if expected is not None:
                    frozen_files[previous] = expected
            source = (bundle / name).resolve()
            if bundle not in source.parents or not source.is_file():
                parser.error("Overlay bundle input escaped its source directory: " + name)
            if ("bytes" in entry and source.stat().st_size != entry["bytes"]) or digest(source) != entry["sha256"]:
                raise SystemExit("Frozen overlay bundle changed: " + name)
            frozen_files[source] = entry["sha256"]
            seen.add(name)
            if is_private:
                # Validate private evidence in its original immutable bundle;
                # never add it to authored source or public staging candidates.
                private.append({"path": name, "sha256": entry["sha256"]})
            else:
                paths[name] = source
                authored.add(name)
        bundles.append({"directory": str(bundle), "receipt_file": manifest_path.name, "receipt_sha256": manifest_sha256,
                        "files": sorted(authored), "private_evidence_retained_in_bundle": private})
    names = sorted(paths)
    for bundle_name, name, expected, size in dependencies:
        if name not in paths:
            raise SystemExit("Frozen overlay dependency is missing: " + name)
        source = paths[name]
        actual = digest(source)
        if actual != expected or (size is not None and source.stat().st_size != size):
            if rebases.pop((bundle_name, name), None) != actual:
                raise SystemExit("Frozen overlay dependency does not match final source: " + bundle_name + ": " + name)
            rebased.append({"bundle": bundle_name, "path": name, "old_sha256": expected, "new_sha256": actual})
        frozen_files[source] = actual
    if rebases:
        parser.error("Unused dependency rebases: " + str(sorted(rebases)))
    resources = base if args.base_snapshot else PROJECT
    if resource_project:
        resources = resource_project
    disc_baseline = resources / "analysis/disc-baseline.json"
    if not disc_baseline.is_file():
        parser.error("Disc baseline is missing: " + str(disc_baseline))
    baseline_digest = digest(disc_baseline)
    local_baseline = PROJECT / "analysis/disc-baseline.json"
    if resource_project and local_baseline.is_file() and digest(local_baseline) != baseline_digest:
        parser.error("Borrowed disc baseline differs from the selected worktree")
    if args.base_snapshot and receipt.get("disc_baseline_sha256", baseline_digest) != baseline_digest:
        parser.error("Disc baseline changed in the base snapshot")
    frozen_files[disc_baseline] = baseline_digest
    junctions = {name: (resources / name).resolve() for name in (".tools", "reference")}
    if any(not target.is_dir() for target in junctions.values()):
        parser.error("The selected source lacks its tool or game-data directory")
    def source_hashes():
        current = {path: digest(path) for path in paths.values()}
        require_frozen(current)
        return {name: current[path] for name, path in paths.items()}

    before = source_hashes()
    # Publish the requested path only after every borrowed dependency and the
    # final receipt are ready. A build launched early cannot see partial tools.
    destination.parent.mkdir(parents=True, exist_ok=True)
    staging = Path(tempfile.mkdtemp(prefix=destination.name + '.freezing-', dir=destination.parent))
    compressed = args.compress and compress_staging(staging)
    for parent in {(staging / name).parent for name in names}:
        parent.mkdir(parents=True, exist_ok=True)
    for attempt in range(3):
        if attempt:
            before = source_hashes()
        for name in names:
            shutil.copyfile(paths[name], staging / name)
        copied = {name: digest(staging / name) for name in names}
        after = source_hashes()
        if before == after == copied:
            break
    else:
        raise SystemExit("Sources kept changing during copy; keep this failed scratch and use a new destination")
    analysis = staging / "analysis"
    analysis.mkdir(exist_ok=True)
    copied_baseline = analysis / "disc-baseline.json"
    shutil.copyfile(disc_baseline, copied_baseline)
    if digest(copied_baseline) != baseline_digest:
        raise SystemExit("Disc baseline changed during copy")
    # Constant script plus argument array: paths are not composed as shell code.
    for name, target in junctions.items():
        subprocess.run(["powershell", "-NoProfile", "-Command",
            "& { param($linkPath,$targetPath) New-Item -ItemType Junction -Path $linkPath -Target $targetPath -ErrorAction Stop | Out-Null }",
            str(staging / name), str(target)], check=True)
        if (staging / name).resolve() != target:
            raise SystemExit("Borrowed junction did not resolve to its recorded source")
    receipt = {"created_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "source_project": str(PROJECT), "snapshot": str(destination),
        "ntfs_compression_requested": args.compress, "ntfs_compression_set": compressed,
        "source_sha256": copied, "disc_baseline_sha256": baseline_digest,
        "game_data_and_tools": "Borrowed from E:, never copied into authored source",
        "status": "copied-exact-bytes; not-yet-built-or-tested"}
    if args.base_snapshot:
        receipt.update(base_snapshot=str(base), base_snapshot_receipt_sha256=base_receipt_sha256,
                       explicit_overlays=args.overlay)
    if resource_project:
        receipt["borrowed_resource_project"] = str(resource_project)
    if bundles:
        receipt["frozen_overlay_bundles"] = bundles
    if rebased:
        receipt["rebased_dependencies"] = rebased
    if git_head is not None:
        try:
            final_paths, final_head = clean_head_inputs(PROJECT)
        except (ValueError, subprocess.CalledProcessError) as error:
            raise SystemExit('Clean Git HEAD changed during freeze: ' + str(error))
        require_frozen({})
        if final_head != git_head or set(final_paths) != set(paths):
            raise SystemExit('Clean Git HEAD changed during freeze')
        receipt['freezer'] = dict(path=str(Path(__file__).resolve()), sha256=digest(Path(__file__)))
        receipt['clean_git_head'] = dict(git_head, verified=True,
            verification='Git-clean before/after; authored clean-filter blob IDs match HEAD; source/copy SHA256 match',
            source_file_count=len(copied))
    (analysis / "source-snapshot.json").write_text(json.dumps(receipt, indent=2) + "\n", encoding="utf-8")
    # Same-parent rename is the completion barrier. Never replace a competing
    # destination, and retain failed staging directories as diagnostic evidence.
    if staging.resolve() != staging or staging.parent != destination.parent:
        raise SystemExit("Freeze staging escaped the publication directory")
    if destination.exists():
        raise SystemExit("Freeze destination appeared before publication: " + str(destination))
    staging.rename(destination)
    print(str(destination))


if __name__ == "__main__":
    main()
