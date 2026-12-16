"""Summarize recorded R103 arena observations; never run or repair a replay."""
import argparse
import hashlib
import importlib.util
import json
import math
from pathlib import Path
import struct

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


def unsigned(value, bits):
    return type(value) is int and 0 <= value < 1 << bits


def boss_pair(roster, rows):
    """The host emits every enemy, then closes the tick with one roster."""
    if not (unsigned(roster.get('status'), 32) and roster['status'] == 0 and
            unsigned(roster.get('count'), 64) and roster['count'] == len(rows) and
            unsigned(roster.get('room'), 32) and roster['room'] == 0x103 and
            unsigned(roster.get('room_epoch'), 64) and roster['room_epoch']):
        return None
    handles, bosses = set(), {}
    for row in rows:
        if not row or not all(unsigned(row.get(k), 32) for k in ('room', 'handle', 'kind', 'dependency')) or \
                not unsigned(row.get('room_epoch'), 64) or not unsigned(row.get('stamp'), 16) or \
                not unsigned(row.get('hp'), 16) or not row['handle'] or row['handle'] in handles or \
                any(row[k] != roster[k] for k in ('tick', 'room', 'room_epoch')):
            return None
        handles.add(row['handle'])
        stamp = row['stamp']
        if stamp in (0, 1) or row['dependency'] in (0x214, 0x215):
            if stamp not in (0, 1) or stamp in bosses or row['kind'] != 0x204 or row['dependency'] != 0x214 + stamp:
                return None
            bosses[stamp] = row
    if len(bosses) != 2:
        return None
    return [bosses[i]['handle'] for i in (0, 1)], [bosses[i]['hp'] for i in (0, 1)]


def heat_sample(roster):
    """Decode only the known, finite binary32 meter on this roster."""
    resources = roster.get('resources')
    if not isinstance(resources, dict) or resources.get('known') is not True:
        return None
    heat = resources.get('heat')
    if not isinstance(heat, dict) or not unsigned(heat.get('mode'), 1):
        return None
    bits = (heat.get('max_bits'), heat.get('current_bits'))
    if not all(unsigned(v, 32) for v in bits):
        return None
    maximum, current = struct.unpack('<ff', struct.pack('<II', *bits))
    if not (math.isfinite(maximum) and maximum > 0 and 0 <= current <= maximum):
        return None
    return dict(max=maximum, current=current, mode=heat['mode'])


def observe_hp(group, state, pair, roster, coverage):
    player = state.get('player')
    epoch = state.get('room_epoch', group['room_epoch'])
    if not (unsigned(state.get('phase'), 32) and state['phase'] == 0 and state.get('frontier') == '00000000' and
            unsigned(state.get('room'), 32) and unsigned(epoch, 64) and epoch == group['room_epoch'] and
            isinstance(player, list) and player and unsigned(player[0], 16)):
        return
    handles, (a, b) = pair
    tick = state['tick']
    if group['boss_hp'] is None:
        group['boss_hp'] = {'handles_by_stamp': handles, 'first_tick': tick, 'samples': 0,
                            'handle_mismatches': 0, 'changes': [], 'minimum_total_player_alive': None,
                            'minimum_total_all_alive': None, 'first_full_heat': None,
                            'first_heat_activation': None, 'player_hp_drops': []}
    hp = group['boss_hp']
    if handles != hp['handles_by_stamp']:
        hp['handle_mismatches'] += 1
        return
    hp['last_tick'] = tick
    hp['samples'] += 1
    values = dict(stamp0_hp=a, stamp1_hp=b, player_hp=player[0])
    row = dict(tick=tick, total_hp=a + b, **values, comparison_coverage=coverage(tick))
    heat = heat_sample(roster)
    sample = dict(row, heat=heat)
    previous = group.get('_previous')
    group['_previous'] = sample
    if not previous or any(previous[k] != v for k, v in values.items()):
        # Retain the original HP-only records for old traces.
        hp['changes'].append(sample if heat else row)
    if previous and previous['tick'] + 1 == tick:
        if player[0] < previous['player_hp']:
            hp['player_hp_drops'].append(dict(before=previous, after=sample))
        if (player[0] and previous['player_hp'] and heat and heat['mode'] == 1 and
                previous['heat'] and previous['heat']['mode'] == 0 and hp['first_heat_activation'] is None):
            hp['first_heat_activation'] = sample
    if player[0]:
        if heat and heat['mode'] == 0 and heat['current'] == heat['max'] and hp['first_full_heat'] is None:
            hp['first_full_heat'] = sample
        for key, eligible in (('minimum_total_player_alive', True), ('minimum_total_all_alive', a and b)):
            if eligible and (hp[key] is None or a + b < hp[key]['total_hp']):
                hp[key] = sample


def validate_wave_event(row):
    if (not positive(row.get('room_epoch')) or not unsigned(row['room_epoch'], 64) or
            row.get('event') not in ('wave_begin', 'dead_poll', 'boss_ready', 'room_ready',
                                     'reinforcements_ready', 'return_jump_enabled') or
            ('frame_clock' in row and not unsigned(row['frame_clock'], 32))):
        raise ValueError('invalid wave event')
    known, dead = row.get('known_stamps_mask'), row.get('dead_stamps_mask')
    both, six = row.get('both_bosses_dead'), row.get('six_registered')
    if (any(v is not None and not unsigned(v, 10) for v in (known, dead)) or
            (six is not None and (not unsigned(six, 3) or six > 6)) or
            (both is not None and type(both) is not bool)):
        raise ValueError('invalid wave observation')
    if known is not None and dead is not None:
        if (dead & ~known or (both is not None and (known & 3 != 3 or both != (dead & 3 == 3))) or
                (six is not None and (known & 252 != 252 or six != bin((dead & 252) >> 2).count('1')))):
            raise ValueError('conflicting wave masks')
    if row['event'] == 'dead_poll':
        if not unsigned(row.get('stamp'), 4) or row['stamp'] >= 10 or type(row.get('dead')) is not bool:
            raise ValueError('invalid dead predicate')
        bit = 1 << row['stamp']
        if ((known is not None and not known & bit) or
                (dead is not None and bool(dead & bit) != row['dead'])):
            raise ValueError('dead predicate conflicts with masks')


def summarize(case):
    case = Path(case).resolve()
    comparison_file, comparison = frontier.document(case / 'comparison.json')
    verification_file, verification = frontier.document(case / 'verification.json')
    launch_file, _ = frontier.document(case / 'launch.json')
    comparison, verification = comparison or {}, verification or {}
    # The no-card host compares a separate opening input stream. Its
    # terminal is the stdout scheduler result, not a QA_NATIVE_STATE row.
    no_card = verification.get('status') == 'observed' and 'stderr_sha256' in verification
    path = case / 'stderr.log'
    digest = hashlib.sha256()
    states, rosters, events, wheels, failures = {}, {}, [], [], []
    pending_tick, pending, pairs, ambiguous = None, [], {}, set()
    malformed, applied_tick, last_tick = 0, None, None
    tags = {'QA_NATIVE_STATE', 'NATIVE_ENEMY_STATE', 'NATIVE_ENEMY_ROSTER', 'QA_R103_WAVE_TRACE', 'QA_R103_ROULETTE',
            'NATIVE_FRONTIER', 'NATIVE_SEQUENCE_SOUND_STOP', 'QA_PLAYER_FRAME_STOP', 'QA_ROUTE_STOP'}
    pending_events = []
    if path.is_file():
        with path.open('rb') as stream:
            for line, raw in enumerate(stream, 1):
                digest.update(raw)
                tag, _, payload = raw.decode('utf-8', errors='replace').partition(' ')
                if tag == 'QA_R200_APPLIED':
                    try:
                        applied_tick = int(payload.split()[0]) + 1
                        if not positive(applied_tick) or not unsigned(applied_tick, 64):
                            applied_tick = None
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
                    if tag in ('QA_NATIVE_STATE', 'NATIVE_ENEMY_STATE', 'NATIVE_ENEMY_ROSTER', 'QA_R103_ROULETTE'):
                        if not positive(row.get('tick')) or row['tick'] >= 1 << 64:
                            raise ValueError('invalid tick')
                    if tag == 'QA_NATIVE_STATE':
                        if last_tick is not None and row['tick'] <= last_tick:
                            ambiguous.add(row['tick'])
                            raise ValueError('non-increasing state tick')
                        # Some no-card updates have no pad sample. Resolve
                        # callbacks only between consecutive state records
                        # and only against the closing roster's own epoch.
                        for event in pending_events:
                            roster = rosters.get(row['tick'], {})
                            if (last_tick is not None and row['tick'] == last_tick + 1
                                    and row.get('room') == roster.get('room') == 0x103
                                    and roster.get('room_epoch') == event['room_epoch']
                                    and row['tick'] not in ambiguous):
                                event['tick'] = row['tick']
                        pending_events.clear()
                        last_tick = row['tick']
                        states[row['tick']] = row
                    elif tag == 'NATIVE_ENEMY_STATE':
                        tick = row['tick']
                        if pending_tick is not None and pending_tick != tick:
                            # A missing roster cannot lend actors to the next tick.
                            ambiguous.add(pending_tick)
                            pending.clear()
                        if tick in rosters:
                            ambiguous.add(tick)
                        pending_tick = tick
                        pending.append(row)
                    elif tag == 'NATIVE_ENEMY_ROSTER':
                        tick = row['tick']
                        if tick in rosters:
                            ambiguous.add(tick)
                            if rosters[tick] != row:
                                raise ValueError('conflicting roster')
                        pair = boss_pair(row, pending)
                        if pair:
                            pairs[tick] = pair
                        rosters[tick] = row
                    elif tag == 'QA_R103_WAVE_TRACE':
                        validate_wave_event(row)
                        # A completed state closes its input. The room clock is
                        # independent and cannot supply a missing replay tick.
                        tick = applied_tick if applied_tick and applied_tick > (last_tick or 0) else None
                        events.append(dict(line=line, tick=tick, **row))
                        if no_card:
                            pending_events.append(events[-1])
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
                    if tag == 'NATIVE_ENEMY_STATE':
                        pending.append(None)
                finally:
                    if tag == 'NATIVE_ENEMY_ROSTER':
                        pending_tick = None
                        pending.clear()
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
    if no_card:
        out_file, result = frontier.document(case / 'stdout.log')
        checks = {
            'trace_sha256_matches': bool(trace_hash and verification['stderr_sha256'] == trace_hash),
            'launch_sha256_matches': bool(launch_file.get('sha256') and
                                          launch_file['sha256'] == verification.get('launch_sha256')),
            'terminal_matches': bool(result and terminal and result == verification.get('terminal')
                                     and out_file['sha256'] == verification.get('stdout_sha256')
                                     and result.get('ticks') == last_tick
                                     and result.get('frontier') == terminal.get('frontier')
                                     and unsigned(terminal.get('room'), 16)
                                     and result.get('room') == format(terminal['room'], '04X')),
            'run_complete': all(verification.get(key) is True for key in
                                ('cleanup_complete', 'input_identity_unchanged', 'absent_card_remained_absent',
                                 'strict_prefix_matched', 'selected_prefix_matched')),
        }
    if malformed or False in checks.values():
        integrity = 'failed'
    elif no_card:
        integrity = 'observed'
    else:
        integrity = 'verified' if all(v is True for v in checks.values()) else 'unverified'
    epochs = {}

    def coverage(tick):
        if not positive(tick):
            return 'tick_unassigned'
        if integrity == 'observed':
            return 'observed_extension'
        return 'matched_prefix' if integrity == 'verified' and first <= tick <= last else 'observed_extension' if integrity == 'verified' else 'unverified_observation'

    def group(epoch):
        return epochs.setdefault(epoch, {'room_epoch': epoch, 'observed_tick_range': None,
            'wave_begin': [], 'first_dead_poll_true': {}, 'six_registered': None,
            'both_bosses_dead': None, 'first_all_dead': None, 'script_boundaries': [], 'roulette_sessions': [], 'boss_hp': None})

    # New Game replaces the presentation actors in the same epoch.
    # Anchor to the complete pair on the first actual wave. Never transfer
    # health between handles, even for actors with the same stamp.
    first_wave = {}
    if no_card:
        for event in events:
            t = event['tick']
            if (event['event'] == 'wave_begin' and event.get('wave') == 0 and t in pairs
                    and t not in ambiguous and rosters[t].get('room_epoch') == event['room_epoch']
                    and states.get(t, {}).get('room') == 0x103):
                first_wave.setdefault(event['room_epoch'], t)
    for tick, roster in sorted(rosters.items()):
        state = states.get(tick)
        if roster.get('room') != 0x103 or not positive(roster.get('room_epoch')) or not state or state.get('room') != 0x103:
            continue
        g = group(roster['room_epoch'])
        g['observed_tick_range'] = [g['observed_tick_range'][0], tick] if g['observed_tick_range'] else [tick, tick]
        if tick in pairs and tick not in ambiguous and tick >= first_wave.get(roster['room_epoch'], 0):
            observe_hp(g, state, pairs[tick], roster, coverage)
    # The optional upper pair uses stamps 8 and 9. Select the population
    # per epoch, even when the trace begins after reinforcements_ready.
    reinforced = {e['room_epoch'] for e in events if e['event'] == 'reinforcements_ready'
                  or (e.get('known_stamps_mask') or 0) & 0x300
                  or (e['event'] == 'dead_poll' and e['stamp'] >= 8)}
    for event in events:
        g = group(event['room_epoch'])
        full_mask = 0x3ff if event['room_epoch'] in reinforced else 0xff
        event['comparison_coverage'] = coverage(event['tick'])
        # The host retains these masks within a single room epoch. Never
        # combine separate polls or infer an aggregate from HP.
        if (g['first_all_dead'] is None and event.get('known_stamps_mask') == full_mask and
                event.get('dead_stamps_mask') == full_mask and event.get('both_bosses_dead') is True):
            g['first_all_dead'] = event
        if event['event'] == 'wave_begin':
            if not any(e['wave'] == event.get('wave') for e in g['wave_begin']):
                g['wave_begin'].append(event)
        elif event['event'] == 'dead_poll' and event['dead']:
            g['first_dead_poll_true'].setdefault(str(event['stamp']), event)
        elif event['event'] in ('boss_ready', 'room_ready', 'reinforcements_ready', 'return_jump_enabled'):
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
    for g in epochs.values():
        g.pop('_previous', None)
        hp = g['boss_hp']
        if hp:
            # Chronological rows preserve the first tie and its actual companions.
            hp['minimum_total'] = min(hp['changes'], key=lambda s: s['total_hp'])
            hp['minimum_by_stamp'] = {stamp: min(hp['changes'], key=lambda s: s[f'stamp{stamp}_hp'])
                                      for stamp in ('0', '1')}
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
        'scope': ('Recorded observations only. Comparison covers only its explicit input/state prefix. '
                  'No-card observations check the launch, logs and terminal. Use verify-r105-battle.py for the route. '
                  'Enemy HP is an observation even within that prefix. Later ticks are observed extension. '
                  'Boss HP includes the first complete pair and subsequent changes to either boss or player HP. '
                  'Alive filters require positive observed HP. Full heat means mode 0 at maximum with positive player HP. '
                  'Activation requires adjacent live observations changing mode 0 to 1. Drops require consecutive samples. '
                  'First all dead requires one event with both masks complete (255 or 1023 with reinforcements) and both_bosses_dead true. '
                  'HP changes establish neither cause nor death. Verified hashes do not establish victory or completion. '
                  'Epochs never share kills. Absent observations remain unknown. UI and room epochs are independent. '
                  'No input recommendation is emitted.')}


def poll_time(event):
    if not event:
        return None
    return {k: event.get(k) for k in ('tick', 'frame_clock', 'comparison_coverage')}


def batch_summary(cases):
    """One comparison row per case and epoch, including missing evidence."""
    rows = []
    for case in cases:
        report = summarize(case)
        status = report['integrity']['status']
        comparison = report['comparison']
        for epoch in report['room_epochs'] or [{}]:
            hp = epoch.get('boss_hp') or {}
            drops = hp.get('player_hp_drops', [])
            bosses = {}
            for stamp in ('0', '1'):
                # HP is unsigned and the minimum preserves the first tie.
                minimum = hp.get('minimum_by_stamp', {}).get(stamp)
                zero = minimum if minimum and minimum[f'stamp{stamp}_hp'] == 0 else None
                bosses[stamp] = dict(first_zero_hp={k: zero[k] for k in ('tick', 'comparison_coverage')} if zero else None,
                    first_dead_poll_true=poll_time(epoch.get('first_dead_poll_true', {}).get(stamp)))
            rows.append(dict(case=report['case'], room_epoch=epoch.get('room_epoch'),
                integrity=status, handles_by_stamp=hp.get('handles_by_stamp'),
                bosses_by_stamp=bosses, first_all_dead=poll_time(epoch.get('first_all_dead')),
                return_jump_enabled=poll_time(next((e for e in epoch.get('script_boundaries', [])
                                                    if e['event'] == 'return_jump_enabled'), None)),
                matched_input_state_ticks=[comparison['from_tick'], comparison['through_tick']] if status == 'verified' else None,
                minimum_total_player_alive=hp.get('minimum_total_player_alive'),
                first_full_heat_tick=(hp.get('first_full_heat') or {}).get('tick'),
                first_heat_activation_tick=(hp.get('first_heat_activation') or {}).get('tick'),
                before_player_hp_drops=[d['before']['tick'] for d in drops] if hp else None,
                first_drop_to_zero_tick=next((d['after']['tick'] for d in drops if not d['after']['player_hp']), None)))
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    inputs = parser.add_mutually_exclusive_group(required=True)
    inputs.add_argument('case', type=Path, nargs='?')
    inputs.add_argument('--batch', type=Path, nargs='+', metavar='CASE',
                        help='Compact rows by directory and room epoch, without combining minima')
    parser.add_argument('--output', type=Path, help='Fresh JSON output; otherwise stdout')
    args = parser.parse_args()
    result = batch_summary(args.batch) if args.batch else summarize(args.case)
    if args.output:
        with args.output.open('x', encoding='utf-8') as stream:
            json.dump(result, stream, indent=2, allow_nan=False)
            stream.write('\n')
    elif args.batch:
        print('[\n' + ',\n'.join(json.dumps(row, allow_nan=False) for row in result) + '\n]')
    else:
        print(json.dumps(result, indent=2, allow_nan=False))


if __name__ == '__main__':
    main()
