"""Compare authenticated CPU replay branches with bounded, single-pass log reads.

This observes recorded samples, not causation, kills, or an exit condition.
"""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import time


def sibling(name):
    spec = importlib.util.spec_from_file_location(name.replace('-', '_'), Path(__file__).with_name(name + '.py'))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


PREFIX = sibling('watch-replay-prefix')
ROOM = sibling('r102_room_observation')
ENEMY = sibling('enemy_observation')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def decode(text):
    return json.loads(text, object_pairs_hook=PREFIX.CORE.unique_object,
                      parse_constant=PREFIX.CORE.invalid_constant)


def load(path):
    return decode(path.read_text(encoding='utf-8-sig'))


def canonical(value):
    return json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False).encode()


def difference(a, b):
    if type(a) is not type(b):
        return {'field': '', 'left': a, 'right': b}
    if isinstance(a, dict):
        for key in sorted(set(a) | set(b)):
            if key not in a or key not in b:
                return {'field': key, 'left': a.get(key), 'right': b.get(key), 'missing': True}
            found = difference(a[key], b[key])
            if found:
                found['field'] = str(key) + ('.' + found['field'] if found['field'] else '')
                return found
    elif isinstance(a, list):
        if len(a) != len(b):
            return {'field': 'length', 'left': len(a), 'right': len(b)}
        for index, (x, y) in enumerate(zip(a, b)):
            found = difference(x, y)
            if found:
                found['field'] = str(index) + ('.' + found['field'] if found['field'] else '')
                return found
    elif a != b:
        return {'field': '', 'left': a, 'right': b}
    return None


class Case:
    def __init__(self, path):
        self.path = Path(path)
        self.proof = load(self.path / 'verification.json')
        self.launch = load(self.path / 'launch.json')
        comparison_path = self.path / 'comparison.json'
        comparison_bytes = comparison_path.read_bytes()
        self.comparison = decode(comparison_bytes.decode('utf-8-sig'))
        p, c, launch = self.proof, self.comparison, self.launch
        require(p['status'] == 'verified-prefix', 'requires standard verified-prefix CPU case')
        require(hashlib.sha256(comparison_bytes).hexdigest() == p['comparison_sha256'], 'comparison hash differs')
        n = p['through_tick']
        require(type(n) is int and n > 0, 'invalid common-prefix tick')
        require(c['status'] == 'matched' and c['from_tick'] == 1 and c['through_tick'] == n and
                c['raw_from_index'] == 0 and c['raw_through_index'] == n - 1 and
                c['matched'] == p['compared'] == {'raw': n, 'state': n} and
                c['selected_fields'] == 'all JSON fields' and c['explicitly_ignored_fields'] == [],
                'comparison does not certify the complete prefix')
        require(c['baseline_sha256'] == launch['baseline_sha256'] and launch['through_tick'] == n,
                'baseline/prefix receipt differs')
        require(type(p['exit']) is int and p['exit'] in (0, 3, 4), 'unsupported CPU terminal exit')
        require(c['buffered_unconsumed_bytes'] == 0 and c['child_exit'] == p['exit'] and
                c['owned_child']['returncode'] == p['exit'] and not c['owned_child']['stopped_by_runner'] and
                p['host_cleanup'] == {'status': 'complete'}, 'incomplete child/cleanup receipt')
        self.enemy_request = launch.get('enemy_observation_requested')
        if self.enemy_request is not None:
            request = self.enemy_request
            require(type(request) is dict, 'invalid enemy observation request')
            validated = ENEMY.prepare([request['first_tick'], request['last_tick']], request['last_tick'], [])
            require(validated == request, 'nonstandard enemy observation request')
        require(type(p['applied_samples']) is int and p['applied_samples'] >= n, 'invalid applied sample count')
        request = launch.get('r102_room_observation_requested')
        self.room = ROOM.Observer(**({'first': request['first_tick'], 'last': request['last_tick']} if request else {}))
        self.prefix = hashlib.sha256()
        self.bytes_read = 0
        self.terminal = None

    def frames(self):
        p, c = self.proof, self.comparison
        order = PREFIX.PairOrder()
        trace = hashlib.sha256()
        tick = cleanup = enemy_count = resource_count = resource_known = zero = 0
        first_zero = last_zero = None
        pending, roster, room_row = {}, None, None
        observed = 0
        sample = None
        tape_path = Path(self.launch['argv'][self.launch['argv'].index('--raw-r200-tape') + 1])
        tape_hash = hashlib.sha256()
        tape_index = 0
        with tape_path.open('rb') as tape, (self.path / 'stderr.log').open('rb') as stream:
            for raw in stream:
                self.bytes_read += len(raw)
                trace.update(raw)
                require(raw.endswith(b'\n'), 'incomplete log line')
                line = raw.decode('utf-8').rstrip('\r\n')
                if line.startswith('QA_R200_APPLIED '):
                    require(cleanup == 0, 'samples after host cleanup')
                    require(self.terminal is None or self.terminal['phase'] == 0, 'samples after partial terminal')
                    current, sample = PREFIX.raw_record(line)
                    require(current == tick + 1, 'raw gap/duplicate/reversal')
                    order.accept('raw', current)
                    tape_raw = tape.readline()
                    tape_hash.update(tape_raw)
                    require(tape_raw.endswith(b'\n'), 'missing/partial tape sample')
                    tape_tick, tape_sample = PREFIX.raw_record('QA_R200_APPLIED ' + tape_raw.decode().strip())
                    require((tape_tick, tape_sample) == (current, sample), 'applied control differs from pinned tape')
                    tape_index += 1
                elif line.startswith('NATIVE_ENEMY_STATE '):
                    require(self.enemy_request is not None and roster is None, 'unexpected enemy row/order')
                    row = decode(line.split(' ', 1)[1])
                    for name in ('tick', 'room_epoch'):
                        ENEMY._number(row[name], 64)
                    for name in ('room', 'handle', 'kind', 'dependency', 'stamp', 'hp', 'yaw_bits', 'actor_flags', 'cooldown_bits'):
                        ENEMY._number(row[name], 32)
                    for name in ('state', 'position_bits'):
                        require(type(row[name]) is list and len(row[name]) == 3, 'invalid enemy vector')
                        for value in row[name]:
                            ENEMY._number(value, 8 if name == 'state' else 32)
                    require(row['handle'] not in pending, 'duplicate enemy identity')
                    pending[row['handle']] = row
                elif line.startswith('NATIVE_ENEMY_ROSTER '):
                    require(self.enemy_request is not None and roster is None, 'unexpected/duplicate roster')
                    roster = decode(line.split(' ', 1)[1])
                    for name in ('tick', 'room_epoch', 'count'):
                        ENEMY._number(roster[name], 64)
                    for name in ('room', 'status', 'player_yaw_bits'):
                        ENEMY._number(roster[name], 32)
                    require(roster['tick'] == self.enemy_request['first_tick'] + observed and
                            roster['tick'] <= self.enemy_request['last_tick'] and roster['status'] == 0,
                            'enemy observation gap/order/status')
                    require(roster['count'] == len(pending), 'incomplete enemy roster')
                    for row in pending.values():
                        require(all(row[k] == roster[k] for k in ('tick', 'room', 'room_epoch')), 'enemy context differs')
                    if 'resources' in roster:
                        resource_count += 1
                        resource_known += ENEMY._resources(roster['resources'])
                    if roster['room_epoch'] == 0:
                        zero += 1
                        first_zero = roster['tick'] if first_zero is None else first_zero
                        last_zero = roster['tick']
                    observed += 1
                    enemy_count += len(pending)
                elif line.startswith(ROOM.TAG):
                    require(self.room.enabled, 'unexpected room observation')
                    room_row = decode(line[len(ROOM.TAG):])
                if line.startswith(ROOM.TAG) or line.startswith('QA_NATIVE_STATE '):
                    self.room.feed(line)
                if line.startswith('QA_NATIVE_STATE '):
                    state = PREFIX.state_record(line)
                    tick += 1
                    require(state['tick'] == tick, 'state gap/duplicate/reversal')
                    order.accept('state', tick)
                    require(type(state['phase']) is int and state['phase'] in (0, 1) and
                            isinstance(state['frontier'], str) and re.fullmatch('[0-9a-fA-F]{8}', state['frontier']) and
                            (state['phase'] != 0 or int(state['frontier'], 16) == 0), 'invalid phase/frontier')
                    for field in ('room', 'state', 'scene'):
                        ENEMY._number(state[field], 32)
                    for field, length in (('rng', 2), ('player', 6), ('xyz', 3), ('title', 6), ('card', 5), ('input', 8)):
                        require(type(state[field]) is list and len(state[field]) == length, 'invalid native vector: ' + field)
                        for index, value in enumerate(state[field]):
                            if field == 'input' and index >= 4:
                                require(type(value) is int and -32768 <= value <= 32767, 'invalid native input axis')
                            else:
                                ENEMY._number(value, 32)
                    if self.enemy_request:
                        requested = self.enemy_request['first_tick'] <= tick <= self.enemy_request['last_tick']
                        require(bool(roster) == requested, 'missing enemy observation')
                        if roster:
                            require(roster['tick'] == tick and roster['room'] == state['room'], 'roster/state context differs')
                    if tick <= p['through_tick']:
                        require(state['phase'] == 0, 'partial common prefix')
                        self.prefix.update(canonical([sample, state]) + b'\n')
                    self.terminal = state
                    yield sample, state, roster, pending, room_row
                    pending, roster, room_row = {}, None, None
                if line == 'CPU replay host cleanup complete':
                    require(self.terminal is not None and order.pending is None, 'cleanup before complete raw/state pair')
                    cleanup += 1
            for raw in tape:
                tape_hash.update(raw)
                require(raw.endswith(b'\n'), 'partial remaining tape sample')
                index, _ = PREFIX.raw_record('QA_R200_APPLIED ' + raw.decode().strip())
                tape_index += 1
                require(index == tape_index, 'remaining tape gap/duplicate/reversal')
        require(tape_hash.hexdigest() == self.launch['tape_sha256'], 'tape hash differs')
        require(not pending and roster is None and order.pending is None and cleanup == 1,
                'unpaired frame/observation or missing cleanup')
        require(tick == p['applied_samples'] and tick >= p['through_tick'] and self.terminal == p['terminal'], 'terminal differs')
        require(trace.hexdigest() == p['trace_sha256'] == c['consumed_prefix_sha256'] and
                self.bytes_read == c['consumed_complete_bytes'], 'trace hash/complete-byte receipt differs')
        require(ROOM.finalize(self.room, tick) == ({'r102_room_observation': p['r102_room_observation']} if self.room.enabled else {}), 'room receipt differs')
        if self.enemy_request:
            require(observed == max(0, min(tick, self.enemy_request['last_tick']) - self.enemy_request['first_tick'] + 1), 'enemy coverage differs')
            expected = dict(self.enemy_request, status='verified', observed_ticks=observed, enemy_rows=enemy_count,
                            complete=tick >= self.enemy_request['last_tick'], first_observed=self.enemy_request['first_tick'] if observed else None,
                            last_observed=self.enemy_request['first_tick'] + observed - 1 if observed else None,
                            zero_room_epoch_rosters={'count': zero, 'first_tick': first_zero, 'last_tick': last_zero,
                            'meaning': 'unavailable or unproven room inventory; not proof of an empty world'}, nonzero_room_epoch_ticks=observed-zero)
            if resource_count:
                require(resource_count == observed, 'incomplete resource observations')
                expected['resources'] = dict(rows=resource_count, known=resource_known, unknown=resource_count-resource_known,
                    meaning='Raw scalar samples only; changes do not establish a pickup or its cause')
            require(expected == p['enemy_observation'], 'enemy receipt differs')


def baseline_prefix(path, sha, through):
    trace, prefix = hashlib.sha256(), hashlib.sha256()
    order = PREFIX.PairOrder()
    count = 0
    sample = None
    with path.open('rb') as stream:
        for raw in stream:
            trace.update(raw)
            require(raw.endswith(b'\n'), 'partial baseline line')
            line = raw.decode('utf-8').rstrip('\r\n')
            if count >= through:
                continue
            if line.startswith('QA_R200_APPLIED '):
                tick, sample = PREFIX.raw_record(line)
                require(tick == count + 1, 'baseline raw discontinuity')
                order.accept('raw', tick)
            elif line.startswith('QA_NATIVE_STATE '):
                state = PREFIX.state_record(line)
                count += 1
                require(state['tick'] == count and state['phase'] == 0 and state['frontier'] == '00000000', 'baseline state discontinuity/partial')
                order.accept('state', count)
                prefix.update(canonical([sample, state]) + b'\n')
    require(trace.hexdigest() == sha and count == through and order.pending is None, 'baseline hash/coverage differs')
    return prefix.hexdigest()


def compare(left, right):
    started = time.perf_counter()
    cases = [Case(left), Case(right)]
    a, b = cases
    through = a.proof['through_tick']
    require(through == b.proof['through_tick'], 'common-prefix boundaries differ')
    for key in ('reference_tape_sha256', 'exe_sha256', 'card_before'):
        require(a.launch.get(key) is not None and a.launch[key] == b.launch.get(key), 'different original recording/source pin: ' + key)
    pins = {}
    for case in cases:
        path = (Path(case.launch['reference']) / 'stderr.log').resolve()
        if path not in pins:
            pins[path] = baseline_prefix(path, case.launch['baseline_sha256'], through)
    result = {'status': 'matched-common-prefix', 'common_prefix': [1, through], 'first_differences': {},
              'observation_ranges': {'enemy': [], 'room': []}, 'limits': [
                  'Receipts are local hashes, not signatures. ISO/executable bytes and unsealed stdout are not reauthenticated.',
                  'State comparison covers completed ticks only; terminal partial frames are reported separately.',
                  'Enemy/room differences are observations within corresponding known windows, not causes, kills, or proof of opening a gate.',
                  'No observations outside the reported ranges are compared; a null difference means none found only within those ranges. Unknown/gapped observation ranges cannot establish a global first event difference.',
                  'Native player/xyz are raw snapshot fields; resource ledgers, audio, and arbitrary diagnostic lines are not compared.']}
    iterators = [case.frames() for case in cases]
    current = [next(it, None) for it in iterators]
    compared = completed = 0
    def first(name, tick, x, y):
        if name not in result['first_differences']:
            found = difference(x, y)
            if found:
                result['first_differences'][name] = dict(tick=tick, **found)
    def interval(name, tick):
        intervals = result['observation_ranges'][name]
        if intervals and intervals[-1][1] == tick - 1:
            intervals[-1][1] = tick
        else:
            intervals.append([tick, tick])
    while current[0] is not None or current[1] is not None:
        if all(row is not None for row in current):
            x, y = current
            tick = x[1]['tick']
            require(tick == y[1]['tick'], 'unaligned state ticks')
            compared = tick
            if tick <= through:
                require(x[:2] == y[:2], 'actual common prefix differs at tick ' + str(tick))
            first('controls', tick, x[0], y[0])
            if x[1]['phase'] == y[1]['phase'] == 0:
                completed = tick
                for name, excluded in (('game_state', {'tick', 'input'}), ('other_state', {'tick', 'input', 'player', 'xyz'})):
                    first(name, tick, {k:v for k,v in x[1].items() if k not in excluded}, {k:v for k,v in y[1].items() if k not in excluded})
                for name in ('player', 'xyz', 'input'):
                    first(name, tick, x[1].get(name), y[1].get(name))
                if x[2] and y[2] and x[2]['room_epoch'] and y[2]['room_epoch']:
                    interval('enemy', tick)
                    first('enemy_observation', tick, {'room': x[2]['room'], 'epoch': x[2]['room_epoch'], 'actors': x[3]},
                          {'room': y[2]['room'], 'epoch': y[2]['room_epoch'], 'actors': y[3]})
                    found = result['first_differences'].get('enemy_observation')
                    if found and found['tick'] == tick and found['field'].startswith('actors.'):
                        handle = int(found['field'].split('.')[1])
                        found['actor_identity'] = [{k: rows[handle][k] for k in ('handle', 'stamp', 'kind', 'dependency')}
                                                   if handle in rows else None for rows in (x[3], y[3])]
                if all(row[4] and row[4]['completed'] and row[4]['room_known'] and
                       row[4]['area15_known'] and all(row[4][k] is not None for k in ROOM.OWNER_FIELDS) for row in (x,y)):
                    interval('room', tick)
                    first('room_observation', tick, x[4], y[4])
        current = [next(it, None) if row is not None else None for it, row in zip(iterators, current)]
    for name in ('controls', 'game_state', 'other_state', 'player', 'xyz', 'input', 'enemy_observation', 'room_observation'):
        result['first_differences'].setdefault(name, None)
    require(all(case.prefix.hexdigest() == pins[(Path(case.launch['reference']) / 'stderr.log').resolve()] for case in cases), 'branches do not match pinned original prefix')
    result.update(control_comparison_range=[1, compared], completed_state_comparison_range=[1, completed],
                  cases=[{'path': str(case.path), 'terminal': case.terminal, 'trace_sha256': case.proof['trace_sha256'],
                          'stderr_bytes_read': case.bytes_read, 'baseline_sha256': case.launch['baseline_sha256'],
                          'enemy_request': case.enemy_request, 'room_request': case.room.request} for case in cases], seconds=time.perf_counter()-started)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('left', type=Path)
    parser.add_argument('right', type=Path)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    try:
        result = compare(args.left, args.right)
    except (ValueError, KeyError, TypeError, OSError) as error:
        parser.exit(2, 'comparison rejected: ' + str(error) + '\n')
    text = json.dumps(result, indent=2) + '\n'
    if args.output:
        try:
            with args.output.open('x', encoding='utf-8') as output:
                output.write(text)
        except OSError as error:
            parser.exit(2, 'cannot create fresh comparison report: ' + str(error) + '\n')
    print(text, end='')


if __name__ == '__main__':
    main()
