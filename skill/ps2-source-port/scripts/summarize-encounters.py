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
        visits.append(dict(start=int(match[1]), marked=[], reductions=[]))
        return
    if line.startswith(b"LAB_WAVE_ADX "):
        return
    if not visits or "start" not in visits[-1]:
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


def audit(lines):
    rows = Counter()
    placements = Counter()
    observed = {}
    samples = Counter()
    seen = set()
    previous = {}
    hits = []
    jumps = []
    forced = []
    reductions = []
    waves = []
    rng_replays = []
    repositioned = []
    pending_boss = None
    tracking = {}
    player = PlayerChecks()
    pending = None
    for line_number, line in enumerate(lines, 1):
        if line.startswith((b"LAB_WAVE ", b"LAB_WAVE_", b"LAB_702_ACTION ", b"LAB_SHORT_702 ")):
            wave_event(line.rstrip(), waves, line_number)
        elif line.startswith(b"LAB_MT_REPLAY "):
            match = re.fullmatch(rb"LAB_MT_REPLAY ([0-9a-fA-F]{1,4}) (\d+)", line.rstrip())
            if not match or int(match[2]) > 624:
                raise ValueError(f"invalid RNG replay on line {line_number}")
            rng_replays.append(dict(room=f"R{int(match[1], 16):03X}", index=int(match[2])))
        elif line.startswith(b"LAB_DEV_APPROACH "):
            match = re.fullmatch(rb"LAB_DEV_APPROACH t=(\d+) target=(\d+) gap=(\d+)", line.rstrip())
            if not match or not waves or "start" not in waves[-1]:
                raise ValueError(f"invalid arena positioning on line {line_number}")
            tick, stamp, gap = map(int, match.groups())
            if tick < 1 or stamp > 11 or gap < 1:
                raise ValueError(f"invalid arena positioning on line {line_number}")
            repositioned.append(dict(room="R702", visit=len(waves), local_tick=tick,
                                     target=stamp, distance=gap / 100))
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
            jumps.append(pending)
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
            player.epoch[room] = epoch
            player.confirm(room)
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
    if not previous and not seen and not jumps and not forced and not player.hits:
        raise ValueError("no enemy or pre-defeat records")
    coverage = {}
    for room in sorted(placements.keys() | observed.keys()):
        stamps = sorted(observed.get(room, ()))
        coverage[f"R{room:03X}"] = dict(placements=placements.get(room), masked=rows[room],
                                       samples=samples[room], stamps=stamps)
    return dict(masked_rows=sum(rows.values()), distinct_room_rows=len(seen),
                masked_by_room={f"R{k:03X}": v for k, v in rows.most_common()},
                forced_live_finishes=forced, door_attempts=len(jumps),
                boss_hp_reductions=reductions,
                r702_wave_visits=waves, rng_replays=rng_replays, approach_adjustments=repositioned,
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
