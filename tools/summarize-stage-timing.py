"""Aggregate opt-in native main-thread timing windows without launching a process."""
import argparse
import gzip
import hashlib
import io
import json
import math
from pathlib import Path

TAG = 'NATIVE_STAGE_TIMING '
CHILDREN = ['world_submit', 'world_readback', 'ui_flush']
READBACK = {'effect_readback': 'world_submit', 'ordered_readback': 'ui_flush'}
BASE = ('poll', 'host_tick', 'frame_build', 'present', 'movie_present', 'frame_wait')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def integer(value, name, minimum=0):
    require(type(value) is int and value >= minimum, f'invalid {name}')
    return value


def duration(value, name, minimum=0):
    require(type(value) in (int, float) and math.isfinite(value) and value >= minimum,
            f'invalid {name}')
    return value


def unique(pairs):
    result = {}
    for key, value in pairs:
        require(key not in result, f'duplicate field {key}')
        result[key] = value
    return result


def metric(total, loops, calls=None):
    return dict(wall_ms=total, wall_ms_per_loop=total / loops,
                **({} if calls is None else dict(calls=calls, wall_ms_per_call=total / calls if calls else None)))


class HashedInput(io.FileIO):
    """Hash bytes on disk, including the gzip header and footer if present."""
    def __init__(self, path):
        super().__init__(path, 'rb')
        self.digest = hashlib.sha256()

    def readinto(self, buffer):
        size = super().readinto(buffer)
        if size:
            self.digest.update(memoryview(buffer)[:size])
        return size


def _text(source):
    if source.peek(2)[:2] == b'\x1f\x8b':
        source = gzip.GzipFile(fileobj=source, mode='rb')
    return io.TextIOWrapper(source, encoding='utf-8')


def summarize(path):
    groups, previous, seen = {}, {}, set()
    count = 0
    with HashedInput(path) as raw, io.BufferedReader(raw) as source, _text(source) as stream:
        for number, line in enumerate(stream, 1):
            if not line.startswith('NATIVE_STAGE_TIMING'):
                continue
            require(line.startswith(TAG) and line.endswith('\n'), f'truncated or malformed timing line {number}')
            try:
                row = json.loads(line[len(TAG):], object_pairs_hook=unique)
                pid = integer(row['pid'], 'pid', 1)
                key = tuple(integer(row[k], k) for k in ('room', 'state', 'phase'))
                loops = integer(row['loops'], 'loops', 1)
                first, last = (integer(row[k], k) for k in ('first_tick', 'last_tick'))
                fs, ls = (integer(row[k], k) for k in ('first_scene', 'last_scene'))
                require(first <= last and fs <= ls, 'reversed tick/scene range')
                require(pid not in previous or first >= previous[pid], 'overlapping or out-of-order timing windows')
                fingerprint = json.dumps(row, sort_keys=True)
                require(fingerprint not in seen, 'duplicate timing window')
                seen.add(fingerprint)
                previous[pid] = last
                wall = duration(row['loop_wall_ms'], 'loop_wall_ms')
                cpu = duration(row['main_thread_cpu_ms'], 'main_thread_cpu_ms', -1)
                require(cpu == -1 or cpu >= 0, 'invalid CPU unavailable sentinel')
                require(row.get('gpu_ms') is None and row.get('host_includes_movie_present') is True,
                        'unsupported GPU or host nesting contract')
                stages = row['stages']
                require(isinstance(stages, dict) and set(BASE) <= stages.keys(), 'missing timing stages')
                require(set(stages) <= set(BASE) | set(CHILDREN) | set(READBACK), 'unknown stage nesting')
                for name, value in stages.items():
                    calls = integer(value['calls'], name + '.calls')
                    ms = duration(value['wall_ms'], name + '.wall_ms')
                    maximum = duration(value['max_wall_ms'], name + '.max_wall_ms')
                    require((calls > 0 or ms == maximum == 0) and maximum <= ms + .000002,
                            'inconsistent stage totals')
                if set(stages) & set(READBACK) or 'readback_includes' in row:
                    require(row.get('readback_includes') == READBACK and set(READBACK) <= stages.keys(),
                            'unsupported readback nesting contract')
                    for child, parent in READBACK.items():
                        require(parent in stages and stages[child]['wall_ms'] <= stages[parent]['wall_ms'] + .000002,
                                'readback exceeds parent')
                allocation = None
                if 'frame_build_includes' in row:
                    require(row['frame_build_includes'] == CHILDREN and set(CHILDREN) <= stages.keys(),
                            'unsupported frame_build nesting contract')
                    allocation = stages['frame_build']['wall_ms'] - sum(stages[k]['wall_ms'] for k in CHILDREN)
                    # Allow only the rounding error of four six-decimal millisecond totals.
                    require(allocation >= -.000003, 'frame_build children exceed parent')
                    allocation = max(0., allocation)
                group = groups.setdefault((pid, *key), dict(pid=pid, room=key[0], state=key[1], phase=key[2],
                    windows=0, loops=0, loop_wall_ms=0., cpu_known_ms=0., cpu_unknown_loops=0,
                    first_tick=first, last_tick=last, first_scene=fs, last_scene=ls,
                    stages={}, unallocated_ms=0., unallocated_loops=0, unallocated_calls=0))
                group['windows'] += 1
                group['loops'] += loops
                group['loop_wall_ms'] += wall
                group['last_tick'], group['last_scene'] = last, ls
                if cpu == -1:
                    group['cpu_unknown_loops'] += loops
                else:
                    group['cpu_known_ms'] += cpu
                for name, value in stages.items():
                    total = group['stages'].setdefault(name, dict(calls=0, wall_ms=0., max_wall_ms=0., measured_loops=0))
                    total['calls'] += value['calls']
                    total['wall_ms'] += value['wall_ms']
                    total['max_wall_ms'] = max(total['max_wall_ms'], value['max_wall_ms'])
                    total['measured_loops'] += loops
                if allocation is not None:
                    group['unallocated_ms'] += allocation
                    group['unallocated_loops'] += loops
                    group['unallocated_calls'] += stages['frame_build']['calls']
                count += 1
            except (KeyError, TypeError, ValueError) as error:
                raise ValueError(f'{path}:{number}: {error}') from error
    require(count > 0, 'no native stage timing records')
    for group in groups.values():
        loops = group['loops']
        group['loop_wall_ms_per_loop'] = group['loop_wall_ms'] / loops
        known = group.pop('cpu_known_ms')
        unknown = group.pop('cpu_unknown_loops')
        group['main_thread_cpu'] = dict(known_ms=known, unknown_loops=unknown,
            total_ms=None if unknown else known, ms_per_loop=None if unknown else known / loops)
        group['stages'] = {name: dict(metric(value['wall_ms'], value['measured_loops'], value['calls']),
            max_wall_ms=value['max_wall_ms'], measured_loops=value['measured_loops'])
            for name, value in group['stages'].items()}
        measured = group.pop('unallocated_loops')
        total, calls = group.pop('unallocated_ms'), group.pop('unallocated_calls')
        group['frame_build_unallocated'] = (dict(metric(total, measured, calls), measured_loops=measured,
            unknown_loops=loops-measured) if measured else dict(wall_ms=None, unknown_loops=loops))
    return dict(source=str(path.resolve()), source_sha256=raw.digest.hexdigest(),
        timing_windows=count, total_loops=sum(g['loops'] for g in groups.values()),
        total_loop_wall_ms=sum(g['loop_wall_ms'] for g in groups.values()),
        main_thread_cpu=dict(known_ms=sum(g['main_thread_cpu']['known_ms'] for g in groups.values()),
            unknown_loops=sum(g['main_thread_cpu']['unknown_loops'] for g in groups.values()),
            total_ms=(None if any(g['main_thread_cpu']['unknown_loops'] for g in groups.values()) else
                      sum(g['main_thread_cpu']['known_ms'] for g in groups.values()))),
        measurement='main-thread CPU-side wall time; not GPU execution time', gpu_ms=None,
        nesting=dict(host_tick_includes=['movie_present'], frame_build_includes=CHILDREN),
        groups=list(groups.values()))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('trace', type=Path)
    parser.add_argument('--output', type=Path, help='fresh JSON output; default stdout')
    args = parser.parse_args()
    try:
        result = json.dumps(summarize(args.trace), indent=2, allow_nan=False) + '\n'
        if args.output:
            with args.output.open('x', encoding='utf-8') as output:
                output.write(result)
        else:
            print(result, end='')
    except (ValueError, OSError, EOFError) as error:
        parser.exit(1, f'Timing summary failed: {error}\n')
