"""Compare two completed CPU traces with the same observed gameplay."""
import argparse
from collections import Counter
import gzip
import hashlib
from itertools import zip_longest
import json
import math
from pathlib import Path
import zlib

RECORDS = set(b"""QA_NATIVE_STATE QA_R100_PAD_STATE QA_R200_APPLIED QA_REPLAY_RESOURCES
NATIVE_ENEMY_STATE NATIVE_ENEMY_ROSTER QA_R102_ROOM_POST QA_R100_GATE QA_R100_RESOURCES
QA_R100_STARTUP_MT QA_MOVIE0_READ_POLLS QA_SOUND_EXIT_WAIT QA_SOUND_EXIT_TAPE_END""".split())
LOOP = ('replay_seconds', 'host_tick_seconds', 'snapshot_seconds', 'input_observer_trace_wait_seconds')
DETAIL = ('post_snapshot_seconds', 'movie_sleep_seconds')
PHASE_ENTRIES = {'00158328', '00149EB8', '0014A038', '0014A3E8', '0014EFA8', '0014AC90'}
PHASE_SCENES = {'0030F090', '0030F650', 'other'}
PHASE_SUMMARY = b'QA_CPU_ACTOR_PHASE_SUMMARY'
PHASE_ROW = b'QA_CPU_ACTOR_PHASE_TIMING'


def require(value, message):
    if not value:
        raise ValueError(message)


def open_trace(path):
    """Read plain or gzip-compressed traces as binary observations."""
    return gzip.open(path, 'rb') if path.suffix.lower() == '.gz' else path.open('rb')


def read_trace(path, phase_records=None):
    """The selected gameplay hash excludes timing, allocator addresses and process IDs."""
    counts = Counter()
    digest = hashlib.sha256()
    timing = {}
    cleanup = False
    with open_trace(path) as stream:
        for row in stream:
            tag, _, raw = row.partition(b' ')
            if tag in RECORDS:
                require(row.endswith(b'\n'), 'partial observation')
                counts[tag.decode()] += 1
                digest.update(row)
                if tag == b'QA_NATIVE_STATE':
                    state = json.loads(raw)
                    require(state['tick'] == counts['QA_NATIVE_STATE'] and state['phase'] == 0
                            and state['frontier'] == '00000000', 'missing or incomplete native update')
                elif tag == b'QA_SOUND_EXIT_TAPE_END':
                    require(json.loads(raw)['complete'] == 1, 'incomplete audio schedule')
            elif tag in (b'QA_CPU_REPLAY_TIMING', b'QA_CPU_OBSERVATION_TIMING'):
                data = json.loads(raw)
                fields = LOOP if tag == b'QA_CPU_REPLAY_TIMING' else DETAIL
                require(data['schema'] == 1 and fields[0] not in timing, 'unexpected or duplicate timing')
                for field in fields:
                    v = data[field]
                    require(type(v) in (int, float) and math.isfinite(v) and v >= 0, 'invalid duration')
                    timing[field] = v
                if fields == LOOP:
                    require(data['timed_ticks'] == counts['QA_NATIVE_STATE'] > 0, 'timed update count mismatch')
            elif row.rstrip() == b'CPU replay host cleanup complete':
                cleanup = True
            elif phase_records is not None and tag in (PHASE_SUMMARY, PHASE_ROW):
                # Defer phase validation until the full ordered gameplay gate
                # passes. The default comparison does not interpret these rows.
                phase_records.append((tag, raw, row.endswith(b'\n'), cleanup))
    require(cleanup and LOOP[0] in timing and timing[LOOP[0]] > 0, 'unfinished CPU trace')
    require(abs(sum(timing[k] for k in LOOP[1:]) - timing[LOOP[0]]) < 1e-6, 'inconsistent loop total')
    require(sum(timing.get(k, 0) for k in DETAIL) <= timing[LOOP[-1]] + 1e-6, 'observation exceeds residual')
    require(counts['QA_R100_PAD_STATE'] or counts['QA_R200_APPLIED'], 'missing controls')
    require(counts['QA_SOUND_EXIT_TAPE_END'] == counts['QA_MOVIE0_READ_POLLS'] == 1,
            'missing or duplicate media recording')
    return counts, digest.hexdigest(), timing


def unique_object(pairs):
    data = {}
    for key, value in pairs:
        require(key not in data, 'duplicate actor phase JSON field')
        data[key] = value
    return data


def actor_phases(records):
    summary = None
    rows = {}
    for tag, raw, complete, after_cleanup in records:
        require(complete and not after_cleanup, 'partial or late actor phase record')
        data = json.loads(raw, object_pairs_hook=unique_object)
        require(type(data) is dict, 'invalid actor phase record')
        if tag == PHASE_SUMMARY:
            require(summary is None and not rows, 'duplicate or late actor phase summary')
            require(set(data) == {'schema', 'dropped', 'clock_errors', 'open_depth', 'measurement'},
                    'incomplete or unknown actor phase summary fields')
            require(type(data.get('schema')) is int and data['schema'] == 1, 'unknown actor phase schema')
            for field in ('dropped', 'clock_errors', 'open_depth'):
                require(type(data.get(field)) is int and data[field] == 0,
                        'incomplete or failed actor phase summary: ' + field)
            require(type(data.get('measurement')) is str and data['measurement'].strip(),
                    'missing actor phase measurement')
            summary = data
            continue
        require(summary is not None, 'missing actor phase summary')
        require(set(data) == {'scene', 'entry', 'calls', 'returned', 'failed',
                              'self_seconds', 'inclusive_seconds', 'max_seconds'},
                'incomplete or unknown actor phase row fields')
        key = (data.get('scene'), data.get('entry'))
        require(all(type(value) is str for value in key) and
                key[0] in PHASE_SCENES and key[1] in PHASE_ENTRIES, 'unknown actor phase bucket')
        require(key not in rows, 'duplicate actor phase bucket')
        for field in ('calls', 'returned', 'failed'):
            require(type(data.get(field)) is int and data[field] >= 0, 'invalid actor phase counter')
        require(data['calls'] > 0 and data['returned'] == data['calls'] and data['failed'] <= data['returned'],
                'incomplete actor phase calls')
        for field in ('self_seconds', 'inclusive_seconds', 'max_seconds'):
            value = data.get(field)
            require(type(value) in (int, float) and math.isfinite(value) and value >= 0,
                    'invalid actor phase duration')
        require(data['self_seconds'] <= data['inclusive_seconds'] + 1e-9 and
                data['max_seconds'] <= data['inclusive_seconds'] + 1e-9 and
                data['max_seconds'] + 1e-9 >= data['inclusive_seconds'] / data['calls'],
                'inconsistent actor phase durations')
        rows[key] = data
    require(summary is not None and rows, 'missing actor phase evidence')
    # Schema1 has no declared row count. Refuse incomplete category coverage
    # rather than treating a missing category as zero or selecting fast rows.
    require({key[1] for key in rows} == PHASE_ENTRIES, 'missing actor phase category evidence')
    return summary, rows


def field_difference(a, b, path='$'):
    """First differing decoded value, for diagnostics only."""
    if type(a) is type(b):
        if isinstance(a, dict):
            for key in dict.fromkeys((*a, *b)):
                child = path + ('.' + key if key.isascii() and key.isidentifier()
                                else '[' + json.dumps(key)[:80] + ']')
                if key not in a or key not in b:
                    return f'{child} missing in {"before" if key not in a else "after"}'
                difference = field_difference(a[key], b[key], child)
                if difference:
                    return difference
            return None
        if isinstance(a, list):
            for i, (x, y) in enumerate(zip(a, b)):
                difference = field_difference(x, y, f'{path}[{i}]')
                if difference:
                    return difference
            return None if len(a) == len(b) else f'{path}.length {len(a)} -> {len(b)}'
        if a == b:
            return None
    return f'{path} {json.dumps(a)[:80]} -> {json.dumps(b)[:80]}'


def observation_detail(tag, a, b):
    def decode(raw):
        if tag == b'QA_R200_APPLIED':
            fields = ('raw_index', 'buttons', 'left_x', 'left_y', 'right_x', 'right_y',
                      'left_trigger', 'right_trigger', 'connected')
            tokens = raw.decode('ascii').split()
            require(len(tokens) == len(fields), 'unexpected pad format')
            return dict(zip(fields, tokens))
        return json.loads(raw, object_pairs_hook=unique_object)

    try:
        left, right = decode(a), decode(b)
        difference = field_difference(left, right)
        if difference:
            key = 'raw_index' if tag == b'QA_R200_APPLIED' else 'tick'
            if isinstance(left, dict) and isinstance(right, dict):
                index = str(left.get(key))
                if index.isascii() and index.isdecimal() and index == str(right.get(key)):
                    return f'{key}={index} field {difference}'
            return 'field ' + difference
    except (ValueError, RecursionError):
        pass
    # Byte equality is mandatory even for equal JSON values or unparsed payloads.
    offset = next(i for i, (x, y) in enumerate(zip_longest(a, b)) if x != y)
    return f'payload byte {offset + 1} {a[offset:offset+1]!r} -> {b[offset:offset+1]!r}'


def first_observation_difference(before, after):
    def observations(stream):
        for line, row in enumerate(stream, 1):
            tag, _, raw = row.partition(b' ')
            if tag in RECORDS:
                yield line, tag, raw

    def location(item):
        return 'EOF' if item is None else f'line {item[0]} {item[1].decode()}'

    with open_trace(before) as left, open_trace(after) as right:
        for index, (a, b) in enumerate(zip_longest(observations(left), observations(right)), 1):
            if a and b and a[1:] == b[1:]:
                continue
            where = f'observation #{index}, before {location(a)}, after {location(b)}'
            if not a or not b:
                return where + ', unmatched record'
            if a[1] != b[1]:
                return where + ', record type differs'
            return where + ', ' + observation_detail(a[1], a[2], b[2])
    return 'difference no longer present on reread'


def compare_traces(before_trace, after_trace, *, paths=None):
    """Only reread source paths on a refused comparison, to locate the mismatch."""
    counts, sha, left = before_trace
    other, sha2, right = after_trace
    if counts != other or sha != sha2:
        message = 'ordered observations differ, timing comparison refused'
        if paths is not None:
            try:
                message += ': ' + first_observation_difference(*paths)
            except (OSError, EOFError, zlib.error) as error:
                message += ': cannot reread observations: ' + str(error)
        raise ValueError(message)
    result = dict(records=counts, ordered_sha256=sha, before=left, after=right,
                seconds_saved={k: round(left[k] - right[k], 6) for k in left if k in right},
                scope='Wall times include scheduling. Observation and movie waits are subsets of residual time. '
                      'Check source, input provenance and load separately.')
    return result


def compare(before, after, actor_phases_mode=False):
    left_records, right_records = ([], []) if actor_phases_mode else (None, None)
    result = compare_traces(read_trace(before, left_records), read_trace(after, right_records),
                            paths=(before, after))
    if actor_phases_mode:
        summary, stages = actor_phases(left_records)
        other_summary, other_stages = actor_phases(right_records)
        require(summary == other_summary, 'actor phase summaries differ')
        require(stages.keys() == other_stages.keys(), 'actor phase bucket sets differ')
        compared = []
        for key in sorted(stages):
            a, b = stages[key], other_stages[key]
            require(all(a[field] == b[field] for field in ('calls', 'returned', 'failed')),
                    'actor phase call/return/failure counts differ: ' + '/'.join(key))
            compared.append(dict(scene=key[0], entry=key[1], before=a, after=b,
                                 seconds_saved={field: round(a[field] - b[field], 9)
                                                for field in ('self_seconds', 'inclusive_seconds')}))
        result['actor_phases'] = dict(summary=summary, stages=compared,
            scope='All observed buckets are compared; missing categories are refused. '
                  'Self excludes nested measured functions; inclusive parents and children must not be added. '
                  'Schema1 cannot prove unreported zero buckets. Whole replay wall times remain above.')
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('before', type=Path, help='baseline stderr.log or .log.gz')
    parser.add_argument('after', type=Path, help='candidate stderr.log or .log.gz')
    parser.add_argument('--actor-phases', action='store_true',
                        help='require complete matching actor phase evidence, after all ordered observations match')
    args = parser.parse_args()
    try:
        print(json.dumps(compare(args.before, args.after, args.actor_phases), indent=2))
    except (OSError, EOFError, zlib.error, KeyError, TypeError, ValueError) as error:
        parser.exit(1, str(error) + '\n')
