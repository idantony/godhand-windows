"""Read the first movie's measured frame and end-of-stream polls from a QA log."""
import json


def recorded_movie_polls(trace, *, required=True):
    prefix = b'QA_MOVIE0_READ_POLLS '
    with trace.open('rb') as stream:
        records = [json.loads(line[len(prefix):]) for line in stream if line.startswith(prefix)]
    if not records and not required:
        return None
    if len(records) != 1:
        raise ValueError('expected one completed Movie0 read trace for movie timing replay')
    polls = records[0]
    if (not isinstance(polls, list) or len(polls) != 91 or any(type(n) is not int for n in polls)
            or polls[0] != 0 or polls[-1] > 600 or any(a >= b for a, b in zip(polls, polls[1:]))):
        raise ValueError('Movie0 read trace is outside the QA decoder schedule')
    return ''.join(f'{n}\n' for n in polls).encode('ascii')
