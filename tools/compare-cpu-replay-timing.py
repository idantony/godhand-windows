"""Compare two completed CPU traces with the same observed gameplay."""
import argparse
from collections import Counter
import hashlib
import json
import math
from pathlib import Path

RECORDS = set(b"""QA_NATIVE_STATE QA_R100_PAD_STATE QA_R200_APPLIED QA_REPLAY_RESOURCES
NATIVE_ENEMY_STATE NATIVE_ENEMY_ROSTER QA_R102_ROOM_POST QA_R100_GATE QA_R100_RESOURCES
QA_R100_STARTUP_MT QA_MOVIE0_READ_POLLS QA_SOUND_EXIT_WAIT QA_SOUND_EXIT_TAPE_END""".split())
LOOP = ('replay_seconds', 'host_tick_seconds', 'snapshot_seconds', 'input_observer_trace_wait_seconds')
DETAIL = ('post_snapshot_seconds', 'movie_sleep_seconds')


def require(value, message):
    if not value:
        raise ValueError(message)


def read_trace(path):
    """The selected gameplay hash excludes timing, allocator addresses and process IDs."""
    counts = Counter()
    digest = hashlib.sha256()
    timing = {}
    cleanup = False
    with path.open('rb') as stream:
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
    require(cleanup and LOOP[0] in timing and timing[LOOP[0]] > 0, 'unfinished CPU trace')
    require(abs(sum(timing[k] for k in LOOP[1:]) - timing[LOOP[0]]) < 1e-6, 'inconsistent loop total')
    require(sum(timing.get(k, 0) for k in DETAIL) <= timing[LOOP[-1]] + 1e-6, 'observation exceeds residual')
    require(counts['QA_R100_PAD_STATE'] or counts['QA_R200_APPLIED'], 'missing controls')
    require(counts['QA_SOUND_EXIT_TAPE_END'] == counts['QA_MOVIE0_READ_POLLS'] == 1,
            'missing or duplicate media recording')
    return counts, digest.hexdigest(), timing


def compare(before, after):
    counts, sha, left = read_trace(before)
    other, sha2, right = read_trace(after)
    require(counts == other and sha == sha2, 'ordered observations differ, timing comparison refused')
    return dict(records=counts, ordered_sha256=sha, before=left, after=right,
                seconds_saved={k: round(left[k] - right[k], 6) for k in left if k in right},
                scope='Wall times include scheduling. Observation and movie waits are subsets of residual time. '
                      'Check source, input provenance and load separately.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('before', type=Path, help='baseline stderr.log')
    parser.add_argument('after', type=Path, help='candidate stderr.log')
    args = parser.parse_args()
    try:
        print(json.dumps(compare(args.before, args.after), indent=2))
    except (OSError, KeyError, TypeError, ValueError) as error:
        parser.exit(1, str(error) + '\n')
