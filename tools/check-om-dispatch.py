#!/usr/bin/env python3
"""Check native prop factory bindings against the user's SLUS_215.03.

Decodes only the integer decision tree in 30FE68. Does not run a room,
load assets, or emit code. Pass hex kinds to inspect missing bindings too.
"""
import argparse
import hashlib
import re
import struct
from pathlib import Path

CORE = Path(__file__).resolve().parents[1] / "src" / "core"
START, END = 0x30FE68, 0x3125A4
FINGERPRINT = "140db4ed554bf5c6b66c020a13fb6e95b6bb6a5f08d6a35807c9fd1ec312dba7"


def load_tree(elf):
    # Only this build has the verified file offset and register assignments.
    with elf.open("rb") as source:
        source.seek(START - 0xFF000)
        raw = source.read(END - START)
    if hashlib.sha256(raw).hexdigest() != FINGERPRINT:
        raise ValueError("Expected the verified SLUS_215.03 factory decision tree")
    return struct.unpack(f"<{len(raw) // 4}I", raw)


def resolve(tree, kind):
    """Follow immediate comparisons from the prologue to the first creator JAL."""
    regs = {0: 0, 16: kind, 2: 0x3D8}

    def instruction(pc):
        if not START <= pc < END or pc % 4:
            raise ValueError(f"Unexpected target {pc:X}")
        op = tree[(pc - START) // 4]
        return op, op >> 26, (op >> 21) & 31, (op >> 16) & 31, (op & 65535) - ((op & 32768) << 1)

    def assignment(pc):
        op, code, left, dest, imm = instruction(pc)
        if not op or pc == 0x30FE8C:  # nop, saved return address
            return
        if code == 9:
            regs[dest] = regs[left] + imm
        elif code == 10:
            regs[dest] = int(regs[left] < imm)
        elif code == 13:
            regs[dest] = regs[left] | (imm & 65535)
        elif code == 0 and (op & 63) in (0x21, 0x2D, 0x2A):
            a, b = regs[left], regs[dest]
            regs[(op >> 11) & 31] = int(a < b) if (op & 63) == 0x2A else a + b
        else:
            raise ValueError(f"Unsupported comparison at {pc:X}")

    pc = 0x30FE88
    for _ in range(96):
        if pc == END:
            return None
        op, code, left, right, imm = instruction(pc)
        if code == 3:
            return (op & 0x3FFFFFF) << 2
        if code in (4, 5, 20, 21):
            taken = (regs[left] == regs[right]) == (code in (4, 20))
            if taken or code < 20:  # branch likely annuls a non-taken delay slot
                assignment(pc + 4)
            pc += 4 + 4 * imm if taken else 8
        else:
            assignment(pc)
            pc += 4
    raise ValueError(f"Decision tree limit for {kind:X}")


def bindings():
    factory = (CORE / "game_om_factory.c").read_text(encoding="utf8")
    switch = factory.split("static uint32_t creator(", 1)[1].split("default:", 1)[0]
    result = {}
    pending = []
    for key, target in re.findall(r"case\s+(0x\w+)\s*:|return\s+(0x\w+)\s*;", switch):
        if key:
            pending.append(int(key, 16))
        else:
            for kind in pending:
                if kind in result:
                    raise ValueError(f"Duplicate factory kind {kind:X}")
                result[kind] = int(target, 16)
            pending.clear()
    if pending or not {0x300, 0x30E, 0x40C} <= result.keys() or len(result) != switch.count("case "):
        raise ValueError("Unrecognized creator switch")
    fragment = (CORE / "game_om_fragments.c").read_text(encoding="utf8")
    for key, target in re.findall(r"\{\s*(0x[34][\da-f]+),\s*0x[\da-f]+,\s*(0x31[\da-f]{4}),", fragment, re.I):
        kind = int(key, 16)
        if kind in result:
            raise ValueError(f"Duplicate fragment kind {kind:X}")
        result[kind] = int(target, 16)
    if 0x302 not in result:
        raise ValueError("Unrecognized fragment profiles")
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    parser.add_argument("kinds", nargs="*", type=lambda x: int(x, 16))
    args = parser.parse_args()
    tree, native = load_tree(args.elf), bindings()
    kinds = args.kinds or sorted(native)
    failed = 0
    for kind in kinds:
        original = resolve(tree, kind)
        ok = original is not None and original == native.get(kind)
        if args.kinds or not ok:
            print(f"{kind:03X} original={original or 0:06X} native={native.get(kind, 0):06X}")
        failed += not ok
    print(f"{len(kinds)} factory bindings checked, {failed} differing or missing")
    return int(bool(failed))


if __name__ == "__main__":
    raise SystemExit(main())
