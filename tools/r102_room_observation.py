"""Strict optional R102 post-scheduler trace validation; no game mutations."""
import json

TAG = 'QA_R102_ROOM_POST '
OWNER_FIELDS = ('epoch', 'defeats', 'dead2', 'dead16', 'door_bit29')
FIELDS = ('tick', 'room', 'completed', 'room_known') + OWNER_FIELDS + ('area15_known', 'area15_inside')


def _integer(value):
    return type(value) is int and value >= 0


def _require(condition, message):
    if not condition:
        raise ValueError('R102 room observation: ' + message)


class Observer:
    def __init__(self, first=None, last=None, cap=None):
        self.enabled = first is not None
        self.first, self.last, self.cap = first, last, cap
        self.request = None if first is None else {'first_tick': first, 'last_tick': last}
        if self.enabled:
            _require(_integer(first) and first >= 1 and _integer(last) and first <= last, 'invalid closed interval')
        _require(cap is None or (_integer(cap) and cap >= 1), 'invalid cap')
        self.pending = None
        self.count = 0
        self.first_row = self.last_row = None
        self.change_ticks = 0
        self.change_counts = {field: 0 for field in FIELDS if field != 'tick'}
        self.unknown = {field: 0 for field in OWNER_FIELDS + ('area15_inside',)}
        self.last_state_tick = None

    def feed(self, line):
        if not self.enabled:
            return
        if line.startswith(TAG):
            _require(self.pending is None, 'observation lacks following native state')
            row = json.loads(line[len(TAG):])
            _require(isinstance(row, dict) and set(row) == set(FIELDS), 'wrong field set')
            _require(_integer(row['tick']) and row['tick'] < 2**64 and _integer(row['room']) and row['room'] < 2**32, 'invalid tick/room')
            for field in ('completed', 'room_known', 'area15_known'):
                _require(type(row[field]) is bool, field + ' must be JSON boolean')
            _require(self.first <= row['tick'] <= self.last, 'row outside requested interval')
            expected = self.first + self.count
            _require(row['tick'] == expected, 'gap/duplicate/offset: expected tick %d' % expected)
            _require(not row['room_known'] or (row['completed'] and row['room'] == 0x102), 'known owner on partial/non-R102 tick')
            known = row['room_known']
            for field in OWNER_FIELDS:
                value = row[field]
                if not known:
                    _require(value is None, field + ' must be null without completed R102 owner')
                elif field in ('dead2', 'dead16'):
                    _require(value is None or type(value) is bool, field + ' must be boolean or null')
                elif field in ('epoch', 'defeats'):
                    _require(_integer(value) and (field != 'epoch' or value > 0), field + ' invalid integer/zero known epoch')
                else:
                    _require(type(value) is bool, field + ' must be JSON boolean')
            _require(not row['area15_known'] or (row['room_known'] and row['room'] == 0x102), 'area known on partial/non-R102 tick')
            _require(type(row['area15_inside']) is bool if row['area15_known'] else row['area15_inside'] is None,
                     'area15_inside must follow independent area15_known')
            self.pending = row
        elif line.startswith('QA_NATIVE_STATE '):
            state = json.loads(line[len('QA_NATIVE_STATE '):])
            tick = state['tick']
            _require(_integer(tick) and tick < 2**64 and _integer(state['room']) and state['room'] < 2**32 and type(state['phase']) is int and state['phase'] >= 0, 'invalid native state')
            _require(self.last_state_tick is None or tick > self.last_state_tick, 'duplicate/reversed native state')
            if self.pending is not None:
                row = self.pending
                _require(tick == row['tick'] and state['room'] == row['room'], 'native state tick/room mismatch')
                frontier = state['frontier']
                _require((isinstance(frontier, str) and len(frontier) == 8 and all(c in '0123456789abcdefABCDEF' for c in frontier)) or
                         (type(frontier) is int and 0 <= frontier < 2**32), 'invalid native frontier')
                zero = int(frontier, 16) == 0 if isinstance(frontier, str) else frontier == 0
                _require(row['completed'] == (state['phase'] == 0 and zero), 'completed disagrees with phase/frontier')
                self.count += 1
                if self.first_row is None:
                    self.first_row = row
                if self.last_row is not None:
                    changed = False
                    for field in self.change_counts:
                        if row[field] != self.last_row[field]:
                            self.change_counts[field] += 1
                            changed = True
                    self.change_ticks += int(changed)
                for field in self.unknown:
                    self.unknown[field] += int(row[field] is None)
                self.last_row = row
                self.pending = None
            elif self.first <= tick <= self.last:
                _require(False, 'native state lacks preceding room observation at tick %d' % tick)
            self.last_state_tick = tick


def prepare(request, limit, command):
    if request is None:
        return Observer()
    _require(isinstance(request, (tuple, list)) and len(request) == 2, 'expected FIRST LAST')
    first, last = request
    _require(_integer(limit) and limit >= 1 and _integer(first) and _integer(last) and
             1 <= first <= last <= limit and last < 2**64, 'interval outside replay limit')
    command.extend(['--observe-r102-room', str(first), str(last)])
    return Observer(first, last, limit)


def finalize(observer, terminal_tick=None):
    if not observer.enabled:
        return {}
    _require(observer.pending is None, 'unpaired final observation')
    terminal = observer.last_state_tick if terminal_tick is None else terminal_tick
    _require(_integer(terminal), 'missing terminal tick')
    limits = [observer.last, terminal]
    if observer.cap is not None:
        limits.append(observer.cap)
    end = min(limits)
    expected = max(0, end - observer.first + 1)
    _require(terminal == observer.last_state_tick, 'terminal tick disagrees with final native state')
    _require(observer.cap is None or terminal <= observer.cap, 'terminal exceeds replay limit')
    _require(observer.count == expected, 'expected %d rows through tick %d, got %d' % (expected, end, observer.count))
    return {'r102_room_observation': {'enabled': True, 'requested': [observer.first, observer.last], 'count': expected,
            'first': observer.first_row, 'last': observer.last_row,
            'changes': {'ticks': observer.change_ticks, 'fields': observer.change_counts},
            'unknown': observer.unknown.copy()}}
