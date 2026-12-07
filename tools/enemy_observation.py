"""Bounded read-only native enemy observations; no game state inference."""
import json


def strip_argv(argv):
    result = []
    index = 0
    while index < len(argv):
        if argv[index] in ('--observe-enemies', '--observe-r102-room'):
            if index + 2 >= len(argv):
                raise ValueError('incomplete inherited CPU observation option')
            index += 3
        else:
            result.append(argv[index])
            index += 1
    return result


def prepare(request, limit, command):
    if request is None:
        return None
    if len(request) != 2 or any(type(value) is not int for value in request):
        raise ValueError('enemy observation needs two integer ticks')
    first, last = request
    if not 1 <= first <= last <= limit or last >= 2**64:
        raise ValueError('enemy observation outside replay tick limit')
    command.extend(['--observe-enemies', str(first), str(last)])
    return {'first_tick': first, 'last_tick': last,
            'sampling': 'post-tick read-only host roster'}


def _number(value, bits):
    if type(value) is not int or not 0 <= value < 2**bits:
        raise ValueError('invalid enemy observation integer')


def _resources(row):
    if type(row) is not dict or set(row) != {'known', 'heat', 'save', 'last_award_kind', 'player_known', 'player'}:
        raise ValueError('invalid resource observation shape')
    if type(row['known']) is not bool or type(row['player_known']) is not bool:
        raise ValueError('invalid resource observation known flag')
    if not row['known']:
        if any(row[name] is not None for name in ('heat', 'save', 'last_award_kind', 'player')) or row['player_known']:
            raise ValueError('unknown resource observation must be null')
        return False
    for name, fields in (('heat', {'max_bits', 'current_bits', 'peak_bits', 'mode', 'level'}),
                         ('save', {'money', 'ledger_count'})):
        values = row[name]
        if type(values) is not dict or set(values) != fields:
            raise ValueError('invalid resource observation fields')
        for key, value in values.items():
            _number(value, 8 if key == 'mode' else 32)
    _number(row['last_award_kind'], 32)
    if row['player_known']:
        if type(row['player']) is not dict or set(row['player']) != {'event4f0', 'flags15f4'}:
            raise ValueError('invalid resource player fields')
        for value in row['player'].values():
            _number(value, 32)
    elif row['player'] is not None:
        raise ValueError('unknown resource player must be null')
    return True


def verify(path, request, terminal_tick):
    if request is None:
        return {}
    first, last = request['first_tick'], request['last_tick']
    end = min(last, terminal_tick)
    observed = enemy_rows = pending_count = zero_epoch_count = 0
    first_zero_epoch = last_zero_epoch = None
    resource_rows = resource_known = 0
    pending_context = None
    pending_handles = set()
    # Only the current roster's identities are retained. Tick/window counters
    # do not grow with the length of the (usually much larger) replay log.
    with path.open(encoding='utf-8') as stream:
        for line in stream:
            if not line.endswith('\n'):
                raise ValueError('incomplete enemy observation log line')
            if line.startswith('NATIVE_ENEMY_STATE '):
                row = json.loads(line.split(' ', 1)[1])
                for name in ('tick', 'room_epoch'):
                    _number(row[name], 64)
                for name in ('room', 'handle', 'kind', 'dependency', 'stamp',
                             'hp', 'yaw_bits', 'actor_flags', 'cooldown_bits'):
                    _number(row[name], 32)
                for name in ('state', 'position_bits'):
                    if len(row[name]) != 3:
                        raise ValueError('invalid enemy observation vector')
                    for value in row[name]:
                        _number(value, 8 if name == 'state' else 32)
                context = (row['tick'], row['room'], row['room_epoch'])
                if pending_context is not None and context != pending_context:
                    raise ValueError('enemy roster identity context differs')
                if row['handle'] in pending_handles:
                    raise ValueError('duplicate enemy handle in roster')
                pending_context = context
                pending_handles.add(row['handle'])
                pending_count += 1
            elif line.startswith('NATIVE_ENEMY_ROSTER '):
                row = json.loads(line.split(' ', 1)[1])
                for name in ('tick', 'room_epoch', 'count'):
                    _number(row[name], 64)
                for name in ('room', 'status', 'player_yaw_bits'):
                    _number(row[name], 32)
                if 'resources' in row:
                    resource_rows += 1
                    resource_known += _resources(row['resources'])
                tick = row['tick']
                if tick != first + observed or tick > end or row['status'] != 0:
                    raise ValueError('enemy roster window/order/status differs')
                if pending_count != row['count']:
                    raise ValueError('enemy roster count differs')
                context = (tick, row['room'], row['room_epoch'])
                if pending_context is not None and pending_context != context:
                    raise ValueError('enemy roster identity context differs')
                observed += 1
                enemy_rows += pending_count
                pending_count = 0
                pending_context = None
                pending_handles.clear()
                if row['room_epoch'] == 0:
                    zero_epoch_count += 1
                    if first_zero_epoch is None:
                        first_zero_epoch = tick
                    last_zero_epoch = tick
    if pending_count or observed != max(0, end - first + 1):
        raise ValueError('missing enemy roster rows')
    if resource_rows and resource_rows != observed:
        raise ValueError('missing resource observation rows')
    result = {'enemy_observation': dict(
        request, status='verified', observed_ticks=observed,
        enemy_rows=enemy_rows, complete=terminal_tick >= last,
        first_observed=first if observed else None,
        last_observed=first + observed - 1 if observed else None,
        zero_room_epoch_rosters={
            'count': zero_epoch_count, 'first_tick': first_zero_epoch,
            'last_tick': last_zero_epoch,
            'meaning': 'unavailable or unproven room inventory; not proof of an empty world'},
        nonzero_room_epoch_ticks=observed - zero_epoch_count)}
    if resource_rows:
        result['enemy_observation']['resources'] = dict(
            rows=resource_rows, known=resource_known, unknown=resource_rows-resource_known,
            meaning='Raw scalar samples only; changes do not establish a pickup or its cause')
    return result
