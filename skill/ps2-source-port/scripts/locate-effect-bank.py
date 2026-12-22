"""Locate an EST member in a bounded asset using observed runtime table metadata."""
import argparse
import json
import mmap
import struct
from pathlib import Path

HEADER = struct.Struct("<4I")
TAGS = b"TBL\0TBL\0EMD\0"
ROW_BYTES = 0x2F0


def word(data, at):
    return struct.unpack_from("<I", data, at)[0]


def find_tables(data, start, length, member, table_bytes=None, rows=None, capacity=None):
    """Offsets in the report are relative to the beginning of the asset."""
    if start < 0 or length <= 0 or start + length > len(data) or member < 1:
        raise ValueError("invalid asset span or member")
    if any(x is not None and x <= 0 for x in (table_bytes, rows, capacity)):
        raise ValueError("expected positive observed counts")
    end = start + length
    pos = start + HEADER.size
    seen, matches = 0, []
    while True:
        hit = data.find(TAGS, pos, end)
        if hit < 0:
            break
        pos = hit + 1
        base = hit - HEADER.size
        count, tbl0, tbl1, emd = HEADER.unpack_from(data, base)
        if count != 3 or not 28 <= tbl0 < tbl1 < emd or base + emd + 20 > end:
            continue
        if data[base + emd:base + emd + 8] != b"EMD\0\1\0\0\0":
            continue
        size, at = emd - tbl1, base + tbl1
        if size < 4:
            continue
        slots = word(data, at)
        if slots > (size - 4) // 4:
            continue
        seen += 1
        if table_bytes is not None and size != table_bytes:
            continue
        if capacity is not None and capacity != slots:
            continue
        if member > slots:
            continue
        offset = word(data, at + 4 * member)
        if not 4 + slots * 4 <= offset <= size - 16:
            continue
        entry = at + offset
        if data[entry:entry + 4] != b"EST\0":
            continue
        n = word(data, entry + 4)
        if not n or (rows is not None and n != rows):
            continue
        stop = offset + 16 + n * ROW_BYTES
        if stop > size or any(offset < word(data, at + i * 4) < stop for i in range(1, slots + 1)):
            continue
        matches.append(dict(occurrence=seen - 1, bundle=base-start, table=at-start,
                            table_bytes=size, capacity=slots, member=member,
                            entry=entry-start, first_row=entry+16-start, rows=n))
    status = "unique" if len(matches) == 1 else "ambiguous" if matches else "missing"
    return dict(status=status, tables=seen, matches=matches)


def number(raw):
    return int(raw, 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("path", type=Path)
    parser.add_argument("--member", required=True, type=number)
    parser.add_argument("--offset", default=0, type=number)
    parser.add_argument("--length", type=number)
    for opt in ("table-bytes", "rows", "capacity"):
        parser.add_argument("--" + opt, type=number)
    args = parser.parse_args()
    if args.offset and not args.length:
        parser.error("specify the asset length with a nonzero offset")
    try:
        with args.path.open("rb") as stream, mmap.mmap(stream.fileno(), 0, access=mmap.ACCESS_READ) as data:
            length = args.length if args.length is not None else len(data)
            result = find_tables(data, args.offset, length, args.member, args.table_bytes,
                                 args.rows, args.capacity)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print(json.dumps(result, sort_keys=True))
    return 0 if result["status"] == "unique" else 1


if __name__ == "__main__":
    raise SystemExit(main())
