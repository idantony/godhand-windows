"""Replay an exported ordinary empty-card window, comparing every raw/state field."""
import argparse
from contextlib import closing
import importlib.util
import json
import math
import os
from pathlib import Path
import stat
import subprocess
import tempfile


def module(name, filename):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(filename))
    result = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(result)
    return result


cpu = module('ordinary_cpu_helpers', 'replay-startup-cpu-case.py')
archive = module('ordinary_build_helpers', 'replay-r100-newgame-cpu-case.py')
exporter = module('ordinary_export_check', 'export-ordinary-input-tape.py')
watch = cpu.watch


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read(path):
    return json.loads(Path(path).read_bytes())


def checked_export(reference):
    """Re-derive the export from authenticated ordinary logs, without editing it."""
    source = read(reference / 'source.json')
    require('window-port.txt_sha256' in source,
            'ordinary equivalence requires exported window-port.txt companion data')
    process = Path(source['source_process']).resolve()
    require(cpu.digest(process) == source['process_sha256'], 'ordinary process receipt changed')
    with tempfile.TemporaryDirectory() as directory:
        derived = Path(directory) / 'derived'
        observed = exporter.export(process, derived)
        require(observed == source, 'export source receipt differs from the ordinary recording')
        names = ['input.txt', 'comparison-reference.log']
        names.append('window-port.txt')
        for name in names:
            require((reference / name).read_bytes() == (derived / name).read_bytes(),
                    'export differs from the ordinary recording: ' + name)
    return source, process, read(process)


def window_ports(path, ticks):
    data = path.read_bytes()
    require(data.endswith(b'\n'), 'truncated window port tape')
    rows = []
    for line in data.decode('ascii').splitlines():
        fields = line.split()
        require(len(fields) == 3 and all(f.isdecimal() for f in fields), 'invalid window port row')
        tick, focused, connected = map(int, fields)
        require(tick == len(rows) and focused in (0, 1) and connected in (0, 1),
                'window port ticks or state invalid')
        rows.append((focused, connected))
    require(len(rows) == ticks, 'window port tape length differs from input tape')
    return rows


def port_changes(rows):
    previous = (1, 1)
    changes = 0
    for row in rows:
        if row != previous:
            changes += 1
        previous = row
    return changes


def empty_profile_identity(path):
    info = path.lstat()
    require(stat.S_ISDIR(info.st_mode) and not path.is_symlink() and
            not (getattr(info, 'st_file_attributes', 0) & 0x400),
            'CPU profile must be a real directory, not a reparse point')
    require(not any(path.iterdir()), 'CPU profile must remain empty')
    return {'device': info.st_dev, 'inode': info.st_ino}


def matching_builds(snapshot, cpu_receipt, main_receipt, ordinary_hash):
    executable, receipt = archive.pinned_build(cpu_receipt)
    _, main = archive.pinned_build(main_receipt, 'native')
    require(main['executable_sha256'] == ordinary_hash, 'ordinary executable differs from main receipt')
    manifest = read(snapshot)['source_sha256']
    files = [read(p.parent / 'build-report.json')['source_sha256']
             for p in (cpu_receipt, main_receipt)]
    require(all(isinstance(f, dict) and f for f in files) and files[0].keys() & files[1].keys(),
            'missing shared build source hashes')
    require(all(manifest.get(name) == value for f in files for name, value in f.items()),
            'CPU/main builds differ from the frozen source')
    return executable, receipt


def compare(reference, actual, source_frontier):
    """A changed last frontier is evidence, never an ignored comparison field."""
    baseline = watch.Baseline(reference, 1, raw_from_index=0)
    comparison = watch.observe(baseline, actual)
    classification = 'matched'
    if comparison['status'] != 'matched':
        classification = 'earlier-divergence'
        difference = comparison.get('first_difference', {})
        if (source_frontier != '00000000' and difference.get('lane') == 'state'
                and difference.get('tick') == baseline.end):
            rows = [watch.state_record(line) for line in actual.read_text().splitlines()
                    if line.startswith('QA_NATIVE_STATE ')]
            if rows and rows[-1]['tick'] == baseline.end and rows[-1]['frontier'] != source_frontier:
                classification = 'old-terminal-changed'
    return comparison, classification


def run(args):
    require(math.isfinite(args.idle_timeout) and args.idle_timeout > 0, 'positive idle timeout required')
    reference = args.reference.resolve()
    source, process_path, process = checked_export(reference)
    executable, receipt = matching_builds(args.snapshot, args.cpu_receipt, args.main_receipt,
                                         source['executable_sha256'])
    baseline = watch.Baseline(reference / 'comparison-reference.log', 1, raw_from_index=0)
    tape = reference / 'input.txt'
    samples = cpu.tape_samples(tape)
    require(len(samples) == baseline.end == source['ticks'], 'export tape/reference length differs')
    port_path = reference / 'window-port.txt' if 'window-port.txt_sha256' in source else None
    ports = window_ports(port_path, len(samples)) if port_path else None
    movie = cpu.movie0.recorded_movie_polls(process_path.with_name('stderr.log'), required=True)
    destination = args.destination.resolve()
    require(destination != reference and reference not in destination.parents,
            'choose an independent destination')
    destination.mkdir(parents=True, exist_ok=False)
    # The zero-argument launcher creates its empty slot directory before mount.
    # source profile_existed_before=False describes the pre-launch state only.
    profile = destination / 'profile'
    profile.mkdir(exist_ok=False)
    profile_identity = empty_profile_identity(profile)
    movie_path = destination / 'movie0-polls.txt'
    movie_path.write_bytes(movie)
    cmd = [str(executable), str(args.iso.resolve()), str(args.ffmpeg.resolve()), str(profile),
           str(len(samples)), '--raw-new-game-tape', str(tape)]
    environment = os.environ.copy()
    # Do not inherit another case's replay schedules or input injection.
    for name in list(environment):
        if name.startswith(('GODHAND_QA_', 'GODHAND_TEST_')):
            environment.pop(name)
    environment['GODHAND_TEST_VOLUME_PERCENT'] = '10'
    environment['GODHAND_QA_MOVIE0_POLL_SCHEDULE'] = str(movie_path)
    if port_path:
        environment['GODHAND_QA_WINDOW_PORT_TAPE'] = str(port_path)
    if args.window_cadence:
        environment['GODHAND_QA_CPU_WINDOW_CADENCE'] = '1'
    waits = cpu.sound_exit_schedule.prepare(process_path.parent, destination, {}, environment,
                                            through_tick=len(samples), extend=True)
    launch = dict(argv=cmd, reference=str(reference), ordinary_process=str(process_path),
                  snapshot=str(args.snapshot.resolve()), cpu_receipt=str(args.cpu_receipt.resolve()),
                  main_receipt=str(args.main_receipt.resolve()), card_before={},
                  profile_mount='present-empty', profile_identity_before=profile_identity,
                  window_cadence_requested=args.window_cadence, test_volume_percent=10,
                  movie_poll_schedule=str(movie_path), movie_poll_schedule_sha256=cpu.digest(movie_path),
                  comparison_policy='all raw/state fields from tick1; no ignored fields', **waits)
    if port_path:
        launch['window_port_tape'] = str(port_path)
    pins = archive.InputPins()
    with closing(pins):
        paths = [reference / 'source.json', reference / 'comparison-reference.log', tape,
                 process_path, process_path.with_name('stdout.log'), process_path.with_name('stderr.log'),
                 args.cpu_receipt, args.main_receipt, args.snapshot, executable,
                 args.cpu_receipt.parent / 'build-report.json', args.main_receipt.parent / 'build-report.json',
                 Path(process['argv'][0]), movie_path]
        if port_path:
            paths.append(port_path)
        launch['input_sha256'] = {str(p): pins.pin(p) for p in paths}
        launch['static_inputs'] = {str(p): pins.pin(p, static=True) for p in (args.iso, args.ffmpeg)}
        (destination / 'launch.json').write_text(json.dumps(launch, indent=2) + '\n')
        stderr = destination / 'stderr.log'
        with stderr.open('xb') as err, (destination / 'stdout.log').open('xb') as out:
            child = subprocess.Popen(cmd, env=environment, stdout=out, stderr=err)
            try:
                prefix = (watch.Baseline(reference / 'comparison-reference.log', 1,
                                        baseline.end - 1, raw_from_index=0)
                          if baseline.end > 1 else baseline)
                live = watch.observe(prefix, stderr, child=child, idle_timeout=args.idle_timeout,
                                     stop_on_difference=baseline.end > 1)
                if child.poll() is None and live['status'] != 'pending':
                    # A one-tick recording can differ at its only terminal state.
                    child.wait(timeout=args.idle_timeout)
            finally:
                if child.poll() is None:
                    child.terminate()
                    child.wait()
        comparison, classification = compare(reference / 'comparison-reference.log', stderr,
                                              source['source_frontier'])
        comparison.update(child_exit=child.returncode, live=live)
        (destination / 'comparison.json').write_text(json.dumps(comparison, indent=2) + '\n')
        result = dict(status=classification, comparison=comparison, exit=child.returncode,
                      source_frontier=source['source_frontier'], errors=[])
        # Keep first-difference evidence even when execution or wait validation fails.
        def check(action):
            try:
                return action()
            except (ValueError, KeyError, OSError, TypeError) as error:
                result['errors'].append(str(error))
        rows, raw, cadence, port_reports = [], [], [], []
        def validate_trace():
            order = watch.PairOrder()
            for line in stderr.read_text().splitlines(keepends=True):
                require(line.endswith('\n'), 'truncated CPU stderr')
                if line.startswith('QA_R200_APPLIED '):
                    tick, sample = watch.raw_record(line)
                    order.accept('raw', tick)
                    raw.append([tick - 1, *sample])
                elif line.startswith('QA_NATIVE_STATE '):
                    row = watch.state_record(line)
                    order.accept('state', row['tick'])
                    rows.append(row)
                elif line.startswith('QA_CPU_WINDOW_CADENCE '):
                    cadence.append(json.loads(line.split(' ', 1)[1]))
                elif line.startswith('QA_WINDOW_PORT_TAPE '):
                    port_reports.append(json.loads(line.split(' ', 1)[1]))
            require(order.pending is None and len(raw) == len(rows) and raw == samples[:len(raw)],
                    'CPU consumed input differs from exported tape')
            require(all(row['tick'] == i for i, row in enumerate(rows, 1)), 'CPU state ticks not continuous')
        check(validate_trace)
        result.update(applied_samples=len(raw), terminal=rows[-1] if rows else None)
        result['cpu_output'] = check(lambda: read(destination / 'stdout.log'))
        def validate_output():
            output = result['cpu_output']
            require(output and rows and output['ticks'] == rows[-1]['tick']
                    and output['frontier'] == rows[-1]['frontier'], 'CPU stdout/trace terminal mismatch')
            require(child.returncode in (0, 3, 4), 'unexpected CPU exit')
            result['exit_reason'] = ('native-frontier' if child.returncode == 4 else
                                     'tick-cap' if child.returncode == 3 else 'completed')
        check(validate_output)
        check(lambda: require(pins.unchanged(), 'pinned inputs changed during replay'))
        def validate_profile():
            after = empty_profile_identity(profile)
            require(after == profile_identity, 'CPU replaced the mounted empty profile directory')
            result.update(empty_card_directory_unchanged=True, profile_identity_after=after,
                          card_files_after={})
        result['empty_card_directory_unchanged'] = False
        check(validate_profile)
        check(lambda: require(cpu.movie0.recorded_movie_polls(stderr) == movie,
                              'Movie0 reads differ from this ordinary recording'))
        audio = check(lambda: cpu.sound_exit_schedule.verify(destination, waits, complete=True))
        if audio:
            result.update(audio)
        if args.window_cadence:
            result['window_cadence'] = cadence
            check(lambda: require(len(cadence) == 1 and
                  (cadence[0]['numerator'], cadence[0]['denominator'], cadence[0]['ticks']) == (30000, 1001, len(raw))
                  and math.isfinite(cadence[0]['seconds']) and
                  cadence[0]['seconds'] >= (len(raw) - 1) * 1001 / 30000,
                  'CPU did not confirm30000/1001 actual cadence'))
        if ports is not None:
            result['window_port_tape'] = port_reports
            check(lambda: require(len(port_reports) == 1 and
                  type(port_reports[0].get('ticks')) is int and
                  type(port_reports[0].get('changes')) is int and
                  port_reports[0]['ticks'] == len(raw) and
                  port_reports[0]['changes'] == port_changes(ports[:len(raw)]),
                  'CPU window port ticks/changes readback differs'))
        result['comparison_classification'] = classification
        if result['errors']:
            result['status'] = 'validation-failed'
        result.update(stderr_sha256=cpu.digest(stderr), stdout_sha256=cpu.digest(destination / 'stdout.log'))
        (destination / 'verification.json').write_text(json.dumps(result, indent=2) + '\n')
        return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('reference', 'cpu-receipt', 'main-receipt', 'snapshot', 'iso', 'ffmpeg', 'destination'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--window-cadence', action='store_true', help='pace CPU at30000/1001 and verify readback')
    parser.add_argument('--idle-timeout', type=float, default=90)
    args = parser.parse_args()
    try:
        result = run(args)
    except (ValueError, KeyError, OSError, TypeError, subprocess.TimeoutExpired) as error:
        parser.exit(1, str(error) + '\n')
    print(json.dumps(dict(status=result['status'], exit=result['exit'], errors=result['errors'])))
    raise SystemExit(0 if result['status'] == 'matched' and not result['errors'] else 1)


if __name__ == '__main__':
    main()
