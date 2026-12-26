"""Plan QA drawing omissions from a sealed CPU trace; never launch a device."""
import argparse
import hashlib
import json
from pathlib import Path

import qa_draw_skip


def digest(path):
    result = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for part in iter(lambda: stream.read(1024 * 1024), b''):
            result.update(part)
    return result.hexdigest()


def add_display_read(reads, row, current):
    if not isinstance(row, dict):
        raise ValueError('invalid display read')
    tick, mask = row.get('tick'), row.get('mask')
    if (type(tick) is not int or tick <= 0 or tick != current or tick in reads
            or type(mask) is not int or not 1 <= mask <= 7):
        raise ValueError('display read must identify the current tick and source mask once')
    reads[tick] = mask


def plan(states, first, end, cap, padding=16, retain_draw_intervals=None, *, display_reads=None, capture_ticks=None):
    qa_draw_skip.validate((first, end), cap, measured=True, first_tick=1, capture=True)
    if type(padding) is not int or not 16 <= padding <= 1000:
        raise ValueError('retain at least16 drawn ticks on each side of a non-gameplay range')
    blocked = []
    scene_breaks = []
    # Gameplay can continue across an event handoff without a new scene.
    # Older traces without serials still use the room and game-state checks.
    has_scenes = any(isinstance(row, dict) and 'scene' in row for row in states.values())
    previous = states.get(first - 1)
    if has_scenes and (not isinstance(previous, dict) or type(previous.get('scene')) is not int
                       or previous['scene'] < 0 or previous.get('tick') != first - 1):
        raise ValueError(f'missing or invalid scene before tick {first}')
    for tick in range(first, end):
        row = states.get(tick)
        if (not isinstance(row, dict) or row.get('tick') != tick or
                any(type(row.get(k)) is not int for k in ('room', 'state', 'phase')) or
                not isinstance(row.get('frontier'), str)):
            raise ValueError(f'missing or unknown CPU state at tick {tick}')
        if row['phase'] != 0 or row['frontier'] != '00000000':
            raise ValueError(f'incomplete CPU update at tick {tick}')
        if has_scenes:
            if type(row.get('scene')) is not int or row['scene'] < 0:
                raise ValueError(f'missing or invalid scene at tick {tick}')
            if row['scene'] != previous['scene'] + 1:
                if scene_breaks and scene_breaks[-1][1] == tick:
                    scene_breaks[-1][1] += 1
                else:
                    scene_breaks.append([tick, tick + 1])
            previous = row
        if row['state'] != 4 or row['room'] == 0x20:
            if blocked and blocked[-1][1] == tick:
                blocked[-1][1] += 1
            else:
                blocked.append([tick, tick + 1])
    explicit = []
    if retain_draw_intervals is not None:
        if not retain_draw_intervals:
            raise ValueError('retain draw intervals require at least one interval')
        for value in retain_draw_intervals:
            parts = value.split(':') if isinstance(value, str) else []
            if (len(parts) != 2 or any(not p.isascii() or not p.isdecimal() for p in parts)):
                raise ValueError('retain draw intervals require decimal FIRST:END_EXCLUSIVE')
            a, b = map(int, parts)
            if not 1 <= a < b <= cap + 1:
                raise ValueError('retain draw interval must have positive length within1..cap+1')
            explicit.append([a, b])
    captures = []
    if capture_ticks is not None:
        if not isinstance(capture_ticks, (list, tuple)) or not capture_ticks:
            raise ValueError('capture ticks require a nonempty integer list')
        for tick in capture_ticks:
            if type(tick) is not int or not 17 <= tick <= cap - 15:
                raise ValueError('capture tick requires32 actual drawn ticks within1..cap')
            captures.append([tick - 16, tick + 16])
    candidates = [[max(first, a-padding), min(end, b+padding)] for a, b in blocked + scene_breaks]
    candidates += [[max(first, a), min(end, b)] for a, b in explicit
                   if a < end and b > first]
    candidates += [[max(first, a), min(end, b)] for a, b in captures
                   if a < end and b > first]
    drawn = []
    for a, b in sorted(candidates):
        if drawn and a <= drawn[-1][1]:
            drawn[-1][1] = max(b, drawn[-1][1])
        else:
            drawn.append([a, b])
    # A skipped draw invalidates display base0. If the first resumed
    # submission samples it, back up through the entire chain until the
    # first actual draw is independent. Interior skipped reads need no GPU.
    reads = display_reads or {}
    omitted, cursor, restored = [], first, []
    for a, b in drawn + [[end, end]]:
        resume = a
        while resume > cursor and resume in reads:
            resume -= 1
        if resume < a:
            restored.append([resume, a])
        if cursor < resume:
            omitted.append([cursor, resume])
        cursor = b
    if restored:
        drawn, cursor = [], first
        for a, b in omitted + [[end, end]]:
            if cursor < a:
                drawn.append([cursor, a])
            cursor = b
    # Capture planning can fragment the omission budget. Only discard safe
    # omissions after scene/display-history fallback; never widen an omission.
    # Equal lengths prefer the earlier range, then restore chronological order.
    if capture_ticks is not None and len(omitted) > 8:
        omitted = sorted(sorted(omitted, key=lambda pair: (-(pair[1]-pair[0]), pair[0]))[:8])
        drawn, cursor = [], first
        for a, b in omitted + [[end, end]]:
            if cursor < a:
                drawn.append([cursor, a])
            cursor = b
    if not omitted:
        raise ValueError('no eligible interval remains; draw this route normally')
    arguments = [f'{a}:{b}' for a, b in omitted]
    validated = qa_draw_skip.validate_many(arguments, cap,
        measured=True, first_tick=1, capture=True)
    qa_draw_skip.validate_gameplay_window(validated, {t: (r,) for t, r in states.items()})
    result = dict(requested=[first, end], padding=padding, non_gameplay_ranges=blocked,
        retained_draw_ranges=drawn, skip_draw_intervals=arguments,
        omitted_ticks=sum(b-a for a, b in omitted),
        replay_arguments=['--skip-draw-intervals', *arguments],
        scope='Planning only. Requires the existing measured device replay, actual '
              'presentation/history/capture checks and complete input/state comparison.')
    if reads:
        result['display_read_ticks'] = len(reads)
        result['restored_for_display_reads'] = restored
    if has_scenes:
        result['scene_discontinuities'] = scene_breaks
    if capture_ticks is not None:
        result['capture_ticks'] = list(capture_ticks)
        result['capture_draw_ranges'] = captures
    if retain_draw_intervals is not None:
        result['explicit_retain_draw_intervals'] = explicit
    return result


def from_case(reference, first, end, padding=16, retain_draw_intervals=None, *, capture_ticks=None):
    reference = Path(reference).resolve()
    report_path, trace = reference / 'verification.json', reference / 'stderr.log'
    report_bytes = report_path.read_bytes()
    report_sha = hashlib.sha256(report_bytes).hexdigest()
    report = json.loads(report_bytes)
    trace_sha = digest(trace)
    if report.get('status') != 'verified-prefix' or report.get('trace_sha256') != trace_sha:
        raise ValueError('CPU case must have a hash-bound verified-prefix trace')
    terminal = report['terminal']
    cap = terminal['tick']
    if (type(cap) is not int or terminal.get('phase') != 0 or
            terminal.get('frontier') != '00000000'):
        raise ValueError('CPU terminal must be a complete bounded update')
    states, reads = {}, {}
    with trace.open(encoding='utf-8') as stream:
        for line in stream:
            if line.startswith('QA_NATIVE_STATE '):
                row = json.loads(line.split(' ', 1)[1])
                tick = row['tick']
                if type(tick) is not int or tick in states or tick != len(states) + 1:
                    raise ValueError('CPU states must be unique and contiguous from1')
                states[tick] = row
            elif line.startswith('QA_DISPLAY_BASE0 '):
                add_display_read(reads, json.loads(line.split(' ', 1)[1]), len(states))
    if len(states) != cap or states.get(cap) != terminal:
        raise ValueError('CPU state coverage or terminal differs from verification')
    result = plan(states, first, end, cap, padding, retain_draw_intervals, display_reads=reads, capture_ticks=capture_ticks)
    if digest(trace) != trace_sha or digest(report_path) != report_sha:
        raise ValueError('CPU trace or verification changed during planning')
    return dict(result, reference=str(reference), cap=cap, trace_sha256=trace_sha,
        verification_sha256=report_sha, planner_sha256=digest(Path(__file__)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--reference', type=Path, required=True)
    parser.add_argument('--range', type=int, nargs=2, required=True, metavar=('FIRST', 'END_EXCLUSIVE'))
    parser.add_argument('--padding', type=int, default=16)
    parser.add_argument('--retain-draw-intervals', nargs='+', metavar='FIRST:END_EXCLUSIVE',
                        help='explicit required drawing; planning only, not display-history proof')
    parser.add_argument('--capture-ticks', type=int, nargs='+', metavar='TICK',
                        help='retain32 drawn ticks [TICK-16,TICK+16); select at most8 longest safe omissions')
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    if args.output.exists():
        parser.error('--output must be fresh')
    try:
        result = from_case(args.reference, *args.range, args.padding, args.retain_draw_intervals,
                           capture_ticks=args.capture_ticks)
    except (ValueError, OSError, KeyError, TypeError) as error:
        parser.exit(1, str(error) + '\n')
    with args.output.open('x', encoding='utf-8') as stream:
        json.dump(result, stream, indent=2)
        stream.write('\n')
    print(json.dumps(result))


if __name__ == '__main__':
    main()
