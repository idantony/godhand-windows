"""Compare sparse post-tick R100 observations by tick and actor identity.

Exit 0: equal known samples; 1: invalid/legacy log; 2: absent, unknown or different.
No assumption is made that intermediate ticks were sampled.
"""
import argparse
import json
import math
from pathlib import Path

GATE = 'QA_R100_GATE'
ACTOR = 'QA_R100_WEST_AT2'


def unsigned(row, key, nullable=False, maximum=0xffffffff):
    value = row[key]
    if nullable and value is None:
        return
    if type(value) is not int or not 0 <= value <= maximum:
        raise ValueError(f'{key} must be an unsigned integer' + (' or null' if nullable else ''))


def validate(row, tag):
    unsigned(row, 'tick', maximum=0xffffffffffffffff)
    if tag == ACTOR:
        for key in ('slot', 'stamp', 'kind', 'hp', 'state', 'flag614'):
            unsigned(row, key)
        position = row['position']
        if not isinstance(position, list) or len(position) != 3:
            raise ValueError('position must contain three finite numbers')
        if any(type(v) not in (int, float) or not math.isfinite(v) for v in position):
            raise ValueError('position must contain three finite numbers')
        return
    for key in ('counter', 'flagged', 'alive', 'at10_flags'):
        unsigned(row, key, nullable=True)
    for key in ('defeated', 'scenario', 'battle_stage', 'spawn_index', 'tail_stage', 'frontier'):
        unsigned(row, key)
    h03 = row['h03_collision']
    if type(h03) is not dict:
        raise ValueError('h03_collision must be an object')
    unsigned(h03, 'known', maximum=1)
    for key in ('triangle_count', 'disabled_count'):
        unsigned(h03, key, nullable=True)
    if type(row['doors']) is not list:
        raise ValueError('doors must be a list')
    names = set()
    for door in row['doors']:
        if type(door) is not dict or type(door['name']) is not str or not door['name']:
            raise ValueError('door name must be a nonempty string')
        if door['name'] in names:
            raise ValueError('duplicate door name')
        names.add(door['name'])
        for key in ('handle', 'state', 'flags5a0', 'flags5b8', 'flags620', 'yaw_bits', 'target_yaw_bits'):
            unsigned(door, key)
        unsigned(door, 'geometry_known', maximum=1)
        for key in ('geometry_complete', 'box_present'):
            unsigned(door, key, nullable=True, maximum=1)


def read_samples(lines, path):
    samples = {}
    current = None
    last_tick = -1
    for number, line in enumerate(lines, 1):
        tag, _, body = line.partition(' ')
        if tag not in (GATE, ACTOR):
            current = None
            continue
        try:
            row = json.loads(body)
            if type(row) is not dict:
                raise ValueError('expected JSON object')
            if not line.endswith('\n') or row.get('sample_phase') != 'post_tick':
                raise ValueError('complete post_tick record required; legacy observations rejected')
            validate(row, tag)
            tick = row['tick']
            if tag == GATE:
                if tick <= last_tick:
                    raise ValueError('gate ticks must increase without duplicates')
                samples[tick] = {'gate': row, 'actors': {}}
                last_tick, current = tick, tick
            else:
                if current != tick:
                    raise ValueError('actor must be adjacent to its same-tick gate group')
                key = (row['slot'], row['stamp'])
                if key in samples[tick]['actors']:
                    raise ValueError('duplicate actor identity')
                samples[tick]['actors'][key] = row
        except (KeyError, TypeError, ValueError) as exc:
            raise ValueError(f'{path}:{number}: {exc}') from exc
    return samples


def load(path):
    with path.open(encoding='utf-8-sig') as stream:
        return read_samples(stream, path)


def observed_gate(row):
    # The native trace retains raw placeholders for older geometry consumers.
    collision = row['h03_collision'].copy()
    if not collision['known']:
        collision.update(triangle_count=None, disabled_count=None)
    doors = {}
    for door in row['doors']:
        observed = door.copy()
        if not observed['geometry_known']:
            observed.update(geometry_complete=None, box_present=None)
        doors[observed['name']] = observed
    return dict(row, doors=doors, h03_collision=collision)


def fields(a, b, path='$'):
    if a is None or b is None:
        return [dict(status='unknown', field=path, left=a, right=b)]
    if type(a) is not type(b):
        return [dict(status='different', field=path, left=a, right=b)]
    if isinstance(a, dict):
        result = []
        for key in sorted(a.keys() | b.keys()):
            sub = path + '.' + key
            if key not in a or key not in b:
                result.append(dict(status='absent', field=sub, left_present=key in a, right_present=key in b))
            else:
                result.extend(fields(a[key], b[key], sub))
        return result
    if isinstance(a, list):
        if len(a) != len(b):
            return [dict(status='different', field=path, left=a, right=b)]
        result = []
        for i, (x, y) in enumerate(zip(a, b)):
            result.extend(fields(x, y, f'{path}[{i}]'))
        return result
    return [] if a == b else [dict(status='different', field=path, left=a, right=b)]


def compare(left, right, tick=None):
    ticks = [tick] if tick is not None else sorted(left.keys() | right.keys())
    records = []
    for t in ticks:
        a, b = left.get(t), right.get(t)
        if a is None or b is None:
            records.append(dict(tick=t, status='absent', left_sampled=a is not None, right_sampled=b is not None))
            continue
        issues = fields(observed_gate(a['gate']), observed_gate(b['gate']), '$.gate')
        for key in sorted(a['actors'].keys() | b['actors'].keys()):
            x, y = a['actors'].get(key), b['actors'].get(key)
            actor = dict(slot=key[0], stamp=key[1])
            if x is None or y is None:
                issues.append(dict(status='absent', actor=actor, left_present=x is not None, right_present=y is not None))
            else:
                issues.extend(dict(actor=actor, **item) for item in fields(x,y,'$.actor'))
        statuses = sorted({item['status'] for item in issues})
        records.append(dict(tick=t, status='equal' if not issues else 'mismatch', statuses=statuses,
            left_actors=len(a['actors']), right_actors=len(b['actors']),
            door_coverage={'left': [d['name'] for d in a['gate']['doors']],
                           'right': [d['name'] for d in b['gate']['doors']]}, issues=issues))
    return dict(equal=bool(records) and all(r['status']=='equal' for r in records), requested_tick=tick,
        status='compared' if records else 'absent',
        coverage=dict(left_sampled_ticks=sorted(left),right_sampled_ticks=sorted(right),
            compared_ticks=ticks,rule='Exact sampled union or requested tick; gaps are permitted, no interpolation'),
        records=records)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('left', type=Path)
    parser.add_argument('right', type=Path)
    parser.add_argument('--tick', type=int)
    args = parser.parse_args()
    if args.tick is not None and args.tick < 0:
        parser.error('--tick must be nonnegative')
    try:
        result = compare(load(args.left), load(args.right), args.tick)
    except (OSError, ValueError) as exc:
        print(json.dumps(dict(status='invalid', error=str(exc)), indent=2))
        return 1
    print(json.dumps(result, indent=2))
    return 0 if result['equal'] else 2


if __name__ == '__main__':
    raise SystemExit(main())
