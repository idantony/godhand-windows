"""Group observed effect references at actor destruction in a single pass."""
import argparse
from collections import Counter
import json
from pathlib import Path

PREFIX = b"QA_R100_RETIRE_EFFECT "


def emitter_state(row):
    old, current = row.get("source_serial"), row.get("source_current_serial")
    if not old or not current:
        return "unknown"
    if current != old:
        return "slot reused"
    if row.get("source_live") == 0:
        return "inactive"
    if row.get("source_live") == 1:
        return "live" if row.get("source_record_match") == 1 else "live, record unverified"
    return "unknown"


def group_references(lines):
    """Count observations. Multiple retirement attempts can report the same particle."""
    groups = Counter()
    for line in lines:
        if not line.startswith(PREFIX):
            continue
        row = json.loads(line[len(PREFIX):])
        if row["emitter"]:
            origin, links = "emitter", "n/a"
        else:
            origin = emitter_state(row)
            detached = (row.get("parent") == row.get("previous") == row.get("next") == -1
                        and row.get("parent_serial") == 0)
            links = "unlinked" if detached else "linked or unknown"
        key = (row["where"], row["handle"], row.get("tag"), row.get("type"), links, origin)
        groups[key] += 1
    return [dict(site=site, handle=handle, tag=tag, type=kind, links=links,
                 origin=origin, observations=count)
            for (site, handle, tag, kind, links, origin), count in groups.most_common()]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("logs", nargs="+", type=Path)
    for log in parser.parse_args().logs:
        with log.open("rb") as stream:
            print(json.dumps({"log": str(log), "groups": group_references(stream)}))
