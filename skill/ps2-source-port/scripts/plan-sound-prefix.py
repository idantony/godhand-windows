"""Find a completed sound-wait boundary for replay up to a specific room visit."""

import argparse
import json
from pathlib import Path
from runpy import run_path


def plan(rows, destination, visit=1, *, after_tick=None, last=False):
    """Select an observed release; never synthesize a missing wait.

    after_tick filters release ticks strictly, without dropping validation or
    polls from the returned prefix. visit counts eligible releases, whereas
    the returned arrival and polls remain absolute within the input. last
    scans the entire input and rejects a later unfinished matching exit.
    """
    if visit < 1:
        raise ValueError("visits start at one")
    if after_tick is not None and (type(after_tick) is not int or after_tick < 0):
        raise ValueError("after-tick must be a nonnegative integer")
    if last and visit != 1:
        raise ValueError("last and visit cannot be combined")
    prior = None
    released = False
    arrivals = 0
    eligible = 0
    selected = None
    for count, row in enumerate(rows, 1):
        tick, epoch, room, target, state, phase, bgm, nodes, ready = row
        if prior:
            if tick <= prior[0] or epoch < prior[1]:
                raise ValueError("unordered sound waits")
            if epoch == prior[1]:
                if released or row[2:6] != prior[2:6]:
                    raise ValueError("inconsistent wait within one exit")
            elif not released:
                raise ValueError("exit changed before release")
        if ready and (not bgm or nodes):
            raise ValueError("device not ready")
        prior, released = row, bool(ready)
        if ready and target == destination:
            arrivals += 1
            if after_tick is None or tick > after_tick:
                eligible += 1
                # prepare() takes an exclusive tick. Include the final ready poll.
                result = dict(through_tick=tick + 1, epoch=epoch, source_room=room,
                              target_room=target, arrival=arrivals, polls=count)
                if last:
                    selected = result
                elif eligible == visit:
                    return result
    if last and prior and prior[3] == destination and not released:
        raise ValueError("last matching exit has no observed release")
    if selected is not None:
        return selected
    raise ValueError("no completed exit for that arrival")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("destination", type=lambda text: int(text, 0))
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument("--visit", type=int, default=1,
                           help="one-based eligible arrival (default: first)")
    selection.add_argument("--last", action="store_true",
                           help="last observed release; reject an unfinished later matching exit")
    parser.add_argument("--after-tick", type=int,
                        help="require release tick strictly greater than this value; keep the full prefix")
    args = parser.parse_args()
    try:
        read = run_path("tools/sound_exit_schedule.py")["records"]
        print(json.dumps(plan(read(args.log), args.destination, args.visit,
                              after_tick=args.after_tick, last=args.last)))
    except (OSError, ValueError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
