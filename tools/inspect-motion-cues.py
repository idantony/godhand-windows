"""List format-one sound records for selected motion rows in an indexed disc asset."""
import argparse
import hashlib
import json
from pathlib import Path
import struct

from inspect_assets import bounds


def read_resource(index, asset):
    entries = [e for e in index["entries"] if e["path"] == asset]
    if len(entries) != 1:
        raise ValueError(f"expected a unique entry for {asset}")
    entry = entries[0]
    iso = Path(index["source_iso"]["path"])
    size = iso.stat().st_size
    if size != index["source_iso"]["size"]:
        raise ValueError("disc size differs from the asset index")
    start, length = entry["iso_offset"], entry["size"]
    bounds(start, length, size)
    with iso.open("rb") as stream:
        stream.seek(start)
        data = stream.read(length)
    if len(data) != length or hashlib.sha256(data).hexdigest() != entry["sha256"]:
        raise ValueError(f"resource differs from its indexed hash: {asset}")
    return data


def sound_records(resource, row):
    bounds(row, 8, len(resource))
    motion, sequence = struct.unpack_from("<II", resource, row)
    bounds(motion, 4, len(resource))
    bounds(sequence, 4, len(resource))
    result = {"row": row, "motion": motion, "sequence": sequence, "records": []}
    if resource[sequence:sequence + 4] != b"SEQ\0":
        result["status"] = "no-sequence"
        return result
    bounds(sequence, 32, len(resource))
    offset, count = struct.unpack_from("<HH", resource, sequence + 12)
    result["format"] = resource[sequence + 26]
    result["count"] = count
    if result["format"] != 1:
        result["status"] = "no-stored-format-one-records"
        return result
    start = sequence + offset
    bounds(start, count * 12, len(resource))
    for i in range(count):
        record = start + 12 * i
        frame, sound, variants = struct.unpack_from("<HHH", resource, record)
        bank = resource[record + 8]
        result["records"].append({"frame": frame, "raw_bank": bank, "sound": sound,
                                  "program_before_remap": sound + (bank & 0x30) * 16,
                                  "variants_field": variants, "flags": resource[record + 6]})
    result["status"] = "decoded"
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--index", type=Path, required=True)
    parser.add_argument("--asset", required=True)
    parser.add_argument("--row", action="append", type=lambda v: int(v, 0), required=True)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    try:
        resource = read_resource(json.loads(args.index.read_bytes()), args.asset)
        data = {"asset": args.asset, "resource_sha256": hashlib.sha256(resource).hexdigest(),
                "scope": "authored records before actor, surface and bank remapping",
                "rows": [sound_records(resource, row) for row in args.row]}
        report = json.dumps(data, indent=2) + "\n"
        if args.output:
            with args.output.open("x", encoding="utf-8") as stream:
                stream.write(report)
        else:
            print(report, end="")
    except (KeyError, ValueError, OSError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
