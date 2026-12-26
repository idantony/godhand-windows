"""Align a private input trace by room visit without borrowing the next room's inputs."""

import argparse
import json
from collections import Counter
from pathlib import Path
from runpy import run_path


visits = run_path(str(Path(__file__).with_name("compare-room-visits.py")))["visits"]


def spans(sequence, first_visit=1):
    """Number repeat visits relative to the selected replay start. Ends are exclusive."""
    if not 1 <= first_visit <= len(sequence):
        raise ValueError("start visit outside the recorded route")
    counts = Counter()
    result = []
    for visit in sequence[first_visit - 1:]:
        if "frontier" in visit:
            raise ValueError(f"stop at tick {visit['last']}")
        room = visit["room"]
        counts[room] += 1
        result.append((room, counts[room], visit["first"], visit["last"] + 1))
    return result


def align(reference, candidate):
    """Describe contiguous input copies and neutral intervals. Never stretch an input."""
    if len(reference) != len(candidate):
        raise ValueError("different number of visits")
    for old, new in zip(reference, candidate):
        if old[:2] != new[:2]:
            raise ValueError(f"changed route at tick {new[2]}")
    result = []
    for old, new in zip(reference, candidate):
        room, visit, src, end = old
        start, stop = new[2:]
        copied = min(end - src, stop - start)
        result.append(dict(room=room, visit=visit, source=src, start=start, count=copied,
                           neutral=stop - start - copied, omitted=end - src - copied))
    return result


def source_tick(row, tick):
    """None requests the caller's neutral controller sample, including released buttons."""
    offset = tick - row["start"]
    if not 0 <= offset < row["count"] + row["neutral"]:
        raise ValueError("tick outside visit")
    return row["source"] + offset if offset < row["count"] else None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("candidate", type=Path, nargs="?")
    parser.add_argument("--start-visit", type=int, default=1, help="one-based reference visit")
    parser.add_argument("--candidate-start", type=int, help="one-based candidate visit, defaults to reference")
    parser.add_argument("--tag", default="QA_NATIVE_STATE")
    args = parser.parse_args()
    if args.candidate_start is not None and args.candidate is None:
        parser.error("--candidate-start needs a candidate log")
    try:
        with args.reference.open("rb") as stream:
            ref = spans(visits(stream, args.tag), args.start_visit)
        if args.candidate is None:
            report = dict(columns=["room", "visit", "first", "end_exclusive"], spans=ref)
        else:
            first = args.start_visit if args.candidate_start is None else args.candidate_start
            with args.candidate.open("rb") as stream:
                new = spans(visits(stream, args.tag), first)
            report = dict(mapping=align(ref, new))
    except (OSError, ValueError, KeyError, TypeError) as exc:
        parser.error(str(exc))
    print(json.dumps(report, separators=(",", ":")))


if __name__ == "__main__":
    main()
