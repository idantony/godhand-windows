"""Replay a recorded empty-card New Game on Direct3D and verify its presented frames."""
import argparse
from contextlib import closing
import importlib.util
import json
import math
import os
from pathlib import Path
import re
import subprocess
import time


spec = importlib.util.spec_from_file_location('r100_device_proof', Path(__file__).with_name('verify-r100-device-case.py'))
proof = importlib.util.module_from_spec(spec)
spec.loader.exec_module(proof)
cpu = proof.cpu
require = proof.require
TICK = re.compile(rb'^NATIVE_INPUT \{"tick":([0-9]+),')


def latest_tick(stream, previous):
    """Consume complete log lines, retaining the start of a partial write."""
    while True:
        start = stream.tell()
        line = stream.readline()
        if not line.endswith(b'\n'):
            stream.seek(start)
            return previous
        match = TICK.match(line)
        if match:
            previous = max(previous, int(match[1]))


def wait_for_game(child, trace_path, idle_seconds):
    last_tick = 0
    last_progress = time.monotonic()
    with trace_path.open('rb') as stream:
        while child.poll() is None:
            try:
                child.wait(timeout=min(2, idle_seconds))
            except subprocess.TimeoutExpired:
                pass
            tick = latest_tick(stream, last_tick)
            if tick > last_tick:
                last_tick = tick
                last_progress = time.monotonic()
            elif child.poll() is None and time.monotonic() - last_progress >= idle_seconds:
                child.kill()
                child.wait()
                return last_tick, True
        return latest_tick(stream, last_tick), False


def matching_builds(snapshot, cpu_receipt, device_receipt):
    _, cpu_build = cpu.pinned_build(cpu_receipt)
    exe, receipt = cpu.pinned_build(device_receipt, 'startup-qa')
    manifest = cpu.read(snapshot)
    head = manifest['clean_git_head']['head']
    require(re.fullmatch('[a-f0-9]{40}', head), 'snapshot has no clean Git revision')
    cpu_files = cpu.read(cpu_receipt.parent / 'build-report.json')['source_sha256']
    device_files = cpu.read(device_receipt.parent / 'build-report.json')['source_sha256']
    shared = cpu_files.keys() & device_files.keys()
    require(shared and all(manifest['source_sha256'].get(name) == value
                           for files in (cpu_files, device_files) for name, value in files.items()),
            'builds differ from the frozen source manifest')
    return exe, receipt, cpu_build['executable_sha256'], head, len(shared)


def run(reference, receipt, snapshot, destination, first, count, idle_seconds, stage_timing=False, *, capture_scenes=None, allow_transition_captures=False):
    reference, receipt, snapshot, destination = (p.absolute().resolve() for p in (reference, receipt, snapshot, destination))
    require(reference != destination and reference not in destination.parents, 'destination overlaps the CPU case')
    require(math.isfinite(idle_seconds) and idle_seconds > 0, 'idle timeout must be positive')
    launch = cpu.read(reference / 'launch.json')
    checked = cpu.read(reference / 'verification.json')
    require(checked['status'] == 'replayed-evidence-only' and checked['input_identity_unchanged'] is True
            and checked['absent_card_remained_absent'] is True and checked['recorded_movie_reads_match'] is True
            and cpu.digest(reference / 'launch.json') == checked['launch_sha256'], 'incomplete CPU reference')
    argv = launch['command']
    require(len(argv) == 9 and argv[5] == '--pad-tape' and argv[7] == '--after-victory-frames'
            and argv[4].isdigit() and argv[8].isdigit() and 0 < int(argv[8]) < int(argv[4]),
            'expected an empty-card New Game recording')
    window = proof.capture_plan(first, count, capture_scenes, int(argv[4]))
    cpu_receipt = Path(launch['receipt'])
    require(cpu.digest(cpu_receipt) == launch['receipt_sha256'], 'CPU link receipt changed')
    exe, build, cpu_hash, head, shared = matching_builds(snapshot, cpu_receipt, receipt)
    require(launch['input_sha256'][str(Path(argv[0]))] == cpu_hash, 'CPU reference ran a different executable')
    require(cpu.digest(reference / 'stderr.log') == checked['stderr_sha256']
            and cpu.digest(reference / 'stdout.log') == checked['stdout_sha256'], 'CPU reference trace changed')
    tape, movie = reference / 'pad-tape.csv', reference / 'movie0-polls.txt'
    transitions = None
    if capture_scenes is not None or len(window) > 1:
        transitions = proof.transition_scenes(reference, launch, window)
        if transitions and not allow_transition_captures:
            raise ValueError(f'Room transitions may have no pre-UI world frame at scenes {transitions}. '
                             'Choose nearby gameplay scenes or use --allow-transition-captures to probe them.')
    # Evidence-only CPU runs can finish at a frontier with unread rows.
    # The paired full replay would fail its final coverage check there.
    proof.preflight_room_inputs(tape, reference / 'stderr.log')
    with closing(cpu.InputPins()) as pins:
        require(pins.pin(exe) == build['executable_sha256'] and pins.pin(tape) == launch['tape_sha256']
                and pins.pin(movie) == launch['movie_poll_schedule_sha256'], 'pinned replay input changed')
        inputs = {}
        for path in argv[1:3]:
            name = str(Path(path))
            expected = launch['input_sha256'][name]
            prior = checked.get('static_inputs', {}).get(name, {})
            value = pins.pin(name, static=True, prior=prior if prior.get('sha256') == expected else None)
            require(value == expected, 'disc or decoder changed')
            inputs[name] = value
        destination.mkdir(parents=True, exist_ok=False)
        profile = destination / 'absent-card'
        command = [str(exe), '--iso', argv[1], '--ffmpeg', argv[2], '--profile', str(profile),
                   '--hidden', '--muted', '--qa-new-game', '--max-ticks', argv[4], '--qa-pad-tape', str(tape),
                   '--qa-after-victory-frames', argv[8], '--trace-native-input', '--qa-capture',
                   str(destination / 'scene.rgba')]
        if capture_scenes is None:
            command.extend(['--qa-capture-frame', str(window[0]), '--qa-capture-count', str(len(window))])
        else:
            command.extend(['--qa-capture-scenes', ','.join(map(str, window))])
        env = {k: v for k, v in os.environ.items() if not k.startswith('GODHAND_')}
        env['GODHAND_QA_MOVIE0_POLL_SCHEDULE'] = str(movie)
        env['GODHAND_TEST_VOLUME_PERCENT'] = '10'
        if stage_timing:
            env['GODHAND_TRACE_STAGE_TIMING'] = '1'
        waits = proof.sound_exit.prepare(reference, destination, launch, env, extend=False)
        record = dict(command=command, cpu_case=str(reference), source_commit=head, shared_source_files=shared,
                      route='Recorded empty-card New Game', build_receipt=str(receipt), build_receipt_sha256=cpu.digest(receipt),
                      exe_sha256=build['executable_sha256'], report_sha256=build['report_sha256'],
                      static_sha256_from_authenticated_cpu=inputs, snapshot_sha256=cpu.digest(snapshot),
                      capture_expected=window, transition_scenes=transitions, tape_sha256=launch['tape_sha256'],
                      movie_poll_schedule_sha256=launch['movie_poll_schedule_sha256'], test_volume_percent=10,
                      environment_overrides={k: v for k, v in env.items() if k.startswith('GODHAND_')}, **waits)
        cpu.write(destination / 'launch.json', record)
        stdout, stderr = destination / 'stdout.log', destination / 'stderr.log'
        with stdout.open('xb') as out, cpu.replay_trace.new_log(stderr) as err:
            child = subprocess.Popen(command, cwd=destination, stdin=subprocess.DEVNULL, stdout=out, stderr=err,
                                     env=env, creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
            try:
                cpu.write(destination / 'running.json', dict(pid=child.pid, started=time.time()))
                last_tick, expired = wait_for_game(child, stderr, idle_seconds)
            finally:
                if child.poll() is None:
                    child.kill()
                    child.wait()
        unchanged = pins.unchanged()
        try:
            terminal = cpu.read(stdout)
        except (UnicodeError, ValueError):
            terminal = None
        result = dict(timed_out=expired, idle_timeout_seconds=idle_seconds, last_observed_tick=last_tick,
                      returncode=child.returncode, exe_unchanged=unchanged, tape_unchanged=unchanged,
                      poll_schedule_unchanged=unchanged, static_identity_unchanged=unchanged,
                      no_card=not profile.exists(), terminal=terminal, trace_sha256=cpu.digest(stderr),
                      stdout_sha256=cpu.digest(stdout))
        cpu.write(destination / 'verification.json', result)
        require(not expired, f'no new game tick after {last_tick} for {idle_seconds:g} seconds')
        result.update(proof.sound_exit.verify(destination, record, complete=True))
        cpu.write(destination / 'verification.json', result)
        paired = proof.verify(reference, destination)
        cpu.write(destination / 'paired-replay.json', paired)
        return paired


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ('reference', 'receipt', 'snapshot', 'destination'):
        parser.add_argument('--' + option, type=Path, required=True)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument('--capture-frame', type=int)
    group.add_argument('--capture-scenes', nargs='+', type=int,
                       help='increasing scene serials from one complete New Game replay (up to 120)')
    parser.add_argument('--capture-count', type=int)
    parser.add_argument('--allow-transition-captures', action='store_true',
                        help='attempt selected room transitions while retaining strict world-frame verification')
    parser.add_argument('--idle-timeout', type=float, default=150, help='seconds without a new native game tick')
    parser.add_argument('--stage-timing', action='store_true', help='record opt-in aggregate native stage wall/CPU timing')
    args = parser.parse_args()
    try:
        result = run(args.reference, args.receipt, args.snapshot, args.destination,
                     args.capture_frame, args.capture_count, args.idle_timeout, args.stage_timing,
                     capture_scenes=args.capture_scenes, allow_transition_captures=args.allow_transition_captures)
        print(json.dumps(result['terminal']))
    except (KeyError, TypeError, OSError, ValueError) as error:
        parser.exit(1, str(error) + '\n')


if __name__ == '__main__':
    main()
