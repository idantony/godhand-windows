"""Locate terminal RNG snapshots in the original frame-seeded MT19937 stream.

Block 0 is the first twisted block. A single first word identifies a
candidate only within the searched range. Read verification.json and, when
the terminal omits RNG, its hash-bound scheduler trace. No game launch.
"""
import argparse
import hashlib
import json
from pathlib import Path
import random


SEED = 0xD8A9523D  # gh_frame_seed_0031ceb8
SIZE = 624
MAX_BLOCKS = 65536


def mt_blocks(count):
    # gh_game_mt_seed_0030f2b0 uses init_genrand, unlike Random.seed.
    # Use Python's MT19937 for the twist and tempering with this exact state.
    state = [SEED]
    for i in range(1, SIZE):
        prev = state[-1]
        state.append((0x6C078965 * (prev ^ (prev >> 30)) + i) & 0xFFFFFFFF)
    mt = random.Random(0)
    mt.setstate((3, (*state, SIZE), None))
    for _ in range(count):
        mt.getrandbits(32 * SIZE)
        yield mt.getstate()[1][:-1]


def trace_snapshot(directory, data):
    """Match the final scheduler observation, including an unfinished tick."""
    terminal = data['terminal']
    tick = terminal.get('ticks')
    if (data.get('status') != 'observed' or data.get('timed_out') is not False or
            data.get('cleanup_complete') is not True or
            data.get('input_identity_unchanged') is not True or
            type(tick) is not int or tick < 1 or type(terminal.get('phase')) is not int or
            not isinstance(terminal.get('room'), str) or not isinstance(terminal.get('frontier'), str)):
        raise ValueError('incomplete scheduler receipt')
    digest = hashlib.sha256()
    previous = 0
    last = None
    with (directory / 'stderr.log').open('rb') as stream:
        for line in stream:
            digest.update(line)
            if not line.startswith(b'QA_NATIVE_STATE '):
                continue
            last = json.loads(line.partition(b' ')[2])
            if (not isinstance(last, dict) or type(last.get('tick')) is not int or
                    not previous < last['tick'] <= tick):
                raise ValueError('out-of-order scheduler sample')
            previous = last['tick']
    if digest.hexdigest() != data.get('stderr_sha256'):
        raise ValueError('scheduler trace hash mismatch')
    if (previous != tick or type(last.get('phase')) is not int or
            last['phase'] != terminal['phase'] or type(last.get('room')) is not int or
            last['room'] != int(terminal['room'], 16) or last.get('frontier') != terminal['frontier']):
        raise ValueError('scheduler sample does not match terminal')
    return last.get('rng')


def snapshot(directory):
    data = json.loads((directory / 'verification.json').read_text(encoding='utf-8-sig'))
    terminal = data.get('terminal') if isinstance(data, dict) else None
    if not isinstance(terminal, dict):
        raise ValueError('missing terminal')
    rng = terminal['rng'] if 'rng' in terminal else trace_snapshot(directory, data)
    # 30F348 returns after incrementing the cursor. Index 624 triggers
    # another twist on the next call. 625 is the unseeded sentinel.
    if not (isinstance(rng, list) and len(rng) == 2 and
            type(rng[0]) is int and 1 <= rng[0] <= SIZE and
            type(rng[1]) is int and 0 <= rng[1] <= 0xFFFFFFFF):
        raise ValueError('expected terminal.rng = [index 1..624, uint32 first word]')
    return rng


def inspect(directories, count):
    if not 1 <= count <= MAX_BLOCKS:
        raise ValueError(f'block count must be in 1..{MAX_BLOCKS}')
    rows = []
    matches = {}
    for directory in directories:
        row = {'directory': str(directory)}
        rows.append(row)
        try:
            index, first = snapshot(directory)
        except (OSError, ValueError) as exc:
            row['error'] = str(exc)
            continue
        row.update(index=index, first_word=first)
        matches[first] = []

    # Always exhaust the bound to rule out repeated first words.
    if matches:
        for block, words in enumerate(mt_blocks(count)):
            if words[0] in matches:
                matches[words[0]].append((block, words))

    probe = random.Random(0)
    for row in rows:
        if 'error' in row:
            continue
        candidates = matches[row['first_word']]
        if len(candidates) != 1:
            row['error'] = 'ambiguous first word' if candidates else 'first word not found'
            continue
        block, words = candidates[0]
        probe.setstate((3, (*words, row['index']), None))
        draw = probe.getrandbits(32)
        row.update(block=block, consumed=block * SIZE + row['index'], next_draw=draw,
                   mod6=draw % 6, mod8=draw % 8)
    return rows


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directories', type=Path, nargs='+', help='CPU replay directories')
    parser.add_argument('--blocks', type=int, default=1024,
                        help=f'number of blocks to search from zero (default 1024, max {MAX_BLOCKS})')
    args = parser.parse_args(argv)
    try:
        rows = inspect(args.directories, args.blocks)
    except ValueError as exc:
        parser.error(str(exc))
    print(json.dumps({'seed': hex(SEED), 'search_blocks': args.blocks, 'results': rows}, indent=2))
    return int(any('error' in row for row in rows))


if __name__ == '__main__':
    raise SystemExit(main())
