"""Read-only source/build identity checks; no gameplay acceptance or execution."""
import argparse
import importlib.util
import json
from pathlib import Path
import sys

# Share the existing receipt path, hash and successful-step policy.
spec = importlib.util.spec_from_file_location(
    'milestone_identity', Path(__file__).with_name('record-native-milestone.py'))
proof = importlib.util.module_from_spec(spec)
spec.loader.exec_module(proof)
require, digest = proof.require, proof.digest


def read(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'))


def checked(path, sha):
    require(isinstance(sha, str) and len(sha) == 64 and digest(Path(path)) == sha,
            'File hash differs: ' + str(path))


def mapping(report, manifest, label):
    values = report.get('source_sha256')
    require(isinstance(values, dict) and values, label + ': missing source hashes')
    for name, sha in values.items():
        require(manifest.get(name) == sha, label + ': source differs: ' + name)
    return len(values)


def compile_inputs(report, snapshot):
    for row in report.get('steps', []):
        for value in row.get('command', []):
            path = Path(value)
            if value.startswith('-') or path.suffix.lower() not in ('.c', '.cc', '.cpp', '.cxx'):
                continue
            path = path if path.is_absolute() else snapshot / path
            name = path.resolve().relative_to(snapshot).as_posix()
            require(name in report['source_sha256'], 'Compiled input absent from source map: ' + name)


def native(path, snapshot, manifest):
    from native_build_evidence import verified_test_output
    report = read(path)
    require(report.get('status') in ('passed', 'focused-passed'), 'Native suite did not pass')
    count = mapping(report, manifest, 'native')
    compile_inputs(report, snapshot)
    require(report.get('initial_source_sha256') == report['source_sha256'],
            'Native initial/final source hashes differ or are missing')
    require(Path(report.get('project', '')).resolve() == snapshot and
            Path(report.get('subprocess_cwd', '')).resolve() == snapshot,
            'Native project/cwd differs from snapshot')
    names = proof.steps(report, 'native')
    tests = 0
    for row in report['steps']:
        for source in row.get('compiled_sources', []):
            relative = Path(source['path']).resolve().relative_to(snapshot).as_posix()
            require(manifest.get(relative) == source.get('sha256'),
                    'Native compiled source identity differs: ' + relative)
        if not row['name'].startswith('test-'):
            continue
        require(row.get('process_executed') is True and not row.get('identity_error'),
                'Native test was not executed: ' + row['name'])
        require(Path(row.get('cwd', '')).resolve() == snapshot, 'Native test cwd differs')
        command = row.get('command', [])
        if command and Path(command[0]).suffix.lower() == '.exe':
            actual, built = row.get('execution_executable'), row.get('compiled_executable')
            require(isinstance(actual, dict) and isinstance(built, dict) and
                    actual.get('path') == built.get('path') == command[0] and
                    actual.get('sha256') == built.get('sha256') and
                    actual.get('size') == built.get('size') and
                    isinstance(actual.get('sha256'), str) and len(actual['sha256']) == 64,
                    'Native execution/build identity differs: ' + row['name'])
            require(row.get('compiled_sources') and built.get('sources') == row['compiled_sources'],
                    'Native test has no matching compiled source identity')
        if "test_output" in row:
            verified_test_output(row, report["initial_source_sha256"])
        tests += 1
    require(tests > 0, 'Native report has no executed tests')
    return dict(path=str(path), sha256=digest(path), status=report['status'],
                source_inputs=count, steps=len(names), executed_tests=tests)


def windows(path, snapshot, manifest):
    receipt = read(path)
    require(receipt.get('report_fresh') is True and receipt.get('returncode') == 0,
            'Windows receipt is not a fresh successful build')
    report_path = path.parent / 'build-report.json'
    checked(report_path, receipt.get('report_sha256'))
    report = read(report_path)
    require(report.get('status') == 'built' and report.get('target') == receipt.get('target'),
            'Windows report target/status differs')
    count = mapping(report, manifest, 'windows')
    compile_inputs(report, snapshot)
    proof.steps(report, 'windows')
    sha = receipt.get('executable_sha256')
    require(sha == report.get('executable_sha256'), 'Windows executable identities differ')
    executable = Path(receipt.get('archived_executable', ''))
    require(executable.is_file(), 'Windows archived executable is missing')
    checked(executable, sha)
    if report.get('archived_executable'):
        require(Path(report['archived_executable']).resolve() == executable.resolve(),
                'Windows report archive path differs')
    return dict(path=str(path), sha256=digest(path), target=receipt['target'],
                source_inputs=count, executable=str(executable), executable_sha256=sha)


def launch(path, receipts):
    value = read(path)
    command = value.get('argv', value.get('command'))
    require(isinstance(command, list) and command and isinstance(command[0], str),
            'Launch has no executable command')
    sha = value.get('exe_sha256')
    if sha is None:
        hashes = value.get('input_sha256', {})
        require(isinstance(hashes, dict), 'Legacy launch hashes are malformed')
        sha = hashes.get(command[0])
    checked(Path(command[0]), sha)
    matches = [r for r in receipts if r['executable_sha256'] == sha and
               Path(r['executable']).resolve() == Path(command[0]).resolve()]
    require(matches, 'Launch executable does not bind a supplied build receipt')
    if value.get('cpu_build_receipt_sha256'):
        require(any(r['target'] == 'startup-cpu-qa' and
                    r['sha256'] == value['cpu_build_receipt_sha256'] for r in receipts),
                'Launch CPU receipt differs')
    return dict(path=str(path), sha256=digest(path), target=matches[0]['target'],
                executable_sha256=sha, schema='argv' if 'argv' in value else 'legacy-command')


def verify(snapshot, native_reports=(), windows_receipts=(), launches=()):
    snapshot = Path(snapshot).resolve()
    receipt_path = snapshot / 'analysis/source-snapshot.json'
    receipt = read(receipt_path)
    require(Path(receipt.get('snapshot', '')).resolve() == snapshot, 'Snapshot path differs')
    require(receipt.get('status') == 'copied-exact-bytes; not-yet-built-or-tested',
            'Unknown snapshot status')
    manifest = receipt.get('source_sha256')
    require(isinstance(manifest, dict) and manifest, 'Snapshot has no source hashes')
    for name, sha in manifest.items():
        checked(proof.source_path(snapshot, name), sha)
    result = dict(status='verified-build-source-identities', scope='No gameplay acceptance',
                  snapshot=str(snapshot), snapshot_sha256=digest(receipt_path),
                  authored_files=len(manifest))
    result['native'] = [native(Path(p).resolve(), snapshot, manifest) for p in native_reports]
    result['windows'] = [windows(Path(p).resolve(), snapshot, manifest) for p in windows_receipts]
    result['launches'] = [launch(Path(p).resolve(), result['windows']) for p in launches]
    # Reject mutation during the check as well as a stale initial receipt.
    for name, sha in manifest.items():
        checked(proof.source_path(snapshot, name), sha)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--snapshot', required=True, type=Path)
    parser.add_argument('--native-report', action='append', default=[], type=Path)
    parser.add_argument('--windows-receipt', action='append', default=[], type=Path)
    parser.add_argument('--launch', action='append', default=[], type=Path)
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    if args.output.exists():
        parser.error('--output must be fresh')
    try:
        result = verify(args.snapshot, args.native_report, args.windows_receipt, args.launch)
    except (ValueError, OSError, KeyError, TypeError) as error:
        result = dict(status='rejected-build-source-identities', error=str(error),
                      scope='No gameplay acceptance')
    with args.output.open('x', encoding='utf-8') as stream:
        json.dump(result, stream, indent=2)
        stream.write('\n')
    print(json.dumps(result))
    return 0 if result['status'] == 'verified-build-source-identities' else 1


if __name__ == '__main__':
    raise SystemExit(main())
