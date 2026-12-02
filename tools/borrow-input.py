"""Borrow one existing input by file symlink, without changing source metadata.

Hardlink creation changes the source's NT ChangeTime and invalidates active
input pins/hash caches. Never fall back to hardlinks, copies or attributes.
This verifies the link identity, not the source's content provenance.
"""
import argparse
import json
import os
from pathlib import Path


def borrow_input(source, destination):
    source = Path(source).resolve(strict=True)
    if not source.is_file():
        raise ValueError('Borrowed input must be an existing regular file')
    destination = Path(destination).absolute()
    if os.path.lexists(destination):
        raise FileExistsError('Borrowed destination already exists: ' + str(destination))
    # Parent must already exist; never create or rewrite an input directory.
    destination = destination.parent.resolve(strict=True) / destination.name
    try:
        os.symlink(source, destination, target_is_directory=False)
    except OSError as error:
        raise OSError('File symlink creation failed; enable Windows Developer Mode or '
                      'use a symlink-capable account. No hardlink/copy fallback: ' + str(error)) from error
    if not destination.is_symlink() or not os.path.samefile(source, destination):
        raise ValueError('Borrowed symlink does not identify the selected source')
    return dict(source=str(source), destination=str(destination), method='file-symlink',
                identity_verified=True, content_authenticated=False)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--destination', type=Path, required=True)
    args = parser.parse_args()
    try:
        result = borrow_input(args.source, args.destination)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
