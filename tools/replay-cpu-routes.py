"""Replay several archived physical-input routes on one pinned Windows CPU build."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import importlib.util
import json
import os
import math
from pathlib import Path
import re
import subprocess
import sys
import threading
import time


TOOLS = Path(__file__).resolve().parent
R100 = TOOLS / 'replay-r100-newgame-cpu-case.py'
RAW = TOOLS / 'replay-startup-cpu-case.py'
RAW_FLAGS = {'through_last_complete', 'match_movie_polls', 'fast_movie_polls'}
RAW_WINDOWS = ('observe_enemies', 'observe_r102_room')
RAW_TAIL = {'observe_from_tick', 'observe_before_stop'}
RAW_OPTIONS = RAW_FLAGS | RAW_TAIL | {*RAW_WINDOWS, 'tick_cap', 'window_cadence_from_tick',
                                      'window_cadence_through_tick', 'segments'}
spec = importlib.util.spec_from_file_location('r100_cpu_routes', R100)
runner = importlib.util.module_from_spec(spec)
spec.loader.exec_module(runner)
raw_spec = importlib.util.spec_from_file_location('raw_cpu_routes', RAW)
raw_runner = importlib.util.module_from_spec(raw_spec)
raw_spec.loader.exec_module(raw_runner)


def segment_bytes(options):
    return (json.dumps({'segments': options['segments']}, sort_keys=True) + '\n').encode('ascii')


def preflight_raw(reference, launch, through, pace, options, tapes):
    """Check each distinct pad once before any worker starts. The runner rechecks its own inputs."""
    argv = launch.get('argv', launch.get('command'))
    for key in ('tick_cap', 'window_cadence_from_tick', 'window_cadence_through_tick'):
        if key in options and (type(options[key]) is not int or options[key] <= 0):
            raise ValueError(f'{key} must be a positive integer')
    tape = Path(argv[6]).resolve()
    if tape not in tapes:
        data = tape.read_bytes()
        tapes[tape] = (runner.hashlib.sha256(data).hexdigest(), raw_runner.parse_tape(data.decode('ascii')))
    digest, original = tapes[tape]
    if launch.get('tape_sha256', digest) != digest:
        raise ValueError('physical input tape has changed since the recording')
    samples = len(original)
    if 'segments' in options:
        if through is None:
            raise ValueError('segments require an explicit through_tick')
        variant, end = raw_runner.segment_samples(original, through, options)
        if options.setdefault('tick_cap', end) < end:
            raise ValueError('tick_cap must cover all segment frames')
        if variant == original:
            raise ValueError('segments do not change the input')
        samples = len(variant)
    limit = options.get('tick_cap', argv[4])
    if type(limit) not in (str, int) or int(limit) <= 0:
        raise ValueError('invalid recorded tick cap')
    cap = int(limit)
    start, end = (options.get(key) for key in ('window_cadence_from_tick', 'window_cadence_through_tick'))
    if (pace and start is not None) or (end is not None and (start is None or end < start)):
        raise ValueError('inconsistent bounded window cadence')
    if any(t is not None and t > cap for t in (start, end)):
        raise ValueError('tick_cap does not cover cadence')

    if options.get('fast_movie_polls'):
        if pace or start is not None or '--qa-refresh-native' in argv or '--qa-refresh-recorded' in argv:
            raise ValueError('fast Movie0 polls exclude window cadence and display refresh')
        movie = raw_runner.movie0.recorded_movie_polls(reference / 'stderr.log')
        pinned = launch.get('movie_poll_schedule_sha256')
        if pinned and pinned != runner.hashlib.sha256(movie).hexdigest():
            raise ValueError('movie schedule differs from the recording')

    if cap > samples:
        raise ValueError(f'tick_cap {cap} exceeds the {samples}-sample input tape {tape}')
    bound = raw_runner.last_complete_bound(reference) if options.get('through_last_complete') else None
    prefix = bound['through_tick'] if bound else through
    if cap < prefix:
        raise ValueError(f'tick_cap {cap} does not cover comparison through tick {prefix}')

    # Expand before forwarding or adopting, so both paths authenticate the same two windows.
    if RAW_TAIL.intersection(options):
        if RAW_TAIL.issubset(options) or any(key in options for key in RAW_WINDOWS):
            raise ValueError('choose one observation shorthand or explicit windows')
        if 'observe_before_stop' in options:
            lead = options.pop('observe_before_stop')
            if type(lead) is not int or lead < 0 or not bound or bound['terminal_phase'] != 1:
                raise ValueError('observe_before_stop needs a nonnegative integer and a failed through_last_complete reference')
            first = max(1, bound['terminal_tick'] - lead)
        else:
            first = options.pop('observe_from_tick')
        if type(first) is not int or not 1 <= first <= cap:
            raise ValueError('observation start must be a positive integer within tick_cap')
        for key in RAW_WINDOWS:
            options[key] = [first, cap]
    for key in RAW_WINDOWS:
        if key not in options:
            continue
        span = options[key]
        if (not isinstance(span, list) or len(span) != 2 or
                any(type(value) is not int for value in span) or not 1 <= span[0] <= span[1] <= cap):
            raise ValueError(f'{key} must be an ordered two-tick range within tick_cap')


def retry_raw(value):
    name, _, directory = value.partition('=')
    if not name or not directory.strip():
        raise argparse.ArgumentTypeError('expected NAME=DIR for a failed raw recording')
    return name, Path(directory)


def read_plan(path, destination, *, rows=None):
    if rows is None:
        rows = runner.read(path)
    if not isinstance(rows, list) or not rows:
        raise ValueError('route plan must be a nonempty JSON array')
    routes = []
    names = set()
    tapes = {}
    for row in rows:
        if not isinstance(row, dict) or row.keys() - ({'name', 'reference', 'through_tick', 'sound_exit_reference', 'window_cadence'} | RAW_OPTIONS):
            raise ValueError('unexpected route plan fields')
        name = row.get('name')
        if (not isinstance(name, str) or not re.fullmatch(r'[a-z][a-z0-9-]{0,63}', name)
                or name in names or name in {'con', 'aux', 'nul', 'prn'}
                or re.fullmatch(r'(?:com|lpt)[1-9]', name)):
            raise ValueError(f'invalid or duplicate route name: {name!r}')
        names.add(name)
        reference = (path.parent / row['reference']).resolve()
        if destination == reference or reference in destination.parents:
            raise ValueError('destination overlaps a reference')
        launch = raw_runner.recorded_launch(reference)
        argv = launch.get('argv', launch.get('command'))
        mode = argv[5] if isinstance(argv, list) and len(argv) >= 7 else None
        through = row.get('through_tick')
        pace = row.get('window_cadence', False)
        if 'window_cadence' in row and (type(pace) is not bool or mode != '--raw-r200-tape'):
            raise ValueError(f'{name}: window_cadence requires a raw controller recording and a boolean')
        donor = None
        if 'sound_exit_reference' in row:
            if (mode != '--pad-tape' or not isinstance(row['sound_exit_reference'], str)
                    or not row['sound_exit_reference'].strip()):
                raise ValueError(f'{name}: sound_exit_reference requires an R100 recording')
            donor = (path.parent / row['sound_exit_reference']).resolve()
            if destination == donor or donor in destination.parents:
                raise ValueError('destination overlaps an audio recording')
        if mode == '--raw-r200-tape':
            for key in RAW_FLAGS.intersection(row):
                if row[key] is not True:
                    raise ValueError(f'{name}: {key} requires true')
            if 'through_last_complete' in row:
                if 'through_tick' in row:
                    raise ValueError(f'{name}: choose through_tick or through_last_complete')
            elif type(through) is not int or through <= 0:
                raise ValueError(f'{name}: set through_tick for the exact raw/state prefix')
        elif mode != '--pad-tape' or 'through_tick' in row:
            raise ValueError(f'{name}: expected a physical-pad recording, with through_tick only for raw tapes')
        options = {key: row[key] for key in RAW_OPTIONS if key in row}
        if options and mode != '--raw-r200-tape':
            raise ValueError(f'{name}: bounded pacing, caps and observations require a raw controller recording')
        if mode == '--raw-r200-tape':
            try:
                preflight_raw(reference, launch, through, pace, options, tapes)
            except (OSError, ValueError, TypeError) as error:
                raise ValueError(f'{name}: {error}') from error
        routes.append((name, reference, mode, through, donor, pace, options))
    return routes


def checked_audio_waits(launch, verification, donor):
    waits = verification.get('sound_exit_waits')
    if donor is not None:
        source = launch.get('sound_exit_reference') or {}
        if not source.get('reference') or Path(source['reference']).resolve() != donor:
            raise ValueError('audio exit reference differs from the route plan')
        if 'sound_exit_schedule' not in launch:
            raise ValueError('audio exit reference produced no pinned waits')
    if 'sound_exit_schedule' in launch:
        count = launch['sound_exit_polls']
        if (type(count) is not int or count <= 0 or not isinstance(waits, dict)
                or waits.get('matched') != count or type(waits.get('extra')) is not int
                or waits['extra'] < 0 or waits.get('observed') != count + waits['extra']
                or waits.get('status') != ('extended' if waits['extra'] else 'matched')):
            raise ValueError('pinned audio exit waits did not match the recording')
    return {'sound_exit_waits': waits} if waits is not None else {}


def check_prefix(mode, through, launch, verification, comparison, executable):
    terminal = verification['terminal']
    if mode == '--raw-r200-tape':
        if (launch['exe_sha256'] != executable or verification['status'] != 'verified-prefix'
                or comparison['status'] != 'matched' or comparison['from_tick'] != 1
                or comparison['through_tick'] != through or comparison['explicitly_ignored_fields'] != []
                or comparison['matched'] != {'raw': through, 'state': through}
                or verification['compared'] != comparison['matched']):
            raise ValueError('raw/state prefix or executable differs')
        return dict(unit='raw/state pairs', matched=through, terminal_tick=terminal['tick'],
                    frontier=terminal['frontier'], room=terminal['room'])
    command = launch['command']
    if (launch['input_sha256'][str(Path(command[0]))] != executable
            or verification['status'] != 'replayed-evidence-only'
            or verification['recorded_movie_reads_match'] is not True
            or verification['input_identity_unchanged'] is not True
            or verification['absent_card_remained_absent'] is not True):
        raise ValueError('absent-card route lost its input, program or movie identity')
    if (comparison['right_covers_left_prefix'] is not True or comparison['first_difference_by_field']
            or comparison['left_samples'] <= 0 or comparison['left_samples'] != comparison['shared_updates']
            or any(comparison['timeline_offsets'][field] != {'initial': 0, 'first_change': None}
                   for field in ('tick', 'scene'))):
        raise ValueError('recorded player updates or their timing differ')
    return dict(unit='player updates', matched=comparison['left_samples'],
                terminal_tick=terminal['ticks'], frontier=terminal['frontier'], room=terminal['room'])


def check_raw_options(options, reference, trial, launch, verification, comparison):
    """Authenticate per-route bounds for both new and adopted evidence."""
    result = {}
    if 'segments' in options:
        path = trial.with_name(trial.name + '.segments.json')
        payload = segment_bytes(options)
        through = comparison['through_tick']
        end = through + sum(step['frames'] for step in options['segments'])
        changed = launch.get('first_changed_input_tick')
        if (path.read_bytes() != payload or Path(launch['segments']).resolve() != path.resolve()
                or launch['segments_sha256'] != runner.hashlib.sha256(payload).hexdigest()
                or launch['segment_start_index'] != through or launch['segment_end_index'] != end
                or type(changed) is not int or not through < changed <= end
                or int(launch['argv'][4]) != options['tick_cap']
                or Path(launch['argv'][6]).resolve() != (trial / 'segments-pad.txt').resolve()
                or runner.digest(trial / 'segments-pad.txt') != launch['tape_sha256']):
            raise ValueError('segment plan, generated tape or comparison boundary differs')
        result.update(first_changed_input_tick=changed, changed_input_reached=verification['changed_input_reached'])
    if options.get('through_last_complete'):
        bound = raw_runner.last_complete_bound(reference)
        through = bound['through_tick']
        if (any(record.get('comparison_bound') != bound or type(record.get('through_tick')) is not int
                or record['through_tick'] != through
                for record in (launch, verification))
                or launch.get('baseline_sha256') != bound['trace_sha256']
                or comparison.get('baseline_sha256') != bound['trace_sha256']
                or comparison.get('selected_fields') != 'all JSON fields'
                or comparison.get('raw_from_index') != 0):
            raise ValueError('last-complete comparison bound or baseline differs')
        completed = raw_runner.last_complete_bound(trial)
        if not through <= completed['through_tick'] <= completed['terminal_tick'] <= int(launch['argv'][4]):
            raise ValueError('replay completion outside comparison/cap bounds')
        result.update(comparison_bound=bound, completed_after_prefix=completed['through_tick'] - through,
                      terminal_phase=completed['terminal_phase'])
    fast = options.get('fast_movie_polls', False)
    if raw_runner.movie0.fast_movie_request(launch, verification) is not fast:
        raise ValueError('fast Movie0 request differs from the plan')
    if fast or options.get('match_movie_polls'):
        movie = raw_runner.movie0.recorded_movie_polls(reference / 'stderr.log', required=fast)
        expected = dict(status='not-recorded')
        if movie is not None:
            expected = dict(status='matched', reads=len(movie.splitlines()),
                            schedule_sha256=runner.hashlib.sha256(movie).hexdigest())
            if launch.get('movie_poll_schedule_sha256') != expected['schedule_sha256']:
                raise ValueError('movie schedule hash differs')
            if fast:
                expected['skipped_sleeps'] = int(movie.splitlines()[-1])
        if verification.get('movie_read_timing') != expected:
            raise ValueError('movie reads differ from the reference')
        result['movie_read_timing'] = expected
    return result


def run_route(route, destination, receipt, executable):
    name, reference, mode, through, donor, pace, options = route
    trial = destination / name
    command = [sys.executable, '-B', str(RAW if mode == '--raw-r200-tape' else R100),
               '--reference', str(reference), '--receipt', str(receipt), '--destination', str(trial)]
    command.append('--match-movie-polls')
    if mode == '--raw-r200-tape':
        if options.get('fast_movie_polls'):
            command.append('--fast-movie-polls')
        command += ['--from-tick', '1']
        command += (['--through-last-complete'] if options.get('through_last_complete')
                    else ['--through-tick', str(through)])
    if pace:
        command.append('--window-cadence')
    if donor is not None:
        command += ['--sound-exit-reference', str(donor)]
    for key, value in sorted(options.items()):
        if key in RAW_FLAGS or key == 'segments':
            continue
        command.append('--' + key.replace('_', '-'))
        command += [str(item) for item in value] if isinstance(value, list) else [str(value)]
    result = dict(name=name, reference=str(reference), command=command, passed=False)
    started = time.perf_counter()
    try:
        if 'segments' in options:
            path = destination / (name + '.segments.json')
            with path.open('xb') as stream:
                stream.write(segment_bytes(options))
            command += ['--segments', str(path)]
        with (destination / (name + '.log')).open('xb') as log:
            child = subprocess.run(command, stdout=log, stderr=subprocess.STDOUT)
        if child.returncode:
            raise ValueError(f'runner exited {child.returncode}; see {name}.log')
        verification = runner.read(trial / 'verification.json')
        comparison_path = trial / 'comparison.json'
        if runner.digest(comparison_path) != verification['comparison_sha256']:
            raise ValueError('comparison digest differs from verification')
        launch = runner.read(trial / 'launch.json')
        comparison = runner.read(comparison_path)
        details = check_raw_options(options, reference, trial, launch, verification, comparison)
        if options.get('through_last_complete'):
            through = details['comparison_bound']['through_tick']
        result.update(check_prefix(mode, through, launch, verification, comparison, executable))
        if mode == '--raw-r200-tape':
            result.update(replay_seconds=verification.get('seconds'),
                          permit_wait_seconds=verification.get('permit_wait_seconds'),
                          tape_sha256=launch.get('tape_sha256'))
        result.update(checked_audio_waits(launch, verification, donor))
        if through is not None:
            result['movie_read_timing'] = verification['movie_read_timing']
        if pace:
            if launch.get('window_cadence_requested') is not True:
                raise ValueError('missing Windows-cadence launch setting')
            result['window_cadence'] = verification['window_cadence']
        check_requested_options(options, launch)
        if options:
            result['requested_options'] = options
        result.update(details)
        result.update(passed=True, verification_sha256=runner.digest(trial / 'verification.json'))
    except (KeyError, TypeError, ValueError, OSError, IndexError) as error:
        result['error'] = str(error)
    result['elapsed_seconds'] = round(time.perf_counter() - started, 4)
    return result


def check_requested_options(options, launch):
    for key in ('window_cadence_from_tick', 'window_cadence_through_tick'):
        if key in options:
            observed = launch.get(key + '_requested')
            if type(observed) is not int or observed != options[key]:
                raise ValueError('missing or different bounded Windows-cadence launch setting')
    if 'tick_cap' in options:
        argv = launch.get('argv')
        if not isinstance(argv, list) or len(argv) < 5 or argv[4] != str(options['tick_cap']):
            raise ValueError('missing or different explicit tick cap')
    for key, recorded in (('observe_enemies', 'enemy_observation_requested'),
                          ('observe_r102_room', 'r102_room_observation_requested')):
        if key in options:
            span = launch.get(recorded)
            if (not isinstance(span, dict) or
                    any(type(span.get(field)) is not int for field in ('first_tick', 'last_tick')) or
                    [span.get('first_tick'), span.get('last_tick')] != options[key]):
                raise ValueError('missing or different read-only observation window')


class AdoptionInputPins:
    """Batch-local held ISO/decoder hashes; serialize pin/check/close across workers."""
    def __init__(self):
        self.pins = runner.InputPins()
        self.lock = threading.RLock()
        self.hashes = {}
        self.closed = False

    def digest(self, path):
        path = Path(path).resolve()
        key = os.path.normcase(str(path))
        with self.lock:
            if self.closed:
                raise ValueError('adoption input pins closed')
            if not self.pins.unchanged():
                raise ValueError('adoption static input changed')
            if key not in self.hashes:
                value = self.pins.pin(path, static=True)
                record = self.pins.static_inputs[str(path)]
                if not (record['identity']['st_dev'] and record['identity']['st_ino'] and record['change_time']):
                    self.closed = True
                    self.pins.close()
                    raise ValueError('adoption input lacks stable identity/change time')
                self.hashes[key] = value
            return self.hashes[key]

    def unchanged(self):
        with self.lock:
            return not self.closed and self.pins.unchanged()

    def close(self):
        with self.lock:
            self.pins.close()
            self.closed = True


def adopt_route(route, source, receipt, executable, input_pins=None):
    own = input_pins is None
    pins = input_pins if input_pins is not None else AdoptionInputPins()
    try:
        result = _adopt_route(route, source, receipt, executable, pins)
        if not pins.unchanged():
            raise ValueError('adoption static input changed')
        return result
    finally:
        if own:
            pins.close()


def _adopt_route(route, source, receipt, executable, input_pins):
    """Authenticate retained evidence without copying, repairing or launching it."""
    name, reference, mode, through, donor, pace, options = route
    trial = source / name
    launch = runner.read(trial / 'launch.json')
    verification = runner.read(trial / 'verification.json')
    comparison = runner.read(trial / 'comparison.json')
    details = check_raw_options(options, reference, trial, launch, verification, comparison)
    if options.get('through_last_complete'):
        through = details['comparison_bound']['through_tick']
    command = launch.get('argv', launch.get('command'))
    static_paths = {Path(path).resolve() for path in command[1:3]}
    original = raw_runner.recorded_launch(reference)
    original_command = original.get('argv', original.get('command'))
    exe, build = runner.pinned_build(receipt)
    if (Path(command[0]).resolve() != exe.resolve() or runner.digest(Path(command[0])) != executable
            or Path(launch['reference']).resolve() != reference or command[5] != mode
            or command[1:3] != original_command[1:3]
            or command[4] != str(options.get('tick_cap', original_command[4]))):
        raise ValueError('adopted executable, reference or launch arguments differ')
    if launch.get('test_volume_percent') != 10:
        raise ValueError('adopted audio volume protection differs')
    if launch.get('window_cadence_requested', False) != pace:
        raise ValueError('adopted cadence differs')
    check_requested_options(options, launch)
    expected_command = raw_runner.enemy_observation.strip_argv(original_command)
    expected_command[0] = command[0]
    expected_command[3] = str(trial / ('profile' if through is not None else 'absent-card'))
    expected_command[4] = str(options.get('tick_cap', original_command[4]))
    expected_command[6] = command[6]
    enemy_request = raw_runner.enemy_observation.prepare(options.get('observe_enemies'),
                                                        int(command[4]), expected_command)
    room_observer = raw_runner.r102_room_observation.prepare(options.get('observe_r102_room'),
                                                            int(command[4]), expected_command)
    if command != expected_command:
        raise ValueError('adopted launch arguments differ')
    # Reject unrequested behavior, not just missing acknowledgements.
    for key in ('window_cadence_from_tick', 'window_cadence_through_tick'):
        if launch.get(key + '_requested') != options.get(key):
            raise ValueError('adopted bounded cadence differs')
    for key, field in (('observe_enemies', 'enemy_observation_requested'),
                       ('observe_r102_room', 'r102_room_observation_requested')):
        if key not in options and launch.get(field):
            raise ValueError('adopted observation was not requested')
    for field in ('variant_source', 'segments_sha256', 'first_changed_input_tick',
                  'written_card_source', 'display_field_schedule', 'peripheral_tape'):
        if launch.get(field) or verification.get(field):
            raise ValueError('adopted case has unsupported input changes')
    if launch.get('peripheral_input', {}).get('enabled'):
        raise ValueError('adopted peripheral input was not requested')
    checks = {'comparison.json': verification['comparison_sha256'],
              'stderr.log': verification.get('trace_sha256', verification.get('stderr_sha256'))}
    if mode == '--pad-tape':
        checks.update({'stdout.log': verification['stdout_sha256'],
                       'launch.json': verification['launch_sha256']})
        if (Path(launch['receipt']).resolve() != receipt or
                launch['receipt_sha256'] != runner.digest(receipt) or
                launch['report_sha256'] != build['report_sha256']):
            raise ValueError('adopted build receipt differs')
        for path, value in launch['input_sha256'].items():
            digest = input_pins.digest if Path(path).resolve() in static_paths else runner.digest
            if digest(Path(path)) != value:
                raise ValueError('adopted input hash differs')
    for filename, value in checks.items():
        if value is None or runner.digest(trial / filename) != value:
            raise ValueError('adopted evidence hash differs: ' + filename)
    tape = Path(command[6])
    reference_tape = Path(original_command[6])
    if (runner.digest(tape) != launch['tape_sha256'] or
            runner.digest(reference_tape) != launch['tape_sha256'] or
            original.get('tape_sha256', launch['tape_sha256']) != launch['tape_sha256']):
        raise ValueError('adopted reference input tape differs')
    input_hashes = {str(Path(path)): input_pins.digest(Path(path)) for path in command[1:3]}
    for path, value in input_hashes.items():
        prior = original.get('input_sha256', {}).get(path)
        if prior is not None and prior != value:
            raise ValueError('reference ISO/decoder input hash differs')
    iso = Path(command[1])
    disc_baseline = iso.parent / 'analysis' / 'disc-baseline.json'
    if disc_baseline.is_file():
        source_iso = runner.read(disc_baseline)['source_iso']
        if (Path(source_iso['path']).resolve() != iso.resolve() or
                source_iso['sha256'] != input_hashes[str(iso)] or
                source_iso['size'] != iso.stat().st_size):
            raise ValueError('adopted ISO differs from project disc baseline')
    trace = trial / 'stderr.log'
    reference_trace = reference / 'stderr.log'
    if mode == '--raw-r200-tape':
        baseline = raw_runner.watch.Baseline(reference_trace, 1, through, raw_from_index=0)
        if (launch['baseline_sha256'] != baseline.sha256 or
                comparison['baseline_sha256'] != baseline.sha256 or
                comparison.get('selected_fields') != 'all JSON fields' or
                comparison.get('child_exit') != verification['exit']):
            raise ValueError('adopted baseline trace differs')
        observed = raw_runner.watch.observe(baseline, trace)
        check_prefix(mode, through, launch, verification, observed, executable)
        expected_card = original.get('card_before', original.get('profile_before'))
        if (not expected_card or launch['card_before'] != expected_card or
                raw_runner.card_files(reference / 'profile') != expected_card or
                raw_runner.card_files(trial / 'profile') != expected_card):
            raise ValueError('adopted starting card differs')
        order = raw_runner.watch.PairOrder()
        rows, samples = [], []
        with trace.open(encoding='utf-8') as lines:
            for line in lines:
                if not line.endswith('\n'):
                    raise ValueError('incomplete adopted trace')
                room_observer.feed(line)
                if line.startswith('QA_NATIVE_STATE '):
                    row = raw_runner.watch.state_record(line)
                    order.accept('state', row['tick'])
                    rows.append(row)
                elif line.startswith('QA_R200_APPLIED '):
                    tick, sample = raw_runner.watch.raw_record(line)
                    order.accept('raw', tick)
                    samples.append([tick - 1, *sample])
        if (not rows or order.pending is not None or len(rows) != len(samples) or
                any(row['tick'] != i for i, row in enumerate(rows, 1)) or
                samples != raw_runner.tape_samples(tape)[:len(samples)] or
                verification['applied_samples'] != len(samples) or
                verification['terminal'] != rows[-1] or len(samples) > int(command[4]) or
                verification['exit'] not in (0, 3, 4)):
            raise ValueError('adopted terminal or consumed input differs')
        for field, value in raw_runner.enemy_observation.verify(trace, enemy_request, rows[-1]['tick']).items():
            if verification.get(field) != value:
                raise ValueError('adopted enemy observation differs')
        for field, value in raw_runner.r102_room_observation.finalize(room_observer, rows[-1]['tick']).items():
            if verification.get(field) != value:
                raise ValueError('adopted room observation differs')
    else:
        if launch['baseline_trace_sha256'] != runner.digest(reference_trace):
            raise ValueError('adopted baseline trace differs')
        compare_spec = importlib.util.spec_from_file_location('adopt_r100_compare', TOOLS / 'compare-r100-pad-traces.py')
        compare = importlib.util.module_from_spec(compare_spec)
        compare_spec.loader.exec_module(compare)
        observed = compare.compare(compare.samples(reference_trace), compare.samples(trace))
        check_prefix(mode, through, launch, verification, observed, executable)
        if Path(command[3]).exists() or verification['terminal'] != runner.read(trial / 'stdout.log'):
            raise ValueError('adopted card or terminal differs')
    movie = raw_runner.movie0.recorded_movie_polls(reference_trace, required=False)
    if movie is not None:
        if (raw_runner.movie0.recorded_movie_polls(trace, verify_fast=options.get('fast_movie_polls', False)) != movie or
                runner.digest(Path(launch['movie_poll_schedule'])) != launch['movie_poll_schedule_sha256'] or
                runner.hashlib.sha256(movie).hexdigest() != launch['movie_poll_schedule_sha256']):
            raise ValueError('adopted movie timing differs')
    elif launch.get('movie_poll_schedule'):
        raise ValueError('adopted movie schedule was not recorded by reference')
    if pace or 'window_cadence_from_tick' in options:
        tags = {}
        with trace.open(encoding='utf-8') as lines:
            for line in lines:
                for tag in ('QA_CPU_WINDOW_CADENCE', 'QA_CPU_WINDOW_CADENCE_TAIL',
                            'QA_CPU_WINDOW_CADENCE_RANGE'):
                    if line.startswith(tag + ' '):
                        tags.setdefault(tag, []).append(json.loads(line.split(' ', 1)[1]))
        cadence = tags.get('QA_CPU_WINDOW_CADENCE', [])
        tick = verification['terminal']['tick']
        if (len(cadence) != 1 or cadence[0] != verification.get('window_cadence') or
                [cadence[0].get(k) for k in ('numerator', 'denominator', 'ticks')] != [30000, 1001, tick]):
            raise ValueError('adopted actual cadence differs')
        measured = cadence[0]
        paced_ticks = tick
        if 'window_cadence_from_tick' in options:
            first = options['window_cadence_from_tick']
            last = options.get('window_cadence_through_tick', tick)
            paced_ticks = max(0, min(last, tick) - first + 1)
            tail = tags.get('QA_CPU_WINDOW_CADENCE_TAIL', [])
            if (len(tail) != 1 or tail[0] != verification.get('window_cadence_tail') or
                    tail[0].get('from_tick') != first or tail[0].get('paced_ticks') != paced_ticks):
                raise ValueError('adopted actual cadence tail differs')
            measured = tail[0]
            if 'window_cadence_through_tick' in options:
                bounded = tags.get('QA_CPU_WINDOW_CADENCE_RANGE', [])
                expected = dict(from_tick=first, through_tick=last,
                                first_paced_tick=first if paced_ticks else 0,
                                last_paced_tick=min(last, tick) if paced_ticks else 0,
                                paced_ticks=paced_ticks, seconds=measured['seconds'])
                if bounded != [expected] or verification.get('window_cadence_range') != expected:
                    raise ValueError('adopted actual cadence range differs')
        if (not math.isfinite(measured['seconds']) or measured['seconds'] < 0 or
                measured['seconds'] < (paced_ticks - 1) * 1001 / 30000):
            raise ValueError('adopted cadence duration differs')
    sound_source = donor or reference
    sound_rows = raw_runner.sound_exit_schedule.records(sound_source / 'stderr.log')
    if donor is not None:
        donor_spec = importlib.util.spec_from_file_location('adopt_sound_reference', TOOLS / 'r100_sound_reference.py')
        donor_module = importlib.util.module_from_spec(donor_spec)
        donor_spec.loader.exec_module(donor_module)
        source_metadata = donor_module.validate_donor(reference, donor)
        if source_metadata != launch.get('sound_exit_reference'):
            raise ValueError('adopted audio donor identity differs')
        sound_rows = [row for row in sound_rows if row[0] < source_metadata['through_tick']]
    if through is not None:
        sound_rows = [row for row in sound_rows if row[0] < int(command[4])]
    if sound_rows:
        sound_bytes = ''.join(' '.join(map(str, row)) + '\n' for row in sound_rows).encode('ascii')
        if runner.hashlib.sha256(sound_bytes).hexdigest() != launch.get('sound_exit_schedule_sha256'):
            raise ValueError('adopted audio schedule differs from reference')
    elif launch.get('sound_exit_schedule'):
        raise ValueError('adopted audio schedule was not recorded by reference')
    audio = raw_runner.sound_exit_schedule.verify(trial, launch, complete=False)
    for field, value in audio.items():
        if verification.get(field) != value:
            raise ValueError('adopted audio verification differs')
    result = dict(name=name, reference=str(reference), adopted_from=str(trial), passed=True,
                  input_sha256=input_hashes,
                  reference_launch_sha256=runner.digest(reference / 'launch.json'),
                  reference_trace_sha256=runner.digest(reference_trace),
                  verification_sha256=runner.digest(trial / 'verification.json'),
                  launch_sha256=runner.digest(trial / 'launch.json'),
                  evidence_sha256={name: runner.digest(trial / name) for name in checks})
    result.update(check_prefix(mode, through, launch, verification, comparison, executable))
    result.update(details)
    result.update(checked_audio_waits(launch, verification, donor))
    if options:
        result['requested_options'] = options
    return result


def resume_route(route, destination, receipt, executable, source, adopt_only, input_pins=None):
    trial = source / route[0] if source else None
    if trial is not None and (trial / 'verification.json').is_file():
        try:
            return adopt_route(route, source, receipt, executable, input_pins)
        except (KeyError, TypeError, ValueError, OSError, IndexError) as error:
            return dict(name=route[0], passed=False, adopted_from=str(trial), error=str(error))
    if adopt_only:
        return dict(name=route[0], passed=False, error='completed case unavailable; adoption only')
    return run_route(route, destination, receipt, executable)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    inputs = parser.add_mutually_exclusive_group(required=True)
    inputs.add_argument('--plan', type=Path,
                        help='JSON array of name and reference, with through_tick or through_last_complete=true '
                             'for raw recordings (match_movie_polls=true is implicit). Set fast_movie_polls=true '
                             'to require recorded Movie0 polls and omit CPU movie sleeps. Raw tick_cap defaults '
                             'to the recorded limit. Inline segments after an explicit through_tick use '
                             'the segment end by default and require a fresh batch. '
                             'Set observe_from_tick=N or observe_before_stop=N '
                             '(N ticks before a failed through_last_complete terminal, minimum tick 1) '
                             'for both observations through the cap. R100 pad recordings also accept '
                             'sound_exit_reference.')
    inputs.add_argument('--retry-raw', action='append', type=retry_raw, metavar='NAME=DIR',
                        help='repeat for each failed raw recording. Match through its last complete tick '
                             'with movie polls, and save the reusable plan in DESTINATION/plan.json.')
    parser.add_argument('--fast-movie-polls', action='store_true',
                        help='with --retry-raw, require recorded Movie0 polls and omit CPU movie sleeps')
    parser.add_argument('--observe-before-stop', type=int, metavar='N',
                        help='with --retry-raw, start both observations N ticks before each stop '
                             '(default 48, minimum 0) through the recorded cap.')
    parser.add_argument('--receipt', required=True, type=Path, help='archived startup-cpu-qa link receipt')
    parser.add_argument('--destination', required=True, type=Path, help='fresh result directory')
    parser.add_argument('--jobs', type=int, choices=range(1, 5), default=2)
    parser.add_argument('--adopt-from', type=Path, help='read completed case directories from an interrupted batch')
    parser.add_argument('--adopt-only', action='store_true', help='never launch; fail if a completed case is unavailable')
    args = parser.parse_args()
    if args.fast_movie_polls and not args.retry_raw:
        parser.error('--fast-movie-polls requires --retry-raw (use fast_movie_polls in a plan)')
    if args.observe_before_stop is not None and (not args.retry_raw or args.observe_before_stop < 0):
        parser.error('--observe-before-stop requires --retry-raw and a nonnegative integer')
    try:
        receipt, destination = args.receipt.resolve(), args.destination.resolve()
        generated = None
        if args.retry_raw:
            lead = 48 if args.observe_before_stop is None else args.observe_before_stop
            plan = destination / 'plan.json'
            generated = [dict(name=name, reference=str(directory.resolve()), through_last_complete=True,
                              match_movie_polls=True, observe_before_stop=lead)
                         for name, directory in args.retry_raw]
            if args.fast_movie_polls:
                for row in generated:
                    row['fast_movie_polls'] = True
        else:
            plan = args.plan.resolve()
        routes = read_plan(plan, destination, rows=generated)
        source = args.adopt_from.resolve() if args.adopt_from else None
        if source and any('segments' in route[-1] for route in routes):
            raise ValueError('segments require a fresh batch without --adopt-from')
        if args.adopt_only and source is None:
            raise ValueError('--adopt-only requires --adopt-from')
        if source and (source == destination or source in destination.parents or destination in source.parents):
            raise ValueError('adoption source and destination overlap')
        _, build = runner.pinned_build(receipt)
        executable = build['executable_sha256']
        destination.mkdir(parents=True, exist_ok=False)
        if generated is not None:
            runner.write(plan, generated)
        started = time.perf_counter()
        input_pins = AdoptionInputPins()
        try:
            with ThreadPoolExecutor(max_workers=args.jobs) as pool:
                futures = [pool.submit(resume_route, route, destination, receipt, executable,
                                       source, args.adopt_only, input_pins) for route in routes]
                results = [future.result() for future in futures]
            if not input_pins.unchanged():
                for result in results:
                    if 'adopted_from' in result:
                        result.update(passed=False, error='adoption static input changed before batch completion')
            static_inputs = dict(bytes_read=input_pins.pins.bytes_read, files=input_pins.pins.static_inputs)
        finally:
            input_pins.close()
        passed = all(result['passed'] for result in results)
        runner.write(destination / 'results.json', dict(passed=passed, executable_sha256=executable,
                     receipt=str(receipt), receipt_sha256=runner.digest(receipt), routes=results,
                     adoption_static_inputs=static_inputs, jobs=args.jobs,
                     batch_seconds=round(time.perf_counter() - started, 4)))
        print(f"{sum(result['passed'] for result in results)}/{len(results)} matched. {destination / 'results.json'}")
        return 0 if passed else 1
    except (KeyError, TypeError, OSError, ValueError) as error:
        parser.exit(1, f'{error}\n')


if __name__ == '__main__':
    raise SystemExit(main())
