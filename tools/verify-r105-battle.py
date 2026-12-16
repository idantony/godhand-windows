"""Check a New Game CPU replay for the R105 fight and 3D8 reward.

This profile follows stamp 3's transformation. It checks either a living
R105 endpoint or the transition to active R002. It does not test rendering.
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


def verify(folder):
    launch = folder / "launch.json"
    result = folder / "verification.json"
    l = json.loads(launch.read_bytes())
    v = json.loads(result.read_bytes())
    term, inputs = v["terminal"], v["room_inputs"]
    start, stop = inputs["first"]["tick"], term["ticks"]
    cmd = l["command"]
    require(v["status"] == "observed" and not v["timed_out"] and v["cleanup_complete"]
            and v["input_identity_unchanged"] and v["absent_card_remained_absent"]
            and v["strict_prefix_matched"] and v["selected_prefix_matched"]
            and not l["game_over_retry"] and not inputs["missing_before_last"], "incomplete New Game")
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
    transfer = term["room"] == "0002"
    require(term["frontier"] == "00000000" and term["room"] == term["next_room"] in ("0105", "0002")
            and term["game_state"] == 4 and start < stop, "incomplete replay")
    end = inputs["last"]["tick"] if transfer else stop
    stage = (0x105, 4)
    next_stage = {(0x105, 4): (0x105, 5), (0x105, 5): (2, 3), (2, 3): (2, 4)}
    arrival, last_transition = None, end
    destination_money = None
    trace = hashlib.sha256()
    ticks, rosters, rows = {}, {}, defaultdict(dict)
    spawned, created = [], []
    pads, offset = 0, 0
    with (folder / "stderr.log").open("rb") as stream:
        for line in stream:
            trace.update(line)
            tag, _, payload = line.partition(b" ")
            if tag in (b"QA_TRANSFORM_REQUEST", b"QA_TRANSFORM_FACTORY_RETURN"):
                (spawned if tag == b"QA_TRANSFORM_REQUEST" else created).append(json.loads(payload))
                continue
            if tag not in (b"QA_NATIVE_STATE", b"NATIVE_ENEMY_ROSTER", b"NATIVE_ENEMY_STATE",
                           b"QA_ROOM_PAD_STATE"):
                continue
            a = json.loads(payload)
            t = a["tick"]
            if t < start:
                continue
            require(t <= stop, "unexpected tick")
            if t > end:
                # During teardown the old player storage disappears. Only
                # the active states before and after must retain live HP.
                require(tag != b"QA_ROOM_PAD_STATE", "late controller row")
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
    require(trace.hexdigest() == v["stderr_sha256"] and 0 < pads == inputs["consumed"] <= inputs["planned"],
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
                and pads == inputs["planned"], "missing R002 arrival, money or controls")
    return dict(scope="CPU combat replay", verification=sha(result), arrival_r002=arrival,
                trace=trace.hexdigest(), pad=l["tape_sha256"], moves=pads, unused_moves=inputs["planned"] - pads, actors=actors, money=wallet,
                last_tick=stop, hp=ticks[end]["player"][0],
                frames_after_removal=end - max(a["last"] for a in actors.values()))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    args = parser.parse_args()
    print(json.dumps(verify(args.folder), indent=2))
