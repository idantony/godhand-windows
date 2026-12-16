"""Find nearby DIV/DIVU and MFHI sites after a game RNG call in a local PS2 ELF."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import runpy
import struct

Elf = runpy.run_path(str(Path(__file__).with_name('audit-static-writes.py')))['Elf']


def scan(data, base, target):
    """List candidates. A nearby JAL alone does not establish a data dependency."""
    if base & 3 or target & 3:
        raise ValueError('unaligned code or target address')
    words = [w for w, in struct.iter_unpack('<I', data[:len(data) & ~3])]
    for i, call in enumerate(words):
        if call >> 26 != 3:
            continue
        pc = base + 4 * i
        if ((pc + 4) & 0xf0000000 | (call & 0x3ffffff) << 2) != target:
            continue
        constants = {}
        direct = True
        for j in range(i + 1, min(i + 18, len(words))):
            w = words[j]
            op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
            if j > i + 1 and w & 0xfc00fffe == 0x1a:
                # Stop before another HI writer, return or call. A compiler
                # may put BREAK in a branch-likely delay slot before MFHI.
                hi = None
                for k in range(j + 1, min(j + 12, len(words))):
                    v = words[k]
                    if v & 0xffff07ff == 0x10:
                        hi = base + 4 * k
                        break
                    if v >> 26 in (2, 3) or (v >> 26 == 0 and v & 63 in
                                              (8, 9, 17, 24, 25, 26, 27, 28, 29, 30, 31)):
                        break
                yield dict(call=pc, division=base + 4 * j, signed=not bool(w & 1),
                           dividend=rs, divisor=rt, immediate=constants.get(rt), remainder=hi,
                           direct_return=direct and rs == 2)
                break
            if op in (2, 3) or (op == 0 and w & 63 in (8, 9)):
                break
            if op in (9, 13) and rs == 0:
                value = w & 0xffff
                if op == 9 and value >= 0x8000:
                    value -= 65536
                if j > i + 1 and rt == 2:
                    direct = False
                if j > i + 1 or 16 <= rt <= 23:
                    constants[rt] = value
            elif w and j > i + 1:
                # Only uninterrupted immediate setup and NOPs are certified.
                direct = False
                constants.clear()


def check_annotations(sites, files):
    """Cross-check reviewed PC annotations without inferring arbitrary C types."""
    by_pc = {row['division']: row for row in sites}
    checked = []
    for path in files:
        for n, line in enumerate(path.read_text(encoding='utf-8').splitlines(), 1):
            mark = re.search(r'/\* ([\dA-F]{6,8}) (DIVU?) \*/', line)
            if not mark:
                continue
            pc = int(mark[1], 16)
            row = by_pc.get(pc)
            if (not row or not row['direct_return'] or not row['remainder'] or
                    row['signed'] != (mark[2] == 'DIV')):
                raise ValueError(f'{path}:{n}: unmatched RNG remainder at {pc:X}')
            literal = re.search(r'%\s*([0-9]+)([uU]?)\b', line)
            if (not literal or bool(literal[2]) == row['signed'] or
                    (row['immediate'] is not None and int(literal[1]) != row['immediate'])):
                raise ValueError(f'{path}:{n}: check remainder operand at {pc:X}')
            checked.append(dict(file=path.name, line=n, division=pc, immediate=row['immediate']))
    return checked


def audit(baseline, target):
    boot = json.loads(baseline.read_bytes())['boot']
    data = Path(boot['local_path']).read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if digest != boot['sha256']:
        raise ValueError('boot ELF differs from the local disc baseline')
    elf = Elf(data)
    rows = [row for base, source, size, _ in elf.segments
            for row in scan(data[source:source + size], base, target)]
    counts = Counter(('DIV' if r['signed'] else 'DIVU') for r in rows)
    direct = [r for r in rows if r['direct_return'] and r['remainder'] is not None]
    return dict(elf_sha256=digest, target=target, nearby=dict(counts), candidates=len(rows),
                direct_remainders=len(direct), direct_signed=sum(r['signed'] for r in direct),
                scope='Static candidates only. Check branches and source use before changing arithmetic.',
                sites=rows)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--baseline', type=Path, default=Path('analysis/disc-baseline.json'))
    p.add_argument('--target', type=lambda x: int(x, 0), default=0x31cfe0)
    p.add_argument('--output', type=Path, help='fresh path for detailed local findings')
    p.add_argument('--check', type=Path, nargs='+', help='C files with inline division PC comments')
    args = p.parse_args()
    result = audit(args.baseline, args.target)
    if args.check:
        result['checked'] = check_annotations(result['sites'], args.check)
        if not result['checked']:
            p.error('no reviewed division annotations found')
    if args.output:
        with args.output.open('x', encoding='utf-8') as out:
            json.dump(result, out, indent=2)
            out.write('\n')
    print(json.dumps({k: v for k, v in result.items() if k != 'sites'}))
