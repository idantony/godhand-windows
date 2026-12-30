"""Stage a candidate source map in a temporary Clang VFS overlay.

Call preview_overlay(checkout, scratch, files) with a mapping from project
relative paths to complete str or bytes content. Use the yielded path with
-ivfsoverlay for every affected translation unit. Outputs stay in scratch.
"""
import json
import os
from contextlib import contextmanager
from pathlib import Path
from tempfile import TemporaryDirectory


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
