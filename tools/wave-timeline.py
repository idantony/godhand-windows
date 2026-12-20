"""Summarize a continuous native replay window in one pass.

Each entry follows one registered handle. A zero-HP actor can still occupy
its slot. Only a complete later roster establishes absence. End the window
before an interrupted frame, which has no authoritative roster.

The QA reader only samples key cards in R101. A null card count in another
room means the count was not observed. Continue and retry data remain required.
Optional resources preserve authored heat bits, decode finite binary32 values
and track observed wallet changes independently of item callbacks.
Item award ticks use the raw work clock. Association with the
following complete frame uses stream order only and is labelled explicitly; no
clock offset or award-caused HP/heat delta is inferred. Missing resources are
omitted, so absence of heat events does not prove heat stayed constant.
"""
import argparse
import json
import math
import struct
from pathlib import Path

ENEMY = b"NATIVE_ENEMY_STATE"
ROSTER = b"NATIVE_ENEMY_ROSTER"
PLAYER = b"QA_NATIVE_STATE"
ITEMS = b"QA_REPLAY_RESOURCES"
PREFIXES = tuple(tag + b" " for tag in (ENEMY, ROSTER, PLAYER, ITEMS))


def change(events, tick, value):
    if not events or events[-1][1] != value:
        events.append([tick, value])


def summarize(lines, room, first, last, actions=False, resources=False):
    if not 0 <= first <= last:
        raise ValueError("invalid tick range")
    expected = first
    epoch = None
    actors, current, live = {}, {}, set()
    player_hp, inventory = [], []
    heat, awards, pending_awards, award_samples, money = [], [], [], [], []
    frame = {}
    for line in lines:
        if resources and line.startswith(b"QA_ITEM_AWARD "):
            pending_awards.append(json.loads(line.split(b" ", 1)[1]))
            continue
        if not line.startswith(PREFIXES):
            continue
        tag, raw = line.split(b" ", 1)
        row = json.loads(raw)
        tick = row["tick"]
        if tick < first:
            if tag in (PLAYER, ITEMS):
                pending_awards.clear()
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
        if resources:
            facts = roster.get("resources") or {}
            raw_heat = facts.get("heat") if facts.get("known") is True else None
            # 1C0678 returns early for Heat and roulette orbs. They only
            # publish work+610, so keep this field distinct from the log.
            kind = facts.get("last_award_kind")
            if facts.get("known") is True and type(kind) is int and 0 < kind < 0xffff:
                award_samples.append([tick, kind])
            wallet = facts.get("save") if facts.get("known") is True else None
            if isinstance(wallet, dict) and type(wallet.get("money")) is int:
                change(money, tick, wallet["money"])
            if isinstance(raw_heat, dict):
                sample = dict(raw_heat)
                for name in ("max", "current", "peak"):
                    bits = sample.get(name + "_bits")
                    if type(bits) is int and 0 <= bits <= 0xffffffff:
                        value = struct.unpack("<f", struct.pack("<I", bits))[0]
                        if math.isfinite(value):
                            sample[name] = value
                change(heat, tick, sample)
            for award in pending_awards:
                if award.get("room") == room:
                    awards.append(dict(native_tick=tick, association="following_complete_frame",
                                       work_clock=award.get("tick"),
                                       **{k: v for k, v in award.items() if k != "tick"}))
            pending_awards.clear()
        change(player_hp, tick, state["player"][0])
        # startup_qa_raw_pad_tape.h omits key_cards outside R101.
        if any(type(row.get(k)) is not int for k in ("continue_count", "retry_ready")):
            raise ValueError(f"missing continue or retry state at tick {tick}")
        if (room == 0x101 or "key_cards" in row) and type(row.get("key_cards")) is not int:
            raise ValueError(f"invalid card count at tick {tick}")
        change(inventory, tick, [row.get("key_cards"), row["continue_count"], row["retry_ready"]])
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
            result = dict(room=room, room_epoch=epoch, first=first, last=last,
                          player_hp=player_hp, cards_continues_retry=inventory, actors=list(actors.values()))
            if resources:
                if money:
                    result["money"] = money
                if heat:
                    result["heat"] = heat
                if awards:
                    result["item_awards"] = awards
                if award_samples:
                    result["last_award_samples"] = award_samples
            return result
        expected += 1
    raise ValueError(f"trace ended before tick {expected} was complete")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trace", type=Path)
    parser.add_argument("--room", required=True, type=lambda n: int(n, 0))
    parser.add_argument("--first", required=True, type=int)
    parser.add_argument("--last", required=True, type=int)
    parser.add_argument("--actions", action="store_true", help="include state changes for each actor")
    parser.add_argument("--resources", action="store_true", help="include observed Heat, money and item awards with raw callback clocks")
    args = parser.parse_args()
    with args.trace.open("rb") as stream:
        print(json.dumps(summarize(stream, args.room, args.first, args.last, args.actions, args.resources), indent=2))
