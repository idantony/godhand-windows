"""Compact observed combat changes in an existing CPU case (never runs the game)."""
import argparse
import importlib.util
import json
import hashlib
import math
import struct
from pathlib import Path

spec = importlib.util.spec_from_file_location('frontier', Path(__file__).with_name('summarize-cpu-frontier.py'))
frontier = importlib.util.module_from_spec(spec)
spec.loader.exec_module(frontier)



def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError('duplicate JSON field')
        result[key] = value
    return result


def room_post_matches(row, room, epoch):
    """R102 owner epoch is not the generic roster epoch in other rooms."""
    if (row.get('room') != room or type(row.get('room')) is not int or
            row.get('completed') is not True):
        return False
    owner = ('epoch', 'defeats', 'dead2', 'dead16', 'door_bit29')
    if room == 0x102:
        return (row.get('room_known') is True and type(row.get('epoch')) is int and row['epoch'] == epoch
                and type(row.get('defeats')) is int and row['defeats'] >= 0
                and all(type(row.get(k)) is bool for k in ('dead2', 'dead16', 'door_bit29'))
                and type(row.get('area15_known')) is bool
                and (type(row.get('area15_inside')) is bool if row['area15_known'] else row.get('area15_inside') is None))
    return (row.get('room_known') is False and all(k in row and row[k] is None for k in owner)
            and row.get('area15_known') is False and 'area15_inside' in row and row['area15_inside'] is None)


def room_window(launch):
    request = (launch or {}).get('r102_room_observation_requested')
    if request is not None:
        first, last = request['first_tick'], request['last_tick']
    else:
        argv = (launch or {}).get('argv', [])
        if '--observe-r102-room' not in argv:
            return None
        index = argv.index('--observe-r102-room')
        first, last = map(int, argv[index+1:index+3])
    if type(first) is not int or type(last) is not int or not 1 <= first <= last:
        raise ValueError('invalid room observation interval')
    return first, last


def tick_records(path, scan):
    """Retain only one tick; hash exactly the bytes parsed, without a second read."""
    tags = {'NATIVE_ENEMY_STATE', 'NATIVE_ENEMY_ROSTER', 'QA_R102_ROOM_POST', 'QA_NATIVE_STATE'}
    digest = hashlib.sha256()
    current, records = None, {}
    with path.open('rb') as stream:
        for raw in stream:
            digest.update(raw)
            tag, _, payload = raw.decode('utf-8', errors='replace').partition(' ')
            if tag not in tags:
                continue
            try:
                value = json.loads(payload, parse_constant=frontier.reject_constant, object_pairs_hook=unique_object)
                tick = value['tick']
                if type(tick) is not int or tick < 0 or not raw.endswith(b'\n'):
                    raise ValueError('invalid or incomplete tick record')
            except (ValueError, KeyError, TypeError):
                scan['malformed_records'] += 1
                continue
            if current is not None and tick < current:
                scan['out_of_order_records'] += 1
                continue
            if current is not None and tick != current:
                yield current, records
                records = {}
            current = tick
            records.setdefault(tag, []).append(value)
    if current is not None:
        yield current, records
    scan['sha256'] = digest.hexdigest()


def _scalar(bits):
    if type(bits) is not int or not 0 <= bits < 2**32:
        raise ValueError('bad binary32')
    value, = struct.unpack('<f', struct.pack('<I', bits))
    if not math.isfinite(value):
        raise ValueError('nonfinite coordinate')
    return value


def _point(bits):
    if not isinstance(bits, list) or len(bits) != 3:
        raise ValueError('expected XYZ')
    return [_scalar(x) for x in bits]


def positions(state, roster, enemies, limit):
    """Same-tick XZ distances. No assumptions about line of sight or targetability."""
    if type(state.get('phase')) is not int or state['phase'] != 0 or state.get('frontier') != '00000000':
        return None
    try:
        player = _point(state['xyz'])
        yaw = _scalar(roster['player_yaw_bits'])
        nearby = []
        for e in enemies:
            point = _point(e['position_bits'])
            dx, dz = point[0] - player[0], point[2] - player[2]
            radius = math.hypot(dx, dz)
            angle = math.remainder(math.atan2(dx, dz) - yaw, math.tau) if radius else None
            nearby.append(dict(handle=e['handle'], stamp=e['stamp'], dependency=e.get('dependency'),
                               hp=e.get('hp'), state=e.get('state'), xyz=point,
                               distance_xz=radius, relative_yaw_rad=angle))
        nearby.sort(key=lambda row: (row['distance_xz'], row['handle']))
        return dict(tick=state['tick'], room=state['room'], epoch=roster['room_epoch'],
                    player=state.get('player'), xyz=player, yaw_rad=yaw, nearest=nearby[:limit])
    except (KeyError, TypeError, ValueError):
        return None


def summarize(case, at_ticks=(), nearest=3):
    requested = set(at_ticks)
    if any(type(t) is not int or t < 1 for t in requested) or type(nearest) is not int or nearest < 1:
        raise ValueError('expected positive ticks and neighbor limit')
    samples = {}
    case = Path(case).resolve()
    path = case / 'stderr.log'
    launch_fact, launch = frontier.document(case / 'launch.json')
    window = room_window(launch)
    scan = {'malformed_records': 0, 'out_of_order_records': 0}
    epochs = {}
    previous_hp = {}
    last_roster = {}
    previous_room = {}
    previous_player = {}
    previous_counts = {}
    terminal = None
    last_complete_r102 = None
    invalid_rosters = 0
    for tick, records in tick_records(path, scan):
        rosters = records.get('NATIVE_ENEMY_ROSTER', [])
        rooms = records.get('QA_R102_ROOM_POST', [])
        states = records.get('QA_NATIVE_STATE', [])
        enemies = records.get('NATIVE_ENEMY_STATE', [])
        epoch = rosters[-1].get('room_epoch') if rosters else rooms[-1].get('epoch') if rooms else enemies[-1].get('room_epoch') if enemies else None
        room = (rosters or rooms or states or enemies)[-1].get('room')
        key = (room, epoch)
        group = epochs.setdefault(key, {'room': room, 'room_epoch': epoch, 'first_tick': tick,
                                      'last_tick': tick, 'events': []})
        group['last_tick'] = tick
        def emit(kind, **fields):
            group['events'].append(dict(tick=tick, observation=kind, **fields))
        current = {}
        for enemy in enemies:
            identity = (enemy.get('handle'), enemy.get('stamp'))
            current[identity] = enemy.get('hp')
            old = previous_hp.get((key, identity))
            if (key, identity) not in previous_hp or old != enemy.get('hp'):
                emit('enemy_hp', handle=identity[0], stamp=identity[1], hp=enemy.get('hp'), previous_hp=old)
            previous_hp[key, identity] = enemy.get('hp')
        if rosters:
            roster = rosters[-1]
            counts = {name: roster.get(name) for name in ('count', 'status')}
            if previous_counts.get(key) != counts:
                emit('roster_fields', **counts)
                previous_counts[key] = counts
            handles = [e.get('handle') for e in enemies]
            room_required = window is not None and window[0] <= tick <= window[1]
            complete = (len(rosters) == 1 and len(rooms) <= 1 and len(states) <= 1
                        and (not room_required or (len(rooms) == len(states) == 1))
                        and type(epoch) is int and epoch > 0 and type(room) is int
                        and type(roster.get('status')) is int and roster['status'] == 0
                        and type(roster.get('count')) is int and roster['count'] >= 0
                        and roster['count'] == len(enemies) == len(current) == len(set(handles))
                        and all(type(e.get('handle')) is int and e['handle'] > 0
                                and type(e.get('stamp')) is int
                                and type(e.get('room')) is int and type(e.get('room_epoch')) is int
                                and e.get('room') == room and e.get('room_epoch') == epoch for e in enemies)
                        and all(room_post_matches(r, room, epoch) for r in rooms)
                        and all(type(s.get('room')) is int and s.get('room') == room
                                and type(s.get('phase')) is int and s['phase'] == 0
                                and s.get('frontier') == '00000000' for s in states))
            if complete:
                if tick in requested and states and (not rooms or rooms[0].get('completed') is True):
                    sample = positions(states[0], roster, enemies, nearest)
                    if sample is not None:
                        samples[tick] = sample
                # Pair the observed outcome on one completed scheduler tick.
                # A rejected Take can temporarily publish a lower HP on the
                # following partial tick, before the counter restores HP.
                if room == 0x102 and rooms and states and rooms[0].get('completed') is True:
                    row, state = rooms[0], states[0]
                    player = state.get('player')
                    if (row.get('room_known') is True and type(row.get('defeats')) is int
                            and all(type(row.get(k)) is bool for k in ('dead2', 'dead16', 'door_bit29'))
                            and isinstance(player, list) and player and type(player[0]) is int
                            and state.get('frontier') == '00000000' and state.get('phase') == 0
                            and all(type(hp) is int for hp in current.values())):
                        last_complete_r102 = dict(tick=tick, epoch=epoch, player_hp=player[0],
                            enemies=[dict(handle=h, stamp=s, hp=hp) for (h, s), hp in sorted(current.items())],
                            area15_inside=row.get('area15_inside') if row.get('area15_known') is True else None,
                            **{k: row[k] for k in ('defeats', 'dead2', 'dead16', 'door_bit29')})
                prior = last_roster.get(key)
                if prior and prior[0] + 1 == tick:
                    for identity in sorted(current.keys() - prior[1].keys()):
                        emit('appearance_observed', handle=identity[0], stamp=identity[1], hp=current[identity])
                    for identity in sorted(prior[1].keys() - current.keys()):
                        emit('absence_observed', handle=identity[0], stamp=identity[1], last_hp=prior[1][identity])
                last_roster[key] = (tick, current)
            else:
                invalid_rosters += 1
                last_roster.pop(key, None)
        for observation in rooms:
            fields = {name: observation.get(name) for name in ('defeats', 'dead2', 'dead16', 'door_bit29', 'completed', 'area15_inside')}
            if previous_room.get(key) != fields:
                emit('room_fields', **fields)
                previous_room[key] = fields
        for state in states:
            terminal = state
            player = state.get('player')
            if isinstance(player, list) and player:
                hp = player[0]
                if key not in previous_player or previous_player[key] != hp:
                    emit('player_hp', hp=hp, previous_hp=previous_player.get(key))
                previous_player[key] = hp
    comparison_fact, comparison = frontier.document(case / 'comparison.json')
    verification_fact, verification = frontier.document(case / 'verification.json')
    verification = verification or {}
    checks = {'trace_sha256_matches': verification.get('trace_sha256') == scan['sha256'] if verification.get('trace_sha256') else None,
              'comparison_sha256_matches': verification.get('comparison_sha256') == comparison_fact.get('sha256') if verification.get('comparison_sha256') and comparison_fact.get('sha256') else None,
              'terminal_matches': verification.get('terminal') == terminal if verification.get('terminal') is not None else None,
              'comparison_matched_status': comparison.get('status') == 'matched' if comparison and comparison.get('status') else None,
              'verified_prefix_status': verification.get('status') == 'verified-prefix' if verification.get('status') else None}
    integrity = ('failed' if False in checks.values() or scan['malformed_records'] or scan['out_of_order_records']
                 else 'verified' if all(v is True for v in checks.values()) else 'unverified')
    if integrity != 'verified':
        last_complete_r102 = None
        samples.clear()
        for group in epochs.values():
            group['events'] = [e for e in group['events'] if e['observation'] not in ('appearance_observed', 'absence_observed')]
    argv = (launch or {}).get('argv', [])
    cap = int(argv[4]) if len(argv) > 4 and str(argv[4]).isdigit() else None
    terminal = terminal or {}
    value = terminal.get('frontier')
    try:
        frontier_hit = bool(int(value, 16)) if isinstance(value, str) else bool(value) if type(value) is int else None
    except ValueError:
        frontier_hit = None
    extra = {}
    if requested:
        extra['positions'] = [samples[t] for t in sorted(samples)]
        extra['missing_ticks'] = sorted(requested - samples.keys())
    return {'schema_version': 2, 'case': str(case), 'stderr_sha256': scan['sha256'], **extra,
            'last_complete_r102': last_complete_r102,
            'integrity': dict(status=integrity, **checks), 'scan': scan, 'invalid_roster_ticks': invalid_rosters,
            'malformed_records': scan['malformed_records'], 'comparison': {'file': comparison_fact, 'value': comparison},
            'verification': {'file': verification_fact, 'status': (verification or {}).get('status')},
            'launch': launch_fact, 'terminal': {k: terminal.get(k) for k in ('tick', 'room', 'phase', 'state', 'scene', 'frontier')},
            'requested_cap': cap, 'cap_reached': terminal.get('tick') >= cap if cap is not None and terminal.get('tick') is not None else None,
            'frontier_observed_at_terminal': frontier_hit, 'room_epochs': list(epochs.values()),
            'scope': 'Recorded observations only; verified means recorded proof hashes/status/terminal agree, not independent gameplay acceptance. Null epoch is unassigned; no epoch carried across missing observations. Outside R102 the room post has no R102 owner epoch; positions use only the same-tick roster epoch and do not establish a room entry or R102 outcome. Appearance/absence requires verified trace and consecutive complete unique consistent rosters; neither implies birth/death. HP deltas can span observation gaps. Cap attainment does not establish process completion.'}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('case', type=Path)
    parser.add_argument('--output', type=Path, required=True, help='Fresh JSON path')
    parser.add_argument('--at-tick', type=int, action='append', default=[],
                        help='Include verified same-tick positions and heading. Repeat to trace movement.')
    parser.add_argument('--nearest', type=int, default=3,
                        help='Actors per sample, ordered by planar distance, including zero-HP actors.')
    args = parser.parse_args()
    if args.nearest < 1 or any(t < 1 for t in args.at_tick):
        parser.error('tick and nearest count must be positive')
    result = summarize(args.case, args.at_tick, args.nearest)
    with args.output.open('x', encoding='utf-8') as stream:
        json.dump(result, stream, indent=2, allow_nan=False)
        stream.write('\n')
    brief = {'terminal': result['terminal'], 'cap_reached': result['cap_reached'],
             'epochs': len(result['room_epochs']), 'events': sum(len(g['events']) for g in result['room_epochs'])}
    if result['last_complete_r102']:
        snapshot = result['last_complete_r102']
        brief['last_complete_r102'] = dict(snapshot, enemies=[e for e in snapshot['enemies'] if e['stamp'] in (2, 16)])
    if args.at_tick:
        brief['positions'] = result['positions']
        brief['missing_ticks'] = result['missing_ticks']
    print(json.dumps(brief))


if __name__ == '__main__':
    main()
