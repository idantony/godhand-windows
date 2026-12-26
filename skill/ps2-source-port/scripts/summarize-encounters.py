"""Separate QA controls from HP observations; zero HP does not certify completed death or victory."""
import argparse
import json
import re
from collections import Counter
from pathlib import Path

MASK = re.compile(rb"LAB_DEFEATED room=([0-9a-fA-F]{1,4}) count=([0-9]{1,5}) mask=([0-9a-fA-F]{1,16})")
ACTOR = b"NATIVE_ENEMY_STATE "
JUMP = re.compile(rb"LAB_JMP room=([0-9a-fA-F]{1,4}) jump=(\d+) t=(\d+)(?: .*)?")
DOOR = re.compile(rb"LAB_4 door callback ret=(-?\d+) pc=([a-fA-F0-9]{1,8})")
FINISH = re.compile(rb"LAB_FINISH_LIVE room=([0-9a-fA-F]{1,4}) frames=(\d+) hp=(\d+) state=([a-fA-F0-9]{1,8})")
PLAYER_HIT = re.compile(rb"LAB_PL_HP room=([0-9a-fA-F]{1,4}) mode=([12]) before=(\d+) damage=(\d+) after=(\d+) applied=(\d+)")
STATE = b"QA_NATIVE_STATE "


LOW_BOSS = re.compile(rb"LAB_BOSS_HP room=([0-9a-fA-F]{1,4}) before=(\d+) applied=(\d+)")


class PlayerChecks:
    """Follow an assisted hit through observed death, teardown and same-room restart."""

    def __init__(self):
        self.hits = []
        self.pending = None
        self.epoch = {}

    def hit(self, line, number):
        match = PLAYER_HIT.fullmatch(line.rstrip())
        if not match:
            raise ValueError(f"invalid assisted hit on line {number}")
        room = int(match[1], 16)
        mode, before, damage, after, applied = map(int, match.groups()[1:])
        if applied != (before if mode == 1 else after):
            raise ValueError(f"inconsistent assisted hit on line {number}")
        hit = dict(room=f"R{room:03X}", mode="locked" if mode == 1 else "low_hp",
                   before=before, damage=damage, computed=after, applied=applied)
        self.hits.append(hit)
        self.pending = None
        if mode == 2 and before and damage and not applied:
            self.pending = (room, self.epoch.get(room), hit)

    def state(self, line):
        room, _, hit = self.pending
        sample = json.loads(line[len(STATE):])
        tick, phase, hp = sample["tick"], sample["state"], sample["player"][0]
        if sample["room"] != room or tick <= hit.get("last_tick", -1):
            self.pending = None
            return
        hit["last_tick"] = tick
        if phase == 4 and not hp and "teardown" not in hit:
            hit.setdefault("zero_hp", tick)
        elif phase == 5 and "zero_hp" in hit and "reload" not in hit:
            hit.setdefault("teardown", tick)
        elif phase == 3 and "teardown" in hit:
            hit.setdefault("reload", tick)
        elif phase == 4 and hp > 0 and "reload" in hit:
            hit.setdefault("restored", tick)
            hit.setdefault("restored_hp", hp)
            self.confirm(room)
        else:
            self.pending = None

    def confirm(self, room):
        if self.pending and self.pending[0] == room:
            _, old, hit = self.pending
            if old is not None and self.epoch.get(room, old) > old and "restored" in hit:
                hit["new_epoch"] = self.epoch[room]
                self.pending = None


def wave_event(line, visits, number):
    """Keep each private wave shortcut separate from actor HP observations."""
    if line.startswith(b"LAB_SHORT_702 "):
        visits.append(dict(shortcut=True))
        return
    match = re.fullmatch(rb"LAB_WAVE ([0-3])", line)
    if match:
        # An explicit private start supersedes an unused natural trigger.
        if (visits and visits[-1].get("natural_entry")
                and not visits[-1]["marked"] and not visits[-1]["reductions"]):
            visits.pop()
        visits.append(dict(start=int(match[1]), marked=[], reductions=[]))
        return
    if line.startswith(b"LAB_WAVE_ADX "):
        return
    if not visits or not ("start" in visits[-1] or "room_epoch" in visits[-1]):
        raise ValueError(f"wave event without start on line {number}")
    visit = visits[-1]
    live = re.fullmatch(rb"LAB_WAVE_LIVE (\d+) (\d+)", line)
    edit = re.fullmatch(rb"LAB_WAVE_HP tick=(\d+) stamp=(\d+) prev=(\d+) applied=1", line)
    end = re.fullmatch(rb"LAB_WAVE_END 11(?: suspended=[01])?", line)
    action = re.fullmatch(rb"LAB_702_ACTION enabled=([01]) handle=(\d+)", line)
    if live and 0 <= int(live[1]) < 11 and 0 <= int(live[2]) <= 65535:
        stamp = int(live[1])
        visit["marked"].append(stamp)
        # The script can retire a group after the last hit but before the
        # normal death sequence. Only actor samples can establish a hit.
        if int(live[2]) == 0:
            visit.setdefault("marked_at_zero", []).append(stamp)
    elif (edit and int(edit[2]) < 12 and 1 < int(edit[3]) <= 65535
          and not (visit.get("premarked_mask", 0) & (1 << int(edit[2])))):
        visit["reductions"].append(dict(tick=int(edit[1]), stamp=int(edit[2]), before=int(edit[3])))
    elif end:
        visit["marked"].append(11)
    elif action and "exit_enabled" not in visit:
        visit["exit_enabled"] = bool(int(action[1]))
        visit["exit_handle"] = int(action[2])
    else:
        raise ValueError(f"invalid wave event on line {number}")


class R702LiveChecks:
    """Actor observations prove HP changes; developer marks only prove assistance."""

    def __init__(self):
        self.visits, self.controls, self.previous = [], [], {}
        self.current = None

    def start(self, epoch=None, mask=0):
        self.current = dict(visit=len(self.visits) + 1, room_epoch=epoch, mask=mask,
                            alive=set(), zero=[], forced=set(), force_all=False)
        self.visits.append(self.current)
        return self.current

    def event(self, line, number):
        if line.startswith(b"LAB_DEFEATED "):
            match = MASK.fullmatch(line)
            if match and int(match[1], 16) == 0x702:
                self.start(mask=int(match[3], 16) & ((1 << min(int(match[2]), 64)) - 1))["declared_mask"] = True
            return
        if line.startswith(b"NATIVE_ENEMY_ROSTER "):
            row = json.loads(line[len(b"NATIVE_ENEMY_ROSTER "):])
            if (isinstance(row, dict) and type(row.get("room")) is int
                    and row["room"] == 0x702 and type(row.get("room_epoch")) is int
                    and self.current and self.current.get("declared_mask")):
                self.current["room_epoch"] = row["room_epoch"]
            elif isinstance(row, dict) and row.get("room") != 0x702:
                self.current = None
            return
        final = line.startswith(b"LAB_FINAL_LIVE ")
        wave = line.startswith((b"LAB_WAVE ", b"LAB_WAVE_LIVE ", b"LAB_WAVE_END ", b"LAB_SHORT_702 "))
        finish = FINISH.fullmatch(line) if line.startswith(b"LAB_FINISH_LIVE ") else None
        if not (final or wave or (finish and int(finish[1], 16) == 0x702)):
            return
        visit = self.current or self.start()
        if final:
            match = re.fullmatch(rb"LAB_FINAL_LIVE flag=([01]) offset=(\d+) repeat=(\d+)", line)
            if not match or int(match[2]) > 0xffffffff or not 0 < int(match[3]) <= 0xffffffff:
                raise ValueError(f"invalid final live control on line {number}")
            flag, offset, repeat = map(int, match.groups())
            row = dict(visit=visit["visit"], flag=flag, offset=offset, repeat=repeat,
                       mode="forced_retire" if flag else "normal_entry",
                       normal_entry_observed=False, forced_retirement_observed=False)
            self.controls.append(row)
            if flag:
                visit["forced"].add(11)  # Request alone is not proof that retirement completed.
        elif line.startswith(b"LAB_WAVE_LIVE "):
            match = re.fullmatch(rb"LAB_WAVE_LIVE (\d+) (\d+)", line)
            if match and int(match[2]) > 0:
                visit["forced"].add(int(match[1]))
        elif line.startswith(b"LAB_WAVE_END "):
            visit["forced"].add(11)
            if self.controls and self.controls[-1]["visit"] == visit["visit"]:
                self.controls[-1]["forced_retirement_observed"] = True
        elif finish or line.startswith(b"LAB_SHORT_702 "):
            visit["force_all"] = True

    def sample(self, row):
        if row["room"] != 0x702:
            self.current = None
            return
        epoch, stamp, tick, hp = (row[k] for k in ("room_epoch", "stamp", "tick", "hp"))
        visit = self.current
        if visit is None or visit["room_epoch"] not in (None, epoch):
            visit = self.start(epoch)
        visit["room_epoch"] = epoch
        flags = row.get("actor_flags")
        known = type(flags) is int and 0 <= flags <= 0xffffffff
        eligible = (0 <= hp <= 65535 and row["handle"] > 0 and 0 <= stamp <= 11 and not visit["force_all"] and stamp not in visit["forced"]
                    and not ((visit["mask"] >> stamp) & 1))
        active = known and 0 < hp <= 65535 and row["handle"] > 0 and not (flags & 0x80008002)  # 295BC0 suspends with250.bit15.
        key = (epoch, row["handle"], stamp, row["dependency"])
        prior = self.previous.get(key)
        if eligible and hp > 0 and active:
            visit["alive"].add(stamp)
            if stamp == 11 and self.controls:
                control = self.controls[-1]
                if control["visit"] == visit["visit"] and not control["flag"]:
                    control["normal_entry_observed"] = True
        if (eligible and hp == 0 and known and not (flags & 0x8000) and prior
                and prior[0] == visit["visit"] and prior[1] == tick - 1 and prior[2] > 0 and prior[3]):
            visit["zero"].append(dict(tick=tick, stamp=stamp, handle=row["handle"],
                                      dependency=row["dependency"], before=prior[2], after=0))
        self.previous[key] = (visit["visit"], tick, hp, active)

    def report(self):
        return [dict(visit=v["visit"], room_epoch=v["room_epoch"],
                     observed_active_alive_stamps=sorted(v["alive"]),
                     native_alive_to_zero_stamps=sorted({r["stamp"] for r in v["zero"]}),
                     missing_native_zero_stamps=sorted(set(range(12)) - {r["stamp"] for r in v["zero"]}),
                     forced_stamps=sorted(v["forced"]), native_zero_events=v["zero"])
                for v in self.visits]


class KeyGateChecks:
    """Keep ledger/deposit evidence apart from a later native room transition.

    These private markers have no room/epoch. Bind them only to the latest
    active native state; never carry a deposit across a same-room reload.
    Counts are observations, not inferred pickups or combat achievements.
    """
    def __init__(self):
        self.state_row = None
        self.visits = []
        self.current = None
        self.departing = None
        self.destination = None

    def event(self, line, number):
        line = line.rstrip()
        if line.startswith(STATE):
            row = json.loads(line[len(STATE):])
            if (not isinstance(row, dict) or any(type(row.get(k)) is not int for k in ("tick", "room", "state"))
                    or not 0 <= row["tick"] <= 0xffffffff or not 0 <= row["room"] <= 0xffff
                    or not 0 <= row["state"] <= 255):
                raise ValueError(f"invalid gate native state on line {number}")
            old = self.state_row
            if old and row["tick"] <= old["tick"]:
                if row == old:
                    return
                self.current = self.departing = self.destination = None
                self.state_row = row
                return
            if self.departing:
                if row["room"] != self.departing["room_value"] and row["state"] == 3:
                    self.destination = row["room"]
                elif row["state"] == 4:
                    if row["room"] == self.destination:
                        self.departing["subsequent_native_room_change"] = dict(
                            room=f"R{row['room']:03X}", tick=row["tick"])
                    self.departing = self.destination = None
            if old and old["state"] == 4 and self.current and row["state"] == 5 and row["room"] == old["room"]:
                if self.current["deposit_confirmed"]:
                    self.departing = self.current
                self.current = None
            elif row["state"] != 4 or (old and old["room"] != row["room"]):
                self.current = None
            self.state_row = row
            return
        prefixes = (b"LAB_KEY_LEDGER", b"LAB_GATE_PROGRESS", b"LAB_GATE_PRESSED")
        if not line.startswith(prefixes):
            return
        if line.startswith(b"LAB_KEY_LEDGER"):
            match = re.fullmatch(rb"LAB_KEY_LEDGER item=([a-fA-F0-9]{1,4}) offset=(\d+) now=(\d+)", line)
            if not match or int(match[2]) > 0xffffffff or int(match[3]) > 65535:
                raise ValueError(f"invalid key ledger on line {number}")
            if int(match[1], 16) != 0x3e3:
                return
            kind, values = "ledger", (int(match[2]), int(match[3]))
        elif line.startswith(b"LAB_GATE_PROGRESS"):
            match = re.fullmatch(rb"LAB_GATE_PROGRESS tick=(\d+) keys=(\d+) deposited=(\d+) flags=([a-fA-F0-9]{1,8})", line)
            if (not match or int(match[1]) > 0xffffffff or int(match[2]) > 65535
                    or int(match[3]) > 3):
                raise ValueError(f"invalid gate progress on line {number}")
            kind, values = "progress", tuple(int(v, 16 if i == 3 else 10) for i, v in enumerate(match.groups()))
        else:
            match = re.fullmatch(rb"LAB_GATE_PRESSED keys=(\d+)", line)
            if not match or int(match[1]) > 65535:
                raise ValueError(f"invalid gate press on line {number}")
            kind, values = "press", (int(match[1]),)
        state = self.state_row
        if not state or state["state"] != 4:
            return  # Untagged markers cannot establish a room visit on their own.
        if self.current is None:
            self.current = dict(visit=len(self.visits)+1, room=f"R{state['room']:03X}",
                room_value=state["room"], ledger=[], presses=[], progress=[], deposit_confirmed=False,
                last_progress=-1, press=None, consistent=True)
            self.visits.append(self.current)
        v = self.current
        if kind == "ledger":
            record = dict(offset=values[0], now=values[1])
            if not v["ledger"] or v["ledger"][-1] != record:
                v["ledger"].append(record)
        elif kind == "press":
            record = dict(after_native_tick=state["tick"], keys=values[0])
            if record not in v["presses"]:
                v["presses"].append(record)
            if v["progress"] and not v["deposit_confirmed"]:
                prior = v["progress"][-1]
                if prior["keys"] == values[0]:
                    v["press"] = (values[0], prior["deposited"])
        else:
            tick, keys, deposited, flags = values
            record = dict(local_tick=tick, keys=keys, deposited=deposited, flags=f"{flags:08X}")
            if record in v["progress"]:
                return
            if tick <= v["last_progress"]:
                v["consistent"] = False
                v["press"] = None
                v["deposit_confirmed"] = False
            v["last_progress"] = tick
            v["progress"].append(record)
            if v["press"] and v["consistent"]:
                before, old_deposit = v["press"]
                # Three authored gate slots, plus the original ready bit.
                # Partial deposits (e.g.30000000/two keys) never prove readiness.
                if (deposited == 3 and (flags & 0xf0000000) == 0xf0000000
                        and before + old_deposit == keys + deposited and deposited > old_deposit):
                    v["deposit_confirmed"] = True

    def report(self):
        hidden = {"room_value", "last_progress", "press", "consistent"}
        return [{k: value for k, value in v.items() if k not in hidden} for v in self.visits]


R600_REINFORCEMENT_WAVES = (frozenset(range(20, 26)), frozenset(range(27, 31)))
R600_REINFORCEMENT_STAMPS = frozenset().union(*R600_REINFORCEMENT_WAVES)


class ReinforcementChecks:
    """Keep independent native instances and visits apart from QA declarations.

    Consecutive positive-to-zero HP samples establish a transition, not completed
    death, retirement or victory. Missing frames, suspended actors, forced clears,
    changed handles and separate visits cannot supply the missing predecessor.
    """
    def __init__(self, room, waves, kind):
        self.room, self.waves, self.kind = room, waves, kind
        self.stamps = frozenset().union(*waves)
        self.visits, self.current, self.previous = [], None, {}

    def reset(self, reason):
        if self.current is not None:
            self.current["continuity_interrupted"] = reason
        self.current = None
        self.previous.clear()

    def control(self, kind, row):
        if kind in ("checkpoint_join_controls", "checkpoint_ready_mismatches"):
            self.reset(kind)
        elif kind in ("room_reset_controls", "r501_battle_clear_controls", "r803_battle_clear_controls"):
            if row["room"] == f"R{self.room:03X}":
                self.reset(kind)
        elif kind == "r600_wave2_landed_observations" and self.current is not None:
            self.current["declared_landed"].add(row["stamp"])
        elif kind == "unclassified_private_assistance" and row["marker"].startswith(("AGENT_FORCE", "LAB_FORCE_", "LAB_ALL_CLEAR")):
            self.reset("unclassified_force_control")

    def state(self, row):
        if row.get("room") != self.room:
            self.reset("other_room")
        elif self.current is not None and type(row.get("tick")) is int:
            self.current["last_tick"] = max(self.current["last_tick"], row["tick"])

    def sample(self, row, hp_assisted):
        if row["room"] != self.room:
            self.reset("other_room")
            return
        epoch, tick = row["room_epoch"], row["tick"]
        if self.current is None or self.current["room_epoch"] != epoch:
            self.reset("room_epoch_changed")
            self.current = dict(visit=len(self.visits)+1, room_epoch=epoch, last_tick=tick, last_actor_tick=tick,
                                instances={}, alive=set(), zero=[], zero_keys=set(), declared_landed=set())
            self.visits.append(self.current)
        visit = self.current
        visit["last_tick"] = max(visit["last_tick"], tick)
        visit["last_actor_tick"] = tick
        stamp, hp, handle, dep = (row[key] for key in ("stamp", "hp", "handle", "dependency"))
        if stamp not in self.stamps:
            return
        key = epoch, handle, stamp, dep
        if row.get("kind") != self.kind or handle <= 0 or not 0 <= hp <= 0x7fff:
            self.previous.pop(key, None)
            return
        flags = row.get("actor_flags")
        known = type(flags) is int and 0 <= flags <= 0xffffffff
        active = known and hp > 0 and not flags & 0x80008002
        prior = self.previous.get(key)
        if active:
            visit["alive"].add(stamp)
        if (known and hp == 0 and not flags & 0x80008000 and prior and prior[0] == tick-1
                and prior[1] > 0 and prior[2] and key not in visit["zero_keys"]):
            visit["zero_keys"].add(key)
            visit["zero"].append(dict(tick=tick, handle=handle, stamp=stamp, dependency=dep,
                                      before=prior[1], after=0, hp_assisted=bool(hp_assisted)))
        visit["instances"][key] = dict(tick=tick, stamp=stamp, hp=hp)
        self.previous[key] = tick, hp, active

    def report(self):
        rows = []
        for visit in self.visits:
            zero = {event["stamp"] for event in visit["zero"]}
            latest = {item["stamp"] for item in visit["instances"].values()
                      if item["tick"] == visit["last_actor_tick"] and item["hp"] > 0}
            row = dict(visit=visit["visit"], room_epoch=visit["room_epoch"], last_tick=visit["last_tick"],
                       last_actor_tick=visit["last_actor_tick"],
                       actor_sample_at_last_state=visit["last_actor_tick"] == visit["last_tick"],
                       distinct_alive_to_zero_instances=len(visit["zero_keys"]),
                       native_zero_events=visit["zero"],
                       all_expected_stamps_observed_alive_to_zero=self.stamps <= zero,
                       waves=[dict(wave=i+1, expected_stamps=sorted(wave),
                                   observed_active_alive_stamps=sorted(visit["alive"] & wave),
                                   latest_positive_hp_stamps=sorted(latest & wave),
                                   declared_landed_stamps=sorted(visit["declared_landed"] & wave),
                                   observed_alive_to_zero_stamps=sorted(zero & wave),
                                   missing_zero_stamps=sorted(wave - zero))
                              for i, wave in enumerate(self.waves)])
            if "continuity_interrupted" in visit:
                row["continuity_interrupted"] = visit["continuity_interrupted"]
            rows.append(row)
        return rows


class PrivateAssistanceChecks:
    """Explicit private controls, distinct from HP observations and door attempts."""

    def __init__(self):
        self.rows = {key: [] for key in (
            "checkpoint_join_controls", "room_reset_controls", "private_action_dispatches",
            "r501_cannon_inputs", "r501_cannon_hits", "r501_cannon_results",
            "r501_cannon_assists", "r501_hp_controls", "r501_zero_alive_observations",
            "checkpoint_ready_mismatches", "r803_battle_clear_controls", "r803_hp_controls",
            "r501_battle_clear_controls", "r501_victory_controls", "r501_lever_controls",
            "r501_event_skip_controls", "r501_task_slot_controls", "scripted_room_inputs",
            "scripted_rel_inputs", "sweep_hp_controls", "sweep_aim_controls",
            "player_health_assists", "r600_hp_controls", "r600_player_hp_locks",
            "r600_population_observations", "r600_idle_holds", "r600_idle_requests",
            "r600_approach_directions", "r600_wave2_landed_observations",
            "r600_wave2_sweep_gates", "effect_skip_controls", "ambient_skip_controls",
            "event_effect_cut_observations", "legacy_combat_bypass_controls",
            "legacy_lamp_bypass_controls", "legacy_route_bypass_requests",
            "r700_tower_hp_controls", "r700_tower_inputs", "r700_exit_inputs",
            "event_skip_requests", "staff_skip_requests", "unclassified_private_assistance")}
        self.r600_holds = {}
        self.last_native_room, self.last_native_tick = None, None

    def state(self, sample):
        value, tick = sample.get("room"), sample.get("tick")
        self.last_native_room = f"R{value:03X}" if type(value) is int and 0 <= value <= 0xffff else None
        self.last_native_tick = tick if type(tick) is int and 0 <= tick <= 0xffffffffffffffff else None

    def event(self, line, number):
        line = line.rstrip()
        def emit(key, **row):
            self.rows[key].append(row)
            if key in ("checkpoint_join_controls", "checkpoint_ready_mismatches", "room_reset_controls"):
                self.last_native_room, self.last_native_tick = None, None
            return key, row
        def match(pattern):
            value = re.fullmatch(pattern, line)
            if not value:
                raise ValueError(f"invalid private assistance on line {number}")
            return value
        def bounded(value, high=0xffffffff, low=0):
            result = int(value)
            if not low <= result <= high:
                raise ValueError(f"private assistance out of range on line {number}")
            return result
        def room(value):
            result = int(value, 16)
            if not 0 < result <= 0xffff:
                raise ValueError(f"invalid assistance room on line {number}")
            return f"R{result:03X}"
        def reinforcement_stamp(value):
            stamp = bounded(value, 30, 20)
            if stamp not in R600_REINFORCEMENT_STAMPS:
                raise ValueError(f"invalid R600 reinforcement stamp on line {number}")
            return stamp
        # Record script actions independently of damage or a completed room change.
        if line.startswith(b"QA_R700_REAL_TOWER_HP1"):
            m = match(rb"QA_R700_REAL_TOWER_HP1 clock=(\d+) selected=(\d+) handle=(\d+) D98=1 fake=([01]) position=\S+")
            return emit("r700_tower_hp_controls", room="R700", clock=bounded(m[1]), tower=bounded(m[2]),
                        handle=bounded(m[3], low=1), applied=1, fake=bool(int(m[4])))
        if line.startswith(b"QA_R700_REAL_TOWER_SQUARE"):
            m = match(rb"QA_R700_REAL_TOWER_SQUARE clock=(\d+) target=(\d+) handle=(\d+) D98=(\d+) state=([0-9a-fA-F]{8}) xyz=\S+")
            return emit("r700_tower_inputs", room="R700", clock=bounded(m[1]), tower=bounded(m[2]),
                        handle=bounded(m[3], low=1), button="Square", hp=bounded(m[4]), state=int(m[5], 16))
        if line.startswith(b"QA_R700_SECOND_TOWER_AREA13_CIRCLE"):
            m = match(rb"QA_R700_SECOND_TOWER_AREA13_CIRCLE clock=(\d+) handle=(\d+) previous=(\d+) flags=([0-9a-fA-F]{8}) work=([0-9a-fA-F]{8}) xyz=\S+")
            return emit("r700_exit_inputs", room="R700", clock=bounded(m[1]), handle=bounded(m[2], low=1),
                        previous=bounded(m[3]), button="Circle", flags=int(m[4], 16), work=int(m[5], 16))
        if line.startswith(b"QA_R600_WAVE2_NATIVE_LANDED"):
            m = match(rb"QA_R600_WAVE2_NATIVE_LANDED room=600 stamp=(\d+) dependency=([0-9a-fA-F]{1,8}) state=([0-9a-fA-F]{8}) motion=(\d+) sequence=(\d+)")
            stamp, dep, state = bounded(m[1], 30, 27), int(m[2], 16), int(m[3], 16)
            if dep not in (0x201, 0x21a, 0x228) or state != 0x10000:
                raise ValueError(f"invalid R600 landed observation on line {number}")
            return emit("r600_wave2_landed_observations", room="R600", stamp=stamp, dependency=dep,
                        state=state, motion=bounded(m[4], low=1), sequence=bounded(m[5], low=1))
        if line.startswith(b"QA_R600_WAVE2_SWEEP_GATE"):
            m = match(rb"QA_R600_WAVE2_SWEEP_GATE room=600 t=(\d+) landed_mask=(\d+)")
            return emit("r600_wave2_sweep_gates", room="R600", local_tick=bounded(m[1]),
                        landed_mask=bounded(m[2], 15))
        if line.startswith(b"LAB_LONG103_STAGE2_JOIN"):
            m = match(rb"LAB_LONG103_STAGE2_JOIN tick=(\d+) room=([0-9a-fA-F]{1,4})")
            return emit("checkpoint_join_controls", tick=bounded(m[1]), reported_room=room(m[2]))
        if line.startswith(b"LAB_RESET"):
            m = match(rb"LAB_RESET target=([0-9a-fA-F]{1,4}) handle=(\d+) bytes=(\d+) old_enemies=(\d+)")
            return emit("room_reset_controls", room=room(m[1]), handle=bounded(m[2]),
                        bytes=bounded(m[3]), old_enemies=bounded(m[4], 64))
        if line.startswith(b"QA_R501_BLIND_FIRE"):
            m = match(rb"QA_R501_BLIND_FIRE clock=(\d+) hits=(\d+) flight=(\d+) "
                      rb"error=\S+ pitch=\S+ yaw=\S+ stick=(\d+),(\d+)")
            return emit("r501_cannon_inputs", clock=bounded(m[1]), hits=bounded(m[2], 15),
                        flight=bounded(m[3]), x=bounded(m[4], 255), y=bounded(m[5], 255))
        if line.startswith(b"QA_R501_BLIND_HIT"):
            m = match(rb"QA_R501_BLIND_HIT clock=(\d+) before=(\d+) after=(\d+) handle=(\d+)")
            before, after = bounded(m[2], 14), bounded(m[3], 15)
            if after != before + 1:
                raise ValueError(f"invalid cannon increment on line {number}")
            return emit("r501_cannon_hits", clock=bounded(m[1]), before=before,
                        after=after, handle=bounded(m[4]))
        if line.startswith(b"QA_R501_BLIND_SCORE"):
            m = match(rb"QA_R501_BLIND_SCORE clock=(\d+) hits=(\d+) won=(\d+) result=(\d+) award=(\d+)")
            return emit("r501_cannon_results", clock=bounded(m[1]), hits=bounded(m[2], 15),
                        won=bool(bounded(m[3], 1)), score=bounded(m[4]), award=bounded(m[5]))
        if line.startswith(b"QA_R501_AUTO_CANNON_"):
            m = match(rb"QA_R501_AUTO_CANNON_(FIRE|PLACE|HIT|BATTLE_END|CONFIRM) (\{.*\})")
            data = json.loads(m[2])
            if data.get("room") != 0x501 or type(data.get("work_clock")) is not int:
                raise ValueError(f"invalid cannon control on line {number}")
            return emit("r501_cannon_assists", stage=m[1].decode("ascii"), observation=data)
        if line.startswith(b"PRIVATE_SIDE_READY_MISMATCH"):
            m = match(rb"PRIVATE_SIDE_READY_MISMATCH local=(\d+) source=(\d+) mt=(\d+)/(\d+) clock=(\d+)/(\d+)")
            return emit("checkpoint_ready_mismatches", tick=bounded(m[1]), source=bounded(m[2]),
                        rng=bounded(m[3]), expected_rng=bounded(m[4]),
                        clock=bounded(m[5]), expected_clock=bounded(m[6]))
        if line.startswith((b"QA_R501_ENEMY_HP1", b"QA_R501_BATTLE_NATIVE_CLEAR")):
            name, _, payload = line.partition(b" ")
            obj = json.loads(payload)
            clear = name == b"QA_R501_BATTLE_NATIVE_CLEAR"
            fields = {"room", "work_clock"}
            fields.update({"native_alive"} if clear else {"stamp", "dependency", "before", "after", "state"})
            if (not isinstance(obj, dict) or set(obj) != fields or
                    not all(type(v) is int and 0 <= v <= 0xffffffff for v in obj.values()) or
                    obj["room"] != 0x501):
                raise ValueError(f"invalid R501 battle control on line {number}")
            if clear:
                if obj["native_alive"] != 0:
                    raise ValueError(f"live enemies at R501 clear on line {number}")
                return emit("r501_zero_alive_observations", room="R501", clock=obj["work_clock"])
            deps = (0x217, 0x202, 0x203, 0x216)
            if (obj["stamp"] >= len(deps) or obj["dependency"] != deps[obj["stamp"]] or
                    not 1 <= obj["before"] <= 0x7fff or obj["after"] != 1):
                raise ValueError(f"invalid R501 spawn edit on line {number}")
            # The guards can be assigned 1 HP before their first sampled frame.
            # Their stamps are reused across events. Never infer a kill or attach
            # a prior handle from the earlier group on the strength of this edit.
            return emit("r501_hp_controls", room="R501", stamp=obj["stamp"], clock=obj["work_clock"],
                        before=obj["before"], applied=1, dependency=obj["dependency"])
        if line.startswith(b"QA_R600_NATIVE_IDLE_HOLD"):
            m = match(rb"QA_R600_NATIVE_IDLE_HOLD room=600 stamp=(\d+) dependency=([0-9a-fA-F]{1,8}) motion=(\d+) sequence=(\d+) blend=10 hp=(\d+)")
            stamp, dep = reinforcement_stamp(m[1]), int(m[2], 16)
            if dep not in (0x201, 0x21a, 0x22c, 0x228):
                raise ValueError(f"invalid R600 idle dependency on line {number}")
            binding = dict(motion=bounded(m[3], low=1), sequence=bounded(m[4], low=1), blend=10)
            hp = bounded(m[5], 0x7fff, 1)
            key = stamp, dep
            row = self.r600_holds.get(key)
            if row is None:
                row = dict(room="R600", stamp=stamp, dependency=dep, count=0,
                           motion_bindings=[], hp_min=hp, hp_max=hp, last_hp=hp)
                self.r600_holds[key] = row
                self.rows["r600_idle_holds"].append(row)
            row["count"] += 1
            row["hp_min"], row["hp_max"], row["last_hp"] = min(row["hp_min"], hp), max(row["hp_max"], hp), hp
            if binding not in row["motion_bindings"]:
                row["motion_bindings"].append(binding)
            # The producer can log only once per stamp despite holding many
            # frames. Count observed markers, never infer held frames or kills.
            return "r600_idle_holds", row
        if line.startswith(b"QA_R600_NATIVE_IDLE_REQUEST"):
            m = match(rb"QA_R600_NATIVE_IDLE_REQUEST room=600 stamp=(\d+) prior=([0-9a-fA-F]{8}) motion=(\d+) sequence=(\d+)")
            prior = int(m[2], 16)
            if prior & 0xff00ffff != 0x100:
                raise ValueError(f"invalid R600 idle predecessor on line {number}")
            return emit("r600_idle_requests", room="R600", stamp=reinforcement_stamp(m[1]), prior=prior,
                        motion=bounded(m[3], low=1), sequence=bounded(m[4], low=1))
        if line.startswith(b"QA_R600_APPROACH_DIRECTION"):
            m = match(rb"QA_R600_APPROACH_DIRECTION tick=(\d+) stamp=(\d+) orientation=(\d+)")
            # This logs the selected ray, not the requested direction mode4/5.
            # Its tick is the room-local QA counter, not a native sample tick.
            return emit("r600_approach_directions", room="R600", local_tick=bounded(m[1]),
                        stamp=reinforcement_stamp(m[2]), orientation=bounded(m[3], 3))
        if line.startswith(b"QA_R600_NATIVE_HP1_STATE"):
            m = match(rb"QA_R600_NATIVE_HP1_STATE room=600 t=(\d+) published=(\d+) positive_hp=(\d+) zero_hp=(\d+)")
            published, positive, zero = (bounded(v, 10) for v in m.groups()[1:])
            if positive + zero > published:
                raise ValueError(f"inconsistent R600 population on line {number}")
            # Counts cover only the QA producer's authenticated six or ten candidates.
            # They are not the room's total enemy count or a victory predicate.
            return emit("r600_population_observations", room="R600", local_tick=bounded(m[1]),
                        published=published, positive_hp=positive, zero_hp=zero)
        if line.startswith(b"QA_R600_NATIVE_HP1"):
            m = match(rb"QA_R600_NATIVE_HP1 room=600 t=(\d+) stamp=(\d+) dependency=([0-9a-fA-F]{1,8}) before=(\d+) after=1 state=([0-9a-fA-F]{1,8})")
            dep, state = int(m[3], 16), int(m[5], 16)
            if dep not in (0x201, 0x21a, 0x22c, 0x228) or state & 0xffff == 0x1101:
                raise ValueError(f"invalid R600 HP1 producer on line {number}")
            return emit("r600_hp_controls", room="R600", local_tick=bounded(m[1]),
                        stamp=reinforcement_stamp(m[2]), dependency=dep,
                        before=bounded(m[4], 0x7fff, 2), applied=1, state=state)
        if line.startswith(b"QA_R600_PLAYER_HP_LOCK"):
            m = match(rb"QA_R600_PLAYER_HP_LOCK room=600 t=(\d+) before=(\d+) after=(\d+)")
            before, applied = bounded(m[2], 0x7fff, 1), bounded(m[3], 5000, 1)
            if before >= applied:
                raise ValueError(f"invalid R600 player refill on line {number}")
            # This is a pre-frame refill, not a record of damage or invulnerability.
            return emit("r600_player_hp_locks", room="R600", local_tick=bounded(m[1]),
                        before=before, applied=applied)
        if line.startswith(b"QA_R803_LOW_HP"):
            m = match(rb"QA_R803_LOW_HP id=(\d+) before=(\d+) applied=1")
            return emit("r803_hp_controls", room="R803", stamp=bounded(m[1], 2),
                        before=bounded(m[2], 5000, 1), applied=1)
        if line.startswith(b"QA_R803_FORCE_BATTLE_CLEAR"):
            m = match(rb"QA_R803_FORCE_BATTLE_CLEAR count=(\d+)")
            return emit("r803_battle_clear_controls", room="R803", live_before=bounded(m[1], 64))
        if line.startswith(b"QA_R501_FORCE_BATTLE_CLEAR"):
            m = match(rb"QA_R501_FORCE_BATTLE_CLEAR count=(\d+)")
            return emit("r501_battle_clear_controls", room="R501", live_before=bounded(m[1], 64))
        if line.startswith(b"PRIVATE_R501_WIN"):
            match(rb"PRIVATE_R501_WIN ship clear 15")
            # The same marker also covers the later terminal-state override.
            # It proves neither 15 cannon hits nor a native victory predicate.
            return emit("r501_victory_controls", room="R501", forced_ship_count=15)
        if line.startswith(b"PRIVATE_R501_PULL"):
            match(rb"PRIVATE_R501_PULL open lever through original 1A4E00")
            return emit("r501_lever_controls", room="R501", entry="001A4E00")
        if line.startswith(b"QA_R501_SKIP_EVENT"):
            m = match(rb"QA_R501_SKIP_EVENT (5[aAbB])")
            return emit("r501_event_skip_controls", room="R501", event=m[1].decode().upper())
        if line.startswith(b"PRIVATE_R501_SHIP_BIT"):
            m = match(rb"PRIVATE_R501_SHIP_BIT bit=([01])")
            return emit("r501_task_slot_controls", room="R501", word="task_slot68", value=int(m[1]))
        if line.startswith((b"LAB_ROOM_PAD", b"LAB_REL_INPUT")):
            m = match(rb"LAB_(ROOM_PAD|REL_INPUT) room=([0-9a-fA-F]{1,4}) tick=(\d+) (offset|age)=(\d+) mask=([0-9a-fA-F]{1,4})")
            expected = b"offset" if m[1] == b"ROOM_PAD" else b"age"
            if m[4] != expected:
                raise ValueError(f"mismatched scripted input on line {number}")
            key = "scripted_room_inputs" if m[1] == b"ROOM_PAD" else "scripted_rel_inputs"
            return emit(key, room=room(m[2]), tick=bounded(m[3]),
                        **{expected.decode(): bounded(m[5]), "mask": int(m[6], 16)})
        if line.startswith(b"LAB_SWEEP_HP"):
            m = match(rb"LAB_SWEEP_HP room=([0-9a-fA-F]{1,4}) t=(\d+) id=(\d+) hp=(\d+) set=1")
            return emit("sweep_hp_controls", room=room(m[1]), tick=bounded(m[2]),
                        stamp=bounded(m[3], 62), before=bounded(m[4], 5000, 1), applied=1)
        if line.startswith(b"LAB_SWEEP_AIM"):
            m = match(rb"LAB_SWEEP_AIM room=([0-9a-fA-F]{1,4}) t=(\d+) id=(\d+) gap=(\d+) attempt=(\d+)")
            return emit("sweep_aim_controls", room=room(m[1]), tick=bounded(m[2]),
                        stamp=bounded(m[3], 62), gap=bounded(m[4], 500), attempt=bounded(m[5], low=1))
        if line.startswith(b"PRIVATE_ASSIST_HP"):
            m = match(rb"PRIVATE_ASSIST_HP (\{.*\})")
            row = json.loads(m[1])
            keys = ("work_clock", "room", "hp_before", "hp_stock", "hp_after")
            if (not isinstance(row, dict) or any(type(row.get(k)) is not int for k in keys)
                    or row["hp_stock"] != 0 or row["hp_after"] != 1
                    or not 0 < row["room"] <= 0xffff or not 0 <= row["hp_before"] <= 65535
                    or not 0 <= row["work_clock"] <= 0xffffffff):
                raise ValueError(f"invalid private health assist on line {number}")
            return emit("player_health_assists", **row)
        if line.startswith(b"LAB_SKIP_CUT_FX"):
            m = match(rb"LAB_SKIP_CUT_FX room=([0-9a-fA-F]{1,4}) cut=(\d+) row=(\d+) class=([0-9a-fA-F]{1,2})")
            kind = int(m[4], 16)
            if kind >= 64:
                raise ValueError(f"invalid skipped effect class on line {number}")
            return emit("effect_skip_controls", room=room(m[1]), cut=bounded(m[2]),
                        row=bounded(m[3]), effect_class=kind)
        if line.startswith(b"LAB_AMBIENT_SKIP"):
            m = match(rb"LAB_AMBIENT_SKIP room=([0-9a-fA-F]{1,4})")
            return emit("ambient_skip_controls", room=room(m[1]))
        if line.startswith(b"QA_GONDOLA_ACTION"):
            match(rb"QA_GONDOLA_ACTION room=800 jump=7 event=328 handler=2c2138")
            return emit("private_action_dispatches", room="R800", jump=7,
                        event="0328", handler="002C2138")
        if line.startswith(b"LAB_EVENT_CUT"):
            m = match(rb"LAB_EVENT_CUT (\d+) rows=(\d+)")
            # This is an observed effect-table index, NOT an event skip.
            return emit("event_effect_cut_observations", cut=bounded(m[1]), rows=bounded(m[2]))
        if line.startswith(b"LAB_CLEAR_802"):
            match(rb"LAB_CLEAR_802 bypass two waves and EV31")
            return emit("legacy_combat_bypass_controls", marker="LAB_CLEAR_802", room="R802",
                        bypassed_waves=2, bypassed_event="31", flags_written="E0000000")
        if line.startswith(b"LAB_FACTORY_BOSS_CLEAR"):
            m = match(rb"LAB_FACTORY_BOSS_CLEAR ([0-9a-fA-F]{1,4})")
            target = room(m[1])
            if target not in ("R401", "R403", "R406"):
                raise ValueError(f"invalid factory boss control room on line {number}")
            return emit("legacy_combat_bypass_controls", marker="LAB_FACTORY_BOSS_CLEAR",
                        room=target, flags_written="C0000000")
        if line.startswith(b"LAB_FACTORY_LAMPS"):
            match(rb"LAB_FACTORY_LAMPS doors=1 lamps=7")
            # lamps=7 is the reported mask, not evidence of seven completed lamps.
            return emit("legacy_lamp_bypass_controls", marker="LAB_FACTORY_LAMPS", room="R404",
                        reported_doors=1, lamp_mask=7, flags_written="F8000000")
        if line.startswith(b"LAB_SHORT_700"):
            match(rb"LAB_SHORT_700 skip towers to 26BC")
            return emit("legacy_route_bypass_requests", marker="LAB_SHORT_700", room="R700",
                        destination="R702", continuation="26BC", request_only=True)
        if line.startswith(b"LAB_SKIP_REQUEST"):
            m = match(rb"LAB_SKIP_REQUEST event=([0-9a-fA-F]{1,4}) f=(\d+\.\d) flags=([0-9a-fA-F]{1,8})")
            frame = float(m[2])
            if not 0 <= frame <= 0xffffffff:
                raise ValueError(f"invalid event skip frame on line {number}")
            # The source ORs the skip INPUT. It does not report a completed skip
            # or contain a room. Retain explicit observation provenance instead
            # of deriving a room from an event that may span multiple rooms.
            return emit("event_skip_requests", marker="LAB_SKIP_REQUEST",
                        room=self.last_native_room, room_basis="last_native_state" if self.last_native_room else "unobserved",
                        sample_tick=self.last_native_tick, event=f"{int(m[1], 16):02X}",
                        frame=frame, flags=f"{int(m[3], 16):08X}", request_only=True)
        if line.startswith(b"LAB_SKIP_STAFF"):
            match(rb"LAB_SKIP_STAFF R023 movie1 to fade")
            return emit("staff_skip_requests", marker="LAB_SKIP_STAFF", room="R023",
                        movie=1, continuation="fade", request_only=True)
        # Surface additional known control families and future AGENT helpers
        # for review. Do not guess their effects or count them as victories.
        suspicious = (b"AGENT_", b"LAB_SKIP_", b"LAB_FORCE_", b"LAB_ALL_CLEAR", b"LAB_CHEAT",
                      b"LAB_FACTORY_BOSS_CLEAR", b"LAB_CLEAR_", b"LAB_ESCORT_HP", b"LAB_REPATH_HP",
                      b"LAB_STOCK", b"LAB_REFILL_", b"LAB_RNG_ADVANCE", b"LAB_REL_MT", b"LAB_DEV_MT",
                      b"LAB_MT203", b"LAB_MT_AFTER_EV07", b"LAB_FREEZE_POST", b"LAB_FROZEN_MOVE",
                      b"LAB_SHIFT_INPUT", b"LAB_SHORT_700", b"LAB_EARLY_BOSS_WAIT", b"LAB_EM60_WAIT",
                      b"PRIVATE_R103_BOSS_HP", b"PRIVATE_R104_BOSS_HP", b"PRIVATE_R104_RANK",
                      b"PRIVATE_R104_ATTACK_POSE", b"PRIVATE_R101_SPAWN_SHIFT", b"PRIVATE_R101_WORD",
                      b"PRIVATE_R102_WORD", b"PRIVATE_R103_WORD", b"LAB_NO203_", b"LAB_NO_203_",
                      b"LAB_OM_SKIPPED", b"LAB_PL_CAPTURE_FX", b"LAB_HOLD_KO", b"LAB_HIT ",
                      b"LAB_GRAB_DROP", b"LAB_R104_OVERRIDE", b"LAB_R104_CHOICE", b"LAB_R203_COOL",
                      b"LAB_ALIGN_", b"LAB_AIM ", b"LAB_TARGET", b"LAB_WARP ", b"LAB_POS ",
                      b"LAB_SELECT ", b"LAB_DIRECT ", b"LAB_MOVE_604_AT2", b"LAB_LEGACY_ROOM_AGE",
                      b"LAB_HOME68_", b"LAB_HOME71_", b"LAB_QA_FADE", b"LAB_CHOOSE_NEXT")
        if (line.startswith(suspicious) or
                (line.startswith(b"QA_R600_") and not line.startswith(b"QA_R600_FORCE_REINFORCEMENTS_CLEARED"))):
            return emit("unclassified_private_assistance", marker=line.split(b" ", 1)[0].decode(),
                        raw=line.decode("utf-8", errors="replace"))
        return None

    def legacy_marker_counts(self):
        # A single override may log both its name and LAB_FLAGS.
        # Keep marker counts separate from mutations and gameplay results.
        names = ("LAB_CLEAR_802", "LAB_FACTORY_BOSS_CLEAR", "LAB_FACTORY_LAMPS",
                 "LAB_SHORT_700", "LAB_SKIP_REQUEST", "LAB_SKIP_STAFF")
        keys = ("legacy_combat_bypass_controls", "legacy_lamp_bypass_controls",
                "legacy_route_bypass_requests", "event_skip_requests", "staff_skip_requests")
        report = {}
        for name in names:
            rows = [row for key in keys for row in self.rows[key] if row["marker"] == name]
            report[name] = dict(count=len(rows), unit="marker_occurrences",
                                by_room=dict(Counter(row["room"] or "unobserved" for row in rows)),
                                overlaps_lab_flags=name in names[:3])
        return report

    def has_records(self):
        return any(self.rows.values())


def audit(lines):
    private_assistance = PrivateAssistanceChecks()
    key_gates = KeyGateChecks()
    r702_live = R702LiveChecks()
    r600_live = ReinforcementChecks(0x600, R600_REINFORCEMENT_WAVES, 0x20d)
    rows = Counter()
    placements = Counter()
    observed = {}
    samples = Counter()
    seen = set()
    previous = {}
    hits = []
    hp_assisted_instances, hp_assisted_transitions = set(), []
    pending_spawn_hp = {}
    r600_actors, r600_runtime = {}, None
    jumps = []
    bypassed_modules, scripted_poses = [], []
    room_flag_writes, forced_reinforcement_clears = [], []
    forced = []
    reductions = []
    waves = []
    rng_replays, room_clock_edits = [], []
    transform_wait_controls, input_stop_controls, extra_input_retimings = [], [], []
    repositioned = []
    pending_boss = None
    tracking = {}
    player = PlayerChecks()
    sample_key, live_stamps = None, set()
    pending = None
    for line_number, line in enumerate(lines, 1):
        if line.startswith(STATE):
            native_state = json.loads(line[len(STATE):])
            r600_live.state(native_state)
            private_assistance.state(native_state)
            if native_state.get("room") == 0x600:
                r600_runtime = {key: native_state[key] for key in ("tick", "state", "frontier", "player")
                                if key in native_state}
        key_gates.event(line, line_number)
        r702_live.event(line.rstrip(), line_number)
        assistance = private_assistance.event(line, line_number)
        if assistance:
            kind, row = assistance
            r600_live.control(kind, row)
            if kind in ("checkpoint_join_controls", "checkpoint_ready_mismatches"):
                previous.clear()
                tracking.clear()
                hp_assisted_instances.clear()
                pending_spawn_hp.clear()
                sample_key, live_stamps = None, set()
                player.pending = None
            elif kind in ("room_reset_controls", "r501_battle_clear_controls",
                          "r501_victory_controls", "r803_battle_clear_controls", "legacy_combat_bypass_controls"):
                # Resets and forced clears invalidate the prior HP samples in this room.
                target = int(row["room"][1:], 16)
                pending_spawn_hp = {key: value for key, value in pending_spawn_hp.items() if key[0] != target}
                previous = {key: sample for key, sample in previous.items() if key[0] != target}
                tracking = {key: edit for key, edit in tracking.items() if key[0] != target}
                hp_assisted_instances = {key for key in hp_assisted_instances if key[0] != target}
                if sample_key and sample_key[0] == target:
                    sample_key, live_stamps = None, set()
            elif kind == "r803_hp_controls" and row["before"] > row["applied"]:
                # HUD setup edits three actors before any one of them is sampled again.
                if sample_key and sample_key[0] == 0x803:
                    _, prior_tick, epoch = sample_key
                    candidates = [key for key, value in previous.items()
                                  if key[:2] == (0x803, epoch) and key[3] == row["stamp"]
                                  and value == (prior_tick, row["before"])]
                    if len(candidates) == 1:
                        pending_spawn_hp[candidates[0]] = prior_tick + 1, row
            elif kind == "r600_hp_controls":
                # Marker t is room-local, while native samples use replay ticks.
                # Bind only a unique immediately preceding same-visit instance.
                if sample_key and sample_key[0] == 0x600:
                    _, prior_tick, epoch = sample_key
                    candidates = [key for key, value in previous.items()
                                  if key[:2] == (0x600, epoch) and key[3:] == (row["stamp"], row["dependency"])
                                  and value == (prior_tick, row["before"])]
                    if len(candidates) == 1:
                        pending_spawn_hp[candidates[0]] = prior_tick + 1, row
            elif kind == "sweep_hp_controls" and row["before"] > row["applied"]:
                candidates = [key for key, (tick, hp) in previous.items()
                              if f"R{key[0]:03X}" == row["room"] and key[3] == row["stamp"]
                              and tick <= row["tick"] <= tick + 1 and hp == row["before"]]
                if candidates:
                    latest = max(previous[key][0] for key in candidates)
                    exact = [key for key in candidates if previous[key][0] == latest]
                    if len(exact) == 1:
                        hp_assisted_instances.add(exact[0])
            continue
        if line.startswith(b"LAB_BYPASS_REL"):
            match = re.fullmatch(rb"LAB_BYPASS_REL ([0-9a-fA-F]{1,4})", line.rstrip())
            if not match:
                raise ValueError(f"invalid room module bypass on line {line_number}")
            bypassed_modules.append(f"R{int(match[1], 16):03X}")
        elif line.startswith(b"LAB_FLAGS"):
            match = re.fullmatch(rb"LAB_FLAGS room=([0-9a-fA-F]{1,4}) old=([0-9a-fA-F]{8}) flags=([0-9a-fA-F]{8})", line.rstrip())
            if not match:
                raise ValueError(f"invalid room flag write on line {line_number}")
            room_flag_writes.append(dict(room=f"R{int(match[1], 16):03X}", before=match[2].decode().upper(),
                                         after=match[3].decode().upper()))
        elif line.startswith(b"QA_R600_FORCE_REINFORCEMENTS_CLEARED"):
            match = re.fullmatch(rb"QA_R600_FORCE_REINFORCEMENTS_CLEARED flags=([0-9a-fA-F]{8})", line.rstrip())
            if not match or int(match[1], 16) & 0x60000000 != 0x60000000:
                raise ValueError(f"invalid reinforcement override on line {line_number}")
            forced_reinforcement_clears.append(dict(room="R600", after=match[1].decode().upper()))
            r600_live.reset("forced_reinforcement_clear")
            # A flag override is assistance, never evidence of a combat death.
            previous = {key: value for key, value in previous.items() if key[0] != 0x600}
            tracking = {key: value for key, value in tracking.items() if key[0] != 0x600}
            pending_spawn_hp = {key: value for key, value in pending_spawn_hp.items() if key[0] != 0x600}
            hp_assisted_instances = {key for key in hp_assisted_instances if key[0] != 0x600}
            if sample_key and sample_key[0] == 0x600:
                sample_key, live_stamps = None, set()

        elif line.startswith(b"QA_ROOM_POSE"):
            match = re.fullmatch(rb"QA_ROOM_POSE room=([0-9a-fA-F]{1,4}) t=(\d+) xyz=[^ ]+ yaw=[^ ]+", line.rstrip())
            if not match:
                raise ValueError(f"invalid pose marker on line {line_number}")
            scripted_poses.append(dict(room=f"R{int(match[1], 16):03X}", tick=int(match[2])))
        elif line.rstrip() == b"LAB_TRIGGER room=702 z=10":
            visit = r702_live.current
            # A trigger following a pre-defeat mask is an assisted visit.
            if (visit and visit.get("declared_mask") and visit["room_epoch"] is not None
                    and not visit["force_all"] and not waves):
                waves.append(dict(natural_entry=visit["mask"] == 0, room_epoch=visit["room_epoch"],
                                  premarked_mask=visit["mask"], marked=[], reductions=[]))
        elif line.startswith((b"LAB_WAVE ", b"LAB_WAVE_", b"LAB_702_ACTION ", b"LAB_SHORT_702 ")):
            wave_event(line.rstrip(), waves, line_number)
        elif line.startswith(b"LAB_TRANSFORM_WAIT"):
            match = re.fullmatch(rb"LAB_TRANSFORM_WAIT room=([0-9a-fA-F]{1,4}) old=(\d+)", line.rstrip())
            if not match or not 0 < int(match[1], 16) <= 0xffff or int(match[2]) > 255:
                raise ValueError(f"invalid transform wait control on line {line_number}")
            # This developer manager edit proves neither a transform nor a kill.
            transform_wait_controls.append(dict(room=f"R{int(match[1], 16):03X}", old=int(match[2])))
        elif line.startswith(b"LAB_STOP_INPUT"):
            match = re.fullmatch(rb"LAB_STOP_INPUT room=([0-9a-fA-F]{1,4}) t=(\d+)", line.rstrip())
            if not match or not 0 < int(match[1], 16) <= 0xffff or int(match[2]) > 0xffffffff:
                raise ValueError(f"invalid input stop control on line {line_number}")
            input_stop_controls.append(dict(room=f"R{int(match[1], 16):03X}", local_tick=int(match[2])))
        elif line.startswith(b"LAB_RETIME_RECORDED_EXTRA_INPUT"):
            match = re.fullmatch(rb"LAB_RETIME_RECORDED_EXTRA_INPUT ordinal=(\d+) from=(\d+) to=(\d+)", line.rstrip())
            if not match or any(int(v) > 0xffffffff for v in match.groups()):
                raise ValueError(f"invalid extra input retiming on line {line_number}")
            ordinal, before, after = map(int, match.groups())
            extra_input_retimings.append(dict(ordinal=ordinal, from_tick=before, to_tick=after))
        elif line.startswith(b"LAB_ROOM_CLOCK"):
            match = re.fullmatch(rb"LAB_ROOM_CLOCK room=([0-9a-fA-F]{1,4}) prior=(\d+) now=(\d+) epoch=(\d+)", line.rstrip())
            if not match or not int(match[1], 16) or any(int(v) > 0xffffffff for v in match.groups()[1:]):
                raise ValueError(f"invalid room clock on line {line_number}")
            before, after, epoch = map(int, match.groups()[1:])
            room_clock_edits.append(dict(room=f"R{int(match[1], 16):03X}", before=before, after=after, host_tick=epoch))
        elif line.startswith(b"LAB_MT_REPLAY "):
            match = re.fullmatch(rb"LAB_MT_REPLAY ([0-9a-fA-F]{1,4}) (\d+)", line.rstrip())
            if not match or int(match[2]) > 624:
                raise ValueError(f"invalid RNG replay on line {line_number}")
            rng_replays.append(dict(room=f"R{int(match[1], 16):03X}", index=int(match[2])))
        elif line.startswith(b"LAB_DEV_APPROACH "):
            match = re.fullmatch(rb"LAB_DEV_APPROACH t=(\d+) target=(\d+) gap=(\d+)", line.rstrip())
            if not match or not waves or not ("start" in waves[-1] or "room_epoch" in waves[-1]):
                raise ValueError(f"invalid arena positioning on line {line_number}")
            tick, stamp, gap = map(int, match.groups())
            if tick < 1 or stamp > 11 or gap < 1:
                raise ValueError(f"invalid arena positioning on line {line_number}")
            repositioned.append(dict(room="R702", visit=len(waves), local_tick=tick,
                                     target=stamp, distance=gap / 100))
        elif line.startswith(b"LAB_DEV_FOLLOW "):
            match = re.fullmatch(rb"LAB_DEV_FOLLOW room=(703|704|804) t=(\d+) gap=(\d+)", line.rstrip())
            if not match or int(match[2]) < 45 or not 0 < int(match[3]) <= 600:
                raise ValueError(f"invalid boss positioning on line {line_number}")
            repositioned.append(dict(room="R" + match[1].decode("ascii"), local_tick=int(match[2]),
                                     target=0, distance=int(match[3]) / 100))
        elif line.startswith(b"LAB_NEAR "):
            match = re.fullmatch(rb"LAB_NEAR room=([0-9a-fA-F]{1,4}) distance=(\d+(?:\.\d+)?)", line.rstrip())
            if not match:
                raise ValueError(f"invalid positioning on line {line_number}")
            repositioned.append(dict(room=f"R{int(match[1], 16):03X}", distance=float(match[2])))
        elif line.startswith(b"LAB_BOSS_HP "):
            match = LOW_BOSS.fullmatch(line.rstrip())
            if not match or not 0 < int(match[3]) < int(match[2]) <= 65535:
                raise ValueError(f"invalid boss HP reduction on line {line_number}")
            pending_boss = dict(room=f"R{int(match[1], 16):03X}", before=int(match[2]),
                                applied=int(match[3]))
            reductions.append(pending_boss)
            tracking.clear()
        elif line.startswith(b"LAB_PL_HP "):
            player.hit(line, line_number)
        elif player.pending and line.startswith(STATE):
            player.state(line)
        elif line.startswith(b"LAB_DEFEATED "):
            match = MASK.fullmatch(line.rstrip())
            if not match:
                raise ValueError(f"invalid encounter mask on line {line_number}")
            room, count, mask = match.groups()
            room = int(room, 16)
            mask = int(mask, 16)
            if room == 0x600 and mask:
                r600_live.reset("predefeat_mask")
            placements[room] += int(count)
            for bit in range(min(int(count), 64)):
                if (mask >> bit) & 1:
                    rows[room] += 1
                    seen.add((room, bit))
        elif line.startswith(b"LAB_JMP "):
            player.pending = None
            match = JUMP.fullmatch(line.rstrip())
            if not match:
                raise ValueError(f"invalid door attempt on line {line_number}")
            room, jump, delay = match.groups()
            pending = dict(room=f"R{int(room, 16):03X}", jump=int(jump), delay=int(delay),
                           result=None, pc=None)
            # Only include actor samples from the last observed active tick.
            # Missing evidence and an observed frame with no positive HP differ.
            state = key_gates.state_row
            if (state and state["room"] == int(room, 16) and state["state"] == 4 and sample_key
                    and sample_key[:2] == (state["room"], state["tick"])):
                pending.update(sample_tick=sample_key[1], room_epoch=sample_key[2],
                               positive_hp_stamps=sorted(live_stamps))
            jumps.append(pending)
        elif line.startswith(b"LAB: direct 2C4510->1FFE60"):
            if (pending is None or pending.get("indexed") or
                    line.rstrip() != b"LAB: direct 2C4510->1FFE60 indexed transition, no event"):
                raise ValueError(f"unpaired or invalid indexed jump on line {line_number}")
            pending["indexed"] = True
        elif line.startswith(b"LAB_4 door callback"):
            match = DOOR.fullmatch(line.rstrip())
            if not match or pending is None:
                raise ValueError(f"unpaired or invalid door callback on line {line_number}")
            pending.update(result=int(match[1]), pc=f"{int(match[2], 16):08X}")
            pending = None
        elif line.startswith(b"LAB_FINISH_LIVE "):
            pending_boss = None
            tracking.clear()
            player.pending = None
            match = FINISH.fullmatch(line.rstrip())
            if not match:
                raise ValueError(f"invalid assisted finish on line {line_number}")
            if int(match[1], 16) == 0x600:
                r600_live.reset("forced_live_finish")
            forced.append(dict(room=f"R{int(match[1], 16):03X}", frames=int(match[2]),
                               hp=int(match[3]), state=f"{int(match[4], 16):08X}"))
        elif line.startswith(ACTOR):
            record = json.loads(line[len(ACTOR):])
            keys = ("tick", "room", "room_epoch", "handle", "stamp", "dependency", "hp")
            if not isinstance(record, dict) or any(type(record.get(k)) is not int for k in keys):
                raise ValueError(f"invalid enemy state on line {line_number}")
            tick, room, epoch, handle, stamp, dep, hp = (record[k] for k in keys)
            if room == 0x600 and stamp in R600_REINFORCEMENT_STAMPS and dep in (0x201, 0x21a, 0x22c, 0x228):
                # Preserve raw state/flags. Zero HP alone cannot certify death,
                # retirement, rewards, a room-wide clear, or an unlocked exit.
                identity = (epoch, handle, stamp, dep)
                r600_actors[identity] = {k: record[k] for k in
                    ("tick", "room_epoch", "handle", "stamp", "dependency", "hp", "state", "actor_flags")
                    if k in record}
            r702_live.sample(record)
            player.epoch[room] = epoch
            player.confirm(room)
            if sample_key != (room, tick, epoch):
                sample_key, live_stamps = (room, tick, epoch), set()
            if hp > 0 and handle > 0:
                live_stamps.add(stamp)
            key = (room, epoch, handle, stamp, dep)
            # This hook changes slot zero. Require an observed before/after pair,
            # then an unbroken sequence for the same live instance.
            if pending_boss and stamp == 0:
                edit = pending_boss
                pending_boss = None
                if (edit["room"] == f"R{room:03X}" and hp == edit["applied"] and
                        previous.get(key) == (tick - 1, edit["before"])):
                    edit["observed_tick"] = tick
                    tracking[key] = edit
                    hp_assisted_instances.add(key)
            if key in pending_spawn_hp:
                expected_tick, edit = pending_spawn_hp.pop(key)
                if tick == expected_tick and hp == edit["applied"]:
                    edit["observed_tick"] = tick
                    hp_assisted_instances.add(key)
            observed.setdefault(room, set()).add(stamp)
            samples[room] += 1
            if key in previous:
                last, old_hp = previous[key]
                if tick <= last:
                    raise ValueError(f"out-of-order enemy on line {line_number}")
                if tick != last + 1 or hp > old_hp:
                    tracking.pop(key, None)
                    hp_assisted_instances.discard(key)
                if tick == last + 1 and old_hp > 0 and hp == 0:
                    if key in tracking:
                        tracking.pop(key)["zero_tick"] = tick
                    hits.append(dict(room=f"R{room:03X}", tick=tick, stamp=stamp, dependency=dep))
                    if key in hp_assisted_instances:
                        hp_assisted_transitions.append(dict(hits[-1]))
            r600_live.sample(record, key in hp_assisted_instances)
            previous[key] = (tick, hp)
    if not previous and not seen and not jumps and not forced and not player.hits and not r702_live.controls and not key_gates.visits and not private_assistance.has_records() and not forced_reinforcement_clears:
        raise ValueError("no enemy or pre-defeat records")
    r600_assistance = []
    for number, stamps in enumerate(R600_REINFORCEMENT_WAVES, 1):
        hp = [row for row in private_assistance.rows["r600_hp_controls"] if row["stamp"] in stamps]
        writes = [row for row in private_assistance.rows["sweep_hp_controls"]
                  if row["room"] == "R600" and row["stamp"] in stamps]
        aims = [row for row in private_assistance.rows["sweep_aim_controls"]
                if row["room"] == "R600" and row["stamp"] in stamps]
        r600_assistance.append(dict(wave=number, hp_modification_markers=len(hp),
            observed_hp_modification_markers=sum("observed_tick" in row for row in hp),
            marker_hp_removed=sum(row["before"]-row["applied"] for row in hp),
            sweep_hp_write_markers=len(writes),
            sweep_marker_hp_removed=sum(max(0, row["before"]-row["applied"]) for row in writes),
            scripted_aim_attempts=len(aims), scripted_aim_target_stamps=sorted({row["stamp"] for row in aims})))
    coverage = {}
    for room in sorted(placements.keys() | observed.keys()):
        stamps = sorted(observed.get(room, ()))
        coverage[f"R{room:03X}"] = dict(placements=placements.get(room), masked=rows[room],
                                       samples=samples[room], stamps=stamps)
    return dict(masked_rows=sum(rows.values()), distinct_room_rows=len(seen),
                masked_by_room={f"R{k:03X}": v for k, v in rows.most_common()},
                **private_assistance.rows,
                legacy_control_marker_counts=private_assistance.legacy_marker_counts(),
                r600_reinforcement_actor_observations=list(r600_actors.values()),
                r600_reinforcement_visits=r600_live.report(),
                r600_reinforcement_assistance=r600_assistance,
                r600_last_runtime_observation=r600_runtime,
                r600_reinforcement_zero_hp_observations=[row for row in hits
                    if row["room"] == "R600" and row["stamp"] in R600_REINFORCEMENT_STAMPS
                    and row["dependency"] in (0x201, 0x21a, 0x22c, 0x228)],
                hp_assisted_transitions=hp_assisted_transitions,
                forced_live_finishes=forced, door_attempts=len(jumps),
                indexed_jump_attempts=sum(bool(j.get("indexed")) for j in jumps),
                door_observations=jumps, bypassed_modules=bypassed_modules,
                scripted_poses=scripted_poses, room_flag_writes=room_flag_writes,
                forced_reinforcement_clears=forced_reinforcement_clears,
                boss_hp_reductions=reductions,
                transform_wait_controls=transform_wait_controls, input_stop_controls=input_stop_controls,
                extra_input_retimings=extra_input_retimings, room_clock_edits=room_clock_edits,
                r702_wave_visits=waves, rng_replays=rng_replays, approach_adjustments=repositioned,
                final_live_controls=r702_live.controls, r702_live_visits=r702_live.report(),
                key_gate_visits=key_gates.report(),
                player_hit_checks=player.hits,
                same_room_restarts=sum("new_epoch" in hit for hit in player.hits),
                failed_or_unanswered_doors=[row for row in jumps if row["result"] != 0],
                observed_by_room=coverage,
                unmasked_without_samples=[name for name, data in coverage.items()
                                          if data["placements"] and data["masked"] == 0
                                          and not data["samples"]],
                consecutive_zero_hp=len(hits), transitions=hits)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path, help="One native replay log with enemy observations")
    args = parser.parse_args()
    try:
        with args.log.open("rb") as stream:
            print(json.dumps(audit(stream), indent=2))
    except (OSError, ValueError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
