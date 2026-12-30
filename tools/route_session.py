"""Drive one bounded, forward-only QA pad session. No access to game memory."""
import argparse
from collections import deque
from decimal import Decimal
import hashlib
import struct
import importlib.util
import json
import math
import os
from pathlib import Path
import subprocess
import tempfile
import time

spec = importlib.util.spec_from_file_location('route_replay', Path(__file__).with_name('replay-startup-cpu-case.py'))
replay = importlib.util.module_from_spec(spec)
spec.loader.exec_module(replay)


def command(step, available):
    """Use the same integer pad ranges and button pulse convention as stock."""
    if not isinstance(step, dict):
        raise ValueError('expected one JSON object per segment')
    if set(step) == {'finish'} and step['finish'] is True:
        return 'finish'
    frames = step.get('frames')
    if type(frames) is not int or not 1 <= frames <= available <= 100000:
        raise ValueError('segment outside remaining tick budget')
    if 'walk' in step:
        point = step['walk']
        radius = step.get('radius', 0.6)
        if (step.keys() - {'walk', 'frames', 'radius'} or not isinstance(point, list) or
                len(point) != 2 or any(type(v) not in (int, float) or not math.isfinite(v)
                                      or abs(v) > 1000000 for v in point) or
                type(radius) not in (int, float) or not math.isfinite(radius) or not 0.05 <= radius <= 4):
            raise ValueError('invalid walk segment')
        return f'walk {frames} {point[0]} {point[1]} {radius}'
    pulse = step.get('pulse_every', 0)
    if type(pulse) is not int or pulse > 100000:
        raise ValueError('invalid pulse interval')
    sample, _ = replay.segment_samples([], 0, {'segments': [{**step, 'frames': 1}]})
    return ' '.join(map(str, ['pad', frames, *sample[0][1:], pulse]))


def validate(steps, available):
    if not isinstance(steps, list) or len(steps) > 512:
        raise ValueError('expected at most 512 route segments')
    for n, step in enumerate(steps):
        if command(step, available) == 'finish' and n != len(steps) - 1:
            raise ValueError('finish must be the last command')


def binary32(value):
    try:
        return struct.unpack('<f', struct.pack('<f', value))[0]
    except OverflowError:
        return math.copysign(math.inf, value)


def wire_float(text):
    # strtof rounds the decimal wire directly to binary32. Avoid double
    # rounding through Python's binary64 at an exact float32 midpoint.
    decimal = Decimal(str(text))
    nearest = binary32(float(decimal))
    bits = struct.unpack('<I', struct.pack('<f', nearest))[0]
    candidates = []
    for word in (bits - 1, bits, bits + 1):
        if 0 <= word <= 0xffffffff:
            value = struct.unpack('<f', struct.pack('<I', word))[0]
            if math.isfinite(value):
                candidates.append((abs(Decimal.from_float(value) - decimal), word & 1, value))
    return min(candidates)[2]


def position(state):
    words = state.get('xyz')
    if (not isinstance(words, list) or len(words) != 3 or
            any(type(w) is not int or not 0 <= w <= 0xffffffff for w in words)):
        raise ValueError('walk lacks real position bits')
    values = [struct.unpack('<f', struct.pack('<I', w))[0] for w in words]
    if not all(math.isfinite(v) for v in values):
        raise ValueError('walk position is nonfinite')
    return values


def walk_position(step, state):
    x, _, z = position(state)
    dx = binary32(wire_float(step['walk'][0]) - x)
    dz = binary32(wire_float(step['walk'][1]) - z)
    radius = wire_float(step.get('radius', 0.6))
    distance = binary32(binary32(dx * dx) + binary32(dz * dz))
    return distance <= binary32(radius * radius), x, z


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('duplicate route field: ' + key)
        result[key] = value
    return result


def check_trace(directory, config, states, applied, completed, code):
    """Authenticate commands; finishing a session never establishes room clear."""
    directory = Path(directory)
    tags = {name: [] for name in ('QA_ROUTE_READY', 'QA_ROUTE_COMPLETE',
                                  'QA_ROUTE_STOP', 'QA_WAYPOINT_REACHED')}
    with (directory / 'stderr.log').open(encoding='utf-8') as log:
        for ordinal, line in enumerate(log):
            tag, _, payload = line.partition(' ')
            if tag in tags:
                tags[tag].append((ordinal, json.loads(payload, object_pairs_hook=unique_object)))
    ready = tags['QA_ROUTE_READY']
    stops = tags['QA_ROUTE_STOP']
    reached = tags['QA_WAYPOINT_REACHED']
    end = len(states)
    if completed != [row for _, row in tags['QA_ROUTE_COMPLETE']]:
        raise ValueError('route completion differs from trace')
    if (not states or len(ready) > 512 or len(applied) != end or end > config['cap'] or
            any(len(row) != 9 or row[0] != i or states[i].get('tick') != i+1
                for i, row in enumerate(applied)) or
            len(list(directory.glob('sent-*.json'))) != len(ready)):
        raise ValueError('route boundary count or raw/state prefix differs')
    terminal = states[-1]
    frontier = (terminal.get('phase') == 1 and
                isinstance(terminal.get('frontier'), str) and
                len(terminal['frontier']) == 8 and
                all(c in '0123456789abcdefABCDEF' for c in terminal['frontier']) and
                int(terminal['frontier'], 16) != 0)
    if code != 0:
        if (code not in (3, 4) or len(stops) != 1 or completed):
            raise ValueError('route stop/exit differs')
        stop = stops[0][1]
        if ready and stops[0][0] <= ready[-1][0]:
            raise ValueError('route stop precedes input boundary')
        if (set(stop) != {'tick', 'segments', 'reason'} or type(stop['tick']) is not int or
                stop['tick'] != end or type(stop['segments']) is not int or
                stop['segments'] != max(0, len(ready)-1) or
                not isinstance(stop['reason'], str) or not stop['reason'] or
                (code == 4) != frontier or (code == 4) != (stop['reason'] == 'frontier')):
            raise ValueError('route stop differs from terminal')
        if ((stop['reason'] == 'player_dead' and terminal.get('player', [None])[0] != 0) or
                (stop['reason'] == 'room_changed' and terminal.get('room') == config['room']) or
                (stop['reason'] == 'game_state_changed' and terminal.get('state') == 4)):
            raise ValueError('route stop differs from state')
    elif stops:
        raise ValueError('successful session also recorded stop')
    if not ready:
        # A real native boundary can stop the child before its first input
        # request. Preserve the ordinary cold verification path, not completion.
        if code != 4 or not frontier or reached:
            raise ValueError('route missing input boundary')
        return dict(controller_finished=False, walks=[], stopped_before_command=True)
    if ready[0][1].get('tick') != config['from']:
        raise ValueError('route prefix boundary differs')
    finished = False
    consumed_reached = set()
    walks = []
    for i, (ordinal, row) in enumerate(ready):
        sent = json.loads((directory / f'sent-{i:03}.json').read_bytes(), object_pairs_hook=unique_object)
        tick = row.get('tick')
        stop = ready[i+1][1]['tick'] if i+1 < len(ready) else end
        if (set(row) != {'tick', 'segment'} or type(tick) is not int or type(stop) is not int or
                not 0 < tick <= stop <= end or type(row['segment']) is not int or row['segment'] != i or
                type(sent['tick']) is not int or type(sent['segment']) is not int or
                sent['tick'] != tick or sent['segment'] != i or
                states[tick-1]['phase'] != 0 or states[tick-1]['room'] != config['room']):
            raise ValueError('route boundary differs from state')
        step = sent['step']
        if i < len(config['route']) and step != config['route'][i]:
            raise ValueError('preset command differs')
        wire = command(step, config['cap']-tick)
        if sent['wire'] != wire:
            raise ValueError('wire command differs')
        limit = ready[i+1][0] if i+1 < len(ready) else float('inf')
        events = [(j, event) for j, (where, event) in enumerate(reached) if ordinal < where < limit]
        if wire == 'finish':
            if stop != tick or i+1 != len(ready) or events:
                raise ValueError('finish appended extra inputs/events')
            finished = True
        elif stop-tick > step['frames']:
            raise ValueError('route exceeds requested frames')
        elif 'walk' not in step:
            expected, _ = replay.segment_samples([], 0, {'segments': [step]})
            if (events or (i+1 < len(ready) and stop-tick != len(expected)) or
                    any(tuple(row[1:]) != tuple(actual[1:]) for row, actual in
                        zip(expected, applied[tick:stop]))):
                raise ValueError('pad samples differ from requested segment')
        else:
            ended = i+1 < len(ready)
            try:
                at_target, x, z = walk_position(step, states[stop-1])
            except ValueError:
                if ended:
                    raise
                at_target, x, z = None, None, None  # A real lost-pose frontier is still an interruption.
            if len(events) > 1:
                raise ValueError('duplicate walk reached event')
            if events:
                j, event = events[0]
                if (set(event) != {'tick', 'index', 'x', 'z'} or type(event['tick']) is not int or
                        event['tick'] != stop or type(event['index']) is not int or event['index'] != 0 or
                        type(event['x']) not in (int, float) or type(event['z']) not in (int, float) or
                        not ended or not at_target or event['x'] != float(format(x, '.6f')) or
                        event['z'] != float(format(z, '.6f'))):
                    raise ValueError('walk reached event differs from real position')
                consumed_reached.add(j)
            if ended and stop-tick < step['frames'] and not events:
                raise ValueError('early walk boundary lacks reached event')
            walks.append(dict(segment=i, from_tick=tick, through_tick=stop,
                              outcome=('reached' if events else 'max_frames' if ended else 'interrupted'),
                              at_target=at_target))
    if len(consumed_reached) != len(reached):
        raise ValueError('unassigned walk reached event')
    if finished:
        if (code != 0 or completed != [dict(tick=end, segments=len(ready)-1)] or
                tags['QA_ROUTE_COMPLETE'][0][0] <= ready[-1][0]):
            raise ValueError('route completion differs')
    elif completed or code == 0:
        raise ValueError('unexpected early completion')
    return dict(controller_finished=finished, walks=walks, stopped_before_command=False)


def publish(path, data):
    """Install a complete immutable message under its final name exactly once."""
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        tmp = Path(f.name)
        f.write((json.dumps(data, allow_nan=False) + '\n').encode('ascii'))
    try:
        os.link(tmp, path)
    finally:
        tmp.unlink()


def send(directory, segment, tick, step):
    ticket = directory / f'ready-{segment:03}.json'
    ready = json.loads(ticket.read_bytes())
    if ready['segment'] != segment or ready['tick'] != tick or ready['preset']:
        raise ValueError('stale, mismatched or preset route boundary')
    command(step, ready['remaining'])
    publish(directory / f'input-{segment:03}.json', dict(segment=segment, tick=tick, step=step))


def reading(lines, tick):
    """Small unverified preview for the operator, only at the current boundary."""
    def number(n):
        if type(n) is not int or not 0 <= n <= 0xffffffff:
            return None
        x = struct.unpack('<f', struct.pack('<I', n))[0]
        return x if math.isfinite(x) else None

    def rows(tag):
        for line in lines:
            if line.startswith(tag + b' '):
                row = json.loads(line.split(None, 1)[1])
                if row['tick'] == tick:
                    yield row

    state = next(rows(b'QA_NATIVE_STATE'), None)
    if not state:
        return {}
    room = state['room']
    result = dict(room=room, player=state['player'], xyz=list(map(number, state['xyz'])))
    gate = next(rows(b'QA_R102_ROOM_POST'), None)
    if gate and gate['room'] == room:
        result['gate'] = gate
    roster = next(rows(b'NATIVE_ENEMY_ROSTER'), None)
    enemies = list(rows(b'NATIVE_ENEMY_STATE'))
    if (roster and roster['room'] == room and roster['status'] == 0 and
            roster['count'] == len(enemies) and all(e['room'] == room and
            e['room_epoch'] == roster['room_epoch'] for e in enemies)):
        result['room_epoch'] = roster['room_epoch']
        result['game_state'] = state.get('state')
        result['frontier'] = state.get('frontier')
        result['yaw'] = number(roster['player_yaw_bits'])
        result['enemies'] = [dict(stamp=e['stamp'], hp=e['hp'], state=e['state'],
                                  xyz=list(map(number, e['position_bits']))) for e in enemies]
    return result


def drive(child, directory, steps, start, cap, timeout=600, idle=90):
    deadline = time.monotonic() + timeout
    pending = b''
    index, previous, finished = 0, start, False
    recent = deque(maxlen=128)
    with (directory / 'stderr.log').open('rb') as log:
        while child.poll() is None:
            if time.monotonic() >= deadline:
                raise TimeoutError('route exceeded total deadline')
            chunk = log.read(1 << 20)
            if not chunk:
                time.sleep(0.06)
                continue
            *lines, pending = (pending + chunk).split(b'\n')
            for line in lines:
                if not line.startswith(b'QA_ROUTE_READY '):
                    recent.append(line)
                    continue
                row = json.loads(line.split(None, 1)[1])
                tick = row['tick']
                if (type(tick) is not int or type(row['segment']) is not int or
                        row['segment'] != index or not previous <= tick <= cap or
                        (not index and tick != start) or index >= 512 or finished):
                    raise ValueError('invalid route boundary')
                preset = index < len(steps)
                publish(directory / f'ready-{index:03}.json',
                        dict(segment=index, tick=tick, remaining=cap-tick, preset=preset,
                             preview=reading(recent, tick)))
                if preset:
                    step = steps[index]
                else:
                    print(f'Waiting for segment {index} after tick {tick}', flush=True)
                    until = min(deadline, time.monotonic() + idle)
                    path = directory / f'input-{index:03}.json'
                    while not path.exists():
                        if child.poll() is not None:
                            raise RuntimeError('route child exited waiting for input')
                        if time.monotonic() >= until:
                            raise TimeoutError('route idle timeout')
                        time.sleep(0.08)
                    request = json.loads(path.read_bytes())
                    if request['segment'] != index or request['tick'] != tick:
                        raise ValueError('route command did not match waiting tick')
                    step = request['step']
                wire = command(step, cap-tick)
                publish(directory / f'sent-{index:03}.json',
                        dict(segment=index, tick=tick, step=step, wire=wire))
                child.stdin.write((wire + '\n').encode('ascii'))
                child.stdin.flush()
                finished = wire == 'finish'
                previous, index = tick, index + 1
    return child.wait()


def failure_receipt(folder, error, child, killed, cleanup_errors):
    """Unverified failure evidence only; never a launch/stock acceptance receipt."""
    files = {}
    names = {'stderr.log', 'stdout.log', 'generation.json', 'route_session.py', 'recorder-source.py'}
    for pattern in ('ready-*.json', 'input-*.json', 'sent-*.json'):
        names.update(path.name for path in folder.glob(pattern))
    last = None
    for name in sorted(names):
        path = folder / name
        if path.is_file():
            files[name] = hashlib.sha256(path.read_bytes()).hexdigest()
    if (folder / 'stderr.log').is_file():
        with (folder / 'stderr.log').open('rb') as stream:
            for line in stream:
                if line.startswith(b'QA_NATIVE_STATE ') and line.endswith(b'\n'):
                    try:
                        row = json.loads(line.split(None, 1)[1])
                        if isinstance(row, dict):
                            last = row
                    except (ValueError, IndexError):
                        pass  # The original malformed/truncated bytes remain hashed.
    publish(folder / 'controller-failure.json', dict(status='unverified-controller-failure',
            error_type=type(error).__name__, error=str(error), returncode=getattr(child, 'returncode', None),
            terminated_by_controller=killed, cleanup_errors=cleanup_errors,
            last_complete_state=last, evidence_sha256=files,
            controller_complete=False, stock_verification_performed=False))


def run(permit, cmd, env, cwd, out, err, config):
    folder = Path(err.name).parent
    try:
        child = permit.popen(cmd, cwd=cwd, env=env, stdin=subprocess.PIPE,
                             stdout=out, stderr=err, creationflags=subprocess.CREATE_NO_WINDOW)
    except BaseException as error:
        out.flush()
        err.flush()
        failure_receipt(folder, error, None, False, [])
        raise
    failure, code, killed, cleanup_errors = None, None, False, []
    try:
        code = drive(child, folder, config['route'], config['from'], config['cap'])
    except BaseException as error:
        failure = error
    finally:
        # Only this permit's child is touched. Close errors must not erase the
        # original timeout/controller failure or its already captured trace.
        try:
            if child.poll() is None:
                child.kill()
                killed = True
        except Exception as error:
            cleanup_errors.append(type(error).__name__)
            if failure is None:
                failure = error
        for action in (child.wait, child.stdin.close, out.flush, err.flush):
            try:
                action()
            except Exception as error:
                cleanup_errors.append(type(error).__name__)
                if failure is None:
                    failure = error
    if failure is not None:
        try:
            failure_receipt(folder, failure, child, killed, cleanup_errors)
        except Exception as error:
            # Preserve the causal exception even if the archive itself fails.
            if hasattr(failure, 'add_note'):
                failure.add_note('failure receipt: ' + type(error).__name__)
        raise failure
    return subprocess.CompletedProcess(cmd, code)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Supply one real pad or walk segment at a waiting QA boundary')
    parser.add_argument('output', type=Path)
    parser.add_argument('segment', type=int)
    parser.add_argument('tick', type=int)
    parser.add_argument('step', type=json.loads)
    args = parser.parse_args()
    send(args.output, args.segment, args.tick, args.step)
