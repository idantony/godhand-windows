"""Sync only Git-changed skill files after checking the installed predecessor.

Unrelated installed notes are preserved. All checks precede writes; deleted,
renamed or independently edited files require an explicit merge first.
"""
import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import subprocess


def git(repository, *arguments):
    return subprocess.check_output(["git", "-C", str(repository), *arguments])


def relative_skill_path(value):
    path = PurePosixPath(value)
    if not value or path.is_absolute() or ".." in path.parts or ":" in value or "\\" in value:
        raise ValueError("skill path must be a relative repository subtree")
    if str(path) == ".":
        raise ValueError("repository root is not a skill subtree")
    return str(path).rstrip("/") + "/"


def normalized(value):
    return value.replace(b"\r\n", b"\n")


def plan_sync(repository, skill_path, installed, base, head="HEAD"):
    prefix = relative_skill_path(skill_path)
    base = git(repository, "rev-parse", "--verify", base + "^{commit}").decode().strip()
    head = git(repository, "rev-parse", "--verify", head + "^{commit}").decode().strip()
    rows = git(repository, "diff", "--no-renames", "--name-only", "-z", base, head,
               "--", prefix).split(b"\0")
    installed = Path(installed).resolve()
    plan = []
    for raw in rows:
        if not raw:
            continue
        name = raw.decode("utf-8")
        if not name.startswith(prefix):
            raise ValueError("Git path escaped skill subtree")
        relative = PurePosixPath(name[len(prefix):])
        if relative.is_absolute() or ".." in relative.parts:
            raise ValueError("unsafe Git path")
        target = installed.joinpath(*relative.parts)
        if not target.resolve().is_relative_to(installed):
            raise ValueError("installed symlink escapes skill directory: " + str(target))
        new = subprocess.run(["git", "-C", str(repository), "show", head + ":" + name],
                             capture_output=True, check=False)
        if new.returncode:
            raise ValueError("deleted skill file requires explicit merge: " + name)
        previous = subprocess.run(["git", "-C", str(repository), "show", base + ":" + name],
                                  capture_output=True, check=False)
        current = target.read_bytes() if target.exists() else None
        if current is not None and normalized(current) != normalized(new.stdout):
            if previous.returncode or normalized(current) != normalized(previous.stdout):
                raise ValueError("independent installed edit: " + str(target))
        plan.append((target, current, new.stdout))
    return base, head, plan


def sync(repository, skill_path, installed, base):
    base, head, plan = plan_sync(repository, skill_path, installed, base)
    # Recheck all predecessors before changing the first file.
    for target, previous, _ in plan:
        if (target.read_bytes() if target.exists() else None) != previous:
            raise ValueError("installed file changed during preflight: " + str(target))
    rows = []
    for target, previous, current in plan:
        if previous != current:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(current)
        if target.read_bytes() != current:
            raise ValueError("installed verification failed: " + str(target))
        rows.append({"path": str(target), "changed": previous != current,
                     "sha256": hashlib.sha256(current).hexdigest()})
    return {"base": base, "head": head, "files": rows,
            "scope": "only Git-changed skill files; unrelated installed files preserved"}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repository", type=Path, required=True)
    parser.add_argument("--skill-path", required=True)
    parser.add_argument("--installed", type=Path, required=True)
    parser.add_argument("--base", required=True)
    parser.add_argument("--receipt", type=Path, required=True)
    args = parser.parse_args()
    if args.receipt.exists():
        parser.error("receipt already exists; use a fresh evidence path")
    result = sync(args.repository, args.skill_path, args.installed, args.base)
    args.receipt.parent.mkdir(parents=True, exist_ok=True)
    args.receipt.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print("PASS skill sync: " + str(sum(row["changed"] for row in result["files"])) + " files updated")


if __name__ == "__main__":
    main()
