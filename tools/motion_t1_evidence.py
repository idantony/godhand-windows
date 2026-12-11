"""Conservative local-block evidence for the sixth argument to guest 2A8578."""
import struct

MASK = (1 << 64) - 1


def signed32(value):
    value &= 0xffffffff
    return value - 0x100000000 if value & 0x80000000 else value


def transfer(pc, word):
    op, rs, rt, fn = word >> 26, word >> 21 & 31, word >> 16 & 31, word & 63
    if op in (2, 3):
        return ((pc + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)
    if op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (op in (16, 17, 18) and rs == 8):
        offset = word & 65535
        return pc + 4 + (offset - 65536 if offset & 32768 else offset) * 4
    if op == 0 and fn in (8, 9, 12, 13):
        return -1  # indirect control transfer
    if op == 16 and rs == 16 and fn == 24:
        return -1  # ERET, no useful local fallthrough
    return None


def assign_t1(word, old):
    """Return (value, writes_t1 or None); unfamiliar instructions fail closed."""
    op, rs, rt, rd, fn = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31, word & 63
    reg = lambda r: 0 if r == 0 else old if r == 9 else None
    imm = word & 65535
    simm = imm - 65536 if imm & 32768 else imm
    if op in (8, 9, 10, 11, 12, 13, 14, 15, 24, 25):
        if rt != 9:
            return old, False
        value = reg(rs)
        if op == 15:
            return signed32(imm << 16) & MASK, True
        if value is None:
            return None, True
        if op in (8, 9):
            return signed32(value + simm) & MASK, True
        if op in (24, 25):
            return (value + simm) & MASK, True
        if op == 12:
            return value & imm, True
        if op == 13:
            return value | imm, True
        if op == 14:
            return value ^ imm, True
        return None, True
    if op == 0:
        # R5900 MULT/MULTU also have an authored rd result (unlike plain MIPS).
        if fn in (24, 25) and rd == 9:
            return None, True
        if fn in (8, 9, 12, 13, 15, 17, 19, 24, 25, 26, 27, 28, 29, 30, 31):
            return old, False
        if rd != 9:
            return old, False
        left, right = reg(rs), reg(rt)
        if fn in (37, 33, 45) and (rs == 0 or rt == 0):
            value = right if rs == 0 else left
            return (signed32(value) & MASK if value is not None and fn == 33 else value), True
        if left is not None and right is not None and fn in (36, 37, 38, 39):
            return {36: left & right, 37: left | right, 38: left ^ right, 39: ~(left | right) & MASK}[fn], True
        return None, True
    # Ordinary stores, cache operations and branches do not assign a GPR.
    if op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23, 31, 40, 41, 42, 43, 44, 45, 46, 47, 57, 61, 63):
        return old, False
    if op in (16, 17, 18):
        if rs in (0, 1, 2):
            return (None, True) if rt == 9 else (old, False)
        return old, False
    if op in (26, 27, 30, 32, 33, 34, 35, 36, 37, 38, 39, 48, 52, 55, 56, 60, 62):
        return (None, True) if rt == 9 else (old, False)
    return None, None  # MMI/extensions: potential clobber, never guess write semantics.


def inventory(elf, ranges, entries=()):
    if not ranges or len(ranges) > 64 or sum(end-start for start, end in ranges) > 1048576:
        raise ValueError('provide 1..64 ranges totaling at most 1MiB')
    for start, end in ranges:
        if start % 4 or end % 4 or end <= start:
            raise ValueError('ranges must be aligned, nonempty and end-exclusive')
        elf.read(start, end-start)
    # Scan all file-backed LOAD words for direct incoming targets, including
    # transfers outside the requested ranges. Data-looking targets only reduce
    # certainty. Never propagate a value across any transfer or join.
    leaders = set(entries) | {start for start, _ in ranges}
    for base, size, offset, _ in elf.segments:
        aligned = (-base) % 4
        for index in range(aligned, size-3, 4):
            word = struct.unpack_from('<I', elf.data, offset+index)[0]
            target = transfer(base+index, word)
            if target is not None:
                if target >= 0:
                    leaders.add(target)
                leaders.add(base+index+8)
    result = []
    for start, end in ranges:
        value, definition, block = None, None, start
        skip = set()
        for pc in range(start, end, 4):
            word = struct.unpack('<I', elf.read(pc, 4))[0]
            if pc in skip:
                if word >> 26 == 3 and transfer(pc, word) == 0x2a8578:
                    result.append(dict(call=f'{pc:08x}', target='002a8578', block_entry=f'{block:08x}',
                        t1_before_delay=None, delay_slot=f'{pc+4:08x}', delay_writes_t1=None,
                        t1_at_call=None, t1_definition=None, status='unknown',
                        unknown_reason='call_in_control_transfer_delay_slot', release_previous=None))
                continue
            if pc in leaders:
                value, definition, block = None, None, pc
            target = transfer(pc, word)
            if word >> 26 == 3 and target == 0x2a8578:
                before = value
                delay_pc = pc+4
                delay_available = delay_pc < end
                delay_write = False
                reason = None
                if delay_available:
                    delay = struct.unpack('<I', elf.read(delay_pc, 4))[0]
                    if transfer(delay_pc, delay) is not None:
                        value, definition, reason = None, None, 'control_transfer_in_delay_slot'
                    else:
                        value, delay_write = assign_t1(delay, value)
                        if delay_write:
                            definition = delay_pc
                        elif value is None:
                            definition = None
                else:
                    value, definition, reason = None, None, 'delay_slot_outside_requested_range'
                result.append(dict(call=f'{pc:08x}', target='002a8578', block_entry=f'{block:08x}',
                    t1_before_delay=before, delay_slot=f'{delay_pc:08x}', delay_writes_t1=delay_write if delay_available else None,
                    t1_at_call=value, t1_definition=f'{definition:08x}' if definition is not None else None,
                    status='known' if value is not None else 'unknown',
                    unknown_reason=reason or ('no_local_constant_after_entry_or_clobber' if value is None else None),
                    # 2A857C masks t1 to unsigned 16 bits before 2A85B0.
                    release_previous=(value & 0xffff == 0) if value is not None else None))
            if target is not None:
                skip.add(pc+4)
                value, definition = None, None
                block = pc+8
            else:
                value, writes = assign_t1(word, value)
                if writes:
                    definition = pc
                elif value is None:
                    definition = None
    return dict(calls=result, ranges=[dict(start=f'{a:08x}', end_exclusive=f'{b:08x}') for a,b in ranges],
        semantics='C release_previous is true when the low 16 bits of guest t1 are zero.',
        limitations=['Evidence only, not execution, prototype recovery or gameplay acceptance.',
                    'Constants are inferred only inside a local straight-line block; all transfers/entries/joins reset t1 to unknown. No branch path is guessed.',
                    'Direct incoming targets are scanned throughout file-backed LOADs; caller-supplied ranges/entries delimit known function entries. Unknown indirect entries are not recovered.',
                    'Unmodeled t1 writes invalidate the value; no original instruction bytes are emitted.'])
