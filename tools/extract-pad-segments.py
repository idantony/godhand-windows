"""Extract zero-based raw-pad [first,end) samples as reusable --segments JSON."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import re

SPEC = importlib.util.spec_from_file_location('cpu_case_segments', Path(__file__).with_name('replay-startup-cpu-case.py'))
REPLAY = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(REPLAY)
FIELDS = ('buttons', 'x', 'y', 'rx', 'ry', 'left', 'right', 'connected')


def extract(source, first, end, expected_sha256=None, after_tick=None, compare_segments=None):
    if type(first) is not int or type(end) is not int or not 0 <= first < end <= 100000:
        raise ValueError('expected zero-based 0 <= first < end <= 100000')
    if after_tick is not None and (type(after_tick) is not int or not 0 <= after_tick <= 100000-(end-first)):
        raise ValueError('after-tick plus extracted frames must be in 0..100000')
    if expected_sha256 is not None and (not isinstance(expected_sha256, str) or not re.fullmatch('[0-9a-fA-F]{64}', expected_sha256)):
        raise ValueError('expected SHA256 must contain 64 hexadecimal digits')
    source = Path(source).resolve()
    data = source.read_bytes()
    source_hash = hashlib.sha256(data).hexdigest()
    if expected_sha256 is not None and source_hash != expected_sha256.lower():
        raise ValueError('source SHA256 differs')
    rows = REPLAY.parse_tape(data.decode('utf-8'))
    if end > len(rows):
        raise ValueError(f'source range [{first},{end}) exceeds {len(rows)} samples')
    segments = []
    previous = None
    for row in rows[first:end]:
        sample = row[1:]
        if sample == previous:
            segments[-1]['frames'] += 1
        else:
            segments.append(dict(frames=1, **dict(zip(FIELDS, sample))))
            previous = sample
    plan = {'segments': segments}
    expanded, cursor = REPLAY.segment_samples([], 0, plan)
    wanted = [[index, *row[1:]] for index, row in enumerate(rows[first:end])]
    if cursor != end-first or expanded != wanted:
        raise ValueError('segment round-trip differs from source slice')
    provenance = dict(path=str(source), sha256=source_hash, samples=len(rows),
                      index_range_half_open=[first,end], state_tick_range_inclusive=[first+1,end],
                      extracted_samples=end-first, expected_sha256_checked=expected_sha256 is not None)
    if after_tick is not None:
        provenance['replay'] = dict(after_tick=after_tick, input_index_range_half_open=[after_tick,after_tick+end-first],
                                    state_tick_range_inclusive=[after_tick+1,after_tick+end-first])
    if compare_segments is not None:
        compare_path = Path(compare_segments).resolve()
        compare_bytes = compare_path.read_bytes()
        other = json.loads(compare_bytes, object_pairs_hook=REPLAY.watch.CORE.unique_object,
                           parse_constant=REPLAY.watch.CORE.invalid_constant)
        other_rows, other_end = REPLAY.segment_samples([],0,other)
        if other_end != cursor or other_rows != expanded:
            raise ValueError('comparison segments expand differently from extracted slice')
        provenance['comparison'] = dict(path=str(compare_path), sha256=hashlib.sha256(compare_bytes).hexdigest(),
                                        status='identical-expanded-samples', samples=cursor)
    plan['source'] = provenance
    return plan


def write_fresh(output, plan):
    data = (json.dumps(plan, indent=2, allow_nan=False)+'\n').encode('utf-8')
    with Path(output).open('xb') as stream:
        stream.write(data)
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('--first', type=int, required=True, help='Zero-based first sample, inclusive')
    parser.add_argument('--end', type=int, required=True, help='Zero-based end sample, exclusive')
    parser.add_argument('--sha256', help='Optional expected hash of the entire raw source file')
    parser.add_argument('--after-tick', type=int, help='Display destination range when used after this verified tick')
    parser.add_argument('--compare-segments', type=Path, help='Require identical expansion to this existing segment plan')
    parser.add_argument('--output', type=Path, required=True, help='Fresh --segments JSON; never overwrite')
    args = parser.parse_args()
    try:
        plan = extract(args.source,args.first,args.end,args.sha256,args.after_tick,args.compare_segments)
        output_hash = write_fresh(args.output,plan)
    except (ValueError, TypeError, KeyError, OSError, UnicodeError) as error:
        parser.exit(2,'extraction rejected: '+str(error)+'\n')
    print(json.dumps(dict(output=str(args.output.resolve()),output_sha256=output_hash,segments=len(plan['segments']),source=plan['source']),indent=2))


if __name__ == '__main__':
    main()
