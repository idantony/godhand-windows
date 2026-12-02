"""Explicitly borrow measured title-exit waits from an identical R100 startup.

This validates a shared startup prefix, not the donor's later gameplay or the
old recording's audio device. No derived or fabricated device observations.
"""
import hashlib
import importlib.util
import json
from pathlib import Path

SPEC = importlib.util.spec_from_file_location(
    'r100_donor_sound_exit', Path(__file__).with_name('sound_exit_schedule.py'))
sound = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(sound)

STARTUP = b'QA_R100_STARTUP_MT '
MOVIE = b'QA_MOVIE0_READ_POLLS '
FIELDS = {'tick', 'room', 'main', 'title_move', 'movie_frames', 'movie_complete',
          'event', 'event_state', 'cut', 'cut_frame_bits', 'scene', 'move',
          'rng_index', 'rng_block_word'}


def _hash(data):
    return hashlib.sha256(data).hexdigest()


def _canonical(value):
    return json.dumps(value, sort_keys=True, separators=(',', ':')).encode('ascii')


def _json(line, tag):
    if not line.endswith(b'\n'):
        raise ValueError('incomplete R100 donor observation')
    return json.loads(line[len(tag):], object_pairs_hook=sound._unique)


def _startup(data):
    rows = []
    for line in data.splitlines(keepends=True):
        if not line.startswith(STARTUP.rstrip()):
            continue
        if not line.startswith(STARTUP):
            raise ValueError('malformed startup observation')
        row = _json(line, STARTUP)
        if (not isinstance(row, dict) or set(row) != FIELDS or
                any(type(value) is not int for value in row.values()) or
                row['tick'] != len(rows)):
            raise ValueError('startup observations must contain every field and tick from zero')
        rows.append(row)
        if row['room'] != 0x20:
            if row['room'] != 0x100 or row['main'] != 3:
                raise ValueError('startup did not hand directly from title to R100 Main3')
            break
    if not rows or rows[-1]['room'] != 0x100:
        raise ValueError('missing first R100 startup handoff')
    first = rows[0]
    if (first['main'] != 0 or first['scene'] or first['move'] or
            first['title_move'] or first['movie_frames'] or first['movie_complete']):
        raise ValueError('startup is not an initial title observation')
    exits = [row['tick'] for row in rows[:-1] if row['main'] == 5]
    if not exits or exits != list(range(exits[0], rows[-1]['tick'])):
        raise ValueError('missing or discontinuous initial title exit')
    return rows, exits[0]


def _movie(data):
    lines = [line for line in data.splitlines(keepends=True) if line.startswith(MOVIE.rstrip())]
    if len(lines) != 1 or not lines[0].startswith(MOVIE):
        raise ValueError('expected exactly one complete Movie0 read trace')
    polls = _json(lines[0], MOVIE)
    if (not isinstance(polls, list) or len(polls) != 91 or
            any(type(n) is not int for n in polls) or polls[0] != 0 or polls[-1] > 600 or
            any(a >= b for a, b in zip(polls, polls[1:]))):
        raise ValueError('invalid completed Movie0 read trace')
    return polls


def validate_donor(reference: Path, donor: Path) -> dict:
    """Return a donor and completed-state cutoff for sound_exit_schedule.prepare.

    The caller supplies the donor's launch metadata to prepare, passes the
    returned through_tick without offsetting it, and records provenance in its
    new launch. Only measured waits before the first R100 handoff are borrowed.
    """
    reference, donor = Path(reference).resolve(), Path(donor).resolve()
    paths = [reference / 'stderr.log', donor / 'stderr.log']
    data = [path.read_bytes() for path in paths]
    original, exit_tick = _startup(data[0])
    measured, donor_exit = _startup(data[1])
    if original != measured or exit_tick != donor_exit:
        raise ValueError('R100 donor startup prefix differs, including its handoff boundary')
    polls = _movie(data[0])
    if polls != _movie(data[1]):
        raise ValueError('R100 donor Movie0 read polls differ')
    boundary = original[-1]['tick']
    waits = [row for row in sound.records(paths[1]) if row[0] < boundary]
    if not waits:
        raise ValueError('donor has no measured title-exit waits')
    epoch = waits[0][1]
    if (not epoch or waits[0][0] != exit_tick + 2 or
            any(row[2:6] != (0x20, 0x100, 5, 2) or row[1] != epoch or
                         row[0] < exit_tick for row in waits) or
            [row[0] for row in waits] != list(range(waits[0][0], waits[-1][0] + 1)) or
            [row[8] for row in waits] != [0] * (len(waits) - 1) + [1]):
        raise ValueError('donor wait prefix is not one complete measured title-to-R100 exit')
    # This binds the measured release to the observed boundary; it does not
    # derive missing polls or any physical readiness values from that boundary.
    if waits[-1][0] + 4 != boundary:
        raise ValueError('donor measured release does not match its R100 handoff')
    old_waits = [row for row in sound.records(paths[0]) if row[0] < boundary]
    if old_waits and sound.visible(old_waits) != sound.visible(waits):
        raise ValueError('reference already records a different visible audio exit')
    if any(path.read_bytes() != value for path, value in zip(paths, data)):
        raise ValueError('R100 donor inputs changed during validation')
    tape = ''.join(' '.join(map(str, row)) + '\n' for row in waits).encode('ascii')
    return dict(reference=str(donor), through_tick=boundary, provenance=dict(
        method='measured-donor-identical-startup-prefix',
        original_reference=str(reference), donor_reference=str(donor),
        original_trace_sha256=_hash(data[0]), donor_trace_sha256=_hash(data[1]),
        startup_prefix_sha256=_hash(_canonical(original)), startup_samples=len(original),
        movie0_polls_sha256=_hash(''.join(f'{n}\n' for n in polls).encode('ascii')),
        measured_waits_sha256=_hash(tape), measured_waits=len(waits),
        first_wait_tick=waits[0][0], last_wait_tick=waits[-1][0],
        handoff_tick=boundary, original_audio_device_observed=bool(old_waits)))
