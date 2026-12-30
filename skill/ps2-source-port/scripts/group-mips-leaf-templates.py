"""Explicit fixed-length MIPS leaf-template search; no execution or equivalence claim.

All instruction bits stay exact except low16 at explicitly named LH/LHU/SH
byte offsets. The reference and every match must use one common immediate
internally. No automatic routine discovery or generic normalization is used.
"""
import argparse
from pathlib import Path
import json
import runpy
import struct

_shared = runpy.run_path(str(Path(__file__).with_name('group-direct-callers.py')))
executable_segments = _shared['executable_segments']
MAX_FILE = _shared['MAX_FILE']
HALFWORD = frozenset((33, 37, 41))  # LH, LHU, SH; not arbitrary loads/stores.
MAX_WORDS = 640


def parse_offsets(value):
    parts = value.split(',')
    if not parts or any(not x.strip() for x in parts):
        raise ValueError('same-offset needs nonempty comma-separated byte offsets')
    try:
        offsets = tuple(int(x.strip(), 0) for x in parts)
    except ValueError as error:
        raise ValueError('invalid same-offset integer') from error
    if len(set(offsets)) != len(offsets):
        raise ValueError('duplicate same-offset byte offset')
    return offsets


def validate(reference, words, offsets, limit):
    if not isinstance(reference, int) or reference < 0 or reference > 0xffffffff or reference & 3:
        raise ValueError('reference must be an aligned u32 PC')
    if not isinstance(words, int) or not 1 <= words <= MAX_WORDS or reference + words*4 > 0x100000000:
        raise ValueError('words must be 1..640 without PC overflow')
    if not offsets or len(offsets) > words or len(set(offsets)) != len(offsets):
        raise ValueError('nonempty unique same-offset byte offsets required')
    if any(not isinstance(x, int) or x < 0 or x & 3 or x >= words*4 for x in offsets):
        raise ValueError('same-offset must name aligned instructions inside template')
    if not isinstance(limit, int) or not 1 <= limit <= 128:
        raise ValueError('limit must be 1..128')


def search(data, reference, words, offsets, limit=12):
    offsets = tuple(offsets)
    validate(reference, words, offsets, limit)
    segments = executable_segments(data)
    byte_count = words * 4
    template = None
    for va, payload in segments:
        if va <= reference and reference + byte_count <= va + len(payload):
            template = bytes(payload[reference-va:reference-va+byte_count])
            break
    if template is None:
        raise ValueError('reference window must fit one executable file-backed segment')
    values = struct.unpack('<%dI' % words, template)
    slots = frozenset(x//4 for x in offsets)
    immediate = None
    for i in slots:
        word = values[i]
        if word >> 26 not in HALFWORD:
            raise ValueError('ignored immediate must belong to LH/LHU/SH')
        value = word & 0xffff
        if immediate is not None and value != immediate:
            raise ValueError('reference ignored immediates must all be equal')
        immediate = value
    # Choose a long exact block as an efficient byte-search anchor. An all-slot
    # template remains supported via an aligned scan, with high16 still exact.
    runs, start = [], None
    for i in range(words + 1):
        if i < words and i not in slots:
            if start is None:
                start = i
        elif start is not None:
            runs.append((start*4, i*4))
            start = None
    anchor = max(runs, key=lambda pair: pair[1]-pair[0]) if runs else None
    count, matches = 0, []
    for va, payload in segments:
        raw = bytes(payload)
        if anchor:
            begin, end = anchor
            needle = template[begin:end]
            def candidates():
                position = raw.find(needle)
                while position >= 0:
                    candidate = position - begin
                    if candidate >= 0 and not candidate & 3 and candidate + byte_count <= len(raw):
                        yield candidate
                    position = raw.find(needle, position + 1)
            starts = candidates()
        else:
            starts = range(0, len(raw)-byte_count+1, 4)
        for at in starts:
            shared = None
            valid = True
            for i, expected in enumerate(values):
                actual = struct.unpack_from('<I', raw, at + i*4)[0]
                if i in slots:
                    if actual & 0xffff0000 != expected & 0xffff0000:
                        valid = False
                        break
                    parameter = actual & 0xffff
                    if shared is not None and shared != parameter:
                        valid = False
                        break
                    shared = parameter
                elif actual != expected:
                    valid = False
                    break
            if valid:
                count += 1
                if len(matches) < limit:
                    matches.append(dict(pc='0x%08X' % (va+at), immediate='0x%04X' % shared))
    return dict(candidate_only=True, reference='0x%08X' % reference, words=words,
                same_offset=['0x%X' % x for x in sorted(offsets)], count=count,
                matches=matches, omitted=max(0, count-len(matches)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('elf', type=Path)
    parser.add_argument('--reference', required=True, type=lambda x: int(x, 0))
    parser.add_argument('--words', required=True, type=int)
    parser.add_argument('--same-offset', required=True)
    parser.add_argument('--limit', type=int, default=12)
    args = parser.parse_args()
    try:
        offsets = parse_offsets(args.same_offset)
        validate(args.reference, args.words, offsets, args.limit)
        with args.elf.open('rb') as stream:
            data = stream.read(MAX_FILE+1)
        print(json.dumps(search(data, args.reference, args.words, offsets, args.limit), indent=2))
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, 'error: %s\n' % error)


if __name__ == '__main__':
    main()
