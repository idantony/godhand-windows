"""Group native CPU and window replay stops using only their small terminal reports."""
import argparse
from collections import defaultdict
import json
from pathlib import Path


def inspect_run(path):
    with (path / "stdout.log").open("rb") as stream:
        last = None
        for line in stream:
            if line.strip():
                last = line
    if not last:
        raise ValueError(f"{path.name} has no terminal result")
    result = json.loads(last)
    window = (path / "verification.json").exists()
    report = json.loads((path / ("verification.json" if window else "receipt.json")).read_bytes())
    issues = []
    if window:
        terminal = report["terminal"]
    elif "last" in report:
        terminal = report["last"]
    else:
        # Long replays keep the terminal state alongside the input and
        # prefix comparisons. Never infer either comparison from exit code.
        summary = json.loads((path / "compact-result.json").read_bytes())
        if summary["receipt"] != report:
            raise ValueError(f"{path.name} has a stale compact result")
        terminal = summary["last_state"]
        if summary["input_validation"]["all_exact"] is not True:
            issues.append("input")
        prefix = summary["prefix"]
        if prefix["identical"] is not True:
            issues.append("short-prefix" if terminal["tick"] < prefix["last_tick"] else "prefix")
        if summary.get("sound_exit_error"):
            issues.append("sound-exit")
    ticks = result["ticks"]
    room = int(result["room"], 16)
    if (type(ticks) is not int or ticks < 0 or not 0 <= room <= 0xffff or
            terminal["ticks" if window else "tick"] != ticks or
            (int(terminal["room"], 16) if window else terminal["room"]) != room or
            int(terminal["frontier"], 16) != int(result["frontier"], 16)):
        raise ValueError(f"{path.name} terminal and receipt disagree")
    stops = {}
    for key in ("frontier", "world_frontier", "renderer_frontier", "child_update_frontier"):
        value = int(result.get(key, "0"), 16)
        if not 0 <= value <= 0xffffffff:
            raise ValueError(f"{path.name} invalid {key}")
        if value:
            stops[key] = f"{value:08X}"
    if window:
        if not report["verified"]:
            issues.append("verification")
        if not report["sound_matches"]:
            issues.append("sound")
        if report.get("first_difference"):
            issues.append("state")
        if any(report["errors"].values()):
            issues.append("subsystem")
        if any(not image["nonblack"] for image in report["images"]):
            issues.append("black-image")
        code = terminal["exit_code"]
    else:
        if not report["pins_unchanged"]:
            issues.append("changed-input")
        code = report["code"]
    reason = next(iter(stops), None)
    status = (reason + "/" + stops[reason] if reason else
              "review" if issues else "cap" if code == 3 else "incomplete")
    return dict(case=path.name, room=f"R{room:03X}", mode="window" if window else "cpu",
                ticks=ticks, code=code, status=status, stops=stops, issues=issues)


def groups(paths):
    buckets = defaultdict(list)
    for path in paths:
        row = inspect_run(path)
        buckets[row["room"], row["status"]].append(row)
    return [dict(room=room, status=status, cases=sorted(cases, key=lambda r: r["case"]))
            for (room, status), cases in sorted(buckets.items())]


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runs", type=Path, nargs="+")
    args = parser.parse_args()
    try:
        print(json.dumps(groups(args.runs), indent=2))
    except (KeyError, TypeError, ValueError, OSError) as error:
        parser.error(str(error))
