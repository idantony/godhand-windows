"""Verify exact CPU build equivalence while preserving the original execution identity."""
import argparse
import importlib.util
import json
from pathlib import Path

spec = importlib.util.spec_from_file_location(
    'cpu_equivalence_build_identity', Path(__file__).with_name('verify-build-source.py'))
identity = importlib.util.module_from_spec(spec)
spec.loader.exec_module(identity)


def verify(current_snapshot, current_receipt, executed_snapshot, executed_receipt,
           launches, native_reports=()):
    current_snapshot, executed_snapshot = Path(current_snapshot).resolve(), Path(executed_snapshot).resolve()
    current_receipt, executed_receipt = Path(current_receipt).resolve(), Path(executed_receipt).resolve()
    identity.require(launches, 'At least one original launch is required')
    for receipt in (current_receipt, executed_receipt):
        identity.require(identity.read(receipt).get('target') == 'startup-cpu-qa',
                         'Only startup-cpu-qa receipts are supported')
    current = identity.verify(current_snapshot, native_reports=native_reports,
                              windows_receipts=[current_receipt])
    executed = identity.verify(executed_snapshot, windows_receipts=[executed_receipt], launches=launches)
    new_build, old_build = current['windows'][0], executed['windows'][0]
    identity.require(new_build['executable_sha256'] == old_build['executable_sha256'],
                     'CPU EXE bytes differ; run the current executable normally')
    new_map = identity.read(current_receipt.parent / 'build-report.json')['source_sha256']
    old_map = identity.read(executed_receipt.parent / 'build-report.json')['source_sha256']
    identity.require(new_map == old_map, 'Complete CPU compile-source maps differ; rerun required')
    for path in launches:
        launch = identity.read(Path(path))
        for key in ('receipt_sha256', 'cpu_build_receipt_sha256'):
            if key in launch:
                identity.require(launch[key] == old_build['sha256'], 'Original launch receipt hash differs')
        if launch.get('receipt'):
            identity.require(Path(launch['receipt']).resolve() == executed_receipt,
                             'Original launch receipt path differs')
    new_source = identity.read(current_snapshot / 'analysis/source-snapshot.json')
    old_source = identity.read(executed_snapshot / 'analysis/source-snapshot.json')
    a, b = new_source['source_sha256'], old_source['source_sha256']
    differences = [dict(path=name, current_sha256=a.get(name), executed_sha256=b.get(name))
                   for name in sorted(a.keys() | b.keys()) if a.get(name) != b.get(name)]
    return dict(status='verified-exact-cpu-execution-equivalence', no_new_run=True,
        current_source=dict(snapshot=str(current_snapshot), snapshot_sha256=current['snapshot_sha256'],
            head=new_source.get('clean_git_head', {}).get('head'), build=new_build),
        executed_source=dict(snapshot=str(executed_snapshot), snapshot_sha256=executed['snapshot_sha256'],
            head=old_source.get('clean_git_head', {}).get('head'), build=old_build),
        original_launches=executed['launches'], authored_diff=differences,
        cpu_compile_source_maps_identical=True, cpu_compiled_sources=len(new_map),
        cpu_executable_sha256=new_build['executable_sha256'], current_native=current['native'],
        historical_native_suite_status_not_reclassified=True,
        scope='Exact CPU bytes/compiled inputs only. Original process paths remain original; '
              'no new gameplay, GPU, audio or operating-system environment validation.')


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('current-snapshot', 'current-receipt', 'executed-snapshot', 'executed-receipt'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--launch', type=Path, action='append', required=True)
    parser.add_argument('--native-report', type=Path, action='append', default=[],
                        help='optional current-source passed/focused-passed report; never upgrades old suites')
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args(argv)
    if args.output.exists():
        parser.error('--output must be fresh')
    try:
        result = verify(args.current_snapshot, args.current_receipt, args.executed_snapshot,
                        args.executed_receipt, args.launch, args.native_report)
    except (ValueError, OSError, KeyError, TypeError) as error:
        result = dict(status='rejected-cpu-execution-equivalence', no_new_run=True, error=str(error))
    with args.output.open('x', encoding='utf-8') as stream:
        json.dump(result, stream, indent=2)
        stream.write('\n')
    print(json.dumps(result))
    return 0 if result['status'] == 'verified-exact-cpu-execution-equivalence' else 1


if __name__ == '__main__':
    raise SystemExit(main())
