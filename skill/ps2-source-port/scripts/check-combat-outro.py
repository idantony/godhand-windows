"""Check continuous defeats followed by player recovery or a direct room exit.

Only standard QA/native observations are consumed. A callback pause is evidence
of an outro-shaped suspension, not proof of its event ID or first-view save bit.
"""
import argparse
import json
import sys
from pathlib import Path

NATIVE = b"QA_NATIVE_STATE"
ENEMY = b"NATIVE_ENEMY_STATE"
ROSTER = b"NATIVE_ENEMY_ROSTER"
REPLAY = b"QA_REPLAY_RESOURCES"


def require(ok, message):
    if not ok:
        raise ValueError(message)


def natural(value):
    return type(value) is int and value >= 0


def frames(lines):
    """One bounded tick group; tolerate unrelated diagnostics, not sparse states."""
    tick, group = None, {}
    for line in lines:
        prefix, _, payload = line.partition(b" ")
        if prefix not in (NATIVE, ENEMY, ROSTER, REPLAY):
            continue
        row = json.loads(payload)
        require(isinstance(row, dict), "observation must be a JSON object")
        current = row.get("tick")
        require(natural(current), "invalid observation tick")
        if tick is not None and current != tick:
            require(current > tick, "observation ticks reversed")
            yield tick, group
            group = {}
        tick = current
        if prefix != ENEMY:
            require(prefix not in group, "duplicate observation at tick %s" % tick)
            group[prefix] = row
        else:
            group.setdefault(ENEMY, []).append(row)
    if tick is not None:
        yield tick, group


def check(lines, room, stamps=(0, 1, 2), money_delta=None,
          idle_entry=0x10BE18, idle_state=(0, 0, 1), min_pause=2, exit_room=None, idle_before_exit=0, intro_reload=False):
    require(natural(room) and stamps and len(set(stamps)) == len(stamps) and
            all(natural(x) for x in stamps), "invalid room/stamps")
    require(money_delta is None or (natural(money_delta) and money_delta > 0),
            "money delta must be positive")
    require(natural(min_pause) and min_pause >= 2, "minimum pause must be >=2")
    require(natural(idle_entry) and idle_entry > 0 and len(idle_state) == 3 and
            all(natural(x) and x <= 255 for x in idle_state), "invalid idle state")
    require(exit_room is None or (natural(exit_room) and exit_room != room and money_delta is None),
            "direct exit needs a different room and no reward assertion")
    require(natural(idle_before_exit) and (not idle_before_exit or exit_room is not None),
            "counting idle ticks requires a destination")
    require(not intro_reload or len(stamps) == 1, "intro reload needs one tracked enemy")
    saved_hp = missing_since = reload_info = None
    suspended_ticks = 0
    teardown = unloaded = None
    identities, killed, retired = {}, {}, set()
    start = previous = pause = restored = None
    epoch = initial_money = money = continues = None
    increments, final_money, end, departure = [], None, None, None

    def idle(player):
        return player[2] == idle_entry and tuple(player[3:]) == tuple(idle_state)

    for tick, group in frames(lines):
        state, roster = group.get(NATIVE), group.get(ROSTER)
        enemies = group.get(ENEMY, [])
        if start is None:
            if not state or state.get("room") != room or state.get("state") != 4:
                continue
            if not set(stamps) <= {e.get("stamp") for e in enemies}:
                continue
            start = tick
        require(state is not None, "missing player state at tick %s" % tick)
        require(natural(state.get("room")) and natural(state.get("state")),
                "invalid room/state at tick %s" % tick)
        if exit_room is not None and (state["room"] != room or state["state"] == 5):
            # Some outros return control on the first teardown update.
            # Require a complete transition, even when the next room unloads PL.
            require(len(killed) == len(stamps) and pause is not None and previous,
                    "transition before the live group finished its outro")
            replay = group.get(REPLAY) or {}
            require(tick == previous["tick"] + 1 and state.get("scene") == previous["scene"] + 1 and
                    state.get("frontier") == "00000000" and replay.get("retry_ready") == 0 and
                    replay.get("continue_count") == continues, "gap, frontier or retry during exit")
            if state["room"] != room:
                require(teardown is not None and state["room"] == exit_room and state["state"] == 3,
                        "wrong destination or missing teardown")
                departure = {"tick": tick, "room": exit_room, "state": state["state"]}
                break
            player = state.get("player")
            require(isinstance(player, list) and len(player) == 6 and all(natural(x) for x in player) and
                    player[1] == pause["updates"] + idle_before_exit + 1 and
                    tick - pause["tick"] >= min_pause, "incomplete or unstable teardown recovery")
            if teardown is None:
                if idle_before_exit:
                    require(restored is not None and tick == restored + idle_before_exit,
                            "wrong number of idle updates before teardown")
                else:
                    restored, final_money = tick, money
                teardown = tick
            if idle_before_exit and tick > teardown and player[0] == 0:
                require(player[2] == idle_entry and player[3:] == [0, 0, 0],
                        "unexpected unloaded player state")
                if unloaded is None:
                    unloaded = tick
            else:
                require(unloaded is None and player[0] > 0 and idle(player),
                        "unexpected player during teardown")
            previous, end = state, tick
            continue
        require(teardown is None, "teardown reversed")
        if state["room"] != room or state["state"] == 5:
            require(restored is not None, "left room before outro recovery")
            require(tick == previous["tick"] + 1, "missing tick before departure")
            departure = {"tick": tick, "room": state["room"], "state": state["state"]}
            break
        require(roster is not None, "missing roster at tick %s" % tick)
        require(roster.get("room") == room and natural(roster.get("room_epoch")) and
                roster.get("status") == 0 and natural(roster.get("count")) and
                roster["count"] == len(enemies), "incomplete roster at tick %s" % tick)
        if epoch is None:
            epoch = roster["room_epoch"]
        require(epoch > 0 and roster["room_epoch"] == epoch, "room epoch changed")
        player = state.get("player")
        require(isinstance(player, list) and len(player) == 6 and
                all(natural(x) for x in player) and
                all(x <= 255 for x in player[3:]), "invalid player observation")
        require(player[0] > 0 and state["state"] == 4 and
                state.get("frontier") == "00000000", "player dead or frame incomplete at tick %s" % tick)
        require(natural(state.get("scene")), "invalid scene serial")
        if previous:
            # During the final load the scheduler still ticks while the
            # scene serial waits for actors. Only a contiguous tail of
            # the empty intro is allowed to wait, never a combat frame.
            actor_load = (intro_reload and missing_since is not None and
                          reload_info is None and state["scene"] == previous["scene"]
                          and not enemies and not player[2])
            if actor_load:
                suspended_ticks += 1
            elif suspended_ticks and reload_info is None:
                require(enemies, "actor load ended without a replacement")
            require(tick == previous["tick"] + 1 and
                    (actor_load or state["scene"] == previous["scene"] + 1),
                    "missing tick/scene update")
            require(player[1] >= previous["player"][1], "player update serial reversed")
        replay = group.get(REPLAY)
        require(replay is not None and natural(replay.get("continue_count")) and
                replay.get("retry_ready") == 0, "missing replay state or retry transition")
        if continues is None:
            continues = replay["continue_count"]
        require(replay["continue_count"] == continues, "continue count changed")
        current, handles = {}, set()
        for enemy in enemies:
            keys = ("stamp", "handle", "kind", "dependency", "hp", "room_epoch")
            require(all(natural(enemy.get(k)) for k in keys) and enemy["handle"] > 0 and
                    enemy.get("room") == room and enemy["room_epoch"] == epoch,
                    "invalid enemy observation")
            stamp, handle = enemy["stamp"], enemy["handle"]
            require(stamp not in current and handle not in handles, "duplicate enemy identity")
            current[stamp] = enemy
            handles.add(handle)
        for stamp in stamps:
            enemy = current.get(stamp)
            if intro_reload and stamp not in killed and reload_info is None:
                if enemy is None:
                    require(stamp in identities and saved_hp and previous and
                            player[2] == 0 and player[1] == previous["player"][1],
                            "missing enemy outside the suspended intro")
                    if missing_since is None:
                        missing_since = tick
                    continue
                if missing_since is not None:
                    old, kind, dependency = identities[stamp]
                    require(enemy["handle"] != old and enemy["hp"] == saved_hp and
                            enemy["kind"] == kind and enemy["dependency"] == dependency and
                            player[2] == 0 and player[1] == previous["player"][1],
                            "enemy reload changed HP, identity or callback phase")
                    reload_info = {"removed": missing_since, "restored": tick,
                                   "old_handle": old, "hp": saved_hp,
                                   "load_ticks": suspended_ticks}
                    del identities[stamp]
                else:
                    require(enemy["hp"] > 0, "defeat before intro reload")
                    saved_hp = enemy["hp"]
            if enemy is None:
                require(stamp in killed, "enemy missing before observed lethal transition")
                retired.add(stamp)
                continue
            ident = enemy["handle"], enemy["kind"], enemy["dependency"]
            require(stamp not in retired, "retired enemy reappeared")
            if stamp not in identities:
                require(enemy["hp"] > 0, "no positive HP baseline")
                identities[stamp] = ident
            require(identities[stamp] == ident, "enemy identity replaced")
            if stamp in killed:
                require(enemy["hp"] == 0, "enemy revived after zero HP")
            elif enemy["hp"] == 0:
                killed[stamp] = tick
        resources = roster.get("resources") or {}
        require(isinstance(resources, dict), "invalid resource observation")
        if resources.get("known") is True:
            save = resources.get("save")
            require(isinstance(save, dict), "invalid save observation")
            observed = save.get("money")
            require(natural(observed), "invalid money balance")
            if initial_money is None:
                require(not killed, "money baseline starts after a defeat")
                initial_money = observed
            if money is not None:
                require(observed >= money, "money balance decreased")
                if observed != money:
                    increments.append({"tick": tick, "delta": observed - money})
            money = observed
        else:
            require(initial_money is None, "money observation became unknown")
        if idle_before_exit and restored is not None:
            require(idle(player) and tick - restored < idle_before_exit and
                    player[1] == previous["player"][1] + 1,
                    "broken idle run before teardown")
        if len(killed) == len(stamps) and restored is None:
            if pause is None and player[2] == 0:
                require(previous is not None and idle(previous["player"]),
                        "outro lacks alive idle pre-pause state")
                require(player[1] == previous["player"][1],
                        "player advanced on callback suspension")
                require(initial_money is not None, "missing pre-outro money")
                pause = {"tick": tick, "updates": player[1]}
            if pause is not None:
                if player[2] == 0:
                    require(player[1] == pause["updates"], "player advanced during callback pause")
                else:
                    require(exit_room is None or idle_before_exit, "expected direct exit, got playable recovery")
                    require(tick - pause["tick"] >= min_pause and idle(player) and
                            player[1] == pause["updates"] + 1,
                            "outro did not resume alive idle on the next player update")
                    final_money = money
                    require(final_money is not None and (idle_before_exit or final_money > initial_money),
                            "no positive observed money increment")
                    require(money_delta is None or final_money - initial_money == money_delta,
                            "money delta differs")
                    restored = tick
        previous, end = state, tick
    require(start is not None, "requested enemy group never observed")
    require(not intro_reload or reload_info, "missing intro reload")
    require(len(killed) == len(stamps), "not all requested enemies reached zero HP")
    require(restored is not None, "no complete post-defeat callback pause/resume")
    require(exit_room is None or departure is not None, "truncated during teardown")
    return {"room": room, "epoch": epoch, "intro_reload": reload_info, "first": start, "last": end,
            "enemies": [{"stamp": s, "identity": list(identities[s]), "zero": killed[s]}
                        for s in stamps],
            "money": {"before": initial_money, "at_recovery": final_money,
                      "delta": final_money - initial_money,
                      "increments": [x for x in increments if x["tick"] <= restored]},
            "pause": [pause["tick"], restored - 1], "recovered_idle": restored,
            "departure": departure, "teardown": teardown, "unloaded": unloaded,
            "scope": "continuous logged CPU observations; callback suspension, not event ID/seen flag or reward causality"}


def selftest():
    """Invented schema-only observations, never copied game/resource data."""
    def sample():
        rows = []
        for tick in range(1, 10):
            abroad = tick == 9
            enemy_rows = []
            if tick <= 4:
                for stamp in range(3):
                    enemy_rows.append({"tick": tick, "room": 7, "room_epoch": 2,
                                       "stamp": stamp, "handle": 20 + stamp, "kind": 1,
                                       "dependency": 2, "hp": 0 if tick >= stamp + 2 else 5})
            money = [100, 102, 105, 109][min(tick, 4) - 1]
            rows.extend((ENEMY, e) for e in enemy_rows)
            rows.append((ROSTER, {"tick": tick, "room": 8 if abroad else 7,
                                  "room_epoch": 3 if abroad else 2, "count": len(enemy_rows),
                                  "status": 0, "resources": {"known": True, "save": {"money": money}}}))
            moves = tick + 9 if tick < 5 else 13 if tick <= 6 else tick + 7
            player = [10, moves, 0 if tick in (5, 6) else 0x10BE18, 0, 0, 1]
            rows.append((NATIVE, {"tick": tick, "room": 8 if abroad else 7, "state": 4,
                                  "scene": tick, "frontier": "00000000", "player": player}))
            rows.append((REPLAY, {"tick": tick, "continue_count": 0, "retry_ready": 0}))
        return rows

    def run(rows):
        return check((p + b" " + json.dumps(r).encode() + b"\n" for p, r in rows), 7,
                     money_delta=9)

    good = run(sample())
    require(good["recovered_idle"] == 7 and good["departure"]["room"] == 8,
            "positive selftest failed")
    def transfer(fault=""):
        rows = sample()
        for prefix, row in rows:
            tick = row["tick"]
            if prefix == NATIVE and tick >= 7:
                row["state"] = 3 if tick == 9 else 5
                row["player"][1] = 14
                if fault == "wrong_room" and tick == 9:
                    row["room"] = 12
                if fault == "advanced" and tick == 8:
                    row["player"][1] += 1
            if prefix == REPLAY and fault == "retry" and tick == 8:
                row["retry_ready"] = 1
        return check((p + b" " + json.dumps(r).encode() for p, r in rows
                      if fault != "truncated" or r["tick"] != 9), 7, exit_room=8)

    require(transfer()["departure"] == {"tick": 9, "room": 8, "state": 3},
            "direct exit selftest failed")
    for fault in ("truncated", "retry", "wrong_room", "advanced"):
        try:
            transfer(fault)
        except ValueError:
            continue
        raise AssertionError("exit mutation accepted: " + fault)
    def delayed(fault=""):
        rows = sample()
        for prefix, row in rows:
            if prefix != NATIVE:
                continue
            tick = row["tick"]
            if tick == 8:
                row["state"] = 5
                if fault == "early_unload":
                    row["player"][0] = 0
                if fault == "skip_update":
                    row["player"][1] += 1
            if tick == 9:
                row["state"] = 3
        return check((p + b" " + json.dumps(r).encode() for p, r in rows), 7,
                     exit_room=8, idle_before_exit=2 if fault == "count" else 1)

    require(delayed()["teardown"] == 8, "delayed exit selftest failed")
    for fault in ("count", "early_unload", "skip_update"):
        try:
            delayed(fault)
        except ValueError:
            continue
        raise AssertionError("delayed exit mutation accepted: " + fault)
    def reload_case(fault=""):
        rows = sample()
        for prefix, row in rows:
            tick = row["tick"]
            if prefix == ENEMY and row["stamp"] == 2 and tick == 3:
                row["handle"] = 22 if fault == "reused" else 32
                if fault == "hp":
                    row["hp"] -= 1
                if fault == "model":
                    row["kind"] += 1
            if prefix == ENEMY and row["stamp"] == 2 and tick == 4:
                row["handle"] = 32
            if prefix == ROSTER and tick == 2:
                row["count"] -= 1
            if prefix == NATIVE and tick in (2, 3):
                row["player"][1:3] = [10, 0]
                if fault == "serial" and tick == 3:
                    row["scene"] -= 1
                if fault == "advanced" and tick == 2:
                    row["player"][1] = 11
        return check((p + b" " + json.dumps(r).encode() for p, r in rows
                      if not (p == ENEMY and r["stamp"] == 2 and r["tick"] == 2)),
                     7, (2,), intro_reload=True)
    require(reload_case()["intro_reload"]["restored"] == 3, "intro reload selftest failed")
    for fault in ("hp", "model", "advanced", "reused", "serial"):
        try:
            reload_case(fault)
        except ValueError:
            continue
        raise AssertionError("intro mutation accepted: " + fault)
    mutations = {
        "revived": lambda p, r: r.update(hp=5) if p == ENEMY and r["tick"] == 3 and r["stamp"] == 0 else None,
        "replaced": lambda p, r: r.update(handle=99) if p == ENEMY and r["tick"] == 3 and r["stamp"] == 0 else None,
        "epoch": lambda p, r: r.update(room_epoch=9) if p == ROSTER and r["tick"] == 6 else None,
        "dead_player": lambda p, r: r["player"].__setitem__(0, 0) if p == NATIVE and r["tick"] == 6 else None,
        "pause_advance": lambda p, r: r["player"].__setitem__(1, 14) if p == NATIVE and r["tick"] == 6 else None,
        "bad_resume": lambda p, r: r["player"].__setitem__(2, 99) if p == NATIVE and r["tick"] == 7 else None,
        "money": lambda p, r: r["resources"]["save"].update(money=1) if p == ROSTER and r["tick"] == 6 else None,
        "retry": lambda p, r: r.update(continue_count=1) if p == REPLAY and r["tick"] == 6 else None,
    }
    cases = []
    for name, mutate in mutations.items():
        rows = sample()
        for prefix, row in rows:
            mutate(prefix, row)
        cases.append((name, rows))
    cases += [("missing_tick", [(p, r) for p, r in sample() if r["tick"] != 3]),
              ("truncated", [(p, r) for p, r in sample() if r["tick"] <= 6]),
              ("missing_actor", [(p, r) for p, r in sample() if not (p == ENEMY and r["tick"] == 3 and r["stamp"] == 0)])]
    for name, rows in cases:
        try:
            run(rows)
        except ValueError:
            continue
        raise AssertionError("mutation accepted: " + name)
    return {"selftest": "passed", "positive": 4, "rejected_mutations": len(cases) + 12}


def main():
    if sys.argv[1:] == ["--self-test"]:
        print(json.dumps(selftest(), separators=(",", ":")))
        return 0
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("room", type=lambda x: int(x, 0))
    parser.add_argument("logs", type=Path, nargs="+")
    parser.add_argument("--stamps", type=int, nargs="+", default=[0, 1, 2])
    parser.add_argument("--money-delta", type=int)
    parser.add_argument("--exit-room", type=lambda x: int(x, 0),
                        help="check idle resumption on teardown and transfer into this room")
    parser.add_argument("--idle-entry", type=lambda x: int(x, 0), default=0x10BE18)
    parser.add_argument("--idle-state", type=int, nargs=3, default=[0, 0, 1])
    parser.add_argument("--min-pause", type=int, default=2)
    parser.add_argument("--idle-before-exit", type=int, default=0,
                        help="exact idle updates between callback recovery and teardown")
    parser.add_argument("--intro-reload", action="store_true",
                        help="require one pre-fight replacement at unchanged HP during a callback pause")
    args = parser.parse_args()
    results, rejected = [], False
    for path in args.logs:
        try:
            with path.open("rb") as log:
                result = check(log, args.room, tuple(args.stamps), args.money_delta,
                               args.idle_entry, tuple(args.idle_state), args.min_pause, args.exit_room, args.idle_before_exit, args.intro_reload)
            results.append({"log": str(path), "status": "passed", **result})
        except (ValueError, KeyError, TypeError, OSError) as error:
            results.append({"log": str(path), "status": "rejected", "reason": str(error)})
            rejected = True
    print(json.dumps(results, separators=(",", ":")))
    return int(rejected)


if __name__ == "__main__":
    raise SystemExit(main())
