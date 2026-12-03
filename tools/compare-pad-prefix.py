"""Find the first changed controller sample relative to a recorded native run."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path

SPEC = importlib.util.spec_from_file_location("cpu_replay", Path(__file__).with_name("replay-startup-cpu-case.py"))
cpu = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(cpu)
FIELDS = ("buttons", "x", "y", "rx", "ry", "left", "right", "connected")


def compare(case, candidate):
    launch = cpu.recorded_launch(case)
    cmd = launch.get("argv", launch.get("command"))
    result = json.loads((case / "verification.json").read_bytes())
    if (result.get("status") != "verified-prefix" or not cmd or len(cmd) < 7
            or cmd[5] != "--raw-r200-tape" or not launch.get("tape_sha256")):
        raise ValueError("expected a verified native CPU run with a pinned controller tape")
    original = Path(cmd[6]).read_bytes()
    if hashlib.sha256(original).hexdigest() != launch["tape_sha256"]:
        raise ValueError("recorded controller tape changed")
    left = cpu.parse_tape(original.decode("ascii"))
    proposed = candidate.read_bytes()
    right = cpu.parse_tape(proposed.decode("ascii"))
    digest = hashlib.sha256()
    observed = 0
    last_state = None
    with (case / "stderr.log").open("rb") as stream:
        for line in stream:
            digest.update(line)
            if line.startswith(b"QA_R200_APPLIED "):
                tick, values = cpu.watch.raw_record(line.decode("ascii"))
                if observed >= len(left) or tick != observed + 1 or values != left[observed][1:]:
                    raise ValueError("applied input differs from the pinned recording")
                observed += 1
            elif line.startswith(b"QA_NATIVE_STATE "):
                last_state = line
    if (not observed or digest.hexdigest() != result["trace_sha256"] or observed != result["applied_samples"]
            or last_state is None or json.loads(last_state.split(b" ", 1)[1]) != result["terminal"]
            or result["terminal"]["tick"] != observed):
        raise ValueError("recorded end or applied input count differs from the verified trace")
    shared = next((index for index, pair in enumerate(zip(left, right)) if pair[0] != pair[1]),
                  min(len(left), len(right)))
    change = None
    if shared < max(len(left), len(right)):
        if shared == min(len(left), len(right)):
            change = dict(tick=shared + 1, ended="recorded" if len(left) < len(right) else "candidate")
        else:
            fields = {name: [a, b] for name, a, b in zip(FIELDS, left[shared][1:], right[shared][1:]) if a != b}
            change = dict(tick=shared + 1, fields=fields)
    return dict(recorded_sha256=launch["tape_sha256"], candidate_sha256=hashlib.sha256(proposed).hexdigest(),
                recorded_samples=len(left), candidate_samples=len(right), common_samples=shared,
                first_difference=change, observed_samples=observed, observed_frontier=result["terminal"]["frontier"],
                candidate_matches_all_observed_pad_samples=shared >= observed,
                scope="Controller samples only. Compare the executable, starting card and peripheral timing separately.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("case", type=Path, help="directory of the previously verified CPU run")
    parser.add_argument("candidate", type=Path, help="alternative raw controller tape")
    args = parser.parse_args()
    try:
        print(json.dumps(compare(args.case, args.candidate), indent=2))
    except (OSError, ValueError, KeyError) as error:
        parser.exit(1, str(error) + "\n")
