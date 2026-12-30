"""Group static ELF32 LE MIPS JAL sites by nearby a1/a2 and return tests.

Executable, file-backed PT_LOAD only. No execution, CFG proof or equivalence
claim: constants are local lexical evidence, not guaranteed path invariants.
Unknown definitions stay unknown; indirect callers are outside this inventory.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import struct
import sys

MAX_FILE = 256 * 1024 * 1024


def executable_segments(data):
    if len(data) < 52 or len(data) > MAX_FILE or data[:7] != b'\x7fELF\x01\x01\x01':
        raise ValueError('expected bounded ELF32 little-endian version 1')
    h = struct.unpack_from('<HHIIIIIHHHHHH', data, 16)
    if h[1] != 8 or h[2] != 1 or h[7] != 52 or h[8] != 32:
        raise ValueError('unsupported MIPS ELF/program headers')
    phoff, count = h[4], h[9]
    if not 0 < count <= 4096 or phoff > len(data) or count*32 > len(data)-phoff:
        raise ValueError('truncated/excessive program headers')
    loads = []
    for i in range(count):
        kind, offset, va, _, size, memory, flags, _ = struct.unpack_from('<8I', data, phoff+i*32)
        if kind != 1:
            continue
        if size > memory or offset > len(data) or size > len(data)-offset or memory > 0x100000000-va:
            raise ValueError('invalid PT_LOAD bounds')
        if size:
            loads.append((va, size, offset, flags))
    ordered = sorted(loads)
    if any(a[0]+a[1] > b[0] for a, b in zip(ordered, ordered[1:])):
        raise ValueError('ambiguous overlapping PT_LOAD spans')
    result = []
    for va, size, offset, flags in ordered:
        if flags & 1:
            if va & 3 or offset & 3:
                raise ValueError('unaligned executable PT_LOAD')
            result.append((va, memoryview(data)[offset:offset+size]))
    if not result:
        raise ValueError('no executable file-backed PT_LOAD')
    return result


def fields(word):
    return word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31, word & 63


def control(word):
    op, _, rt, _, fn = fields(word)
    return (op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or
            (op == 0 and fn in (8, 9, 12, 13)) or
            (op in (16, 17, 18) and ((word >> 21) & 31) == 8))


def apply_definition(state, word, pc):
    """Conservative, small whitelist. No unrecognized opcode preserves facts."""
    op, rs, rt, rd, fn = fields(word)
    immediate = word & 0xffff
    signed = immediate-0x10000 if immediate & 0x8000 else immediate
    if word == 0:
        return
    dest, value = None, None
    if op == 15 and rs == 0:  # lui
        dest, value = rt, immediate << 16
    elif op in (8, 9, 13, 25):  # addi[u]/daddiu, ori: known low u32 facts
        dest = rt
        source = state[rs][0]
        if source is not None:
            value = ((source | immediate) if op == 13 else source+signed) & 0xffffffff
    elif op == 0 and fn in (33, 37, 45) and (rs == 0 or rt == 0):  # [d]addu/or move
        dest, value = rd, state[rt if rs == 0 else rs][0]
    elif op == 0 and fn in (0, 2, 3, 4, 6, 7, 16, 18, 32, 33, 34, 35, 36, 37, 38, 39, 42, 43):
        dest = rd
    elif op in (10, 11, 12, 14, 24, 26, 27, 32, 33, 34, 35, 36, 37, 38, 39, 48, 52, 55):
        dest = rt  # writes a GPR, but no constant inference
    elif op in (40, 41, 42, 43, 44, 45, 46, 49, 53, 57, 61, 63):
        return  # stores/FPR loads do not write a GPR
    else:
        state[:] = [(None, None)]*32
        state[0] = (0, None)
        return
    if dest:
        state[dest] = (value, pc if value is not None else None)


def return_test(words, index):
    # Only skip NOPs. An intervening operation may replace or consume v0.
    for i in range(index+2, min(index+5, len(words))):
        word = words[i]
        if word == 0:
            continue
        op, rs, rt, _, _ = fields(word)
        test = None
        if op in (4, 5, 20, 21) and {rs, rt} == {0, 2}:
            test = 'v0==0' if op in (4, 20) else 'v0!=0'
            if op in (20, 21):
                test += ' (likely)'
        elif rs == 2 and rt == 0 and op in (6, 7, 22, 23):
            test = 'v0<=0' if op in (6, 22) else 'v0>0'
            if op in (22, 23):
                test += ' (likely)'
        if test:
            return test, i, i+1 < len(words)
        return 'unknown/unobserved', None, None
    return 'unknown/unobserved', None, None


def legal_guard_delay(word, call_delay=False):
    """Small scalar/EE load-store whitelist; unknown encodings are excluded."""
    if control(word):
        return False
    op, rs, rt, rd, fn = fields(word)
    shift = (word >> 6) & 31
    dest = None
    if op == 0:
        if fn in (0, 2, 3) and rs == 0:
            dest = rd
        elif fn in (4, 6, 7, 33, 35, 36, 37, 38, 39, 42, 43, 45, 47) and shift == 0:
            dest = rd
        else:
            return False
    elif op in (8, 9, 10, 11, 12, 13, 14, 24, 25, 26, 27, 30, 32, 33, 34, 35, 36, 37, 38, 39, 48, 52, 55):
        dest = rt
    elif op == 15 and rs == 0:
        dest = rt
    elif op in (31, 40, 41, 42, 43, 44, 45, 46, 49, 53, 57, 61, 63):
        pass
    elif op == 17 and ((rs in (0, 2, 4, 6) and word & 0x7ff == 0) or
                       (rs in (16, 17) and fn in (0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 32, 36))):
        dest = rt if rs in (0, 2) else None
    else:
        return False
    return not (call_delay and dest == 31)


def guarded_call(words, index, va, producer):
    """Classify a six-instruction prefix and its bounded local continuation.

    Require file-backed destinations within this code span. Non-immediate
    tails need an unconditional branch with a known delay slot or a single
    recognized extra instruction. A local match says nothing about other
    ways into the code, register equivalence or the effects of each path.
    """
    if index < 4 or index + 2 >= len(words) or words[index] >> 26 != 3:
        return None
    start = index - 4
    call = words[start]
    pc = va + start * 4
    if call >> 26 != 3 or (((pc + 4) & 0xf0000000) | ((call & 0x03ffffff) << 2)) != producer:
        return None
    if start and control(words[start - 1]):
        return None
    branch = words[index - 2]
    op, rs, rt, _, _ = fields(branch)
    if op not in (4, 5, 20, 21) or {rs, rt} != {0, 2}:
        return None
    if not (legal_guard_delay(words[start + 1], True) and
            legal_guard_delay(words[index - 1]) and legal_guard_delay(words[index + 1], True)):
        return None
    def signed(word):
        return (word & 0xffff) - (0x10000 if word & 0x8000 else 0)

    skip = index - 1 + signed(branch)
    if not index + 2 <= skip < len(words):
        return None
    # Only the adjacent skip is immediate. Keep longer tails separate.
    if skip == index + 2:
        return dict(condition='v0!=0' if op in (4, 20) else 'v0==0', likely=op in (20, 21),
                    producer_pc=pc, branch_pc=va + (index - 2) * 4)
    result = dict(condition='v0!=0' if op in (4, 20) else 'v0==0', likely=op in (20, 21),
                  producer_pc=pc, branch_pc=va + (index - 2) * 4, skip_pc=va + skip * 4)
    tail = words[index + 2]
    if tail >> 16 == 0x1000 and skip >= index + 4 and legal_guard_delay(words[index + 3]):
        destination = index + 3 + signed(tail)
        if not 0 <= destination < len(words):
            return None
        result.update(kind='join' if destination == skip else 'split',
                      tail_pc=va + (index + 2) * 4, destination_pc=va + destination * 4)
        return result
    if skip == index + 3 and legal_guard_delay(tail):
        result.update(kind='extra', tail_pc=va + (index + 2) * 4, destination_pc=va + skip * 4)
        return result
    return None


def callers(data, targets, lookback=8, guarded_by=None):
    if not 1 <= lookback <= 64 or not targets or any(t < 0 or t > 0xffffffff or t & 3 for t in targets):
        raise ValueError('aligned u32 targets and lookback 1..64 required')
    if guarded_by is not None and (guarded_by < 0 or guarded_by > 0xffffffff or guarded_by & 3):
        raise ValueError('guard producer must be an aligned u32 target')
    result = []
    for va, payload in executable_segments(data):
        # Avoid expanding an entire executable into Python integer objects.
        words = payload[:len(payload)//4*4].cast('I')
        if sys.byteorder != 'little':
            from array import array
            words = array('I', words)
            words.byteswap()
        for index, word in enumerate(words):
            if word >> 26 != 3:
                continue
            pc = va+index*4
            target = ((pc+4) & 0xf0000000) | ((word & 0x03ffffff) << 2)
            if target not in targets:
                continue
            state = [(None, None)]*32
            state[0] = (0, None)
            start = max(0, index-lookback)
            for j in range(start, index):
                # A preceding call can clobber all argument values, including
                # the value its own delay slot prepared for that call.
                if control(words[j]) or (j and control(words[j-1])):
                    state[:] = [(None, None)]*32
                    state[0] = (0, None)
                else:
                    apply_definition(state, words[j], va+j*4)
            delay = index+1 < len(words)
            # JAL replaces the link register before the delay slot.
            state[31] = (None, None)
            if delay:
                apply_definition(state, words[index+1], pc+4)
            else:
                state[:] = [(None, None)]*32
            feature, branch, branch_delay = return_test(words, index)
            notes = []
            if index and control(words[index-1]):
                notes.append('JAL in control-transfer delay slot: review')
            if not delay:
                notes.append('missing JAL delay slot')
            elif control(words[index+1]):
                notes.append('control transfer in JAL delay slot: review')
            if branch is not None and not branch_delay:
                notes.append('missing return-branch delay slot')
            result.append(dict(pc=pc, target=target, a1=state[5], a2=state[6],
                               return_test=feature, branch_pc=None if branch is None else va+branch*4,
                               notes=notes))
            if guarded_by is not None:
                match = guarded_call(words, index, va, guarded_by)
                tail = match and 'kind' in match
                result[-1]['guard'] = None if tail else match
                result[-1]['guard_tail'] = match if tail else None
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('elf', type=Path)
    parser.add_argument('target', nargs='+', type=lambda v: int(v, 0))
    parser.add_argument('--lookback', type=int, default=8)
    parser.add_argument('--guarded-by', type=lambda v: int(v, 0),
                        help='optional producer JAL for strict adjacent return guards')
    parser.add_argument('--sites', type=int, default=8, help='locations per group (0 means all)')
    args = parser.parse_args()
    try:
        if args.sites < 0:
            raise ValueError('sites must be nonnegative')
        with args.elf.open('rb') as fp:
            data = fp.read(MAX_FILE+1)
        found = callers(data, set(args.target), args.lookback, args.guarded_by)
    except (OSError, ValueError, struct.error) as error:
        parser.exit(2, 'error: {}\n'.format(error))
    print('Static lexical candidates only; indirect calls/CFG invariants are not inferred.')
    for target in sorted(set(args.target)):
        selected = [item for item in found if item['target'] == target]
        if args.guarded_by is not None:
            guards = defaultdict(list)
            for item in selected:
                guard = item.get('guard')
                if guard:
                    guards[(guard['condition'], guard['likely'])].append(item)
            print('  guarded-by {:08X}: {} lexical candidates; other entries are not guaranteed; unknowns excluded'.format(
                args.guarded_by, sum(map(len, guards.values()))))
            for (condition, likely), sites in sorted(guards.items()):
                print('    consume={} likely={} count={}'.format(condition, likely, len(sites)))
                for item in sites[:args.sites or len(sites)]:
                    guard = item['guard']
                    print('      producer={:08X} branch={:08X} consumer={:08X}'.format(
                        guard['producer_pc'], guard['branch_pc'], item['pc']))
                if args.sites and len(sites) > args.sites:
                    print('      ... {} more'.format(len(sites)-args.sites))
            tails = defaultdict(list)
            for item in selected:
                tail = item.get('guard_tail')
                if tail:
                    tails[(tail['kind'], tail['condition'], tail['likely'])].append(item)
            print('  non-immediate lexical tails: {}; split/join are structural only; extra is not equivalent; other entries/path effects unknown'.format(
                sum(map(len, tails.values()))))
            for (kind, condition, likely), sites in sorted(tails.items()):
                print('    {} consume={} likely={} count={}'.format(kind, condition, likely, len(sites)))
                for item in sites[:args.sites or len(sites)]:
                    tail = item['guard_tail']
                    print('      consumer={:08X} tail={:08X} skip={:08X} destination={:08X}'.format(
                        item['pc'], tail['tail_pc'], tail['skip_pc'], tail['destination_pc']))
                if args.sites and len(sites) > args.sites:
                    print('      ... {} more'.format(len(sites)-args.sites))
        grouped = defaultdict(list)
        for item in selected:
            grouped[(item['a1'][0], item['a2'][0], item['return_test'])].append(item)
        print('{:08X}: {} direct JAL sites, {} groups'.format(target, len(selected), len(grouped)))
        for (a1, a2, feature), sites in sorted(grouped.items(), key=lambda p: (-len(p[1]), repr(p[0]))):
            value = lambda v: '?' if v is None else '0x{:08X}'.format(v)
            print('  a1={} a2={} return={} count={}'.format(value(a1), value(a2), feature, len(sites)))
            for item in sites[:args.sites or len(sites)]:
                evidence = ' '.join('{}@{:08X}'.format(name, item[name][1])
                                    for name in ('a1', 'a2') if item[name][1] is not None)
                print('    {:08X} {}{}'.format(item['pc'], evidence,
                      ' ['+'; '.join(item['notes'])+']' if item['notes'] else ''))
            if args.sites and len(sites) > args.sites:
                print('    ... {} more'.format(len(sites)-args.sites))


if __name__ == '__main__':
    main()
