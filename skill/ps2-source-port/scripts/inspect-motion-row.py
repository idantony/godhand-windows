"""Read numeric metadata from a God Hand MOT/SEQ row.

Use offset and size to select a resource within a local binary. Row offsets
are relative to the selected view. Supply --address-base for relocated words.
See gh_motion_open_mtb3 in src/assets/motion.c and the sequence reader in
src/core/game_actor_sequence.c. This checks header and table bounds only.
"""
import argparse
import json
import mmap
from pathlib import Path
import struct
import sys


def span(data, offset, size):
    if offset < 0 or size < 0 or offset > len(data) or size > len(data) - offset:
        raise ValueError("binary view or table out of bounds")


def u16(data, offset):
    span(data, offset, 2)
    return struct.unpack_from("<H", data, offset)[0]


def u32(data, offset):
    span(data, offset, 4)
    return struct.unpack_from("<I", data, offset)[0]


def inspect(data, row=None, motion=None, sequence=None, sequence_word=4,
            address_base=0, table_offset=0, table_size=None):
    """Return only numbers and row offsets. Addresses are never guessed/rebased."""
    if sequence_word not in (4, 8) or not 0 <= address_base <= 0xffffffff:
        raise ValueError("invalid sequence column or address base")
    if row is not None:
        if motion is not None or sequence is not None:
            raise ValueError("choose a row or an exact MOT/SEQ address pair")
        if row < 0 or row % 4:
            raise ValueError("row must be a nonnegative word-aligned offset")
        motion, sequence = u32(data, row), u32(data, row + sequence_word)
        rows = [row]
    else:
        if motion is None or sequence is None:
            raise ValueError("reverse lookup requires both exact MOT and SEQ addresses")
        if not 0 <= motion <= 0xffffffff or not 0 <= sequence <= 0xffffffff:
            raise ValueError("MOT/SEQ address outside unsigned 32-bit range")
        if table_offset < 0 or table_offset % 4:
            raise ValueError("table offset must be nonnegative and word-aligned")
        if table_size is None:
            table_size = len(data) - table_offset
        span(data, table_offset, table_size)
        end = table_offset + table_size
        rows = [at for at in range(table_offset, end - sequence_word - 3, 4)
                if u32(data, at) == motion and u32(data, at + sequence_word) == sequence]
        if not rows:
            raise ValueError("no exact word-aligned row pair in the selected table")
    mo, se = motion - address_base, sequence - address_base
    span(data, mo, 8)
    if bytes(data[mo:mo + 4]) != b"mtb3":
        raise ValueError("MOT signature is not mtb3")
    # Deliberately separate u16(+4), u8(+6), u8(+7). Never read +6 as frames.
    frames, tracks, track_flags = u16(data, mo + 4), data[mo + 6], data[mo + 7]
    if not frames or not tracks:
        raise ValueError("zero MTB3 frame or track count")
    span(data, mo + 8, tracks * 12)
    span(data, se, 32)
    if bytes(data[se:se + 4]) != b"SEQ\0":
        raise ValueError("SEQ signature is invalid")
    interval_offset, interval_count = u16(data, se + 0x10), u16(data, se + 0x12)
    if interval_count:
        if interval_offset < 32:
            raise ValueError("SEQ interval table overlaps its header")
        span(data, se + interval_offset, interval_count * 8)
    return dict(rows=rows, motion_address=motion, motion_offset=mo,
                sequence_address=sequence, sequence_offset=se, frames=frames,
                track_count=tracks, track_flags=track_flags,
                interval_offset=interval_offset, interval_count=interval_count,
                interval_enabled=int(data[se + 0x1b] == 1))


def inspect_file(path, offset=0, size=None, **query):
    """Map read-only: a large container is not copied into memory or rewritten."""
    with Path(path).open("rb") as stream:
        length = stream.seek(0, 2)
        if size is None:
            size = length - offset
        if offset < 0 or size <= 0 or offset > length or size > length - offset:
            raise ValueError("file view out of bounds or empty")
        with mmap.mmap(stream.fileno(), 0, access=mmap.ACCESS_READ) as mapped:
            view = memoryview(mapped)[offset:offset + size]
            try:
                result = inspect(view, **query)
            finally:
                view.release()
    result.update(view_offset=offset, view_size=size, address_base=query.get("address_base", 0))
    return result


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    number = lambda value: int(value, 0)
    parser.add_argument("file", type=Path)
    parser.add_argument("--offset", type=number, default=0, help="resource view file offset")
    parser.add_argument("--size", type=number, help="resource view byte size")
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--row", type=number, help="view-relative row offset")
    group.add_argument("--motion", type=number, help="exact MOT word for reverse lookup")
    parser.add_argument("--sequence", type=number, help="exact SEQ word for reverse lookup")
    parser.add_argument("--sequence-word", type=int, choices=(4, 8), default=4)
    parser.add_argument("--address-base", type=number, default=0,
                        help="subtract this base from MOT/SEQ words; no automatic address mapping")
    parser.add_argument("--table-offset", type=number, default=0)
    parser.add_argument("--table-size", type=number,
                        help="bound reverse lookup to the actual row table when known")
    args = vars(parser.parse_args(argv))
    path, offset, size = args.pop("file"), args.pop("offset"), args.pop("size")
    try:
        result = inspect_file(path, offset, size, **args)
    except (OSError, ValueError) as error:
        print("motion-row: " + str(error), file=sys.stderr)
        return 2
    print(json.dumps(result, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
