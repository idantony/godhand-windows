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


def local_path(path):
    return Path(path).resolve(strict=True)


def ordinary_resources(process):
    """Read-only mirror of native_launch_paths.h, including its priority rules."""
    require(len(process['argv']) == 1, 'resource resolution requires zero-argument ordinary launch')
    executable = local_path(process['argv'][0])
    require(executable.is_file(), 'ordinary executable is missing')
    directory = executable.parent
    def nonempty(path):
        try:
            actual = local_path(path)
            return actual.is_file() and actual.stat().st_size > 0
        except FileNotFoundError:
            return False
    def isos(root):
        return [p for p in root.iterdir() if p.suffix.lower() == '.iso' and local_path(p).is_file()]
    candidates = isos(directory)
    decoder = directory / 'ffmpeg.exe'
    root, layout = directory, 'portable'
    if nonempty(decoder) and len(candidates) > 1:
        raise ValueError('ambiguous ordinary portable ISO selection')
    if not (nonempty(decoder) and len(candidates) == 1):
        root = directory
        for component in ('windows-native', 'build', 'main', 'builds', '.work'):
            require(root.name.lower() == component, 'ordinary launch has no supported resource layout')
            root = root.parent
        layout = 'project'
        candidates = isos(root)
        decoders = [p/'bin'/'ffmpeg.exe' for p in (root/'.tools').iterdir()
                    if p.name.lower().startswith('ffmpeg-') and local_path(p).is_dir()
                    and nonempty(p/'bin'/'ffmpeg.exe')]
        require(len(decoders) == 1, 'ambiguous or missing ordinary packaged decoder')
        decoder = decoders[0]
    require(len(candidates) == 1 and nonempty(candidates[0]), 'ambiguous or missing ordinary ISO')
    require(isinstance(process.get('resource_root'), str) and
            os.path.samefile(local_path(process['resource_root']), root),
            'ordinary recorded resource_root differs from zero-argument selection')
    return dict(layout=layout, resource_root=str(root), iso=str(candidates[0]), ffmpeg=str(decoder))


def bind_resources(process, iso, ffmpeg):
    selected = ordinary_resources(process)
    binding = dict(selection=selected, files={})
    for role, supplied in (('iso', iso), ('ffmpeg', ffmpeg)):
        actual, requested = local_path(selected[role]), local_path(supplied)
        require(actual.is_file() and requested.is_file(), 'missing resource file: ' + role)
        same = os.path.samefile(actual, requested)
        item = dict(ordinary_path=selected[role], ordinary_resolved=str(actual),
                    cpu_resolved=str(requested), method='samefile' if same else 'sha256-equal')
        if not same:
            left, right = cpu.digest(actual), cpu.digest(requested)
            require(left == right, 'CPU ' + role + ' differs from ordinary selected resource')
            item['sha256'] = left
        binding['files'][role] = item
    return binding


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


def finite_title_checkpoint(value, ticks, cadence=False):
    if value is None:
        return None
    require(not cadence, 'finite title wait and full window cadence are separate strategies')
    require(len(value) == 2, 'finite title checkpoint needs tick and destination room')
    tick, room = value
    require(tick.isdecimal() and not tick.startswith('0'), 'positive decimal checkpoint tick required')
    require(0 < int(tick) < ticks, 'checkpoint must precede the final sample')
    try:
        target = int(room, 16 if room.startswith('0x') else 10)
    except ValueError as error:
        raise ValueError('invalid checkpoint destination room') from error
    require((room.isdecimal() or (room.startswith('0x') and room[2:] and
            all(c in '0123456789abcdefABCDEF' for c in room[2:]))) and
            0 <= target <= 65535 and target != 0x20, 'invalid checkpoint destination room')
    return int(tick), target


def finite_title_readback(log, checkpoint):
    def rows(tag):
        result = []
        for line in Path(log).read_text().splitlines():
            if line.startswith(tag + ' '):
                fields = [item.split('=') for item in line[len(tag)+1:].split()]
                require(all(len(f) == 2 and f[1].isdecimal() for f in fields), 'malformed finite wait readback')
                require(len({f[0] for f in fields}) == len(fields), 'duplicate finite wait readback')
                result.append({k:int(v) for k,v in fields})
        return result
    gate, waits = rows('QA_REAL_FINITE_AUDIO_GATE'), rows('QA_REAL_FINITE_AUDIO_WAIT')
    require(len(gate) == len(waits) == 1, 'expected one finite title gate and wait')
    tick, room = checkpoint
    require(gate[0] == dict(tick=tick,room=0x20,next=room,state=4,phase=0,sound_exit_begun=0),
            'finite title gate context differs')
    wait = waits[0]
    require({'tick','status','pending','timed_out','sources','elapsed_ms',
             'engine_nodes_before','engine_nodes_after'} <= wait.keys(), 'incomplete finite wait readback')
    require(wait['tick'] == tick and wait['status'] == wait['pending'] == wait['timed_out'] == 0 and
            0 < wait['sources'] <= 64 and wait['elapsed_ms'] <= 3000 and
            wait['engine_nodes_before'] == wait['engine_nodes_after'],
            'finite title audio did not drain physically without advancing the engine')
    return dict(gate=gate[0],wait=wait)


def run(args):
    require(math.isfinite(args.idle_timeout) and args.idle_timeout > 0, 'positive idle timeout required')
    reference = args.reference.resolve()
    source, process_path, process = checked_export(reference)
    resources = bind_resources(process, args.iso, args.ffmpeg)
    executable, receipt = matching_builds(args.snapshot, args.cpu_receipt, args.main_receipt,
                                         source['executable_sha256'])
    baseline = watch.Baseline(reference / 'comparison-reference.log', 1, raw_from_index=0)
    tape = reference / 'input.txt'
    samples = cpu.tape_samples(tape)
    require(len(samples) == baseline.end == source['ticks'], 'export tape/reference length differs')
    checkpoint = finite_title_checkpoint(getattr(args, 'finite_title_audio', None), len(samples), args.window_cadence)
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
    if checkpoint:
        cmd += ['--qa-wait-title-finite-audio', str(checkpoint[0]), str(checkpoint[1])]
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
                  finite_title_audio_checkpoint=checkpoint,
                  window_cadence_requested=args.window_cadence, test_volume_percent=10,
                  movie_poll_schedule=str(movie_path), movie_poll_schedule_sha256=cpu.digest(movie_path),
                  comparison_policy='all raw/state fields from tick1; no ignored fields', **waits)
    launch['resource_binding'] = resources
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
        resource_paths = {local_path(p) for p in (args.iso, args.ffmpeg)}
        resource_paths.update(Path(item['ordinary_resolved']) for item in resources['files'].values())
        launch['static_inputs'] = {str(p): pins.pin(p, static=True) for p in sorted(resource_paths)}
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
        check(lambda: require(bind_resources(process, args.iso, args.ffmpeg) == resources,
                              'ordinary resource selection changed during replay'))
        result['resource_binding'] = resources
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
        if checkpoint:
            result['finite_title_audio'] = check(lambda: finite_title_readback(stderr, checkpoint))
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
    parser.add_argument('--finite-title-audio', nargs=2, metavar=('TICK', 'ROOM'),
                        help='drain actual finite title sources once (max3s), only at an observed checkpoint')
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
