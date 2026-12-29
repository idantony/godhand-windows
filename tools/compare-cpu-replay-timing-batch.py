"""Compare repeated CPU timings only within identical full observation digests."""
import argparse
import importlib.util
import json
import math
import os
import zlib
from pathlib import Path

SPEC=importlib.util.spec_from_file_location('cpu_timing',Path(__file__).with_name('compare-cpu-replay-timing.py'))
TIMING=importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TIMING)


def compare_batch(before,after):
    if not before or not after:
        raise ValueError('both before and after logs are required')
    groups={}
    seen_paths=set()
    seen_files=set()
    for side,paths in (('before',before),('after',after)):
        for source in paths:
            path=Path(source).resolve(strict=True)
            identity=os.path.normcase(str(path))
            stat=path.stat()
            file_id=(stat.st_dev,stat.st_ino) if stat.st_ino else None
            if identity in seen_paths or (file_id is not None and file_id in seen_files):
                raise ValueError('duplicate log path/file: '+str(path))
            seen_paths.add(identity)
            if file_id is not None:
                seen_files.add(file_id)
            try:
                trace=TIMING.read_trace(path)
            except (ValueError,KeyError,TypeError,OSError,EOFError,zlib.error) as error:
                raise ValueError(str(path)+': '+str(error)) from error
            counts,digest,timing=trace
            group=groups.setdefault(digest,dict(before=[],after=[],trace=trace))
            # Same strict gate as the original two-file comparator, for every
            # member (including members of groups which remain unmatched).
            TIMING.compare_traces(group['trace'],trace)
            group[side].append(dict(path=str(path),replay_seconds=timing['replay_seconds']))
    matched=[]
    unmatched=[]
    cross_pairs=len(before)*len(after)
    for digest,group in sorted(groups.items()):
        entry=dict(ordered_sha256=digest,records=dict(group['trace'][0]),
                   counts={side:len(group[side]) for side in ('before','after')},
                   before=group['before'],after=group['after'])
        if not group['before'] or not group['after']:
            entry['status']='unmatched-observation-group'
            unmatched.append(entry)
            continue
        means={side:math.fsum(row['replay_seconds'] for row in group[side])/len(group[side])
               for side in ('before','after')}
        entry.update(status='compared',mean_replay_seconds=means,seconds_saved=means['before']-means['after'])
        matched.append(entry)
        cross_pairs-=len(group['before'])*len(group['after'])
    overall=None
    if matched:
        means={side:math.fsum(group['mean_replay_seconds'][side] for group in matched)/len(matched)
               for side in ('before','after')}
        overall=dict(weighting='each matched observation group has equal weight; runs within each side/group have equal weight',
                     groups=len(matched),mean_replay_seconds=means,seconds_saved=means['before']-means['after'])
    return dict(status='compared' if matched else 'no-comparable-groups',
                input_counts=dict(before=len(before),after=len(after)),groups=matched,unmatched=unmatched,
                cross_group_comparison=dict(status='refused',before_after_pairs=cross_pairs),overall=overall,
                scope='Every input is validated by the original read_trace and comparison gate. All selected ordered observations must match within a group; none are dropped. '
                      'Unmatched groups are retained and excluded from averages, never paired across digests. '
                      'Wall times include scheduling; this does not authenticate source/input provenance or control machine load.')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--before',type=Path,action='append',required=True)
    parser.add_argument('--after',type=Path,action='append',required=True)
    parser.add_argument('--output',type=Path,help='Optional fresh JSON report')
    args=parser.parse_args()
    try:
        result=compare_batch(args.before,args.after)
        text=json.dumps(result,indent=2,allow_nan=False)+'\n'
        if args.output:
            with args.output.open('x',encoding='utf-8') as stream:
                stream.write(text)
    except (ValueError,KeyError,TypeError,OSError) as error:
        parser.exit(2,'timing batch rejected: '+str(error)+'\n')
    print(text,end='')
    if not result['groups']:
        parser.exit(1,'no comparable observation groups\n')


if __name__ == '__main__':
    main()
