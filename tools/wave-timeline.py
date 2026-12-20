"""Summarize a continuous native replay window in one pass.

Each entry follows one registered handle. A zero-HP actor can still occupy
its slot. Only a complete later roster establishes absence. End the window
before an interrupted frame, which has no authoritative roster.
"""
import argparse
import json
from pathlib import Path

ENEMY = b"NATIVE_ENEMY_STATE"
ROSTER = b"NATIVE_ENEMY_ROSTER"
PLAYER = b"QA_NATIVE_STATE"
ITEMS = b"QA_REPLAY_RESOURCES"
PREFIXES = tuple(tag + b" " for tag in (ENEMY, ROSTER, PLAYER, ITEMS))


def change(events, tick, value):
    if not events or events[-1][1] != value:
        events.append([tick, value])


def summarize(lines, room, first, last, actions=False):
    if not 0 <= first <= last:
        raise ValueError("invalid tick range")
    expected = first
    epoch = None
    actors, current, live = {}, {}, set()
    player_hp, inventory = [], []
    frame = {}
    for line in lines:
        if not line.startswith(PREFIXES):
            continue
        tag, raw = line.split(b" ", 1)
        row = json.loads(raw)
        tick = row["tick"]
        if tick < first:
            continue
        if tick != expected:
            raise ValueError(f"missing or unordered data at tick {expected}")
        if tag == ENEMY:
            handle = row["handle"]
            if type(handle) is not int or handle <= 0 or handle in current:
                raise ValueError(f"invalid or duplicate handle at tick {tick}")
            current[handle] = row
        elif tag in frame:
            raise ValueError(f"duplicate {tag.decode()} at tick {tick}")
        else:
            frame[tag] = row
        if tag != ITEMS:
            continue
        if PLAYER not in frame or ROSTER not in frame:
            raise ValueError(f"missing frame metadata at tick {tick}")
        state, roster = frame[PLAYER], frame[ROSTER]
        if epoch is None:
            epoch = roster["room_epoch"]
        if (state["phase"] != 0 or state["frontier"] != "00000000" or state["room"] != room
                or roster["room"] != room or not epoch or roster["room_epoch"] != epoch
                or roster["status"] or roster["count"] != len(current)):
            raise ValueError(f"incomplete roster or room change at tick {tick}")
        change(player_hp, tick, state["player"][0])
        change(inventory, tick, [row[k] for k in ("key_cards", "continue_count", "retry_ready")])
        for handle in live - current.keys():
            actors[handle]["first_absent"] = tick
        for handle, enemy in current.items():
            if enemy["room"] != room or enemy["room_epoch"] != epoch:
                raise ValueError(f"wrong actor room at tick {tick}")
            actor = actors.setdefault(handle, dict(handle=handle, stamp=enemy["stamp"], kind=enemy["kind"],
                first_seen=tick, first_absent=None, hp=[], dependencies=[]))
            if (actor["first_absent"] is not None or actor["stamp"] != enemy["stamp"]
                    or actor["kind"] != enemy["kind"]):
                raise ValueError(f"ambiguous handle {handle} at tick {tick}")
            change(actor["hp"], tick, enemy["hp"])
            change(actor["dependencies"], tick, enemy["dependency"])
            if actions:
                change(actor.setdefault("actions", []), tick, enemy["state"])
            actor["last_seen"] = tick
            actor["last_state"] = enemy["state"]
        live, current, frame = set(current), {}, {}
        if tick == last:
            return dict(room=room, room_epoch=epoch, first=first, last=last,
                        player_hp=player_hp, cards_continues_retry=inventory, actors=list(actors.values()))
        expected += 1
    raise ValueError(f"trace ended before tick {expected} was complete")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trace", type=Path)
    parser.add_argument("--room", required=True, type=lambda n: int(n, 0))
    parser.add_argument("--first", required=True, type=int)
    parser.add_argument("--last", required=True, type=int)
    parser.add_argument("--actions", action="store_true", help="include state changes for each actor")
    args = parser.parse_args()
    with args.trace.open("rb") as stream:
        print(json.dumps(summarize(stream, args.room, args.first, args.last, args.actions), indent=2))
