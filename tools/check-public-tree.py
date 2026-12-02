"""Check staged contents, or every committed path/blob since a public baseline."""
import argparse
import json
from pathlib import PurePosixPath
import re
import subprocess

ROOT_FILES = {".gitattributes", ".gitignore", "AGENTS.md", "README.md", "LICENSE", "NOTICE.md"}
PREFIXES = {"src", "tests", "tools", "docs", "skill"}
BINARY_SUFFIXES = {".iso", ".elf", ".rel", ".afs", ".fst", ".exe", ".dll", ".obj", ".o", ".pdb", ".zip", ".tgz", ".pyc", ".class", ".img", ".ims", ".png", ".jpg", ".bmp", ".rgba", ".tm2", ".rom", ".bin", ".lib"}
SECRETS = re.compile(rb"(?:github_pat_[A-Za-z0-9_]{20,}|gh[pousr]_[A-Za-z0-9]{20,}|sk-[A-Za-z0-9]{32,})")


def staged_entries():
    output = subprocess.check_output(["git", "ls-files", "--stage", "-z"])
    for entry in output.split(b"\0"):
        if entry:
            metadata, name = entry.split(b"\t", 1)
            _, object_id, stage = metadata.split()
            yield name.decode("utf-8"), object_id, stage


def tree_entries(commit):
    output = subprocess.check_output(["git", "ls-tree", "-r", "-z", commit])
    for entry in output.split(b"\0"):
        if entry:
            metadata, name = entry.split(b"\t", 1)
            _, kind, object_id = metadata.split()
            yield name.decode("utf-8"), object_id, b"0" if kind == b"blob" else kind


def history_entries(base):
    # Pin both ends before walking; never inspect mutable worktree/index bytes.
    base = subprocess.check_output(["git", "rev-parse", "--verify", "--end-of-options",
                                    base + "^{commit}"], stderr=subprocess.DEVNULL).strip().decode("ascii")
    head = subprocess.check_output(["git", "rev-parse", "--verify", "HEAD^{commit}"]).strip().decode("ascii")
    if subprocess.run(["git", "merge-base", "--is-ancestor", base, head],
                      stderr=subprocess.DEVNULL).returncode:
        raise ValueError("public baseline must be an ancestor of HEAD")
    commits = subprocess.check_output(["git", "rev-list", base + ".." + head]).splitlines()
    # Tree snapshots deliberately include merge parents' intermediate commits,
    # deleted content and renames. A final-tree diff would miss these. Compare
    # path AND object: a known blob moved to a private path still needs checking.
    known = set(tree_entries(base))
    versions = set()
    for commit in commits:
        versions.update(set(tree_entries(commit.decode("ascii"))) - known)
    entries = sorted(versions)
    return entries, {"mode": "history", "base": base, "head": head,
                     "commits": len(commits), "path_versions": len(entries),
                     "paths": len({name for name, _, _ in entries}),
                     "blobs": len({oid for _, oid, stage in entries if stage == b"0"})}


def read_blob(batch, object_id):
    batch.stdin.write(object_id + b"\n")
    batch.stdin.flush()
    header = batch.stdout.readline().split()
    if len(header) != 3 or header[0] != object_id or header[1] != b"blob":
        raise ValueError("indexed object is missing or is not a blob")
    size = int(header[2])
    if size < 0:
        raise ValueError("invalid blob size")
    content = batch.stdout.read(size)
    if len(content) != size or batch.stdout.read(1) != b"\n":
        raise ValueError("incomplete indexed blob")
    return content


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--since", metavar="PUBLIC_BASE",
                        help="check all commits reachable from HEAD but not PUBLIC_BASE, including merged history")
    args = parser.parse_args()
    metadata = {}
    try:
        if args.since:
            entries, metadata = history_entries(args.since)
        else:
            entries = list(staged_entries())
    except (subprocess.CalledProcessError, ValueError, OSError) as error:
        reason = str(error) if isinstance(error, ValueError) else "could not resolve/read Git history or index"
        print(json.dumps({"status": "failed", "files": 0, "bytes": 0,
                          "failures": [{"file": "", "reason": reason}]}))
        return 1
    failures, checked, total = [], 0, 0
    content_cache = {}
    with subprocess.Popen(["git", "cat-file", "--batch"], stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE) as batch:
        for name, object_id, stage in entries:
            path = PurePosixPath(name)
            if not (name in ROOT_FILES or name == "reference/.gitkeep" or path.parts[0] in PREFIXES):
                failures.append({"file": name, "reason": "outside published source allowlist"})
                continue
            if path.suffix.lower() in BINARY_SUFFIXES or name.endswith("_evidence.json") or name.endswith("/validation.json"):
                failures.append({"file": name, "reason": "original/intermediate/private evidence file"})
                continue
            if stage != b"0":
                failures.append({"file": name, "reason": "non-blob history entry" if args.since else "unmerged index entry"})
                continue
            try:
                if object_id not in content_cache:
                    content_cache[object_id] = read_blob(batch, object_id)
                content = content_cache[object_id]
            except (OSError, ValueError):
                failures.append({"file": name, "reason": "could not read indexed blob"})
                # A broken response can leave the stream out of sync.
                break
            checked += 1
            total += len(content)
            if len(content) > 1024 * 1024 or b"\0" in content:
                failures.append({"file": name, "reason": "binary or oversized content"})
            if SECRETS.search(content):
                failures.append({"file": name, "reason": "credential-like content; value deliberately withheld"})
        try:
            batch.stdin.close()
        except BrokenPipeError:
            if not failures:
                failures.append({"file": "", "reason": "could not read indexed blobs"})
        batch.stdout.close()
        if batch.wait() and not failures:
            failures.append({"file": "", "reason": "could not read indexed blobs"})
    print(json.dumps({"status": "failed" if failures else "passed", "files": checked, "bytes": total, "failures": failures, **metadata}))
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
