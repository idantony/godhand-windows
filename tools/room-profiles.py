"""Match main-room imports against original SNR2 exports. No guest execution.

Run with reference/SLUS_215.03 and analysis/asset-index.json. The default
checks the committed table. Use --write only after reviewing a new disc.
An eligible profile is a loader identity, never an implementation of Init.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import runpy
import struct

ROOT = Path(__file__).resolve().parents[1]
context = runpy.run_path(str(ROOT / "tools/function-context.py"))
TARGET = ROOT / "src/core/game_room_profiles.inc"


def require(condition, message):
    if not condition:
        raise ValueError(message)


# Constructor lists and mutable vector blocks verified on the supported disc.
# R301 has two distinct initializers, with a gap between their destinations.
VECTOR_ROOMS = {
    0x301: (0x4c2c, [(0x2040, 0x4f80, 1), (0x4128, 0x4fa0, 1)],
            "b4e2aae61a4631acc8813cfec93fb8f77cadf4e3635358183f7c72f6930e1b60"),
    0x607: (0x2514, [(0x1af0, 0x26c0, 3)],
            "03daf01b4c90c94a5ad11712ada5b36a5895c136e0b741b5ba41e8aaa8e38fa7"),
    0x700: (0x30b4, [(0x2e48, 0x3280, 37)],
            "7bfa0a7bd38ef029aaa7aa91f1e81045c2b63ceda63a9b2bbf1886b183fb2e45"),
    0x701: (0x1984, [(0x1750, 0x1a80, 21)],
            "4a6fc554606cd9ebac9ee57c6a84e6d522476f924cac99c2092eb1306b2eb96c"),
    0x702: (0x1204, [(0x1050, 0x1300, 2)],
            "a734c457ce831adb5c4a2c1d471fe6cac6e874373838e664637e7537adcc10bf"),
}


def vector_stores(data, wrapper):
    """Extract literal stores from a reviewed, straight-line vector initializer."""
    def word(pc):
        return struct.unpack_from("<I", data, pc)[0]

    def check(ok):
        if not ok:
            raise ValueError(f"unknown initializer at {wrapper:x}")

    call = word(wrapper + 12)
    check(call >> 26 == 3 and word(wrapper + 4) == 0x24040001 and
          word(wrapper + 16) == 0x3405ffff)
    start = (call & 0x3ffffff) * 4
    check(start < wrapper and word(start) == 0x3402ffff and word(start + 8) == 0)
    end = start + 8 + 4 * (word(start + 4) & 0xffff)
    check(word(start + 4) >> 16 == 0x14a2 and word(start + 12) >> 16 == 0x1080 and
          start + 16 + 4 * (word(start + 12) & 0xffff) == end and
          end + 8 <= wrapper and word(end) == 0x03e00008 and word(end + 4) == 0)
    literal, single, stores = {0: 0}, {}, {}
    for pc in range(start + 16, end, 4):
        w = word(pc)
        op, base, reg = w >> 26, w >> 21 & 31, w >> 16 & 31
        low = w & 0xffff
        offset = low - 65536 if low >= 32768 else low
        if op == 15 and not base and reg:
            literal[reg] = low << 16
        elif op == 13 and reg:
            literal[reg] = literal[base] | low
        elif op == 9 and reg:
            literal[reg] = literal[base] + offset
        elif op == 17 and base == 4 and not low & 0x7ff:
            single[low >> 11] = literal[reg]
        elif op == 57 or (op == 43 and not reg):
            at = literal[base] + offset
            check(wrapper < at <= len(data) - 4 and at % 4 == 0 and at not in stores and word(at) == 0)
            stores[at] = single[reg] if op == 57 else 0
        else:
            check(False)
    return stores


def vector_cases(room, data):
    """Emit the recovered assignments only. The game never decodes instructions."""
    _, blocks, digest = VECTOR_ROOMS[room]
    require(hashlib.sha256(data).hexdigest() == digest, f"R{room:03X}: changed module")
    result = [f"case 0x{room:03x}: {{"]
    for wrapper, base, count in blocks:
        words = vector_stores(data, wrapper)
        require(sorted(words) == list(range(base, base + 16 * count, 4)),
                f"R{room:03X}: changed vector layout")
        field = f"r{room:03x}_{base:x}"
        result.append(f" static const uint32_t {field}[{count}][4]={{")
        for at in range(base, base + 16 * count, 16):
            require(words[at + 12] == 0x3f800000, "non-position vector")
            row = ",".join(f"0x{words[w]:08x}" for w in range(at, at + 16, 4))
            result.append("  {" + row + "},")
        result += [" };", f" memcpy(s->vectors.{field},{field},sizeof({field}));"]
    result += [f" s->vector_constructors={len(blocks)};", " break;", "}"]
    return result


def read_profile(main, elf, room, data):
    label = f"r{room:03x}"

    def read(off, size):
        require(0 <= off <= len(data) - size, f"{label}: outside module")
        return data[off:off + size]

    rel = context["Snr2"](read, 0, label, True)
    require(rel.header[11] == len(data), f"{label}: length")
    exports = {}
    for item in rel.symbols:
        if item["address"] and item["name"]:
            exports.setdefault(item["name"], []).append(item["address"])

    def export(name):
        values = exports.get(name, [])
        require(len(values) == 1 and values[0] % 4 == 0, f"{label}: expected one {name}")
        read(values[0], 4)
        return values[0]

    prefix = "R" + label[1:]
    init = prefix + "Init__Fv"
    sites = [site for site, refs in main.relocs.items()
             for ref in refs if ref["symbol"] and ref["symbol"]["name"] == init]
    if room == 0x502 and not sites:
        return None, "unused REL without main-room binding"
    require(len(sites) == 1, f"{label}: missing or ambiguous import")
    record = sites[0] - 8
    number, _, pre, start, move, enabled = struct.unpack("<HH4I", elf.read(record, 20))
    require(number == room and not (pre | start | move) and enabled == 1,
            f"{label}: unexpected room record")

    def callback(offset, suffix, optional=False):
        name = prefix + suffix + "__Fv"
        refs = main.relocs.get(record + offset, [])
        if optional and not refs and name not in exports:
            return 0
        require(len(refs) == 1, f"{label}: inconsistent {name} binding")
        ref = refs[0]
        symbol = ref["symbol"]
        require(ref["kind"] == 2 and ref["addend"] == 0 and symbol and
                symbol["name"] == name and symbol["address"] == 0,
                f"{label}: unexpected relocation at {record + offset:x}")
        return export(name)

    pre = callback(4, "PreInit", True)
    start, move = callback(8, "Init"), callback(12, "Move")
    end = next((export(prefix + k + "__Fv") for k in ("End", "Fin")
                if prefix + k + "__Fv" in exports), 0)
    pending = []
    for name in ("__CTOR_LIST__", "__DTOR_LIST__"):
        off = export(name)
        count, = struct.unpack("<I", read(off, 4))
        if room == 0:
            # 1930 and 1950 call 18F0 with opposite flags. The native
            # constructor and AllRelease clear the same SkillListManager.
            ctor = name == "__CTOR_LIST__"
            require(off == (0x3784 if ctor else 0x3790)
                    and read(off, 12) == struct.pack("<3I", 1, 0x1930 if ctor else 0x1950, 0)
                    and read(0x3880, 0x94) == bytes(0x94)
                    and hashlib.sha256(data).hexdigest() ==
                    "6d85b6866884830ffa46e1be84fbca26e1fea8de6fdcf2760f4cfb69051713cf",
                    f"R000 {name} changed")
        elif room == 0x022 and name == "__CTOR_LIST__":
            # 1FF0 -> 1FC0(1, FFFF) clears three words at Move_Line.
            require(off == 0x3B04 and read(off, 12) == struct.pack("<3I", 1, 0x1FF0, 0)
                    and read(0x3D00, 12) == bytes(12)
                    and hashlib.sha256(data).hexdigest() ==
                    "11f5e944907c76e3b25252651cfaefa9b737909ccfbfefb39744ac3e293d2e07",
                    "R022 constructor changed")
        elif room == 0x501 and name == "__CTOR_LIST__":
            # 2D60 calls 2C50(1, 0xffff). Only the reviewed module has
            # the five-vector constructor implemented by game_room_module.c.
            require(off == 0x7524 and read(off, 12) == struct.pack("<3I", 1, 0x2D60, 0)
                    and read(0x7900, 80) == bytes(80)
                    and hashlib.sha256(data).hexdigest() ==
                    "17ee1e2d2268a830137de38db5056a5eddc1cb1a1a3bc3e0e44321a9b4c216dd",
                    "R501 constructor changed")
        elif room in VECTOR_ROOMS and name == "__CTOR_LIST__":
            expected, blocks, _ = VECTOR_ROOMS[room]
            entries = [len(blocks), *(block[0] for block in blocks), 0]
            require(expected == off and read(off, len(entries) * 4) ==
                    struct.pack(f"<{len(entries)}I", *entries), f"{label}: constructor list")
        elif count:
            pending.append(f"{name}={count}")
        else:
            require(read(off + 4, 4) == bytes(4), f"{label}: list terminator")
    if pending:
        return None, ", ".join(pending)
    return (pre, start, move, end), None


def generate(boot, index, iso):
    elf = context["Elf"](boot)
    main = context["Snr2"](elf.read, 0x40A400, "main", False)
    rows = ["/* Generated by tools/room-profiles.py. Verified identities only. */"]
    vectors = ["/* Generated by tools/room-profiles.py. Native static initializers. */"]
    seen = set()
    interlude = None
    for entry in sorted(index["entries"], key=lambda e: e["path"]):
        name = entry["path"]
        match = re.fullmatch(r"dll/debugoptimize/r(00[01245678]|02[23]|[3-8][0-9a-f]{2})\.rel", name)
        if not match:
            continue
        room = int(match[1], 16)
        require(room not in seen, f"{name}: duplicate record")
        seen.add(room)
        size = entry["size"]
        require(60 <= size <= 8 * 1024 * 1024 and entry["iso_offset"] >= 0, name)
        iso.seek(entry["iso_offset"])
        data = iso.read(size)
        sha = hashlib.sha256(data).digest()
        require(len(data) == size and sha.hex() == entry["sha256"], f"{name}: disc mismatch")
        profile, reason = read_profile(main, elf, room, data)
        if reason:
            print(f"R{room:03X} held for review ({reason})")
            continue
        if room == 2:
            interlude = data
            continue
        if room in (4, 8):
            # Identical code, data and relocation records, up to the name table.
            require(interlude and data[:0x850] == interlude[:0x850] and
                    data[0x964:0xafc] == interlude[0x964:0xafc], f"{name}: interlude changed")
        if room in VECTOR_ROOMS:
            vectors.extend(vector_cases(room, data))
        pre, init, move, end = profile
        digest = ",".join(f"0x{byte:02x}" for byte in sha)
        rows.append(f'GH_ROOM_PROFILE(0x{room:03x},"{name}",{size},0x{pre:x},'
                    f'0x{init:x},0x{move:x},0x{end:x},\n {digest})')
    require({0, 1, 2, 4, 5, 6, 7, 8, 0x300} <= seen, "incomplete disc inventory")
    print(f"{len(rows)-1} profiles verified, {len(seen)-len(rows)} held for review")
    require(VECTOR_ROOMS.keys() <= seen, "missing constructor modules")
    return "\n".join(rows) + "\n", "\n".join(vectors) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("boot", type=Path)
    parser.add_argument("index", type=Path)
    parser.add_argument("--iso", type=Path)
    parser.add_argument("--write", action="store_true")
    args = parser.parse_args()
    index = json.loads(args.index.read_bytes())
    with (args.iso or Path(index["source_iso"]["path"])).open("rb") as iso:
        profiles, vectors = generate(args.boot.read_bytes(), index, iso)
    for target, result in [(TARGET, profiles), (TARGET.with_name("game_room_vectors.inc"), vectors)]:
        if args.write:
            target.write_bytes(result.encode("ascii"))
        elif target.read_text(encoding="ascii") != result:
            raise SystemExit(f"{target.name} differs from the verified disc")


if __name__ == "__main__":
    main()
