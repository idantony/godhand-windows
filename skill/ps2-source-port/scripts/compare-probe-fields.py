"""Compare one selected JSON observation from a replay and from a focused test."""

import argparse
import json
from pathlib import Path


def selector(argument):
    key, separator, value = argument.partition("=")
    if not separator or not key:
        raise argparse.ArgumentTypeError("expected FIELD=JSON_VALUE")
    try:
        return key, json.loads(value)
    except ValueError as error:
        raise argparse.ArgumentTypeError(f"invalid JSON value for {key}") from error


def identical(left, right):
    # JSON booleans and numbers must stay distinct even though True == 1 in Python.
    return json.dumps(left, sort_keys=True, allow_nan=False) == json.dumps(
        right, sort_keys=True, allow_nan=False
    )


def observation(path, tag, selectors):
    prefix = tag + " "
    selected = None
    with path.open(encoding="utf-8-sig") as stream:
        for line_number, line in enumerate(stream, 1):
            if not line.startswith(prefix):
                continue
            try:
                row = json.loads(line[len(prefix):])
            except ValueError as error:
                raise ValueError(f"{path}:{line_number}: malformed {tag} record") from error
            if not isinstance(row, dict):
                raise ValueError(f"{path}:{line_number}: expected a JSON object")
            if not all(key in row and identical(row[key], value) for key, value in selectors):
                continue
            if selected is not None:
                raise ValueError(
                    f"{path}: ambiguous {tag} selection on lines {selected[0]} and {line_number}"
                )
            selected = line_number, row
    if selected is None:
        raise ValueError(f"{path}: no matching {tag} observation")
    return selected


def compare(reference, fixture, fields):
    matched = []
    for field in fields:
        missing = [side for side, row in (("reference", reference), ("fixture", fixture))
                   if field not in row]
        if missing:
            return {"status": "unobserved", "field": field, "missing_from": missing,
                    "matched_fields": matched}
        if not identical(reference[field], fixture[field]):
            return {"status": "different", "field": field, "reference": reference[field],
                    "fixture": fixture[field], "matched_fields": matched}
        matched.append(field)
    return {"status": "matched", "matched_fields": matched}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("fixture", type=Path)
    parser.add_argument("--tag", required=True, help="log prefix immediately before the JSON object")
    parser.add_argument("--fields", nargs="+", required=True,
                        help="field names in the order the operation evaluates them")
    parser.add_argument("--reference-where", type=selector, action="append", default=[])
    parser.add_argument("--fixture-where", type=selector, action="append", default=[])
    args = parser.parse_args(argv)
    try:
        ref_line, ref = observation(args.reference, args.tag, args.reference_where)
        test_line, test = observation(args.fixture, args.tag, args.fixture_where)
        result = compare(ref, test, args.fields)
    except (ValueError, OSError) as error:
        parser.exit(1, f"{error}\n")
    result.update(reference_line=ref_line, fixture_line=test_line)
    print(json.dumps(result, indent=2, allow_nan=False))
    return {"matched": 0, "different": 2, "unobserved": 1}[result["status"]]


if __name__ == "__main__":
    raise SystemExit(main())
