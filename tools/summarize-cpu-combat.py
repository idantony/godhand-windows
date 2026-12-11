"""Compact observed combat changes in an existing CPU case (never runs the game)."""
import argparse
import importlib.util
import json
from pathlib import Path

spec = importlib.util.spec_from_file_location('frontier', Path(__file__).with_name('summarize-cpu-frontier.py'))
frontier = importlib.util.module_from_spec(spec)
spec.loader.exec_module(frontier)


def summarize(case):
    case = Path(case).resolve()
    path = case / 'stderr.log'
    rows, malformed = {}, 0
    tags = {'NATIVE_ENEMY_STATE', 'NATIVE_ENEMY_ROSTER', 'QA_R102_ROOM_POST', 'QA_NATIVE_STATE'}
    for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
        tag, _, payload = line.partition(' ')
        if tag not in tags:
            continue
        try:
            value = json.loads(payload, parse_constant=frontier.reject_constant)
            tick = value['tick']
            if type(tick) is not int:
                raise ValueError('tick')
            rows.setdefault(tick, {}).setdefault(tag, []).append(value)
        except (ValueError, KeyError, TypeError):
            malformed += 1
    epochs = {}
    previous_hp = {}
    last_roster = {}
    previous_room = {}
    previous_player = {}
    previous_counts = {}
    terminal = None
    for tick, records in sorted(rows.items()):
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
            complete = roster.get('status') == 0 and roster.get('count') == len(enemies) == len(current)
            if complete:
                prior = last_roster.get(key)
                if prior and prior[0] + 1 == tick:
                    for identity in sorted(current.keys() - prior[1].keys()):
                        emit('appearance_observed', handle=identity[0], stamp=identity[1], hp=current[identity])
                    for identity in sorted(prior[1].keys() - current.keys()):
                        emit('absence_observed', handle=identity[0], stamp=identity[1], last_hp=prior[1][identity])
                last_roster[key] = (tick, current)
        for observation in rooms:
            fields = {name: observation.get(name) for name in ('defeats', 'dead2', 'dead16', 'door_bit29', 'completed')}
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
    launch_fact, launch = frontier.document(case / 'launch.json')
    comparison_fact, comparison = frontier.document(case / 'comparison.json')
    verification_fact, verification = frontier.document(case / 'verification.json')
    argv = (launch or {}).get('argv', [])
    cap = int(argv[4]) if len(argv) > 4 and str(argv[4]).isdigit() else None
    terminal = terminal or {}
    value = terminal.get('frontier')
    try:
        frontier_hit = bool(int(value, 16)) if isinstance(value, str) else bool(value) if type(value) is int else None
    except ValueError:
        frontier_hit = None
    return {'schema_version': 1, 'case': str(case), 'stderr_sha256': frontier.digest(path),
            'malformed_records': malformed, 'comparison': {'file': comparison_fact, 'value': comparison},
            'verification': {'file': verification_fact, 'status': (verification or {}).get('status')},
            'launch': launch_fact, 'terminal': {k: terminal.get(k) for k in ('tick', 'room', 'phase', 'state', 'scene', 'frontier')},
            'requested_cap': cap, 'cap_reached': terminal.get('tick') >= cap if cap is not None and terminal.get('tick') is not None else None,
            'frontier_observed_at_terminal': frontier_hit, 'room_epochs': list(epochs.values()),
            'scope': 'Recorded observations only. Null epoch is unassigned; no epoch carried across missing observations. Appearance/absence requires consecutive complete rosters; neither implies birth/death. HP deltas can span observation gaps. Cap attainment does not establish process completion.'}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('case', type=Path)
    parser.add_argument('--output', type=Path, required=True, help='Fresh JSON path')
    args = parser.parse_args()
    result = summarize(args.case)
    with args.output.open('x', encoding='utf-8') as stream:
        json.dump(result, stream, indent=2, allow_nan=False)
        stream.write('\n')
    print(json.dumps({'terminal': result['terminal'], 'cap_reached': result['cap_reached'],
                      'epochs': len(result['room_epochs']), 'events': sum(len(g['events']) for g in result['room_epochs'])}))


if __name__ == '__main__':
    main()
