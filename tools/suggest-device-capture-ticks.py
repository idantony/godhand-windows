"""Read-only same-scene capture suggestions; never launches or rewrites a case."""
import argparse
import importlib.util
import json
from pathlib import Path
import re


def module(name, filename):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(filename))
    result = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(result)
    return result


DEVICE = module('capture_suggestion_device', 'replay-startup-device-case.py')
CPU = DEVICE.cpu


def read(path):
    return json.loads(Path(path).read_bytes(), object_pairs_hook=CPU.watch.CORE.unique_object,
                      parse_constant=CPU.watch.CORE.invalid_constant)


def load(reference):
    reference = Path(reference)
    bound = CPU.last_complete_bound(reference)
    proof = read(reference / 'verification.json')
    comparison_path = reference / 'comparison.json'
    comparison = read(comparison_path)
    if (proof.get('exit') not in (3, 4)
            or proof.get('comparison_sha256') != CPU.digest(comparison_path)
            or comparison.get('status') != 'matched'
            or comparison.get('selected_fields') != 'all JSON fields'
            or comparison.get('explicitly_ignored_fields') != []
            or comparison.get('matched') != proof.get('compared')):
        raise ValueError('comparison/verification binding or full-field verification failed')
    launch = reference / 'launch.json'
    launch_hash = CPU.digest(launch)
    DEVICE.physical_cpu_argv(read(launch)['argv'])
    baseline = CPU.watch.Baseline(reference / 'stderr.log', 1, bound['terminal_tick'],
                                  ignore_scene=False, raw_from_index=0)
    states = baseline.states
    previous = -1
    for tick, (row, _) in sorted(states.items()):
        scene = row.get('scene')
        if type(scene) is not int or not 0 <= scene < 2**64 or scene < previous:
            raise ValueError(f'invalid or reversed scene at tick {tick}')
        previous = scene
    # The second parser must read the exact authenticated bytes too.
    if (CPU.digest(reference / 'stderr.log') != bound['trace_sha256']
            or CPU.digest(reference / 'verification.json') != bound['verification_sha256']
            or CPU.digest(comparison_path) != proof['comparison_sha256']
            or CPU.digest(launch) != launch_hash):
        raise ValueError('trace changed while indexing scenes')
    return states, bound


def suggest(states, ticks, first, last, skip=None):
    first_by_scene = {}
    for tick, (row, _) in sorted(states.items()):
        first_by_scene.setdefault(row['scene'], tick)
    rows, seen, previous = [], set(), None
    for value in ticks:
        item = dict(requested_tick=value, scene=None, suggested_tick=None, issues=[],
                    requested_state=None, suggested_state=None, world_frame_proven=False, risks=[])
        rows.append(item)
        if not re.fullmatch(r'[0-9]+', str(value)) or not 0 < int(value) < 2**64:
            item['issues'].append('invalid-tick');continue
        tick = int(value);item['requested_tick'] = tick
        if tick not in states or not first <= tick <= last:
            item['issues'].append('outside-completed-range');continue
        row = states[tick][0];scene = row['scene'];item['scene'] = scene
        item['requested_state'] = row.get('state')
        if row['phase'] != 0 or scene <= 0:
            item['issues'].append('no-capturable-scene');continue
        candidate = first_by_scene[scene]
        item['suggested_tick'] = candidate
        item['suggested_state'] = states[candidate][0].get('state')
        if any(value in (3, 5) for value in (item['requested_state'], item['suggested_state'])):
            item['risks'].append('high-risk-state3-or-state5: pre-UI world frame may be absent; state5 first tick may still have one')
        elif item['suggested_state'] != 4:
            item['risks'].append('pre-UI world-frame availability is unknown')
        if candidate != tick:item['issues'].append('repeated-scene-use-first-tick')
        try:
            DEVICE.capture_ticks_to_scenes([candidate], states, first, last, skip)
        except ValueError as error:
            item['issues'].append('uncapturable: ' + str(error))
        if scene in seen:item['issues'].append('duplicate-scene-request')
        if previous is not None and scene < previous:item['issues'].append('capture-scene-order-conflict')
        seen.add(scene);previous = scene
    allowed = {'repeated-scene-use-first-tick'}
    ready = all(not(set(row['issues']) - allowed) for row in rows)
    plan_issues = []
    if ready:
        try:
            DEVICE.validate_capture_ticks([row['suggested_tick'] for row in rows])
        except ValueError as error:
            plan_issues.append(str(error));ready = False
    return dict(requests=rows, plan_issues=plan_issues, runner_recheck_required=True,
                runnable_scope="CPU tick/scene preflight only; world-image capture may still fail",
                high_risk_requests=sum(bool(row["risks"]) for row in rows),
                suggested_capture_ticks=[row['suggested_tick'] for row in rows] if ready else None,
                suggestion_is_runnable=ready)


def stable_state4_windows(states, first, last, minimum, skip=None):
    """Independent alternatives only; never substitutes a requested tick."""
    windows, start = [], None
    first_by_scene = {}
    for tick, (row, _) in sorted(states.items()):first_by_scene.setdefault(row['scene'], tick)
    for tick in range(first, last + 2):
        row = states.get(tick, ({},))[0] if tick <= last else {}
        stable = row.get('phase') == 0 and row.get('state') == 4
        if stable and start is None:start = tick
        if stable or start is None:continue
        end = tick - 1
        if end - start + 1 >= minimum:
            # A candidate must already have the declared consecutive history.
            eligible = []
            for candidate in range(start + minimum - 1, end + 1):
                if first_by_scene[states[candidate][0]['scene']] != candidate:continue
                try:DEVICE.capture_ticks_to_scenes([candidate], {candidate:states[candidate]}, first, last, skip)
                except ValueError:continue
                eligible.append(candidate)
            ranges = []
            for candidate in eligible:
                if ranges and candidate == ranges[-1][1] + 1:ranges[-1][1] = candidate
                else:ranges.append([candidate, candidate])
            if ranges:windows.append(dict(state4_range=[start,end], capture_tick_ranges=ranges,
                candidate_count=len(eligible), world_frame_proven=False))
        start = None
    return dict(minimum_consecutive_state4_ticks=minimum, alternatives_only=True,
                world_frame_warning='State4 stability does not prove a matching pre-UI world frame; runner must recheck.',
                windows=windows)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--reference', required=True, type=Path)
    parser.add_argument('--ticks', required=True, nargs='+')
    parser.add_argument('--from-tick', type=int, default=1)
    parser.add_argument('--stable-state4-min-ticks', type=int,
                        help='list independent first-publication capture ranges after N consecutive completed state4 ticks; never replace requests')
    parser.add_argument('--skip-draw-intervals', nargs='+')
    args = parser.parse_args(argv)
    try:
        states, bound = load(args.reference)
        last = bound['through_tick']
        if not 1 <= args.from_tick <= last:raise ValueError('invalid completed comparison range')
        skip = None
        if args.skip_draw_intervals:
            skip = DEVICE.draw_skip.validate_many(args.skip_draw_intervals, last,
                        measured=True, first_tick=args.from_tick, capture=True)
            DEVICE.draw_skip.validate_gameplay_window(skip, states)
        result = suggest(states, args.ticks, args.from_tick, last, skip)
        if args.stable_state4_min_ticks is not None:
            if not 1 <= args.stable_state4_min_ticks <= last:
                raise ValueError('stable state4 history must be between1 and completed tick count')
            result['stable_state4'] = stable_state4_windows(states, args.from_tick, last, args.stable_state4_min_ticks, skip)
        result.update(reference=str(args.reference.resolve()), verification=bound,
                      completed_range=[args.from_tick, last],
                      scope='CPU scene publication only; not proof of GPU presentation')
        print(json.dumps(result, indent=2))
        return 0 if result['suggestion_is_runnable'] else 2
    except (ValueError, KeyError, OSError) as error:
        print(json.dumps({'status':'refused','error':str(error)}))
        return 1


if __name__ == '__main__':
    raise SystemExit(main())
