"""Group direct MIPS memory operands by displacement and base register.
No register propagation, cross-call inference, execution or gate equivalence proof.
Range is [--start, --end). Offsets are signed 16-bit displacements.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import runpy
import struct
import sys

_shared = runpy.run_path(str(Path(__file__).with_name('group-direct-callers.py')))
executable_segments = _shared['executable_segments']
MAX_FILE = _shared['MAX_FILE']

# Explicit scalar MIPS / EE memory whitelist. CACHE/PREF and arithmetic excluded.
READ = {26: 'ldl', 27: 'ldr', 30: 'lq', 32: 'lb', 33: 'lh', 34: 'lwl',
        35: 'lw', 36: 'lbu', 37: 'lhu', 38: 'lwr', 39: 'lwu',
        48: 'll', 49: 'lwc1', 52: 'lld', 53: 'ldc1', 54: 'lqc2', 55: 'ld'}
WRITE = {31: 'sq', 40: 'sb', 41: 'sh', 42: 'swl', 43: 'sw', 44: 'sdl',
         45: 'sdr', 46: 'swr', 56: 'sc', 57: 'swc1', 60: 'scd',
         61: 'sdc1', 62: 'sqc2', 63: 'sd'}


def inventory(data, start, end, offsets=None):
    if not (0 <= start < end <= 0x100000000) or (start | end) & 3:
        raise ValueError('range must be aligned, nonempty, increasing unsigned 32-bit addresses')
    if offsets is not None and any(not -32768 <= x <= 32767 for x in offsets):
        raise ValueError('offset must be a signed 16-bit displacement')
    segments = executable_segments(data)
    # Require every requested instruction to be unambiguously file-backed code.
    cursor = start
    for va, code in segments:
        if va <= cursor < va + len(code):
            cursor = min(end, va + len(code))
            if cursor == end:
                break
    if cursor != end:
        raise ValueError('range crosses unmapped, non-executable or non-file-backed bytes')
    groups = defaultdict(list)
    for va, code in segments:
        lo, hi = max(start, va), min(end, va + len(code))
        for pc in range(lo, hi, 4):
            word = struct.unpack_from('<I', code, pc - va)[0]
            op = word >> 26
            if op not in READ and op not in WRITE:
                continue
            disp = word & 0xffff
            if disp & 0x8000:
                disp -= 0x10000
            if offsets is not None and disp not in offsets:
                continue
            base = (word >> 21) & 31
            direction = 'read' if op in READ else 'write'
            groups[(disp, base, direction)].append((pc, (READ if op in READ else WRITE)[op]))
    return dict(groups)


def number(value):
    return int(value, 0)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('elf', type=Path)
    parser.add_argument('--start', required=True, type=number)
    parser.add_argument('--end', required=True, type=number)
    parser.add_argument('--offset', action='append', type=number)
    args = parser.parse_args(argv)
    try:
        if args.elf.stat().st_size > MAX_FILE:
            raise ValueError('ELF exceeds size limit')
        groups = inventory(args.elf.read_bytes(), args.start, args.end,
                           None if args.offset is None else set(args.offset))
    except (OSError, ValueError, struct.error) as exc:
        parser.error(str(exc))
    print('Direct memory operands only. Follow the base registers to identify their owners.')
    print('The range end is exclusive. Check aliases and callees separately.')
    for (offset, base, direction), sites in sorted(groups.items()):
        label = ('-' if offset < 0 else '') + hex(abs(offset))
        print(f'offset={label} base=r{base} {direction} count={len(sites)}')
        print('  ' + ' '.join(f'0x{pc:08x}:{name}' for pc, name in sites))
    print(f'total={sum(map(len, groups.values()))} groups={len(groups)}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
