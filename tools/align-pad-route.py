"""Reuse physical inputs after a similar recorded approach. Produces a trial, never a state transfer."""
import argparse
import hashlib
import importlib.util
import json
import math
from pathlib import Path


def module(name):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(name + '.py'))
    result = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(result)
    return result


extractor = module('extract-pad-segments')
cpu = extractor.REPLAY
combat = module('summarize-cpu-combat')


def observe(path, first, last):
    """Check the complete recorded raw/state pairs, including any final rejected poll."""
    launch = cpu.recorded_launch(path)
    argv = launch.get('argv', launch.get('command'))
    if not isinstance(argv, list) or len(argv) < 7 or argv[5] != '--raw-r200-tape':
        raise ValueError('expected a physical input recording')
    tape = Path(argv[6])
    data = tape.read_bytes()
    if hashlib.sha256(data).hexdigest() != launch.get('tape_sha256'):
        raise ValueError('recorded tape changed')
    samples = cpu.parse_tape(data.decode('ascii'))
    points = {}

    def keep(state):
        tick = state['tick']
        if first <= tick <= last:
            player = state['player']
            if type(state['room']) is not int or not isinstance(player, list) or len(player) < 6:
                raise ValueError('missing room or player status')
            if player[0] > 0 and player[2] and player[5] == 1:
                points[tick] = (state['room'], player[2:5], combat._point(state['xyz']))

    bound, _ = cpu._complete_bound(path, require_cleanup=True, samples=samples, collect_state=keep)
    return points, bound, tape, launch['tape_sha256'], samples


def score(target, source, tick, candidate, history, tolerance):
    """Match the approach, not just a single crossing of the same point."""
    total = 0
    room = target[tick][0]
    for offset in range(history):
        a, b = target.get(tick - offset), source.get(candidate - offset)
        if not a or not b or a[0] != room or a[:2] != b[:2]:
            return None
        distance = math.dist(a[2], b[2])
        if distance > tolerance:
            return None
        total += distance ** 2
    return math.sqrt(total / history)


def plan(reference, tick, donor, first, last, frames, history, tolerance):
    if not (2 <= history <= 120 and history <= tick <= 100000 - frames
            and history <= first <= last <= 100000 - frames and frames > 0
            and 0 < tolerance and math.isfinite(tolerance)):
        raise ValueError('invalid bounds, history, frame count or tolerance')
    target, dest_bound, _, _, original = observe(reference, tick-history+1, tick)
    source, src_bound, tape, sha, rows = observe(donor, first-history+1, last)
    if tick not in target:
        raise ValueError('destination tick lacks a completed live player')
    matches = []
    for candidate in range(first, min(last, src_bound['through_tick'] - frames) + 1):
        error = score(target, source, tick, candidate, history, tolerance)
        if error is not None:
            if (tick + frames <= len(original) and all(
                    rows[candidate+i][1:] == original[tick+i][1:] for i in range(frames))):
                continue
            matches.append((error, candidate))
    if not matches:
        raise ValueError('no usable approach within tolerance with a different complete input tail')
    error, start = min(matches)
    sliced = extractor.extract(tape, start, start + frames, sha, tick)
    batch = [dict(name='aligned', reference=str(reference.resolve()), through_tick=tick,
                  observe_from_tick=tick-history+1, segments=sliced['segments'])]
    return batch, dict(reference_tick=tick, reference_trace=dest_bound['trace_sha256'],
                       donor_tick=start, donor_trace=src_bound['trace_sha256'],
                       history=history, candidates=len(matches), rms_distance=error,
                       reference_xyz=target[tick][2], donor_xyz=source[start][2],
                       input=sliced['source'], scope='Input proposal only. Heading, enemies, RNG and outcomes may differ.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('reference', type=Path)
    parser.add_argument('--tick', type=int, required=True, help='Keep this many reference polls unchanged')
    parser.add_argument('--donor', type=Path, required=True)
    parser.add_argument('--search', type=int, nargs=2, metavar=('FIRST', 'LAST'), required=True,
                        help='Inclusive donor state ticks before the proposed inputs')
    parser.add_argument('--frames', type=int, required=True)
    parser.add_argument('--history', type=int, default=8, help='Consecutive same-room approach ticks')
    parser.add_argument('--tolerance', type=float, default=1.0, help='Maximum XYZ distance at each tick')
    parser.add_argument('--output', type=Path, required=True, help='Fresh replay-cpu-routes.py --plan file')
    args = parser.parse_args()
    try:
        batch, report = plan(args.reference, args.tick, args.donor, *args.search,
                             args.frames, args.history, args.tolerance)
        report['plan_sha256'] = extractor.write_fresh(args.output, batch)
    except (ValueError, TypeError, KeyError, OSError, IndexError) as error:
        parser.exit(2, 'alignment rejected: ' + str(error) + '\n')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
