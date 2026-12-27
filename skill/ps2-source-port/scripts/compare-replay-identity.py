#!/usr/bin/env python3
"""Compare bounded replay identities without modifying either input.

Input is JSONL entity records. An explicit empty frame is
{"tick": 10, "entities": []}; nonempty frame envelopes are also accepted.
The default identity fields are stamp,kind,dep; customize them with --keys.
Only tick translation and separately reported handle/epoch bijections differ.
All remaining fields, including unknown/nested fields, are compared strictly.
"""
import argparse
import gzip
import hashlib
import json
import zlib
from pathlib import Path


def _canonical(value):
    def validate(item):
        if type(item) is dict:
            if any(type(key) is not str for key in item):
                raise ValueError('JSON object field names must be strings')
            for child in item.values(): validate(child)
        elif type(item) is list:
            for child in item: validate(child)
        elif type(item) not in (str, int, float, bool, type(None)):
            raise ValueError('value is not JSON data')
    validate(value)
    return json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False)


def _object(pairs):
    result = {}
    for key, value in pairs:
        if key in result: raise ValueError('duplicate JSON field: ' + key)
        result[key] = value
    return result


def _integer(value, name):
    if type(value) is not int:
        raise ValueError(name + ' must be an integer')
    return value


def _identifier(value, name):
    if type(value) not in (int, str):
        raise ValueError(name + ' must be an integer or string identifier')
    return _canonical(value)


def file_digest(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def read_jsonl(path, tag=None):
    """Read strict JSONL, or explicitly select TAG-prefixed JSON records."""
    out = []
    opener = gzip.open if Path(path).suffix.lower() == '.gz' else open
    with opener(path, 'rt', encoding='utf-8') as stream:
        for number, line in enumerate(stream, 1):
            if not line.strip():
                continue
            if tag is not None:
                if not line.startswith(tag + ' '):
                    continue
                line = line[len(tag) + 1:]
            try:
                value = json.loads(line, object_pairs_hook=_object, parse_constant=lambda x: (_ for _ in ()).throw(ValueError('nonfinite JSON')))
            except (ValueError, TypeError) as exc:
                raise ValueError('invalid selected JSON at line %d: %s' % (number, exc)) from exc
            if not isinstance(value, dict):
                raise ValueError('selected record at line %d is not an object' % number)
            out.append(value)
    return out


def _differences(left, right, path=''):
    if type(left) is not type(right):
        return [dict(path=path, kind='type', expected=left, actual=right)]
    if isinstance(left, dict):
        result = []
        for key in sorted(set(left) | set(right)):
            where = path + '/' + key.replace('~', '~0').replace('/', '~1')
            if key not in right:
                result.append(dict(path=where, kind='missing_field', expected=left[key]))
            elif key not in left:
                result.append(dict(path=where, kind='extra_field', actual=right[key]))
            else:
                result.extend(_differences(left[key], right[key], where))
        return result
    if isinstance(left, list):
        result = []
        if len(left) != len(right):
            result.append(dict(path=path, kind='length', expected=len(left), actual=len(right)))
        for i in range(min(len(left), len(right))):
            result.extend(_differences(left[i], right[i], path + '/' + str(i)))
        return result
    return [] if _canonical(left) == _canonical(right) else [dict(path=path, kind='value', expected=left, actual=right)]


def compare_replays(source, replay, *, start, end, tick_offset=0,
                    keys=('stamp', 'kind', 'dep'), tick_field='tick',
                    handle_field='handle', epoch_field='epoch'):
    """Pure comparison. source_tick = replay_tick + tick_offset, inclusive window.

    Missing frames, duplicate logical keys, key/handle rebinding, nonbijective
    handle/epoch mappings and every content/schema difference fail separately.
    Input records and nested data remain untouched.
    """
    _integer(start, 'start'); _integer(end, 'end'); _integer(tick_offset, 'tick_offset')
    if start > end:
        raise ValueError('start exceeds end')
    keys = tuple(keys)
    special = (tick_field, handle_field, epoch_field)
    if not keys or len(set(keys)) != len(keys) or len(set(special)) != 3 or set(keys) & set(special):
        raise ValueError('identity and special field names must be nonempty, unique and disjoint')
    if any(not isinstance(x, str) or not x for x in keys + special):
        raise ValueError('field names must be nonempty strings')
    errors = []
    statistics = {}

    def fail(kind, **detail):
        errors.append(dict(kind=kind, **detail))

    def collect(records, side, offset):
        frames = {}; declared = set(); styles = {}; by_key = {}; by_handle = {}; outside = 0; count = 0
        for record in records:
            if not isinstance(record, dict) or tick_field not in record:
                raise ValueError(side + ': each record needs a tick field')
            _canonical(record)  # Reject NaN, non-JSON values and non-string object keys.
            original_tick = _integer(record[tick_field], side + ' tick')
            tick = original_tick + offset
            if not start <= tick <= end:
                outside += 1
                continue
            style = 'envelope' if 'entities' in record else 'records'
            if tick in styles and styles[tick] != style:
                fail('mixed_frame_encoding', side=side, tick=tick)
            styles.setdefault(tick, style)
            if 'entities' in record:
                if set(record) != {tick_field, 'entities'} or not isinstance(record['entities'], list):
                    raise ValueError(side + ': frame envelope admits exactly tick and entities')
                if tick in declared:
                    fail('duplicate_frame_declaration', side=side, tick=tick)
                declared.add(tick)
                entities = []
                for entity in record['entities']:
                    if not isinstance(entity, dict) or tick_field in entity:
                        raise ValueError(side + ': envelope entity must be an object without tick')
                    entities.append(dict(entity, **{tick_field: original_tick}))
            else:
                entities = [record]
            frame = frames.setdefault(tick, {})
            for entity in entities:
                required = keys + special
                absent = [field for field in required if field not in entity]
                if absent:
                    raise ValueError(side + ': missing required fields ' + ','.join(absent))
                identity = tuple(_identifier(entity[field], field) for field in keys)
                logical = {field: entity[field] for field in keys}
                handle = _identifier(entity[handle_field], handle_field)
                _identifier(entity[epoch_field], epoch_field)
                if identity in frame:
                    fail('duplicate_identity', side=side, tick=tick, identity=logical)
                    continue
                if identity in by_key and by_key[identity] != handle:
                    fail('identity_rebinding', side=side, tick=tick, identity=logical,
                         first_handle=json.loads(by_key[identity]), actual_handle=entity[handle_field])
                if handle in by_handle and by_handle[handle] != identity:
                    fail('handle_rebinding', side=side, tick=tick, handle=entity[handle_field], identity=logical)
                by_key.setdefault(identity, handle); by_handle.setdefault(handle, identity)
                frame[identity] = entity
                count += 1
        for tick in range(start, end + 1):
            if tick not in frames:
                fail('missing_frame', side=side, tick=tick)
        statistics[side] = dict(frames=len(frames), entities=count, outside_window_records=outside)
        return frames

    left = collect(source, 'source', 0)
    right = collect(replay, 'replay', tick_offset)
    handle_forward = {}; handle_reverse = {}; epoch_forward = {}; epoch_reverse = {}
    compared = 0

    def mapping(kind, forward, reverse, a, b, tick, logical):
        x, y = _identifier(a, kind), _identifier(b, kind)
        if (x in forward and forward[x] != y) or (y in reverse and reverse[y] != x):
            fail(kind + '_mapping_conflict', tick=tick, identity=logical, source=a, replay=b)
            return
        forward.setdefault(x, y); reverse.setdefault(y, x)

    for tick in range(start, end + 1):
        a, b = left.get(tick, {}), right.get(tick, {})
        for identity in sorted(set(a) | set(b)):
            old, new = a.get(identity), b.get(identity)
            row = old if old is not None else new
            logical = {field: row[field] for field in keys}
            if old is None:
                fail('extra_identity', tick=tick, identity=logical)
                continue
            if new is None:
                fail('missing_identity', tick=tick, identity=logical)
                continue
            compared += 1
            mapping('handle', handle_forward, handle_reverse, old[handle_field], new[handle_field], tick, logical)
            mapping('epoch', epoch_forward, epoch_reverse, old[epoch_field], new[epoch_field], tick, logical)
            # Special fields are not discarded: tick coverage and both bijections
            # were checked above and are explicitly declared in the report.
            content_a = {k: v for k, v in old.items() if k not in special}
            content_b = {k: v for k, v in new.items() if k not in special}
            diffs = _differences(content_a, content_b)
            if diffs:
                fail('content_difference', tick=tick, identity=logical, differences=diffs)
    def pairs(mapping):
        return [dict(source=json.loads(a), replay=json.loads(b)) for a, b in sorted(mapping.items())]
    return dict(schema=1, passed=not errors, window=dict(start=start, end=end),
                replay_tick_offset=tick_offset, identity_fields=list(keys),
                field_rules={tick_field:'exact inclusive frame coverage with explicit offset',
                             handle_field:'stable bijection and stable logical binding',
                             epoch_field:'stable bijection', '*':'strict recursive type/value/field-set comparison'},
                statistics=statistics, entities_compared=compared,
                handle_mapping=pairs(handle_forward), epoch_mapping=pairs(epoch_forward),
                errors=errors)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path); parser.add_argument('replay', type=Path)
    parser.add_argument('--start', type=int, required=True); parser.add_argument('--end', type=int, required=True)
    parser.add_argument('--tick-offset', type=int, default=0)
    parser.add_argument('--keys', default='stamp,kind,dep')
    parser.add_argument('--tick-field', default='tick'); parser.add_argument('--handle-field', default='handle')
    parser.add_argument('--epoch-field', default='epoch'); parser.add_argument('--tag')
    parser.add_argument('--report', type=Path)
    args = parser.parse_args(argv)
    if args.report and args.report.resolve() in (args.source.resolve(), args.replay.resolve()):
        parser.error('report must not name either input')
    if args.report and args.report.exists():
        parser.error('report already exists')
    try:
        report = compare_replays(read_jsonl(args.source, args.tag), read_jsonl(args.replay, args.tag),
                                 start=args.start, end=args.end, tick_offset=args.tick_offset,
                                 keys=args.keys.split(','), tick_field=args.tick_field,
                                 handle_field=args.handle_field, epoch_field=args.epoch_field)
        report['source_sha256'] = file_digest(args.source)
        report['replay_sha256'] = file_digest(args.replay)
        report['selected_tag'] = args.tag
    except (ValueError, OSError, TypeError, EOFError, zlib.error) as exc:
        report = dict(schema=1, passed=False, errors=[dict(kind='invalid_input', message=str(exc))])
    encoded = json.dumps(report, ensure_ascii=False, indent=2, allow_nan=False) + '\n'
    if args.report:
        with args.report.open('x', encoding='utf-8') as stream:
            stream.write(encoded)
    else:
        print(encoded, end='')
    return 0 if report['passed'] else 2


if __name__ == '__main__':
    raise SystemExit(main())
