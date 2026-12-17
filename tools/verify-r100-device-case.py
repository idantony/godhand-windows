"""Check an archived R100 New Game Direct3D run against the CPU run it used."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path


def module(name, filename):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(filename))
    result = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(result)
    return result


cpu = module('new_game_cpu', 'replay-r100-newgame-cpu-case.py')
trace = module('pad_trace', 'compare-r100-pad-traces.py')
sound_exit = module('sound_exit_schedule', 'sound_exit_schedule.py')
scenes = module('new_game_capture_scenes', 'qa_capture_scenes.py')
graphics_errors = ('renderer_error', 'world_gpu_error', 'effect_post_error', 'window_error')


def require(value, message):
    if not value:
        raise ValueError(message)


def capture_plan(first, count, sparse, limit):
    if sparse is not None:
        require(first is None and count is None, 'cannot mix sparse and range captures')
        window = scenes.validate(sparse)
    else:
        count = 1 if count is None else count
        require(type(first) is int and type(count) is int and first > 0 and
                1 <= count <= scenes.MAX_CAPTURES, 'invalid capture window')
        window = list(range(first, first + count))
    require(window[-1] <= limit, 'capture exceeds tick cap')
    return window


def transition_scenes(reference, launch, window):
    """Check first publication against a matching observed CPU trace, when available."""
    observed = launch.get('reference')
    digest = launch.get('observed_launch_sha256')
    if not observed or not digest:
        return None
    folder = Path(observed)
    # An archived reference can be offline. Only consult a local sibling.
    if folder.parent != reference.parent or folder == reference:
        return None
    meta, trace_path = folder / 'launch.json', folder / 'stderr.log'
    try:
        if cpu.digest(meta) != digest:
            return None
        source = cpu.read(meta)
        receipt = cpu.read(folder / 'verification.json')
        if (receipt.get('launch_sha256') != digest or source.get('tape_sha256') != launch['tape_sha256']
                or source.get('executable_sha256') != launch['input_sha256'][launch['command'][0]]):
            return None
        hashed = hashlib.sha256()

        def lines(stream):
            for line in stream:
                hashed.update(line)
                if line.startswith(b'QA_NATIVE_STATE '):
                    yield line.decode('utf-8')

        with trace_path.open('rb') as stream:
            report = scenes.query_gameplay_candidates(lines(stream), window)
        if hashed.hexdigest() != receipt.get('stderr_sha256'):
            return None
        # A serial can repeat through the first gameplay tick. The first
        # publication determines which frame the device will capture.
        return [r['scene'] for r in report['rejected']
                if r['samples'] and r['samples'][0]['state'] in (3, 5)]
    except (OSError, KeyError, ValueError, TypeError):
        return None


def command_plan(command, limit):
    def option(key):
        if key not in command:
            return None
        pos = command.index(key)
        require(command.count(key) == 1 and pos + 1 < len(command), 'invalid capture argument')
        return command[pos + 1]

    sparse = option('--qa-capture-scenes')
    first, count = option('--qa-capture-frame'), option('--qa-capture-count')
    if sparse is not None:
        require(all(n.isascii() and n.isdecimal() for n in sparse.split(',')), 'invalid capture scene')
        return capture_plan(first, count, list(map(int, sparse.split(','))), limit)
    require(first is not None and count is not None, 'missing capture range')
    return capture_plan(int(first), int(count), None, limit)


def compare_sound_exit(reference, device):
    """Compare actual game-visible waits, retaining physical observations separately."""
    expected = sound_exit.records(reference)
    actual = sound_exit.records(device)
    require(sound_exit.visible(expected) == sound_exit.visible(actual),
            'actual audio exit waits differ between CPU and Direct3D')
    return dict(status='matched' if expected else 'legacy-no-records',
                polls=len(expected), cpu=expected, device=actual)


def death_tail(device, final, missing, end_tick):
    """Explain a strict suffix only. No unconsumed Move counts as verified."""
    room, move, tick = final['room'], final['move'], final['tick']
    require(final['hp'] > 0 and end_tick > tick and
            all(key == (room, move + i) for i, key in enumerate(missing, 1)),
            'missing inputs are not a contiguous same-room suffix')
    expected = tick
    previous = move
    with device.open('rb') as log:
        for line in log:
            if not line.startswith(b'NATIVE_INPUT '):
                continue
            row = json.loads(line.partition(b' ')[2])
            if row['tick'] < tick:
                continue
            player = row['player']
            require(row['tick'] == expected and row['room'] == room and player['ready'] == 1,
                    'gap or room change in death observations')
            if expected == tick:
                require(player['hp'] == final['hp'] and player['updates'] == move and
                        row['scene_serial'] == final['scene'], 'last live sample differs')
            else:
                require(player['hp'] == 0 and player['state'][:1] == [2] and
                        previous <= player['updates'] <= previous + 1, 'unproven death suffix')
            previous = player['updates']
            expected += 1
    require(expected == end_tick + 1, 'incomplete death observations')
    return dict(room=room, last_live_move=move, last_live_tick=tick,
                first_dead_tick=tick+1, last_observed_tick=end_tick,
                unused_moves=len(missing), unused_rows=sum(map(len, missing.values())))


def compare_room_inputs(tape, reference, device, *, death_end_tick=None):
    """Compare both traces and check held controls across pauses."""
    require(device is not None, 'missing device trace')
    return _check_room_inputs(tape, reference, device, death_end_tick)


def preflight_room_inputs(tape, reference):
    """Check a full CPU recording before starting a long graphics replay."""
    return _check_room_inputs(tape, reference, None, None)


def _check_room_inputs(tape, reference, device, death_end_tick):
    with tape.open(encoding='ascii') as rows:
        if not rows.readline().rstrip().endswith(',room'):
            return None
        cpu.tape_check(tape)
        controls = {}
        for line in rows:
            _, move, *fields, room = map(int, line.split(','))
            if room != 0x100:
                controls.setdefault((room, move), []).append(fields)

    def read(path):
        samples, menu = [], []
        with path.open('rb') as log:
            for line in log:
                if line.startswith(b'QA_ROOM_PAD_STATE '):
                    samples.append(json.loads(line.partition(b' ')[2]))
                elif line.startswith(b'QA_ROOM_MENU '):
                    menu.append(json.loads(line.partition(b' ')[2]))
        return samples, menu

    samples, menu = read(reference)
    if device is not None:
        observed, observed_menu = read(device)
        require(samples == observed, 'room input differs between CPU and Direct3D')
        require(menu == observed_menu, 'menu state differs between CPU and Direct3D')
    counts = {}
    last_tick = -1
    for sample in samples:
        key = sample['room'], sample['move']
        offset = counts.get(key, 0)
        require(key in controls and sample['tick'] > last_tick and sample['offset'] == offset
                and sample['pad'] == controls[key][min(offset, len(controls[key])-1)],
                'unexpected room input or pause offset')
        counts[key] = offset + 1
        last_tick = sample['tick']
    result = dict(moves=len(counts), samples=len(samples), rooms=sorted({room for room, _ in counts}))
    result['consumed_rows'] = sum(min(counts.get(key, 0), len(seq)) for key, seq in controls.items())
    if samples:
        result['last_pad_sample'] = {key: samples[-1][key] for key in ('room', 'move', 'tick', 'scene', 'hp')}
    if 2 in result['rooms']:
        require(menu and all(row['room'] == 2 for row in menu), 'missing R002 menu state')
        result['menu_changes'] = len(menu)
        # Three distinct actions share one Move while leaving the save menu.
        if 0x102 in result['rooms']:
            battle = module('r105_battle', 'verify-r105-battle.py')
            walk = next(s['tick'] for s in samples if s['room'] == 0x102)
            previous = max((s['tick'] for s in samples if s['room'] == 0x105 and s['tick'] < walk), default=-1)
            battle.check_continue(menu, samples, previous + 1, walk)
    missing = {key: values for key, values in controls.items() if counts.get(key, 0) < len(values)}
    if missing:
        require(death_end_tick is not None and samples, 'incomplete room input coverage')
        result['death_prefix'] = death_tail(device, samples[-1], missing, death_end_tick)
    return result


def checked_trace(directory, receipt, key):
    """Forward the authenticated log digest to the pixel exporter."""
    digest = cpu.digest(directory / 'stderr.log')
    require(digest == receipt[key] and cpu.digest(directory / 'stdout.log') == receipt['stdout_sha256'],
            'changed run trace')
    return digest


def verify(reference, device, *, death_prefix=False):
    launch = cpu.read(device / 'launch.json')
    require('--qa-skip-draw-ticks' not in launch['command'], 'diagnostic draw skips cannot verify a full device replay')
    gpu = cpu.read(device / 'verification.json')
    baseline = cpu.read(reference / 'verification.json')
    require(Path(launch['cpu_case']).resolve() == reference.resolve(), 'different reference case')
    require(baseline['status'] == 'replayed-evidence-only' and baseline['input_identity_unchanged']
            and baseline['recorded_movie_reads_match'], 'CPU run has no verified input and decoder schedule')
    require(not gpu['timed_out'] and gpu['returncode'] == baseline['child_exit'] and
            all(gpu[k] is True for k in ('exe_unchanged', 'tape_unchanged', 'poll_schedule_unchanged',
                'static_identity_unchanged', 'no_card')), 'incomplete device run or changed input')
    cpu_launch = cpu.read(reference / 'launch.json')
    reference_receipt = Path(cpu_launch['receipt'])
    require(cpu.digest(reference_receipt) == cpu_launch['receipt_sha256'], 'changed CPU build receipt')
    cpu.pinned_build(reference_receipt)
    device_receipt = Path(launch['build_receipt'])
    require(cpu.digest(device_receipt) == launch['build_receipt_sha256'], 'changed device build receipt')
    built = cpu.read(device_receipt)
    report_path = device_receipt.parent / 'build-report.json'
    report = cpu.read(report_path)
    binary = device_receipt.parent / Path(built['archived_executable']).name
    require(built['target'] == report['target'] == 'startup-qa' and built['returncode'] == 0 and
            built['report_fresh'] is True and report['status'] == 'built' and
            cpu.digest(report_path) == built['report_sha256'] == launch['report_sha256'] and
            cpu.digest(binary) == built['executable_sha256'] == report['executable_sha256'] == launch['exe_sha256'],
            'device archive differs from its build receipt')
    cpu_report = cpu.read(reference_receipt.parent / 'build-report.json')
    shared = cpu_report['source_sha256'].keys() & report['source_sha256'].keys()
    require(shared and all(cpu_report['source_sha256'][key] == report['source_sha256'][key]
            for key in shared), 'different common source inputs')
    require(all(launch['static_sha256_from_authenticated_cpu'].get(str(Path(name))) ==
            cpu_launch['input_sha256'][str(Path(name))] for name in cpu_launch['command'][1:3]),
            'different disc or decoder')
    for name, field in [('pad-tape.csv', 'tape_sha256'), ('movie0-polls.txt', 'movie_poll_schedule_sha256')]:
        require(cpu.digest(reference / name) == launch[field] == cpu_launch[field], f'different {name}')
    checked_trace(reference, baseline, 'stderr_sha256')
    trace_sha256 = checked_trace(device, gpu, 'trace_sha256')
    term = cpu.read(device / 'stdout.log')
    require(term == gpu['terminal'] and all(term[k] == baseline['terminal'][k]
            for k in ('ticks', 'frontier', 'room')), 'CPU/device terminal differs')
    require(term['scene_frames_presented'] > 0 and term['world_packets_submitted'] > 0 and
            term['movie_frames_presented'] == 90 and all(term[k] == 0 for k in graphics_errors),
            'incomplete graphics or movie presentation')
    require(cpu.recorded_movie_polls(device / 'stderr.log') == cpu.recorded_movie_polls(reference / 'stderr.log')
            == (reference / 'movie0-polls.txt').read_bytes(), 'actual movie reads differ')
    audio = compare_sound_exit(reference / 'stderr.log', device / 'stderr.log')
    expected = trace.samples(reference / 'stderr.log')
    actual = trace.samples(device / 'stderr.log')
    room_inputs = compare_room_inputs(reference / 'pad-tape.csv', reference / 'stderr.log', device / 'stderr.log',
                                      death_end_tick=term['ticks'] if death_prefix else None)
    partial = room_inputs and 'death_prefix' in room_inputs
    if partial:
        require(term['frontier'] == '00000000' and int(term['room'], 16) == room_inputs['death_prefix']['room'],
                'death prefix ended at a frontier or in another room')
    comparison = trace.compare(expected, actual)
    require(comparison['right_samples'] == comparison['left_samples'] == comparison['shared_updates'] and
            not comparison['first_difference_by_field'] and all(value['initial'] == 0 and
            value['first_change'] is None for value in comparison['timeline_offsets'].values()),
            'player updates differ between CPU and Direct3D')
    command = launch['command']
    capture = Path(command[command.index('--qa-capture') + 1])
    require(capture.resolve().parent == device.resolve() and capture.suffix == '.rgba', 'invalid capture path')
    window = command_plan(command, int(cpu_launch['command'][4]))
    sparse = '--qa-capture-scenes' in command
    presented, world, adapters, captures = [], [], [], []
    with (device / 'stderr.log').open(encoding='utf-8') as stream:
        for line in stream:
            if line.startswith('QA_DRAW_SKIP'):
                raise ValueError('diagnostic draw skips cannot verify a full device replay')
            if sparse and line.startswith(('QA_CAPTURE_PRESENTED ', 'QA_WORLD_CAPTURE ', 'QA scene capture:')):
                captures.append(line)
            if line.startswith('QA_CAPTURE_PRESENTED '):
                presented.append(int(line.split()[-1]))
            elif line.startswith('QA_WORLD_CAPTURE '):
                world.append(json.loads(line.partition(' ')[2]))
            elif line.startswith('D3D11 adapter'):
                adapters.append(line.strip())
    if sparse:
        scenes.verify_evidence(captures, window)
    require(adapters and presented == launch['capture_expected'] == window and
            [row['scene_serial'] for row in world] == window and all(row['presentation_tracking']
            and row['world_bytes'] == 512 * 448 * 4 for row in world), 'missing adapter or presented capture')
    files = {}
    for index, serial in enumerate(window):
        name = capture.name if index == 0 else f'{capture.stem}.scene-{serial}.rgba'
        for path in (device / name, device / (name + '.world.rgba')):
            require(path.stat().st_size == 512 * 448 * 4, 'incomplete RGBA readback')
            files[path.name] = cpu.digest(path)
    last_player_sample = actual[max(actual)]
    return dict(status='verified-device-death-prefix' if partial else 'verified-device-replay', build=launch['source_commit'], comparison=comparison,
                sound_exit_waits=audio, room_inputs=room_inputs,
                route=launch['route'], last_r100_hp=last_player_sample['hp'][0],
                last_r100_sample={key: last_player_sample[key] for key in ('move', 'tick', 'scene', 'hp')},
                adapter=adapters,
                terminal={k: term[k] for k in ('ticks', 'room', 'frontier', 'scene_frames_presented',
                          'movie_frames_presented', 'world_packets_submitted', *graphics_errors)},
                trace_sha256=trace_sha256, captured_presentations=presented, capture_basename=capture.stem, capture_files=files,
                **({'capture_scenes': window} if sparse else {}))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--cpu', type=Path, required=True)
    parser.add_argument('--device', type=Path, required=True)
    parser.add_argument('--death-prefix', action='store_true',
                        help='Report a distinct partial result for unused controls after a witnessed death')
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    try:
        proof = verify(args.cpu, args.device, death_prefix=args.death_prefix)
        with args.output.open('x', encoding='utf-8') as stream:
            json.dump(proof, stream, indent=2)
            stream.write('\n')
    except (KeyError, ValueError, OSError) as error:
        parser.exit(1, str(error) + '\n')


if __name__ == '__main__':
    main()
