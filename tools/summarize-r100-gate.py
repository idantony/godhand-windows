"""Summarize authenticated standard R100 replay counters; never attribute defeats."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys


def require(value, message):
    if not value: raise ValueError(message)


def pairs(items):
    result = {}
    for key, value in items:
        require(key not in result, 'duplicate JSON key: ' + key)
        result[key] = value
    return result


def decode(raw):
    def invalid(value): raise ValueError('nonfinite JSON: ' + value)
    return json.loads(raw, object_pairs_hook=pairs, parse_constant=invalid)


def uint(value, field, maximum=2**32-1):
    require(type(value) is int and 0 <= value <= maximum, 'invalid integer ' + field)
    return value


def gate(row):
    require(isinstance(row, dict) and row.get('sample_phase') == 'post_tick', 'gate requires complete post_tick sample')
    uint(row['tick'], 'gate.tick', 2**64-1)
    for key in ('defeated', 'scenario', 'battle_stage', 'spawn_index', 'tail_stage', 'frontier'):
        uint(row[key], 'gate.' + key)
    for key in ('counter', 'flagged', 'alive', 'at10_flags'):
        if row[key] is not None: uint(row[key], 'gate.' + key)
    collision = row['h03_collision']
    for key in ('known', 'triangle_count', 'disabled_count'):
        uint(collision[key], 'collision.' + key, 1 if key == 'known' else 2**32-1)
    require(isinstance(row['doors'], list), 'gate doors must be a list')
    names = set()
    for door in row['doors']:
        require(door['name'] in ('gate00', 'gate01') and door['name'] not in names, 'duplicate/unknown gate door')
        names.add(door['name'])
        for key in ('handle', 'state', 'flags5a0', 'flags5b8', 'flags620', 'yaw_bits',
                    'target_yaw_bits', 'geometry_known', 'geometry_complete', 'box_present'):
            uint(door[key], 'door.' + key, 1 if key in ('geometry_known', 'geometry_complete', 'box_present') else 2**32-1)
    return row


def scan(path):
    """Hash and extract from the same single forward pass over stderr bytes."""
    digest = hashlib.sha256(); rows = []; hp = {}; pad_moves = set()
    previous_gate = previous_tick = previous_move = -1
    with path.open('rb') as stream:
        for number, raw in enumerate(stream, 1):
            digest.update(raw)
            require(raw.endswith(b'\n'), f'partial stderr line {number}')
            tag, _, payload = raw.partition(b' ')
            if tag == b'QA_R100_GATE':
                row = gate(decode(payload)); tick = row['tick']
                require(tick > previous_gate, 'duplicate/reversed gate tick')
                previous_gate = tick
                rows.append(row)
            elif tag == b'QA_R100_PAD_STATE':
                row = decode(payload)
                tick, move = uint(row['tick'], 'pad.tick', 2**64-1), uint(row['move'], 'pad.move', 2**64-1)
                require(tick > previous_tick and move > previous_move, 'duplicate/reversed pad tick or move')
                require(isinstance(row['hp'], list) and len(row['hp']) == 3, 'invalid pad HP')
                hp[tick] = uint(row['hp'][0], 'player.hp')
                previous_tick, previous_move = tick, move; pad_moves.add(move)
    return digest.hexdigest(), rows, hp, pad_moves, max(previous_gate, previous_tick)


def summarize(case):
    case = Path(case)
    proof = decode((case / 'verification.json').read_bytes())
    require(isinstance(proof, dict), 'invalid verification document')
    require(proof.get('status') == 'replayed-evidence-only' and proof.get('timed_out') is False and
            proof.get('input_identity_unchanged') is True and proof.get('absent_card_remained_absent') is True and
            type(proof.get('child_exit')) is int and proof['child_exit'] in (0, 3, 4), 'not intact standard R100 replay evidence')
    documents = {}
    for name, key in [('launch.json', 'launch_sha256'), ('stdout.log', 'stdout_sha256'),
                      ('comparison.json', 'comparison_sha256')]:
        raw = (case / name).read_bytes()
        require(hashlib.sha256(raw).hexdigest() == proof.get(key), name + ' receipt hash differs')
        documents[name] = decode(raw)
        require(isinstance(documents[name], dict), "invalid document " + name)
    launch, terminal, comparison = [documents[name] for name in ('launch.json', 'stdout.log', 'comparison.json')]
    command = launch.get('command')
    require(isinstance(command, list) and len(command) == 9 and all(isinstance(v, str) for v in command) and
            command[5] == '--pad-tape' and command[7] == '--after-victory-frames' and
            re.fullmatch(r'[0-9]+', command[4]) and re.fullmatch(r'[0-9]+', command[8]) and
            int(command[8]) == int(command[4])-1 and isinstance(launch.get('reference'), str),
            'not standard replay-r100-newgame-cpu-case launch')
    for key in ('receipt_sha256', 'report_sha256', 'tape_sha256'):
        require(isinstance(launch.get(key), str) and re.fullmatch('[0-9a-f]{64}', launch[key]), 'missing standard launch ' + key)
    require(terminal == proof.get('terminal'), 'stdout/verification terminal differs')
    ticks = uint(terminal['ticks'], 'terminal.ticks', 2**64-1)
    require(0 < ticks <= int(command[4]) and (proof['child_exit'] != 3 or ticks == int(command[4])) and
            terminal.get('scope') == 'native scheduler and packets, no graphics presentation' and
            re.fullmatch('[0-9A-F]{8}', terminal['frontier']) and
            re.fullmatch('[0-9A-Fa-f]{4}', terminal['room']),
            'invalid terminal boundary')
    uint(terminal['phase'], 'terminal.phase', 255)
    uint(terminal['game_state'], 'terminal.game_state')
    if 'requested_tick_cap' in launch:
        require(uint(launch['requested_tick_cap'], 'requested_tick_cap') == int(command[4]), 'launch tick cap differs')
    for label, expected in [('replay_terminal', terminal), ('reference_terminal', proof['baseline_terminal'])]:
        uint(expected['ticks'], label + '.ticks', 2**64-1)
        for key in ('actor_stamp', 'actor_dependency'): uint(expected[key], label + '.' + key)
        require(re.fullmatch('[0-9A-F]{8}', expected['frontier']), 'invalid terminal frontier')
        require(comparison['replay_observation'][label] ==
                {key: expected.get(key) for key in ('ticks', 'frontier', 'actor_stamp', 'actor_dependency')},
                'comparison/' + label + ' differs')
    require(type(comparison['right_covers_left_prefix']) is bool and
            isinstance(comparison['first_difference_by_field'], dict) and
            comparison['replay_observation']['reference_sample_prefix_reproduced'] is
            (comparison['right_covers_left_prefix'] and not comparison['first_difference_by_field']) and
            comparison['replay_observation']['scene_offset'] == comparison['timeline_offsets']['scene'],
            'comparison observation disagrees with comparison fields')
    sha, rows, hp, moves, last_tick = scan(case / 'stderr.log')
    require(sha == proof.get('stderr_sha256'), 'stderr.log receipt hash differs')
    require(last_tick <= ticks and moves and uint(comparison['right_samples'], 'comparison.right_samples') == len(moves),
            'comparison/trace sample count or terminal bound differs')
    shared = uint(comparison['shared_updates'], 'comparison.shared_updates')
    require(0 < shared <= min(len(moves), uint(comparison['left_samples'], 'comparison.left_samples')) and
            comparison['first_shared_update'] in moves and comparison['last_shared_update'] in moves and
            type(comparison['first_shared_update']) is int and type(comparison['last_shared_update']) is int and
            comparison['first_shared_update'] <= comparison['last_shared_update'], 'invalid comparison shared range')
    if 'first_changed_move' in launch:
        require(comparison['variant_prefix']['first_changed_move'] == launch['first_changed_move'], 'comparison variant boundary differs')
    changes = []; previous = None; complete = []
    for row in rows:
        if row['frontier'] != 0:
            previous = None
            continue
        complete.append(row)
        phase = tuple(row[key] for key in ('scenario', 'battle_stage', 'spawn_index', 'tail_stage'))
        reason = ('initial' if previous is None else 'stage_change' if phase != previous[0] else
                  'counter_decrease' if row['defeated'] < previous[1] or
                  (row['counter'] is not None and previous[2] is not None and row['counter'] < previous[2]) else
                  'counter_increase' if row['defeated'] > previous[1] else 'population_change')
        if previous is None or phase != previous[0] or (row['defeated'], row['counter'], row['alive']) != previous[1:]:
            entry = {key: row[key] for key in ('tick', 'defeated', 'counter', 'scenario', 'battle_stage', 'spawn_index', 'tail_stage')}
            entry.update(remaining_alive=row['alive'], reason=reason,
                         observed_counter_increase=row['defeated']-previous[1] if reason == 'counter_increase' else None)
            if row['tick'] in hp: entry['player_hp'] = hp[row['tick']]
            changes.append(entry)
        previous = phase, row['defeated'], row['counter'], row['alive']
    latest = dict(complete[-1]) if complete else None
    if latest is not None and latest['tick'] in hp: latest['player_hp'] = hp[latest['tick']]
    return dict(schema=1, status='observed' if complete else 'no-gate-observations', case=str(case),
                stderr_sha256=sha, changes=changes, latest_gate=latest,
                scope='Recorded counter and door observations only; no defeat attribution or gate-open verdict.')


def main():
    parser = argparse.ArgumentParser(description=__doc__); parser.add_argument('case', type=Path)
    parser.add_argument('--output', type=Path, help='write a fresh JSON summary')
    args = parser.parse_args()
    try:
        result = summarize(args.case); text = json.dumps(result, indent=2, allow_nan=False)+'\n'
        if args.output:
            with args.output.open('x', encoding='utf-8') as stream: stream.write(text)
        else: print(text, end='')
        return 0
    except (OSError, ValueError, KeyError, TypeError) as error:
        print(str(error), file=sys.stderr); return 65


if __name__ == '__main__': raise SystemExit(main())
