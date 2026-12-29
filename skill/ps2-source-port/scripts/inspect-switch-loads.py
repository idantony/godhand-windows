"""Inspect ELF32 little-endian MIPS u32 switch targets; static candidates only.

Only file-backed PT_LOAD bytes are read. No execution or equivalence proof.
Calls, conditional control flow, unfamiliar instructions and truncation require
review. Inspection includes branch delay slots, but never follows a branch.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import struct

MAX_FILE = 256 * 1024 * 1024
MAX_COUNT = 65536


class Image:
    def __init__(self, data):
        self.data = data
        if len(data) < 52 or data[:7] != b'\x7fELF\x01\x01\x01':
            raise ValueError('expected ELF32 little-endian version 1')
        header = struct.unpack_from('<HHIIIIIHHHHHH', data, 16)
        _, machine, version, _, phoff, _, _, ehsize, phsize, phnum, _, _, _ = header
        if machine != 8 or version != 1 or ehsize != 52 or phsize != 32 or not phnum:
            raise ValueError('unsupported MIPS ELF/program header layout')
        if phnum > 4096 or phoff > len(data) or phnum * phsize > len(data)-phoff:
            raise ValueError('truncated/excessive program header table')
        self.loads = []
        for i in range(phnum):
            kind, offset, va, _, filesz, memsz, flags, _ = struct.unpack_from('<8I', data, phoff+i*32)
            if kind != 1:
                continue
            if filesz > memsz or offset > len(data) or filesz > len(data)-offset or memsz > 0x100000000-va:
                raise ValueError('invalid PT_LOAD bounds')
            if filesz:
                self.loads.append((va, filesz, offset, flags))
        if not self.loads:
            raise ValueError('no file-backed PT_LOAD')

    def read(self, address, size):
        if address < 0 or size < 0 or address > 0xffffffff or size > 0x100000000-address:
            raise ValueError('address/size out of range')
        found = [(offset+address-va) for va, length, offset, _ in self.loads
                 if va <= address and address-va <= length and size <= length-(address-va)]
        if len(found) != 1:
            raise ValueError('unmapped, ambiguous or non-file-backed span')
        return self.data[found[0]:found[0]+size]

    def words(self, address, count):
        if address & 3 or count < 1 or count > MAX_COUNT:
            raise ValueError('unaligned address or excessive/empty count')
        return struct.unpack('<{}I'.format(count), self.read(address, count*4))


def decode(word):
    op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
    imm = word & 0xffff
    if imm & 0x8000:
        imm -= 0x10000
    return op, rs, rt, imm


def inspect(image, pc, limit=20):
    if pc & 3 or not 4 <= limit <= 128:
        return 'review: unaligned target or invalid instruction limit'
    words, reasons, pointer, row, pairs = [], set(), None, None, []
    delay, terminal = False, False
    for i in range(limit):
        try:
            word = image.words(pc+i*4, 1)[0]
        except ValueError:
            reasons.add('truncated/unmapped instruction or delay slot')
            break
        words.append(word)
        op, rs, rt, imm = decode(word)
        is_delay = delay
        delay = False
        if op == 35:  # lw
            if pointer is not None and rs == pointer[0]:
                if row is None:
                    row = (rt, imm)
                elif imm == row[1]+4 and rt != row[0]:
                    pairs.append((pointer[1], row[1], imm))
                else:
                    reasons.add('additional pointer load')
            elif pointer is None:
                pointer = (rt, imm)
                if rs == 0 or rt == 0:
                    reasons.add('unusual pointer registers')
            else:
                reasons.add('other load')
        elif word == 0:
            pass
        elif op == 3 or (op == 0 and word & 63 == 9) or (op == 1 and rt in (16, 17, 18, 19)):
            reasons.add('external/indirect call')
            delay = True
        elif op == 2 or (op == 0 and word & 63 == 8):
            delay, terminal = True, True
        elif op in (1, 4, 5, 6, 7, 20, 21, 22, 23):
            # beq zero,zero is an unconditional branch. Others cannot be
            # treated as equivalent leaves, including branch-likely slots.
            if not (op == 4 and rs == 0 and rt == 0):
                reasons.add('conditional branch')
            delay, terminal = True, op == 4 and rs == 0 and rt == 0
        else:
            reasons.add('other instruction')
        if is_delay:
            if delay:
                reasons.add('control transfer in delay slot')
            if terminal:
                break
    else:
        reasons.add('inspection limit reached')
    if not pairs:
        reasons.add('no adjacent row/sequence load pair')
    distinct = sorted(set(pairs))
    label = ' '.join('ptr{:+#x}/row{:+#x}/seq{:+#x}'.format(*pair) for pair in distinct) or 'unrecognized'
    return label + ('; review: '+', '.join(sorted(reasons)) if reasons else '; candidate (review control flow/callees)')


def groups(image, table, count, index_base):
    if index_base < 0 or index_base > 0xffffffff or count < 1 or count > MAX_COUNT or count-1 > 0xffffffff-index_base:
        raise ValueError('invalid count/index base')
    result = defaultdict(list)
    for i, pc in enumerate(image.words(table, count)):
        result[pc].append(index_base+i)
    return result


def ranges(values):
    parts, start, previous = [], values[0], values[0]
    for value in values[1:]+[None]:
        if value is not None and value == previous+1:
            previous = value
            continue
        parts.append('{:#x}'.format(start) if start == previous else '{:#x}-{:#x}'.format(start, previous))
        start = previous = value
    return ','.join(parts)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('elf', type=Path)
    parser.add_argument('--table', required=True, type=lambda v: int(v, 0))
    parser.add_argument('--count', required=True, type=lambda v: int(v, 0))
    parser.add_argument('--index-base', type=lambda v: int(v, 0), default=0)
    parser.add_argument('--instructions', type=int, default=20)
    args = parser.parse_args()
    try:
        if not 4 <= args.instructions <= 128:
            raise ValueError('instructions must be 4..128')
        # Bounded read also handles a file growing after stat().
        with args.elf.open('rb') as source:
            data = source.read(MAX_FILE+1)
        if len(data) > MAX_FILE:
            raise ValueError('ELF exceeds 256 MiB limit')
        image = Image(data)
        targets = groups(image, args.table, args.count, args.index_base)
        print('Static candidates only; lexical instruction scan, no execution/equivalence proof.')
        for pc, indices in sorted(targets.items()):
            print('{:08X} [{}]: {}'.format(pc, ranges(indices), inspect(image, pc, args.instructions)))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, 'error: {}\n'.format(error))


if __name__ == '__main__':
    main()
