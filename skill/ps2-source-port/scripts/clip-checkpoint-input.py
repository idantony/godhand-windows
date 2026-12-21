"""Check two controller timelines and write a bounded local test input."""
import argparse
import json
from pathlib import Path


def verified_prefix(path, count, width):
    with path.open("rb") as f:
        for tick in range(count):
            line = f.readline()
            fields = line.split()
            if len(fields) != width:
                raise ValueError(f"{path.name} needs {width} fields at tick {tick}")
            try:
                index, *_ = map(int, fields)
            except ValueError as exc:
                raise ValueError(f"{path.name} invalid integer at tick {tick}") from exc
            if index != tick:
                raise ValueError(f"{path.name} expected tick {tick}, got {index}")
            yield line


def prepare(local, source, output, *, cap, admission, ready, width=9):
    """Anchor pairs are (local, source). The local cap is exclusive."""
    start, source_start = admission
    active, source_active = ready
    if not (0 <= start <= active < cap and 0 <= source_start <= source_active and width >= 2):
        raise ValueError("Expected ordered nonnegative anchors and a cap after readiness")
    # Construction and gameplay can have different clock offsets.
    required = max(source_start + active - start, source_active + cap - active)
    for _ in verified_prefix(source, required, width):
        pass
    data = b"".join(verified_prefix(local, cap, width))
    with output.open("xb") as f:
        f.write(data)
    return {"local_rows": cap, "required_source_rows": required,
            "last_gameplay_source_tick": source_active + cap - active - 1}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("local", "source", "output"):
        parser.add_argument(name, type=Path)
    parser.add_argument("--cap", type=int, required=True)
    for name in ("--admission", "--ready"):
        parser.add_argument(name, type=int, nargs=2, metavar=("LOCAL", "SOURCE"), required=True)
    parser.add_argument("--width", type=int, default=9)
    args = parser.parse_args()
    try:
        print(json.dumps(prepare(**vars(args))))
    except (OSError, ValueError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
