"""Select a real observed DWM phase for an explicit new QA call/context."""
import argparse
from pathlib import Path
from display_field_schedule import extract

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--destination", type=Path, required=True)
    parser.add_argument("--tick", type=int, required=True)
    parser.add_argument("--inter-mode", type=int, required=True)
    parser.add_argument("--phase", type=int, choices=(0, 1), required=True)
    args = parser.parse_args()
    try:
        extract(args.source, args.destination, args.tick, args.inter_mode, args.phase)
    except (OSError, ValueError, KeyError) as error:
        parser.exit(1, f"{error}\n")
