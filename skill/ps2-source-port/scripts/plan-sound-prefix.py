"""Find a completed sound-wait boundary for replay up to a specific room visit."""

import argparse
import json
from pathlib import Path
from runpy import run_path


def plan(rows, destination, visit):
    """Consume validated nine-field rows from the project's sound_exit_schedule reader."""
    if visit < 1:
        raise ValueError("visits start at one")
    prior = None
    released = False
    arrivals = 0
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
            if arrivals == visit:
                # prepare() takes an exclusive tick. Include the final ready poll.
                return dict(through_tick=tick + 1, epoch=epoch, source_room=room,
                            target_room=target, arrival=visit, polls=count)
    raise ValueError("no completed exit for that arrival")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("destination", type=lambda text: int(text, 0))
    parser.add_argument("--visit", type=int, default=1)
    args = parser.parse_args()
    try:
        read = run_path("tools/sound_exit_schedule.py")["records"]
        print(json.dumps(plan(read(args.log), args.destination, args.visit)))
    except (OSError, ValueError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
