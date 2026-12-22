"""Count assisted pre-defeats separately from native enemy HP transitions."""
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
    if not visits or not ("start" in visits[-1] or visits[-1].get("natural_entry")):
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
    elif edit and int(edit[2]) < 12 and 1 < int(edit[3]) <= 65535:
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


def audit(lines):
    key_gates = KeyGateChecks()
    r702_live = R702LiveChecks()
    rows = Counter()
    placements = Counter()
    observed = {}
    samples = Counter()
    seen = set()
    previous = {}
    hits = []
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
        key_gates.event(line, line_number)
        r702_live.event(line.rstrip(), line_number)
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
        elif line.startswith(b"QA_ROOM_POSE"):
            match = re.fullmatch(rb"QA_ROOM_POSE room=([0-9a-fA-F]{1,4}) t=(\d+) xyz=[^ ]+ yaw=[^ ]+", line.rstrip())
            if not match:
                raise ValueError(f"invalid pose marker on line {line_number}")
            scripted_poses.append(dict(room=f"R{int(match[1], 16):03X}", tick=int(match[2])))
        elif line.rstrip() == b"LAB_TRIGGER room=702 z=10":
            visit = r702_live.current
            # Natural room trigger is not a private LAB_WAVE start. Require an
            # explicit zero pre-defeat mask plus an observed R702 room epoch.
            if (visit and visit.get("declared_mask") and visit["mask"] == 0
                    and visit["room_epoch"] is not None and not visit["force_all"] and not waves):
                waves.append(dict(natural_entry=True, room_epoch=visit["room_epoch"],
                                  marked=[], reductions=[]))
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
            if not match or not waves or not ("start" in waves[-1] or waves[-1].get("natural_entry")):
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
            forced.append(dict(room=f"R{int(match[1], 16):03X}", frames=int(match[2]),
                               hp=int(match[3]), state=f"{int(match[4], 16):08X}"))
        elif line.startswith(ACTOR):
            record = json.loads(line[len(ACTOR):])
            keys = ("tick", "room", "room_epoch", "handle", "stamp", "dependency", "hp")
            if not isinstance(record, dict) or any(type(record.get(k)) is not int for k in keys):
                raise ValueError(f"invalid enemy state on line {line_number}")
            tick, room, epoch, handle, stamp, dep, hp = (record[k] for k in keys)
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
            observed.setdefault(room, set()).add(stamp)
            samples[room] += 1
            if key in previous:
                last, old_hp = previous[key]
                if tick <= last:
                    raise ValueError(f"out-of-order enemy on line {line_number}")
                if tick != last + 1 or hp > old_hp:
                    tracking.pop(key, None)
                if tick == last + 1 and old_hp > 0 and hp == 0:
                    if key in tracking:
                        tracking.pop(key)["zero_tick"] = tick
                    hits.append(dict(room=f"R{room:03X}", tick=tick, stamp=stamp, dependency=dep))
            previous[key] = (tick, hp)
    if not previous and not seen and not jumps and not forced and not player.hits and not r702_live.controls and not key_gates.visits:
        raise ValueError("no enemy or pre-defeat records")
    coverage = {}
    for room in sorted(placements.keys() | observed.keys()):
        stamps = sorted(observed.get(room, ()))
        coverage[f"R{room:03X}"] = dict(placements=placements.get(room), masked=rows[room],
                                       samples=samples[room], stamps=stamps)
    return dict(masked_rows=sum(rows.values()), distinct_room_rows=len(seen),
                masked_by_room={f"R{k:03X}": v for k, v in rows.most_common()},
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
