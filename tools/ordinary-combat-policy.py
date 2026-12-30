"""Bounded ordinary-pad combat policy for an existing route_session.

Start record-waypoint-pad.py with a fresh route config whose route is [].
Then attach this client to that output directory. It launches no game, reads
only current ready previews, and sends ordinary pad/walk commands through the
existing session protocol. The recorder retains applied inputs and performs
its own stock replay checks. Policy journals are diagnostic, not verification.

No room/actor lists, health writes, defeat marks, automatic exits or continues.
The default entries cover idle, forward running and Square chains.
Override them with repeated --control-entry arguments.
"""
import argparse
import json
import math
from pathlib import Path
import time
import route_session as session

SQUARE = 0x4000  # native_input.c physical XInput mapping
CONTROL_ENTRIES = (0x10be18, 0x10c5a8, 0x10d3a8)


def point(value):
    return (isinstance(value, list) and len(value) == 3 and
            all(type(v) in (int, float) and math.isfinite(v) for v in value))


class Policy:
    def __init__(self, room, entries=CONTROL_ENTRIES, reach=1.45, frames=10,
                 clear_ticks=120, stall_ticks=600, max_ticks=6000):
        if (type(room) is not int or not 0 <= room <= 65535 or
                not entries or any(type(x) is not int or not 0 <= x <= 0xffffffff for x in entries) or
                not math.isfinite(reach) or not 0.2 <= reach <= 4 or
                type(frames) is not int or not 2 <= frames <= 60 or
                any(type(x) is not int or x <= 0 for x in (clear_ticks, stall_ticks, max_ticks))):
            raise ValueError('invalid policy bounds')
        self.room, self.entries, self.reach, self.frames = room, set(entries), reach, frames
        self.clear_ticks, self.stall_ticks, self.max_ticks = clear_ticks, stall_ticks, max_ticks
        self.first = self.last = self.progress = self.clear = None
        self.hp = {}
        self.saw_live = False
        self.last_position = None
        self.attack_next = True
        self.epoch = None

    def decide(self, ready):
        tick, remaining = ready['tick'], ready['remaining']
        if (type(tick) is not int or tick < 0 or type(remaining) is not int or remaining < 0 or
                (self.last is not None and tick <= self.last)):
            raise ValueError('nonmonotonic or invalid boundary')
        if self.first is None:
            self.first = self.progress = tick
        self.last = tick
        def finish(reason):
            return {'finish': True}, reason
        if remaining == 0 or tick - self.first >= self.max_ticks:
            return finish('budget')
        p = ready.get('preview', {})
        if not isinstance(p, dict):
            raise ValueError('invalid preview')
        if p.get('room') != self.room:
            return finish('room-changed-or-unobserved')
        player = p.get('player')
        if (not isinstance(player, list) or len(player) < 6 or
                any(type(v) is not int or v < 0 for v in player[:6])):
            return finish('missing-player-state')
        if player[0] == 0:
            return finish('ko')
        if tick - self.progress >= self.stall_ticks:
            return finish('no-damage-or-movement-progress')
        n = min(self.frames, remaining, self.max_ticks - (tick - self.first))
        neutral = {'frames': n}
        enemies = p.get('enemies')
        if (not isinstance(enemies, list) or not point(p.get('xyz')) or
                any(not isinstance(e, dict) or type(e.get('stamp')) is not int or
                    type(e.get('hp')) is not int or e['hp'] < 0 or not point(e.get('xyz'))
                    for e in enemies) or len({e['stamp'] for e in enemies}) != len(enemies)):
            self.clear = None
            return neutral, 'wait-complete-observation'
        epoch = p.get('room_epoch')
        if type(epoch) is not int or epoch < 0:
            self.clear = None
            return neutral, 'wait-room-epoch'
        if self.epoch is not None and epoch != self.epoch:
            return finish('room-epoch-changed')
        self.epoch = epoch
        if p.get('frontier') != '00000000':
            return finish('frontier-or-missing-frontier')
        if p.get('game_state') != 4:
            self.clear = None
            return neutral, 'wait-gameplay'
        live = [e for e in enemies if e['hp'] > 0]
        current = {e['stamp']: e['hp'] for e in enemies}
        if any(k in self.hp and hp < self.hp[k] for k, hp in current.items()):
            self.progress = tick
        self.hp = current
        if not live:
            if not self.saw_live:
                return neutral, 'wait-first-live-enemy'
            if self.clear is None:
                self.clear = tick
            if tick - self.clear >= self.clear_ticks:
                return finish('observed-roster-clear-exit-not-attempted')
            return neutral, 'wait-roster-clear'
        self.saw_live, self.clear = True, None
        xyz = p['xyz']
        if self.last_position is None or math.hypot(xyz[0]-self.last_position[0], xyz[2]-self.last_position[2]) >= 0.25:
            self.last_position, self.progress = xyz[:], tick
        # Unknown/recovery/KO animation entries get neutral input, never guessed control.
        if player[2] not in self.entries:
            return neutral, 'wait-noncontrollable-entry'
        target = min(live, key=lambda e: (math.hypot(e['xyz'][0]-xyz[0], e['xyz'][2]-xyz[2]), e['stamp']))
        distance = math.hypot(target['xyz'][0]-xyz[0], target['xyz'][2]-xyz[2])
        if distance > self.reach:
            self.attack_next = True
            return {'frames': n, 'walk': [target['xyz'][0], target['xyz'][2]],
                    'radius': max(0.05, self.reach * 0.7)}, 'approach-nearest'
        # Alternate real waypoint orientation and an edge-triggered Square burst.
        # The existing waypoint controller maps world bearing through actual yaw;
        # this policy never assumes a camera-relative stick convention.
        if not self.attack_next:
            self.attack_next = True
            if distance < 0.1:
                return neutral, 'neutral-before-next-square'
            return {'frames': min(4, n), 'walk': [target['xyz'][0], target['xyz'][2]],
                    'radius': 0.05}, 'face-nearest'
        self.attack_next = False
        return {'frames': n, 'buttons': SQUARE, 'pulse_every': max(2, n)}, 'square'


def native_stop(directory, index):
    """Bounded diagnostic read: the native owner may stop before another ready.

    KO, room changes and frontiers are rejected by QARoutePad::healthy before
    it requests the next command. Do not synthesize a finish or call this a win.
    """
    path = directory / 'stderr.log'
    if path.exists():
        with path.open('rb') as f:
            f.seek(0, 2)
            size = f.tell()
            f.seek(max(0, size - 65536))
            tail = f.read(65536)
        # Drop a potentially truncated first line and incomplete final line.
        lines = tail.split(b'\n')
        if size > 65536:
            lines = lines[1:]
        for line in reversed(lines[:-1]):
            if not line.startswith(b'QA_ROUTE_STOP '):
                continue
            row = json.loads(line.split(None, 1)[1])
            if (type(row.get('tick')) is not int or row['tick'] < 0 or
                    type(row.get('segments')) is not int or
                    row['segments'] != max(0, index - 1) or
                    not isinstance(row.get('reason'), str) or not row['reason']):
                raise ValueError('invalid native route stop')
            return dict(reason='native-' + row['reason'], native=row,
                        diagnostic_only=True, controller_finished=False)
    failure = directory / 'controller-failure.json'
    if failure.exists():
        return dict(reason='recorder-failed', diagnostic_only=True,
                    controller_finished=False)
    return None


def attach(directory, policy, start=0, timeout=600):
    if not directory.is_dir():
        raise ValueError('start the recorder and wait for its output directory first')
    if type(start) is not int or not 0 <= start < 511 or not math.isfinite(timeout) or timeout <= 0:
        raise ValueError('invalid attach bounds')
    # Never overwrite an earlier controller run or resume hidden policy state.
    session.publish(directory / 'combat-policy.json', dict(room=policy.room, entries=sorted(policy.entries),
                    reach=policy.reach, frames=policy.frames, clear_ticks=policy.clear_ticks,
                    stall_ticks=policy.stall_ticks, max_ticks=policy.max_ticks, start_segment=start,
                    diagnostic_only=True))
    deadline = time.monotonic() + timeout
    for index in range(start, 512):
        path = directory / f'ready-{index:03}.json'
        while not path.exists():
            stopped = native_stop(directory, index)
            if stopped is not None:
                session.publish(directory / 'policy-terminal.json', stopped)
                print(stopped['reason'], flush=True)
                return stopped['reason']
            if time.monotonic() >= deadline:
                raise TimeoutError('waiting for recorder boundary; no process was launched or killed')
            time.sleep(0.05)
        ready = json.loads(path.read_bytes())
        if ready.get('segment') != index or ready.get('preset') is not False:
            raise ValueError('wrong/preset boundary')
        if index == 511:
            step, reason = {'finish': True}, 'session-segment-budget'
        else:
            step, reason = policy.decide(ready)
        # Full preview and chosen ordinary input remain available for diagnosis.
        session.publish(directory / f'policy-{index:03}.json', dict(ready=ready, step=step, reason=reason))
        session.send(directory, index, ready['tick'], step)
        print(f"segment={index} tick={ready['tick']} {reason}", flush=True)
        if step.get('finish'):
            return reason
    raise AssertionError('bounded loop did not finish')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('session', type=Path)
    p.add_argument('--room', required=True, type=lambda x: int(x, 0))
    p.add_argument('--control-entry', action='append', type=lambda x: int(x, 0))
    p.add_argument('--start-segment', type=int, default=0)
    p.add_argument('--frames', type=int, default=10)
    p.add_argument('--reach', type=float, default=1.45)
    p.add_argument('--max-ticks', type=int, default=6000)
    p.add_argument('--stall-ticks', type=int, default=600)
    p.add_argument('--clear-ticks', type=int, default=120)
    p.add_argument('--timeout', type=float, default=600)
    a = p.parse_args()
    try:
        policy = Policy(a.room, a.control_entry or CONTROL_ENTRIES, a.reach, a.frames,
                        a.clear_ticks, a.stall_ticks, a.max_ticks)
        attach(a.session, policy, a.start_segment, a.timeout)
    except (OSError, ValueError, TimeoutError) as exc:
        p.error(str(exc))


if __name__ == '__main__':
    main()
