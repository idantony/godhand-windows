"""Check emitted tick checkpoints in an archived or live native replay."""

import argparse
import json
from dataclasses import dataclass
from pathlib import Path
import shutil
import subprocess
import sys

LIVE_CHECKPOINT_FAILURE = 65


@dataclass(frozen=True)
class Checkpoint:
    event: bytes
    fields: tuple
    tick: int

    def observed_tick(self, line):
        tokens = line.split()
        if not tokens or tokens[0] != self.event:
            return None
        fields = dict(part.split(b"=", 1) for part in tokens[1:] if b"=" in part)
        if any(fields.get(name) != value for name, value in self.fields):
            return None
        tick = fields.get(b"tick", b"")
        if not tick.isdigit():
            raise ValueError(f"{self.event.decode()} emitted an invalid tick")
        return int(tick)


def checkpoint(argument):
    selector, separator, tick = argument.rpartition("@")
    tokens = selector.encode().split()
    if not separator or not tokens or not tick.isascii() or not tick.isdecimal():
        raise argparse.ArgumentTypeError("use 'EVENT key=value @TICK'")
    fields = tuple(tuple(token.split(b"=", 1)) for token in tokens[1:])
    if any(len(field) != 2 or not all(field) or field[0] == b"tick" for field in fields):
        raise argparse.ArgumentTypeError("checkpoint selectors must be key=value fields other than tick")
    return Checkpoint(tokens[0], fields, int(tick))


class CleanStartupCard:
    """Validate only the ordinary native startup prefix through first title."""

    def __init__(self):
        self.tick = 0
        self.complete = False
        self.scan_observed = False

    @staticmethod
    def object_fields(pairs):
        fields = {}
        for key, value in pairs:
            if key in fields:
                raise ValueError(f"duplicate JSON field {key}")
            fields[key] = value
        return fields

    def observe(self, line, line_number):
        if self.complete:
            return
        parts = line.split(maxsplit=1)
        if not parts or parts[0] != b"NATIVE_INPUT":
            return
        context = f"NATIVE_INPUT line {line_number}"
        try:
            record = json.loads(parts[1], object_pairs_hook=self.object_fields)
            tick = record["tick"]
            live = record["title"]["live"]
            phase = record["card"]["phase"]
            subphase = record["card"]["subphase"]
            if (type(tick) is not int or tick != self.tick + 1 or
                    type(live) is not int or live not in (0, 1) or
                    type(phase) is not int or phase < 0 or
                    type(subphase) is not int or subphase < 0):
                raise ValueError("invalid startup schema or noncontiguous tick")
        except (IndexError, KeyError, TypeError, ValueError) as error:
            raise ValueError(f"{context}: invalid startup sample (expected tick {self.tick + 1}): {error}") from error
        self.tick = tick
        if live == 0 and phase == 3:
            raise ValueError(f"{context} tick {tick}: startup card phase3 subphase {subphase} before first title")
        if live == 0 and phase == 2:
            self.scan_observed = True
        if live == 1:
            if not self.scan_observed:
                raise ValueError(f"{context} tick {tick}: title reached without a pre-title card scan")
            self.complete = True
            print(f"clean startup card matched first title at tick {tick}", file=sys.stderr)

    def finish(self):
        if not self.complete:
            raise ValueError(f"missing first title in contiguous NATIVE_INPUT startup (last tick {self.tick})")


def check(stream, checkpoints, copy=None, require_clean_startup_card=False):
    startup = CleanStartupCard() if require_clean_startup_card else None
    pending = iter(checkpoints)
    expected = next(pending, None)
    for line_number, line in enumerate(stream, 1):
        if copy is not None:
            copy.write(line)
        if startup is not None:
            startup.observe(line, line_number)
        if expected is not None:
            actual = expected.observed_tick(line)
            if actual is not None:
                event = expected.event.decode()
                if actual != expected.tick:
                    raise ValueError(f"{event} expected at tick {expected.tick}, observed at {actual}")
                print(f"{event} matched tick {actual}", file=sys.stderr)
                expected = next(pending, None)
        if expected is None and (startup is None or startup.complete):
            return
    if startup is not None:
        startup.finish()
    if expected is not None:
        raise ValueError(f"missing {expected.event.decode()} at tick {expected.tick}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--expect", type=checkpoint, action="append", default=[],
                        help="ordered first occurrence, e.g. 'QA_SAVE_MAP room=0020 phase=21 @553'")
    parser.add_argument("--require-clean-startup-card", action="store_true",
                        help="check God Hand's card scan and reject a warning before the first title")
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument("--log", type=Path, help="check an existing native replay stderr log")
    source.add_argument("--stderr", type=Path,
                        help="capture live stderr in a fresh file; checkpoint failure exits 65")
    parser.add_argument("--stdout", type=Path, help="capture live stdout; the path must be fresh")
    parser.add_argument("command", nargs=argparse.REMAINDER)
    args = parser.parse_args()
    if not args.expect and not args.require_clean_startup_card:
        parser.error("provide --expect or --require-clean-startup-card")
    command = args.command[1:] if args.command[:1] == ["--"] else args.command
    if args.log:
        if args.stdout or command:
            parser.error("--log does not take a child command or --stdout")
        try:
            with args.log.open("rb") as stream:
                check(stream, args.expect, require_clean_startup_card=args.require_clean_startup_card)
        except (OSError, ValueError) as error:
            print(f"Replay checkpoint failed: {error}", file=sys.stderr)
            return 1
        return 0
    if not args.stdout or not command:
        parser.error("live checks need --stdout and a child command after --")
    try:
        with args.stdout.open("xb") as stdout, args.stderr.open("xb") as stderr:
            with subprocess.Popen(command, stdout=stdout, stderr=subprocess.PIPE) as child:
                try:
                    check(child.stderr, args.expect, copy=stderr,
                          require_clean_startup_card=args.require_clean_startup_card)
                    shutil.copyfileobj(child.stderr, stderr)
                except (OSError, ValueError, KeyboardInterrupt):
                    child.kill()
                    raise
                return child.wait()
    except ValueError as error:
        print(f"Replay checkpoint failed: {error}", file=sys.stderr)
        return LIVE_CHECKPOINT_FAILURE
    except OSError as error:
        print(f"Could not run replay: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
