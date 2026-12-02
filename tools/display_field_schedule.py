"""Explicit native DWM QA inputs; never inferred from a historical pad tape."""
import hashlib
import json
from pathlib import Path
import shutil

MAGIC = "GODHAND_DWM_FIELD_TAPE_V1"
FIELDS = ("refresh_before", "refresh_after", "qpc_before_vblank", "qpc_vblank",
          "rate_numerator", "rate_denominator")


def valid(sample):
    return (all(type(sample.get(k)) is int and sample[k] >= 0 for k in FIELDS)
            and sample["refresh_after"] > sample["refresh_before"]
            and sample["qpc_vblank"] > sample["qpc_before_vblank"]
            and 0 < sample["rate_numerator"] <= 0xffffffff
            and 0 < sample["rate_denominator"] <= 0xffffffff
            and all(sample[k] <= 0xffffffffffffffff for k in FIELDS[:4]))


def rows(path):
    lines = Path(path).read_text(encoding="utf-8-sig").splitlines()
    header = lines[0].split() if lines else []
    if (len(header) != 2 or header[0] != MAGIC or len(header[1]) != 64
            or any(c not in "0123456789abcdef" for c in header[1])):
        raise ValueError("Invalid DWM sample tape provenance header")
    result = []
    for line in lines[1:]:
        parts = line.split()
        if len(parts) != 9 or any(not p.isascii() or not p.isdecimal() for p in parts):
            raise ValueError("Invalid DWM sample tape row")
        ordinal, tick, inter, *values = map(int, parts)
        sample = dict(zip(FIELDS, values))
        if ordinal != len(result) or not 0 < tick <= 0xffffffffffffffff or not 0 <= inter <= 32767 or not valid(sample):
            raise ValueError("Invalid DWM sample context/counter progression")
        result.append(dict(ordinal=ordinal, tick=tick, inter_mode=inter, **sample))
    if not 0 < len(result) <= 4096:
        raise ValueError("DWM tape requires 1..4096 explicit samples")
    return header[1], result


def extract(source, destination, tick, inter_mode, phase):
    """Bind one actual observed sample to an explicitly declared NEW QA context."""
    source, destination = Path(source), Path(destination)
    if destination.exists() or destination.resolve() == source.resolve():
        raise ValueError("Choose a fresh DWM tape destination")
    chosen = None
    for line in source.read_text(encoding="utf-8-sig").splitlines():
        for prefix in ("NATIVE_DISPLAY_FIELD ", "QA_DISPLAY_REFRESH_SAMPLE "):
            if not line.startswith(prefix):
                continue
            record = json.loads(line[len(prefix):])
            if prefix.startswith("NATIVE_"):
                if record.get("source") != "dwm-desktop-native-mapping":
                    continue
                record = dict(record, refresh_before=record.get("before"), refresh_after=record.get("after"))
            elif record.get("source") != 1 or record.get("mode") != "native-dwm":
                continue
            if record.get("status") == 0 and valid(record) and record["refresh_after"] & 1 == phase:
                chosen = {key: record[key] for key in FIELDS}
                break
        if chosen is not None:
            break
    if chosen is None:
        raise ValueError("No actual observed DWM sample for requested phase")
    if type(tick) is not int or not 0 < tick <= 0xffffffffffffffff or not 0 <= inter_mode <= 32767 or phase not in (0, 1):
        raise ValueError("Invalid explicit QA context")
    digest = hashlib.sha256(source.read_bytes()).hexdigest()
    text = f"{MAGIC} {digest}\n0 {tick} {inter_mode} " + " ".join(str(chosen[k]) for k in FIELDS) + "\n"
    destination.write_text(text, encoding="ascii")
    receipt = dict(source_log=str(source.resolve()), source_log_sha256=digest, sample=chosen,
                   tick=tick, inter_mode=inter_mode, phase=phase,
                   provenance="actual native DWM observation; explicitly rebound QA context; not historical pad-device evidence",
                   tape_sha256=hashlib.sha256(destination.read_bytes()).hexdigest())
    destination.with_suffix(destination.suffix + ".json").write_text(json.dumps(receipt, indent=2), encoding="utf-8")
    return receipt


def prepare(native, recorded, destination, command):
    # Never inherit a provider choice from a previous launch/reference.
    i = 5
    while i < len(command):
        if command[i] == "--qa-refresh-native":
            del command[i]
        elif command[i] == "--qa-refresh-recorded":
            del command[i:i + 2]
        else:
            i += 1
    if native and recorded:
        raise ValueError("DWM native measurement and recorded input are mutually exclusive")
    if native:
        command.append("--qa-refresh-native")
        return {"display_refresh": {"mode": "native-dwm", "origin": "new local desktop measurement, not historical pad input"}}
    if not recorded:
        return {}
    recorded = Path(recorded).resolve()
    digest, planned = rows(recorded)
    target = Path(destination) / "display-refresh-recorded.txt"
    shutil.copyfile(recorded, target)
    command.extend(["--qa-refresh-recorded", str(target)])
    return {"display_refresh": {"mode": "recorded-dwm", "tape": str(target),
            "tape_sha256": hashlib.sha256(target.read_bytes()).hexdigest(), "source_log_sha256": digest,
            "planned": planned, "origin": "explicit QA sample replay; no historical pad-device attribution"}}


def verify(destination, metadata):
    setting = metadata.get("display_refresh")
    if not setting:
        return {}
    samples, latched, ends = [], [], []
    for line in (Path(destination) / "stderr.log").read_text(encoding="utf-8", errors="replace").splitlines():
        for prefix, output in (("QA_DISPLAY_REFRESH_SAMPLE ", samples), ("NATIVE_DISPLAY_FIELD_LATCH ", latched), ("QA_DISPLAY_REFRESH_END ", ends)):
            if line.startswith(prefix):
                output.append(json.loads(line[len(prefix):]))
    if len(ends) != 1 or ends[0]["mode"] != setting["mode"]:
        raise ValueError("Missing/ambiguous DWM sample completion receipt")
    if len(samples) != len(latched) or ends[0]["consumed"] != len(samples):
        raise ValueError("DWM sample/latch consumption mismatch")
    expected_source = 1 if setting["mode"] == "native-dwm" else 2
    for ordinal, (sample, latch) in enumerate(zip(samples, latched)):
        if (not valid(sample) or sample.get("status") != 0 or sample.get("source") != expected_source
                or sample.get("mode") != setting["mode"] or sample.get("ordinal") != ordinal):
            raise ValueError("Failed/unverified DWM sample")
        keys = (*FIELDS, "tick", "ordinal", "inter_mode", "source", "status")
        if any(sample[k] != latch.get(k) for k in keys):
            raise ValueError("DWM sample differs from actual host latch")
        expected = sample["refresh_after"] & 1 if sample["inter_mode"] == 1 else 1
        if latch.get("work214") != expected or latch.get("native_parity") != sample["refresh_after"] & 1:
            raise ValueError("DWM Work214 readback mismatch")
    if expected_source == 2:
        if ends[0].get("planned") != len(setting["planned"]):
            raise ValueError("DWM planned sample count mismatch")
        if ends[0].get("source_log_sha256") != setting["source_log_sha256"]:
            raise ValueError("DWM source evidence mismatch")
        if len(samples) != len(setting["planned"]) or any(any(s[k] != p[k] for k in p) for s, p in zip(samples, setting["planned"])):
            raise ValueError("DWM recorded context/sample mismatch or unconsumed rows")
    return {"display_refresh": {"mode": setting["mode"], "status": "matched" if samples else "not-reached",
            "consumed": len(samples), "samples": samples, "readbacks": latched, "end": ends[0]}}
