"""Identify and restore archived Windows link objects without trusting shared paths.

No compilation or linking is performed. Old reports require a rebuild. A cache
recipe key locates bytes; the archived content SHA independently authenticates them.
"""
import argparse
import base64
import errno
import hashlib
import json
import os
from pathlib import Path
import shutil
import time

from compiled_objects import ObjectCache
from compiler_response import write_response_file


class BuildDirectoryLock:
    """OS-held target lock, automatically released even if a writer is killed.

    Keep the lock container in place: unlinking it lets two writers lock different
    files under the same name. All writers must use this build entry point.
    """
    def __init__(self, directory, *, wait=False, on_wait=None):
        self.path = Path(directory) / '.windows-build.lock'
        self.wait = wait
        self.on_wait = on_wait

    def __enter__(self):
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.stream = self.path.open('a+b')
        self.stream.seek(0, os.SEEK_END)
        if not self.stream.tell():
            self.stream.write(b'\0')
            self.stream.flush()
        try:
            announced = False
            while True:
                self.stream.seek(0)
                try:
                    if os.name == 'nt':
                        import msvcrt
                        msvcrt.locking(self.stream.fileno(), msvcrt.LK_NBLCK, 1)
                    else:
                        import fcntl
                        fcntl.flock(self.stream.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
                    break
                except OSError as error:
                    if error.errno not in (errno.EACCES, errno.EAGAIN, errno.EDEADLK):
                        raise
                    if not self.wait:
                        raise SystemExit('Windows build target already owned: ' + str(self.path))
                    if not announced:
                        print('Waiting for shared build directory ' + str(self.path.parent), flush=True)
                        announced = True
                        if self.on_wait:
                            self.on_wait()
                            continue  # Retry the same OS lock immediately after the one-shot work.
                    time.sleep(0.25)
        except BaseException:
            self.stream.close()
            raise
        return self

    def __exit__(self, *error):
        # Closing releases the OS lock; leave its stable container untouched.
        self.stream.close()


def file_sha256(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def capture_link_inputs(response, arguments, objects, cache_root):
    """Capture ordered explicit inputs and small exact rsp; never archive objects."""
    inputs = []
    for index, argument in enumerate(arguments):
        path = Path(str(argument))
        if str(path) not in objects:
            if path.suffix.lower() in ('.o', '.obj'):
                raise ValueError('Unidentified explicit link object: ' + str(path))
            continue
        inputs.append({'argument_index': index, 'path': str(path),
                       'sha256': file_sha256(path), 'size': path.stat().st_size,
                       'object_cache_key': objects[str(path)]})
    if not inputs:
        raise ValueError('No identified link objects')
    data = Path(response['path']).read_bytes()
    if hashlib.sha256(data).hexdigest() != response['sha256']:
        raise ValueError('Link response changed during capture')
    return {'version': 1, 'arguments': list(map(str, arguments)),
            'response_base64': base64.b64encode(data).decode('ascii'),
            'response_sha256': response['sha256'], 'inputs': inputs,
            'object_cache_root': str(cache_root),
            'scope': 'Explicit compiled objects; SDK/toolchain libraries remain external build dependencies'}


def verify_link_inputs(manifest, response_path):
    """Reject an object or response changed since the pre-link capture."""
    if file_sha256(response_path) != manifest['response_sha256']:
        raise ValueError('Link response changed during link; rebuild required')
    for item in manifest['inputs']:
        if file_sha256(item['path']) != item['sha256']:
            raise ValueError('Link input changed during link; rebuild required: ' + item['path'])


def archive_link_response(report, destination):
    manifest = report.get('link_inputs')
    if manifest is None:
        return {'status': 'legacy-rebuild-required'}
    data = base64.b64decode(manifest['response_base64'], validate=True)
    if hashlib.sha256(data).hexdigest() != manifest['response_sha256']:
        raise ValueError('Archived response digest mismatch')
    path = Path(destination) / 'link.rsp'
    with path.open('xb') as stream:
        stream.write(data)
    return {'status': 'identified', 'path': str(path), 'sha256': manifest['response_sha256']}


def restore_link_inputs(report, destination):
    """Resolve every object before publishing a fresh private directory.

    Replaced shared objects are ignored. A missing/corrupt/different cache entry
    requires rebuilding the archived source, never accepting another same-name file.
    """
    manifest = report.get('link_inputs')
    if not manifest or manifest.get('version') != 1:
        raise ValueError('Legacy/unrecognized report: exact link inputs unavailable; rebuild required')
    destination = Path(destination)
    if destination.exists():
        raise ValueError('Restore destination must be new')
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.mkdir()
    arguments = list(manifest['arguments'])
    try:
        archive_link_response(report, destination)
        cache = ObjectCache(Path(manifest['object_cache_root']))
        for ordinal, item in enumerate(manifest['inputs']):
            index = item['argument_index']
            if arguments[index] != item['path']:
                raise ValueError('Link input argument identity mismatch')
            target = destination / ('%04d-' % ordinal + Path(item['path']).name)
            source = Path(item['path'])
            if source.is_file() and file_sha256(source) == item['sha256']:
                shutil.copyfile(source, target)
            elif not item['object_cache_key'] or not cache.restore(item['object_cache_key'], target):
                raise ValueError('Original link input unavailable; rebuild required: ' + item['path'])
            if file_sha256(target) != item['sha256'] or target.stat().st_size != item['size']:
                raise ValueError('Original link input digest mismatch; rebuild required: ' + item['path'])
            arguments[index] = str(target.resolve())
        output_index = arguments.index('-o') + 1
        arguments[output_index] = str((destination / Path(arguments[output_index]).name).resolve())
        # Original rsp remains evidence; restored objects and output are private.
        response = write_response_file(destination / 'restored-link.rsp', arguments)
        return {'response': response, 'inputs': manifest['inputs'],
                'output': arguments[output_index]}
    except Exception:
        # Only our newly created directory is removed; never shared source/cache.
        shutil.rmtree(destination)
        raise


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('receipt', type=Path)
    parser.add_argument('destination', type=Path)
    args = parser.parse_args()
    receipt = json.loads(args.receipt.read_text(encoding='utf-8'))
    report_path = args.receipt.parent / 'build-report.json'
    if receipt.get('returncode') != 0 or file_sha256(report_path) != receipt.get('report_sha256'):
        parser.error('Receipt/report identity mismatch or unsuccessful build')
    try:
        result = restore_link_inputs(json.loads(report_path.read_text(encoding='utf-8')), args.destination)
    except (OSError, ValueError, KeyError) as error:
        parser.error(str(error))
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
