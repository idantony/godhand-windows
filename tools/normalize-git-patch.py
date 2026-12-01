"""Derive an LF text patch while preserving hunk contents and the original input.

Usage: python tools/normalize-git-patch.py INPUT --sha256 HASH --output OUTPUT
The input is read as bytes and never modified. The output must be a new path.
"""
import argparse
import hashlib
from pathlib import Path
import re
import sys


def normalize(data):
    """Convert CRLF metadata to LF and repair missing new-file mode headers."""
    normalized = data.replace(b"\r\n", b"\n")
    lines = normalized.splitlines(keepends=True)
    out = []
    changes = {"crlf_sequences_replaced": data.count(b"\r\n"),
               "new_file_modes_inserted": 0}
    i = 0
    while i < len(lines):
        if not lines[i].startswith(b"diff --git "):
            out.append(lines[i])
            i += 1
            continue
        j = i + 1
        while j < len(lines) and not lines[j].startswith(b"diff --git "):
            j += 1
        block = lines[i:j]
        header_end = next((n for n, line in enumerate(block)
                           if line.startswith(b"@@")), len(block))
        metadata = block[:header_end]
        is_new = any(line.rstrip(b"\n") == b"--- /dev/null" for line in metadata)
        has_mode = any(line.startswith(b"new file mode ") for line in metadata)
        if is_new and not has_mode:
            # Use the path recorded in the diff header for the standard mode.
            block.insert(1, b"new file mode 100644\n")
            changes["new_file_modes_inserted"] += 1
        out.extend(block)
        i = j
    return b"".join(out), changes


def derive(input_path, expected_sha256, output_path):
    source = Path(input_path)
    target = Path(output_path)
    if source.resolve() == target.resolve():
        raise ValueError("output path must differ from input path")
    if target.exists():
        raise FileExistsError("output path already exists: " + str(target))
    original = source.read_bytes()
    original_hash = hashlib.sha256(original).hexdigest()
    if not re.fullmatch(r"[0-9a-fA-F]{64}", expected_sha256):
        raise ValueError("expected SHA256 must contain 64 hexadecimal characters")
    if original_hash.lower() != expected_sha256.lower():
        raise ValueError("input SHA256 mismatch: expected %s, got %s" %
                         (expected_sha256.lower(), original_hash))
    result, changes = normalize(original)
    # Exclusive creation ensures a concurrent file is never overwritten.
    with target.open("xb") as stream:
        stream.write(result)
    return {"input": str(source), "output": str(target),
            "original_sha256": original_hash,
            "derived_sha256": hashlib.sha256(result).hexdigest(),
            "changes": changes}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input")
    parser.add_argument("--sha256", required=True, help="required SHA256 of input bytes")
    parser.add_argument("--output", required=True, help="new derived output path")
    args = parser.parse_args(argv)
    try:
        result = derive(args.input, args.sha256, args.output)
    except (OSError, ValueError) as error:
        print("error: " + str(error), file=sys.stderr)
        return 2
    print("original_sha256=" + result["original_sha256"])
    print("derived_sha256=" + result["derived_sha256"])
    print("changes=" + repr(result["changes"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
