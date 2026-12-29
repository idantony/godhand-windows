"""Group PS2 switch selectors by target before porting a family of actions."""
import argparse
from pathlib import Path
import re
import struct


def group_targets(image: bytes, address: int, count: int, first: int = 1) -> dict[int, list[int]]:
    """Read an absolute jump table from a little-endian MIPS ELF32 file."""
    if len(image) < 52 or image[:6] != b"\x7fELF\x01\x01" or struct.unpack_from("<H", image, 18)[0] != 8:
        raise ValueError("expected a little-endian MIPS ELF32 file")
    if count < 1 or count > len(image) // 4 or address < 0 or address % 4:
        raise ValueError("invalid table address or count")
    table = struct.unpack_from("<I", image, 28)[0]
    stride, number = struct.unpack_from("<HH", image, 42)
    if stride < 32 or table + number * stride > len(image):
        raise ValueError("invalid program header table")
    spans = []
    for i in range(number):
        kind, offset, va, _, size, memory, flags, _ = struct.unpack_from("<8I", image, table + stride * i)
        if kind != 1:
            continue
        if size > memory or offset + size > len(image) or va + memory > 2**32:
            raise ValueError("invalid load segment")
        spans.append((va, va + size, offset, flags))

    def locate(pc, length, executable=False):
        for start, end, offset, flags in spans:
            if start <= pc and pc + length <= end and (not executable or flags & 1):
                return offset + pc - start
        raise ValueError(f"no suitable file-backed segment for {pc:#x}")

    base = locate(address, 4 * count)
    groups = {}
    for index in range(count):
        target = struct.unpack_from("<I", image, base + index * 4)[0]
        if target % 4:
            raise ValueError(f"unaligned target for index {first + index:#x}")
        locate(target, 4, executable=True)
        groups.setdefault(target, []).append(first + index)
    return groups


def number(value):
    return int(value, 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("address", type=number, help="virtual address of the first table word")
    parser.add_argument("count", type=number)
    parser.add_argument("--first", type=number, default=1)
    parser.add_argument("--cases", type=Path, help="compare with literal case labels in one native switch")
    parser.add_argument("--image-offset", type=number, default=0, help="ELF byte offset inside a local image")
    parser.add_argument("--image-bytes", type=number, help="exact embedded ELF file size")
    args = parser.parse_args()
    if args.image_offset < 0 or args.image_offset and args.image_bytes is None:
        parser.error("an embedded ELF needs a nonnegative offset and its file size")
    size = args.image_bytes if args.image_bytes is not None else args.elf.stat().st_size
    if not 0 < size <= 256 * 1024**2:
        parser.error("provide a positive ELF size of at most 256 MiB")
    try:
        with args.elf.open("rb") as stream:
            stream.seek(args.image_offset)
            data = stream.read(size)
        if len(data) != size:
            raise ValueError("truncated ELF file")
        groups = group_targets(data, args.address, args.count, args.first)
        labels = None
        if args.cases:
            code = args.cases.read_text(encoding="utf-8")
            labels = {number(pc) for pc in re.findall(r"^\s*case\s+(0[xX][0-9a-fA-F]+)[uUlL]*\s*:", code, re.M)}
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print(f"{args.count} selectors, {len(groups)} distinct targets")
    for target, indices in sorted(groups.items(), key=lambda item: (-len(item[1]), item[0])):
        note = "  no label" if labels is not None and target not in labels else ""
        print(f"{target:#010x}  {len(indices):4d}  {' '.join(map(hex, indices))}{note}")
    if labels is not None:
        print(f"{len(groups.keys() - labels)} targets without a literal case label")
        return int(bool(groups.keys() - labels))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
