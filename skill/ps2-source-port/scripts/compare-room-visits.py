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


def normalize_exit_waits(sequence, final_count):
    """Keep the route and live timing, normalizing only terminal state 5 waits."""
    if final_count < 1 or not sequence:
        raise ValueError("give a positive final live window")
    aligned = []
    changes = []
    offset = 0
    for index, visit in enumerate(sequence, 1):
        if "frontier" in visit or "phase" in visit:
            raise ValueError(f"visit {index} did not complete")
        states = [list(pair) for pair in visit["states"]]
        item = dict(visit, states=states, first=visit["first"] - offset)
        if index == len(sequence):
            if states[-1][0] != 4 or states[-1][1] < final_count:
                raise ValueError("missing final live updates")
            extra = states[-1][1] - final_count
            states[-1][1] = final_count
            item["updates"] -= extra
        elif len(states) >= 2 and states[-2][0] == 4 and states[-1][0] == 5:
            extra = states[-1][1] - 1
            states[-1][1] = 1
        else:
            extra = 0
        if extra:
            changes.append([index, extra])
            offset += extra
        item["last"] = visit["last"] - offset
        aligned.append(item)
    return aligned, changes


def compare_skip(before, after, ordinal, updates):
    """Allow only an exact reduction in one visit's live update count."""
    if not 1 <= ordinal < len(before) or updates <= 0:
        raise ValueError("choose a completed visit and a positive number of updates")
    base = before[ordinal - 1]
    live = [i for i, (state, _) in enumerate(base["states"]) if state == 4]
    if len(live) != 1 or base["updates"] <= updates:
        raise ValueError("the selected room must retain a live update and one continuous run")
    expected = [dict(v) for v in before]
    visit = expected[ordinal - 1]
    visit["states"] = [list(pair) for pair in base["states"]]
    visit["states"][live[0]][1] -= updates
    visit["updates"] -= updates
    visit["last"] -= updates
    for v in expected[ordinal:]:
        v["first"] -= updates
        v["last"] -= updates
    return compare(expected, after)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidates", type=Path, nargs="+")
    parser.add_argument("--tag", default="QA_NATIVE_STATE")
    timing = parser.add_mutually_exclusive_group()
    timing.add_argument("--expect-skip", nargs=2, type=int, metavar=("VISIT", "UPDATES"),
                        help="Shorten just one visit (numbered from 1) by this many live updates")
    timing.add_argument("--transitions-only", action="store_true",
                        help="Ignore timing but compare rooms, state order and terminal stops")
    parser.add_argument("--allow-exit-jitter", type=int, metavar="FINAL_COUNT",
                        help="Compare live timing through a fixed final window, allowing only "
                             "different exit waits (state 4 then 5) and a longer final tail")
    parser.add_argument("--require-same", action="store_true",
                        help="Return a failure when any visit changes")

    args = parser.parse_args()
    if args.allow_exit_jitter is not None and args.transitions_only:
        parser.error("choose live timing or transitions only")
    changed = False
    try:
        with args.baseline.open("rb") as f:
            reference = visits(f, args.tag)
        removed = None
        if args.allow_exit_jitter is not None:
            reference, removed = normalize_exit_waits(reference, args.allow_exit_jitter)
        for path in args.candidates:
            with path.open("rb") as f:
                current = visits(f, args.tag)
            actual_last = current[-1]
            notes = {}
            if args.allow_exit_jitter is not None:
                current, trim = normalize_exit_waits(current, args.allow_exit_jitter)
                notes.update(final_count=args.allow_exit_jitter,
                             omitted_ticks_by_visit=dict(reference=removed, candidate=trim))
            delta = (compare_skip(reference, current, *args.expect_skip) if args.expect_skip
                     else compare(reference, current, args.transitions_only))
            changed |= delta is not None
            print(json.dumps(dict(log=str(path), visits=len(current), first_change=delta,
                                  last=actual_last, **notes)))
    except (OSError, KeyError, TypeError, ValueError) as exc:
        parser.error(str(exc))
    return int(args.require_same and changed)


if __name__ == "__main__":
    raise SystemExit(main())
