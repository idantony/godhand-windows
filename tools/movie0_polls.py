"""Read the first movie's measured frame and end-of-stream polls from a QA log."""
import json


def recorded_movie_polls(trace, *, required=True, verify_fast=None):
    prefix = b'QA_MOVIE0_READ_POLLS '
    skipped = []
    records = []
    with trace.open('rb') as stream:
        for line in stream:
            if line.startswith(prefix):
                records.append(json.loads(line[len(prefix):]))
            elif verify_fast is not None and line.startswith(b'QA_CPU_FAST_MOVIE_POLLS '):
                skipped.append(line.removeprefix(b'QA_CPU_FAST_MOVIE_POLLS ').strip())
    if verify_fast is False and skipped:
        raise ValueError('unexpected fast Movie0 acknowledgment')
    if not records and not required and not verify_fast:
        return None
    if len(records) != 1:
        raise ValueError('expected one completed Movie0 read trace for movie timing replay')
    polls = records[0]
    if (not isinstance(polls, list) or len(polls) != 91 or any(type(n) is not int for n in polls)
            or polls[0] != 0 or polls[-1] > 600 or any(a >= b for a, b in zip(polls, polls[1:]))):
        raise ValueError('Movie0 read trace is outside the QA decoder schedule')
    # First frame at poll zero. Every poll before EOF omits one pacing sleep.
    if verify_fast and skipped != [str(polls[-1]).encode('ascii')]:
        raise ValueError('fast Movie0 sleep count does not match the EOF poll')
    return ''.join(f'{n}\n' for n in polls).encode('ascii')
