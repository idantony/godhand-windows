"""Replay several archived physical-input routes on one pinned Windows CPU build."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import importlib.util
import json
from pathlib import Path
import re
import subprocess
import sys


TOOLS = Path(__file__).resolve().parent
R100 = TOOLS / 'replay-r100-newgame-cpu-case.py'
RAW = TOOLS / 'replay-startup-cpu-case.py'
RAW_OPTIONS = {'tick_cap', 'window_cadence_from_tick', 'window_cadence_through_tick',
               'observe_enemies', 'observe_r102_room'}
spec = importlib.util.spec_from_file_location('r100_cpu_routes', R100)
runner = importlib.util.module_from_spec(spec)
spec.loader.exec_module(runner)


def read_plan(path, destination):
    rows = runner.read(path)
    if not isinstance(rows, list) or not rows:
        raise ValueError('route plan must be a nonempty JSON array')
    routes = []
    names = set()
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
        launch = runner.read(reference / 'launch.json')
        argv = launch.get('command', launch.get('argv'))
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
            if type(through) is not int or through <= 0:
                raise ValueError(f'{name}: set through_tick for the exact raw/state prefix')
        elif mode != '--pad-tape' or 'through_tick' in row:
            raise ValueError(f'{name}: expected a physical-pad recording, with through_tick only for raw tapes')
        options = {key: row[key] for key in RAW_OPTIONS if key in row}
        if options and mode != '--raw-r200-tape':
            raise ValueError(f'{name}: bounded pacing, caps and observations require a raw controller recording')
        for key in ('tick_cap', 'window_cadence_from_tick', 'window_cadence_through_tick'):
            if key in options and (type(options[key]) is not int or options[key] <= 0):
                raise ValueError(f'{name}: {key} must be a positive integer')
        start, end = (options.get(key) for key in ('window_cadence_from_tick', 'window_cadence_through_tick'))
        if (pace and start is not None) or (end is not None and (start is None or end < start)):
            raise ValueError(f'{name}: inconsistent bounded window cadence')
        cap = options.get('tick_cap')
        if cap is not None and (cap < through or (start is not None and start > cap) or (end is not None and end > cap)):
            raise ValueError(f'{name}: tick_cap does not cover comparison or cadence')
        for key in ('observe_enemies', 'observe_r102_room'):
            if key not in options:
                continue
            span = options[key]
            if (not isinstance(span, list) or len(span) != 2 or
                    any(type(value) is not int or value <= 0 for value in span) or
                    span[1] < span[0] or (cap is not None and span[1] > cap)):
                raise ValueError(f'{name}: {key} must be an ordered two-tick range within tick_cap')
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


def run_route(route, destination, receipt, executable):
    name, reference, mode, through, donor, pace, options = route
    trial = destination / name
    command = [sys.executable, '-B', str(RAW if through is not None else R100),
               '--reference', str(reference), '--receipt', str(receipt), '--destination', str(trial)]
    command.append('--match-movie-polls')
    if through is not None:
        command += ['--from-tick', '1', '--through-tick', str(through)]
    if pace:
        command.append('--window-cadence')
    if donor is not None:
        command += ['--sound-exit-reference', str(donor)]
    for key, value in sorted(options.items()):
        command.append('--' + key.replace('_', '-'))
        command += [str(item) for item in value] if isinstance(value, list) else [str(value)]
    result = dict(name=name, reference=str(reference), command=command, passed=False)
    try:
        with (destination / (name + '.log')).open('xb') as log:
            child = subprocess.run(command, stdout=log, stderr=subprocess.STDOUT)
        if child.returncode:
            raise ValueError(f'runner exited {child.returncode}; see {name}.log')
        verification = runner.read(trial / 'verification.json')
        comparison_path = trial / 'comparison.json'
        if runner.digest(comparison_path) != verification['comparison_sha256']:
            raise ValueError('comparison digest differs from verification')
        launch = runner.read(trial / 'launch.json')
        result.update(check_prefix(mode, through, launch, verification,
                                   runner.read(comparison_path), executable))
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
        result.update(passed=True, verification_sha256=runner.digest(trial / 'verification.json'))
    except (KeyError, TypeError, ValueError, OSError) as error:
        result['error'] = str(error)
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--plan', required=True, type=Path,
                        help='JSON array of name and reference, with through_tick for raw recordings '
                             'or optional sound_exit_reference for R100 pad recordings')
    parser.add_argument('--receipt', required=True, type=Path, help='archived startup-cpu-qa link receipt')
    parser.add_argument('--destination', required=True, type=Path, help='fresh result directory')
    parser.add_argument('--jobs', type=int, choices=range(1, 5), default=2)
    args = parser.parse_args()
    try:
        plan, receipt, destination = (path.resolve() for path in (args.plan, args.receipt, args.destination))
        routes = read_plan(plan, destination)
        _, build = runner.pinned_build(receipt)
        executable = build['executable_sha256']
        destination.mkdir(parents=True, exist_ok=False)
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            futures = [pool.submit(run_route, route, destination, receipt, executable) for route in routes]
            results = [future.result() for future in futures]
        passed = all(result['passed'] for result in results)
        runner.write(destination / 'results.json', dict(passed=passed, executable_sha256=executable,
                     receipt=str(receipt), receipt_sha256=runner.digest(receipt), routes=results))
        print(f"{sum(result['passed'] for result in results)}/{len(results)} matched. {destination / 'results.json'}")
        return 0 if passed else 1
    except (KeyError, TypeError, OSError, ValueError) as error:
        parser.exit(1, f'{error}\n')


if __name__ == '__main__':
    raise SystemExit(main())
