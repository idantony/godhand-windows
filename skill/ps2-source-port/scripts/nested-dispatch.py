"""Filter one bounded dispatch by another; reuse the skill's ELF validation."""
import argparse
from pathlib import Path
import runpy


def _run(column, value, high):
    """Return the destination and inclusive end of the current run."""
    first, rows, default = column
    if value < first:
        return default, min(first - 1, high)
    index = value - first
    if index >= len(rows):
        return default, high
    pc = rows[index]
    end = min(len(rows) - 1, high - first)
    while index < end and rows[index + 1] == pc:
        index += 1
    return pc, first + index


def group(image, helper, domain, primary, secondary, selected):
    """Specs are (base, count, first, default); domain endpoints are inclusive.

    Selectors use mathematical signed comparisons, never Python negative
    indexing or unsigned wrap. PCs and table addresses remain unsigned.
    """
    low, high = domain
    if not -(1 << 31) <= low <= high < (1 << 32) or high - low >= (1 << 32):
        raise ValueError("invalid 32-bit selector domain")
    locate = helper["file_lookup"](image)
    columns = []
    for base, count, first, default in (primary, secondary):
        if not -(1 << 31) <= first < (1 << 32) or first + count > (1 << 32):
            raise ValueError("invalid table selector domain")
        if not 0 <= default < (1 << 32) or default % 4:
            raise ValueError("invalid default PC")
        locate(default, 4, executable=True)
        rows = helper["table_targets"](image, locate, base, count, 4)
        columns.append((first, rows, default))
    if not 0 <= selected < (1 << 32) or selected % 4:
        raise ValueError("invalid selected PC")
    locate(selected, 4, executable=True)

    # Walk runs of the first table. Intersect only selected runs
    # with the second table. A billion default values cost one step.
    groups = {}
    value = low
    while value <= high:
        handler, end = _run(columns[0], value, high)
        if handler == selected:
            while value <= end:
                pc, stop = _run(columns[1], value, end)
                ranges = groups.setdefault(pc, [])
                if ranges and ranges[-1][1] + 1 == value:
                    ranges[-1] = (ranges[-1][0], stop)
                else:
                    ranges.append((value, stop))
                value = stop + 1
        value = end + 1
    return dict(sorted(groups.items()))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    def number(value):
        return int(value, 0)

    parser.add_argument("elf", type=Path)
    helper = Path(__file__).with_name("group-dispatch-targets.py")
    parser.add_argument("--domain", type=number, nargs=2, required=True, metavar=("LOW", "HIGH"))
    for name in ("primary", "secondary"):
        parser.add_argument("--" + name, type=number, nargs=4, required=True,
                            metavar=("BASE", "COUNT", "FIRST", "DEFAULT"))
    parser.add_argument("--selected", type=number, required=True)
    args = parser.parse_args()
    try:
        if args.elf.stat().st_size > 256 * 1024**2:
            raise ValueError("ELF exceeds 256 MiB")
        groups = group(args.elf.read_bytes(), runpy.run_path(str(helper)),
                       args.domain, args.primary, args.secondary, args.selected)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    for pc, ranges in groups.items():
        labels = [hex(a) if a == b else f"{a:#x}..{b:#x}" for a, b in ranges]
        print(f"{pc:#010x}: {' '.join(labels)}")


if __name__ == "__main__":
    main()
