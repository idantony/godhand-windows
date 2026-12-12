"""Prove the observed R102 gate event in an authenticated completed stock CPU case.

Read-only, streaming trace scan. Gate frame_clock is never treated as a tick:
events are bound to the raw-input/native-state interval containing each record.
"""
import argparse
import hashlib
import json
import math
from pathlib import Path
import struct

OM094_SCROLL_KEY = 59602089632097


def require(value, message):
    if not value:
        raise ValueError(message)


def integer(value, minimum=0):
    return type(value) is int and value >= minimum


def decode(raw):
    def unique(pairs):
        result = {}
        for key, value in pairs:
            require(key not in result, 'duplicate JSON field')
            result[key] = value
        return result
    def constant(value):
        raise ValueError('nonfinite JSON constant: ' + value)
    return json.loads(raw, object_pairs_hook=unique, parse_constant=constant)


def scalar(bits):
    require(integer(bits) and bits < 2**32, 'invalid binary32 bits')
    value, = struct.unpack('<f', struct.pack('<I', bits))
    require(math.isfinite(value), 'nonfinite binary32')
    return value


def f32(value):
    return struct.unpack('<f', struct.pack('<f', value))[0]


def bits(value):
    return struct.unpack('<I', struct.pack('<f', value))[0]


def verify(case, check_crossing=False):
    case = Path(case)
    verification = decode((case / 'verification.json').read_bytes())
    comparison_bytes = (case / 'comparison.json').read_bytes()
    comparison = decode(comparison_bytes)
    require(type(verification) is dict and type(comparison) is dict, 'invalid verification documents')
    require(verification.get('status') == 'verified-prefix' and comparison.get('status') == 'matched',
            'missing successful verification/comparison')
    require(verification.get('comparison_sha256') == hashlib.sha256(comparison_bytes).hexdigest(),
            'comparison hash mismatch')
    first, last = comparison.get('from_tick'), comparison.get('through_tick')
    require(integer(first, 1) and integer(last, first), 'invalid verified window')
    count = last - first + 1
    require(comparison.get('matched') == {'raw': count, 'state': count} and
            verification.get('compared') == comparison['matched'] and
            verification.get('through_tick') == last and
            comparison.get('explicitly_ignored_fields') == [] and
            comparison.get('selected_fields') == 'all JSON fields', 'incomplete or selective comparison')
    digest = hashlib.sha256()
    pending_raw = None
    pending_events, pending_rooms = [], []
    events, transitions = [], []
    previous_state = previous_room = terminal = None
    raw_count = state_count = 0
    epoch = None
    gate_active = False
    main = split = 0
    stamps = [25, 26, 10, 19, 63]
    panel_step = 0
    last_panel_tick = None
    initial_right = left = right = None
    last_clock = None
    collision_tick = None
    crossing_count, crossing_pairs, first_crossing = 0, 0, None
    cleanup = False
    with (case / 'stderr.log').open('rb') as stream:
        for raw in stream:
            digest.update(raw)
            tag, _, payload = raw.partition(b' ')
            if raw.rstrip() == b'CPU replay host cleanup complete':
                cleanup = True
            if tag == b'QA_R100_PAD_STATE':
                raise ValueError('mixed or unsupported raw-input lane')
            if tag == b'QA_R200_APPLIED':
                require(raw.endswith(b'\n') and pending_raw is None and not cleanup, 'duplicate/partial/late raw input')
                values = payload.split()
                require(len(values) == 9, 'invalid raw input width')
                values = [int(value) for value in values]
                require(values[0] == raw_count, 'missing or unordered raw input')
                require(0 <= values[1] < 2**32 and all(-32768 <= value <= 32767 for value in values[2:6]) and
                        all(0 <= value <= 255 for value in values[6:8]) and values[8] in (0, 1),
                        'invalid raw physical controls')
                pending_raw = values[0] + 1
                raw_count += 1
            elif tag in (b'QA_R102_GATE_TRACE', b'QA_R102_ROOM_POST'):
                require(raw.endswith(b'\n') and pending_raw is not None and not cleanup,
                        'unbound/partial/late gate or room record')
                row = decode(payload)
                require(type(row) is dict, 'invalid gate/room record')
                (pending_events if tag == b'QA_R102_GATE_TRACE' else pending_rooms).append(row)
                require(len(pending_events) <= 256 and len(pending_rooms) <= 1, 'duplicate or excessive observations')
            elif tag == b'QA_NATIVE_STATE':
                require(raw.endswith(b'\n') and not cleanup, 'partial/late native state')
                state = decode(payload)
                require(type(state) is dict, 'invalid native state')
                tick = state.get('tick')
                require(integer(tick, 1) and tick == state_count + 1 == pending_raw,
                        'missing/duplicate/unordered raw-state update')
                require(state.get('phase') == 0 and type(state.get('phase')) is int and
                        state.get('frontier') == '00000000', 'partial or failed native update')
                state_count += 1
                terminal = state
                room = pending_rooms[0] if pending_rooms else None
                if room:
                    require(room.get('tick') == tick and room.get('room') == state.get('room') == 0x102 and
                            room.get('completed') is True and room.get('room_known') is True and
                            integer(room.get('epoch'), 1) and integer(room.get('defeats')) and
                            all(type(room.get(key)) is bool for key in ('door_bit29', 'dead2', 'dead16', 'area15_known')) and
                            (not room['area15_known'] or type(room.get('area15_inside')) is bool),
                            'invalid room observation')
                for event in pending_events:
                    require(first <= tick <= last, 'gate event outside verified window')
                    require(integer(event.get('room_epoch'), 1) and room and
                            event['room_epoch'] == room['epoch'], 'gate epoch/room mismatch')
                    require(integer(event.get('frame_clock')) and event['frame_clock'] < 2**32 and
                            (last_clock is None or event['frame_clock'] >= last_clock), 'invalid gate frame clock')
                    last_clock = event['frame_clock']
                    require(type(event.get('pc')) is int and event['pc'] == 0 and
                            type(event.get('result')) is int and event['result'] == 0, 'failed gate call')
                    name = event.get('event')
                    if name == 'trigger':
                        require(not gate_active and main == split == 0 and tick > first and previous_room and
                                previous_room['tick'] == tick - 1 and previous_room['epoch'] == room['epoch'] and
                                previous_room['door_bit29'] is False and room['door_bit29'] is True,
                                'missing same-epoch bit29 transition')
                        require(integer(event.get('defeated'), 6) and event['defeated'] <= 0x7fffffff and
                                type(event.get('dead2')) is int and event['dead2'] in (0, 1) and
                                type(event.get('dead16')) is int and event['dead16'] in (0, 1) and
                                (event['dead2'] or event['dead16']) and event.get('area_id') == 15 and
                                integer(event.get('player_state')) and integer(event.get('player15f4')) and
                                (event['player15f4'] & 0x400 or
                                 (event['player_state'] & 0xff == 0 and (event['player_state'] >> 8) & 0xff < 4)) and
                                room.get('defeats') == event['defeated'] and
                                room.get('dead2') is bool(event['dead2']) and room.get('dead16') is bool(event['dead16']) and
                                room.get('area15_known') is True and room.get('area15_inside') is True,
                                'unproven gate trigger conditions')
                        epoch, gate_active, main = event['room_epoch'], True, 1
                        transitions.append(dict(before_tick=tick - 1, tick=tick, before=False, after=True))
                    else:
                        require(gate_active and event['room_epoch'] == epoch, 'unbound or mixed gate epoch')
                        if name == 'split_task_started':
                            require(main == 1 and split == 0, 'out-of-order split task'); main = 2
                        elif name == 'stamp_set':
                            require(2 <= main < 7 and split == 0 and event.get('stamp') == stamps[main - 2] and
                                    type(event.get('actor_present')) is int and event['actor_present'] == 1,
                                    'missing/duplicate/failed stamp set'); main += 1
                        elif name == 'gate_end':
                            require(main == 7, 'duplicate or premature gate end'); main = 8
                        elif name == 'split_begin':
                            require(main >= 7 and split == 0, 'out-of-order split begin'); split = 1
                        elif name == 'collision_disabled':
                            require(split == 1 and type(event.get('key')) is int and event['key'] == OM094_SCROLL_KEY and
                                    integer(event.get('changed_triangles'), 1), 'unproven collision change')
                            split, collision_tick = 2, tick
                        elif name == 'panels_begin':
                            require(split == 2, 'out-of-order panels begin')
                            left, right = scalar(event.get('left_x_bits')), scalar(event.get('right_x_bits'))
                            initial_right, split = right, 3
                        elif name == 'panels_move':
                            require(split == 3 and panel_step < 128 and event.get('step') == panel_step + 1 and
                                    type(event.get('step')) is int and f32(right - initial_right) <= 5,
                                    'invalid panel step or movement after completion')
                            require(last_panel_tick is None or tick > last_panel_tick, 'panel sleep interval missing')
                            left, right = f32(left - f32(.1)), f32(right + f32(.1))
                            scalar(event.get('left_x_bits')); scalar(event.get('right_x_bits'))
                            require(event.get('left_x_bits') == bits(left) and event.get('right_x_bits') == bits(right),
                                    'panel binary32 movement mismatch')
                            panel_step += 1
                            last_panel_tick = tick
                        elif name == 'panels_end':
                            scalar(event.get('left_x_bits')); scalar(event.get('right_x_bits'))
                            require(split == 3 and panel_step > 0 and tick > last_panel_tick and event.get('step') == panel_step and
                                    event.get('left_x_bits') == bits(left) and event.get('right_x_bits') == bits(right) and
                                    f32(right - initial_right) > 5, 'premature or inconsistent panels end'); split = 4
                        elif name == 'retire_mark':
                            require(split == 4, 'missing or duplicate retirement'); split = 5
                        elif name == 'split_end':
                            require(split == 5, 'premature or duplicate split end'); split = 6
                        else:
                            raise ValueError('unknown or failed gate event: ' + str(name))
                    events.append(dict(tick=tick, previous_state_tick=tick - 1, **event))
                    require(len(events) <= 256, 'excessive gate events')
                if gate_active and (main != 8 or split != 6 or pending_events):
                    require(room and room['epoch'] == epoch and room['door_bit29'] is True,
                            'gap or epoch/bit change during gate event')
                if (check_crossing and collision_tick is not None and first <= tick <= last and previous_state and
                        previous_room and room and previous_room['epoch'] == room['epoch'] == epoch and
                        previous_room['door_bit29'] is room['door_bit29'] is True):
                    crossing_pairs += 1
                    a, b = previous_state.get('xyz'), state.get('xyz')
                    require(type(a) is list and type(b) is list and len(a) == len(b) == 3, 'missing crossing coordinates')
                    a, b = [scalar(value) for value in a], [scalar(value) for value in b]
                    plane = -35.987667
                    if (a[2] > plane >= b[2]) or (a[2] < plane <= b[2]):
                        t = (plane - a[2]) / (b[2] - a[2])
                        x = a[0] + t * (b[0] - a[0])
                        if -3.487934 <= x <= 6.882727:
                            crossing_count += 1
                            first_crossing = first_crossing or dict(from_tick=tick - 1, tick=tick, from_xyz=a,
                                to_xyz=b, plane_x=x, direction='south' if b[2] < a[2] else 'north')
                previous_state, previous_room = state, room
                pending_raw, pending_events, pending_rooms = None, [], []
    require(digest.hexdigest() == verification.get('trace_sha256'), 'trace hash mismatch')
    require(cleanup and pending_raw is None and not pending_events and not pending_rooms and
            raw_count == state_count >= last and terminal == verification.get('terminal'),
            'unfinished or unbound trace/terminal')
    require(gate_active and main == 8 and split == 6, 'incomplete gate event')
    return dict(status='proved', trace_sha256=digest.hexdigest(), verified_window=[first, last],
                compared=dict(raw=count, state=count), lane='QA_R200_APPLIED', room=0x102, room_epoch=epoch,
                bit29_transitions=transitions, panel_steps=panel_step, events=events,
                crossing=dict(status='observed' if crossing_count else 'not_observed_in_verified_window',
                              eligible_consecutive_pairs=crossing_pairs, count=crossing_count,
                              first=first_crossing) if check_crossing else dict(status='not_requested'),
                terminal=terminal)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('case', type=Path)
    parser.add_argument('--check-crossing', action='store_true')
    parser.add_argument('--output', type=Path, help='fresh private summary JSON; never overwrite')
    args = parser.parse_args()
    try:
        result = verify(args.case, args.check_crossing)
        output = json.dumps(result, indent=2) + '\n'
        if args.output:
            args.output.parent.mkdir(parents=True, exist_ok=True)
            with args.output.open('x', encoding='utf-8') as stream:
                stream.write(output)
        else:
            print(output, end='')
    except (OSError, KeyError, TypeError, ValueError, OverflowError) as error:
        parser.exit(1, 'R102 gate proof refused: ' + str(error) + '\n')
