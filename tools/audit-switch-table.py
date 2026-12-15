"""Read-only ELF32 switch target evidence, never decompiler-label validation.

Use --table NAME:HEX_VA:COUNT repeatedly. Each index is read from actual ELF
words and its target prefix hashed; direct J/JAL and conditional branch targets
are reported to make case-label transcription reviewable. This does not infer
the index expression, delay-slot effects, prototype, or whole function body.

Alternatively --give 7,18,25,34 selects compact rows from eight known
Give dispatches on the project's pinned boot ELF. Override the sites with
repeatable --dispatch NAME:FUNCTION_VA:INDEX_VA (hex ADDIU address).
Function labels are navigation hints. The local instruction checks do not
establish which branches a caller actually reaches.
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
    ("Heat", 0x20a178, 0x20a3fc), ("cooldown", 0x20a178, 0x20a710),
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


def give_dispatch(name, function, site, values, read):
    """Recognize only the local LH/ADDIU/SLTIU/BEQ and indexed LW/JR form."""
    def require(condition):
        if not condition:
            raise ValueError(f"{name} at {site:08x}: unsupported Give dispatch")

    def rs(word):
        return (word >> 21) & 31

    def rt(word):
        return (word >> 16) & 31

    def rd(word):
        return (word >> 11) & 31

    def move(word):
        return word >> 26 == 0 and rt(word) == 0 and word & 0x7ff == 0x2d

    require(0 < function <= site - 4 and site <= 0xffffffff and ((function | site) & 3) == 0)
    read(function, 4)
    adjust, limit, branch, delay = struct.unpack("<4I", read(site, 16))
    src, index, flag = rs(adjust), rt(adjust), rt(limit)
    require(adjust >> 26 == 9 and src and index and flag and flag != index)
    load_pc = site - 4
    previous, = struct.unpack("<I", read(load_pc, 4))
    if move(previous) and rd(previous) != src:
        load_pc -= 4
        previous, = struct.unpack("<I", read(load_pc, 4))
    require(load_pc >= function and previous >> 26 == 33 and rt(previous) == src
            and signed16(previous) == 0x46)
    require(limit >> 26 == 11 and rs(limit) == index)
    require(branch >> 26 == 4 and rs(branch) == flag and rt(branch) == 0)
    first, count = -signed16(adjust), signed16(limit)
    default = (site + 12 + 4 * signed16(branch)) & 0xffffffff
    # The stun dispatch clears a separate register in the BEQ delay slot.
    high_pc = site + 12
    if move(delay) and not rs(delay) and rd(delay) != index:
        high_pc += 4
    high, shift, low, add, load, jump, nop = struct.unpack("<7I", read(high_pc, 28))
    base, scaled, slot, dest = rt(high), rd(shift), rd(add), rt(load)
    require(high >> 26 == 15 and not rs(high) and base and base != index)
    require(shift >> 21 == 0 and rt(shift) == index and scaled and scaled != base
            and shift & 0x7ff == 2 << 6)
    require(low >> 26 == 9 and rs(low) == rt(low) == base)
    require(add >> 26 == 0 and rs(add) == scaled and rt(add) == base and slot
            and add & 0x7ff == 0x21)
    require(load >> 26 == 35 and rs(load) == slot and dest and not signed16(load))
    require(jump == ((dest << 21) | 8) and not nop)
    address = ((high << 16) + signed16(low)) & 0xffffffff
    result = table(address, count, read)
    entries = result.pop("entries")
    fallback = target_prefix(default, read)
    selected = []
    for value in values:
        i = value - first
        inside = 0 <= i < count
        entry = entries[i] if inside else fallback
        selected.append(dict(give=value, index=i, slot=f"{address+4*i:08x}" if inside else None,
                             out_of_range=not inside, target=entry["target"],
                             prefix32_sha256=entry["prefix32_sha256"]))
    span = read(load_pc, high_pc + 28 - load_pc)
    return dict(result, name=name, function_hint=f"{function:08x}", index_va=f"{site:08x}",
                dispatch_start=f"{load_pc:08x}", dispatch_bytes=len(span),
                dispatch_sha256=hashlib.sha256(span).hexdigest(), first=first,
                default_target=fallback["target"], default_prefix32_sha256=fallback["prefix32_sha256"],
                entries=selected)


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
        baseline = Path(__file__).resolve().parents[1] / "analysis/disc-baseline.json"
        pinned = json.loads(baseline.read_text(encoding="utf-8-sig"))
        boot = pinned.get("boot") if isinstance(pinned, dict) else None
        if not isinstance(boot, dict) or boot.get("sha256") != digest:
            raise ValueError("Give preset requires the project boot ELF hash")
    return [give_dispatch(*site, values, elf.read) for site in sites or GIVE_SITES]


def compact(rows):
    for row in rows:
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
    p.add_argument("--output", type=Path)
    p.add_argument("--self-test", action="store_true")
    args = p.parse_args()
    if args.self_test:
        self_test()
        return 0
    if not args.elf or not args.output or bool(args.table) == bool(args.give):
        p.error("require --elf, --output and exactly one of --table or --give")
    if args.dispatch and not args.give:
        p.error("--dispatch requires --give")
    dependency = Path(__file__).with_name("function-context.py")
    shared = runpy.run_path(str(dependency), run_name="switch_table_shared_reader")
    raw = args.elf.read_bytes()
    elf = shared["Elf"](raw)
    digest = hashlib.sha256(raw).hexdigest()
    rows = give_rows(args, elf, digest) if args.give else []
    for spec in args.table:
        name, address, count = spec.split(":")
        if not name:
            raise ValueError("empty table name")
        rows.append(dict(name=name, **table(int(address, 16), int(count), elf.read)))
    result = {"scope": "actual table indices and target prefixes only; caller dispatch/case labels require independent instruction review",
              "elf_sha256": digest, "reader_sha256": hashlib.sha256(dependency.read_bytes()).hexdigest(), "tables": rows}
    if args.give:
        result["scope"] = ("Local signed-halfword dispatch and table observations only. Function labels "
                           "are hints. Reachability, control flow outside this site and behavior remain unverified.")
        result["sites"] = "explicit" if args.dispatch else "project_boot_elf"
        result["audit_sha256"] = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
    with args.output.open("x", encoding="utf-8") as file:
        json.dump(result, file, indent=2)
        file.write("\n")
    if args.give:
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
