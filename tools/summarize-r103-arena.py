"""Summarize recorded R103 arena observations; never run or repair a replay."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path

_spec = importlib.util.spec_from_file_location('arena_frontier', Path(__file__).with_name('summarize-cpu-frontier.py'))
frontier = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(frontier)


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('duplicate JSON field')
        result[key] = value
    return result


def positive(value):
    return type(value) is int and value > 0


def summarize(case):
    case = Path(case).resolve()
    comparison_file, comparison = frontier.document(case / 'comparison.json')
    verification_file, verification = frontier.document(case / 'verification.json')
    launch_file, _ = frontier.document(case / 'launch.json')
    comparison, verification = comparison or {}, verification or {}
    path = case / 'stderr.log'
    digest = hashlib.sha256()
    states, rosters, events, wheels, failures = {}, {}, [], [], []
    malformed, applied_tick, last_tick = 0, None, None
    tags = {'QA_NATIVE_STATE', 'NATIVE_ENEMY_ROSTER', 'QA_R103_WAVE_TRACE', 'QA_R103_ROULETTE',
            'NATIVE_FRONTIER', 'NATIVE_SEQUENCE_SOUND_STOP', 'QA_PLAYER_FRAME_STOP', 'QA_ROUTE_STOP'}
    if path.is_file():
        with path.open('rb') as stream:
            for line, raw in enumerate(stream, 1):
                digest.update(raw)
                tag, _, payload = raw.decode('utf-8', errors='replace').partition(' ')
                if tag == 'QA_R200_APPLIED':
                    try:
                        applied_tick = int(payload.split()[0]) + 1
                    except (ValueError, IndexError):
                        applied_tick = None
                if tag not in tags:
                    continue
                try:
                    if not raw.endswith(b'\n'):
                        raise ValueError('unfinished record')
                    row = json.loads(payload, parse_constant=frontier.reject_constant, object_pairs_hook=unique_object)
                    if not isinstance(row, dict):
                        raise ValueError('expected object')
                    if tag in ('QA_NATIVE_STATE', 'NATIVE_ENEMY_ROSTER', 'QA_R103_ROULETTE'):
                        if not positive(row.get('tick')):
                            raise ValueError('invalid tick')
                    if tag == 'QA_NATIVE_STATE':
                        if last_tick is not None and row['tick'] <= last_tick:
                            raise ValueError('non-increasing state tick')
                        last_tick = row['tick']
                        states[row['tick']] = row
                    elif tag == 'NATIVE_ENEMY_ROSTER':
                        tick = row['tick']
                        if tick in rosters and rosters[tick] != row:
                            raise ValueError('conflicting roster')
                        rosters[tick] = row
                    elif tag == 'QA_R103_WAVE_TRACE':
                        if not positive(row.get('room_epoch')) or row.get('event') not in ('wave_begin', 'dead_poll', 'boss_ready', 'room_ready'):
                            raise ValueError('invalid wave event')
                        if row['event'] == 'dead_poll' and (type(row.get('stamp')) is not int or
                                not 0 <= row['stamp'] < 8 or type(row.get('dead')) is not bool):
                            raise ValueError('invalid dead predicate')
                        events.append(dict(line=line, tick=applied_tick, **row))
                    elif tag == 'QA_R103_ROULETTE':
                        choices, disabled = row.get('choices'), row.get('disabled')
                        if not isinstance(choices, list) or not isinstance(disabled, list) or len(choices) != len(disabled) or \
                                row.get('count') != len(choices) or len(choices) > 35 or \
                                any(type(c) is not int or c < 0 for c in choices) or \
                                any(type(d) is not int or d not in (0, 1) for d in disabled):
                            raise ValueError('invalid roulette choices')
                        wheels.append(dict(line=line, **row))
                    else:
                        failures.append(dict(tag=tag, line=line, tick=applied_tick, value=row))
                except (ValueError, TypeError, KeyError):
                    malformed += 1
    terminal = states.get(last_tick)
    trace_hash = digest.hexdigest() if path.is_file() else None
    checks = {
        'trace_sha256_matches': verification.get('trace_sha256') == trace_hash if verification.get('trace_sha256') else None,
        'comparison_sha256_matches': verification.get('comparison_sha256') == comparison_file.get('sha256') if verification.get('comparison_sha256') else None,
        'terminal_matches': verification.get('terminal') == terminal if verification.get('terminal') is not None else None,
        'comparison_matched': comparison.get('status') == 'matched' if comparison.get('status') else None,
        'verified_prefix': verification.get('status') == 'verified-prefix' if verification.get('status') else None,
        'comparison_all_fields': comparison.get('explicitly_ignored_fields') == [] if comparison else None,
    }
    first, last = comparison.get('from_tick'), comparison.get('through_tick')
    checks['comparison_counts_match_range'] = (positive(first) and type(last) is int and last >= first and
        comparison.get('matched') == {'raw': last - first + 1, 'state': last - first + 1}) if comparison else None
    integrity = 'failed' if malformed or False in checks.values() else 'verified' if all(v is True for v in checks.values()) else 'unverified'
    epochs = {}

    def group(epoch):
        return epochs.setdefault(epoch, {'room_epoch': epoch, 'observed_tick_range': None,
            'wave_begin': [], 'first_dead_poll_true': {}, 'six_registered': None,
            'both_bosses_dead': None, 'script_boundaries': [], 'roulette_sessions': []})

    for tick, roster in sorted(rosters.items()):
        state = states.get(tick)
        if roster.get('room') != 0x103 or not positive(roster.get('room_epoch')) or not state or state.get('room') != 0x103:
            continue
        g = group(roster['room_epoch'])
        g['observed_tick_range'] = [g['observed_tick_range'][0], tick] if g['observed_tick_range'] else [tick, tick]
    for event in events:
        g = group(event['room_epoch'])
        if event['event'] == 'wave_begin':
            if not any(e['wave'] == event.get('wave') for e in g['wave_begin']):
                g['wave_begin'].append(event)
        elif event['event'] == 'dead_poll' and event['dead']:
            g['first_dead_poll_true'].setdefault(str(event['stamp']), event)
        elif event['event'] in ('boss_ready', 'room_ready'):
            g['script_boundaries'].append(event)
        # Null means unknown, not zero; use only the original emitted aggregate.
        for key in ('six_registered', 'both_bosses_dead'):
            if key in event:
                g[key] = event[key]
    unassigned, active = [], {}
    for wheel in wheels:
        tick = wheel['tick']
        roster, state = rosters.get(tick, {}), states.get(tick, {})
        epoch = roster.get('room_epoch')
        if roster.get('room') != 0x103 or state.get('room') != 0x103 or not positive(epoch):
            unassigned.append(wheel)
            continue
        # UI-resource epoch is a different lifetime from the room epoch.
        key = (epoch, wheel.get('ui_resource_epoch'))
        session = active.get(key)
        if session is None or (session['last_mode'] == 0 and wheel.get('mode') != 0):
            session = {'first_tick': tick, 'last_tick': tick, 'last_mode': None,
                       'ui_resource_epoch': wheel.get('ui_resource_epoch'), 'observations': [], 'confirmed_commands': []}
            group(epoch)['roulette_sessions'].append(session)
            active[key] = session
        identity = {k: v for k, v in wheel.items() if k not in ('tick', 'line')}
        if not session['observations'] or identity != {k: v for k, v in session['observations'][-1].items() if k not in ('tick', 'line')}:
            session['observations'].append(wheel)
        session.update(last_tick=tick, last_mode=wheel.get('mode'))
        command = wheel.get('command', wheel.get('confirmed'))
        if type(command) is int and command >= 0 and command not in session['confirmed_commands']:
            session['confirmed_commands'].append(command)
    def coverage(tick):
        if not positive(tick):
            return 'tick_unassigned'
        return 'matched_prefix' if integrity == 'verified' and first <= tick <= last else 'observed_extension' if integrity == 'verified' else 'unverified_observation'
    for g in epochs.values():
        for event in g['wave_begin'] + list(g['first_dead_poll_true'].values()) + g['script_boundaries']:
            event['comparison_coverage'] = coverage(event['tick'])
        for session in g['roulette_sessions']:
            for wheel in session['observations']:
                wheel['comparison_coverage'] = coverage(wheel['tick'])
                wheel['enabled_choices'] = [c for c, disabled in zip(wheel['choices'], wheel['disabled']) if not disabled]
            last_wheel = session['observations'][-1]
            session['last_command14_enabled'] = 14 in last_wheel['enabled_choices']
    return {'schema_version': 1, 'case': str(case), 'integrity': dict(status=integrity, **checks),
        'evidence': {'stderr': {'path': str(path), 'sha256': trace_hash}, 'launch': launch_file,
                     'comparison': comparison_file, 'verification': verification_file},
        'comparison': {k: comparison.get(k) for k in ('status', 'from_tick', 'through_tick', 'matched', 'explicitly_ignored_fields', 'first_difference')},
        'malformed_records': malformed, 'room_epochs': [epochs[e] for e in sorted(epochs)], 'unassigned_roulette': unassigned,
        'terminal': terminal, 'failure_boundaries': failures[-8:],
        'scope': 'Recorded observations only. Comparison covers only its explicit input/state prefix; later ticks are observed extension. Verified hashes do not establish victory or completion. No HP-based death inference. Epochs never share kills; absent wave/roulette observations remain unknown. UI resource epoch is not room epoch. No input recommendation is emitted.'}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('case', type=Path)
    parser.add_argument('--output', type=Path, help='Fresh JSON output; otherwise stdout')
    args = parser.parse_args()
    result = summarize(args.case)
    if args.output:
        with args.output.open('x', encoding='utf-8') as stream:
            json.dump(result, stream, indent=2, allow_nan=False)
            stream.write('\n')
    else:
        print(json.dumps(result, indent=2, allow_nan=False))


if __name__ == '__main__':
    main()
