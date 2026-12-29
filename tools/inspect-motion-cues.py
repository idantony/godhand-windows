"""Inspect sound, effects and authored flag ranges for selected MOT/SEQ pairs."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import struct

from inspect_assets import bounds
from inspect_disc import hashes_file


def read_resource(index, asset, *, verify_disc=False):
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
    if verify_disc:
        expected = index["source_iso"].get("sha256")
        if not expected or hashes_file(iso)["sha256"] != expected:
            raise ValueError("disc SHA-256 missing from or different from the asset index")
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


def sound_records(resource, row, sequence_row=None, *, sound_literals=False, sequence_end=None):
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
    if sound_literals:
        end = len(resource) if sequence_end is None else sequence_end
        sequence_tables(resource, sequence, end)
        result["sound_table"] = dict(directory_offset=sequence + 12, offset=offset,
                                    offset_hex=hex(offset), data_offset=sequence + offset,
                                    record_size=12, sequence_end=end)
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
        if sound_literals:
            raw = bytes(resource[record:record + 12])
            result["records"][-1].update(record_index=i, record_offset=record,
                                         sequence_relative_offset=offset + 12 * i,
                                         literal_hex=raw.hex(),
                                         literal_words=list(struct.unpack("<3I", raw)))
    result["status"] = "decoded"
    return result


def flag_spans(frames, records):
    """Union inclusive integer samples using just the SEQ edges, with per-bit multiplicity."""
    edges = {0: [], frames: []}
    for record in records:
        first, last, mask = record["first"], record["last"], record["flags"]
        if last < first:
            raise ValueError("reversed SEQ flag interval")
        if first < frames:
            edges.setdefault(first, []).append((mask, 1))
            edges.setdefault(min(last + 1, frames), []).append((mask, -1))
    counts = [0] * 16
    active = 0
    spans = []
    points = sorted(edges)
    for first, stop in zip(points, points[1:]):
        for mask, change in edges[first]:
            while mask:
                bit = mask & -mask
                index = bit.bit_length() - 1
                counts[index] += change
                active = active | bit if counts[index] else active & ~bit
                mask ^= bit
        if spans and spans[-1]["flags"] == active:
            spans[-1]["last"] = stop - 1
        else:
            spans.append(dict(first=first, last=stop - 1, flags=active, flags_hex=hex(active)))
    for span in spans:
        first, last = span["first"], span["last"]
        span.update(before=first - 1 if first else None, middle=(first + last) // 2,
                    after=last + 1 if last + 1 < frames else None)
    return spans


def timing_tables(resource, sequence, frames):
    """Read already bounded format-one speed and flag tables (002C7D18/002C7E30)."""
    result = {}
    for name, i in (("speed", 0), ("intervals", 2)):
        offset, count = struct.unpack_from("<HH", resource, sequence + 8 + i * 4)
        fmt = resource[sequence + 0x19 + i]
        table = result[name] = dict(format=fmt, count=count, records=[])
        if fmt != 1:
            table["status"] = "no-stored-format-one-records"
            continue
        table["status"] = "decoded" if count else "empty"
        for j in range(count):
            at = sequence + offset + 8 * j
            if name == "speed":
                first, stop, multiplier = struct.unpack_from("<HHf", resource, at)
                if not math.isfinite(multiplier) or stop < first:
                    raise ValueError(f"invalid SEQ speed at {at:#x}")
                row = dict(first=first, stop_exclusive=stop, multiplier=multiplier)
            else:
                first, last, flags, unused = struct.unpack_from("<HHHH", resource, at)
                row = dict(first=first, last=last, flags=flags, flags_hex=hex(flags), unused=unused)
            table["records"].append(dict(row, record_offset=at))
        if name == "intervals":
            table["spans"] = flag_spans(frames, table["records"])
    return result


def adjacent_sequences(members, row):
    """Consecutive tagged SEQ words are candidates, not proof of a particular AI selection."""
    word = row + 4
    while word in members and members[word][0] == b"SEQ\0":
        yield word
        word += 4


def reverse_rows(members, mot, seq):
    if any(type(x) is not int for x in (mot, seq) if x is not None):
        raise ValueError("non-integer MOT/SEQ offset")
    matches = [(row, word) for row, (tag, start, _) in sorted(members.items())
               if tag == b"MOT\0" and (mot is None or start == mot)
               for word in adjacent_sequences(members, row) if seq is None or members[word][1] == seq]
    if not matches:
        raise ValueError("no matching adjacent MOT/SEQ directory pair")
    return matches


def cue_rows(resource, rows, *, effects=False, both_sequences=False, timeline=False, mot=None, seq=None,
             sound_literals=False):
    reverse = mot is not None or seq is not None
    if reverse and (rows or both_sequences):
        raise ValueError("reverse lookup excludes --row, --rows and --both-sequences")
    timeline = timeline or reverse
    effects = effects or timeline
    if not effects and not both_sequences and not sound_literals:
        return [sound_records(resource, row, word) for row, word in rows]
    members = bundle_members(resource)
    if reverse:
        rows = reverse_rows(members, mot, seq)
    results = []
    for row, word in rows:
        if both_sequences and word is not None:
            raise ValueError("--both-sequences cannot override an explicit :SEQ word")
        motion, end = checked_member(members, row, b"MOT\0")
        # gh_motion_open_mtb3 requires a nonempty clip and a complete track table.
        bounds(motion, 8, end)
        magic, frames, tracks, flags = struct.unpack_from("<4sHBB", resource, motion)
        if magic != b"mtb3" or not frames or not tracks:
            raise ValueError(f"invalid mtb3 at {motion:#x}")
        bounds(motion + 8, tracks * 12, end)
        if both_sequences:
            words = (row + 4, row + 8)
        elif timeline and word is None:
            words = tuple(adjacent_sequences(members, row))
            if not words:
                raise ValueError(f"no adjacent SEQ for MOT row {row:#x}")
        else:
            words = (row + 4 if word is None else word,)
        for sequence_word in words:
            sequence, end = checked_member(members, sequence_word, b"SEQ\0")
            if effects:
                cues = effect_records(resource, sequence, end)
            else:
                sequence_tables(resource, sequence, end)
            result = sound_records(resource, row, sequence_word, sound_literals=sound_literals,
                                   sequence_end=end)
            if effects:
                result["effects"] = cues
            if timeline:
                result.update(frames=frames, tracks=tracks, motion_flags=flags,
                              hex_offsets={k: hex(result[k]) for k in ("row", "sequence_row", "motion", "sequence")},
                              **timing_tables(resource, sequence, frames))
            results.append(result)
    return results


def recorded_binding(summary, size):
    """Use only an issued pair. A pending call can name a different clip."""
    if not isinstance(summary, dict) or summary.get("schema_version") != 1:
        raise ValueError("expected a CPU frontier summary")
    observation = summary["observations"]["QA_ENEMY_STOP"]
    if observation["status"] != "observed":
        raise ValueError("no observed enemy stop")
    stop = observation["value"]
    ctx = stop["death_context"]
    if type(ctx["sequence_flags"]) is not int or not 0 <= ctx["sequence_flags"] <= 0xffff:
        raise ValueError("invalid observed sequence flags")
    required = ("bound", "complete", "sequence_valid", "resource_same", "call_complete", "call_same_owner")
    if any(type(ctx[key]) is not int or ctx[key] != 1 for key in required):
        raise ValueError("missing completed motion owner")
    if type(ctx["resource_extent"]) is not int or ctx["resource_extent"] != size:
        raise ValueError("asset size differs from the recorded resource extent")
    mot, seq = ctx["motion_offset"], ctx["sequence_offset"]
    offsets = ("motion_offset", "sequence_offset", "call_motion", "call_candidate")
    if any(type(ctx[key]) is not int for key in offsets) or (mot, seq) != (ctx["call_motion"], ctx["call_candidate"]):
        raise ValueError("issued motion differs from retained motion")

    def sample(key):
        bits = ctx[key]
        if type(bits) is not int or not 0 <= bits <= 0xffffffff:
            raise ValueError("invalid binary32 sample")
        value, = struct.unpack("<f", struct.pack("<I", bits))
        if not math.isfinite(value):
            raise ValueError("nonfinite sample")
        return value

    return dict(log_sha256=summary["log"]["sha256"], line=observation["line"],
                pc=stop["pc"], stamp=stop["stamp"], motion=mot, sequence=seq,
                last_sample=sample("last_sample_bits"), cursor=sample("sample430"),
                observed_flags=ctx["sequence_flags"])


def annotate_sample(row, binding):
    """Compare the completed sample independently of the next cursor."""
    flags = row["intervals"]
    for key in ("last_sample", "cursor"):
        t = binding[key]
        if flags["format"] != 1 or not 0 <= t < row["frames"]:
            row[key] = None
            continue
        mask = 0
        for interval in flags["records"]:
            if interval["first"] <= t <= interval["last"]:
                mask |= interval["flags"]
        row[key] = dict(time=t, authored_flags=mask, flags_hex=hex(mask),
                        matches_observed=mask == binding["observed_flags"])


def parse_row(value):
    try:
        fields = value.split(":")
        if len(fields) not in (1, 2):
            raise ValueError()
        return int(fields[0], 0), int(fields[1], 0) if len(fields) == 2 else None
    except ValueError:
        raise argparse.ArgumentTypeError("expected MTB-word offset, optionally :SEQ-word offset")


def hexadecimal(value):
    try:
        offset = int(value, 16)
        if offset >= 0:
            return offset
    except ValueError:
        pass
    raise argparse.ArgumentTypeError("expected a hexadecimal DAT offset")


def cue_signatures(resource, rows, *, both_sequences=False):
    """Compare authored records without using physical offsets as identity."""
    result = {}
    for clip in cue_rows(resource, rows, timeline=True, both_sequences=both_sequences):
        pair = (clip["row"], clip["sequence_row"])
        if pair in result:
            raise ValueError(f"duplicate comparison pair {pair}")
        # cue_rows checks tags, member extents, table spans and overlap.
        seq = clip["sequence"]
        fields = {"motion_header": (clip["frames"], clip["tracks"], clip["motion_flags"])}
        for i, (name, stride) in enumerate((("speed", 8), ("sound", 12), ("intervals", 8), ("effects", 12))):
            offset, count = struct.unpack_from("<HH", resource, seq + 8 + 4 * i)
            fmt = resource[seq + 0x19 + i]
            if count and fmt != 1:
                raise ValueError(f"unverified {name} format {fmt} at {seq:#x}")
            start = seq + offset
            fields[name] = (fmt, count, resource[start:start + stride * count])
        result[pair] = fields
    return result


def compare_cues(index, assets, rows, *, verify_disc=False, both_sequences=False):
    """Summarize comparable fields. Only one complete DAT is read at a time."""
    if len(set(assets)) != len(assets) or len(assets) < 2 or not rows:
        raise ValueError("comparison requires distinct assets and explicit MOT rows")
    packs = {}
    for name in assets:
        data = read_resource(index, name, verify_disc=verify_disc and not packs)
        packs[name] = cue_signatures(data, rows, both_sequences=both_sequences)
        del data
    pairs = sorted(set().union(*(pack.keys() for pack in packs.values())))
    details = []
    for pair in pairs:
        missing = [name for name, pack in packs.items() if pair not in pack]
        present = [pack[pair] for pack in packs.values() if pair in pack]
        first = present[0]
        changed = {field: [name for name, pack in packs.items()
                           if pair in pack and pack[pair][field] != value]
                   for field, value in first.items()} if not missing else {}
        changed = {field: names for field, names in changed.items() if names}
        item = {"motion_word": hex(pair[0]), "sequence_word": hex(pair[1]),
                "missing": missing, "different_from_first": changed}
        if not missing and not changed:
            item["shared"] = {"frames": first["motion_header"][0], "tracks": first["motion_header"][1],
                              **{key: first[key][1] for key in ("speed", "sound", "intervals", "effects")}}
        details.append(item)
    return {"assets": assets, "pairs": details, "matching": sum("shared" in item for item in details),
            "scope": "MOT header fields and ordered SEQ table bytes only. Skeletons, motion payloads, "
                     "resource ownership, runtime dispatch and sound banks require separate checks."}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--index", type=Path, required=True)
    parser.add_argument("--asset", required=True)
    parser.add_argument("--compare-asset", action="append", metavar="DAT",
                        help="compare the selected rows to another indexed resource, repeatable")
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument("--row", action="append", type=parse_row,
                           help="MTB-word offset, optionally :SEQ-word offset for shared motions")
    selection.add_argument("--rows", nargs="+", type=hexadecimal, metavar="HEX",
                           help="timeline for each hexadecimal MOT word, e.g. --rows 98 B8 1B8")
    selection.add_argument("--frontier", type=Path,
                           help="look up the retained pair in a summarize-cpu-frontier.py JSON report")
    parser.add_argument("--mot", type=hexadecimal, help="find timelines by hexadecimal MOT data offset")
    parser.add_argument("--seq", type=hexadecimal, help="filter adjacent pairs by hexadecimal SEQ data offset")
    parser.add_argument("--timeline", action="store_true",
                        help="include effects, speed and combined flags for every adjacent SEQ or selected :SEQ")
    parser.add_argument("--verify-disc", action="store_true",
                        help="also hash the complete ISO against the index before reading the DAT")
    parser.add_argument("--effects", action="store_true",
                        help="include stored effect triggers from tagged MOT/SEQ members, before runtime gates")
    parser.add_argument("--both-sequences", action="store_true",
                        help="inspect both tagged SEQ words at row+4 and row+8, in order")
    parser.add_argument("--sound-literals", action="store_true",
                        help="include bounded SEQ sound-directory offsets and exact 12-byte records/LE words")
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    rows = [(row, None) for row in args.rows] if args.rows else args.row
    if args.frontier and (args.mot is not None or args.seq is not None or args.both_sequences):
        parser.error("--frontier requires the recorded pair alone")
    if not rows and not args.frontier and args.mot is None and args.seq is None:
        parser.error("select --row, --rows, --frontier, --mot or --seq")
    reverse = args.mot is not None or args.seq is not None
    if reverse and (rows or args.both_sequences):
        parser.error("reverse lookup excludes --row, --rows and --both-sequences")
    timeline = args.timeline or bool(args.rows or args.frontier) or reverse
    try:
        index = json.loads(args.index.read_bytes())
        if args.compare_asset:
            if not rows or reverse or args.frontier or args.sound_literals:
                parser.error("comparison requires --row or --rows without reverse lookup or literals")
            data = compare_cues(index, [args.asset, *args.compare_asset], rows,
                                verify_disc=args.verify_disc, both_sequences=args.both_sequences)
        else:
            resource = read_resource(index, args.asset, verify_disc=args.verify_disc)
            if args.frontier:
                binding = recorded_binding(json.loads(args.frontier.read_bytes()), len(resource))
                args.mot, args.seq = binding["motion"], binding["sequence"]
            data = {"asset": args.asset, "resource_sha256": hashlib.sha256(resource).hexdigest(),
                    "scope": "authored records before actor, surface and bank remapping",
                    "rows": cue_rows(resource, rows, effects=args.effects, both_sequences=args.both_sequences,
                                     timeline=timeline, mot=args.mot, seq=args.seq,
                                     sound_literals=args.sound_literals)}
            if args.frontier:
                data["recorded_binding"] = binding
                for row in data["rows"]:
                    annotate_sample(row, binding)
                data["scope"] += ". Recorded pair and raw sample times only. Asset identity and replay acceptance require separate checks"
            if args.verify_disc:
                data["verified_disc_sha256"] = index["source_iso"]["sha256"]
            if timeline:
                data["scope"] += (". MOT frames are indexed 0..frames-1. SEQ flag records keep inclusive authored "
                                  "ends. Spans OR the low 16 bits at integer samples with a unit window, before "
                                  "speed and rate adjustments. Adjacent SEQs are candidate bindings")
            if args.effects or timeline:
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
