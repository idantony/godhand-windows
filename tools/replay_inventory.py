"""Summarize completed QA inventory observations; never infer a pickup across gaps."""
import argparse
import importlib.util
import json
from pathlib import Path


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f'duplicate inventory key: {key}')
        result[key] = value
    return result


class InventoryObserver:
    """Feed parsed raw/state lanes and every original line in log order."""
    def __init__(self):
        self.pending = None
        self.last_state = None
        self.states = 0
        self.room_states = 0
        self.count = 0
        self.previous = None
        self.intervals = []
        self.changes = []
        self.eligible = False
        self.game_over_count = 0
        self.game_over_first = self.game_over_last = self.first_retry_ready = None
        self.game_over_changes = []
        self.room_item_loads = []

    def raw(self, tick):
        if type(tick) is not int or self.pending is not None or tick != self.states + 1:
            raise ValueError(f'inventory raw/state sequence at tick {tick}')
        self.pending = tick
        self.eligible = False

    def state(self, row):
        tick = row['tick']
        if type(tick) is not int or self.pending != tick or tick != self.states + 1:
            raise ValueError(f'inventory state lacks completed raw pair at tick {tick}')
        if self.room_item_loads and self.room_item_loads[-1]['tick'] == tick:
            if self.room_item_loads[-1]['room'] != row.get('room'):
                raise ValueError('room item counts disagree with completed room')
        self.pending = None
        self.states += 1
        self.last_state = row
        self.eligible = True
        if 'room' in row and type(row['room']) is not int:
            raise ValueError('expected integer state room')
        if row.get('room') == 0x101:
            self.room_states += 1

    def line(self, line):
        if line.startswith('QA_ROOM_ITEMS '):
            row = json.loads(line.split(' ', 1)[1], object_pairs_hook=unique_object)
            if (self.pending is None or (self.room_item_loads and
                    self.room_item_loads[-1]['tick'] == self.pending)):
                raise ValueError('room item counts lack a unique pending tick')
            if (not isinstance(row, dict) or set(row) != {'room', 'scan_complete', 'by_kind'} or
                    type(row['room']) is not int or not 0x100 <= row['room'] <= 0xffff or
                    row['scan_complete'] is not True or not isinstance(row['by_kind'], list)):
                raise ValueError('invalid room item census')
            last_kind = 0x3bf
            for counts in row['by_kind']:
                if (not isinstance(counts, list) or len(counts) != 4 or
                        any(type(n) is not int or n < 0 for n in counts) or
                        not last_kind < counts[0] < 0x400 or not any(counts[1:])):
                    raise ValueError('invalid per-kind room item counts')
                last_kind = counts[0]
            self.room_item_loads.append(dict(tick=self.pending, room=row['room'], by_kind=row['by_kind']))
            return
        generic = line.startswith('QA_REPLAY_RESOURCES')
        tag = 'QA_REPLAY_RESOURCES' if generic else 'QA_R101_RESOURCES'
        if not line.startswith(tag):
            return
        if not line.startswith(tag + ' '):
            raise ValueError('malformed inventory tag')
        row = json.loads(line.split(' ', 1)[1], object_pairs_hook=unique_object)
        required = {'tick', 'continue_count', 'retry_ready'} if generic else {'tick', 'key_cards'}
        if (not isinstance(row, dict) or not required <= set(row) or
                set(row) - required - ({'key_cards'} if generic else set()) or
                any(type(value) is not int or value < 0 for value in row.values()) or
                row['tick'] < 1 or (generic and row['retry_ready'] not in (0, 1))):
            raise ValueError('invalid inventory schema')
        if (not self.eligible or self.last_state is None or
                row['tick'] != self.last_state['tick']):
            raise ValueError(f'inventory lacks same-tick completed state: {row["tick"]}')
        if 'key_cards' in row and self.last_state.get('room') != 0x101:
            raise ValueError(f'inventory lacks same-tick R101 completed state: {row["tick"]}')
        if generic:
            if (type(self.last_state.get('room')) is not int or
                    type(self.last_state.get('state')) is not int or
                    (row['retry_ready'] and self.last_state['state'] != 4)):
                raise ValueError('invalid game-over observation state')
            current = {key: row[key] for key in ('tick', 'continue_count', 'retry_ready')}
            current.update(room=self.last_state['room'], state=self.last_state['state'])
            previous = self.game_over_last
            if previous is not None and current['tick'] == previous['tick'] + 1:
                if any(current[key] != previous[key] for key in ('continue_count', 'retry_ready')):
                    self.game_over_changes.append({'before': previous, 'after': current})
            if not self.game_over_count:
                self.game_over_first = current
            if current['retry_ready'] and self.first_retry_ready is None:
                self.first_retry_ready = current
            self.game_over_last = current
            self.game_over_count += 1
        self.eligible = False
        if 'key_cards' not in row:
            return
        row = {key: row[key] for key in ('tick', 'key_cards')}
        tick = row['tick']
        if self.previous is not None and tick == self.previous['tick'] + 1:
            self.intervals[-1]['last_tick'] = tick
            self.intervals[-1]['count'] += 1
            if row['key_cards'] != self.previous['key_cards']:
                self.changes.append({'before': self.previous, 'after': row,
                                     'delta': row['key_cards'] - self.previous['key_cards']})
        else:
            self.intervals.append({'first_tick': tick, 'last_tick': tick, 'count': 1})
        if self.count == 0:
            self.first = row
        self.previous = row
        self.count += 1

    def finish(self):
        if self.pending is not None:
            raise ValueError(f'incomplete raw/state pair at tick {self.pending}')
        if not self.states:
            raise ValueError('no completed raw/state samples')
        result = {'status': 'observed' if self.count else 'unknown-no-observer',
                'completed_ticks': self.states, 'r101_state_count': self.room_states,
                'observation_count': self.count,
                'unobserved_r101_ticks': self.room_states - self.count,
                'first': self.first if self.count else None, 'last': self.previous,
                'continuous_intervals': self.intervals, 'adjacent_tick_changes': self.changes}
        if self.game_over_count:
            result['game_over'] = {'observation_count': self.game_over_count,
                                   'unobserved_ticks': self.states - self.game_over_count,
                                   'first': self.game_over_first, 'last': self.game_over_last,
                                   'first_retry_ready': self.first_retry_ready,
                                   'adjacent_tick_changes': self.game_over_changes}
        if self.room_item_loads:
            result['room_item_loads'] = self.room_item_loads
        return result


def summarize(path, parser):
    observer = InventoryObserver()
    with path.open(encoding='utf-8') as stream:
        for number, line in enumerate(stream, 1):
            if not line.endswith('\n'):
                raise ValueError(f'incomplete final line {number}')
            try:
                if line.startswith('QA_R200_APPLIED'):
                    tick, _ = parser.raw_record(line)
                    observer.raw(tick)
                elif line.startswith('QA_NATIVE_STATE'):
                    observer.state(parser.state_record(line))
                observer.line(line)
            except (ValueError, KeyError, TypeError) as error:
                raise ValueError(f'line {number}: {error}') from error
    return observer.finish()


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('log', type=Path)
    cli.add_argument('--output', type=Path)
    args = cli.parse_args()
    if args.output and args.log.is_file() and args.output.exists() and args.output.samefile(args.log):
        cli.error('output identifies the input replay log')
    spec = importlib.util.spec_from_file_location('inventory_trace_parser',
                                                Path(__file__).with_name('watch-replay-prefix.py'))
    parser = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(parser)
    try:
        result = summarize(args.log, parser)
    except ValueError as error:
        result = {'status': 'invalid', 'error': str(error)}
    encoded = json.dumps(result, indent=2) + '\n'
    if args.output:
        args.output.write_text(encoded, encoding='utf-8')
    else:
        print(encoded, end='')
    return 65 if result['status'] == 'invalid' else 0


if __name__ == '__main__':
    raise SystemExit(main())
