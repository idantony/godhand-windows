"""Check a New Game CPU replay for the R105 fight and 3D8 reward.

This profile follows stamp 3's transformation. It checks a living
R105 endpoint, active R002, or a Continue into R102. It does not test rendering.
"""
import argparse
from collections import defaultdict
import hashlib
import json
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


def check_pads(folder, inputs, samples, routed):
    """Match a controller Move once, even when a cut holds it for many frames."""
    controls = defaultdict(list)
    with (folder / "pad-tape.csv").open(encoding="ascii") as tape:
        require(tape.readline().strip().endswith(",room"), "missing room column")
        for line in tape:
            _, move, *fields, room = map(int, line.split(","))
            if room != 0x100:
                require(len(fields) == 8 and room in (0x105, 2, 0x102), "invalid pad row")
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


def first_defeat(room, rosters, actors, start, stop):
    """Distinguish zero HP, room credit and release of the first R102 actor."""
    epoch = room[start]["epoch"]
    require(epoch > 0 and room[start]["defeats"] == 0, "wrong R102 entry")
    credit = zero = last = handle = None
    history = []
    for t in range(start, stop + 1):
        step, roster = room.get(t), rosters.get(t)
        rows = actors.get(t, {})
        require(step and step["completed"] and step["room_known"] and step["epoch"] == epoch
                and roster and roster["room_epoch"] == epoch and roster["status"] == 0
                and roster["count"] == len(rows) and all(a["room_epoch"] == epoch for a in rows.values()),
                "incomplete R102 frame")
        target = [a for a in rows.values() if a["stamp"] == 11]
        if target:
            a = target[0]
            if handle is None:
                handle = a["handle"]
            require(len(target) == 1 and a["handle"] == handle and a["dependency"] == 0x200
                    and a["kind"] == 0x202 and (last is None or last + 1 == t), "changed R102 actor")
            if not history or a["hp"] != history[-1][1]:
                history.append([t, a["hp"]])
            if not a["hp"]:
                zero = zero or t
            last = t
        else:
            require(zero and handle not in rows, "unverified R102 removal")
        if step["defeats"]:
            credit = credit or t
        require(step["defeats"] == int(credit is not None), "unexpected R102 defeat count")
    require([hp for _, hp in history] == [74, 50, 26, 2, 0] and credit and zero <= credit <= last < stop,
            "missing first R102 defeat")
    return dict(stamp=11, handle=handle, hp=history, credited=credit, first_absent=last + 1)


def verify(folder, *, require_first_defeat=False):
    launch = folder / "launch.json"
    result = folder / "verification.json"
    l = json.loads(launch.read_bytes())
    v = json.loads(result.read_bytes())
    term, inputs = v["terminal"], v["room_inputs"]
    onward = term["room"] == "0102"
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
    require(term["frontier"] == "00000000" and term["room"] == term["next_room"] in ("0105", "0002", "0102")
            and term["game_state"] == 4 and start < stop, "incomplete replay")
    samples, menu = [], []
    end = stop
    stage = (0x105, 4)
    next_stage = {(0x105, 4): (0x105, 5), (0x105, 5): (2, 3), (2, 3): (2, 4)}
    if onward:
        next_stage.update({(2, 4): (2, 5), (2, 5): (0x102, 3), (0x102, 3): (0x102, 4)})
    arrival, walk, last_transition = None, None, None
    destination_money = None
    trace = hashlib.sha256()
    ticks, rosters, rows = {}, {}, defaultdict(dict)
    room102, roster102, rows102 = {}, {}, defaultdict(dict)
    spawned, created = [], []
    pads, offset = 0, 0
    with (folder / "stderr.log").open("rb") as stream:
        for line in stream:
            trace.update(line)
            tag, _, payload = line.partition(b" ")
            if tag in (b"QA_TRANSFORM_REQUEST", b"QA_TRANSFORM_FACTORY_RETURN"):
                (spawned if tag == b"QA_TRANSFORM_REQUEST" else created).append(json.loads(payload))
                continue
            if require_first_defeat and tag in (b"QA_R102_ROOM_POST", b"NATIVE_ENEMY_ROSTER", b"NATIVE_ENEMY_STATE"):
                entry = json.loads(payload)
                if entry["room"] == 0x102:
                    t = entry["tick"]
                    if tag == b"NATIVE_ENEMY_STATE":
                        require(entry["handle"] not in rows102[t], "duplicate R102 actor")
                        rows102[t][entry["handle"]] = entry
                    else:
                        group = room102 if tag == b"QA_R102_ROOM_POST" else roster102
                        require(t not in group, "duplicate R102 frame")
                        group[t] = entry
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
            if t > end:
                # During teardown the old player storage disappears. Only
                # the active states before and after must retain live HP.
                if tag == b"QA_ROOM_PAD_STATE":
                    require(onward and stage in ((2, 4), (0x102, 4)) and stage[0] == a["room"],
                            "input outside the active room")
                if tag == b"NATIVE_ENEMY_ROSTER" and t == stop:
                    destination_money = a["resources"]["save"]["money"]
                if tag == b"QA_NATIVE_STATE":
                    phase = (a["room"], a["state"])
                    require(t == last_transition + 1 and a["frontier"] == "00000000" and not a["phase"],
                            "incomplete transition")
                    if phase != stage:
                        require(next_stage.get(stage) == phase, "unexpected transition order")
                        stage = phase
                    require(phase != (0x105, 4), "missing live R105 controls")
                    last_transition = t
                    if phase == (2, 4):
                        require(a["player"][0] == ticks[end]["player"][0], "HP changed on arrival")
                        arrival = arrival or t
                    if phase == (0x102, 4):
                        require(a["player"][0] == ticks[end]["player"][0], "R102 vitality changed")
                        walk = walk or t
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
    consumed = check_pads(folder, inputs, samples, transfer)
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
        require(arrival and last_transition == stop and destination_money == wallet[-1][1]
                and (onward or pads == consumed), "missing R002 arrival, money or controls")
    if onward:
        require(walk, "missing R102 arrival")
        check_continue(menu, samples, arrival, walk)
    defeat = None
    if require_first_defeat:
        require(walk and walk in room102, "missing R102 entry for battle")
        defeat = first_defeat(room102, roster102, rows102, walk, stop)
    return dict(scope="CPU combat replay", verification=sha(result), arrival_r002=arrival, first_r102_defeat=defeat,
                trace=trace.hexdigest(), pad=l["tape_sha256"], moves=consumed, unused_moves=inputs["planned"] - consumed,
                arrival_r102=walk, r102_samples=sum(a["room"] == 0x102 for a in samples),
                actors=actors, money=wallet,
                last_tick=stop, hp=ticks[end]["player"][0],
                frames_after_removal=end - max(a["last"] for a in actors.values()))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    parser.add_argument("--first-r102-defeat", action="store_true", help="require the four-kick stamp 11 route")
    args = parser.parse_args()
    print(json.dumps(verify(args.folder, require_first_defeat=args.first_r102_defeat), indent=2))
