"""Check a New Game CPU replay for the R105 fight and 3D8 reward.

This profile follows stamp 3's transformation. It checks a living
R105 endpoint, active R002, or a Continue into R102. It does not test rendering.
"""
import argparse
from collections import defaultdict
import hashlib
import json
import math
import struct
from pathlib import Path


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def sha(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def check_pads(folder, inputs, samples, routed, *, arena=False, street=False):
    """Match a controller Move once, even when a cut holds it for many frames."""
    rooms = (0x105, 2, 0x102, 0x103) if arena else (0x105, 2, 0x102)
    if street:
        rooms += (0x101,)
    controls = defaultdict(list)
    with (folder / "pad-tape.csv").open(encoding="ascii") as tape:
        require(tape.readline().strip().endswith(",room"), "missing room column")
        for line in tape:
            _, move, *fields, room = map(int, line.split(","))
            if room != 0x100:
                require(len(fields) == 8 and room in rooms, "invalid pad row")
                controls[room, move].append(fields)
    used = defaultdict(int)
    last = -1
    for row in samples:
        key = row["room"], row["move"]
        count = used[key]
        require(key in controls and row["tick"] > last and row["hp"] > 0 and row["offset"] == count
                and row["pad"] == controls[key][min(count, len(controls[key]) - 1)],
                "unmatched controller sample")
        used[key] += 1
        last = row["tick"]
    require(list(used) == list(controls)[:len(used)], "controller sequence changed")
    consumed = sum(min(used.get(k, 0), len(seq)) for k, seq in controls.items())
    require(sum(map(len, controls.values())) == inputs["planned"] and consumed == inputs["consumed"]
            and samples[0] == inputs["first"] and samples[-1] == inputs["last"], "wrong control totals")
    if routed:
        require(consumed == inputs["planned"], "incomplete route controls")
    return consumed


def check_continue(menu, samples, arrival, walk):
    """The press that leaves phase 5 is the last sampled R002 input."""
    actions = [s for s in samples if s["room"] == 2]
    require([s["pad"] for s in actions] == [[b, 0, 0, 0, 0, 1, 0, 0] for b in (2, 0, 4096)]
            and len({s["move"] for s in actions}) == 1, "missing Down, release or Cross")
    states = [(s["phase"], s["choice"]) for s in menu]
    require(states == [(1, 1), (2, 1), (3, 0), (4, 0), (5, 0), (5, 1), (8, 1), (9, 1), (21, 1)]
            and all(a["tick"] < b["tick"] for a, b in zip(menu, menu[1:]))
            and all(s["room"] == 2 and s["move"] == actions[0]["move"] for s in menu)
            and menu[4]["ready"] and menu[5]["ready"] and arrival <= menu[0]["tick"]
            and menu[4]["tick"] == actions[0]["tick"] and menu[5]["tick"] == actions[1]["tick"]
            and actions[2]["tick"] < menu[6]["tick"] and menu[-1]["tick"] < walk,
            "unverified Continue selection")


def credited_defeats(room, rosters, actors, start, stop, order, *, gate_flags=True, child_handle=None):
    """Match the R102 room counter to living actors, zero HP and actual removal."""
    require(order and len(set(order)) == len(order), "ambiguous R102 defeat order")
    require(child_handle is None or child_handle > 0 and 255 in order, "invalid transformed target")
    epoch = room[start]["epoch"]
    require(epoch > 0 and room[start]["defeats"] == 0, "wrong R102 entry")
    targets = {}
    credits = {}
    for t in range(start, stop + 1):
        step, roster = room.get(t), rosters.get(t)
        rows = actors.get(t, {})
        require(step and step["completed"] and step["room_known"] and step["epoch"] == epoch
                and roster and roster["room_epoch"] == epoch and roster["status"] == 0
                and roster["count"] == len(rows) and all(a["room_epoch"] == epoch for a in rows.values()),
                "incomplete R102 frame")
        seen = set()
        for handle, a in rows.items():
            stamp = a["stamp"]
            if stamp not in order:
                continue
            target = targets.setdefault(stamp, dict(stamp=stamp, handle=handle, dependency=a["dependency"], hp=[]))
            history = target["hp"]
            child = child_handle is not None and stamp == 255
            require(stamp not in seen and a["kind"] == (0x220 if child else 0x202)
                    and (not child or handle == child_handle) and a["handle"] == handle == target["handle"]
                    and a["dependency"] == target["dependency"] and "first_absent" not in target,
                    "changed R102 actor")
            require(0 <= a["hp"] < 0x8000 and (history or a["hp"]) and
                    (not history or history[-1][1] or not a["hp"]), "invalid R102 vitality")
            if not history or a["hp"] != history[-1][1]:
                history.append([t, a["hp"]])
            seen.add(stamp)
        for stamp, target in targets.items():
            if stamp not in seen:
                require(stamp in credits and target["handle"] not in rows, "unverified R102 removal")
                target.setdefault("first_absent", t)
        if step["defeats"] != len(credits):
            require(step["defeats"] == len(credits) + 1 and len(credits) < len(order),
                    "unexpected R102 defeat count")
            stamp = order[len(credits)]
            pending = [a["stamp"] for a in rows.values() if (a["kind"] == 0x202 or
                       (child_handle is not None and a["handle"] == child_handle)) and not a["hp"] and a["stamp"] not in credits]
            require(pending == [stamp], "ambiguous R102 credit")
            credits[stamp] = t
            targets[stamp]["credited"] = t
        if gate_flags:
            require(step["dead2"] == (2 in credits) and step["dead16"] == (16 in credits),
                    "R102 gate flags disagree with credited defeats")
    require(len(credits) == len(order) and all("first_absent" in targets[s] for s in order),
            "missing R102 defeat or release")
    return [targets[s] for s in order]


def transformed_counter(room, rosters, rows, start, stop, requests, returns, *, caller, flags, order):
    """Undo one registration debit, then match each credit to its actor."""
    children = {}
    for t in range(start, stop + 1):
        current = [a for a in rows.get(t, {}).values() if a["kind"] == 0x220]
        if not current:
            continue
        require(len(current) == 1 and current[0]["stamp"] == 255 and current[0]["dependency"] == 0x220,
                "unexpected transformed actor")
        children[t] = current[0]
    require(children, "missing escape transformation")
    born = min(children)
    retiring = 255 in order
    last = max(children)
    require(start < born < stop and len(children) == last - born + 1 and (last < stop if retiring else last == stop),
            "interrupted transformed actor")
    # The room counts initial minus live registrations. A new child debits
    # the room immediately, even if the parent is credited much later.
    # Retain the debit after a child dies. Its own credit is independent.
    adjusted = {}
    for t in range(start, stop + 1):
        require(t in room and 0 <= room[t]["defeats"] < len(order), "wrong live enemy count")
        adjusted[t] = dict(room[t], defeats=room[t]["defeats"] + int(t >= born))
    credits = credited_defeats(adjusted, rosters, rows, start, stop, order,
                               child_handle=children[born]["handle"] if retiring else None)
    first, parent = credits[:2]
    require(first["dependency"] == parent["dependency"] == 0x200 and
            [hp for _, hp in first["hp"]] == [74, 69, 45, 21, 0] and
            first["first_absent"] < parent["hp"][-1][0] <= born < parent["credited"] and
            room[born - 1]["defeats"] == 1 and room[born]["defeats"] == 0,
            "wrong escape parent or accounting")
    handle = parent["handle"]
    child = children[born]
    calls = [a for a in requests if a["parent"] == handle]
    results = [a for a in returns if a["parent"] == handle]
    require(len(calls) == len(results) == 1 and calls[0]["caller"] == caller and
            calls[0]["resource"] == calls[0]["dependency"] == 0x220 and calls[0]["flags"] == flags and
            calls[0]["manager53e"] == 7 and results[0]["status"] == 0 and results[0]["frontier"] == "00000000" and
            calls[0]["xyz_bits"] == child["position_bits"] and calls[0]["yaw_bits"] == child["yaw_bits"],
            "unverified escape factory")
    phases, phase_ticks, vitality = [], [], []
    for t, a in children.items():
        require(a["handle"] == child["handle"] != handle and rows[t].get(a["handle"]) is a,
                "changed child registration")
        if not phases or phases[-1] != a["state"]:
            phases.append(a["state"])
            phase_ticks.append(t)
        if not vitality or vitality[-1][1] != a["hp"]:
            vitality.append([t, a["hp"]])
    result = dict(parent=parent, first=first, child=child["handle"], spawn=born, hp=vitality,
                  net_defeats=room[stop]["defeats"])
    return result, phases, phase_ticks, credits


def escape_counter(room, rosters, rows, start, stop, requests, returns, air_hp=None):
    """Verify either transformed child without crediting it as a defeat."""
    air = air_hp is not None
    caller, flags = ("00253DE8", 0x02000000) if air else ("0025BCC0", 0x01000000)
    parent_hp = [74, 62, 50, 38, 26, 14, 2, 0] if air else [74, 62, 50, 0]
    result, phases, phase_ticks, _ = transformed_counter(
        room, rosters, rows, start, stop, requests, returns, caller=caller, flags=flags, order=[11, 16])
    born, parent, vitality = result["spawn"], result["parent"], result["hp"]
    require([hp for _, hp in parent["hp"]] == parent_hp and parent["hp"][-1][0] < born
            and parent["credited"] == born + 1, "wrong escape credit")
    require(phases[:5] == [[1, 14, n] for n in range(4)] + [[1, 7, 1]], "missing wait or fall")
    if air:
        require(phases[5:17] == [[1, 9, 1], [1, 9, 2], [1, 9, 3], [0, 0, 0], [0, 0, 1],
                                 [0, 21, 0], [0, 21, 1], [1, 1, 1], [0, 21, 0], [0, 21, 1],
                                 [0, 107, 0], [0, 107, 1]] and
                vitality == [[born, 330], [phase_ticks[4], 318], [phase_ticks[12], 294]],
                "missing air counter, interrupted attack or second long strike")
        require([hp for _, hp in air_hp] == [1, 21, 1] and air_hp[0][0] == start and
                phase_ticks[5] <= air_hp[1][0] < phase_ticks[6] and
                phase_ticks[14] <= air_hp[2][0] < phase_ticks[15],
                "unexpected player recovery or strike timing")
        result.update(lift=phase_ticks[5], landing=phase_ticks[7], player_hp=air_hp)
    else:
        require(phases[5:8] == [[1, 14, 0], [1, 14, 1], [1, 20, 1]] and
                [hp for _, hp in vitality] == [330, 318, 306], "missing wait, fall or flip")
    return result


def guard_after_recoil(rows, handle, hits, recovery, stop):
    """Check the live EM20's last combo, guard entry, evade and ten-tick cooldown."""
    require([hp for _, hp in hits] == [251, 245, 239, 236, 232, 224, 218, 210, 206, 194] and
            recovery < hits[0][0] and hits[-1][0] < stop, "wrong post-recovery hit order")
    guards = [t for t in range(hits[-1][0] + 1, stop + 1)
              if rows[t][handle]["state"] == [0, 0x69, 0]]
    require(len(guards) == 1 and guards[0] + 11 <= stop, "missing guard entry or incomplete evade")
    guard = guards[0]
    for dt, state in [(-1, [1, 1, 1]), (0, [0, 0x69, 0])]:
        row = rows[guard + dt][handle]
        require(row["state"] == state and row["hp"] == 194 and row.get("cooldown_bits") == 0,
                "guard did not directly follow live recoil")
    for dt, phase in enumerate((1, 1, 1, 2, 3, 3, 4, 5, 5, 5, 5), 1):
        row = rows[guard + dt][handle]
        timer, = struct.unpack("<I", struct.pack("<f", 11 - dt))
        require(row["state"] == [0, 0x12, phase] and row["hp"] == 194 and row.get("cooldown_bits") == timer,
                "wrong evade phase, HP or cooldown")
    return dict(guard=guard, evade=guard + 1, ready=guard + 11)


def exchanged_history(rows, pickup, stop):
    """Follow a single registration across the entire post-pickup segment."""
    require(0 <= pickup <= stop, "invalid exchanged interval")
    handles = set()
    hp, states = [], []
    for t in range(pickup, stop + 1):
        targets = [a for a in rows.get(t, {}).values() if a["stamp"] == 4]
        require(len(targets) == 1, "missing or duplicate armed opponent")
        row = targets[0]
        handles.add(row["handle"])
        require(row["kind"] == 0x202 and row["dependency"] == 0x227 and
                row["handle"] > 0 and rows[t].get(row["handle"]) is row and len(handles) == 1 and
                len(row["state"]) == 3, "changed exchanged actor")
        if not hp or hp[-1][1] != row["hp"]:
            hp.append([t, row["hp"]])
        if not states or states[-1][1] != row["state"]:
            states.append((t, row["state"], row["hp"]))
    return handles.pop(), hp, states


def exchanged_stun(rows, pickup, stop):
    """The kick counter and the later parry belong to separate input tapes."""
    handle, hp, states = exchanged_history(rows, pickup, stop)
    require([v for _, v in hp] == [322, 310, 307, 301, 297, 293, 287, 275, 263, 251, 239],
            "wrong stun route hit order")
    counters = [(t, value) for t, state, value in states if state == [0, 0x70, 1]]
    require(len(counters) == 1 and hp[6][0] < counters[0][0] < hp[7][0] and counters[0][1] == 287,
            "missing refunded kick")
    hits = hp[-4:]
    last = hits[-1][0]
    require([last - t for t, _ in hits] == [55, 52, 3, 0] and
            all(rows[t][handle]["state"] == [1, 1, 1] for t, _ in hits),
            "wrong two kick pairs")
    expected = [(last, 1, 1), (last + 14, 15, 0), (last + 15, 15, 1),
                (last + 150, 15, 8), (last + 151, 15, 9)]
    require(stop >= last + 151 and
            all(rows[t][handle]["state"] == [1, mode, phase]
                for (start, mode, phase), (end, _, _) in zip(expected, expected[1:] + [(stop + 1, 0, 0)])
                for t in range(start, end)), "wrong stun or recovery interval")
    return dict(handle=handle, hp=hp, counter=counters[0][0], stun=last + 14, recovery=last + 151)


def exchanged_guard(rows, pickup, stop):
    handle, hp, states = exchanged_history(rows, pickup, stop)
    require([v for _, v in hp] == [322, 310, 307, 301, 297, 293, 287, 284],
            "wrong exchanged opponent hit order")
    reactions = [(i, t, value) for i, (t, state, value) in enumerate(states)
                 if state in ([0, 0x69, 1], [0, 0x6f, 1])]
    require(len(reactions) == 3, "wrong guard or deflection count")
    (first, a, before), (second, b, after), (parry, c, returned) = reactions
    require(first > 0 and second > first and parry == second + 1 and parry + 2 < len(states) and
            states[first - 1][1] == states[second - 1][1] == [0, 0x16, 3] and
            states[first][1] == states[second][1] == [0, 0x69, 1] and
            states[parry][1] == [0, 0x6f, 1] and
            [s for _, s, _ in states[parry + 1:]] == [[0, 0x47, 0], [0, 0x47, 1]] and
            hp[2][0] < a < hp[3][0] and hp[-1][0] < b and before == 307 and after == returned == 284,
            "wrong counter, parry or sweep sequence")
    return dict(handle=handle, hp=hp, counters=[a, b], deflect=c, sweep=states[parry + 1][0])


def street_activation(rows, rosters, child, player_hp, pickup):
    """Verify the full-meter interruption and the original delayed death states."""
    hits = child["hp"]
    zero, credit, absent = hits[-1][0], child["credited"], child["first_absent"]
    require([v for _, v in hits[-5:]] == [27, 23, 19, 7, 0] and
            hits[-5][0] < player_hp[2][0] < hits[-4][0] and player_hp[2][1] == 3 and
            credit == zero + 76 and absent == credit + 2 and pickup > absent, "wrong release or pickup")
    h = child["handle"]
    require(rows[zero - 1][h]["state"] == [0, 105, 0], "wrong final guard entry")
    for t in range(zero, absent):
        phase = 1 if t < zero + 32 else 2 if t == zero + 32 else 3 if t < credit else 4
        require(rows[t][h]["state"] == [2, 2, phase], "wrong transformed death phase")
    wave = [t for (prev, hp), (t, after) in zip(hits, hits[1:]) if (hp, after) == (194, 189)]
    require(len(wave) == 1, "missing activation hit")
    start = wave[0] - 1
    require(player_hp[1][0] < start < start + 300 < hits[-5][0] and
            rows[start][h]["state"] == [0, 21, 1] and rows[start + 1][h]["state"] == [1, 1, 1],
            "wrong activation receiver")
    check_heat_meter(rosters, start)
    return dict(start=start, end=start + 300, zero=zero, pickup=pickup)


def check_heat_meter(rosters, start):
    for t in range(start - 1, start + 301):
        require(t in rosters, "missing activation roster")
        heat = rosters[t]["resources"]["heat"]
        require(heat["mode"] == int(start <= t < start + 300) and
                (t > start or heat["current_bits"] == heat["max_bits"] > 0) and
                (t != start + 300 or heat["current_bits"] == 0), "wrong activation duration or meter")


def standing_counter(room, rosters, rows, start, stop, requests, returns, count=3, player_hp=None, guard=False):
    """The standing transformation debits the room on the parent's last hit."""
    require(count in (3, 4, 5, 6, 7) and (not guard or count == 5), "unexpected R102 standing route length")
    result, phases, ticks, credits = transformed_counter(
        room, rosters, rows, start, stop, requests, returns, caller="0025E790", flags=0, order=[11, 16, 2, 8, 3, 255, 4][:count])
    first, parent, third = credits[:3]
    born = result["spawn"]
    require(all(r["hp"][0][0] == start for r in credits[:5]) and
            [hp for _, hp in parent["hp"]] == [74, 62, 50, 38, 26, 23, 19, 15, 11, 5, 2, 0] and
            parent["hp"][-1][0] == born and parent["credited"] == born + 39,
            "wrong standing transformation or delayed credit")
    require(third["dependency"] == 0x20A and parent["first_absent"] < third["hp"][1][0] and
            [hp for _, hp in third["hp"]] ==
            [148, 145, 141, 137, 131, 128, 124, 120, 108, 96, 84, 72, 60, 48, 36, 24, 12, 0],
            "wrong third opponent or hit order")
    require(phases[:12] == [[0, 4, 0], [0, 4, 1], [1, 0, 1], [0, 0, 0], [0, 21, 0], [0, 21, 1],
                            [1, 1, 1], [1, 0, 1], [0, 0, 0], [0, 21, 0], [1, 0, 1], [0, 0, 0]] and
            (result["hp"][:5] if count >= 5 else result["hp"]) == [[ticks[i], hp] for i, hp in ((0, 330), (2, 326), (6, 314), (7, 311), (10, 307))],
            "wrong standing child hit sequence")
    money = []
    for t in range(start, stop + 1):
        amount = rosters[t]["resources"]["save"]["money"]
        if not money or money[-1][1] != amount:
            money.append([t, amount])
    expected_money = [2700, 2900, 3100] + ([5100] if count >= 6 else []) + ([5400] if count == 7 else [])
    require([v for _, v in money] == expected_money and
            parent["credited"] < money[1][0] < parent["first_absent"] and
            third["credited"] < money[2][0] < third["first_absent"], "wrong street pickup sequence")
    result.update(third=third, money=money)
    if count >= 4:
        fourth = credits[3]
        require(fourth["dependency"] == 0x203 and third["first_absent"] < fourth["hp"][1][0] and
                [v for _, v in fourth["hp"]] == [74, 62, 50, 38, 26, 14, 2, 0] and
                fourth["hp"][-1][0] < fourth["credited"] and result["net_defeats"] == count - 1,
                "wrong fourth opponent or street credit")
        result.update(fourth=fourth)
    if count >= 5:
        fifth = credits[4]
        require(fifth["dependency"] == 0x200 and
                [v for _, v in fifth["hp"]] == [74, 62, 50, 38, 26, 14, 2, 0] and
                [v for _, v in result["hp"][5:8]] == [283, 271, 259] and (guard or count >= 6 or len(result["hp"]) == 8) and
                fourth["first_absent"] < result["hp"][5][0] < result["hp"][7][0] < fifth["hp"][1][0] and
                fifth["hp"][-1][0] < fifth["credited"], "wrong interrupted sweep or fifth credit")
        require(player_hp and len(player_hp) == (3 if count >= 6 else 2) and player_hp[0] == [start, 1] and
                player_hp[1][1] == 21 and fifth["first_absent"] < player_hp[1][0] <= stop,
                "missing post-removal recovery")
        result.update(fifth=fifth, player_hp=player_hp)
        if count >= 6:
            sixth = credits[5]
            require(sixth["handle"] == result["child"] and sixth["hp"] == result["hp"] and
                    sixth["hp"][0][0] == born and player_hp[1][0] < sixth["hp"][8][0],
                    "wrong transformation history")
            result["activation"] = street_activation(rows, rosters, sixth, player_hp, money[3][0])
            result["sixth"] = sixth
        if count == 7:
            seventh = credits[6]
            require(seventh["dependency"] == 0x227 and seventh["hp"][0] == [start, 322]
                    and seventh["credited"] < money[4][0] < seventh["first_absent"]
                    and money[3][0] < seventh["hp"][1][0] and seventh["hp"][-1][0] < seventh["credited"]
                    and [v for _, v in seventh["hp"]] == [
                        322, 310, 307, 301, 297, 293, 287, 275, 263, 251, 239, 227, 215, 203, 191,
                        179, 167, 143, 131, 119, 107, 83, 71, 59, 47, 35, 23, 11, 0],
                    "wrong released opponent or lethal kick")
            result["seventh"] = seventh
        if guard:
            result["guard_response"] = guard_after_recoil(rows, result["child"], result["hp"][8:], player_hp[1][0], stop)
    return result


def first_defeat(room, rosters, actors, start, stop):
    result, = credited_defeats(room, rosters, actors, start, stop, [11], gate_flags=False)
    require(result.pop("dependency") == 0x200 and result["hp"][0][0] == start
            and [hp for _, hp in result["hp"]] == [74, 50, 26, 2, 0], "missing first R102 defeat")
    return result


def check_street_gate(events, room, actors, samples, credits, stop, *, transformed=False, pickup=False):
    """New Game trace. The stage task finishes while the panels still move."""
    require(len(credits) == (7 if transformed else 6) and events and events[0]["event"] == "trigger",
            "missing gate trigger")
    if transformed:
        require([c["stamp"] for c in credits] == [11, 16, 2, 8, 3, 255, 4] and
                credits[-1]["first_absent"] < events[0]["frame_clock"], "missing transformed gate credits")
    trigger = events[0]
    t = trigger["frame_clock"]
    # The split runs immediately on both observed routes ending with
    # stamp 4. The earlier stamp 23 route schedules it one tick later.
    if pickup:
        require(not transformed and [c["stamp"] for c in credits] == [11, 16, 2, 8, 3, 4]
                and credits[-1]["first_absent"] < t, "missing pickup route credits")
    begin = t if transformed or pickup else t + 1
    end = begin + 50
    state = trigger["player_state"]
    require(trigger["player15f4"] & 0x400 or (state & 0xff) == 0 and (state >> 8 & 0xff) < 4,
            "invalid player state at gate")
    require(t in room and t - 1 in room and end <= stop and credits[-1]["credited"] <= t
            and room[t]["area15_known"] and room[t]["area15_inside"] and trigger["area_id"] == 15
            and trigger["defeated"] == room[t]["defeats"] == 6
            and (trigger["dead2"] or trigger["dead16"])
            and all(trigger[key] == room[t][key] for key in ("dead2", "dead16"))
            and not room[t - 1]["door_bit29"]
            and all(room[i]["door_bit29"] for i in range(t, stop + 1)), "unverified gate transition")
    arrivals = {25: 0x202, 26: 0x203, 10: 0x200, 19: 0x20a, 63: 0x2ad}
    expected = [("trigger", t), ("split_task_started", t)] + [("stamp_set", t)] * len(arrivals)
    expected += [(event, begin) for event in ("split_begin", "collision_disabled", "panels_begin")]
    for step in range(1, 51):
        if step == 45:
            expected.append(("gate_end", t + 44))
        expected.append(("panels_move", begin + step - 1))
    expected += [(event, end) for event in ("panels_end", "retire_mark", "split_end")]
    require([(e["event"], e["frame_clock"]) for e in events] == expected
            and all(e["room_epoch"] == room[t]["epoch"] and e["pc"] == e["result"] == 0
                    for e in events), "incomplete gate tasks")
    require([e["stamp"] for e in events if e["event"] == "stamp_set" and e["actor_present"]]
            == list(arrivals), "unconfirmed arrival")
    before = {a["stamp"] for a in actors[t - 1].values()}
    new = [a for a in actors[t].values() if a["stamp"] not in before]
    require(len(new) == len(arrivals) and {a["stamp"]: a["dependency"] for a in new} == arrivals
            and all(a["kind"] == (0x2ad if a["stamp"] == 63 else 0x202) for a in new),
            "gate roster differs")
    require(next(e for e in events if e["event"] == "collision_disabled")["changed_triangles"] > 0,
            "unchanged gate collision")

    def panels(event):
        x = tuple(struct.unpack("<f", struct.pack("<I", event[k + "_x_bits"]))[0]
                  for k in ("left", "right"))
        require(all(map(math.isfinite, x)), "non-finite panel position")
        return x

    previous = panels(next(e for e in events if e["event"] == "panels_begin"))
    for i, e in enumerate((e for e in events if e["event"] == "panels_move"), 1):
        current = panels(e)
        require(e["step"] == i and current[0] < previous[0] and current[1] > previous[1],
                "invalid panel motion")
        previous = current
    require(events[-3]["step"] == 50 and panels(events[-3]) == previous, "wrong final panel position")
    held = [s for s in samples if s["room"] == 0x102 and t <= s["tick"] <= t + 45]
    require(len(held) == 46 and all(s["tick"] == t + i and s["move"] == held[0]["move"] + (i == 45)
            and s["offset"] == i % 45 for i, s in enumerate(held)),
            "gate controller timing changed")
    return dict(trigger=t, panels_complete=end, spawned=list(arrivals), held_updates=44)


def check_arrival_hp(street_hp, previous_hp, arrival_hp, standing):
    if standing:
        require(street_hp and street_hp[-1][1] > 0, "missing street vitality")
        previous_hp = street_hp[-1][1]
    require(arrival_hp == previous_hp, "R103 vitality changed")


def check_arena_entry(samples, gate, last, entry, epoch, roster, actors):
    """Require the exit interaction, a continuous menu hold and the original R103 cast."""
    require(gate and gate["panels_complete"] < last < entry and samples[-1]["tick"] == last,
            "missing R102 exit")
    actions = [s for s in samples if gate["panels_complete"] < s["tick"] <= last]
    require(actions and all(s["room"] == 0x102 for s in actions), "wrong room for exit")
    presses = [s for s in actions if s["pad"][0]]
    require([s["pad"] for s in presses] == [[b, 0, 0, 0, 0, 1, 0, 0] for b in (8192, 2, 4096)],
            "expected Circle, Down and Cross")
    touch, down, confirm = presses
    paused = [s for s in actions if s["move"] == confirm["move"]]
    require(touch["move"] < down["move"] == confirm["move"] and down["tick"] + 1 < confirm["tick"] < last
            and paused[0]["tick"] < down["tick"] and paused[-1]["tick"] == last
            and all(s["tick"] == paused[0]["tick"] + i and s["offset"] == i and
                    s["pad"][1:] == [0, 0, 0, 0, 1, 0, 0] for i, s in enumerate(paused)),
            "incomplete exit menu")
    expected = [0x214, 0x215, 0x200, 0x200, 0x20a, 0x20a, 0x203, 0x203]
    require(roster and roster["status"] == 0 and roster["room_epoch"] == epoch + 1
            and roster["count"] == len(actors) == len(expected)
            and sorted(a["stamp"] for a in actors) == list(range(len(expected)))
            and len({a["handle"] for a in actors}) == len(expected)
            and all(a["hp"] > 0 and a["kind"] == 0x204 and a["room_epoch"] == epoch + 1
                    and a["dependency"] == expected[a["stamp"]] for a in actors), "wrong R103 occupants")
    return dict(circle=touch["tick"], down=down["tick"], cross=confirm["tick"], arrival=entry,
                menu_polls=len(paused), actors=len(actors))


def check_arena_wave(samples, selections, rosters, occupants, epoch, stop, *, paired=False, standing=0, retained_bosses=0):
    """Verify both roulette confirmations, living targets, zero HP and removal without retry."""
    presses = [s for s in samples if s["room"] == 0x103 and s["pad"][0]]
    require(standing in (0, 2, 4, 6) and not (standing and paired), "invalid opening wave")
    kicks = []
    if standing >= 4:
        kicks, presses = presses[4:], presses[:4]
        require(kicks and all(a["pad"][0] == 32768 for a in kicks), "expected follow-up kicks")
    require([s["pad"] for s in presses] == [[b, 0, 0, 0, 0, 1, 0, 0] for b in (512, 4096) * 2],
            "expected two roulette activations and confirmations")
    require(len(selections) == 2, "missing roulette result")
    for action, prompt in zip(presses[1::2], selections):
        index = prompt["highlight"]
        require(prompt["tick"] == action["tick"] and prompt["mode"] == 3 and prompt["phase"] == 0
                and prompt["count"] == len(prompt["choices"]) == len(prompt["disabled"])
                and 0 <= index < prompt["count"] and not prompt["disabled"][index]
                and prompt["choices"][index] == prompt["confirmed"] == prompt["command"] == 14,
                "unverified roulette selection")
    start = presses[0]["tick"]
    active, defeats = {}, {}
    groups = ((2, 3), (6, 7)) if paired else ((2,), (3,))
    if standing:
        groups = tuple((s,) for s in (2, 6, 3, 7, 5, 4)[:standing])
    expected_hits = {stamp: i for i, group in enumerate(groups) for stamp in group}
    require(all(a["tick"] < b["tick"] for a, b in zip(presses, presses[1:])), "unordered roulette")
    expected = [0x214, 0x215, 0x200, 0x200, 0x20a, 0x20a, 0x203, 0x203]
    for t in range(start, stop + 1):
        roster, actors = rosters.get(t), occupants.get(t, {})
        require(roster and roster["status"] == 0 and roster["room_epoch"] == epoch
                and roster["count"] == len(actors) and set(actors) <= set(range(10 if standing == 6 else 8))
                and len({a["handle"] for a in actors.values()}) == len(actors), "invalid R103 battle roster")
        for stamp, dep in enumerate(expected):
            row = actors.get(stamp)
            if not row:
                require(stamp in defeats, "actor disappeared before zero HP")
                if standing and "removed" not in defeats[stamp]:
                    require(occupants[t-1][stamp]["state"] == [2, 2, 4], "missing disposal before removal")
                defeats[stamp].setdefault("removed", t)
                continue
            require(row["kind"] == 0x204 and row["dependency"] == dep and row["room_epoch"] == epoch
                    and row["handle"] == active.setdefault(stamp, row["handle"]), "changed arena actor")
            if stamp in defeats:
                require(not row["hp"] and "removed" not in defeats[stamp], "actor returned after knockout")
            elif row["hp"] == 0:
                # The twins stay registered for the outro. Their separate
                # history check requires continuous identities and final poses.
                if standing == 6 and stamp < retained_bosses and len(defeats) == 6:
                    continue
                require(stamp in expected_hits, "unexpected R103 knockout")
                group = expected_hits[stamp]
                if group >= 2:
                    previous = defeats.get(groups[group - 1][0])
                    require(previous and previous["zero"] < t
                            and any(previous["zero"] < k["tick"] <= t for k in kicks),
                            "missing kick between knockouts")
                    defeats[stamp] = dict(zero=t, handle=row["handle"])
                    continue
                require(t > selections[group]["tick"] and
                        (group or t < presses[2]["tick"]), "knockout outside roulette window")
                if group:
                    # In the single-target recording the second menu opens
                    # during the first collapse. Its hit follows removal.
                    cutoff = presses[2]["tick"] if paired else t
                    require(all(defeats.get(i, {}).get("removed", stop + 1) < cutoff
                                for i in groups[0]), "first group not removed in time")
                defeats[stamp] = dict(zero=t, handle=row["handle"])
            else:
                require(row["hp"] > 0, "invalid R103 HP")
    require(set(defeats) == set(expected_hits) and all("removed" in hit for hit in defeats.values()),
            "incomplete R103 removals")
    result = dict(confirmed=[p["tick"] for p in selections], defeats=defeats)
    if standing:
        if standing >= 4:
            for s in (4, 5):
                require(any(cast.get(s, {}).get("state", [])[:2] == [0, 0x75]
                            for t, cast in occupants.items() if defeats[7]["zero"] < t <= stop),
                        "missing balcony descent")
        if standing == 6:
            require(any(a["room"] == 0x103 and defeats[7]["zero"] < a["tick"] < defeats[5]["zero"]
                        and a["pad"][7] == 255 for a in samples), "missing Heat before third pair")
        return result
    if paired:
        for a, b in groups:
            require(defeats[a]["zero"] == defeats[b]["zero"], "split roulette knockout")
        require(all(occupants[stop][stamp]["state"][:2] == [0, 6] for stamp in (4, 5)),
                "third wave has not approached")
        return dict(result, approaching=[4, 5])
    require(all(occupants[stop][stamp]["state"][:2] == [0, 0x15] for stamp in (6, 7)),
            "second wave has not attacked")
    return dict(result, attacking=[6, 7])


def check_reinforcements(events, occupants, epoch, stop, defeats, *, standing=False):
    """The last MD2 can still be registered when both newcomers appear."""
    require(all(e["room_epoch"] == epoch for e in events), "wrong wave epoch")
    require([e["wave"] for e in events if e["event"] == "wave_begin"] == [0, 1, 2],
            "missing opening waves")
    require(all("removed" in hit for hit in defeats.values()), "missing physical removal")
    dead = [e for e in events if e["event"] == "dead_poll" and e["dead"]]
    require(len(dead) == 6 and {e["stamp"] for e in dead} == set(range(2, 8))
            and all(defeats[e["stamp"]]["zero"] <= e["frame_clock"] < defeats[e["stamp"]]["removed"]
                    for e in dead if e["stamp"] != 5), "unconfirmed arena deaths")
    # REL0A90 short-circuits after stamp 4. Stamp 5 can be gone before
    # the script ever polls it. It is first observed dead at the same clock.
    require([e["stamp"] for e in dead[-2:]] == [4, 5] and dead[-1]["six_registered"] == 6
            and dead[-1]["frame_clock"] == dead[-2]["frame_clock"] > defeats[5]["removed"],
            "missing final pair poll")
    ready = [e for e in events if e["event"] == "reinforcements_ready"]
    require(len(ready) == 1 and ready[0]["wave"] == 4 and ready[0]["observed_wave_calls_mask"] == 23
            and ready[0]["dead_stamps_mask"] == 0xfc, "reinforcement event not completed")
    start, end = dead[-1]["frame_clock"], ready[0]["frame_clock"]
    require(start < end < defeats[4]["removed"] <= stop, "wrong balcony event order")
    seen = {a["handle"] for a in defeats.values()} | {occupants[start][i]["handle"] for i in (0, 1)}
    entries = {}
    for stamp in (8, 9):
        rows = [(tick, cast[stamp]) for tick, cast in occupants.items() if stamp in cast]
        require(rows and start < rows[0][0] < end and len(rows) == stop - rows[0][0] + 1,
                "incomplete reinforcement lifetime")
        first, handle = rows[0][0], rows[0][1]["handle"]
        require(handle and handle not in seen, "reused reinforcement handle")
        seen.add(handle)
        phases = []
        for i, (tick, row) in enumerate(rows):
            require(tick == first + i and row["room_epoch"] == epoch and row["handle"] == handle
                    and row["kind"] == 0x204 and row["dependency"] == 0x227 and row["hp"] == 322,
                    "wrong reinforcement")
            state = row["state"]
            if state[:2] == [0, 0x76] and (not phases or phases[-1] != state[2]):
                phases.append(state[2])
        final = rows[-1][1]["state"][:2]
        require(phases == [0, 1, 2, 3] and (final == [0, 6] or standing and stamp == 9 and final == [0, 9]),
                "missing drop, landing or approach")
        entries[stamp] = first
    require(entries[8] < entries[9], "reversed entrances")
    return dict(confirmed=start, ready=end, arrivals=entries)


def check_standing_recovery(players, items, wave):
    require(len(items) == 1, "missing or duplicate recovery")
    item = items[0]
    t = item["tick"]
    require(wave["balcony"]["ready"] < t < wave["defeats"][4]["removed"]
            and item["kind"] == 0x3c8 and (item["before"], item["after"], item["maximum"]) == (3, 33, 100),
            "unexpected arena pickup")
    require(t in players and t - 1 in players and len(players) == max(players) - min(players) + 1
            and all(p[0] == (3 if i < t else 33) for i, p in players.items()), "unexpected arena HP")
    return dict(tick=t, before=3, after=33)


def check_reinforcement_hits(occupants, players, epoch, cut, stop, *, seventh=False):
    """Follow the original four handles through contact and any requested disposal."""
    cast = occupants[cut]
    require(set(cast) == {0, 1, 8, 9}, "wrong approach roster")
    hits = {8: [], 9: []}
    health = []
    removed = None
    for t in range(cut, stop + 1):
        group = occupants.get(t, {})
        player = players.get(t)
        if seventh and 9 not in group and removed is None:
            previous = occupants.get(t - 1, {}).get(9, {})
            require(previous.get("hp") == 0 and previous.get("state") == [2, 2, 4],
                    "reinforcement disappeared before disposal")
            removed = t
        expected = {0, 1, 8} if removed is not None else cast.keys()
        require(group.keys() == expected and player and player[0] > 0, "incomplete exchange")
        if not health or health[-1][1] != player[0]:
            health.append((t, player[0]))
        for stamp, row in group.items():
            initial = cast[stamp]
            require(row["room_epoch"] == epoch and all(row[k] == initial[k] for k in
                    ("handle", "kind", "dependency")), "changed exchange actor")
            if stamp < 2:
                require(row["hp"] == 615, "unexpected early boss damage")
                continue
            history = hits[stamp]
            if not history or history[-1][1] != row["hp"]:
                history.append((t, row["hp"]))
    if seventh:
        require(removed is not None and [hp for _, hp in health] == [33, 28, 23, 19, 15, 1],
                "missing removal or different survival route")
        require([hp for _, hp in hits[8]] == [322, 310, 298, 274, 262, 250, 238, 214, 202, 190]
                and [hp for _, hp in hits[9]] == [
                    322, 310, 298, 286, 274, 262, 250, 238, 226, 214, 202, 190, 178, 166, 154,
                    142, 130, 106, 94, 82, 70, 58, 46, 34, 22, 10, 0],
                "different seventh removal hits")
        zero = hits[9][-1][0]
        require(health[4][0] < hits[8][1][0] == hits[9][1][0] < zero < health[-1][0]
                < removed < hits[8][-1][0], "wrong final counter or disposal order")
        return dict(approach=cut, player=health, opponents=hits,
                    defeat=dict(stamp=9, handle=cast[9]["handle"], zero=zero, removed=removed))
    require([hp for _, hp in health] == [33, 28, 23, 19, 15, 2], "different player exchange")
    require([hp for _, hp in hits[8]] == [322, 310, 298] and
            [hp for _, hp in hits[9]] == [322, 310, 298, 286, 274, 262, 250, 238, 226] and
            health[4][0] < hits[8][1][0] == hits[9][1][0] < health[5][0] < hits[9][-1][0],
            "different reinforcement exchange")
    return dict(approach=cut, player=health, opponents=hits)


def check_twin_heat(health, changes, rosters, controls, *, continued=False):
    """Require the same activation pulse on both twins and the later exhausted strike."""
    if continued:
        # The next kick changes after exhaustion on the longer tape.
        health = health[:9]
        changes = {0: changes[0][:16], 1: changes[1][:12]}
    require([hp for _, hp in health[6:]] == [4, 24, 9], "wrong late recovery or damage")
    expected = ([567, 543, 519, 507, 495, 483, 471, 459, 454, 436, 418, 400, 395, 383],
                [602, 590, 578, 566, 542, 530, 518, 513, 477, 459, 447, 435])
    if continued:
        expected = expected[0][:-1], expected[1][:-2]
    for stamp, prefix in ((0, 3), (1, 2)):
        require([hp for _, hp in changes[stamp][prefix:]] == expected[stamp], "wrong twin damage sequence")
    left, right = changes[0], changes[1]
    start = left[11][0] - 1
    end = start + 300
    require(left[2][0] < health[6][0] and health[-1][0] < start
            and right[9][0] == start + 1 and left[12][0] == right[10][0]
            and left[14][0] == right[11][0] < end and left[15][0] == end + 2
            and (continued or left[16][0] == right[12][0]), "wrong activation or shared hit timing")
    require(any(row["room"] == 0x103 and health[-1][0] < row["tick"] <= start and row["pad"][7] == 255
                for row in controls), "missing boss Heat input")
    check_heat_meter(rosters, start)
    return dict(start=start, end=end, pulse=start + 1, exhaustion=end + 2)


def check_retained_pose(occupants, stamp, zero, stop):
    states = []
    for t in range(zero, stop + 1):
        state = occupants[t][stamp]["state"]
        if not states or states[-1][1] != state:
            states.append((t, state))
    require([state for _, state in states] == [[1, 7, 1], [2, 1, 0], [2, 1, 1], [2, 2, 0], [2, 2, 6]],
            "missing knockdown or retained death pose")
    return states[-1][0]


def check_retained_twin(occupants, health, changes, rosters, controls, first_end, stop):
    """Follow both actors through the second Heat cycle and the retained death pose."""
    left, right = changes[0], changes[1]
    require([v for _, v in health[8:]] == [9, 59, 45, 22, 1],
            "wrong recovery after first boss")
    require([v for _, v in left[-4:]] == [35, 23, 11, 0] and
            [v for _, v in right[-8:]] == [218, 200, 195, 171, 159, 147, 135, 123],
            "wrong first boss finishing contacts")
    second = right[-6][0] - 302
    require(first_end < left[-3][0] < second < right[-7][0] < second + 300
            and right[-6][0] < left[-2][0] == left[-1][0] - 3 and right[-1][0] <= stop
            and any(row["room"] == 0x103 and left[-3][0] < row["tick"] <= second and row["pad"][7] == 255
                    for row in controls), "missing second activation or exhaustion")
    check_heat_meter(rosters, second)
    zero = left[-1][0]
    require(all(hp > 0 for _, hp in left[:-1]) and all(hp > 0 for _, hp in right),
            "unexpected earlier defeat")
    retained = check_retained_pose(occupants, 0, zero, stop)
    require(zero < retained < health[9][0] < right[-1][0] < health[-1][0] <= stop,
            "wrong death or recovery order")
    return dict(stamp=0, zero=zero, retained=retained, recovery=health[9][0],
                second_activation=second, second_exhaustion=second + 302)


def check_standing_twins(occupants, players, epoch, events, pickups, start, stop, *, heat_trace=None,
                         retained_bosses=0):
    """Stamp 9 has already retired. The script waits on stamp 8 before polling both."""
    cast = occupants[start]
    require(retained_bosses in (0, 1, 2) and (not retained_bosses or heat_trace is not None),
            "missing boss profile or controls")
    require(set(cast) == {0, 1, 8}, "missing survivor")
    changes = {0: [], 1: [], 8: []}
    health = []
    removed = None
    for t in range(start, stop + 1):
        group, player = occupants.get(t, {}), players.get(t)
        if 8 not in group and removed is None:
            last = occupants.get(t - 1, {}).get(8, {})
            require(last.get("hp") == 0 and last.get("state") == [2, 2, 4], "invalid last reinforcement disposal")
            removed = t
        require(group.keys() == ({0, 1} if removed is not None else cast.keys()) and player and player[0] > 0,
                "incomplete boss handoff")
        if not health or health[-1][1] != player[0]:
            health.append((t, player[0]))
        for stamp, row in group.items():
            require(row["room_epoch"] == epoch and all(row[k] == cast[stamp][k] for k in
                    ("handle", "kind", "dependency")), "changed boss handoff actor")
            history = changes[stamp]
            if not history or history[-1][1] != row["hp"]:
                history.append((t, row["hp"]))
    require(removed is not None and [hp for _, hp in changes[8]] ==
            [190, 166, 154, 142, 130, 118, 106, 94, 82, 70, 46, 34, 10, 0], "wrong eighth removal")
    zero = changes[8][-1][0]
    polls = [e for e in events if e["event"] == "dead_poll" and e["dead"]]
    ready = [e for e in events if e["event"] == "boss_ready"]
    require(all(e["room_epoch"] == epoch and start < e["frame_clock"] <= stop for e in events)
            and [e["stamp"] for e in polls] == [8, 9, 0, 1][:2 + retained_bosses]
            and [e["dead_stamps_mask"] for e in polls] == [0x1fc, 0x3fc, 0x3fd, 0x3ff][:2 + retained_bosses]
            and len(ready) == 1 and ready[0]["wave"] == 3 and ready[0]["observed_wave_calls_mask"] == 31
            and ready[0]["dead_stamps_mask"] == 0x3fc, "unconfirmed final pair")
    credit, release = polls[0]["frame_clock"], ready[0]["frame_clock"]
    require([hp for _, hp in health[:6]] == [1, 31, 61, 56, 45, 15]
            and [hp for _, hp in changes[0][:3]] == [615, 603, 591]
            and [hp for _, hp in changes[1][:2]] == [615, 603]
            and zero <= credit == polls[1]["frame_clock"] < release < health[1][0] < removed < health[2][0]
            and health[5][0] < changes[0][1][0] == changes[1][1][0], "wrong boss release or contacts")
    expected = [(0x3c8, 1, 31, 100, health[1][0]), (0x3c8, 31, 61, 100, health[2][0])]
    result = dict(zero=zero, confirmed=credit, released=release, removed=removed, player=health, hits=changes)
    if heat_trace is None:
        require(len(health) == 6 and len(changes[0]) == 3 and len(changes[1]) == 2, "unexpected further combat")
    else:
        result["heat"] = check_twin_heat(health, changes, *heat_trace, continued=bool(retained_bosses))
        expected.append((0x3c1, 4, 24, 100, health[7][0]))
        if retained_bosses:
            before_clear = changes
            if retained_bosses == 2:
                result["clear"] = check_standing_clear(occupants, health, changes, polls[2:], events, stop)
                before_clear = {0: changes[0], 1: [point for point in changes[1] if point[0] <= health[-1][0]]}
            result["first_boss"] = check_retained_twin(
                occupants, health, before_clear, *heat_trace, result["heat"]["end"], stop)
            require(polls[2]["frame_clock"] == result["first_boss"]["retained"],
                    "first twin credited outside retained pose")
            expected.append((0x3d1, 9, 59, 100, health[9][0]))
    require([(e["kind"], e["before"], e["after"], e["maximum"], e["tick"]) for e in pickups] == expected,
            "wrong boss recovery")
    return result


def check_third_pair(controls, rosters, occupants, players, epoch, approach, stop, *, events=None):
    """Follow both MD2s through the recorded grab and wake-up. Death can precede removal."""
    cast = occupants[approach]
    require(set(cast) == {0, 1, 4, 5} and cast[4]["hp"] == cast[5]["hp"] == 148,
            "wrong third pair")
    buttons = [a["pad"][0] for a in controls if a["room"] == 0x103 and a["tick"] > approach and a["pad"][0]]
    require(buttons and set(buttons) == {32768}, "expected only Triangle after the second menu")
    require(any(a["room"] == 0x103 and a["tick"] > approach and a["pad"][7] == 255 for a in controls),
            "missing Heat input")
    allowed = set(cast) if events is None else set(cast) | {8, 9}
    changes = {4: [], 5: []}
    defeats, vitality = {}, []
    for tick in range(approach, stop + 1):
        roster, actors, player = rosters.get(tick), occupants.get(tick, {}), players.get(tick)
        require(roster and roster["status"] == 0 and roster["room_epoch"] == epoch
                and roster["count"] == len(actors) and actors.keys() <= allowed,
                "invalid third wave roster")
        require(player and player[0] in (1, 21), "unexpected third wave vitality")
        if not vitality or player[0] != vitality[-1][1]:
            vitality.append((tick, player[0]))
        if player[0] == 21:
            require(player[2:5] == [0x11baf8, 1, 8], "HP change outside the grab")
        for stamp, initial in cast.items():
            row = actors.get(stamp)
            if row is None:
                require(stamp in defeats, "third wave actor missing before knockout")
                defeats[stamp].setdefault("removed", tick)
                continue
            require(all(row[k] == initial[k] for k in ("handle", "room_epoch", "dependency", "kind", "stamp"))
                    and "removed" not in defeats.get(stamp, {}), "actor replaced or revived")
            if stamp < 2:
                require(row["hp"] == initial["hp"], "boss damaged early")
                continue
            values = changes[stamp]
            if not values or row["hp"] != values[-1]:
                values.append(row["hp"])
            if row["hp"] == 0:
                defeats.setdefault(stamp, dict(zero=tick, handle=row["handle"]))
    require(changes == {4: [148, 128, 116, 104, 99, 75, 51, 39, 27, 15, 3, 0],
                        5: [148, 124, 100, 76, 52, 28, 23, 11, 0]}, "changed MD2 damage sequence")
    require([hp for _, hp in vitality] == [1, 21, 1] and vitality[2][0] - vitality[1][0] == 102
            and defeats[5]["zero"] < vitality[1][0] < defeats[5].get("removed", stop + 1)
            < vitality[2][0] < defeats[4]["zero"], "incomplete grab or wake-up")
    require("removed" in defeats[4] or occupants[stop][4]["state"][0] == 2, "sixth enemy still active")
    return dict(defeats=defeats, vitality=vitality, hp=changes)


def check_twin_hits(history, removed):
    """Confirm the opening exchange after the last reinforcement leaves."""
    expected = {0: [618, 613, 577, 559, 541, 529, 505, 493, 481],
                1: [618, 613, 595, 577, 559, 535, 523]}
    for stamp, values in expected.items():
        changes = history[stamp]
        require([hp for _, hp in changes] == values, "different twin damage")
        require(changes[1][0] > removed, "early twin damage")
    require(history[0][1][0] == history[1][1][0], "missing shared opening hit")
    return history


def check_pressure_exchange(history, health, players, removed, stop):
    """Match the longer route relative to the last reinforcement's removal."""
    expected = {
        0: [(70, 594), (73, 582), (174, 558), (177, 546), (282, 522), (285, 510),
            (432, 505), (507, 487), (1080, 475), (1128, 463), (1211, 451), (1313, 427), (1369, 415)],
        1: [(122, 594), (125, 582), (174, 570), (230, 558), (282, 534), (285, 522),
            (334, 510), (337, 498), (432, 493), (1262, 481), (1313, 469)],
    }
    for stamp, sequence in expected.items():
        changes = history[stamp]
        require(changes and changes[0][1] == 618 and changes[0][0] < removed
                and [(t - removed, hp) for t, hp in changes[1:]] == sequence,
                "different sustained twin exchange")
    require([(t - removed, hp) for t, hp in health[2:]] == [(567, 30), (625, 16), (717, 1)]
            and all(players[t][2:5] == [0x11add8, 1, 3] for t, _ in health[2:])
            and stop >= removed + 1444, "different player damage or short recovery")
    return history


def check_boss_exit(polls, events, stop):
    """REL1000 keeps both bodies as message targets until the return jump."""
    require([p["stamp"] for p in polls] == [0, 1], "missing or repeated boss death credit")
    jumps = [e for e in events if e["event"] == "return_jump_enabled"]
    require(len(jumps) == 1 and polls[0]["frame_clock"] < polls[1]["frame_clock"]
            < jumps[0]["frame_clock"] <= stop, "invalid return jump order")
    for index, event in enumerate([*polls, jumps[0]]):
        # The script tests stamp 1 only after stamp 0 is dead.
        known = event.get("known_stamps_mask")
        require(known in ((0x3fd, 0x3ff) if index == 0 else (0x3ff,)) and event.get("six_registered") == 6
                and event.get("dead_stamps_mask") == (0x3fd if index == 0 else 0x3ff)
                and event.get("both_bosses_dead") is (None if known == 0x3fd else index != 0),
                "incomplete arena credits")
    return jumps[0]["frame_clock"]


def check_standing_clear(occupants, health, history, polls, events, stop):
    jump = check_boss_exit(polls, events, stop)
    require(health[-1][1] == 1 and all(values[0][1] == 615 and values[-1][1] == 0 and
            all(a[1] > b[1] for a, b in zip(values, values[1:])) for values in (history[0], history[1])),
            "incomplete standing boss history")
    tail = [hp for t, hp in history[1] if t > health[-1][0]]
    require(tail == [111, 99, 87, 75, 63, 51, 39, 27, 15, 3, 0], "wrong final boss exchange")
    zero = history[1][-1][0]
    retained = check_retained_pose(occupants, 1, zero, stop)
    require(health[-1][0] < zero < retained == polls[1]["frame_clock"], "second boss credit outside final pose")
    return dict(stamp=1, zero=zero, retained=retained, return_jump_enabled=jump)


def check_exit_reward(clear, credits, rosters, stop):
    """The second twin's 3D7 gives 1,000 G once after the death poll."""
    require(len(credits) == 1, "missing or repeated exit pickup")
    item = credits[0]
    t = item["tick"]
    require(clear["retained"] < t < clear["return_jump_enabled"] and
            item["kind"] == 0x3d7 and item["price"] == 1000 and item["after"] == item["before"] + 1000,
            "wrong exit pickup or order")
    require(all(rosters[i]["resources"]["save"]["money"] == item["before" if i < t else "after"]
                for i in range(clear["retained"], stop + 1)), "wrong exit wallet")
    return item


def check_boss_clear(history, removed, actors, polls, events, stop, awards):
    jump = check_boss_exit(polls, events, stop)
    kills = {}
    for stamp, poll in enumerate(polls):
        values = history[stamp]
        require(len(values) > 1 and values[0][1] == 618 and values[1][0] > removed
                and values[-1][1] == 0 and all(x[1] > y[1] for x, y in zip(values, values[1:])),
                "incomplete boss damage history")
        zero, credit = values[-1][0], poll["frame_clock"]
        require(zero <= credit and actors[stamp]["state"] == [2, 2, 6] and actors[stamp]["hp"] == 0,
                "missing arena death or final pose")
        kills[stamp] = dict(zero=zero, confirmed=credit, changes=len(values) - 1)
    require(kills[0]["zero"] < awards[2][0] < kills[1]["zero"] < awards[3][0],
            "unexpected boss drop order")
    return dict(bosses=kills, return_jump_enabled=jump)


def check_extra_pair(rosters, occupants, players, events, epoch, start, stop, money, *,
                     twin_hits=False, pressure=False, clear=False):
    """Require both room-script death polls and physical removal before accepting the boss fight."""
    require(sum((pressure, twin_hits, clear)) <= 1, "incompatible twin routes")
    late = pressure or clear
    expected_hp = ([1, 51, 30, 9, 59, 45, 31, 20, 9] if clear else
                   [1, 51, 30, 16, 1] if pressure else [1, 51, 1])
    pickups = [0x3d1, 0x3c3] + ([0x3d1, 0x3d7] if clear else [0x3c4] if twin_hits else [])
    balances = [0, 0, 500] + ([500, 1500] if clear else [700] if twin_hits else [])
    initial = occupants[start]
    require(set(initial) == {0, 1, 8, 9}, "unexpected cast at approach")
    changes = {8: [], 9: []}
    bosses = {0: [], 1: []}
    defeats, health, awards = {}, [], []
    for tick in range(start, stop + 1):
        roster, actors, player = rosters.get(tick), occupants.get(tick, {}), players.get(tick)
        require(roster and roster["room_epoch"] == epoch and roster["status"] == 0
                and roster["count"] == len(actors) and actors.keys() <= initial.keys()
                and player and player[0] in expected_hp, "incomplete extra wave")
        if not health or health[-1][1] != player[0]:
            health.append((tick, player[0]))
        resources = roster["resources"]
        kind = resources["last_award_kind"]
        if kind != 0xffff:
            awards.append((tick, kind))
        require(len(awards) < len(balances) and resources["save"]["money"] == money + balances[len(awards)],
                "wrong extra-wave wallet")
        for stamp, base in initial.items():
            row = actors.get(stamp)
            if row is None:
                require(stamp in defeats, "actor vanished before defeat")
                defeats[stamp].setdefault("removed", tick)
                continue
            require(all(row[k] == base[k] for k in ("handle", "stamp", "room_epoch", "dependency", "kind"))
                    and "removed" not in defeats.get(stamp, {}), "changed or reappearing actor")
            if stamp < 2:
                if twin_hits or late:
                    require(row["kind"] == 0x204 and row["dependency"] == 0x214 + stamp,
                            "unexpected twin identity")
                    if not bosses[stamp] or bosses[stamp][-1][1] != row["hp"]:
                        bosses[stamp].append((tick, row["hp"]))
                else:
                    require(row["hp"] == 618, "unexpected boss damage")
                continue
            values = changes[stamp]
            if not values or row["hp"] != values[-1]:
                values.append(row["hp"])
            if not row["hp"]:
                defeats.setdefault(stamp, dict(zero=tick, handle=row["handle"]))
    require(changes == {
        8: [322, 298, 286, 262, 250, 238, 226, 214, 202, 190, 178, 166, 154, 142, 130, 118,
            106, 82, 58, 46, 34, 22, 10, 0],
        9: [322, 298, 286, 262, 250, 226, 202, 190, 178, 154, 130, 118] +
           ([94, 82, 70, 58, 46, 34, 22, 0] if late else [106, 94, 70, 58, 46, 34, 22, 10, 0])
    }, "different extra pair damage")
    require([v for _, v in health] == expected_hp and [k for _, k in awards] == pickups
            and awards[0][0] == health[1][0], "wrong pickup or damage")
    if clear:
        require(awards[2][0] == health[4][0] and all(players[t][2:5] == [0x11add8, 1, 3]
                for t, _ in health[2:4] + health[5:]), "wrong recovery or damage source")
    if not late:
        require(health[2][0] - health[1][0] == 84 and players[health[2][0]][2:5] == [0x11c348, 1, 10],
                "wrong damage after healing")
    require(all(e["room_epoch"] == epoch and start < e["frame_clock"] <= stop for e in events),
            "invalid extra wave events")
    polls = [e for e in events if e["event"] == "dead_poll" and e["dead"]]
    ready = [e for e in events if e["event"] == "boss_ready"]
    boss_polls = polls[2:] if clear else []
    if clear:
        polls = polls[:2]
    require([e["stamp"] for e in polls] == [8, 9] and len(ready) == 1 and ready[0]["wave"] == 3
            and ready[0]["observed_wave_calls_mask"] == 31 and ready[0]["dead_stamps_mask"] == 0x3fc,
            "missing extra pair credits or boss release")
    for e in polls:
        hit = defeats[e["stamp"]]
        hit["confirmed"] = e["frame_clock"]
        require("removed" in hit and hit["zero"] <= hit["confirmed"] < hit["removed"],
                "extra opponent not confirmed and removed")
    require(defeats[8]["confirmed"] < awards[0][0] < defeats[8]["removed"] < defeats[9]["zero"]
            and defeats[9]["confirmed"] < ready[0]["frame_clock"]
            and (defeats[9]["removed"] < awards[1][0] if late
                 else ready[0]["frame_clock"] < awards[1][0] < defeats[9]["removed"])
            and set(occupants[stop]) == {0, 1}
            and all(occupants[stop][s]["state"][:2] != [0, 0x7d] for s in (0, 1)),
            "boss encounter not reached")
    result = dict(defeats=defeats, vitality=health, awards=awards, boss_ready=ready[0]["frame_clock"],
                  money=money + balances[-1])
    if clear:
        result["clear"] = check_boss_clear(bosses, defeats[9]["removed"], occupants[stop],
                                           boss_polls, events, stop, awards)
    if pressure:
        result["pressure"] = check_pressure_exchange(bosses, health, players, defeats[9]["removed"], stop)
        require(ready[0]["frame_clock"] < defeats[9]["removed"] and awards[1][0] < bosses[0][1][0],
                "wrong pickup timing after boss release")
    if twin_hits:
        result["twin_hits"] = check_twin_hits(bosses, defeats[9]["removed"])
        require(bosses[0][4][0] < awards[2][0] < bosses[0][5][0], "unexpected 200 G pickup timing")
    return result


def check_arena_six(samples, selections, rosters, occupants, players, epoch, stop, *, events=None):
    require(len(selections) == 2, "unexpected roulette count")
    approach = next((t for t in range(selections[1]["tick"] + 1, stop)
                     if all(occupants.get(t, {}).get(i, {}).get("state", [])[:2] == [0, 6]
                            for i in (4, 5))), None)
    require(approach and all(p[0] == 1 for t, p in players.items() if t <= approach),
            "missing approach or wrong initial HP")
    first = check_arena_wave([s for s in samples if s["tick"] <= approach], selections,
                             rosters, occupants, epoch, approach, paired=True)
    third = check_third_pair(samples, rosters, occupants, players, epoch, approach, stop, events=events)
    result = dict(confirmed=first["confirmed"], approach=approach,
                  defeats={**first["defeats"], **third["defeats"]}, vitality=third["vitality"])
    if events is not None:
        result["balcony"] = check_reinforcements(events, occupants, epoch, stop, result["defeats"])
    return result


def check_return_fight(states, rosters, actors, controls, home, stop, epoch, money, *, items=None, cards=None):
    """Follow the double contact, recovery or the defeat and first keycard."""
    kinds = {0: 0x203, 5: 0x202, 9: 0x227, 12: 0x200, 13: 0x203, 15: 0x200}
    expected = {0: [74], 9: [322], 13: [74, 50, 38, 26, 14, 2, 0],
                12: [74, 50, 38, 26, 14, 2, 0], 5: [74, 62, 50, 38], 15: [74, 50, 38]}
    retired, pickup, hurt, key = {12, 13}, None, None, None
    if cards is not None:
        require(items and len(items) == 3 and items[-1][0] == b"QA_ITEM_AWARD",
                "missing street keycard award")
        key = items[-1][1]
        require(key == dict(room=0x101, tick=key["tick"], kind=0x3e3, money=money, bank=0, program=0xd3),
                "wrong keycard or balance")
        items = items[:2]
    if items is not None:
        require(len(items) == 2 and [tag for tag, _ in items] == [b"QA_ITEM_RECOVERY", b"QA_ITEM_AWARD"],
                "wrong street item sequence")
        recovery, award = (row for _, row in items)
        pickup = recovery["tick"]
        require(recovery == dict(room=0x101, tick=pickup, kind=0x3c8, before=1, after=31, maximum=100)
                and award == dict(room=0x101, tick=pickup, kind=0x3c8, money=money, bank=0, program=0xd2)
                and home < pickup < stop, "wrong street recovery or reward")
        expected[5] = expected[15] = [74, 62, 50, 38, 26, 14, 2, 0]
        expected[9] = [322, 310, 298]
        retired.update((5, 15))
        if cards is not None:
            expected[9] += [274, 250, 238, 226, 214, 190, 178, 166, 154, 142, 130, 118, 106,
                            82, 58, 46, 34, 10, 0]
            retired.add(9)
    require(controls and home < controls[0]["tick"] < stop, "missing street controls")
    start = controls[0]["tick"]
    require(len(controls) == stop - start, "incomplete street controls")
    handles, removed, hits = {}, {}, defaultdict(list)
    first = states[home]["player"][1]
    for t in range(home, stop + 1):
        state, roster, cast = states.get(t), rosters.get(t), actors.get(t)
        health = 31 if pickup is not None and t >= pickup else 1
        if cards is not None:
            require(cards.get(t) == dict(tick=t, continue_count=0, retry_ready=0,
                                         key_cards=int(t >= key["tick"])), "street keycard count or retry changed")
            if state and state["player"][0] == 11 and hurt is None:
                hurt = t
            if hurt is not None:
                health = 11
            item = 0x3c8 if t == pickup else 0x3e3 if t == key["tick"] else 0xffff
            require(roster and roster["resources"].get("last_award_kind") == item, "wrong street award frame")
        require(state and state["room"] == 0x101 and state["state"] == 4 and not state["phase"]
                and state["frontier"] == "00000000" and state["player"][:2] == [health, first + t - home],
                "street control interrupted")
        if start <= t < stop:
            pad = controls[t - start]
            require((pad["tick"], pad["scene"], pad["room"], pad["move"], pad["offset"], pad["hp"]) ==
                    (t, state["scene"], 0x101, state["player"][1], 0, health), "wrong street input frame")
        require(cast and roster and roster["room"] == 0x101 and roster["room_epoch"] == epoch
                and roster["status"] == 0 and roster["count"] == len(cast)
                and roster["resources"]["save"]["money"] == money, "street roster or wallet changed")
        missing = kinds.keys() - removed.keys() - cast.keys()
        for stamp in missing:
            require(stamp in retired and hits[stamp] and hits[stamp][-1][1] == 0
                    and actors[t - 1][stamp]["state"] == [2, 2, 4], "early street retirement")
            removed[stamp] = t
        require(cast.keys() == kinds.keys() - removed.keys(), "unexpected street actor")
        for stamp, row in cast.items():
            handle = row["handle"]
            require(row["room"] == 0x101 and row["room_epoch"] == epoch and row["stamp"] == stamp
                    and row["kind"] == 0x202 and row["dependency"] == kinds[stamp]
                    and handle > 0 and handles.setdefault(stamp, handle) == handle, "street actor changed")
            history = hits[stamp]
            if not history or row["hp"] != history[-1][1]:
                require(not history or t > start, "street damage before controls")
                history.append((t, row["hp"]))
    require(len(set(handles.values())) == len(kinds) and removed.keys() == retired
            and {stamp: [hp for _, hp in track] for stamp, track in hits.items()} == expected,
            "wrong street damage or retirement")
    require(hits[13][-1][0] < removed[13] < hits[12][-1][0] < removed[12] < hits[5][1][0],
            "wrong street hit order")
    result = dict(first_input=start, inputs=len(controls), hits=dict(hits), removed=removed, last_tick=stop)
    if pickup is None:
        require(hits[5][-1][0] == hits[15][1][0] < hits[15][-1][0] < stop,
                "street double contact changed")
        result["double_contact"] = hits[15][1][0]
    else:
        require(hits[5][-1][0] < removed[5] < hits[15][1][0] < hits[15][-1][0] < removed[15]
                < pickup < hits[9][1][0] < hits[9][2][0] < stop, "wrong street pickup or attack order")
        result.update(recovery=recovery, award=award)
        if cards is not None:
            require(hurt and hits[9][4][0] < hurt < hits[9][5][0] and
                    hits[9][-1][0] < key["tick"] < removed[9] <= stop,
                    "wrong carrier hit, drop or retirement order")
            result.update(hurt=hurt, keycard=key)
    return result


def check_arena_return(states, rosters, waits, controls, start, stop, epoch, clear, *, actors101=None, items101=None, cards101=None):
    """Check the two room transfers after REL1000 and the physical Continue selection."""
    require(list(states) == list(range(start, stop + 1)) and clear["return_jump_enabled"] < start,
            "missing or premature exit")
    phases = []
    for t, row in states.items():
        phase = row["room"], row["state"]
        require(not row["phase"] and row["frontier"] == "00000000", "incomplete return frame")
        if not phases or phases[-1][1:] != phase:
            phases.append((t, *phase))
        if phase[1] == 4:
            # The actor and wallet are absent during room teardown.
            roster = rosters.get(t)
            require(phase[0] in (0x102, 0x101) and roster and roster["room"] == phase[0]
                    and roster["room_epoch"] == epoch + 0x103 - phase[0] and roster["status"] == 0
                    and (roster["count"] == 9 if phase[0] == 0x102 else actors101 is not None or roster["count"] == 6)
                    and roster["resources"]["save"]["money"] == clear["reward"]["after"]
                    and ((phase[0] == 0x101 and items101 is not None) or row["player"][0] == 1),
                    "wrong return roster, balance or HP")
    require([p[1:] for p in phases] == [(0x103, 5), (0x102, 3), (0x102, 4),
                                        (0x102, 5), (0x101, 3), (0x101, 4)], "wrong return sequence")
    street, depart, home = [phases[i][0] for i in (2, 3, 5)]
    fight = None
    if actors101 is not None:
        split = next((i for i, pad in enumerate(controls) if pad["room"] == 0x101), len(controls))
        fight = check_return_fight(states, rosters, actors101, controls[split:], home, stop, epoch + 2,
                                   clear["reward"]["after"], items=items101, cards=cards101)
        controls = controls[:split]
    for tick in ((street, home, stop - 1) if fight is None else (street, home)):
        require(tick + 1 <= stop and states[tick + 1]["player"][1:4] ==
                [states[tick]["player"][1] + 1, 0x10be18, 0], "control did not resume")
    require(home < stop and controls and all(street < r["tick"] < depart and r["room"] == 0x102 for r in controls),
            "return input outside street")
    move = controls[-1]["move"]
    menu = [s for s in controls if s["move"] == move]
    # The last physical Cross remains held until the transition.
    presses = [(i, 8192) for i in (0, 4, 8, 12)] + [(371, 2)] + [(i, 4096) for i in range(381, 401)]
    require(len(menu) == 401 and all((r["offset"], r["tick"]) == (i, depart - 401 + i)
                                   for i, r in enumerate(menu))
            and [(i, a["pad"][0]) for i, a in enumerate(menu) if a["pad"][0]] == presses,
            "wrong physical Continue sequence")
    require(len(waits) == 26, "missing sound exit waits")
    for i, exit_tick in enumerate((start, depart)):
        segment = waits[13 * i:13 * i + 13]
        require(all((r["tick"], r["room"], r["next_room"], r["accepted"]) ==
                    (exit_tick + 2 + j, 0x103 - i, 0x102 - i, 1) for j, r in enumerate(segment))
                and [r["raw_ready"] for r in segment] == [0] * 12 + [1], "wrong sound release order")
    result = dict(phases=phases, menu_move=move, menu_rows=len(menu), sound_waits=len(waits),
                  active_r101_ticks=stop - home, hp=states[stop]["player"][0])
    if fight is not None:
        result["street"] = fight
    return result


def verify(folder, *, require_first_defeat=False, r102_order=None, r102_gate=False, r102_escape=False, r102_air=False,
           r102_standing=False, r102_guard=False, r102_armed=False, r102_stun=False,
           r103_entry=False, r103_first_wave=False, r103_two_pairs=False, r103_six=False, r103_balcony=False,
           r103_eight=False, r103_twin_hits=False, r103_pressure=False, r103_clear=False, r103_standing_wave=0,
           r103_standing_hits=False, r103_standing_heat=False, r103_first_boss=False, r103_standing_clear=False,
           r103_standing_return=False, r101_street_pair=False, r101_street_recovery=False,
           r101_street_keycard=False):
    require(sum((r101_street_pair, r101_street_recovery, r101_street_keycard)) <= 1, "conflicting street fights")
    street_fight = r101_street_pair or r101_street_recovery or r101_street_keycard
    r103_standing_return = r103_standing_return or street_fight
    r103_standing_clear = r103_standing_clear or r103_standing_return
    retained_bosses = 2 if r103_standing_clear else int(r103_first_boss)
    if retained_bosses:
        r103_standing_heat = True
    if r103_standing_heat:
        require(not r103_standing_wave, "redundant arena profile")
        r103_standing_wave = 8
    if r103_standing_hits:
        require(not r103_standing_wave, "redundant arena profile")
        r103_standing_wave = 6
    eighth = r103_standing_wave == 8
    seventh = r103_standing_wave == 7 or eighth
    if seventh:
        # The seventh removal uses the same six original enemies and a new handle.
        r103_standing_hits = True
        r103_standing_wave = 6
    require(r103_standing_wave in (0, 2, 4, 6), "invalid standing wave")
    if r103_standing_wave:
        require(not r102_standing, "redundant street profile")
        r102_standing = 7
    profiles = (r103_first_wave, r103_two_pairs, r103_six, r103_balcony, r103_eight, r103_twin_hits,
                r103_pressure, r103_clear, bool(r103_standing_wave))
    r103_eight = r103_eight or r103_twin_hits or r103_pressure or r103_clear
    r103_balcony = r103_balcony or r103_eight
    r103_six = r103_six or r103_balcony
    standing_six = r103_standing_wave == 6
    events = [] if r103_balcony or standing_six else None
    pickups, credits = [], []
    require(sum(profiles) <= 1, "select one arena battle profile")
    battle = any(profiles)
    if battle:
        r103_entry = True
    standing_entry = r103_entry and r102_standing == 7
    if standing_entry:
        require(not battle or r103_standing_wave, "wrong battle for standing route")
    elif r103_entry:
        r102_gate = True
    if r102_armed or r102_stun:
        require(not (r102_armed and r102_stun) and not r102_guard and not r102_standing, "select one R102 profile")
        r102_standing = 6
    if r102_guard:
        require(not r102_standing, "select one R102 profile")
        r102_standing = 5
    if r102_standing is True:
        r102_standing = 3
    transformed = r102_escape or r102_air or r102_standing
    if transformed:
        require(not (require_first_defeat or r102_order or r102_gate) and
                sum((r102_escape, r102_air, bool(r102_standing))) == 1, "select one R102 profile")
    if r102_gate:
        require(not require_first_defeat and not r102_order, "select one R102 profile")
        r102_order = [11, 16, 2, 8, 3, 23]
    launch = folder / "launch.json"
    result = folder / "verification.json"
    l = json.loads(launch.read_bytes())
    v = json.loads(result.read_bytes())
    term, inputs = v["terminal"], v["room_inputs"]
    require((term["room"] == "0101") == r103_standing_return and
            (term["room"] in ("0101", "0103")) == r103_entry, "missing or incorrect arena profile")
    onward = term["room"] == "0102" or r103_entry
    start, stop = inputs["first"]["tick"], term["ticks"]
    cmd = l["command"]
    require(v["status"] == "observed" and not v["timed_out"] and v["cleanup_complete"]
            and v["input_identity_unchanged"] and v["absent_card_remained_absent"]
            and v["strict_prefix_matched"] and v["selected_prefix_matched"]
            and not l["game_over_retry"] and not inputs["missing" if onward else "missing_before_last"], "incomplete New Game")
    require(Path(cmd[3]).name == "absent-card" and Path(cmd[3]).parent.resolve() == folder.resolve()
            and not Path(cmd[3]).exists() and int(cmd[4]) == stop and cmd[5] == "--pad-tape"
            and Path(cmd[6]).resolve() == (folder / "pad-tape.csv").resolve()
            and [s for s in cmd[5:] if s.startswith("--")] == [
                "--pad-tape", "--after-victory-frames", "--observe-enemies", "--observe-r102-room"],
            "unexpected replay arguments")
    require(v["launch_sha256"] == sha(launch) and v["stdout_sha256"] == sha(folder / "stdout.log")
            and term == json.loads((folder / "stdout.log").read_bytes())
            and l["tape_sha256"] == sha(folder / "pad-tape.csv"), "mismatched replay files")
    receipt = Path(l["receipt"])
    require(sha(receipt) == l["receipt_sha256"], "mismatched CPU receipt")
    proof = json.loads(receipt.read_bytes())
    require(proof["target"] == "startup-cpu-qa" and proof["returncode"] == 0
            and sha(Path(cmd[0])) == proof["executable_sha256"] == l["executable_sha256"],
            "mismatched CPU executable")
    transfer = onward or term["room"] == "0002"
    require(term["frontier"] == "00000000" and term["room"] == term["next_room"] in ("0105", "0002", "0102", "0103", "0101")
            and term["game_state"] == 4 and start < stop, "incomplete replay")
    samples, menu = [], []
    end = stop
    stage = (0x105, 4)
    next_stage = {(0x105, 4): (0x105, 5), (0x105, 5): (2, 3), (2, 3): (2, 4)}
    if onward:
        next_stage.update({(2, 4): (2, 5), (2, 5): (0x102, 3), (0x102, 3): (0x102, 4)})
    last_street, arena = stop, None
    rosters103, actors103, selections, players103 = {}, defaultdict(dict), [], {}
    if r103_entry:
        next_stage.update({(0x102, 4): (0x102, 5), (0x102, 5): (0x103, 3), (0x103, 3): (0x103, 4)})
    arrival, walk, last_transition = None, None, None
    destination_money = None
    trace = hashlib.sha256()
    ticks, rosters, rows = {}, {}, defaultdict(dict)
    room102, roster102, rows102 = {}, {}, defaultdict(dict)
    street_hp = [] if r102_air or r102_standing in (5, 6, 7) else None
    spawned, created, gate_events = [], [], []
    pads, offset = 0, 0
    returning, tail_rosters, waits = {}, {}, []
    actors101 = defaultdict(dict) if street_fight else None
    items101 = [] if r101_street_recovery or r101_street_keycard else None
    cards101 = {} if r101_street_keycard else None
    with (folder / "stderr.log").open("rb") as stream:
        for line in stream:
            trace.update(line)
            tag, _, payload = line.partition(b" ")
            if returning:
                if cards101 is not None and tag == b"QA_REPLAY_RESOURCES":
                    row = json.loads(payload)
                    require(row["tick"] not in cards101, "duplicate street inventory")
                    cards101[row["tick"]] = row
                elif items101 is not None and tag in (b"QA_ITEM_RECOVERY", b"QA_ITEM_AWARD"):
                    items101.append((tag, json.loads(payload)))
                elif actors101 is not None and tag == b"NATIVE_ENEMY_STATE":
                    row = json.loads(payload)
                    if row["room"] == 0x101:
                        cast = actors101[row["tick"]]
                        require(row["stamp"] not in cast, "duplicate street actor")
                        cast[row["stamp"]] = row
                elif tag == b"QA_ROOM_PAD_STATE":
                    samples.append(json.loads(payload))
                elif tag == b"QA_SOUND_EXIT_WAIT":
                    waits.append(json.loads(payload))
                elif tag in (b"QA_NATIVE_STATE", b"NATIVE_ENEMY_ROSTER"):
                    row = json.loads(payload)
                    group = returning if tag == b"QA_NATIVE_STATE" else tail_rosters
                    require(row["tick"] not in group, "duplicate return frame")
                    group[row["tick"]] = row
                continue
            if standing_six and tag in (b"QA_ITEM_RECOVERY", b"QA_ITEM_CREDIT"):
                item = json.loads(payload)
                if item["room"] == 0x103:
                    (pickups if tag == b"QA_ITEM_RECOVERY" else credits).append(item)
                continue
            if events is not None and tag == b"QA_R103_WAVE_TRACE":
                events.append(json.loads(payload))
                continue
            if battle and tag == b"QA_R103_ROULETTE":
                prompt = json.loads(payload)
                if prompt["command"] >= 0:
                    selections.append(prompt)
                continue
            if (r102_gate or r102_standing == 7) and tag == b"QA_R102_GATE_TRACE":
                gate_events.append(json.loads(payload))
                continue
            if tag in (b"QA_TRANSFORM_REQUEST", b"QA_TRANSFORM_FACTORY_RETURN"):
                (spawned if tag == b"QA_TRANSFORM_REQUEST" else created).append(json.loads(payload))
                continue
            if (require_first_defeat or r102_order or transformed) and tag in (b"QA_R102_ROOM_POST", b"NATIVE_ENEMY_ROSTER", b"NATIVE_ENEMY_STATE"):
                row = json.loads(payload)
                if row["room"] == 0x102:
                    t = row["tick"]
                    if tag == b"NATIVE_ENEMY_STATE":
                        require(row["handle"] not in rows102[t], "duplicate R102 actor")
                        rows102[t][row["handle"]] = row
                    else:
                        group = room102 if tag == b"QA_R102_ROOM_POST" else roster102
                        require(t not in group, "duplicate R102 frame")
                        group[t] = row
            if tag == b"QA_ROOM_MENU":
                menu.append(json.loads(payload))
            if tag not in (b"QA_NATIVE_STATE", b"NATIVE_ENEMY_ROSTER", b"NATIVE_ENEMY_STATE",
                           b"QA_ROOM_PAD_STATE"):
                continue
            a = json.loads(payload)
            t = a["tick"]
            if t < start:
                continue
            require(t <= stop, "unexpected tick")
            if tag == b"QA_ROOM_PAD_STATE":
                samples.append(a)
            if transfer and end == stop and tag == b"QA_NATIVE_STATE" and a["state"] == 5:
                require(samples and samples[-1]["tick"] == t - 1 and a["room"] == 0x105, "unverified exit")
                # Enemy rows precede the post-update state for this first
                # teardown tick. Exclude it from the active battle interval.
                rows.pop(t, None)
                rosters.pop(t, None)
                end = last_transition = t - 1
            if r103_entry and a.get("room") == 0x103 and (battle or arena is None or t == arena):
                if tag == b"NATIVE_ENEMY_ROSTER":
                    require(t not in rosters103, "duplicate arena roster")
                    rosters103[t] = a
                if tag == b"NATIVE_ENEMY_STATE":
                    require(a["stamp"] not in actors103[t], "duplicate arena actor")
                    actors103[t][a["stamp"]] = a
            if t > end:
                # During teardown the old player storage disappears. Only
                # the active states before and after must retain live HP.
                if tag == b"QA_ROOM_PAD_STATE":
                    require(onward and (stage in ((2, 4), (0x102, 4)) or (battle and stage == (0x103, 4)))
                            and stage[0] == a["room"],
                            "input outside the active room")
                if tag == b"NATIVE_ENEMY_ROSTER" and t == stop:
                    destination_money = a["resources"]["save"]["money"]
                if tag == b"QA_NATIVE_STATE":
                    phase = (a["room"], a["state"])
                    require(t == last_transition + 1 and a["frontier"] == "00000000" and not a["phase"],
                            "incomplete transition")
                    if r103_standing_return and phase == (0x103, 5):
                        require(stage == (0x103, 4), "exit before arena")
                        returning[t] = a
                        # The teardown roster is published before the state change.
                        actors103.pop(t, None)
                        rosters103.pop(t, None)
                        destination_money = rosters103[t - 1]["resources"]["save"]["money"]
                        continue
                    if phase != stage:
                        require(next_stage.get(stage) == phase, "unexpected transition order")
                        stage = phase
                    require(phase != (0x105, 4), "missing live R105 controls")
                    last_transition = t
                    if phase == (2, 4):
                        require(a["player"][0] == ticks[end]["player"][0], "HP changed on arrival")
                        arrival = arrival or t
                    if phase == (0x102, 4):
                        hp = a["player"][0]
                        if street_hp is not None:
                            if not street_hp or street_hp[-1][1] != hp:
                                street_hp.append([t, hp])
                        else:
                            require(hp == ticks[end]["player"][0], "R102 vitality changed")
                        walk = walk or t
                    if phase == (0x102, 5) and last_street == stop:
                        last_street = t - 1
                    if phase == (0x103, 4):
                        if r103_six or standing_six:
                            players103[t] = a["player"]
                        if not (r103_six or standing_six) or not arena:
                            check_arrival_hp(street_hp, ticks[end]["player"][0], a["player"][0], standing_entry)
                        arena = arena or t
                continue
            require(a["room"] == 0x105, "unexpected room")
            if tag == b"QA_ROOM_PAD_STATE":
                if not a["offset"]:
                    pads += 1
                    offset = 0
                require(pads and a["move"] == inputs["first"]["move"] + pads - 1
                        and a["offset"] == offset and a["hp"] > 0, "pad gap or player death")
                offset += 1
            elif tag == b"NATIVE_ENEMY_STATE":
                require(a["handle"] not in rows[t], "duplicate actor")
                rows[t][a["handle"]] = a
            elif tag == b"NATIVE_ENEMY_ROSTER":
                require(t not in rosters and a["status"] == 0, "missing roster")
                rosters[t] = a
            else:
                require(t not in ticks and a["state"] == 4 and a["player"][0] > 0
                        and not a["phase"] and a["frontier"] == "00000000",
                        "death or incomplete player frame")
                ticks[t] = a
    consumed = check_pads(folder, inputs, samples, transfer, arena=battle, street=street_fight)
    if r103_standing_return:
        require(returning and v["sound_exit_waits"] == dict(status="extended", matched=66, extra=26, observed=92),
                "missing arena return or extended sound schedule")
        # Validate all physical input first. The battle profile ends on
        # the last live R103 frame, before the second visit to R102.
        stop = next(iter(returning)) - 1
        return_controls = [s for s in samples if s["tick"] > stop]
        exits = [e["frame_clock"] for e in events if e["event"] == "return_jump_enabled"]
        require(len(exits) == 1 and exits[0] < stop, "missing exit before return")
        door = [s for s in samples if exits[0] < s["tick"] <= stop]
        require(door and all(s["room"] == 0x103 for s in door)
                and [(s["tick"], s["pad"][0]) for s in door if s["pad"][0]] ==
                [(t, 8192) for t in range(stop - 31, stop, 4)], "missing door interaction")
        samples = [s for s in samples if s["tick"] <= exits[0]]
    require(trace.hexdigest() == v["stderr_sha256"] and 0 < pads <= consumed,
            "trace or pad mismatch")
    require(list(ticks) == list(range(start, end + 1)) and ticks.keys() == rosters.keys() == rows.keys(),
            "missing timeline")
    expected = {0: 0x200, 1: 0x203, 2: 0x227, 3: 0x20a, 5: 0x20a, 6: 0x203,
                7: 0x200, 8: 0x202, 255: 0x220}
    actors = {}
    epoch = rosters[start]["room_epoch"]
    wallet = []
    for t, roster in rosters.items():
        require(roster["count"] == len(rows[t]) and roster["room_epoch"] == epoch, "truncated roster")
        cash = roster["resources"]["save"]["money"]
        if not wallet or cash != wallet[-1][1]:
            wallet.append((t, cash))
        for handle, a in rows[t].items():
            require(a["room_epoch"] == epoch, "unexpected room generation")
            stamp, hp = a["stamp"], a["hp"]
            if stamp == 63 and a["kind"] == a["dependency"] == 0x2ad and not hp:
                continue
            require(expected.get(stamp) == a["dependency"] and a["kind"] == (0x220 if stamp == 255 else 0x202),
                    f"unexpected actor {stamp} at {t}")
            rec = actors.setdefault(stamp, dict(handle=handle, first=t, initial=hp, last=t - 1, zero=None))
            require(rec["handle"] == handle and t == rec["last"] + 1 and rec["initial"] > 0
                    and (not rec["zero"] or hp == 0), "actor replaced, revived or missing")
            rec["last"] = t
            if hp == 0 and not rec["zero"]:
                rec["zero"] = t
    require(actors.keys() == expected.keys() and all(a["zero"] and a["last"] < end for a in actors.values()),
            "unfinished encounter")
    parent = actors[3]["handle"]
    requests = [a for a in spawned if a["parent"] == parent]
    returns = [a for a in created if a["parent"] == parent]
    require(len(requests) == len(returns) == 1 and requests[0]["dependency"] == requests[0]["resource"] == 0x220
            and requests[0]["flags"] == 0x02000000 and returns[0]["status"] == 0
            and returns[0]["frontier"] == "00000000", "unverified transformation")
    require(len(wallet) >= 2 and wallet[-1][0] > actors[255]["last"]
            and wallet[-1][1] - wallet[-2][1] == 2000, "missing currency increase after removal")
    if transfer:
        gain = (2700 if r102_standing == 7 else 2400 if r102_standing == 6 else 400 if r102_standing
                else 1500 if r103_clear else 700 if r103_twin_hits else 500 if r103_eight else 0)
        if r103_standing_clear:
            gain += 1000
        require(arrival and last_transition == stop and destination_money == wallet[-1][1] + gain
                and (onward or pads == consumed), "missing R002 arrival, money or controls")
    if onward:
        require(walk, "missing R102 arrival")
        check_continue(menu, samples, arrival, walk)
    escape = defeat = credited = None
    if transformed:
        require(walk and walk in room102 and (term['room'] == '0102' or standing_entry), 'missing R102 entry')
        trace_args = room102, roster102, rows102, walk, last_street, spawned, created
        escape = (standing_counter(*trace_args, count=r102_standing, player_hp=street_hp, guard=r102_guard) if r102_standing
                  else escape_counter(*trace_args, street_hp))
        if r102_armed or r102_stun:
            check = exchanged_guard if r102_armed else exchanged_stun
            escape["exchanged"] = check(rows102, escape["activation"]["pickup"], last_street)
    if r102_standing == 7:
        credited = [escape[k] for k in ("first", "parent", "third", "fourth", "fifth", "sixth", "seventh")]
    if r102_order:
        require(walk and walk in room102, "missing R102 entry for battle")
        credited = credited_defeats(room102, roster102, rows102, walk, last_street, r102_order)
    if require_first_defeat:
        require(walk and walk in room102, "missing R102 entry for battle")
        defeat = first_defeat(room102, roster102, rows102, walk, stop)
    gate = None
    if r102_gate or r102_standing == 7:
        gate = check_street_gate(gate_events, room102, rows102, samples, credited, last_street,
                                 transformed=r102_standing == 7)
    entry = wave = None
    if r103_entry:
        require(arena and arena in rosters103, "missing R103 arrival")
        epoch = room102[walk]["epoch"]
        entry = check_arena_entry([a for a in samples if a["room"] != 0x103], gate, last_street,
                                  arena, epoch, rosters103[arena], list(actors103[arena].values()))
        if r103_eight:
            cut = next((t for t, cast in actors103.items() if set(cast) == {0, 1, 8, 9}
                        and all(cast[i]["state"][:2] == [0, 6] for i in (8, 9))), None)
            require(cut and cut < stop, "missing paired approach")
            wave = check_arena_six([a for a in samples if a["tick"] <= cut], selections, rosters103,
                                   {t: rows for t, rows in actors103.items() if t <= cut}, players103,
                                   epoch + 1, cut, events=[e for e in events if e["frame_clock"] <= cut])
            wave["extra_pair"] = check_extra_pair(rosters103, actors103, players103,
                                                   [e for e in events if e["frame_clock"] > cut],
                                                   epoch + 1, cut, stop, wallet[-1][1], twin_hits=r103_twin_hits,
                                                   pressure=r103_pressure, clear=r103_clear)
        elif r103_six:
            wave = check_arena_six(samples, selections, rosters103, actors103, players103, epoch + 1, stop, events=events)
        elif battle:
            wave = check_arena_wave(samples, selections, rosters103, actors103, epoch + 1, stop,
                                    paired=r103_two_pairs, standing=r103_standing_wave, retained_bosses=retained_bosses)
            if standing_six:
                cut = stop
                if r103_standing_hits:
                    cut = next((t for t, cast in actors103.items() if set(cast) == {0, 1, 8, 9}
                                and all(cast[i]["state"][:2] == [0, 6] for i in (8, 9))), None)
                    require(cut and cut < stop, "missing standing route approach")
                    finish = stop
                    if eighth:
                        finish = next((t for t, group in actors103.items() if t > cut
                                       and group.get(8, {}).get("hp") == 190), None)
                        require(finish and finish < stop, "missing seventh removal follow-up")
                        wave["twins"] = check_standing_twins(
                            actors103, players103, epoch + 1, [e for e in events if e["frame_clock"] > cut],
                            [item for item in pickups if item["tick"] > cut], finish, stop,
                            heat_trace=(rosters103, samples) if r103_standing_heat else None,
                            retained_bosses=retained_bosses)
                        if r103_standing_clear:
                            clear = wave["twins"]["clear"]
                            clear["reward"] = check_exit_reward(clear, credits, rosters103, stop)
                            if r103_standing_return:
                                wave["return"] = check_arena_return(returning, tail_rosters, waits, return_controls,
                                                                    stop + 1, term["ticks"], epoch + 1, clear,
                                                                    actors101=actors101, items101=items101, cards101=cards101)
                        pickups = [item for item in pickups if item["tick"] <= cut]
                    wave["exchange"] = check_reinforcement_hits(actors103, players103, epoch + 1, cut, finish,
                                                                seventh=seventh)
                wave["balcony"] = check_reinforcements(
                    [e for e in events if e["frame_clock"] <= cut],
                    {t: rows for t, rows in actors103.items() if t <= cut},
                    epoch + 1, cut, wave["defeats"], standing=True)
                wave["recovery"] = check_standing_recovery(
                    {t: player for t, player in players103.items() if t <= cut}, pickups, wave)
    return dict(scope="CPU combat replay", r103_entry=entry, r102_escape=escape if r102_escape else None,
                r102_air=escape if r102_air else None, r102_standing=escape if r102_standing else None,
                r103_standing_wave=wave if r103_standing_wave else None,
                r103_first_wave=wave if r103_first_wave else None,
                r103_two_pairs=wave if r103_two_pairs else None,
                r103_six=wave if r103_six else None, r102_gate=gate, verification=sha(result), arrival_r002=arrival, first_r102_defeat=defeat, r102_defeats=credited,
                trace=trace.hexdigest(), pad=l["tape_sha256"], moves=consumed, unused_moves=inputs["planned"] - consumed,
                arrival_r102=walk, r102_samples=sum(a["room"] == 0x102 for a in samples),
                actors=actors, money=wallet,
                last_tick=term["ticks"], hp=ticks[end]["player"][0],
                frames_after_removal=end - max(a["last"] for a in actors.values()))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--r102-stun", action="store_true",
                       help="require the exchanged kick counter, two kick pairs, stun and recovery")
    group.add_argument("--r102-armed", action="store_true",
                       help="require six removals, the 2000 G pickup and the exchanged opponent's two counters and parry")
    group.add_argument("--r102-guard", action="store_true",
                       help="continue past five removals and healing through the EM20 guard and evasion")
    group.add_argument("--r102-standing", nargs="?", type=int, choices=(3, 4, 5, 6, 7), const=3,
                       help="require the standing transformation, three to seven removals, pickups and the gate after seven")
    group.add_argument("--r102-air", action="store_true",
                       help="require the fall transformation, air counter and the second long strike")
    group.add_argument("--r102-escape", action="store_true",
                       help="require the stamp 16 transformation and its live counter adjustment")
    group.add_argument("--r102-defeats", type=int, nargs="+", metavar="STAMP",
                       help="require these R102 credits in order, gate flags and actual removals")
    group.add_argument("--first-r102-defeat", action="store_true", help="require the four-kick stamp 11 route")
    group.add_argument("--r102-gate", action="store_true",
                       help="verify the six-credit New Game route and gate trace through panel retirement")
    group.add_argument("--r101-street-keycard", action="store_true",
                       help="verify the carrier defeat, first keycard, 11 HP and five street removals")
    group.add_argument("--r101-street-recovery", action="store_true",
                       help="verify four removals, the 30 HP pickup and two hits on the card carrier")
    group.add_argument("--r101-street-pair", action="store_true",
                       help="verify the arena return, two street removals and the double contact on the next pair")
    group.add_argument("--r103-standing-return", action="store_true",
                       help="verify the ten defeats, both exits, Continue and control in R101")
    group.add_argument("--r103-standing-clear", action="store_true",
                       help="require the standing route, ten defeats, both retained bodies and the return jump")
    group.add_argument("--r103-first-boss", action="store_true",
                       help="require two Heat cycles, the first twin defeat, retained body and 50 HP pickup")
    group.add_argument("--r103-standing-heat", action="store_true",
                       help="require eight removals, the late pickup, shared Heat activation and exhaustion")
    group.add_argument("--r103-standing-hits", action="store_true",
                       help="require six removals and both reinforcement hit chains on the standing route")
    group.add_argument("--r103-standing-wave", type=int, choices=(2, 4, 6, 7, 8), default=0,
                       help="require the standing route through two, four, six, seven or eight arena removals")
    group.add_argument("--r103-standing-entry", action="store_true",
                       help="require the transformed street gate and the full exit to R103 with the surviving HP")
    group.add_argument("--r103-entry", action="store_true",
                       help="also require the R102 exit, menu selection and R103 arrival roster")
    group.add_argument("--r103-first-wave", action="store_true",
                       help="require two confirmed roulettes, both removals and attacks by the second wave")
    group.add_argument("--r103-two-pairs", action="store_true",
                       help="require two simultaneous double knockouts and the next two opponents approaching")
    group.add_argument("--r103-six", action="store_true",
                       help="require both double knockouts and the recorded third-pair grab and wake-up knockouts")
    group.add_argument("--r103-balcony", action="store_true",
                       help="also require the six room-script credits, removals and two balcony landings")
    group.add_argument("--r103-eight", action="store_true",
                       help="require both extra opponents removed, both pickups and the boss release")
    group.add_argument("--r103-twin-hits", action="store_true",
                       help="require eight knockouts, the shared first hit and both opening boss damage sequences")
    group.add_argument("--r103-pressure", action="store_true",
                       help="verify the late pickup, all 24 boss HP changes and three player hits")
    group.add_argument("--r103-clear", action="store_true",
                       help="require ten arena defeats, four pickups, both final poses and the return jump")
    args = parser.parse_args()
    print(json.dumps(verify(args.folder, require_first_defeat=args.first_r102_defeat,
                            r102_order=args.r102_defeats, r102_gate=args.r102_gate, r102_escape=args.r102_escape,
                            r102_air=args.r102_air, r102_standing=7 if args.r103_standing_entry else args.r102_standing, r102_guard=args.r102_guard,
                            r102_armed=args.r102_armed, r102_stun=args.r102_stun,
                            r103_entry=args.r103_entry or args.r103_standing_entry,
                            r103_standing_hits=args.r103_standing_hits, r103_standing_heat=args.r103_standing_heat,
                            r103_first_boss=args.r103_first_boss, r103_standing_clear=args.r103_standing_clear,
                            r103_standing_return=args.r103_standing_return, r101_street_pair=args.r101_street_pair,
                            r101_street_recovery=args.r101_street_recovery,
                            r101_street_keycard=args.r101_street_keycard,
                            r103_standing_wave=args.r103_standing_wave,
                            r103_first_wave=args.r103_first_wave, r103_two_pairs=args.r103_two_pairs,
                            r103_six=args.r103_six, r103_balcony=args.r103_balcony,
                            r103_eight=args.r103_eight, r103_twin_hits=args.r103_twin_hits,
                            r103_pressure=args.r103_pressure, r103_clear=args.r103_clear), indent=2))
