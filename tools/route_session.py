"""Drive one bounded, forward-only QA pad session. No access to game memory."""
import argparse
from collections import deque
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


def check_trace(directory, config, states, applied, completed, code):
    """Authenticate boundaries and actual pad samples before any stock replay."""
    with (directory / 'stderr.log').open(encoding='utf-8') as log:
        ready = [json.loads(line.split(None, 1)[1]) for line in log if line.startswith('QA_ROUTE_READY ')]
    end = len(states)
    if (not ready or len(ready) > 512 or len(applied) != end or end > config['cap'] or
            ready[0]['tick'] != config['from'] or len(list(directory.glob('sent-*.json'))) != len(ready)):
        raise ValueError('route boundary count or prefix differs')
    finished = False
    for i, row in enumerate(ready):
        sent = json.loads((directory / f'sent-{i:03}.json').read_bytes())
        tick = row['tick']
        stop = ready[i+1]['tick'] if i+1 < len(ready) else end
        if (type(tick) is not int or not 0 < tick <= stop <= end or row['segment'] != i or
                sent['tick'] != tick or sent['segment'] != i or
                states[tick-1]['phase'] != 0 or states[tick-1]['room'] != config['room']):
            raise ValueError('route boundary differs from state')
        step = sent['step']
        if i < len(config['route']) and step != config['route'][i]:
            raise ValueError('preset command differs')
        wire = command(step, config['cap']-tick)
        if sent['wire'] != wire:
            raise ValueError('wire command differs')
        if wire == 'finish':
            if stop != tick or i+1 != len(ready):
                raise ValueError('finish appended extra inputs')
            finished = True
        elif stop-tick > step['frames']:
            raise ValueError('route exceeds requested frames')
        elif 'walk' not in step:
            expected, _ = replay.segment_samples([], 0, {'segments': [step]})
            if ((i+1 < len(ready) and stop-tick != len(expected)) or
                    any(tuple(row[1:]) != tuple(actual[1:]) for row, actual in
                        zip(expected, applied[tick:stop]))):
                raise ValueError('pad samples differ from requested segment')
    if finished:
        if code != 0 or completed != [dict(tick=end, segments=len(ready)-1)]:
            raise ValueError('route completion differs')
    elif completed or code == 0:
        raise ValueError('unexpected early completion')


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


def run(permit, cmd, env, cwd, out, err, config):
    folder = Path(err.name).parent
    child = permit.popen(cmd, cwd=cwd, env=env, stdin=subprocess.PIPE,
                         stdout=out, stderr=err, creationflags=subprocess.CREATE_NO_WINDOW)
    try:
        code = drive(child, folder, config['route'], config['from'], config['cap'])
    finally:
        if child.poll() is None:
            child.kill()
        child.wait()
        child.stdin.close()
    return subprocess.CompletedProcess(cmd, code)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Supply one real pad or walk segment at a waiting QA boundary')
    parser.add_argument('output', type=Path)
    parser.add_argument('segment', type=int)
    parser.add_argument('tick', type=int)
    parser.add_argument('step', type=json.loads)
    args = parser.parse_args()
    send(args.output, args.segment, args.tick, args.step)
