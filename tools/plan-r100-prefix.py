"""Read-only R100 pad-state preflight; never starts or compiles the game.

API: plan_prefix(reference, tape=..., cap=..., legacy_driver=...). The private
observed-driver format needs explicit legacy_driver because it did not hash
its own stderr. Such evidence stays labelled crosschecked, not hash-certified.
"""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import time


def module(name):
    spec = importlib.util.spec_from_file_location(name.replace("-", "_"), Path(__file__).with_name(name + ".py"))
    value = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(value)
    return value


compare = module("compare-r100-pad-traces")
runner = module("replay-r100-newgame-cpu-case")


def unique(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError("duplicate JSON key: " + key)
        result[key] = value
    return result


def decode(data):
    return json.loads(data, object_pairs_hook=unique,
                      parse_constant=lambda value: (_ for _ in ()).throw(ValueError("nonfinite JSON " + value)))


def document(path):
    data = path.read_bytes()
    return decode(data), hashlib.sha256(data).hexdigest()


def scan(case):
    """Reuse pad decoder; hash/validate bytes and native witnesses in a stream."""
    path = case / "stderr.log"
    pads = compare.samples(path)
    previous_tick = 0
    expected = 1
    by_tick = {}
    for move, row in pads.items():
        if move != expected or type(row["tick"]) is not int or row["tick"] <= previous_tick:
            raise ValueError("R100 pad updates must be continuous from one with increasing ticks")
        if not isinstance(row["pad"], list) or len(row["pad"]) != 6:
            raise ValueError("invalid R100 pad controls")
        by_tick[row["tick"]] = row
        expected += 1
        previous_tick = row["tick"]
    digest = hashlib.sha256()
    native_count = pad_count = cleanup = 0
    last_native = None
    bound_pads = set()
    with path.open("rb") as stream:
        for raw in stream:
            digest.update(raw)
            if not raw.endswith(b"\n"):
                raise ValueError("truncated R100 trace line")
            line = raw.decode("utf-8-sig")
            if line.strip() == "CPU replay host cleanup complete":
                cleanup += 1
            if line.startswith(compare.PREFIX):
                row = decode(line[len(compare.PREFIX):])
                if row != pads.get(row.get("move")):
                    raise ValueError("pad trace changed during preflight")
                pad_count += 1
            if not line.startswith("QA_NATIVE_STATE "):
                continue
            row = decode(line.split(" ", 1)[1])
            if (type(row.get("tick")) is not int or row["tick"] != native_count + 1 or
                    type(row.get("phase")) is not int or row["phase"] not in (0, 1) or
                    not re.fullmatch("[0-9A-Fa-f]{8}", str(row.get("frontier", ""))) or
                    (row["phase"] == 0 and row["frontier"] != "00000000") or
                    (last_native and last_native["phase"])):
                raise ValueError("invalid or discontinuous native state trace")
            native_count += 1
            last_native = row
            pad = by_tick.get(row["tick"])
            # Native snapshot exposes only the low three player-state bytes.
            if pad and not row["phase"]:
                player = row.get("player", [])
                if (len(player) != 6 or pad["move"] != player[1] or pad["hp"][0] != player[0] or
                        (pad["state"][0] & 0xFFFFFF) != sum(player[3+i] << (8*i) for i in range(3)) or
                        pad["position_bits"][:3] != row.get("xyz")):
                    raise ValueError("pad/native completed-state witness mismatch")
                bound_pads.add(pad["move"])
    if not last_native or cleanup != 1 or pad_count != len(pads):
        raise ValueError("missing native states, pad rows or complete cleanup")
    terminal, stdout_sha = document(case / "stdout.log")
    if (type(terminal.get("ticks")) is not int or terminal["ticks"] != last_native["tick"] or
            terminal.get("phase") != last_native["phase"] or
            terminal.get("frontier") != last_native["frontier"]):
        raise ValueError("native trace/stdout terminal mismatch")
    complete_tick = terminal["ticks"] - terminal["phase"]
    if any(row["tick"] > terminal["ticks"] for row in pads.values()):
        raise ValueError("pad observation beyond terminal")
    if any(move not in bound_pads for move, row in pads.items() if row["tick"] <= complete_tick):
        raise ValueError("missing completed native witness for pad sample")
    return pads, terminal, dict(trace_sha256=digest.hexdigest(), stdout_sha256=stdout_sha,
                               last_complete_native_tick=complete_tick)


def tape_rows(path):
    runner.tape_check(path)
    with path.open(encoding="ascii") as stream:
        next(stream)
        rows = {}
        for line in stream:
            values = list(map(int, line.strip().split(",")))
            rows.setdefault(values[1], values)
        return rows


def plan_prefix(reference, *, tape=None, cap=None, legacy_driver=None, observed_case=None,
                requested_through_tick=None):
    start = time.perf_counter()
    reference = Path(reference).resolve()
    launch, launch_sha = document(reference / "launch.json")
    proof, proof_sha = document(reference / "verification.json")
    command = launch.get("command", launch.get("argv"))
    if not isinstance(command, list) or len(command) < 9 or command[5] != "--pad-tape" or command[7] != "--after-victory-frames":
        raise ValueError("expected R100 pad-tape launch")
    if (proof.get("status") not in ("observed", "replayed-evidence-only") or
            proof.get("timed_out") is not False or proof.get("child_exit") not in (0, 3, 4) or
            proof.get("input_identity_unchanged") is not True or proof.get("absent_card_remained_absent") is not True):
        raise ValueError("reference process/input verification failed")
    recorded_tape = Path(command[6])
    if not recorded_tape.is_file():
        recorded_tape = reference / recorded_tape.name
    tape_sha = runner.digest(recorded_tape)
    if launch.get("tape_sha256") != tape_sha:
        raise ValueError("reference tape hash mismatch")
    candidate = recorded_tape if tape is None else Path(tape).resolve()
    if runner.digest(candidate) != tape_sha:
        raise ValueError("candidate tape differs from reference; choose the matching route")
    # QAR100PadTape::sample consumes by Move, and traces its first sample
    # for that Move. Original CSV ticks are not replay scheduler ticks.
    controls = tape_rows(recorded_tape)
    pads, terminal, facts = scan(reference)
    if not re.fullmatch(r"[1-9][0-9]*", str(command[4])) or terminal["ticks"] > int(command[4]):
        raise ValueError("reference terminal exceeds its recorded launch cap")
    if json.dumps(proof.get("terminal"), sort_keys=True) != json.dumps(terminal, sort_keys=True):
        raise ValueError("verification/stdout terminal mismatch")
    if proof.get("last_sample") is not None and proof["last_sample"] != pads[max(pads)]:
        raise ValueError("verification last sample mismatch")
    trace_pin = proof.get("trace_sha256", proof.get("stderr_sha256"))
    if trace_pin is not None:
        if trace_pin != facts["trace_sha256"]:
            raise ValueError("reference trace hash mismatch")
        authenticity = "trace-hash-bound"
    else:
        if legacy_driver is None or runner.digest(Path(legacy_driver)) != launch.get("driver_sha256"):
            raise ValueError("legacy reference lacks trace hash; supply its pinned --legacy-driver")
        if proof.get("cleanup_complete") is not True or proof.get("strict_prefix_matched") is not True or proof.get("last_sample") is None:
            raise ValueError("legacy reference is incomplete or failed its prefix")
        authenticity = "legacy-driver-crosschecked-no-original-trace-hash"
    for row in pads.values():
        control = controls.get(row["move"])
        if control is None or control[1] != row["move"] or control[2:8] != row["pad"]:
            raise ValueError("pad observation does not match the pinned tape")
    if cap is not None and (type(cap) is not int or cap < 1):
        raise ValueError("positive integer cap required")
    end = min(facts["last_complete_native_tick"], cap or terminal["ticks"])
    selected = {move: row for move, row in pads.items() if row["tick"] <= end}
    if not selected:
        raise ValueError("no complete R100 pad-state prefix")
    through = selected[max(selected)]["tick"]
    if requested_through_tick is not None and requested_through_tick != through:
        raise ValueError(f"requested through-tick {requested_through_tick} is not the complete pad prefix {through}")
    result = dict(status="preflight-ready", through_tick=through, last_move=max(selected),
                  samples=len(selected), terminal=terminal, candidate_tape=str(candidate), tape_sha256=tape_sha,
                  authenticity=authenticity, reference=str(reference), launch_sha256=launch_sha,
                  verification_sha256=proof_sha, **facts)
    if observed_case is not None:
        observed_case = Path(observed_case).resolve()
        other_launch, _ = document(observed_case / "launch.json")
        if other_launch.get("tape_sha256") != tape_sha:
            raise ValueError("observed case belongs to a different tape")
        other, other_terminal, other_facts = scan(observed_case)
        actual = {move: row for move, row in other.items() if move in selected}
        comparison = compare.compare(selected, actual)
        comparison["strict_match"] = (comparison["right_covers_left_prefix"] and
            not comparison["first_difference_by_field"] and
            all(value["initial"] == 0 and value["first_change"] is None for value in comparison["timeline_offsets"].values()))
        result["observed_comparison"] = dict(comparison, terminal=other_terminal,
            verification_present=(observed_case / "verification.json").is_file(),
            evidence_status="offline-comparison-only-not-reference-authentication", **other_facts)
    result["seconds"] = time.perf_counter() - start
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path, required=True)
    parser.add_argument("--tape", type=Path)
    parser.add_argument("--cap", type=int)
    parser.add_argument("--legacy-driver", type=Path)
    parser.add_argument("--observed-case", type=Path)
    parser.add_argument("--requested-through-tick", type=int)
    parser.add_argument("--output", type=Path)
    args = vars(parser.parse_args())
    output = args.pop("output")
    try:
        result = plan_prefix(**args)
        payload = json.dumps(result, indent=2) + "\n"
        if output:
            with output.open("x", encoding="utf-8") as stream:
                stream.write(payload)
        print(payload, end="")
    except (ValueError, OSError, KeyError, TypeError) as error:
        parser.exit(1, str(error) + "\n")


if __name__ == "__main__":
    main()
