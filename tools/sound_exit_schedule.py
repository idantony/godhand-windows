"""Record and check the native scene-exit audio waits observed by QA builds."""
import gzip
import hashlib
import json
import zlib
from pathlib import Path


TAG = b'QA_SOUND_EXIT_WAIT'
END = b'QA_SOUND_EXIT_TAPE_END'
ENV = 'GODHAND_QA_SOUND_EXIT_TAPE'
EXTEND = 'GODHAND_QA_SOUND_EXIT_EXTEND'
FIELDS = ('tick', 'epoch', 'room', 'next_room', 'state', 'phase', 'bgm_ready', 'se_nodes', 'exposed_ready')


def _unique(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f'duplicate audio wait field {key}')
        result[key] = value
    return result


def _validate(row):
    if len(row) != len(FIELDS) or any(type(n) is not int or not 0 <= n < 1 << 64 for n in row):
        raise ValueError('audio wait fields must be unsigned integers')
    if (not row[1] or row[2] > 0xffff or row[3] > 0xffff or row[4] > 255 or row[5] > 255
            or row[6] > 1 or row[7] > 0xffffffff or row[8] > 1
            or (row[8] and (not row[6] or row[7]))):
        raise ValueError('invalid audio wait context or release without physical readiness')
    return row


def _lines(path):
    # Keep the live log authoritative. A compact summary omits most wait polls.
    path = Path(path)
    archive = path.with_name('stderr.full.log.gz')
    if path.name == 'stderr.log' and not path.exists() and archive.is_file():
        path = archive
    if path.name != 'stderr.full.log.gz':
        with path.open('rb') as stream:
            yield from stream
        return
    receipt = json.loads(path.with_name('stderr-archive.json').read_bytes(), object_pairs_hook=_unique)
    if (not isinstance(receipt, dict) or type(receipt.get('original_bytes')) is not int
            or receipt['original_bytes'] < 0):
        raise ValueError('invalid archived log length')
    digest, total = hashlib.sha256(), 0
    try:
        with gzip.open(path, 'rb') as stream:
            for line in stream:
                total += len(line)
                if total > receipt['original_bytes']:
                    raise ValueError('archived log exceeds recorded length')
                digest.update(line)
                yield line
    except (EOFError, gzip.BadGzipFile, zlib.error) as error:
        raise ValueError('damaged archived audio log') from error
    if total != receipt['original_bytes'] or digest.hexdigest() != receipt.get('sha256'):
        raise ValueError('archived log does not match its receipt')


def _capture(path):
    rows = []
    end = None
    for number, line in enumerate(_lines(path), 1):
        if line.startswith(b'QA_SOUND_EXIT_TAPE_ERROR'):
            raise ValueError(f'audio exit tape rejected by the host on line {number}')
        if line.startswith(END):
            if end is not None or not line.startswith(END + b' ') or not line.endswith(b'\n'):
                raise ValueError(f'invalid audio exit completion on line {number}')
            end = json.loads(line[len(END) + 1:], object_pairs_hook=_unique)
            required = {'enabled', 'expected', 'matched', 'extra', 'complete', 'extend'}
            if (not isinstance(end, dict) or not required <= end.keys()
                    or any(type(end[key]) is not int or end[key] < 0 for key in required)
                    or end['enabled'] > 1 or end['extend'] > 1 or end['complete'] != 1):
                raise ValueError('incomplete audio exit tape')
            continue
        if not line.startswith(TAG):
            continue
        if end is not None or not line.startswith(TAG + b' ') or not line.endswith(b'\n'):
            raise ValueError(f'malformed audio wait marker on line {number}')
        record = json.loads(line[len(TAG) + 1:], object_pairs_hook=_unique)
        try:
            row = _validate(tuple(record[key] for key in FIELDS))
            raw = record['raw_ready']
        except (KeyError, TypeError) as error:
            raise ValueError(f'incomplete audio wait on line {number}') from error
        if type(raw) is not int or raw != int(bool(row[6]) and row[7] == 0):
            raise ValueError(f'audio device readiness mismatch on line {number}')
        if 'accepted' in record and (type(record['accepted']) is not int or record['accepted'] != 1):
            raise ValueError(f'audio wait rejected on line {number}')
        if rows and (row[0] <= rows[-1][0] or row[1] < rows[-1][1]):
            raise ValueError(f'audio wait tick or epoch out of order on line {number}')
        rows.append(row)
    return rows, end


def records(path):
    return _capture(path)[0]


def visible(rows):
    return [(*row[:6], row[8]) for row in rows]


def _tape(metadata):
    path = Path(metadata['sound_exit_schedule'])
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != metadata['sound_exit_schedule_sha256']:
        raise ValueError('audio exit schedule hash mismatch')
    if not data or not data.endswith(b'\n'):
        raise ValueError('empty or truncated audio exit schedule')
    rows = []
    for line in data.splitlines():
        fields = line.split()
        if any(not token.isdigit() for token in fields):
            raise ValueError('invalid audio exit schedule integers')
        rows.append(_validate(tuple(map(int, fields))))
    return rows


def _compare(expected, actual):
    for i, (left, right) in enumerate(zip(visible(expected), visible(actual)), 1):
        if left != right:
            raise ValueError(f'audio exit poll {i} differs: expected {left}, observed {right}')


def release_schedule(path, sha256):
    """Return the game-visible waits from a hash-verified measured schedule."""
    return visible(_tape(dict(sound_exit_schedule=path, sound_exit_schedule_sha256=sha256)))


def _consumed(end, metadata, count, extra):
    if (end is None or end['enabled'] != 1 or end['expected'] != count or end['matched'] != count
            or end['extra'] != extra or end['extend'] != int(metadata.get('sound_exit_extend', False))):
        raise ValueError('host did not confirm consumption of the pinned audio exit tape')


def _physical(row):
    return dict(bgm_ready=row[6], se_nodes=row[7], raw_ready=int(bool(row[6]) and row[7] == 0))


def _physical_report(expected, observed):
    """Attribute physical differences only after visible prefix/consumption checks."""
    fields = {key: dict(differences=0, first_difference=None) for key in ('bgm_ready', 'se_nodes', 'raw_ready')}
    different_polls = 0
    first = None
    releases = []
    for poll, (left, right) in enumerate(zip(expected, observed), 1):
        before, after = _physical(left), _physical(right)
        context = dict(poll=poll, tick=left[0], epoch=left[1])
        changed = False
        for key in fields:
            if before[key] != after[key]:
                changed = True
                difference = dict(context, expected=before[key], observed=after[key])
                fields[key]['differences'] += 1
                if fields[key]['first_difference'] is None:
                    fields[key]['first_difference'] = difference
        if changed:
            different_polls += 1
            if first is None:
                first = dict(context, expected=before, observed=after)
        if left[8]:
            releases.append(dict(context, expected=before, observed=after,
                                 expected_clear=bool(before['raw_ready']), observed_clear=bool(after['raw_ready'])))
    tail = observed[len(expected):]
    return dict(schema=1, scope='matched-wait-prefix physical observations; not voice identity or playback equivalence',
                matched_prefix=dict(polls=len(expected), different_polls=different_polls,
                    first_difference=first, fields=fields, releases=releases,
                    all_releases_clear=(all(r['expected_clear'] and r['observed_clear'] for r in releases)
                                        if releases else None)),
                unreferenced_tail=dict(polls=len(tail), physically_compared=False,
                    releases=[dict(poll=len(expected)+i, tick=row[0], epoch=row[1],
                                   observed=_physical(row), observed_clear=bool(_physical(row)['raw_ready']))
                              for i, row in enumerate(tail, 1) if row[8]]))


def prepare(reference, destination, launch, environment, *, through_tick=None, extend=True):
    """Pin measured reference polls. Return launch fields for the new process."""
    environment.pop(ENV, None)
    environment.pop(EXTEND, None)
    if through_tick is not None and (type(through_tick) is not int or through_tick < 0):
        raise ValueError('invalid last audio wait tick')
    observed, end = _capture(reference / 'stderr.log')
    if 'sound_exit_schedule' in launch or 'sound_exit_schedule_sha256' in launch:
        old = _tape(launch)
        _compare(old, observed)
        if len(observed) < len(old) or (not launch.get('sound_exit_extend') and len(observed) != len(old)):
            raise ValueError('reference did not reproduce its pinned audio wait count')
        _consumed(end, launch, len(old), len(observed) - len(old))
    if through_tick is not None:
        # The host polls before incrementing ticks. WAIT N belongs to
        # completed state N+1, including on the first tick of an epoch.
        observed = [row for row in observed if row[0] < through_tick]
    if not observed:
        return {}
    data = ''.join(' '.join(map(str, row)) + '\n' for row in observed).encode('ascii')
    path = (destination / 'sound-exit-waits.txt').resolve()
    with path.open('xb') as output:
        output.write(data)
    environment[ENV] = str(path)
    if extend:
        environment[EXTEND] = '1'
    return dict(sound_exit_schedule=str(path), sound_exit_schedule_sha256=hashlib.sha256(data).hexdigest(),
                sound_exit_extend=extend, sound_exit_polls=len(observed))


def verify(destination, metadata, *, complete):
    """Verify every planned poll; label new polls observed beyond a pinned prefix."""
    observed, end = _capture(destination / 'stderr.log')
    if 'sound_exit_schedule' not in metadata:
        if 'sound_exit_schedule_sha256' in metadata:
            raise ValueError('missing pinned audio exit schedule')
        return {'sound_exit_waits': {'status': 'observed', 'observed': len(observed)}} if observed else {}
    expected = _tape(metadata)
    _compare(expected, observed)
    if len(observed) < len(expected) or (complete and len(observed) != len(expected)):
        raise ValueError(f'audio exit poll count: expected {len(expected)}, observed {len(observed)}')
    extra = len(observed) - len(expected)
    _consumed(end, metadata, len(expected), extra)
    return {'sound_exit_waits': {'status': 'extended' if extra else 'matched',
                                 'matched': len(expected), 'extra': extra, 'observed': len(observed)},
            'sound_exit_physical': _physical_report(expected, observed)}
