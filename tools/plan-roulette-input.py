"""Prepare a fresh --segments file from a verified, idle CPU roulette opening."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path

SPEC = importlib.util.spec_from_file_location(
    "roulette_cpu_case", Path(__file__).with_name("replay-startup-cpu-case.py"))
CPU = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CPU)
ROOMS = {"QA_R100_ROULETTE": 0x100, "QA_R103_ROULETTE": 0x103}
NEUTRAL = [0, 0, 0, 0, 0, 0, 0, 1]


def decode(data):
    return json.loads(data, object_pairs_hook=CPU.watch.CORE.unique_object,
                      parse_constant=CPU.watch.CORE.invalid_constant)


def opening(path, trace_hash):
    """Only accept the most recent transition, never a stale pre-confirmation row."""
    digest = hashlib.sha256()
    previous = latest = None
    raw_tick = room = None
    active = False
    with path.open("rb") as stream:
        for raw in stream:
            digest.update(raw)
            tag, _, value = raw.partition(b" ")
            if tag == b"QA_R200_APPLIED":
                raw_tick = int(value.split(None, 1)[0])
            elif tag in (b"QA_R103_ROULETTE", b"QA_R100_ROULETTE"):
                row = decode(value)
                if (not isinstance(row, dict) or type(row.get("tick")) is not int
                        or row["tick"] != raw_tick or (latest and row["tick"] <= latest["tick"])):
                    raise ValueError("conflicting or misplaced roulette observation")
                previous, latest = latest if active else None, row
                active = True
                room = ROOMS[tag.decode()]
                if room == 0x100 and ("command" in row or "ui_resource_epoch" in row):
                    raise ValueError("unexpected R100 roulette fields")
                if room == 0x103 and (type(row.get("ui_resource_epoch")) is not int
                                       or row["ui_resource_epoch"] < 0
                                       or type(row.get("command")) is not int
                                       or row["command"] != row.get("confirmed")):
                    raise ValueError("missing or conflicting R103 command/epoch")
            elif tag == b"QA_NATIVE_STATE":
                if active:
                    state = decode(value)
                    active = (state.get("room"), state.get("state"), state.get("phase")) == (room, 4, 0)
                raw_tick = None
    if digest.hexdigest() != trace_hash:
        raise ValueError("trace changed during planning")
    if not previous or not latest or not active:
        raise ValueError("missing or stale roulette opening")
    for mode, row in ((1, previous), (2, latest)):
        if (any(type(row.get(key)) is not int for key in
                ("mode", "phase", "pressed", "confirmed", "count", "cursor", "highlight"))
                or (row["mode"], row["phase"], row["pressed"], row["confirmed"]) != (mode, 3, 0, -1)
                or row.get("command", -1) != -1):
            raise ValueError("latest roulette transition is not idle and unconfirmed")
    if (previous["tick"] + 1 != latest["tick"]
            or any(previous.get(k) != latest.get(k) for k in
                   ("ui_resource_epoch", "choices", "disabled", "count", "cursor", "highlight"))):
        raise ValueError("conflicting roulette opening")
    return room, latest


def segments(row, command, tail):
    count, cursor, start = row["count"], row["cursor"], row["highlight"]
    choices, disabled = row.get("choices"), row.get("disabled")
    if (not 1 <= count <= 35 or not 0 <= cursor < count or start != (cursor + 1) % count
            or not isinstance(choices, list) or not isinstance(disabled, list)
            or len(choices) != count or len(disabled) != count
            or any(type(x) is not int or not 0 <= x <= 65535 for x in choices)
            or any(type(x) is not int or x not in (0, 1) for x in disabled)
            or type(command) is not int or choices.count(command) != 1):
        raise ValueError("invalid wheel or missing/ambiguous command")
    steps = (choices.index(command) - start) % count
    if any(disabled[(start+i) % count] for i in range(steps+1)):
        raise ValueError("disabled choice on the proposed selection path")
    if type(tail) is not int or tail < 0 or row["tick"] + 2 + steps*4 + tail > 100000:
        raise ValueError("invalid tail or input limit exceeded")
    plan = [{"frames": 1, "y": -32767}, {"frames": 3}] * steps
    plan.append({"frames": 1, "buttons": 4096})
    if tail:
        plan.append({"frames": tail})
    return {"segments": plan}, steps


def prepare(reference, command, tail, output):
    reference, output = reference.resolve(), output.absolute()
    if reference in output.resolve().parents:
        raise ValueError("write the plan outside the recorded case")
    launch_path = reference / "launch.json"
    source = launch_path.read_bytes()
    launch = decode(source)
    evidence = CPU.check_reference(reference)
    comparison = evidence["recorded_comparison"]
    if (comparison["from_tick"] != 1 or comparison["raw_from_index"] != 0
            or comparison["selected_fields"] != "all JSON fields"
            or comparison["explicitly_ignored_fields"] or launch.get("peripheral_input", {}).get("enabled")):
        raise ValueError("requires a strict CPU pad prefix without extra polls")
    bound = evidence["completed_trace"]
    room, row = opening(reference / "stderr.log", bound["trace_sha256"])
    # The observer and physical tape use zero-based ticks. Prefix lengths are one-based.
    through = row["tick"] + 1
    tape = Path(evidence["input"]["path"]).read_bytes()
    if (hashlib.sha256(tape).hexdigest() != evidence["input"]["sha256"]
            or launch_path.read_bytes() != source
            or CPU.digest(reference / "verification.json") != bound["verification_sha256"]):
        raise ValueError("reference changed during planning")
    samples = CPU.parse_tape(tape.decode("ascii"))
    if (through > bound["through_tick"] or bound["terminal_phase"]
            or any(s[1:] != NEUTRAL for s in samples[through-1:bound["terminal_tick"]])):
        raise ValueError("incomplete opening or non-neutral input at/after opening")
    plan, steps = segments(row, command, tail)
    generated, cap = CPU.segment_samples(samples, through, plan)
    if generated[:through] != samples[:through] or generated == samples:
        raise ValueError("plan does not preserve the prefix or is unchanged")
    # Match the archived Windows segment files byte for byte, even on other hosts.
    payload = (json.dumps(plan, separators=(",", ":")) + "\r\n").encode("ascii")
    with output.open("xb") as stream:
        stream.write(payload)
    return dict(reference=str(reference), room=room, command=command, down_pulses=steps,
                observation_tick=row["tick"], through_tick=through, tick_cap=cap,
                confirm_tick=through + 4*steps + 1, segments=str(output),
                segments_sha256=hashlib.sha256(payload).hexdigest(),
                launch_sha256=hashlib.sha256(source).hexdigest(),
                trace_sha256=bound["trace_sha256"], verification_sha256=bound["verification_sha256"],
                tape_sha256=evidence["input"]["sha256"], compared_through=comparison["through_tick"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path, required=True)
    parser.add_argument("--command", type=int, required=True)
    parser.add_argument("--tail", type=int, required=True, help="neutral samples after Cross")
    parser.add_argument("--output", type=Path, required=True, help="fresh --segments JSON path")
    try:
        print(json.dumps(prepare(**vars(parser.parse_args())), indent=2))
    except (OSError, ValueError, KeyError, TypeError, IndexError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
