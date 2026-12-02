"""Compare replay logs before an archived tick or line boundary."""

import argparse
from collections import Counter
from itertools import zip_longest
import json
from pathlib import Path
import re


def records(lines, tags, before_tick, *, text_prefixes=()):
    """Read selected records lazily, including from a running replay."""
    longest_first = sorted(text_prefixes, key=len, reverse=True)
    for number, line in enumerate(lines, 1):
        row = line.rstrip("\r\n")
        tag, _, payload = row.partition(" ")
        if tag in tags:
            try:
                data = json.loads(payload)
                tick = data["tick"]
                if type(tick) is not int:
                    raise ValueError("expected an integer tick")
            except (KeyError, TypeError, ValueError) as error:
                raise ValueError(f"Line {number}, {tag}: {error}") from error
            if tick < before_tick:
                yield tag, data
            continue
        for prefix in longest_first:
            if row == prefix or row.startswith(prefix + " "):
                match = re.match(r"tick=?([0-9]+)(?: |$)", row[len(prefix) + 1:])
                if not match:
                    raise ValueError(f"Line {number}, {prefix}: expected tickN or tick=N")
                if int(match[1]) < before_tick:
                    yield prefix, row
                break


def compare(baseline, replay, tags, before_tick, *, text_prefixes=()):
    tags = set(tags)
    prefixes = {prefix.rstrip(" ") for prefix in text_prefixes}
    if any(not prefix.strip() or "\r" in prefix or "\n" in prefix for prefix in prefixes):
        raise ValueError("Expected nonempty text prefixes without a line break")
    if tags & prefixes:
        raise ValueError("A record prefix cannot be both JSON and text")
    expected = list(records(baseline, tags, before_tick, text_prefixes=prefixes))
    missing = (tags | prefixes).difference(tag for tag, _ in expected)
    if missing:
        raise ValueError("No baseline records in range for " + ", ".join(sorted(missing)))
    counts = Counter()
    difference = None
    actual_records = records(replay, tags, before_tick, text_prefixes=prefixes)
    for wanted, actual in zip_longest(expected, actual_records):
        if wanted != actual:
            difference = {"expected": wanted, "actual": actual}
            break
        counts[actual[0]] += 1
    return {
        "before_tick": before_tick,
        "expected_records": len(expected),
        "records_matched": sum(counts.values()),
        "tag_counts": dict(counts),
        "first_difference": difference,
        "full_baseline_match": difference is None,
    }


def compare_text(baseline, replay, prefixes, before_tick):
    prefixes = tuple(prefixes)
    if not prefixes:
        raise ValueError("Expected nonempty text prefixes without a line break")
    return compare(baseline, replay, (), before_tick, text_prefixes=prefixes)


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate JSON key {key}")
        result[key] = value
    return result


def invalid_constant(value):
    raise ValueError(f"nonfinite JSON value {value}")


def continuous_records(lines, tag, from_tick, before_tick):
    """Require each complete selected tick in [from_tick, before_tick), once."""
    expected = from_tick
    previous = None
    for number, line in enumerate(lines, 1):
        tokens = line.split(maxsplit=1)
        if not tokens or tokens[0] != tag:
            continue
        try:
            data = json.loads(tokens[1], object_pairs_hook=unique_object,
                              parse_constant=invalid_constant)
            tick = data["tick"]
            minimum = 0 if from_tick == 0 else 1
            if type(data) is not dict or type(tick) is not int or tick < minimum:
                raise ValueError(f"expected a JSON object with integer tick >= {minimum}")
        except (IndexError, KeyError, TypeError, ValueError) as error:
            raise ValueError(f"Line {number}, {tag}: {error}") from error
        if previous is not None and tick <= previous:
            raise ValueError(f"Line {number}, {tag}: tick {tick} not after {previous}")
        previous = tick
        if tick >= before_tick:
            break
        if tick < from_tick:
            continue
        if not line.endswith("\n"):
            raise ValueError(f"Line {number}, {tag}, tick {tick}: truncated final line")
        if tick != expected:
            raise ValueError(f"Line {number}, {tag}: expected tick {expected}, observed {tick}")
        yield data, number
        expected += 1
    if expected != before_tick:
        raise ValueError(f"{tag}: missing tick {expected}; required through {before_tick - 1}")


def first_field_difference(left, right, path="$"):
    """Type-exact JSON comparison, including absent keys and array elements."""
    if type(left) is not type(right):
        return dict(field=path, kind="type", expected=left, actual=right)
    if isinstance(left, dict):
        for key in sorted(left.keys() | right.keys()):
            if key not in left or key not in right:
                return dict(field=f"{path}[{json.dumps(key)}]", kind="missing_field",
                            expected_present=key in left, actual_present=key in right,
                            expected=left.get(key), actual=right.get(key))
            difference = first_field_difference(left[key], right[key], "")
            if difference:
                difference["field"] = f"{path}[{json.dumps(key)}]{difference['field']}"
                return difference
    elif isinstance(left, list):
        for index, (a, b) in enumerate(zip(left, right)):
            difference = first_field_difference(a, b, "")
            if difference:
                difference["field"] = f"{path}[{index}]{difference['field']}"
                return difference
        if len(left) != len(right):
            return dict(field=path, kind="array_length", expected=len(left), actual=len(right))
    elif left != right:
        return dict(field=path, kind="value", expected=left, actual=right)
    return None


def compare_continuous_fields(baseline, replay, tag, before_tick, from_tick,
                              transition_fields=()):
    """Continue after differences, retaining strict validation of both tails."""
    errors = []
    counts = {"baseline": 0, "replay": 0}
    transitions = {side: {} for side in counts}

    def checked(lines, side):
        previous = None
        try:
            for row, number in continuous_records(lines, tag, from_tick, before_tick):
                for field in transition_fields:
                    if field not in row:
                        raise ValueError(f"Line {number}, {tag}: missing transition field {field!r}")
                    if previous is not None and field not in transitions[side]:
                        before, before_line = previous
                        if first_field_difference(before[field], row[field]):
                            transitions[side][field] = {
                                "before": {"line": before_line, "record": before},
                                "after": {"line": number, "record": row},
                            }
                counts[side] += 1
                yield row, number
                previous = row, number
        except ValueError as error:
            errors.append({"side": side, "error": str(error)})

    streams = [checked(lines, side) for lines, side in
               ((baseline, "baseline"), (replay, "replay"))]
    first = None
    fields = {}
    matched = 0
    try:
        for wanted, actual in zip_longest(*streams):
            if wanted is None or actual is None:
                continue  # The checked stream retains the precise missing/invalid tick.
            (left, left_line), (right, right_line) = wanted, actual
            difference = first_field_difference(left, right)
            if difference is None:
                if first is None:
                    matched += 1
                continue
            context = dict(tick=left["tick"], baseline_line=left_line,
                           replay_line=right_line)
            if first is None:
                first = dict(difference, **context)
            for key in sorted(left.keys() | right.keys()):
                if key in fields:
                    continue
                a = {key: left[key]} if key in left else {}
                b = {key: right[key]} if key in right else {}
                item = first_field_difference(a, b)
                if item:
                    fields[key] = dict(item, **context)
    finally:
        for stream in streams:
            stream.close()
    result = dict(from_tick=from_tick, before_tick=before_tick,
                expected_records=before_tick - from_tick, records_matched=matched,
                records_read=counts, tag_counts={tag: matched}, first_difference=first,
                first_difference_by_field=fields, validation_errors=errors,
                full_baseline_match=first is None and not errors, continuous_ticks=True,
                comparison="all emitted JSON fields, exact types, raw ticks; no rebasing")
    if transition_fields:
        result["first_transition_by_field"] = {}
        for field in transition_fields:
            left, right = (transitions[side].get(field) for side in counts)
            delta = (right["after"]["record"]["tick"] - left["after"]["record"]["tick"]
                     if left and right else None)
            result["first_transition_by_field"][field] = {
                "baseline": left, "replay": right, "tick_delta": delta,
            }
    return result


def compare_continuous(baseline, replay, tag, before_tick, *, from_tick=1,
                       first_difference_per_field=False, transition_fields=()):
    if not tag or any(character.isspace() for character in tag):
        raise ValueError("Expected one nonempty JSON tag without whitespace")
    if from_tick < 0 or before_tick <= from_tick:
        raise ValueError("Expected 0 <= from_tick < before_tick (nonempty window)")
    transition_fields = tuple(dict.fromkeys(transition_fields))
    if any(not isinstance(field, str) or not field or "\n" in field or "\r" in field
           for field in transition_fields):
        raise ValueError("Expected nonempty transition field names without line breaks")
    if transition_fields and not first_difference_per_field:
        raise ValueError("transition fields require first_difference_per_field")
    if first_difference_per_field:
        return compare_continuous_fields(baseline, replay, tag, before_tick, from_tick,
                                          transition_fields)
    streams = [continuous_records(lines, tag, from_tick, before_tick)
               for lines in (baseline, replay)]
    matched = 0
    difference = None
    try:
        while matched < before_tick - from_tick:
            rows = []
            for side, stream in zip(("baseline", "replay"), streams):
                try:
                    rows.append(next(stream))
                except ValueError as error:
                    raise ValueError(f"{side}: {error}") from error
            (wanted, left_line), (actual, right_line) = rows
            difference = first_field_difference(wanted, actual)
            if difference:
                difference.update(tick=from_tick + matched, baseline_line=left_line,
                                  replay_line=right_line)
                break
            matched += 1
        if difference is None:
            # Validate EOF or the first excluded tick, including a duplicate
            # final in-window row. No selected row is silently merged away.
            for side, stream in zip(("baseline", "replay"), streams):
                try:
                    next(stream, None)
                except ValueError as error:
                    raise ValueError(f"{side}: {error}") from error
    finally:
        for stream in streams:
            stream.close()
    return dict(from_tick=from_tick, before_tick=before_tick,
                expected_records=before_tick - from_tick, records_matched=matched,
                tag_counts={tag: matched}, first_difference=difference,
                full_baseline_match=difference is None, continuous_ticks=True,
                comparison="all emitted JSON fields, exact types, raw ticks; no rebasing")


def compare_bytes_before(baseline, replay, marker):
    """Compare every byte before the first baseline line starting with marker."""
    if not marker or b"\r" in marker or b"\n" in marker:
        raise ValueError("Expected a nonempty line prefix without a line break")
    actual_lines = iter(replay)
    matched_bytes = 0
    for number, expected in enumerate(baseline, 1):
        if expected.startswith(marker):
            if number == 1:
                raise ValueError("The baseline marker has no preceding lines")
            return {
                "baseline_boundary_line": number,
                "lines_matched": number - 1,
                "bytes_matched": matched_bytes,
                "first_difference": None,
                "full_baseline_match": True,
            }
        actual = next(actual_lines, None)
        if actual != expected:
            return {
                "lines_matched": number - 1,
                "bytes_matched": matched_bytes,
                "first_difference": {
                    "line": number,
                    "expected": expected.decode("utf-8", errors="backslashreplace"),
                    "actual": actual.decode("utf-8", errors="backslashreplace") if actual is not None else None,
                },
                "full_baseline_match": False,
            }
        matched_bytes += len(expected)
    raise ValueError("The baseline does not contain the requested line prefix")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("replay", type=Path)
    parser.add_argument("--tag", action="append", help="JSON record prefix to include. Repeat as needed.")
    parser.add_argument("--text-prefix", action="append",
                        help="plain-text record prefix before tickN or tick=N. Repeat as needed.")
    parser.add_argument("--require-contiguous", action="store_true",
                        help="stream one JSON tag; require every raw tick and exact field types in the window")
    parser.add_argument("--from-tick", type=int,
                        help="inclusive start for --require-contiguous (default: 1; use 0 for startup)")
    parser.add_argument("--first-difference-per-field", action="store_true",
                        help="continue strict tick comparison; report each top-level field and tail errors")
    parser.add_argument("--transition-field", action="append", default=[],
                        help="include each side's first before/after checkpoints for this field; repeatable, needs --first-difference-per-field")
    boundary = parser.add_mutually_exclusive_group(required=True)
    boundary.add_argument("--before-tick", type=int, help="Exclusive tick limit for selected records.")
    boundary.add_argument("--before-line-prefix", help="Compare raw bytes up to the first baseline line with this prefix.")
    args = parser.parse_args()
    if args.require_contiguous and (args.before_tick is None or args.text_prefix or len(args.tag or ()) != 1):
        parser.error("--require-contiguous needs --before-tick and exactly one --tag, without text prefixes")
    if args.from_tick is not None and not args.require_contiguous:
        parser.error("--from-tick requires --require-contiguous")
    if args.first_difference_per_field and not args.require_contiguous:
        parser.error("--first-difference-per-field requires --require-contiguous")
    if args.transition_field and not args.first_difference_per_field:
        parser.error("--transition-field requires --first-difference-per-field")
    if args.before_tick is not None and not (args.tag or args.text_prefix):
        parser.error("--before-tick requires at least one --tag or --text-prefix")
    if args.before_line_prefix is not None and (args.tag or args.text_prefix):
        parser.error("--before-line-prefix includes every preceding line")
    try:
        if args.before_tick is not None:
            errors = "strict" if args.text_prefix or args.require_contiguous else "replace"
            with args.baseline.open(encoding="utf-8-sig", errors=errors) as baseline:
                with args.replay.open(encoding="utf-8-sig", errors=errors) as replay:
                    if args.require_contiguous:
                        result = compare_continuous(baseline, replay, args.tag[0], args.before_tick,
                                                    from_tick=args.from_tick if args.from_tick is not None else 1,
                                                    first_difference_per_field=args.first_difference_per_field,
                                                    transition_fields=args.transition_field)
                    else:
                        result = compare(
                            baseline, replay, args.tag or (), args.before_tick,
                            text_prefixes=args.text_prefix or (),
                        )
        else:
            with args.baseline.open("rb") as baseline, args.replay.open("rb") as replay:
                result = compare_bytes_before(baseline, replay, args.before_line_prefix.encode("utf-8"))
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, indent=2))
    return 0 if result["full_baseline_match"] else 2


if __name__ == "__main__":
    raise SystemExit(main())
