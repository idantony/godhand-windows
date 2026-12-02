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

    def raw(self, tick):
        if type(tick) is not int or self.pending is not None or tick != self.states + 1:
            raise ValueError(f'inventory raw/state sequence at tick {tick}')
        self.pending = tick
        self.eligible = False

    def state(self, row):
        tick = row['tick']
        if type(tick) is not int or self.pending != tick or tick != self.states + 1:
            raise ValueError(f'inventory state lacks completed raw pair at tick {tick}')
        self.pending = None
        self.states += 1
        self.last_state = row
        self.eligible = True
        if 'room' in row and type(row['room']) is not int:
            raise ValueError('expected integer state room')
        if row.get('room') == 0x101:
            self.room_states += 1

    def line(self, line):
        if not line.startswith('QA_R101_RESOURCES'):
            return
        if not line.startswith('QA_R101_RESOURCES '):
            raise ValueError('malformed inventory tag')
        row = json.loads(line.split(' ', 1)[1], object_pairs_hook=unique_object)
        if (not isinstance(row, dict) or set(row) != {'tick', 'key_cards'} or
                type(row['tick']) is not int or type(row['key_cards']) is not int or
                row['tick'] < 1 or row['key_cards'] < 0):
            raise ValueError('invalid inventory schema')
        if (not self.eligible or self.last_state is None or
                self.last_state.get('room') != 0x101 or
                row['tick'] != self.last_state['tick']):
            raise ValueError(f'inventory lacks same-tick R101 completed state: {row["tick"]}')
        self.eligible = False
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
        return {'status': 'observed' if self.count else 'unknown-no-observer',
                'completed_ticks': self.states, 'r101_state_count': self.room_states,
                'observation_count': self.count,
                'unobserved_r101_ticks': self.room_states - self.count,
                'first': self.first if self.count else None, 'last': self.previous,
                'continuous_intervals': self.intervals, 'adjacent_tick_changes': self.changes}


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
