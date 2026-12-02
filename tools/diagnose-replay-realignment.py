"""Diagnose a declared replay checkpoint; never replace strict prefix acceptance."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path

CORE_PATH = Path(__file__).resolve().parents[1] / 'skill/ps2-source-port/scripts/compare-replay-prefix.py'
SPEC = importlib.util.spec_from_file_location('realignment_prefix_core', CORE_PATH)
CORE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CORE)


def diagnose(baseline, replay, *, tag='QA_NATIVE_STATE', from_tick=1,
             before_tick, checkpoint_tick, stable_span=1, ignore_fields=()):
    if (type(stable_span) is not int or stable_span < 1 or
            not 0 <= from_tick <= checkpoint_tick < checkpoint_tick + stable_span <= before_tick):
        raise ValueError('checkpoint span must fit the nonempty comparison window')
    ignored = tuple(dict.fromkeys(ignore_fields))
    if any(not isinstance(k, str) or not k or k == 'tick' for k in ignored):
        raise ValueError('ignore fields must be named top-level fields other than tick')
    streams = [list(CORE.continuous_records(lines, tag, from_tick, before_tick))
               for lines in (baseline, replay)]
    if ignored and any(k not in row for stream in streams for row, _ in stream for k in ignored):
        raise ValueError('ignored field is absent in a selected record')
    pairs = list(zip(*streams))

    def difference(pair, projected=False):
        (left, left_line), (right, right_line) = pair
        if projected:
            left = {k: v for k, v in left.items() if k not in ignored}
            right = {k: v for k, v in right.items() if k not in ignored}
        delta = CORE.first_field_difference(left, right)
        if delta:
            delta.update(tick=left['tick'], baseline_line=left_line, replay_line=right_line)
        return delta

    def first(sequence, projected=False):
        return next((delta for pair in sequence if (delta := difference(pair, projected))), None)

    start = checkpoint_tick - from_tick
    checkpoint = pairs[start:start + stable_span]
    checkpoint_delta = first(checkpoint, True)
    strict_delta = first(pairs)
    return dict(status='diagnostic-only', from_tick=from_tick, before_tick=before_tick,
                records_per_side=len(pairs), first_difference=strict_delta,
                strict_full_match=strict_delta is None,
                checkpoint=dict(tick=checkpoint_tick, stable_span=stable_span,
                                explicitly_ignored_fields=list(ignored),
                                projected_match=checkpoint_delta is None,
                                projected_difference=checkpoint_delta,
                                strict_difference=first(checkpoint),
                                records=[dict(baseline=p[0][0], replay=p[1][0]) for p in checkpoint]),
                first_post_checkpoint_strict_difference=first(pairs[start + stable_span:]),
                first_post_alignment_difference=(first(pairs[start + stable_span:], True)
                                                 if checkpoint_delta is None else None),
                acceptance='No rebasing, no runtime changes. Projected checkpoint agreement is not a verified strict prefix.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('baseline', type=Path)
    parser.add_argument('replay', type=Path)
    parser.add_argument('--tag', default='QA_NATIVE_STATE')
    parser.add_argument('--from-tick', type=int, default=1)
    parser.add_argument('--before-tick', type=int, required=True)
    parser.add_argument('--checkpoint-tick', type=int, required=True)
    parser.add_argument('--stable-span', type=int, default=1)
    parser.add_argument('--ignore-field', action='append', default=[], help='explicit top-level exclusion for checkpoint/post-checkpoint diagnostics only')
    args = parser.parse_args()
    try:
        captured = {key: (path, path.read_bytes()) for key, path in
                    [('baseline', args.baseline), ('replay', args.replay)]}
        result = diagnose(captured['baseline'][1].decode('utf-8').splitlines(keepends=True),
                          captured['replay'][1].decode('utf-8').splitlines(keepends=True),
                          tag=args.tag, from_tick=args.from_tick, before_tick=args.before_tick,
                          checkpoint_tick=args.checkpoint_tick, stable_span=args.stable_span,
                          ignore_fields=args.ignore_field)
        result['sources'] = {key: dict(path=str(path.resolve()), sha256=hashlib.sha256(data).hexdigest())
                             for key, (path, data) in captured.items()}
    except (OSError, ValueError) as error:
        print(json.dumps(dict(status='invalid', error=str(error))))
        return 65
    print(json.dumps(result, indent=2))
    return 0 if result['strict_full_match'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
