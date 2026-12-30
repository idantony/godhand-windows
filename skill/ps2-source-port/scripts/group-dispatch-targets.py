"""Group PS2 switch selectors by target before porting a family of actions.

The positional table defines the selector domain (--first and count).
--with-table adds columns with that same domain. Repeat --with-range to
add columns with independent FIRST/COUNT and an executable DEFAULT_PC.
Columns retain that order. Each added range has its own default.
Use --prefix K to rank shared decisions by the first K columns and show
the distinct continuations below each one. --family-of S narrows this to
the group containing selector S. The complete set is checked either way.
Every declared table and default is validated, even outside the main domain.

The four 255EB0 decisions use two different lower bounds.
  group-dispatch-targets.py SLUS_215.03 0x441840 0x75 --first 0x205
    --with-range 0x441be0 0x205 0x75 0x25648c
    --with-range 0x441a20 0x20a 0x70 0x256454
    --with-range 0x441dc0 0x20a 0x70 0x256838
  (Join these lines into one command.)

Defaults describe original branches. Verify the caller's unsigned index
arithmetic and default jump independently in the original ELF.
"""
import argparse
from pathlib import Path
import re
import struct


def file_lookup(image: bytes):
    """Locate file-backed data and executable ranges in a MIPS ELF32 file."""
    if len(image) < 52 or image[:6] != b"\x7fELF\x01\x01" or struct.unpack_from("<H", image, 18)[0] != 8:
        raise ValueError("expected a little-endian MIPS ELF32 file")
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

    return locate


def group_targets(image: bytes, address: int, count: int, first: int = 1,
                  stride: int = 4) -> dict[int, list[int]]:
    """Read absolute jump targets, including pointers in strided records."""
    return {key[0]: indices for key, indices in group_parallel_targets(
        image, [address], count, first, stride).items()}


def table_targets(image, locate, address, count, stride):
    """Validate one whole file-backed table using the shared ELF locator."""
    if count < 1 or count > len(image) // 4 or stride < 4 or stride % 4:
        raise ValueError("invalid table stride or count")
    if address < 0 or address % 4:
        raise ValueError("invalid table address")
    base = locate(address, stride * (count - 1) + 4)
    targets = tuple(struct.unpack_from("<I", image, base + i * stride)[0] for i in range(count))
    for index, target in enumerate(targets):
        if target % 4:
            raise ValueError(f"unaligned target for table index {index:#x} at {address:#x}")
        locate(target, 4, executable=True)
    return targets


def group_parallel_targets(image, addresses, count, first=1, stride=4, ranges=()):
    """Group the main selector domain by same-domain and independent-range columns.

    Each extra range is (address, first, count, default_pc). Selectors below
    FIRST or at/above FIRST+COUNT use DEFAULT_PC. The index never wraps.
    """
    if not addresses:
        raise ValueError("at least one switch table is required")
    locate = file_lookup(image)
    columns = [table_targets(image, locate, address, count, stride) for address in addresses]
    extra = []
    for spec in ranges:
        if len(spec) != 4:
            raise ValueError("range requires address, first, count and default PC")
        address, start, length, default = spec
        if not isinstance(start, int) or start < 0 or start >= 2**32 or length < 1 or start + length > 2**32:
            raise ValueError("invalid range selector domain")
        if not isinstance(default, int) or default < 0 or default % 4:
            raise ValueError("invalid range default PC")
        locate(default, 4, executable=True)
        extra.append((start, table_targets(image, locate, address, length, stride), default))
    groups = {}
    for index in range(count):
        selector = first + index
        targets = tuple(column[index] for column in columns)
        targets += tuple(column[selector - start] if 0 <= selector - start < len(column) else default
                         for start, column, default in extra)
        groups.setdefault(targets, []).append(selector)
    return groups


def prefix_families(groups, width, selector=None):
    """Keep later differences visible when grouping by earlier decisions."""
    families = {}
    for targets, indices in groups.items():
        if not 0 < width < len(targets):
            raise ValueError("--prefix must leave at least one continuation column")
        families.setdefault(targets[:width], {})[targets[width:]] = indices
    if selector is not None:
        for key, rows in families.items():
            if any(selector in indices for indices in rows.values()):
                return [(key, rows)]
        raise ValueError("--family-of must be in the main selector domain")
    return sorted(families.items(), key=lambda item: (-sum(map(len, item[1].values())), item[0]))


def similar_handlers(image, targets, limit):
    """Suggest handler families, retaining all control transfers and the delay slot.

    Only constant materialization and load/store offsets can differ. A first
    return is a comparison boundary, never evidence of a complete function.
    """
    if not 3 <= limit <= 4096:
        raise ValueError("handler comparison needs 3..4096 words")
    locate = file_lookup(image)
    # addiu, ori, lui, daddiu, lw, sw, lwc1, swc1
    variable = {9, 13, 15, 25, 35, 43, 49, 57}
    families = {}
    entries = sorted(set(targets))
    for index, pc in enumerate(entries):
        stop = entries[index+1] if index+1 < len(entries) else 2**32
        signature, words = [], []
        for address in range(pc, min(stop, pc + limit * 4), 4):
            try:
                offset = locate(address, 4, executable=True)
            except ValueError:
                break
            word, = struct.unpack_from("<I", image, offset)
            words.append(word)
            signature.append(word & 0xffff0000 if word >> 26 in variable else word)
            if len(words) >= 2 and words[-2] == 0x03e00008:  # jr ra followed by its delay slot
                if len(words) >= 3:
                    families.setdefault(tuple(signature), []).append((pc, words))
                break
    for signature, group in families.items():
        if len(group) < 2:
            continue
        offsets = [i * 4 for i in range(len(signature))
                   if any(row[i] != group[0][1][i] for _, row in group[1:])]
        yield [pc for pc, _ in group], len(signature), offsets


def call_paths(image, targets, begin, end, convergent_branches=False):
    """Group bounded EE switch arms by ordered direct calls.

    Follow unconditional branches and fallthrough, including shared tails.
    By default a return ends a path and conditionals need manual review.
    In convergent mode both successors of an ordinary BEQ/BNE must reach
    the exclusive common end with the same ordered calls. A JAL contributes
    a callee, never its body. Arguments and delay-slot data effects require
    independent checks.
    """
    if not (0 <= begin < end <= 2**32) or begin % 4 or end % 4 or end - begin > 1024 * 1024:
        raise ValueError("expected aligned code range of at most 1 MiB")
    locate = file_lookup(image)
    start = locate(begin, end - begin, executable=True)

    def read(pc):
        return struct.unpack_from("<I", image, start + pc - begin)[0]

    def transfer(word):
        op = word >> 26
        if op == 3:
            return "call"
        if op == 2 or word >> 16 == 0x1000:
            return "jump"
        if word == 0x03e00008:
            return "return"
        if op == 0 and word & 63 in (8, 9, 12, 13):
            return "indirect or exception"
        if op in (1, 4, 5, 6, 7, 20, 21, 22, 23):
            return "conditional or REGIMM"
        if op in (16, 17, 18) and ((word >> 21) & 31) == 8:
            return "coprocessor branch"
        if word == 0x42000018:
            return "exception return"
        return None

    def inspect(entry):
        if not begin <= entry < end or entry % 4:
            return None, "entry outside code range"
        # No register/value inference: every ordinary BEQ/BNE successor must
        # independently reach END with exactly the same ordered JALs.
        budget = [4096]

        def walk(pc, ancestors, depth):
            if depth > 64:
                return None, "branch depth limit"
            seen, calls = set(ancestors), []
            while pc != end:
                if not begin <= pc < end or pc % 4:
                    return None, f"left range at {pc:#x}"
                if pc in seen:
                    return None, f"loop at {pc:#x}"
                if not budget[0]:
                    return None, "instruction limit"
                budget[0] -= 1
                seen.add(pc)
                word = read(pc)
                action = transfer(word)
                if action is None:
                    pc += 4
                    continue
                if action == "return" and not convergent_branches:
                    if pc + 4 >= end or transfer(read(pc + 4)):
                        return None, f"missing or unsafe delay slot at {pc:#x}"
                    break
                ordinary = convergent_branches and word >> 26 in (4, 5)
                if action not in ("call", "jump") and not ordinary:
                    return None, f"{action} before common end at {pc:#x}"
                if pc + 4 >= end or transfer(read(pc + 4)):
                    return None, f"missing or unsafe delay slot at {pc:#x}"
                # The slot executes on either successor and cannot transfer.
                if convergent_branches:
                    seen.add(pc + 4)
                if ordinary and action != "jump":
                    signed = (word & 0x7fff) - (word & 0x8000)
                    taken = pc + 4 + 4 * signed
                    left, reason = walk(taken, seen, depth + 1)
                    if reason:
                        return None, reason
                    right, reason = walk(pc + 8, seen, depth + 1)
                    if reason:
                        return None, reason
                    if left != right:
                        return None, f"divergent call paths at {pc:#x}"
                    return tuple(calls) + left, None
                if word >> 16 == 0x1000:
                    signed = (word & 0x7fff) - (word & 0x8000)
                    pc += 4 + 4 * signed
                    continue
                target = ((pc + 4) & 0xf0000000) | ((word & 0x03ffffff) << 2)
                if action == "call":
                    calls.append(target)
                    pc += 8
                else:
                    pc = target
            return tuple(calls), None

        return walk(entry, set(), 0)

    entries = sorted(set(targets))
    if len(entries) > 4096:
        raise ValueError("at most 4096 distinct switch targets")
    families, unresolved = {}, {}
    for entry in entries:
        calls, reason = inspect(entry)
        if reason is not None:
            unresolved[entry] = reason
        else:
            families.setdefault(calls, []).append(entry)
    return families, unresolved


def number(value):
    return int(value, 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("elf", type=Path)
    parser.add_argument("address", type=number, help="virtual address of the first table word")
    parser.add_argument("count", type=number)
    parser.add_argument("--first", type=number, default=1)
    parser.add_argument("--stride", type=number, default=4, help="bytes between pointers")
    parser.add_argument("--with-table", type=number, action="append", default=[],
                        help="group by this additional parallel table too (same index and stride, repeatable)")
    parser.add_argument("--with-range", type=number, nargs=4, action="append", default=[],
                        metavar=("ADDRESS", "FIRST", "COUNT", "DEFAULT_PC"),
                        help="add an independent selector range with executable default PC (repeatable)")
    parser.add_argument("--prefix", type=number, metavar="K",
                        help="group by the first K tables and list the remaining variants")
    parser.add_argument("--family-of", type=number, metavar="S",
                        help="show the shared prefix for selector S (defaults to one table)")
    parser.add_argument("--call-paths", type=number, nargs=2, metavar=("BEGIN", "END"),
                        help="group straight-line arms by JALs up to a common exit (exclusive)")
    parser.add_argument("--convergent-branches", action="store_true",
                        help="with --call-paths, accept BEQ/BNE only when both bounded paths reach END with identical JAL order; argument values are ignored")
    parser.add_argument("--compare-words", type=number, help="compare handler prefixes through jr ra and delay slot")
    parser.add_argument("--cases", type=Path, help="compare with literal case labels in one native switch")
    parser.add_argument("--image-offset", type=number, default=0, help="ELF byte offset inside a local image")
    parser.add_argument("--image-bytes", type=number, help="exact embedded ELF file size")
    args = parser.parse_args()
    if args.family_of is not None and args.prefix is None:
        args.prefix = 1
    if args.prefix is not None and not (args.with_table or args.with_range):
        parser.error("--prefix and --family-of require multiple tables")
    if args.convergent_branches and not args.call_paths:
        parser.error("--convergent-branches requires --call-paths")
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
        if args.with_table or args.with_range:
            if args.call_paths:
                raise ValueError("--call-paths operates on one table at a time")
            if args.compare_words is not None or args.cases:
                raise ValueError("--compare-words and --cases operate on one table at a time")
            tables = [args.address, *args.with_table]
            aligned = group_parallel_targets(data, tables, args.count, args.first, args.stride, args.with_range)
            print(f"{args.count} selectors, {len(tables) + len(args.with_range)} tables, {len(aligned)} distinct target groups")
            if args.prefix is not None:
                for head, variants in prefix_families(aligned, args.prefix, args.family_of):
                    columns = " ".join(f"{pc:#010x}" for pc in head)
                    total = sum(map(len, variants.values()))
                    print(f"Prefix {columns}  {total} selectors, {len(variants)} continuations")
                    for tail, indices in sorted(variants.items(), key=lambda item: (-len(item[1]), item[0])):
                        suffix = " ".join(f"{pc:#010x}" for pc in tail)
                        print(f"  {suffix}  {len(indices):4d}  {' '.join(map(hex, indices))}")
                return 0
            for targets, indices in sorted(aligned.items(), key=lambda item: (-len(item[1]), item[0])):
                columns = " ".join(f"{pc:#010x}" for pc in targets)
                print(f"{columns}  {len(indices):4d}  {' '.join(map(hex, indices))}")
            return 0
        groups = group_targets(data, args.address, args.count, args.first, args.stride)
        if args.call_paths:
            families, unresolved = call_paths(data, groups, *args.call_paths, convergent_branches=args.convergent_branches)
            print(f"{args.count} selectors, {len(groups)} targets, "
                  f"{len(families)} direct call patterns, {len(unresolved)} unresolved targets")
            for calls, entries in sorted(families.items(), key=lambda item: (-len(item[1]), item[0])):
                selectors = sorted(s for pc in entries for s in groups[pc])
                route = " ".join(map(hex, calls)) or "(no direct calls)"
                print(f"{len(selectors):4d}  {' '.join(map(hex, selectors))}  ->  {route}")
            for pc, reason in unresolved.items():
                print(f"Review {pc:#x} ({' '.join(map(hex, groups[pc]))})  {reason}")
            if args.compare_words is None and not args.cases:
                return 0
        similar = (list(similar_handlers(data, groups, args.compare_words))
                   if args.compare_words is not None else [])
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
    for entries, words, offsets in similar:
        sites = " ".join(map(hex, entries))
        delta = " ".join(map(hex, offsets)) or "none"
        print(f"Review {sites} ({words} words), changed byte offsets {delta}")
    if labels is not None:
        print(f"{len(groups.keys() - labels)} targets without a literal case label")
        return int(bool(groups.keys() - labels))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
