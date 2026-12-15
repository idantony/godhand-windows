"""Read the first movie's measured frame and end-of-stream polls from a QA log."""
import json


def recorded_movie_polls(trace, *, required=True, verify_fast=None):
    prefix = b'QA_MOVIE0_READ_POLLS '
    skipped = []
    observations = []
    records = []
    with trace.open('rb') as stream:
        for line in stream:
            if line.startswith(prefix):
                records.append(json.loads(line[len(prefix):]))
            elif verify_fast is not None and line.startswith(b'QA_CPU_FAST_MOVIE_POLLS'):
                if not line.startswith(b'QA_CPU_FAST_MOVIE_POLLS ') or not line.endswith(b'\n'):
                    raise ValueError('invalid fast Movie0 acknowledgment')
                skipped.append(line.removeprefix(b'QA_CPU_FAST_MOVIE_POLLS ').strip())
            elif verify_fast and line.startswith(b'QA_CPU_OBSERVATION_TIMING '):
                observations.append(json.loads(line.partition(b' ')[2]))
            elif verify_fast and line.startswith((b'QA_CPU_WINDOW_CADENCE', b'QA_DISPLAY_REFRESH_')):
                raise ValueError('fast Movie0 polls exclude window cadence and display refresh')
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
    if verify_fast:
        # The CPU loop independently times and counts actual sleeps. A claimed
        # omission alone cannot authenticate a trace from a paced executable.
        t = observations[0] if len(observations) == 1 else None
        if (not isinstance(t, dict) or type(t.get('schema')) is not int or t['schema'] != 1 or
                type(t.get('movie_sleeps')) is not int or t['movie_sleeps'] != 0 or
                type(t.get('movie_sleep_seconds')) not in (int, float) or t['movie_sleep_seconds'] != 0):
            raise ValueError('fast Movie0 requires one CPU timing report with zero movie sleeps')
    return ''.join(f'{n}\n' for n in polls).encode('ascii')


def fast_movie_request(launch, verification):
    requested = launch.get('fast_movie_polls_requested', False)
    timing = verification.get('movie_read_timing')
    if type(requested) is not bool or requested != (isinstance(timing, dict) and 'skipped_sleeps' in timing):
        raise ValueError('fast Movie0 request differs from verification')
    if requested:
        command = launch.get('argv', launch.get('command'))
        if (not isinstance(command, list) or len(command) < 7 or command[5] != '--raw-r200-tape' or
                '--qa-refresh-native' in command or '--qa-refresh-recorded' in command or
                not launch.get('movie_poll_schedule') or type(timing['skipped_sleeps']) is not int or
                any(key in launch for key in ('window_cadence_requested', 'window_cadence_from_tick_requested',
                                              'window_cadence_through_tick_requested', 'display_refresh')) or
                any(key in verification for key in ('window_cadence', 'window_cadence_tail',
                                                   'window_cadence_range', 'display_refresh'))):
            raise ValueError('inconsistent fast Movie0 schedule or pacing settings')
    return requested
