"""Stage a candidate source map in a temporary Clang VFS overlay.

Call preview_overlay(checkout, scratch, files) with a mapping from project
relative paths to complete str or bytes content. Use the yielded path with
-ivfsoverlay for every affected translation unit. Outputs stay in scratch.
"""
import hashlib
import json
import os
import re
from contextlib import ExitStack, contextmanager
from pathlib import Path
from tempfile import TemporaryDirectory


def read_build_input(build_root, record):
    """Read a recorded library or linker response file once, under build_root.

    Consume the returned bytes or write them to a private temporary file.
    Linking from the original path would race the next incremental build.
    """
    root = Path(build_root).resolve(strict=True)
    name = Path(record["path"])
    source = (root / name).resolve(strict=True)
    if not root.is_dir() or root not in source.parents or not source.is_file():
        raise ValueError("Build input must be a file under the recorded build root")
    payload = source.read_bytes()
    if len(payload) != record["size"] or hashlib.sha256(payload).hexdigest() != record["sha256"]:
        raise ValueError(f"Build input changed since the recorded build ({source.name})")
    return payload


@contextmanager
def preview_headers(scratch, files):
    """Supply a stable physical -I directory for brand-new flat headers.

    Some compiler drivers require a physical dependency even with a VFS.
    A fresh random -I path on every edit invalidates all object keys.
    Reserve a private directory by content. A concurrent owner keeps its
    directory, while the second caller gets an isolated temporary path.
    """
    work = Path(scratch).resolve(strict=True)
    if not files:
        yield None
        return
    payloads = {}
    digest = hashlib.sha256()
    for name in sorted(files):
        if not re.fullmatch(r"[a-z0-9_]+\.(?:h|inc)", name):
            raise ValueError(name)
        data = files[name]
        if isinstance(data, str):
            data = data.encode("utf-8")
        if not isinstance(data, bytes):
            raise TypeError(name)
        payloads[name] = data
        digest.update(name.encode("ascii") + b"\0" + hashlib.sha256(data).digest())
    prefix = "clang-headers-" + digest.hexdigest()
    root = work / prefix
    with ExitStack() as cleanup:
        try:
            root.mkdir()
        except FileExistsError:
            root = Path(cleanup.enter_context(TemporaryDirectory(dir=work, prefix="clang-extra-")))
        else:
            cleanup.callback(root.rmdir)
        for name, data in payloads.items():
            path = root / name
            with path.open("xb") as output:
                cleanup.callback(path.unlink, missing_ok=True)
                output.write(data)
        yield root


@contextmanager
def preview_overlay(checkout, scratch, files):
    base = Path(checkout).resolve(strict=True)
    work = Path(scratch).resolve(strict=True)
    if not base.is_dir() or not work.is_dir() or not files:
        raise ValueError("Expected two directories and candidate files")
    with TemporaryDirectory(dir=work, prefix="clang-preview-") as destination:
        output = Path(destination)
        roots = []
        seen = set()
        for index, (relative, contents) in enumerate(files.items()):
            part = Path(relative)
            if part.anchor or ".." in part.parts or ":" in str(relative):
                raise ValueError(relative)
            source = (base / part).resolve()
            if not source.is_relative_to(base) or source in seen or source.is_dir():
                raise ValueError(relative)
            if source.suffix.lower() not in (".c", ".cc", ".cpp", ".h", ".hpp", ".inc", ".inl"):
                raise ValueError(relative)
            seen.add(source)
            payload = contents.encode("utf-8") if isinstance(contents, str) else contents
            if not isinstance(payload, bytes):
                raise TypeError(relative)
            target = output / (str(index) + source.suffix)
            target.write_bytes(payload)
            roots.append({"type": "file", "name": source.as_posix(),
                          "external-contents": target.as_posix()})
        spec = {"version": 0, "case-sensitive": os.name != "nt",
                "use-external-names": False, "roots": roots}
        overlay = output / "preview.json"
        overlay.write_text(json.dumps(spec), encoding="utf-8")
        yield overlay
