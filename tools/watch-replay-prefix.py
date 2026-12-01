"""Compare actual raw-pad/state prefixes offline or while a log grows.

Observation never controls an existing process. --run owns and reaps one direct
child, including idle/error returns; --stop-on-difference stops it immediately.
"""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import subprocess
import time

CORE_PATH = Path(__file__).resolve().parents[1] / 'skill/ps2-source-port/scripts/compare-replay-prefix.py'
SPEC = importlib.util.spec_from_file_location('replay_prefix_core', CORE_PATH)
CORE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CORE)
STATE = 'QA_NATIVE_STATE'
RAW = 'QA_R200_APPLIED'


def raw_record(line):
    fields = line.split()
    if len(fields) != 10 or fields[0] != RAW:
        raise ValueError('expected raw tick plus eight integer sample fields')
    try:
        values = [int(value, 10) for value in fields[1:]]
    except ValueError as error:
        raise ValueError('invalid raw integer') from error
    tick, buttons, lx, ly, rx, ry, left, right, connected = values
    if (tick < 0 or not 0 <= buttons <= 65535 or
            any(not -32768 <= axis <= 32767 for axis in (lx, ly, rx, ry)) or
            not 0 <= left <= 255 or not 0 <= right <= 255 or connected not in (0, 1)):
        raise ValueError('raw sample out of range')
    # A physical sample applied at zero-based tick N produces state tick N+1.
    return tick + 1, values[1:]


def state_record(line):
    row = json.loads(line.split(' ', 1)[1], object_pairs_hook=CORE.unique_object,
                     parse_constant=CORE.invalid_constant)
    if not isinstance(row, dict) or type(row.get('tick')) is not int or row['tick'] < 1:
        raise ValueError('expected positive integer state tick')
    return row


def project(row, fields, ignore_scene):
    if fields:
        return {key: row[key] for key in ('tick', *fields) if key in row}
    return {key: value for key, value in row.items() if not (ignore_scene and key == 'scene')}


class PairOrder:
    """Native raw index N precedes exactly one state tick N+1."""
    def __init__(self):
        self.pending = None

    def accept(self, lane, tick):
        if lane == 'raw':
            if self.pending is not None:
                raise ValueError(f'raw/state order: missing state tick {self.pending}')
            self.pending = tick
        elif self.pending != tick:
            raise ValueError(f'raw/state order: state tick {tick} lacks preceding raw index {tick - 1}')
        else:
            self.pending = None


class Baseline:
    def __init__(self, path, from_tick=1, through_tick=None, fields=(), ignore_scene=False, raw_from_index=None):
        self.path = Path(path)
        content = self.path.read_bytes()
        self.sha256 = hashlib.sha256(content).hexdigest()
        lines = content.decode('utf-8-sig').splitlines(keepends=True)
        self.fields = tuple(dict.fromkeys(fields))
        self.ignore_scene = ignore_scene
        if ignore_scene and 'scene' in self.fields:
            raise ValueError('--field scene conflicts with --ignore-scene')
        all_states = [state_record(line) for line in lines if line.startswith(STATE + ' ')]
        if not all_states:
            raise ValueError('no baseline native states')
        self.start = from_tick
        self.end = through_tick if through_tick is not None else all_states[-1]['tick']
        if not 1 <= self.start <= self.end:
            raise ValueError('require 1 <= from-tick <= through-tick')
        self.raw_start = self.start if raw_from_index is None else raw_from_index + 1
        if not 1 <= self.raw_start <= self.end:
            raise ValueError('require 0 <= raw-from-index < through-tick')
        selected = list(CORE.continuous_records(lines, STATE, self.start, self.end + 1))
        self.states = {}
        for row, number in selected:
            absent = set(self.fields) - row.keys()
            if absent:
                raise ValueError('baseline missing selected fields: ' + ', '.join(sorted(absent)))
            self.states[row['tick']] = (project(row, self.fields, ignore_scene), number)
        self.raw = {}
        order = PairOrder()
        for line in lines:
            if line.startswith(RAW + ' '):
                tick, _ = raw_record(line)
                if self.raw_start <= tick <= self.end:
                    order.accept('raw', tick)
            elif line.startswith(STATE + ' '):
                tick = state_record(line)['tick']
                if self.raw_start <= tick <= self.end:
                    order.accept('state', tick)
        if order.pending is not None:
            raise ValueError('baseline raw/state order: missing paired final state')
        previous = 0
        for number, line in enumerate(lines, 1):
            if not line.startswith(RAW + ' '):
                continue
            tick, sample = raw_record(line)
            if tick <= previous:
                raise ValueError(f'baseline raw repeated/reversed tick {tick}')
            previous = tick
            if self.raw_start <= tick <= self.end:
                if not line.endswith('\n'):
                    raise ValueError('baseline truncated raw final line')
                wanted = self.raw_start + len(self.raw)
                if tick != wanted:
                    raise ValueError(f'baseline raw missing tick {wanted}; observed {tick}')
                self.raw[tick] = (sample, number)
        if len(self.raw) != self.end - self.raw_start + 1:
            raise ValueError(f'baseline raw missing tick {self.raw_start + len(self.raw)}')
        if through_tick is None and previous != self.end:
            raise ValueError('baseline raw/state final ticks differ; specify an explicit bounded range if intentional')


class Comparison:
    """Incremental complete-line comparator. A half line is never parsed early."""
    def __init__(self, baseline):
        self.base = baseline
        self.starts = {'raw': baseline.raw_start, 'state': baseline.start}
        self.next_tick = dict(self.starts)
        self.previous = {'raw': 0, 'state': 0}
        self.matched = {'raw': 0, 'state': 0}
        self.pending = b''
        self.line_number = 0
        self.consumed_bytes = 0
        self.prefix_hash = hashlib.sha256()
        self.outcome = None
        self.order = PairOrder()

    def invalid(self, message):
        self.outcome = {'status': 'invalid', 'validation_error': message,
                        'replay_line': self.line_number}

    def line(self, encoded):
        self.line_number += 1
        self.consumed_bytes += len(encoded)
        self.prefix_hash.update(encoded)
        try:
            line = encoded.decode('utf-8')
            if line.startswith(RAW + ' '):
                lane = 'raw'
                tick, actual = raw_record(line)
                table = self.base.raw
            elif line.startswith(STATE + ' '):
                lane = 'state'
                row = state_record(line)
                tick = row['tick']
                actual = project(row, self.base.fields, self.base.ignore_scene)
                table = self.base.states
            else:
                return
            if tick <= self.previous[lane]:
                raise ValueError(f'{lane}: repeated/reversed tick {tick} after {self.previous[lane]}')
            self.previous[lane] = tick
            if self.base.raw_start <= tick <= self.base.end:
                self.order.accept(lane, tick)
            if tick < self.starts[lane]:
                return
            if tick > self.base.end:
                if self.next_tick[lane] <= self.base.end:
                    raise ValueError(f'{lane}: missing tick {self.next_tick[lane]}; observed {tick}')
                return
            if tick != self.next_tick[lane]:
                raise ValueError(f'{lane}: missing tick {self.next_tick[lane]}; observed {tick}')
            wanted, reference_line = table[tick]
            difference = CORE.first_field_difference(wanted, actual)
            if difference:
                self.outcome = {'status': 'different', 'first_difference': dict(
                    difference, lane=lane, tick=tick,
                    raw_sample_index=tick - 1 if lane == 'raw' else None,
                    baseline_line=reference_line, replay_line=self.line_number)}
                return
            self.matched[lane] += 1
            self.next_tick[lane] += 1
        except (ValueError, IndexError, KeyError, TypeError) as error:
            self.invalid(str(error))

    def feed(self, chunk):
        self.pending += chunk
        while not self.outcome:
            split = self.pending.find(b'\n')
            if split < 0:
                break
            complete, self.pending = self.pending[:split + 1], self.pending[split + 1:]
            self.line(complete)
        if len(self.pending) > 1024 * 1024 and not self.outcome:
            self.invalid('unterminated log line exceeds 1 MiB')

    def finish(self, final):
        if self.outcome:
            return self.outcome
        if not final:
            return {'status': 'pending', 'reason': 'writer not finalized; incomplete tails are not evidence errors'}
        if self.pending.strip():
            self.invalid('truncated final log line; completion cannot be certified')
            return self.outcome
        missing = {lane: tick for lane, tick in self.next_tick.items() if tick <= self.base.end}
        if missing:
            self.invalid('missing required ticks at EOF: ' + json.dumps(missing, sort_keys=True))
            return self.outcome
        return {'status': 'matched'}

    def report(self, final):
        return dict(self.finish(final), from_tick=self.base.start, through_tick=self.base.end,
                    raw_from_index=self.base.raw_start - 1, raw_through_index=self.base.end - 1,
                    matched=dict(self.matched), explicitly_ignored_fields=['scene'] if self.base.ignore_scene else [],
                    selected_fields=list(self.base.fields) or 'all JSON fields',
                    consumed_complete_bytes=self.consumed_bytes,
                    consumed_prefix_sha256=self.prefix_hash.hexdigest(),
                    buffered_unconsumed_bytes=len(self.pending))


def observe(baseline, replay, *, follow=False, idle_timeout=30, child=None, stop_on_difference=False):
    if not idle_timeout > 0:
        raise ValueError('positive idle timeout required')
    if stop_on_difference and child is None:
        raise ValueError('stopping requires the direct child explicitly launched by this runner')
    comparator = Comparison(baseline)
    started = time.perf_counter()
    cpu_started = time.process_time()
    last_data = started
    final = not follow and child is None
    with Path(replay).open('rb') as reader:
        while True:
            chunk = reader.read(65536)
            if chunk:
                last_data = time.perf_counter()
                comparator.feed(chunk)
                if comparator.outcome:
                    break
                continue
            if child is not None and child.poll() is not None:
                # Drain once more after observing exit, then finalize the tail.
                chunk = reader.read(65536)
                if chunk:
                    comparator.feed(chunk)
                    continue
                final = True
                break
            if not follow and child is None:
                break
            if time.perf_counter() - last_data >= idle_timeout:
                final = False
                break
            if Path(replay).stat().st_size < reader.tell():
                comparator.invalid('log truncated while being observed')
                break
            time.sleep(0.01)
    result = comparator.report(final)
    if child is not None:
        stopped = False
        if (result['status'] == 'pending' or
                result['status'] in ('different', 'invalid') and stop_on_difference) and child.poll() is None:
            child.terminate()  # Only this Popen handle; never PID lookup or a process tree.
            child.wait()
            stopped = True
        result['owned_child'] = {'pid': child.pid, 'returncode': child.poll(), 'stopped_by_runner': stopped}
    result['elapsed_seconds'] = time.perf_counter() - started
    result['comparison_cpu_seconds'] = time.process_time() - cpu_started
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--baseline', type=Path, required=True)
    parser.add_argument('--replay', type=Path, required=True)
    parser.add_argument('--from-tick', type=int, default=1)
    parser.add_argument('--through-tick', type=int)
    parser.add_argument('--raw-from-index', type=int, help='Zero-based applied raw sample start; default from-tick minus1. Use0 to verify all startup input while comparing gameplay later.')
    parser.add_argument('--field', action='append', default=[], help='Top-level JSON field; repeatable. Default: all.')
    parser.add_argument('--ignore-scene', action='store_true', help='Explicitly omit scene only, retaining all other selected fields.')
    parser.add_argument('--follow', action='store_true', help='Observe an existing growing log; idle timeout returns pending, never a final pass.')
    parser.add_argument('--idle-timeout', type=float, default=30)
    parser.add_argument('--stop-on-difference', action='store_true', help='Only with --run: terminate the explicitly owned direct child on mismatch/invalid evidence.')
    parser.add_argument('--allow-exit-code', action='append', type=int,
                        help='Allowed --run child exit; repeatable. Default: 0,3,4 (normal bounded CPU stop/frontier).')
    parser.add_argument('--output', type=Path)
    parser.add_argument('--run', nargs=argparse.REMAINDER, help='Explicit command (no shell); creates a fresh replay stderr and sibling .stdout log.')
    args = parser.parse_args()
    if not args.idle_timeout > 0 or args.stop_on_difference and not args.run:
        parser.error('positive idle timeout required; stopping is allowed only with --run')
    if args.output and args.output.exists():
        parser.error('output already exists')
    if args.baseline.resolve() == args.replay.resolve():
        parser.error('baseline and replay must be separate files')
    stdout_path = args.replay.with_name(args.replay.name + '.stdout')
    if args.output and args.output.resolve() in (args.replay.resolve(), stdout_path.resolve()):
        parser.error('report must be separate from child logs')
    if args.run and (args.replay.exists() or stdout_path.exists()):
        parser.error('--run requires fresh replay/stdout log paths')
    child = None
    try:
        load_started = time.perf_counter()
        baseline = Baseline(args.baseline, args.from_tick, args.through_tick, args.field, args.ignore_scene, args.raw_from_index)
        baseline_load_seconds = time.perf_counter() - load_started
        if args.run:
            if args.follow:
                raise ValueError('--run owns finalization; do not combine with --follow')
            with args.replay.open('xb') as err, stdout_path.open('xb') as out:
                child = subprocess.Popen(args.run, stderr=err, stdout=out)
        result = observe(baseline, args.replay, follow=args.follow, idle_timeout=args.idle_timeout,
                         child=child, stop_on_difference=args.stop_on_difference)
        if child is not None:
            if child.poll() is None:
                child.terminate()
                child.wait()
                result['owned_child'].update(returncode=child.returncode, stopped_by_runner=True)
            allowed = args.allow_exit_code if args.allow_exit_code is not None else [0, 3, 4]
            result['allowed_child_exit_codes'] = allowed
            if result['status'] == 'matched' and child.returncode not in allowed:
                result.update(status='invalid', validation_error=f'unexpected owned child exit {child.returncode}')
        result.update(baseline=str(args.baseline.resolve()), baseline_sha256=baseline.sha256,
                      baseline_load_seconds=baseline_load_seconds,
                      replay=str(args.replay.resolve()), core_path=str(CORE_PATH),
                      core_sha256=hashlib.sha256(CORE_PATH.read_bytes()).hexdigest())
    except (OSError, ValueError) as error:
        result = {'status': 'invalid', 'validation_error': str(error)}
    finally:
        if child is not None and child.poll() is None:
            child.terminate()
            child.wait()
    encoded = json.dumps(result, indent=2) + '\n'
    if args.output:
        with args.output.open('x', encoding='utf-8') as report:
            report.write(encoded)
    print(encoded, end='')
    return {'matched': 0, 'different': 1, 'invalid': 2, 'pending': 3}[result['status']]


if __name__ == '__main__':
    raise SystemExit(main())
