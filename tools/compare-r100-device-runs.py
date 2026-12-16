"""Compare two full, independently verified R100 New Game device replays."""
import argparse
from itertools import zip_longest
import json
from pathlib import Path
import runpy

here = Path(__file__).resolve().parent
device = runpy.run_path(str(here / 'verify-r100-device-case.py'))
timing = runpy.run_path(str(here / 'summarize-stage-timing.py'))
read = device['cpu'].read
audio = device['sound_exit']
require = device['require']


def inputs(path):
    with path.open('rb') as stream:
        for line in stream:
            if line.startswith(b'NATIVE_INPUT '):
                yield json.loads(line.split(b' ', 1)[1], object_pairs_hook=timing['unique'])


def match_inputs(left, right, count):
    seen = 0
    for seen, (a, b) in enumerate(zip_longest(left, right), 1):
        require(isinstance(a, dict) and isinstance(b, dict) and a.get('tick') == seen
                and a == b, f'different or missing NATIVE_INPUT at tick {seen}')
    require(seen == count > 0, 'incomplete device trace')


def checked(folder):
    launch = read(folder / 'launch.json')
    proof = device['verify'](Path(launch['cpu_case']), folder)
    require(json.loads(json.dumps(proof)) == read(folder / 'paired-replay.json'), 'device evidence or capture changed')
    require(proof['terminal']['frontier'] == '00000000', 'unfinished device replay')
    waits = audio.verify(folder, launch, complete=True)
    require(proof['sound_exit_waits']['status'] == 'matched' and
            waits.get('sound_exit_physical'), 'missing scheduled audio waits')
    stats = timing['summarize'](folder / 'stderr.log')
    require(len({g['pid'] for g in stats['groups']}) == 1 and
            stats['total_loops'] in (proof['terminal']['ticks'], proof['terminal']['ticks'] + 1) and
            min(g['first_tick'] for g in stats['groups']) == 0 and
            max(g['last_tick'] for g in stats['groups']) == proof['terminal']['ticks'],
            'missing or partial stage timing')
    return launch, proof, stats, waits['sound_exit_physical']['matched_prefix']['different_polls']


def comparable(a, b):
    for key in ('tape_sha256', 'movie_poll_schedule_sha256', 'static_sha256_from_authenticated_cpu',
                'test_volume_percent', 'sound_exit_extend'):
        require(a[0][key] == b[0][key], 'different input: ' + key)
    for key in ('adapter', 'route', 'terminal', 'captured_presentations', 'capture_files'):
        require(a[1][key] == b[1][key], 'different device evidence: ' + key)
    # A queue can drain faster without changing any game-visible return value.
    require(audio.visible(a[1]['sound_exit_waits']['device']) ==
            audio.visible(b[1]['sound_exit_waits']['device']), 'different audio waits')
    def ranges(run):
        return [(g['room'], g['state'], g['phase'], g['loops'], g['first_tick'], g['last_tick'],
                 g['first_scene'], g['last_scene']) for g in run[2]['groups']]
    require(ranges(a) == ranges(b), 'timed loop ranges differ')


def delta(before, after):
    return dict(before=before, after=after,
                reduction_percent=(100 * (before - after) / before if before else None))


def compare(before, after):
    require(before.resolve() != after.resolve(), 'choose two distinct device runs')
    a, b = checked(before), checked(after)
    comparable(a, b)
    ticks = a[1]['terminal']['ticks']
    match_inputs(inputs(before / 'stderr.log'), inputs(after / 'stderr.log'), ticks)
    groups = []
    for left, right in zip(a[2]['groups'], b[2]['groups']):
        stages = {}
        for key in ('world_submit', 'effect_readback', 'frame_wait', 'present'):
            x, y = left['stages'].get(key), right['stages'].get(key)
            if x and y and x['measured_loops'] == y['measured_loops'] == left['loops']:
                stages[key] = delta(x['wall_ms_per_loop'], y['wall_ms_per_loop'])
        groups.append(dict(room=f"{left['room']:04X}", state=left['state'], phase=left['phase'],
                           loops=left['loops'], stages_ms_per_loop=stages,
                           ms_per_loop=delta(left['loop_wall_ms_per_loop'], right['loop_wall_ms_per_loop'])))
    return dict(scope='Main-thread loop wall time for matched traces. Captured pixels only. No GPU timing.',
                builds=[r[1]['build'] for r in (a, b)], matching_ticks=ticks,
                captured_presentations=a[1]['captured_presentations'], matching_files=len(a[1]['capture_files']),
                physical_wait_differences_from_cpu=[a[3], b[3]], groups=groups,
                loop_ms=delta(a[2]['total_loop_wall_ms'], b[2]['total_loop_wall_ms']))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('before', type=Path)
    parser.add_argument('after', type=Path)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    try:
        result = json.dumps(compare(args.before, args.after), indent=2)
        if args.output:
            with args.output.open('x', encoding='utf-8') as stream:
                stream.write(result + '\n')
        else:
            print(result)
    except (KeyError, ValueError, OSError, TypeError) as exc:
        parser.exit(1, str(exc) + '\n')
