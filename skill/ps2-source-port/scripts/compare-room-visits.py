"""Find the first room timing change in two QA logs, including repeat visits."""

import argparse
import json
from itertools import zip_longest
from pathlib import Path
from runpy import run_path


records = run_path(str(Path(__file__).with_name("check-room-window.py")))["records"]


def visits(stream, tag="QA_NATIVE_STATE"):
    """Preserve room order and durations, including the failed tick if present."""
    result = []
    stopped = False
    for tick, room, pc, row in records(stream, tag):
        if stopped:
            raise ValueError("records after a stop")
        if not result or result[-1]["room"] != room:
            result.append(dict(room=room, first=tick, states=[], updates=0))
        visit = result[-1]
        states = visit["states"]
        if not states or states[-1][0] != row["state"]:
            states.append([row["state"], 0])
        states[-1][1] += 1
        visit["last"] = tick
        stopped = bool(pc or row["phase"])
        if stopped:
            visit.update(frontier=hex(pc), phase=row["phase"])
        elif row["state"] == 4:
            visit["updates"] += 1
    if not result:
        raise ValueError("no replay records found")
    return result


def transition_path(visit):
    if visit is None:
        return None
    return (visit["room"], [s for s, _ in visit["states"]], visit.get("frontier"), visit.get("phase"))


def compare(before, after, transitions_only=False):
    for ordinal, (old, new) in enumerate(zip_longest(before, after), 1):
        if transitions_only and transition_path(old) == transition_path(new):
            continue
        if old != new:
            return dict(visit=ordinal, before=old, after=new)
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidates", type=Path, nargs="+")
    parser.add_argument("--tag", default="QA_NATIVE_STATE")
    parser.add_argument("--transitions-only", action="store_true",
                        help="Ignore timing but compare rooms, state order and terminal stops")
    parser.add_argument("--require-same", action="store_true",
                        help="Return a failure when any visit changes")

    args = parser.parse_args()
    changed = False
    try:
        with args.baseline.open("rb") as f:
            reference = visits(f, args.tag)
        for path in args.candidates:
            with path.open("rb") as f:
                current = visits(f, args.tag)
            delta = compare(reference, current, args.transitions_only)
            changed |= delta is not None
            print(json.dumps(dict(log=str(path), visits=len(current), first_change=delta,
                                  last=current[-1])))
    except (OSError, KeyError, TypeError, ValueError) as exc:
        parser.error(str(exc))
    return int(args.require_same and changed)


if __name__ == "__main__":
    raise SystemExit(main())
