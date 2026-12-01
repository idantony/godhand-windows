"""Read-only byte/text comparison of a frozen source receipt against a Git commit.

Default scope: src/ and tools/. Repeat --prefix to select other authored source
folders present in the receipt. Only receipt-authorized disk files are read;
unlisted disk files and borrowed media/tool directories are never traversed.
Text categories are not compiler/runtime semantic equivalence claims.
"""
import argparse
from collections import Counter
import hashlib
import importlib.util
import json
from pathlib import Path, PurePosixPath
import re
import stat
import subprocess
import sys
import time

PROJECT = Path(__file__).resolve().parents[1]
ALLOWED_PREFIXES = {"src", "tools", "tests", "docs", "skill", "reference"}


def helper(name, filename):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(filename))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


BLOBS = helper("frozen_compare_blobs", "check-public-tree.py")
TEXT = helper("frozen_compare_text", "rebase-source-overlay.py")


def digest(data):
    return hashlib.sha256(data).hexdigest()


def relative_name(name):
    if not isinstance(name, str) or any(char in name for char in "\\:\0\r\n"):
        raise ValueError(f"invalid source path: {name!r}")
    path = PurePosixPath(name)
    if path.is_absolute() or path.as_posix() != name or ".." in path.parts:
        raise ValueError(f"invalid source path: {name!r}")
    return name


def checked_file(root, name):
    path = root
    for part in PurePosixPath(relative_name(name)).parts:
        path = path / part
        metadata = path.lstat()
        if stat.S_ISLNK(metadata.st_mode) or getattr(metadata, "st_file_attributes", 0) & 0x400:
            raise ValueError(f"linked/reparse source path: {path}")
    if not stat.S_ISREG(metadata.st_mode):
        raise ValueError(f"nonregular source file: {path}")
    return path.read_bytes()


def terminal_empty_lines(data):
    # Preserve the final terminator of nonempty text: b'a' differs from b'a\n'.
    # Only additional entirely empty LF lines disappear; spaces/tabs never do.
    body = data.rstrip(b"\n")
    return body + b"\n" if body and data.endswith(b"\n") else body


def compare_bytes(snapshot, git):
    result = dict(raw_equal=snapshot == git, snapshot_bytes=len(snapshot), git_bytes=len(git),
                  snapshot_sha256=digest(snapshot), git_sha256=digest(git))
    first = next((index for index, pair in enumerate(zip(snapshot, git)) if pair[0] != pair[1]), None)
    if first is None and len(snapshot) != len(git):
        first = min(len(snapshot), len(git))
    result["first_byte_difference"] = None if first is None else dict(
        offset=first, snapshot=snapshot[first] if first < len(snapshot) else None,
        git=git[first] if first < len(git) else None)
    try:
        left, right = TEXT.normalize(snapshot), TEXT.normalize(git)
    except TEXT.RebaseError:
        result.update(text_normalization_supported=False, LF_equal=None, terminal_empty_lines_equal=None,
                      classification="identical" if snapshot == git else "content_changed")
        return result
    except UnicodeError:
        result.update(text_normalization_supported=False, LF_equal=None, terminal_empty_lines_equal=None,
                      classification="identical" if snapshot == git else "content_changed")
        return result
    left_trimmed, right_trimmed = terminal_empty_lines(left), terminal_empty_lines(right)
    result.update(text_normalization_supported=True, LF_equal=left == right,
                  terminal_empty_lines_equal=left_trimmed == right_trimmed,
                  snapshot_LF_sha256=digest(left), git_LF_sha256=digest(right),
                  snapshot_without_terminal_empty_lines_sha256=digest(left_trimmed),
                  git_without_terminal_empty_lines_sha256=digest(right_trimmed),
                  CRLF_present=dict(snapshot=b"\r\n" in snapshot, git=b"\r\n" in git),
                  removed_terminal_empty_line_bytes=dict(snapshot=len(left)-len(left_trimmed),
                                                         git=len(right)-len(right_trimmed)))
    result["classification"] = ("identical" if snapshot == git else "CRLF_LF_only" if left == right else
                                "terminal_empty_lines_only" if left_trimmed == right_trimmed else "content_changed")
    return result


def git_output(repository, *arguments):
    return subprocess.run(["git", *arguments], cwd=repository, check=True,
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE).stdout


def compare(snapshot, repository, ref, prefixes=None):
    started = time.monotonic()
    root = snapshot.resolve()
    receipt_bytes = checked_file(root, "analysis/source-snapshot.json")
    receipt = json.loads(receipt_bytes.decode("utf-8-sig"))
    if (not isinstance(receipt, dict) or not isinstance(receipt.get("snapshot"), str) or
            Path(receipt["snapshot"]).resolve() != root):
        raise ValueError("source-snapshot.json does not identify this frozen directory")
    manifest = receipt.get("source_sha256")
    if not isinstance(manifest, dict) or not manifest:
        raise ValueError("missing source_sha256 manifest")
    for name in manifest:
        relative_name(name)
    prefixes = sorted(set(prefixes or ("src", "tools")))
    if not prefixes or any(prefix not in ALLOWED_PREFIXES for prefix in prefixes):
        raise ValueError("prefix must select authored src/tools/tests/docs/skill/reference folders")
    if any(not any(name.startswith(prefix + "/") for name in manifest) for prefix in prefixes):
        raise ValueError("selected prefix is not authorized by snapshot receipt")
    selected = {name: sha for name, sha in manifest.items() if name.split("/", 1)[0] in prefixes}
    frozen = {}
    for name, expected in selected.items():
        if not isinstance(expected, str) or not re.fullmatch(r"[0-9a-fA-F]{64}", expected):
            raise ValueError(f"invalid snapshot SHA256: {name}")
        data = checked_file(root, name)
        if digest(data) != expected.lower():
            raise ValueError(f"snapshot SHA256 mismatch: {name}")
        frozen[name] = data
    commit = git_output(repository, "rev-parse", "--verify", "--end-of-options", ref + "^{commit}").decode().strip()
    tree = git_output(repository, "ls-tree", "-r", "-z", "--full-tree", commit, "--", *prefixes)
    entries = {}
    for entry in tree.split(b"\0"):
        if not entry:
            continue
        metadata, raw_name = entry.split(b"\t", 1)
        mode, kind, oid = metadata.split()
        name = relative_name(raw_name.decode("utf-8"))
        if name.split("/", 1)[0] not in prefixes:
            raise ValueError(f"Git tree escaped selected scope: {name}")
        if kind != b"blob" or mode not in (b"100644", b"100755"):
            raise ValueError(f"nonregular Git source entry: {name}")
        entries[name] = (mode.decode(), oid)
    rows = []
    with subprocess.Popen(["git", "cat-file", "--batch"], cwd=repository,
                          stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE) as batch:
        try:
            for name in sorted(frozen.keys() | entries.keys()):
                entry = entries.get(name)
                if entry is None:
                    data = frozen[name]
                    row = dict(classification="snapshot_only", raw_equal=False,
                               snapshot_bytes=len(data), snapshot_sha256=digest(data))
                else:
                    mode, oid = entry
                    data = BLOBS.read_blob(batch, oid)
                    row = (compare_bytes(frozen[name], data) if name in frozen else
                           dict(classification="git_only", raw_equal=False, git_bytes=len(data), git_sha256=digest(data)))
                    row.update(git_oid=oid.decode(), git_mode=mode)
                rows.append(dict(path=name, **row))
            batch.stdin.close()
            error = batch.stderr.read()
            if batch.wait() != 0:
                raise ValueError("Git cat-file failed: " + error.decode(errors="replace"))
        except BaseException:
            batch.kill()
            batch.wait()
            raise
    # Preserve the original byte evidence even if a snapshot changes during Git reads.
    for name, data in frozen.items():
        if checked_file(root, name) != data:
            raise ValueError(f"snapshot changed during comparison: {name}")
    if checked_file(root, "analysis/source-snapshot.json") != receipt_bytes:
        raise ValueError("snapshot receipt changed during comparison")
    return dict(snapshot=str(root), snapshot_receipt_sha256=digest(receipt_bytes), repository=str(repository.resolve()),
                requested_ref=ref, commit=commit, prefixes=prefixes, seconds=time.monotonic()-started,
                verified_snapshot_files=len(frozen), unselected_receipt_files=len(manifest)-len(frozen),
                counts=dict(Counter(row["classification"] for row in rows)),
                raw_byte_different_files=sum(not row["raw_equal"] for row in rows),
                content_changed_paths=[row["path"] for row in rows if row["classification"] == "content_changed"],
                rules=["CRLF becomes LF only for valid UTF-8 without NUL or lone CR.",
                       "Only terminal completely empty lines are classified separately; spaces/tabs/internal lines remain significant.",
                       "A missing final terminator on nonempty text remains a content change.",
                       "Raw SHA256/size/first-byte differences remain independent; classification is textual, not behavioral equivalence.",
                       "Only receipt-listed disk files are read; Git-only paths stay inside the selected authorized source folders."], files=rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--snapshot", required=True, type=Path)
    parser.add_argument("--repository", type=Path, default=PROJECT)
    parser.add_argument("--ref", required=True)
    parser.add_argument("--prefix", action="append", choices=sorted(ALLOWED_PREFIXES))
    parser.add_argument("--output", type=Path, help="fresh machine JSON path; otherwise print JSON")
    args = parser.parse_args()
    try:
        result = compare(args.snapshot, args.repository, args.ref, args.prefix)
        text = json.dumps(result, indent=2) + "\n"
        if args.output:
            with args.output.open("x", encoding="utf-8") as stream:
                stream.write(text)
            print(json.dumps({key:result[key] for key in ("commit", "prefixes", "seconds", "counts", "content_changed_paths")}))
        else:
            print(text, end="")
        return 0
    except (OSError, ValueError, TEXT.RebaseError, subprocess.CalledProcessError) as error:
        print(json.dumps(dict(status="failed", error=str(error))), file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
