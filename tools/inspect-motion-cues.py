"""List format-one sound and optional effect records for selected motion rows."""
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
    if type(start) is not int or type(length) is not int:
        raise ValueError("non-integer indexed extent")
    bounds(start, length, size)
    with iso.open("rb") as stream:
        stream.seek(start)
        data = stream.read(length)
    if len(data) != length or hashlib.sha256(data).hexdigest() != entry["sha256"]:
        raise ValueError(f"resource differs from its indexed hash: {asset}")
    return data


def bundle_members(resource):
    """Match gh_enemy_bundle_find. Empty slots do not end the preceding member."""
    bounds(0, 4, len(resource))
    count = struct.unpack_from("<I", resource)[0]
    if not count:
        raise ValueError("empty bundle directory")
    bounds(4, count * 8, len(resource))
    members = {}
    end = len(resource)
    for word in range(count * 4, 0, -4):
        start = struct.unpack_from("<I", resource, word)[0]
        tag = resource[count * 4 + word:count * 4 + word + 4]
        if not start and tag == bytes(4):
            continue
        if b"\0" not in tag or not 4 + count * 8 <= start <= end:
            raise ValueError(f"invalid bundle member at {word:#x}")
        members[word] = (tag, start, end)
        end = start
    return members


def checked_member(members, word, tag):
    if type(word) is not int:
        raise ValueError("non-integer directory word")
    if word not in members or members[word][0] != tag:
        raise ValueError(f"expected {tag[:3].decode()} directory word at {word:#x}")
    return members[word][1:]


def sequence_tables(resource, sequence, end):
    """Check stored tables within this SEQ, including neighboring table spans."""
    bounds(sequence, end - sequence, len(resource))
    bounds(sequence, 0x20, end)
    if resource[sequence:sequence + 4] != b"SEQ\0":
        raise ValueError(f"invalid SEQ header at {sequence:#x}")
    spans = []
    for i, stride in enumerate((8, 12, 8, 12)):  # speed, sound, interval flags, effects
        offset, count = struct.unpack_from("<HH", resource, sequence + 8 + 4 * i)
        if resource[sequence + 0x19 + i] != 1 or not count:
            continue
        start = sequence + offset
        bounds(start, count * stride, end)
        stop = start + count * stride
        if offset < 0x20 or offset % 4 or any(start < b and stop > a for a, b in spans):
            raise ValueError(f"invalid SEQ table offset {offset:#x} at {sequence:#x}")
        spans.append((start, stop))


def effect_records(resource, sequence, end):
    """002C7F00/002C8978 reads the authored first frame at +4, before queue gates."""
    sequence_tables(resource, sequence, end)
    offset, count = struct.unpack_from("<HH", resource, sequence + 0x14)
    fmt = resource[sequence + 0x1c]
    result = dict(format=fmt, count=count, records=[])
    if fmt != 1:
        result["status"] = "no-stored-format-one-records"
        return result
    result["status"] = "decoded" if count else "empty"
    for i in range(count):
        at = sequence + offset + 12 * i
        mode, frame, bank, index, part, flags = struct.unpack_from("<iHxBBBBx", resource, at)
        result["records"].append(dict(frame=frame, bank=bank, index=index, mode=mode,
                                      part=part, flags=flags, record_offset=at))
    return result


def sound_records(resource, row, sequence_row=None):
    bounds(row, 4, len(resource))
    sequence_word = row + 4 if sequence_row is None else sequence_row
    bounds(sequence_word, 4, len(resource))
    motion = struct.unpack_from("<I", resource, row)[0]
    sequence = struct.unpack_from("<I", resource, sequence_word)[0]
    bounds(motion, 4, len(resource))
    bounds(sequence, 4, len(resource))
    result = {"row": row, "motion": motion, "sequence": sequence, "records": []}
    if sequence_row is not None:
        result["sequence_row"] = sequence_row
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


def cue_rows(resource, rows, *, effects=False, both_sequences=False):
    if not effects and not both_sequences:
        return [sound_records(resource, row, word) for row, word in rows]
    members = bundle_members(resource)
    results = []
    for row, word in rows:
        if both_sequences and word is not None:
            raise ValueError("--both-sequences cannot override an explicit :SEQ word")
        motion, end = checked_member(members, row, b"MOT\0")
        # gh_motion_open_mtb3 requires a nonempty clip and a complete track table.
        bounds(motion, 8, end)
        magic, frames, tracks = struct.unpack_from("<4sHB", resource, motion)
        if magic != b"mtb3" or not frames or not tracks:
            raise ValueError(f"invalid mtb3 at {motion:#x}")
        bounds(motion + 8, tracks * 12, end)
        words = (row + 4, row + 8) if both_sequences else ((row + 4 if word is None else word),)
        for sequence_word in words:
            sequence, end = checked_member(members, sequence_word, b"SEQ\0")
            if effects:
                cues = effect_records(resource, sequence, end)
            else:
                sequence_tables(resource, sequence, end)
            result = sound_records(resource, row, sequence_word)
            if effects:
                result["effects"] = cues
            results.append(result)
    return results


def parse_row(value):
    try:
        fields = value.split(":")
        if len(fields) not in (1, 2):
            raise ValueError()
        return int(fields[0], 0), int(fields[1], 0) if len(fields) == 2 else None
    except ValueError:
        raise argparse.ArgumentTypeError("expected MTB-word offset, optionally :SEQ-word offset")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--index", type=Path, required=True)
    parser.add_argument("--asset", required=True)
    parser.add_argument("--row", action="append", type=parse_row, required=True,
                        help="MTB-word offset, optionally :SEQ-word offset for shared motions")
    parser.add_argument("--effects", action="store_true",
                        help="include stored effect triggers from tagged MOT/SEQ members, before runtime gates")
    parser.add_argument("--both-sequences", action="store_true",
                        help="inspect both tagged SEQ words at row+4 and row+8, in order")
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    try:
        resource = read_resource(json.loads(args.index.read_bytes()), args.asset)
        data = {"asset": args.asset, "resource_sha256": hashlib.sha256(resource).hexdigest(),
                "scope": "authored records before actor, surface and bank remapping",
                "rows": cue_rows(resource, args.row, effects=args.effects, both_sequences=args.both_sequences)}
        if args.effects:
            data["scope"] += ". Effect frames are stored values before runtime gates and the eight-entry queue."
        report = json.dumps(data, indent=2) + "\n"
        if args.output:
            with args.output.open("x", encoding="utf-8") as stream:
                stream.write(report)
        else:
            print(report, end="")
    except (KeyError, ValueError, OSError, TypeError, struct.error) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
