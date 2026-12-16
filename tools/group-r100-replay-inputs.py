"""Group matching recorded R100 input prefixes for planning the next CPU experiment."""
import argparse
import csv
import hashlib
from itertools import zip_longest
import json
from pathlib import Path

FIELDS = 'tick move buttons left_x left_y right_x right_y connected left_trigger right_trigger'.split()


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def inputs(folder):
    launch = json.loads((folder / 'launch.json').read_bytes())
    result = json.loads((folder / 'verification.json').read_bytes())
    if (result['launch_sha256'] != digest(folder / 'launch.json') or result['timed_out']
            or not all(result[k] is True for k in ('cleanup_complete', 'input_identity_unchanged',
                       'absent_card_remained_absent', 'strict_prefix_matched', 'selected_prefix_matched'))):
        raise ValueError(f'unverified replay at {folder}')
    for name, key in [('pad-tape.csv', 'tape_sha256'), ('retry-pad.txt', 'retry_pad_sha256'),
                      ('sound-exit-waits.txt', 'sound_exit_schedule_sha256')]:
        if digest(folder / name) != launch[key]:
            raise ValueError(f'changed {name} at {folder}')
    # Keep the whole Retry and audio schedules in the key, even if neither
    # has been used when the first controller difference would occur.
    key = json.dumps({k: launch[k] for k in (
        'executable_sha256', 'driver_sha256', 'static_inputs', 'retry_pad_sha256',
        'game_over_retry', 'sound_exit_schedule_sha256', 'sound_exit_extend',
        'test_volume_percent')}, sort_keys=True)
    with (folder / 'pad-tape.csv').open(newline='', encoding='utf-8') as f:
        rows = csv.reader(f)
        if next(rows, None) != FIELDS:
            raise ValueError(f'unknown controller schema at {folder}')
        samples = [tuple(map(int, row)) for row in rows]
    if not samples or any(len(row) != len(FIELDS) for row in samples):
        raise ValueError(f'incomplete controller tape at {folder}')
    if samples[0][1] != 1 or any(b[0] <= a[0] or b[1] - a[1] not in (0, 1)
                                 for a, b in zip(samples, samples[1:])):
        raise ValueError(f'out-of-order controller tape at {folder}')
    return key, samples


def group(paths, through):
    if not paths or through < 1 or len(set(p.resolve() for p in paths)) != len(paths):
        raise ValueError('expected distinct cases and a positive Move limit')
    groups = {}
    for path in paths:
        key, rows = inputs(path)
        if rows[-1][1] < through:
            raise ValueError(f'tape ends before Move {through} at {path}')
        prefix = tuple(row for row in rows if row[1] <= through)
        groups.setdefault((key, prefix), []).append((path, rows))
    out = []
    for (_, prefix), members in groups.items():
        first = None
        if len(members) > 1:
            for column in zip_longest(*(rows[len(prefix):] for _, rows in members)):
                if len(set(column)) > 1:
                    first = min(row[1] for row in column if row is not None)
                    break
        out.append(dict(cases=[str(path) for path, _ in members],
                        samples=len(prefix), first_different_move=first))
    return dict(through_move=through, groups=out, cases=len(paths),
                scope='Recorded input planning only. Run all cases to certify gameplay or a new build.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--through-move', required=True, type=int)
    parser.add_argument('cases', nargs='+', type=Path)
    args = parser.parse_args()
    print(json.dumps(group(args.cases, args.through_move), indent=2))
