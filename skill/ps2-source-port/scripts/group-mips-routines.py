"""Find MIPS routines that may share an implementation.

Only file-backed executable ELF spans are read. Registers, stack accesses,
stores, branches, absolute JAL targets and delay slots remain exact. Ordinary
non-stack load offsets and immediate arithmetic constants may be parameters.
The optional JALR mode reports unresolved calls. Inspect the underlying
method tables before sharing code. The tool never executes a guest instruction.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import json
import runpy
import struct

_shared = runpy.run_path(str(Path(__file__).with_name('group-direct-callers.py')))
executable_segments = _shared['executable_segments']
MAX_FILE = _shared['MAX_FILE']
MIN_WORDS = 12
MAX_WORDS = 640
LOADS = frozenset((30, 32, 33, 34, 35, 36, 37, 38, 39, 48, 49, 52, 53, 54, 55))
CONSTANTS = frozenset((8, 9, 10, 11, 12, 13, 14, 15, 24, 25))


def prologue(word):
    return word >> 16 == 0x27bd and bool(word & 0x8000)


def transfer(word, allow_jalr=False):
    op, rs, rt, fn = word >> 26, (word >> 21) & 31, (word >> 16) & 31, word & 63
    if op == 3:
        return 'call'
    if op in (2, 29):  # J/JALX: no cross-routine tail/ISA-mode inference.
        return 'reject'
    # Only a conventional link into ra can return to the next instruction.
    # The register, function word and delay slot all stay exact in the key.
    if allow_jalr and op == 0 and word & 0x1fffff == 0xf809 and rs not in (0, 31):
        return 'indirect'
    if op == 0 and fn in (8, 9, 12, 13):
        return 'return' if word == 0x03e00008 else 'reject'
    if op == 1:
        return 'branch' if rt in (0, 1, 2, 3) else 'reject'
    if op in (4, 5, 6, 7, 20, 21, 22, 23):
        return 'branch'
    if op in (16, 17, 18) and rs == 8:
        return 'branch'
    if op == 16:  # Privileged/unknown system flow is outside this inventory.
        return 'reject'
    return None


def parameter(word, delay=False):
    if delay:
        return None
    op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
    # Never erase either use or definition of sp, including load destinations.
    if rs == 29 or rt == 29:
        return None
    if op in LOADS:
        return 'load_offset'
    if op in CONSTANTS:
        return 'constant'
    return None


def extract(words, index, va, max_words=MAX_WORDS, *, allow_jalr=False):
    """Return a candidate only if every direct branch stays inside the body."""
    if not MIN_WORDS <= max_words <= MAX_WORDS:
        raise ValueError('max_words must be 12..640')
    if index < 0 or index >= len(words) or not prologue(words[index]):
        return None
    stop = min(len(words), index + max_words)
    delays, branches, calls = set(), [], []
    end = None
    for i in range(index, stop):
        word = words[i]
        if i != index and prologue(word):
            return None
        kind = transfer(word, allow_jalr)
        if i in delays:
            if kind:
                return None
            continue
        if kind == 'reject':
            return None
        if kind:
            if i + 1 >= stop:
                return None
            delays.add(i + 1)
            if kind == 'return':
                # Validate the return delay slot too; it cannot start a function.
                if transfer(words[i + 1]) or prologue(words[i + 1]):
                    return None
                end = i + 2
                break
            if kind == 'indirect':
                continue
            if kind == 'call':
                pc = va + i * 4
                calls.append(((pc + 4) & 0xf0000000) | ((word & 0x03ffffff) << 2))
            else:
                immediate = word & 0xffff
                offset = immediate - 0x10000 if immediate & 0x8000 else immediate
                branches.append(i + 1 + offset)
    if end is None or end - index < MIN_WORDS or len(calls) < 2:
        return None
    if any(target < index or target >= end or target in delays for target in branches):
        return None
    body = tuple(words[index:end])
    key, params = [], {}
    for j, word in enumerate(body):
        kind = parameter(word, index + j in delays)
        if kind:
            key.append(('parameter', word & 0xffff0000))
            params[j] = (kind, word & 0xffff)
        elif word >> 26 == 3:
            pc = va + (index + j) * 4
            key.append(('call', ((pc + 4) & 0xf0000000) | ((word & 0x03ffffff) << 2)))
        else:
            key.append(('exact', word))
    unknown = tuple(j * 4 for j, word in enumerate(body) if transfer(word, allow_jalr) == 'indirect')
    return dict(pc=va + index * 4, length=len(body), calls=tuple(calls), indirect_offsets=unknown,
                key=tuple(key), params=params)


def groups(data, contains=None, max_words=MAX_WORDS, *, allow_jalr=False):
    if contains is not None and (contains < 0 or contains > 0xffffffff or contains & 3):
        raise ValueError('contains must be an aligned u32 PC')
    grouped = defaultdict(list)
    for va, payload in executable_segments(data):
        # A partial final word can never be a valid instruction/delay slot.
        count = len(payload) // 4
        for i in range(count):
            word = struct.unpack_from('<I', payload, i * 4)[0]
            if prologue(word):
                # Decode at most one bounded candidate, never the whole ELF
                # into Python integers. Explicit LE also works on BE hosts.
                end = min(count, i + max_words)
                words = tuple(v[0] for v in struct.iter_unpack('<I', payload[i*4:end*4]))
                item = extract(words, 0, va + i * 4, max_words, allow_jalr=allow_jalr)
                if item is not None:
                    grouped[item['key']].append(item)
    result = [items for items in grouped.values() if len(items) >= 2 and
              (contains is None or any(x['pc'] <= contains < x['pc'] + x['length'] * 4 for x in items))]
    return sorted(result, key=lambda items: (-len(items), -items[0]['length'], items[0]['pc']))


def summarize(items, sites=12, differences=32):
    chosen = items[:sites]
    positions = sorted({i for x in items for i in x['params']
                        if len({v['params'].get(i) for v in items}) > 1})
    return dict(count=len(items), words=items[0]['length'],
                starts=['0x%08X' % x['pc'] for x in chosen],
                omitted_starts=max(0, len(items)-sites),
                unresolved_jalr_offsets=list(items[0]['indirect_offsets']),
                jal_targets=['0x%08X' % target for target in items[0]['calls']],
                differences=[dict(word_index=i, byte_offset=4*i,
                                  kind=items[0]['params'][i][0],
                                  parameters=['0x%04X' % x['params'][i][1] for x in chosen])
                             for i in positions[:differences]],
                omitted_difference_positions=max(0, len(positions)-differences))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('elf', type=Path)
    parser.add_argument('--contains', type=lambda s: int(s, 0))
    parser.add_argument('--limit', type=int, default=12)
    parser.add_argument('--max-words', type=int, default=MAX_WORDS)
    parser.add_argument('--allow-jalr', action='store_true',
                        help='keep exact jalr ra,rs words and report unresolved call sites in bytes')
    args = parser.parse_args()
    try:
        if not 1 <= args.limit <= 128 or not MIN_WORDS <= args.max_words <= MAX_WORDS:
            raise ValueError('limit must be 1..128 and max-words 12..640')
        with args.elf.open('rb') as stream:
            data = stream.read(MAX_FILE + 1)
        candidates = groups(data, args.contains, args.max_words, allow_jalr=args.allow_jalr)
        print(json.dumps(dict(candidate_only=True, groups=[summarize(x) for x in candidates[:args.limit]],
                              omitted_groups=max(0, len(candidates)-args.limit)), indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, 'error: %s\n' % error)


if __name__ == '__main__':
    main()
