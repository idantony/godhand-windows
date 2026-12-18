"""Read-only ELF32 switch target evidence, never decompiler-label validation.

Use --table NAME:HEX_VA:COUNT repeatedly. Each index is read from actual ELF
words and its target prefix hashed; direct J/JAL and conditional branch targets
are reported to make case-label transcription reviewable. This does not infer
the index expression, delay-slot effects, prototype, or whole function body.

Alternatively --give 7,18,25,34 selects compact rows from eleven known
Give dispatches on the project's pinned boot ELF. Override the sites with
repeatable --dispatch NAME:FUNCTION_VA:INDEX_VA (hex ADDIU address).
Function labels are navigation hints. The local instruction checks do not
establish which branches a caller actually reaches.

Use --site 25465c,25477c,2740d8 --selector 0x227,0x20a for local
LW +564 dispatches on the pinned boot ELF. Both lists use hex and are
repeatable. The guarded form reports the zero prerequisites separately.
--actor-range START:END compares two or more selectors across recognized
sites in a half-open hex range. Skipped candidates are not evidence.
"""
from __future__ import annotations
import argparse
import hashlib
import json
from pathlib import Path
import re
import runpy
import struct
import sys


# Function label and index adjustment VA only. Derive each table, length,
# first value and out-of-range destination from the supplied ELF.
GIVE_SITES = (
    ("Heat", 0x20a178, 0x20a3fc),
    ("amplification", 0x20a178, 0x20a54c), ("damage", 0x20a178, 0x20a594),
    ("cooldown", 0x20a178, 0x20a710), ("counter", 0x20a178, 0x20b034),
    ("D398", 0x20d398, 0x20d4cc), ("CD00", 0x20cd00, 0x20ce0c),
    ("living", 0x20a178, 0x20bd44), ("dead", 0x20a178, 0x20bb58),
    ("stun", 0x208be0, 0x208ddc), ("points", 0x208be0, 0x208d5c),
)


def target_prefix(address, read):
    if not address or address & 3:
        raise ValueError("zero/unaligned switch target")
    raw = read(address, 32)
    edges = []
    for i, word in enumerate(struct.unpack("<8I", raw)):
        pc, opcode = address + 4*i, word >> 26
        if opcode in (2, 3):
            target = ((pc+4) & 0xf0000000) | ((word & 0x3ffffff) << 2)
            edges.append({"pc": f"{pc:08x}", "kind": "JAL" if opcode == 3 else "J", "target": f"{target:08x}"})
        elif opcode in (1, 4, 5, 6, 7, 20, 21, 22, 23):
            imm = word & 0xffff
            if imm & 0x8000:
                imm -= 0x10000
            edges.append({"pc": f"{pc:08x}", "kind": "conditional_branch_encoding", "target": f"{(pc+4+4*imm)&0xffffffff:08x}"})
    return {"target": f"{address:08x}", "prefix32_sha256": hashlib.sha256(raw).hexdigest(), "prefix_direct_edges": edges}


def table(address, count, read):
    if address & 3 or not 1 <= count <= 2048:
        raise ValueError("invalid switch table alignment/count")
    raw = read(address, 4*count)
    return {"address": f"{address:08x}", "count": count, "sha256": hashlib.sha256(raw).hexdigest(),
            "entries": [dict(index=i, **target_prefix(target, read)) for i, target in enumerate(struct.unpack("<"+"I"*count, raw))]}


def signed16(word):
    return (word & 0x7fff) - (word & 0x8000)


def rs(word):
    return (word >> 21) & 31


def rt(word):
    return (word >> 16) & 31


def rd(word):
    return (word >> 11) & 31


def move(word):
    return word >> 26 == 0 and rt(word) == 0 and word & 0x7ff == 0x2d


def indexed_dispatch(site, start, source, values, read, *, actor=0, float_store=False, grab=False):
    """Check register flow from the identified load to JR, including both delays."""
    def require(condition):
        if not condition:
            raise ValueError(f"unsupported indexed dispatch at {site:08x}")

    adjust, limit, branch, delay = struct.unpack("<4I", read(site, 16))
    branch_pc = site + 8
    high_pc = site + 12
    if grab:
        # 234DA0 interleaves stores with the selector math. The SW of
        # the timer must read a register untouched by LW and ADDIU.
        clear, _, timer, x, limit, y, branch, delay = struct.unpack("<8I", read(site-4, 32))
        require(actor not in (source, rt(adjust), rt(limit)))
        require(rt(timer) and rt(timer) not in (actor, source, rt(adjust)))
        for op, offset in ((clear, 0x5f8), (timer, 0x5f0), (x, 0x580), (y, 0x584), (delay, 0x588)):
            require(op >> 26 == 43 and rs(op) == actor and signed16(op) == offset)
            require(offset == 0x5f0 or not rt(op))
        branch_pc, high_pc = site + 20, site + 28
    index, flag = rt(adjust), rt(limit)
    require(adjust >> 26 == 9 and source and rs(adjust) == source and index and flag and flag != index)
    require(limit >> 26 == 11 and rs(limit) == index)
    require(branch >> 26 == 4 and rs(branch) == flag and rt(branch) == 0)
    first, count = -signed16(adjust), signed16(limit)
    default = branch_pc + 4 + 4 * signed16(branch)
    require(0 < default <= 0xffffffff and 1 <= count <= 2048)
    if actor:
        require(first >= 0)
        # 23B9BC and 23C674 clear +1864 with SB in the BEQ delay.
        if not grab and (float_store or delay >> 26 in (40, 43)):
            require(actor not in (index, flag) and rs(delay) == actor and not rt(delay))
            allowed = ((57, 0x600),) if float_store else ((43, 0x5f4), (40, 0x1864))
            require((delay >> 26, signed16(delay)) in allowed)
            high_pc += 4
    elif move(delay) and not rs(delay) and rd(delay) != index:
        # The Give stun dispatch clears a separate register in the BEQ delay.
        high_pc += 4
    high, shift, low, add, load, jump, tail = struct.unpack("<7I", read(high_pc, 28))
    base, scaled, slot, dest = rt(high), rd(shift), rd(add), rt(load)
    require(high >> 26 == 15 and not rs(high) and base and base != index)
    require(shift >> 21 == 0 and rt(shift) == index and scaled and scaled != base
            and shift & 0x7ff == 2 << 6)
    require(low >> 26 == 9 and rs(low) == rt(low) == base)
    require(add >> 26 == 0 and rs(add) == scaled and rt(add) == base and slot
            and add & 0x7ff == 0x21)
    require(load >> 26 == 35 and rs(load) == slot and dest and not signed16(load))
    require(jump == ((dest << 21) | 8))
    if tail:
        # 254FE8 loads the resource in the JR delay. Its base must survive.
        require(actor and actor not in (index, flag, base, scaled, slot, dest)
                and tail >> 26 == 35 and rs(tail) == actor and rt(tail) == 5 and signed16(tail) == 0x304)
    address = ((high & 0xffff) << 16) + signed16(low)
    require(0 < address <= 0x100000000 - 4*count)
    if actor:
        # Reject aliases into the index calculation, JR delay or table data.
        require(address + 4*count <= start or high_pc + 28 <= address)
    result = table(address, count, read)
    entries = result.pop("entries")
    fallback = target_prefix(default, read)
    if actor:
        for row in [fallback, *entries]:
            target = int(row["target"], 16)
            require(not site <= target < high_pc + 28 and not address <= target < address + 4*count)
    selected = []
    for value in values:
        i = value - first
        inside = 0 <= i < count
        entry = entries[i] if inside else fallback
        selected.append({"selector" if actor else "give": value, "index": i,
                         "slot": f"{address+4*i:08x}" if inside else None,
                         "out_of_range": not inside, "target": entry["target"],
                         "prefix32_sha256": entry["prefix32_sha256"]})
    if actor:
        groups = {}
        for entry in entries:
            groups.setdefault(entry["target"], []).append(first + entry["index"])
        result.update(last=first + count - 1, groups=groups)
    span = read(start, high_pc + 28 - start)
    return dict(result, index_va=f"{site:08x}",
                dispatch_start=f"{start:08x}", dispatch_bytes=len(span),
                dispatch_sha256=hashlib.sha256(span).hexdigest(), first=first,
                default_target=fallback["target"], default_prefix32_sha256=fallback["prefix32_sha256"],
                entries=selected)


def give_dispatch(name, function, site, values, read):
    """Recognize only the local LH/ADDIU/SLTIU/BEQ and indexed LW/JR form."""
    if not (0 < function <= site - 4 and site <= 0xffffffff and ((function | site) & 3) == 0):
        raise ValueError(f"{name}: invalid Give site")
    read(function, 4)
    adjust, = struct.unpack("<I", read(site, 4))
    load_pc = site - 4
    previous, = struct.unpack("<I", read(load_pc, 4))
    if move(previous) and rd(previous) != rs(adjust):
        load_pc -= 4
        previous, = struct.unpack("<I", read(load_pc, 4))
    if not (load_pc >= function and previous >> 26 == 33 and signed16(previous) == 0x46):
        raise ValueError(f"{name}: unsupported Give load")
    result = indexed_dispatch(site, load_pc, rt(previous), values, read)
    return dict(result, name=name, function_hint=f"{function:08x}")


def actor_dispatch(site, values, read):
    """Start at an explicit LW. Never search forward for a plausible index."""
    def require(condition):
        if not condition:
            raise ValueError(f"unsupported actor+564 dispatch at {site:08x}")

    def word(pc):
        return struct.unpack("<I", read(pc, 4))[0]

    require(0 < site <= 0xffffffff and not site & 3)
    require(values and all(0 <= value <= 0xffffffff for value in values))
    load_pc = site
    load = word(site)
    guards = []
    if signed16(load) == 0x6ec:
        # 2740D8: three BNEs and one BEQL. Only the taken BEQL executes
        # the selector load in its delay slot, skipping the early return.
        guards = [0x6ec, 0x6f0, 0x700, 0x704]
        early_pc = site + 48
        for i, offset in enumerate(guards):
            pc = site + 12*i
            field, branch, delay = struct.unpack("<3I", read(pc, 12))
            require(field >> 26 == 35 and rs(field) == 4 and rt(field) == 2 and signed16(field) == offset)
            require(rs(branch) == 2 and rt(branch) == 0)
            target = pc + 8 + 4*signed16(branch)
            if i < 3:
                require(branch >> 26 == 5 and target == early_pc and delay == 0)
            else:
                require(branch >> 26 == 20 and target == early_pc + 8)
        ret, zero = struct.unpack("<2I", read(early_pc, 8))
        require(ret == (31 << 21 | 8) and move(zero) and rs(zero) == 0 and rd(zero) == 2)
        load_pc = early_pc - 4
        load = word(load_pc)
        require(rs(load) == 4 and rt(load) == 2)
        index_pc = early_pc + 8
    else:
        index_pc = site + 4
    actor, source = rs(load), rt(load)
    require(load >> 26 == 35 and signed16(load) == 0x564 and actor and source and actor != source)
    float_store = False
    mask = word(index_pc)
    grab = mask >> 26 == 43 and signed16(mask) == 0x5f8 and index_pc == site + 4
    if grab:
        index_pc += 4  # The complete store pattern is checked in indexed_dispatch.
    elif mask >> 26 == 12:  # ANDI unrelated to the selector
        require(rs(mask) == 2 and rt(mask) == 20 and mask & 0xffff == 0xffff
                and 20 not in (source, actor))
        index_pc += 4
        high = word(index_pc)
        if high >> 26 == 15:
            # LUI at,3F80 / MTC1 at,f0 paired with SWC1 in the BEQ delay.
            require(rs(high) == 0 and rt(high) == 1 and high & 0xffff == 0x3f80
                    and 1 not in (source, actor) and word(index_pc+4) == (17 << 26 | 4 << 21 | 1 << 16))
            float_store = True
            index_pc += 8
    result = indexed_dispatch(index_pc, site, source, values, read, actor=actor, float_store=float_store, grab=grab)
    return dict(result, selector_load=f"{load_pc:08x}", base_register=actor, required_zero_offsets=guards,
                early_return=f"{early_pc:08x}" if guards else None)


def actor_range(spec, values, read):
    """Only report complete dispatches. Never count a fallback as a shared case."""
    if not re.fullmatch(r"(?:0[xX])?[0-9a-fA-F]{1,8}:(?:0[xX])?[0-9a-fA-F]{1,8}", spec):
        raise ValueError("expected START:END in hex")
    first, end = (int(x, 16) for x in spec.split(":"))
    if not first or (first | end) & 3 or end <= first or len(values) < 2:
        raise ValueError("require a nonempty aligned actor range and two or more selectors")
    rows = []
    skipped = []
    groups = {"same": [], "different": [], "out_of_range": []}
    for i, (insn,) in enumerate(struct.iter_unpack("<I", read(first, end-first))):
        if insn >> 26 != 35 or signed16(insn) not in (0x564, 0x6ec):
            continue
        site = first + 4*i
        try:
            row = actor_dispatch(site, values, read)
        except ValueError:
            skipped.append(f"{site:08x}")
            continue
        if site + row["dispatch_bytes"] > end:
            skipped.append(f"{site:08x}")
            continue
        entries = row["entries"]
        if any(e["out_of_range"] for e in entries):
            key = "out_of_range"
        else:
            key = "same" if len({e["target"] for e in entries}) == 1 else "different"
        groups[key].append(row["dispatch_start"])
        rows.append(row)
    return rows, dict(first=f"{first:08x}", end_exclusive=f"{end:08x}", selectors=list(values),
                      skipped_loads=skipped, **groups)


def require_boot(digest):
    baseline = Path(__file__).resolve().parents[1] / "analysis/disc-baseline.json"
    pinned = json.loads(baseline.read_text(encoding="utf-8-sig"))
    boot = pinned.get("boot") if isinstance(pinned, dict) else None
    if not isinstance(boot, dict) or boot.get("sha256") != digest:
        raise ValueError("dispatch mode requires the project boot ELF hash")


def hex_list(groups):
    values = {}
    for token in (v.strip() for group in groups for v in group.split(",")):
        if not re.fullmatch(r"(?:0[xX])?[0-9a-fA-F]{1,8}", token) or int(token, 16) in values:
            raise ValueError("expected unique comma-separated hex words")
        values[int(token, 16)] = None
    return values


def give_rows(args, elf, digest):
    values = {}
    for token in (v.strip() for group in args.give for v in group.split(",")):
        if not re.fullmatch(r"(?:[0-9]+|0[xX][0-9a-fA-F]+)", token):
            raise ValueError("expected comma-separated decimal or 0x Give values")
        value = int(token, 16 if token.lower().startswith("0x") else 10)
        if not 0 <= value <= 0x7fff or value in values:
            raise ValueError("expected unique nonnegative signed-halfword Give values")
        values[value] = None
    sites = []
    for spec in args.dispatch:
        name, function, site = spec.split(":")
        if not re.fullmatch(r"[A-Za-z0-9_.-]+", name) or any(name == s[0] for s in sites):
            raise ValueError("invalid or duplicate dispatch name")
        sites.append((name, int(function, 16), int(site, 16)))
    if not sites:
        require_boot(digest)
    return [give_dispatch(*site, values, elf.read) for site in sites or GIVE_SITES]


def compact(rows):
    for row in rows:
        if "groups" in row:
            grouped = {}
            for entry in row["entries"]:
                selected = f"{entry['selector']:#x}[{entry['index']}]@{entry['slot'] or 'default'}"
                grouped.setdefault(entry["target"], []).append(selected)
            cases = " ".join(f"{','.join(group)}->{target}" for target, group in grouped.items())
            guard = ""
            if row["required_zero_offsets"]:
                fields = ",".join(f"+{offset:x}" for offset in row["required_zero_offsets"])
                guard = f" if_zero({fields}) else@{row['early_return']}"
            print(f"site@{row['dispatch_start']}{guard} lw@{row['selector_load']} "
                  f"table@{row['address']} [{row['first']:#x}..{row['last']:#x}] "
                  f"default={row['default_target']}  {cases}")
            continue
        cases = " ".join(f"{e['give']}[{e['index']}]@{e['slot'] or 'default'}->{e['target']}"
                         for e in row["entries"])
        print(f"{row['name']} fn~{row['function_hint']} index@{row['index_va']} "
              f"table@{row['address']} first={row['first']} count={row['count']} "
              f"default={row['default_target']}  {cases}")


def self_test():
    sample = struct.pack("<8I", 0x0c000800, 0x1000fffe, 0, 0, 0, 0, 0, 0)
    def read(address, n):
        data = struct.pack("<I", 0x1000) if address == 0x800 else sample if address == 0x1000 else b""
        if len(data) != n:
            raise ValueError("unmapped read")
        return data
    result = table(0x800, 1, read)["entries"][0]
    assert result["index"] == 0 and result["target"] == "00001000"
    assert result["prefix_direct_edges"][0]["target"] == "00002000"
    assert result["prefix_direct_edges"][1]["target"] == "00001000"
    for address, count in [(0x801, 1), (0x800, 0), (0x800, 2049)]:
        try:
            table(address, count, read)
        except ValueError:
            continue
        raise AssertionError("invalid table accepted")
    print("PASS switch index/target provenance, JAL target, signed branch displacement, bounds/alignment")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--elf", type=Path)
    p.add_argument("--table", action="append", default=[])
    p.add_argument("--give", action="append", default=[], metavar="N[,N...]",
                   help="Query decimal or 0x Give values (0..32767), repeatable")
    p.add_argument("--dispatch", action="append", default=[], metavar="NAME:FUNCTION_VA:INDEX_VA",
                   help="Override the eight project sites in Give mode, addresses in hex")
    p.add_argument("--site", action="append", default=[], metavar="VA[,VA...]",
                   help="Hex actor+564 LW site or checked guard entry, repeatable")
    p.add_argument("--actor-range", metavar="START:END",
                   help="Compare recognized actor dispatches in an aligned hex range, excluding END")
    p.add_argument("--selector", action="append", default=[], metavar="HEX[,HEX...]",
                   help="32-bit hex selector(s) for --site or --actor-range, repeatable")
    p.add_argument("--output", type=Path)
    p.add_argument("--self-test", action="store_true")
    args = p.parse_args()
    if args.self_test:
        self_test()
        return 0
    if not args.elf or not args.output or sum(map(bool, (args.table, args.give, args.site, args.actor_range))) != 1:
        p.error("require --elf, --output and exactly one of --table, --give, --site or --actor-range")
    actor = bool(args.site or args.actor_range)
    if actor != bool(args.selector):
        p.error("--site or --actor-range requires --selector")
    if args.dispatch and not args.give:
        p.error("--dispatch requires --give")
    dependency = Path(__file__).with_name("function-context.py")
    shared = runpy.run_path(str(dependency), run_name="switch_table_shared_reader")
    raw = args.elf.read_bytes()
    elf = shared["Elf"](raw)
    digest = hashlib.sha256(raw).hexdigest()
    rows = give_rows(args, elf, digest) if args.give else []
    if actor:
        require_boot(digest)
        values = hex_list(args.selector)
        if args.actor_range:
            rows, comparison = actor_range(args.actor_range, values, elf.read)
        else:
            rows = [actor_dispatch(site, values, elf.read) for site in hex_list(args.site)]
    for spec in args.table:
        name, address, count = spec.split(":")
        if not name:
            raise ValueError("empty table name")
        rows.append(dict(name=name, **table(int(address, 16), int(count), elf.read)))
    result = {"scope": "actual table indices and target prefixes only; caller dispatch/case labels require independent instruction review",
              "elf_sha256": digest, "reader_sha256": hashlib.sha256(dependency.read_bytes()).hexdigest(), "tables": rows}
    if actor or args.give:
        result["audit_sha256"] = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
    if actor:
        result["scope"] = ("Local LW +564 selector dispatch only. Groups list in-range selectors "
                           "by target. Execution, actor identity and target behavior are unverified.")
        result["sites"] = "actor_word"
        if args.actor_range:
            result["comparison"] = comparison
    if args.give:
        result["scope"] = ("Local signed-halfword dispatch and table observations only. Function labels "
                           "are hints. Reachability, control flow outside this site and behavior remain unverified.")
        result["sites"] = "explicit" if args.dispatch else "project_boot_elf"
    with args.output.open("x", encoding="utf-8") as file:
        json.dump(result, file, indent=2)
        file.write("\n")
    if args.actor_range:
        print(json.dumps({key: len(comparison[key]) for key in ("same", "different", "out_of_range", "skipped_loads")}))
        compact([r for r in rows if r["dispatch_start"] in comparison["different"]])
    elif args.give or args.site:
        compact(rows)
    else:
        print(json.dumps({"status": "verified", "tables": len(rows), "output": str(args.output)}))
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (ValueError, OSError, struct.error) as error:
        print(f"audit-switch-table: {error}", file=sys.stderr)
        raise SystemExit(2)
