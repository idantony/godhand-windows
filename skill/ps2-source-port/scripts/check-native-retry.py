"""Check private QA retry scheduling/request evidence, not gameplay or real keys."""
import argparse
import json
import re


LIMIT = ("Private QA scheduling and input-request evidence only. Ordinary completion, "
         "rendered images and physical controller input remain unverified.")
REQUEST = re.compile(rb"QA_(?:R[0-9a-fA-F]{3}_)?REQUEST_RETRY tick=(\d+) buttons=([0-9a-fA-F]+)\s*$")


def integer(value):
    if type(value) is not int or value < 0:
        raise ValueError("expected nonnegative integer")
    return value


def check(lines, request_mask=0x1000, input_mask=0x40):
    """Read once; keep only the latest paired probes and one active retry."""
    if not integer(request_mask) or not integer(input_mask):
        raise ValueError("input masks must be positive")
    state = resources = active = None
    receipts = []
    for line in lines:
        if line.startswith(b"QA_") and line.partition(b" ")[0].endswith(b"_REQUEST_RETRY"):
            match = REQUEST.fullmatch(line)
            if not match or active:
                raise ValueError("malformed or overlapping retry request")
            tick, buttons = int(match[1]), int(match[2], 16)
            if (not state or not resources or state["tick"] != tick or
                    resources["tick"] != tick or resources["retry_ready"] != 1 or
                    state["state"] != 4 or state["phase"] != 0 or
                    state["frontier"] != "00000000" or state["player"][0] != 0 or
                    buttons != request_mask):
                raise ValueError("request lacks same-tick ready menu, zero HP, or exact mask")
            active = dict(room=state["room"], request_tick=tick,
                          before=resources["continue_count"], step=0,
                          input_tick=None, continue_tick=None, states=[])
            continue
        if line.startswith(b"QA_NATIVE_STATE "):
            row = json.loads(line.split(b" ", 1)[1])
            for key in ("tick", "room", "state", "phase"):
                integer(row[key])
            if state and row["tick"] <= state["tick"]:
                raise ValueError("duplicate or reordered native frame")
            player, buttons = row["player"], row["input"]
            if (not isinstance(player, list) or not player or
                    not isinstance(buttons, list) or len(buttons) < 2):
                raise ValueError("invalid player/input probe")
            integer(player[0])
            integer(buttons[0])
            integer(buttons[1])
            if active:
                if (row["tick"] != state["tick"] + 1 or row["room"] != active["room"] or
                        row["phase"] != 0 or row["frontier"] != "00000000" or
                        not resources or resources["tick"] != state["tick"]):
                    raise ValueError("missing paired frame, changed room, or native frontier")
                if row["tick"] == active["request_tick"] + 1:
                    if (buttons[0] & input_mask != input_mask or
                            buttons[1] & input_mask != input_mask):
                        raise ValueError("next frame lacks logged held/pressed input mask")
                    active["input_tick"] = row["tick"]
                step, current = active["step"], row["state"]
                expected = (4, 5, 3, 4)
                if current != expected[step]:
                    if step == 3 or current != expected[step + 1]:
                        raise ValueError("retry state order must be 4 -> 5 -> 3 -> 4")
                    if not active["continue_tick"]:
                        raise ValueError("reload began before continue_count increment")
                    active["step"] = step = step + 1
                    active["states"].append([current, row["tick"]])
                if step < 2 and player[0] != 0:
                    raise ValueError("HP restored before reload initialization")
                if step == 3 and player[0] <= 0:
                    raise ValueError("resumed gameplay has no restored HP")
            state = row
        elif line.startswith(b"QA_REPLAY_RESOURCES "):
            row = json.loads(line.split(b" ", 1)[1])
            for key in ("tick", "continue_count", "retry_ready"):
                integer(row[key])
            if row["retry_ready"] not in (0, 1) or not state or row["tick"] != state["tick"]:
                raise ValueError("resource probe lacks matching native frame")
            if resources and row["tick"] <= resources["tick"]:
                raise ValueError("duplicate or reordered resource probe")
            if active:
                count = row["continue_count"]
                if count == active["before"] + 1:
                    if not active["input_tick"] or row["retry_ready"]:
                        raise ValueError("continue increment lacks input or menu consumption")
                    if active["continue_tick"] is None:
                        active["continue_tick"] = row["tick"]
                elif count != active["before"] or active["continue_tick"]:
                    raise ValueError("continue_count must increase exactly once and remain stable")
                if active["step"] == 3:
                    receipts.append(dict(room=active["room"], request_tick=active["request_tick"],
                                         input_tick=active["input_tick"],
                                         continue_tick=active["continue_tick"],
                                         continue_before=active["before"], continue_after=count,
                                         reload_states=active["states"], restored_hp=state["player"][0]))
                    active = None
            resources = row
    if active or not receipts:
        raise ValueError("retry evidence incomplete or absent")
    return receipts


def main():
    parser = argparse.ArgumentParser(description=__doc__, epilog=LIMIT)
    parser.add_argument("log")
    parser.add_argument("--request-mask", type=lambda x: int(x, 0), default=0x1000)
    parser.add_argument("--input-mask", type=lambda x: int(x, 0), default=0x40)
    args = parser.parse_args()
    try:
        with open(args.log, "rb") as stream:
            receipts = check(stream, args.request_mask, args.input_mask)
    except (ValueError, KeyError, TypeError, OSError) as error:
        parser.exit(1, "retry evidence rejected: %s\n%s\n" % (error, LIMIT))
    print(json.dumps(dict(schema=1, evidence="private_qa_retry_request", limitations=LIMIT,
                          request_mask=args.request_mask, input_mask=args.input_mask,
                          retries=receipts)))


if __name__ == "__main__":
    main()
