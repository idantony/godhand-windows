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


def verify(path, request, terminal_tick):
    if request is None:
        return {}
    first, last = request['first_tick'], request['last_tick']
    end = min(last, terminal_tick)
    observed = enemy_rows = pending_count = zero_epoch_count = 0
    first_zero_epoch = last_zero_epoch = None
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
    return {'enemy_observation': dict(
        request, status='verified', observed_ticks=observed,
        enemy_rows=enemy_rows, complete=terminal_tick >= last,
        first_observed=first if observed else None,
        last_observed=first + observed - 1 if observed else None,
        zero_room_epoch_rosters={
            'count': zero_epoch_count, 'first_tick': first_zero_epoch,
            'last_tick': last_zero_epoch,
            'meaning': 'unavailable or unproven room inventory; not proof of an empty world'},
        nonzero_room_epoch_ticks=observed - zero_epoch_count)}
