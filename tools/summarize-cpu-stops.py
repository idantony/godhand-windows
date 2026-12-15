"""Group recorded CPU stops for investigation, without launching a replay."""
import argparse
import hashlib
import importlib.util
import json
import math
from pathlib import Path
import re
import sys

SPEC = importlib.util.spec_from_file_location('cpu_replay', Path(__file__).with_name('replay-startup-cpu-case.py'))
cpu = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(cpu)
watch = cpu.watch
STRICT = 'NATIVE_FRONTIER'
STOP_TAGS = (STRICT, 'QA_PLAYER_FRAME_STOP', 'QA_ENEMY_DAMAGE_STOP', 'QA_ENEMY_STOP', 'QA_IMPACT_STOP')


def record(data):
    value = json.loads(data, object_pairs_hook=watch.CORE.unique_object,
                       parse_constant=watch.CORE.invalid_constant)
    if not isinstance(value, dict):
        raise ValueError('expected a JSON object')
    return value


def select(row, *keys):
    return {key: row[key] for key in keys if key in row}


def recorded_inputs(launch):
    """Keep the recorded identities without following any paths in the receipt."""
    inputs = select(launch, 'exe_sha256', 'tape_sha256', 'movie_poll_schedule_sha256',
                    'sound_exit_schedule_sha256')
    card = launch.get('card_before', launch.get('profile_before'))
    if (not isinstance(card, dict) or 'exe_sha256' not in inputs or 'tape_sha256' not in inputs
            or any(not isinstance(v, str) or not re.fullmatch('[0-9a-f]{64}', v)
                   for v in (*inputs.values(), *card.values()))):
        raise ValueError('missing or invalid recorded inputs')
    canonical = json.dumps(card, sort_keys=True, separators=(',', ':')).encode('utf-8')
    return dict(inputs, card_before=card, card_manifest_sha256=hashlib.sha256(canonical).hexdigest())


def recorded_prefix(case, bound, proof, size):
    launch = record((case / 'launch.json').read_bytes())
    raw = (case / 'comparison.json').read_bytes()
    if hashlib.sha256(raw).hexdigest() != proof.get('comparison_sha256'):
        raise ValueError('comparison hash mismatch')
    comparison = record(raw)
    n = comparison.get('through_tick')
    if type(n) is not int or not 1 <= n <= bound['through_tick']:
        raise ValueError('comparison exceeds completed ticks or is empty')
    baseline = comparison.get('baseline_sha256')
    if (not isinstance(baseline, str) or not re.fullmatch('[0-9a-f]{64}', baseline)
            or baseline != launch.get('baseline_sha256')):
        raise ValueError('missing or conflicting baseline')
    counts = {'raw': n, 'state': n}
    expected = dict(status='matched', from_tick=1, raw_from_index=0, raw_through_index=n - 1,
                    matched=counts, explicitly_ignored_fields=[], selected_fields='all JSON fields',
                    buffered_unconsumed_bytes=0, consumed_complete_bytes=size,
                    consumed_prefix_sha256=bound['trace_sha256'], child_exit=4)
    # JSON comparison distinguishes true from 1 and integral floats from integers.
    for row, fields in ((comparison, expected), (launch, dict(through_tick=n)),
                        (proof, dict(through_tick=n, compared=counts, exit=4))):
        for key, value in fields.items():
            if json.dumps(row.get(key), sort_keys=True) != json.dumps(value, sort_keys=True):
                raise ValueError('missing or inconsistent ' + key)
    if comparison.get('first_difference') is not None:
        raise ValueError('comparison also reports a difference')
    if 'comparison_bound' in launch or 'comparison_bound' in proof:
        limit = launch.get('comparison_bound')
        if (not isinstance(limit, dict) or limit != proof.get('comparison_bound')
                or limit.get('trace_sha256') != baseline or limit.get('through_tick') != n):
            raise ValueError('conflicting recorded baseline bound')
    child = comparison.get('owned_child')
    if child is not None and (not isinstance(child, dict) or child.get('returncode') != 4
                              or child.get('stopped_by_runner') is not False):
        raise ValueError('inconsistent recorded child exit')
    seconds = proof.get('seconds')
    if (type(seconds) not in (int, float) or not math.isfinite(seconds) or seconds < 0
            or type(comparison.get('elapsed_seconds')) not in (int, float)
            or seconds != comparison['elapsed_seconds']):
        raise ValueError('missing or conflicting run duration')
    return dict(case=str(case), tick=bound['terminal_tick'], matched_pairs=n,
                completed_after_prefix=bound['through_tick'] - n, seconds=seconds,
                baseline_sha256=baseline, trace_sha256=bound['trace_sha256'],
                recorded_inputs=recorded_inputs(launch))


def terminal_markers(path, terminal):
    """Use only markers between the final applied sample and its state."""
    with path.open('rb') as stream:
        start = max(0, path.stat().st_size - 256 * 1024)
        stream.seek(start)
        if start:
            stream.readline()
        lines = stream.readlines()[-200:]
    markers = []
    in_frame = ended = False
    for raw in lines:
        tag, _, body = raw.partition(b' ')
        tag = tag.decode('ascii', errors='replace').strip()
        if tag == watch.RAW:
            in_frame = watch.raw_record(raw.decode('ascii'))[0] == terminal['tick']
        elif tag == watch.STATE and in_frame:
            in_frame, ended = False, True
        elif tag in STOP_TAGS and ended:
            raise ValueError('stop marker after terminal state')
        elif tag in STOP_TAGS and in_frame:
            row = record(body)
            if (not isinstance(row.get('pc'), str) or row['pc'].upper() != terminal['frontier'].upper()
                    or row.get('room') not in (None, terminal.get('room'))):
                raise ValueError('conflicting terminal marker')
            if 'status' in row or tag == STRICT:
                if type(row.get('status')) is not int or row['status'] <= 0:
                    raise ValueError('invalid rejection status')
            markers.append((tag, row))
    if not ended or not markers:
        raise ValueError('no attributable stop in terminal window')
    return markers


def classify(markers):
    # First strict rejection precedes the generic caller for the same PC.
    tag, row = min(markers, key=lambda pair: STOP_TAGS.index(pair[0]))
    if len({v['status'] for _, v in markers if 'status' in v}) > 1:
        raise ValueError('conflicting terminal rejection statuses')
    for other_tag, other in markers:
        if other_tag != tag or other == row:
            continue
        guard = other.get('guard')
        if tag != STRICT or not isinstance(guard, str) or not guard.endswith('.caller'):
            raise ValueError('ambiguous terminal rejection chain')
        for key in ('receiver', 'contact'):
            if key in row and key in other and row[key] != other[key]:
                raise ValueError('conflicting caller ' + key)
    reason = select(row, 'function', 'guard', 'stage', 'rank', 'status', 'damage_stage', 'ai_pc')
    if tag == STRICT and (not isinstance(row.get('guard'), str) or not row['guard'].strip()
                          or row['guard'].endswith('.caller')):
        raise ValueError('missing specific strict guard')
    if tag != STRICT and not (row.get('function') or type(row.get('stage')) is int):
        raise ValueError('stop lacks function or stage')
    for key in ('function', 'guard', 'ai_pc'):
        if key in reason and (not isinstance(reason[key], str) or not reason[key].strip()
                              or not reason[key].isprintable()):
            raise ValueError('invalid marker ' + key)
    for key in ('stage', 'rank', 'damage_stage'):
        if key in reason and type(reason[key]) is not int:
            raise ValueError('invalid marker ' + key)
    context = select(row, 'dependency', 'runtime_dependency', 'state', 'phase', 'variant',
                     'call_effect', 'damage_kind', 'source_kind', 'source_dependency', 'take_program')
    for key, fields in (('receiver', ('kind', 'dependency', 'state', 'phase', 'variant')),
                        ('contact', ('effect', 'power', 'bank', 'program')),
                        ('sound', ('bank', 'program')), ('effect_call', ('bank', 'index', 'selector'))):
        if row.get(key) is not None:
            if not isinstance(row[key], dict):
                raise ValueError('invalid state object ' + key)
            context.update({key + '.' + k: v for k, v in select(row[key], *fields).items()})
    if any(v is not None and type(v) is not int for v in context.values()):
        raise ValueError('invalid state variant')
    return dict(pc=row['pc'].upper(), tag=tag, **reason), context, select(row, 'file', 'line')


def inspect_case(case):
    path = case / 'stderr.log'
    before = path.stat()
    bound, proof = cpu._complete_bound(case, require_cleanup=True)
    terminal = proof['terminal']
    if (terminal['phase'] != 1 or not isinstance(terminal['frontier'], str)
            or terminal['frontier'] == '00000000'):
        raise ValueError('no nonzero rejected terminal frontier')
    run = recorded_prefix(case, bound, proof, before.st_size)
    run['room'] = terminal.get('room')
    reason, context, run['marker'] = classify(terminal_markers(path, terminal))
    after = path.stat()
    if (before.st_size, before.st_mtime_ns) != (after.st_size, after.st_mtime_ns):
        raise ValueError('trace changed during inspection')
    return reason, context, run


def summarize(cases):
    groups, excluded, runs, seen = {}, [], [], set()
    for case in cases:
        try:
            case = Path(case).resolve()
            if case in seen:
                raise ValueError('duplicate case path')
            seen.add(case)
            reason, context, run = inspect_case(case)
        except (OSError, ValueError, KeyError, TypeError, OverflowError, RecursionError) as error:
            excluded.append(dict(case=str(case), error=str(error)))
            continue
        runs.append(run)
        group = groups.setdefault(json.dumps(reason, sort_keys=True), dict(reason=reason, variants={}))
        variant = group['variants'].setdefault(json.dumps(context, sort_keys=True),
                                               dict(context=context, runs=[]))
        variant['runs'].append(run)
    ordered = sorted(groups.values(), key=lambda g: (-sum(len(v['runs']) for v in g['variants'].values()),
                                                     g['reason']['pc']))
    for group in ordered:
        group['variants'] = list(group['variants'].values())
    pcs = sorted({g['reason']['pc'] for g in ordered})
    matched = sum(run['matched_pairs'] for run in runs)
    applied = sum(run['tick'] for run in runs)
    totals = dict(runs=len(runs), matched_pairs=matched, applied_samples=applied,
                  completed_after_prefix=sum(run['completed_after_prefix'] for run in runs),
                  sum_run_seconds=round(math.fsum(run['seconds'] for run in runs), 6))
    return dict(schema_version=1, totals=totals, groups=ordered, excluded=excluded,
                frontier_evidence_args=['--address', ','.join(pcs)] if pcs else [],
                scope='Recorded stops only. Groups are investigation leads. Prefixes refer to each run\'s '
                      'own recorded baseline. No baseline replay, source identity, skip safety or savings inferred.')


def summary_text(result):
    totals = result['totals']
    lines = [f"{totals['runs']} stops in {len(result['groups'])} groups, {len(result['excluded'])} excluded"]
    if totals['runs']:
        lines.append(f"Matched to respective baselines {totals['matched_pairs']}/{totals['applied_samples']} applied, "
                     f"{totals['completed_after_prefix']} further completed ticks, "
                     f"{totals['sum_run_seconds']:.3f}s summed run time (overlapping runs counted separately)")
    for group in result['groups']:
        r = group['reason']
        lines.append(' '.join([r['pc'], r['tag']] + [f'{k}={v}' for k, v in r.items() if k not in ('pc', 'tag')]))
        for variant in group['variants']:
            fields = ' '.join(f'{k}={v}' for k, v in variant['context'].items())
            if fields:
                lines.append('  ' + fields)
            for run in sorted(variant['runs'], key=lambda entry: entry['seconds']):
                inputs = run['recorded_inputs']
                lines.append(f"    {Path(run['case']).name}@{run['tick']}  {run['seconds']:.3f}s "
                             f"matched={run['matched_pairs']} exe={inputs['exe_sha256'][:10]} "
                             f"card={inputs['card_manifest_sha256'][:10]}")
    if result['frontier_evidence_args']:
        lines.append('frontier-evidence.py arguments  ' + ' '.join(result['frontier_evidence_args']))
    lines.extend(f"Excluded {row['case']} ({row['error']})" for row in result['excluded'])
    return '\n'.join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('cases', nargs='+', type=Path)
    parser.add_argument('--output', type=Path, help='Fresh JSON file, with compact text on stdout')
    args = parser.parse_args()
    try:
        result = summarize(args.cases)
        data = json.dumps(result, indent=2, allow_nan=False) + '\n'
        if args.output:
            with args.output.open('x', encoding='utf-8', newline='\n') as stream:
                stream.write(data)
            print(summary_text(result))
        else:
            print(data, end='')
        return 65 if result['excluded'] else 0
    except (OSError, ValueError, OverflowError) as error:
        print(str(error), file=sys.stderr)
        return 65


if __name__ == '__main__':
    raise SystemExit(main())
