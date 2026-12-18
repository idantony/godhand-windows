"""Re-run an archived absent-card R100 CPU case with a fresh link receipt.

Comparison describes changed state/terminal evidence; it never asserts victory.
"""
import argparse
import hashlib
import importlib.util
from itertools import zip_longest
import json
import math
import os
from pathlib import Path
import re
import subprocess
import time

QUOTA_SPEC = importlib.util.spec_from_file_location('cpu_replay_quota', Path(__file__).with_name('cpu_quota.py'))
cpu_quota = importlib.util.module_from_spec(QUOTA_SPEC)
QUOTA_SPEC.loader.exec_module(cpu_quota)
CpuPermit = cpu_quota.CpuPermit
TRACE_SPEC = importlib.util.spec_from_file_location('replay_trace', Path(__file__).with_name('replay_trace.py'))
replay_trace = importlib.util.module_from_spec(TRACE_SPEC)
TRACE_SPEC.loader.exec_module(replay_trace)

SOUND_SPEC = importlib.util.spec_from_file_location(
    'r100_sound_exit_schedule', Path(__file__).with_name('sound_exit_schedule.py'))
sound_exit = importlib.util.module_from_spec(SOUND_SPEC)
SOUND_SPEC.loader.exec_module(sound_exit)


def digest(path):
    result = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            result.update(chunk)
    return result.hexdigest()


def read(path):
    return json.loads(path.read_bytes())


def write(path, value):
    path.write_text(json.dumps(value, indent=2) + '\n', encoding='utf-8')


MOVIE_SPEC = importlib.util.spec_from_file_location('r100_movie_polls', Path(__file__).with_name('movie0_polls.py'))
movie0 = importlib.util.module_from_spec(MOVIE_SPEC)
MOVIE_SPEC.loader.exec_module(movie0)
recorded_movie_polls = movie0.recorded_movie_polls


def tape_check(path):
    with path.open(encoding='ascii', newline='') as stream:
        # Windows C++ text streams remove CRLF, but keep other token whitespace.
        rows = ((line[:-2] if line.endswith('\r\n') else
                 line[:-1] if line.endswith('\n') else line).split(',') for line in stream)
        header = next(rows, [])
        base = 'tick,move,buttons,left_x,left_y,right_x,right_y,connected'.split(',')
        extended = base + ['left_trigger', 'right_trigger']
        routed = header == extended + ['room']
        if header not in (base, extended) and not routed:
            raise ValueError('invalid R100 tape header')
        last_tick = last_move = last_room = -1
        count = 0
        for fields in rows:
            if len(fields) != len(header) or any(re.fullmatch(r'-?[0-9]+', x) is None for x in fields):
                raise ValueError('invalid tape row')
            values = list(map(int, fields))
            if any(not -(1 << 63) <= value < (1 << 63) for value in values):
                raise ValueError('tape integer outside C int64 range')
            tick, move, buttons, *rest = values
            if tick <= max(0, last_tick) or move < max(0, last_move) or not 0 <= buttons <= 65535:
                raise ValueError('invalid tape ordering/buttons')
            if any(not -32768 <= x <= 32767 for x in rest[:4]) or rest[4] not in (0, 1):
                raise ValueError('invalid tape axes/connection')
            room = rest[-1] if routed else 0x100
            if (not 0 <= room <= 65535 or (not count and room != 0x100)
                    or (move == last_move and room != last_room)):
                raise ValueError('invalid tape room or ambiguous Move')
            if any(not 0 <= x <= 255 for x in rest[5:7]):
                raise ValueError('invalid tape trigger')
            last_tick, last_move, last_room = tick, move, room
            count += 1
        if not count:
            raise ValueError('empty tape')
    return count


def first_control_change(original, variant):
    """Compare rows of two validated tapes, preserving their sampling timeline."""
    first = None
    with original.open(encoding='ascii') as left, variant.open(encoding='ascii') as right:
        header = left.readline()
        if header != right.readline():
            raise ValueError('variant tape must use the reference columns')
        for a, b in zip_longest(left, right):
            if a is None or b is None:
                raise ValueError('variant tape length differs from reference')
            if a == b:
                continue
            old = list(map(int, a.split(',')))
            new = list(map(int, b.split(',')))
            if old[:2] != new[:2] or (header.rstrip().endswith(',room') and old[-1] != new[-1]):
                raise ValueError('variant tape moved a tick or player update')
            if first is None and old[2:] != new[2:]:
                first = new[1]
    if first is None:
        raise ValueError('variant tape contains no changed physical controls')
    return first


def pinned_build(receipt_path, target='startup-cpu-qa'):
    receipt = read(receipt_path)
    exe = receipt_path.parent / Path(receipt.get('archived_executable', '')).name
    report_path = receipt_path.parent / 'build-report.json'
    if (receipt.get('target') != target or receipt.get('returncode') != 0
            or receipt.get('report_fresh') is not True or not receipt.get('archived_executable')
            or not exe.is_file() or digest(exe) != receipt.get('executable_sha256')
            or digest(report_path) != receipt.get('report_sha256')):
        raise ValueError(f'fresh {target} receipt/executable/report mismatch')
    report = read(report_path)
    if (report.get('target') != target or report.get('status') != 'built'
            or report.get('executable_sha256') != receipt.get('executable_sha256')):
        raise ValueError(f'unsuccessful {target} report')
    return exe, receipt


def identity(stat):
    # NT ChangeTime may remain equal across fast hardlink changes. Include link
    # count for held pins and reuse; old cached identities safely rehash once.
    return {key: getattr(stat, key) for key in
            ('st_dev', 'st_ino', 'st_size', 'st_mtime_ns', 'st_ctime_ns', 'st_nlink')}


def change_time(stream):
    if os.name != 'nt':
        return os.fstat(stream.fileno()).st_ctime_ns
    import ctypes
    import msvcrt
    from ctypes import wintypes

    # FileBasicInfo exposes the NT change timestamp. Python st_ctime on older
    # Windows hosts exposes creation time, which survives an in-place rewrite.
    class FileBasicInfo(ctypes.Structure):
        _fields_ = [(field, ctypes.c_int64) for field in
                    ('created', 'accessed', 'written', 'changed')] + [('attributes', wintypes.DWORD)]

    info = FileBasicInfo()
    handle = wintypes.HANDLE(msvcrt.get_osfhandle(stream.fileno()))
    if ctypes.windll.kernel32.GetFileInformationByHandleEx(handle, 0, ctypes.byref(info), ctypes.sizeof(info)):
        return info.changed
    return None


class InputPins:
    """Hash once through held source handles; later compare identity/metadata.

    This detects ordinary writes/replacements, not adversarial metadata restoration.
    It does not equate static path names with authenticated reference content.
    """
    def __init__(self):
        self.files = {}
        self.bytes_read = 0
        self.static_inputs = {}

    def pin(self, path, *, static=False, prior=None):
        path = Path(path)
        stream = path.open('rb')
        before = identity(os.fstat(stream.fileno()))
        self.files[str(path)] = (stream, before)
        stamp = change_time(stream) if static else None
        can_reuse = static and bool(before['st_dev'] and before['st_ino'] and stamp)
        previous_hash = prior.get('sha256') if isinstance(prior, dict) else None
        reuse = (can_reuse and isinstance(previous_hash, str) and
                 re.fullmatch('[0-9a-f]{64}', previous_hash) is not None and
                 prior.get('identity') == before and prior.get('change_time') == stamp)
        if reuse:
            value = previous_hash
        else:
            result = hashlib.sha256()
            for chunk in iter(lambda: stream.read(1024 * 1024), b''):
                self.bytes_read += len(chunk)
                result.update(chunk)
            value = result.hexdigest()
        if (identity(os.fstat(stream.fileno())) != before or identity(path.stat()) != before or
                (static and change_time(stream) != stamp)):
            raise ValueError('input changed while pinning')
        if static:
            self.static_inputs[str(path)] = dict(identity=before, change_time=stamp, sha256=value,
                                                source='prior-verified-input' if reuse else 'hashed-this-run')
        return value

    def unchanged(self):
        try:
            for path, (stream, before) in self.files.items():
                if identity(os.fstat(stream.fileno())) != before or identity(Path(path).stat()) != before:
                    return False
                if path in self.static_inputs and change_time(stream) != self.static_inputs[path]['change_time']:
                    return False
            return True
        except OSError:
            return False

    def close(self):
        for stream, _ in self.files.values():
            stream.close()


def run(reference, receipt_path, destination, timeout=300, match_movie_polls=False, variant_tape=None,
        sound_exit_reference=None, tick_cap=None, window_cadence=False, static_input_reference=None,
        verify_idle_retry=False):
    pins = InputPins()
    try:
        return _run(reference, receipt_path, destination, timeout, pins, match_movie_polls, variant_tape,
                    sound_exit_reference, tick_cap, window_cadence, static_input_reference, verify_idle_retry)
    finally:
        pins.close()


def bounded_command(command, tick_cap):
    command = list(command)
    if tick_cap is None:
        return command, {}
    if type(tick_cap) is not int or not 2 <= tick_cap <= int(command[4]):
        raise ValueError('tick cap must be2..the recorded maximum')
    before = dict(max_ticks=int(command[4]), after_victory_frames=int(command[8]))
    command[4] = str(tick_cap)
    command[8] = str(min(int(command[8]), tick_cap - 1))
    return command, dict(bounded_from=before, requested_tick_cap=tick_cap)


def cadence_observation(path, ticks):
    cadence=[json.loads(line.split(' ',1)[1]) for line in path.read_text().splitlines()
             if line.startswith('QA_CPU_WINDOW_CADENCE ')]
    if (len(cadence)!=1 or any(type(cadence[0].get(k)) is not int for k in ('numerator','denominator','ticks'))
            or (cadence[0]['numerator'],cadence[0]['denominator'],cadence[0]['ticks'])!=(30000,1001,ticks)
            or type(cadence[0].get('seconds')) not in (int,float) or not math.isfinite(cadence[0]['seconds'])
            or cadence[0]['seconds']<(ticks-1)*1001/30000):
        raise ValueError('incomplete actual Windows cadence observation')
    return cadence[0]


def verified_static_inputs(case, reference_launch, base_bytes, *, required=False):
    """Borrow only pinned ISO/decoder identities. Keep all replay timing on the base case."""
    result = case / 'verification.json'
    if not required and not result.is_file():
        return {}, {}
    raw = result.read_bytes()
    proof = json.loads(raw)
    launch_raw = (case / 'launch.json').read_bytes() if required else base_bytes
    if (proof.get('status') != 'replayed-evidence-only' or
            proof.get('input_identity_unchanged') is not True or
            proof.get('launch_sha256') != hashlib.sha256(launch_raw).hexdigest() or
            not isinstance(proof.get('static_inputs'), dict)):
        if required:
            raise ValueError('unverified static input reference')
        return {}, {}
    launch = json.loads(launch_raw)
    expected = reference_launch.get('input_sha256', {})
    pins = {}
    for name in reference_launch.get('command', reference_launch.get('argv'))[1:3]:
        path = str(Path(name))
        entry = proof['static_inputs'].get(path)
        digest = expected.get(path)
        if (isinstance(entry, dict) and isinstance(digest, str) and
                re.fullmatch('[0-9a-f]{64}', digest) and entry.get('sha256') == digest and
                launch.get('input_sha256', {}).get(path) == digest):
            pins[path] = entry
        elif required:
            raise ValueError('static input reference disagrees with original launch')
    metadata = {}
    if required:
        metadata['static_input_reference'] = dict(case=str(case.resolve()),
            verification_sha256=hashlib.sha256(raw).hexdigest(), launch_sha256=proof['launch_sha256'])
    return pins, metadata


def unused_retry(reference, source, cmd):
    """Require a continuous, live recording with the Retry driver armed but idle."""
    suffix = reference / 'retry-pad.txt'
    expected = source.get('retry_pad_sha256')
    if (source.get('game_over_retry') is not True or source.get('command') != cmd
            or source.get('retry_pad_tape') != str(suffix) or not suffix.is_file()
            or digest(suffix) != expected or source.get('input_sha256', {}).get(str(suffix)) != expected):
        raise ValueError('missing or changed Retry inputs')
    planned = len(suffix.read_bytes().splitlines())
    ticks = read(reference / 'stdout.log')['ticks']
    if type(ticks) is not int or not 0 < ticks <= int(cmd[4]) or not planned:
        raise ValueError('invalid Retry recording length')
    counts = {b'QA_NATIVE_STATE': 0, b'QA_REPLAY_RESOURCES': 0}
    summary = applied = None
    seen_live = False
    with (reference / 'stderr.log').open('rb') as stream:
        for line in stream:
            tag, _, payload = line.partition(b' ')
            if tag in counts:
                row = json.loads(payload)
                counts[tag] += 1
                if row.get('tick') != counts[tag]:
                    raise ValueError('non-contiguous Retry evidence')
                if tag == b'QA_NATIVE_STATE':
                    hp, move, *_ = row['player']
                    if move:
                        if hp <= 0:
                            raise ValueError('player died in Retry recording')
                        seen_live = True
                elif row.get('continue_count') != 0 or row.get('retry_ready') != 0:
                    raise ValueError('Retry state changed')
            elif tag == b'QA_CPU_RETRY' and summary is None:
                summary = json.loads(payload)
            elif tag == b'QA_CPU_RETRY_SUFFIX' and applied is None:
                applied = json.loads(payload)
            elif tag.startswith(b'QA_CPU_RETRY'):
                raise ValueError('unexpected Retry input or duplicate summary')
    if (not seen_live or any(n != ticks for n in counts.values())
            or applied != dict(origin_tick=0, planned=planned, applied=0, complete=False)
            or not isinstance(summary, dict) or summary.get('hp', 0) <= 0
            or any(summary.get(k) != 0 for k in ('menu_scene_observed', 'menu_epoch', 'press_tick',
                   'continue_tick', 'handoff_tick', 'continues_before', 'continues_after', 'first_reloaded_scene'))
            or any(summary.get(k) is not False for k in ('released', 'complete', 'presented'))):
        raise ValueError('incomplete or active Retry evidence')
    return dict(ticks=ticks, retry_pad_sha256=expected, planned=planned, applied=0)


def replay_inputs(reference, launch_bytes, cmd, *, verify_idle_retry=False):
    """Import an observed New Game tape, dropping only its diagnostic ranges."""
    if not isinstance(cmd, list) or not all(isinstance(arg, str) for arg in cmd):
        raise ValueError('invalid New Game command')
    source = json.loads(launch_bytes)
    retry = source.get('game_over_retry') or source.get('retry_pad_tape')
    if retry and (not verify_idle_retry or len(cmd) != 15):
        raise ValueError('observed Retry inputs need a Retry replay or explicit idle verification')
    if len(cmd) == 9:
        return cmd, {}
    if (len(cmd) != 15 or cmd[9] != '--observe-enemies' or cmd[12] != '--observe-r102-room'
            or not all(re.fullmatch('[1-9][0-9]*', cmd[i]) for i in (4, 10, 11, 13, 14))
            or not all(int(cmd[i]) <= int(cmd[i+1]) <= int(cmd[4]) for i in (10, 13))):
        raise ValueError('unexpected New Game observation arguments')
    proof = read(reference / 'verification.json')
    if (proof.get('status') != 'observed' or proof.get('timed_out') is not False
            or not all(proof.get(k) is True for k in ('cleanup_complete', 'input_identity_unchanged',
                       'absent_card_remained_absent', 'selected_prefix_matched'))
            or proof.get('launch_sha256') != hashlib.sha256(launch_bytes).hexdigest()
            or any(proof.get(stream + '_sha256') != digest(reference / (stream + '.log'))
                   for stream in ('stdout', 'stderr'))):
        raise ValueError('unverified New Game observation')
    metadata = dict(observed_launch_sha256=proof['launch_sha256'], omitted_observers=cmd[9:])
    if retry:
        metadata['unused_retry'] = unused_retry(reference, source, cmd)
    return cmd[:9], metadata


def _run(reference, receipt_path, destination, timeout, pins, match_movie_polls, variant_tape, sound_exit_reference, tick_cap=None,
         window_cadence=False, static_input_reference=None, verify_idle_retry=False):
    launch_path = reference / 'launch.json'
    launch_bytes = launch_path.read_bytes()
    launch = json.loads(launch_bytes)
    cmd, observation = replay_inputs(reference, launch_bytes, launch.get('command', launch.get('argv')),
                                     verify_idle_retry=verify_idle_retry)
    if (cmd[5] != '--pad-tape' or cmd[7] != '--after-victory-frames'
            or not cmd[4].isdecimal() or int(cmd[4]) <= 0 or not cmd[8].isdecimal()):
        raise ValueError('expected archived absent-card R100 pad-tape launch')
    if Path(cmd[3]).exists():
        raise ValueError('reference starting card must be absent')
    exe, receipt = pinned_build(receipt_path)
    tape = Path(cmd[6])
    for path in cmd[1:3]:
        if not Path(path).is_file():
            raise ValueError('missing ISO/decoder input')
    spec = importlib.util.spec_from_file_location('r100_compare', Path(__file__).with_name('compare-r100-pad-traces.py'))
    compare = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(compare)
    baseline = compare.samples(reference / 'stderr.log')
    baseline_terminal = read(reference / 'stdout.log')
    if not math.isfinite(timeout) or timeout <= 0:
        raise ValueError('timeout must be positive')
    pinned_schedule = launch.get('movie_poll_schedule_sha256')
    movie_bytes = None
    if match_movie_polls or pinned_schedule is not None:
        movie_bytes = recorded_movie_polls(reference / 'stderr.log')
        if pinned_schedule is not None and hashlib.sha256(movie_bytes).hexdigest() != pinned_schedule:
            raise ValueError('observed Movie0 reads differ from the reference schedule hash')
    destination.mkdir(parents=True, exist_ok=False)
    local_tape = destination / 'pad-tape.csv'
    local_tape.write_bytes((variant_tape or tape).read_bytes())
    cmd = [str(exe), *cmd[1:3], str(destination / 'absent-card'), cmd[4], '--pad-tape',
           str(local_tape), '--after-victory-frames', cmd[8]]
    cmd, bounded_metadata = bounded_command(cmd, tick_cap)
    inputs = {str(Path(p)): pins.pin(p) for p in (cmd[0], cmd[6])}
    if inputs[str(exe)] != receipt['executable_sha256']:
        raise ValueError('actual executable payload differs from receipt/report')
    rows = tape_check(local_tape)
    variant_metadata = {}
    source_hash = inputs[str(local_tape)]
    if variant_tape is not None:
        source_hash = pins.pin(tape)
        tape_check(tape)
        variant_metadata = dict(variant_source=str(variant_tape), reference_tape_sha256=source_hash,
                                first_changed_move=first_control_change(tape, local_tape))
    if source_hash != launch.get('tape_sha256'):
        raise ValueError('actual copied tape differs from reference launch hash')
    prior_inputs, static_metadata = verified_static_inputs(static_input_reference or reference,
        launch, launch_bytes, required=static_input_reference is not None)
    for name in cmd[1:3]:
        path = str(Path(name))
        inputs[path] = pins.pin(path, static=True, prior=prior_inputs.get(path))
        if static_input_reference is not None and inputs[path] != launch['input_sha256'][path]:
            raise ValueError('static input bytes changed since the original launch')
    iso = Path(cmd[1])
    baseline_path = iso.parent / 'analysis/disc-baseline.json'
    iso_provenance = {'status': pins.static_inputs[str(iso)]['source'] + '; no project ISO hash',
                      'sha256': inputs[str(iso)]}
    if baseline_path.is_file():
        source = read(baseline_path)['source_iso']
        if Path(source['path']).resolve() == iso.resolve():
            if source['sha256'] != inputs[str(iso)] or source['size'] != iso.stat().st_size:
                raise ValueError('ISO differs from project disc baseline')
            iso_provenance.update(status='matches-project-disc-baseline',
                                  baseline=str(baseline_path), baseline_sha256=digest(baseline_path))
    environment = {k: v for k, v in os.environ.items() if not k.startswith('GODHAND_QA_')}
    movie_settings = {}
    if movie_bytes is not None:
        movie_path = (destination / 'movie0-polls.txt').resolve()
        movie_path.write_bytes(movie_bytes)
        movie_hash = pins.pin(movie_path)
        if movie_hash != hashlib.sha256(movie_bytes).hexdigest():
            raise ValueError('written Movie0 schedule differs from the recorded reads')
        inputs[str(movie_path)] = movie_hash
        movie_settings.update(movie_poll_schedule=str(movie_path), movie_poll_schedule_sha256=movie_hash)
        environment['GODHAND_QA_MOVIE0_POLL_SCHEDULE'] = str(movie_path)
    sound_through = None
    if variant_metadata:
        first_move = variant_metadata['first_changed_move']
        sound_through = max((row['tick'] for move, row in baseline.items() if move < first_move),
                            default=min(row['tick'] for row in baseline.values()) - 1)
    sound_origin = reference
    sound_launch = launch
    donor_metadata = {}
    if sound_exit_reference is not None:
        donor_spec = importlib.util.spec_from_file_location(
            'r100_sound_reference', Path(__file__).with_name('r100_sound_reference.py'))
        donor = importlib.util.module_from_spec(donor_spec)
        donor_spec.loader.exec_module(donor)
        source = donor.validate_donor(reference, sound_exit_reference)
        sound_origin = Path(source['reference'])
        sound_through = source['through_tick'] if sound_through is None else min(sound_through, source['through_tick'])
        sound_launch = read(sound_origin / 'launch.json')
        donor_metadata['sound_exit_reference'] = source
    if tick_cap is not None:
        sound_through = tick_cap if sound_through is None else min(sound_through, tick_cap)
    sound_settings = sound_exit.prepare(sound_origin, destination, sound_launch, environment, through_tick=sound_through)
    if sound_settings:
        sound_path = sound_settings['sound_exit_schedule']
        inputs[sound_path] = pins.pin(sound_path)
        if inputs[sound_path] != sound_settings['sound_exit_schedule_sha256']:
            raise ValueError('written audio exit schedule differs from the recorded polls')
    # Test-process protection is applied after schedule/environment filtering.
    environment["GODHAND_TEST_VOLUME_PERCENT"] = "10"
    if window_cadence:
        environment['GODHAND_QA_CPU_WINDOW_CADENCE']='1'
    write(destination / 'launch.json', dict(**bounded_metadata, **variant_metadata, **observation, **movie_settings, **static_metadata, **donor_metadata, **sound_settings, window_cadence_requested=window_cadence, test_volume_percent=10, command=cmd, reference=str(reference), receipt=str(receipt_path),
          receipt_sha256=digest(receipt_path), report_sha256=receipt['report_sha256'],
          tape_sha256=inputs[str(local_tape)], input_sha256=inputs, tape_rows=rows,
          input_identity={path: before for path, (_, before) in pins.files.items()},
          input_hash_bytes_read=pins.bytes_read, iso_provenance=iso_provenance,
          baseline_trace_sha256=digest(reference / 'stderr.log')))
    with CpuPermit() as permit:
        start = time.monotonic()
        timed_out = False
        with (destination / 'stdout.log').open('xb') as out, replay_trace.new_log(destination / 'stderr.log') as err:
            child = permit.popen(cmd, stdout=out, stderr=err, env=environment)
            try:
                child.wait(timeout=timeout)
            except subprocess.TimeoutExpired:
                timed_out = True
                child.kill()
                child.wait()
    result = dict(child_exit=child.returncode, timed_out=timed_out, elapsed_seconds=time.monotonic()-start,
                  input_identity_unchanged=pins.unchanged(), input_hash_bytes_read=pins.bytes_read,
                  absent_card_remained_absent=not Path(cmd[3]).exists(),
                  stdout_sha256=digest(destination / 'stdout.log'), stderr_sha256=digest(destination / 'stderr.log'))
    result['status'] = 'failed'
    write(destination / 'verification.json', result)
    if timed_out or child.returncode not in (0, 3, 4) or not result['input_identity_unchanged'] or not result['absent_card_remained_absent']:
        raise ValueError('replay integrity failed; see verification.json')
    result.update(sound_exit.verify(destination, sound_settings, complete=False))
    if movie_bytes is not None:
        result['recorded_movie_reads_match'] = False
        write(destination / 'verification.json', result)
        if movie_bytes != recorded_movie_polls(destination / 'stderr.log'):
            raise ValueError('actual Movie0 reads differ from the requested schedule')
        result['recorded_movie_reads_match'] = True
    terminal = read(destination / 'stdout.log')
    if window_cadence:
        result['window_cadence']=cadence_observation(destination/'stderr.log',terminal['ticks'])
    replay_samples = compare.samples(destination / 'stderr.log')
    comparison = compare.compare(baseline, replay_samples)
    if variant_metadata:
        first = variant_metadata['first_changed_move']
        observed_prefix = sorted(move for move in baseline.keys() | replay_samples.keys() if move < first)
        mismatch = next((move for move in observed_prefix if baseline.get(move) != replay_samples.get(move)), None)
        comparison['variant_prefix'] = dict(first_changed_move=first, observed_moves=len(observed_prefix),
                                            last_observed_move=observed_prefix[-1] if observed_prefix else None,
                                            first_difference=mismatch)
    comparison['replay_observation'] = compare.replay_observation(
        baseline, replay_samples, baseline_terminal, terminal, comparison)
    write(destination / 'comparison.json', comparison)
    result.update(terminal=terminal, baseline_terminal=baseline_terminal,
                  terminal_changes={k: {'reference': baseline_terminal.get(k), 'replay': terminal.get(k)}
                                    for k in baseline_terminal.keys() | terminal.keys()
                                    if baseline_terminal.get(k) != terminal.get(k)},
                  status='replayed-evidence-only', comparison_sha256=digest(destination / 'comparison.json'),
                  launch_sha256=digest(destination / 'launch.json'), static_inputs=pins.static_inputs)
    write(destination / 'verification.json', result)
    if timed_out or child.returncode not in (0, 3, 4) or not result['input_identity_unchanged'] or not result['absent_card_remained_absent']:
        raise ValueError('replay integrity failed; see verification.json')
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('reference', 'receipt', 'destination'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--verify-idle-retry', action='store_true',
                        help='allow observed Retry inputs only after proving they were unused on every tick')
    parser.add_argument('--match-movie-polls', action='store_true',
                        help='repeat the observed frame and EOF reads from the reference run')
    parser.add_argument('--variant-tape', type=Path, help='change physical controls on the same tick/Move timeline')
    parser.add_argument('--static-input-reference', type=Path,
                        help='borrow verified ISO and decoder file identities while keeping the original tape and timing')
    parser.add_argument('--sound-exit-reference', type=Path,
                        help='use measured title audio polls from a recording with an identical R100 startup')
    parser.add_argument('--timeout', type=float, default=300)
    parser.add_argument('--tick-cap', type=int, help='bounded prefix; keep tape unchanged and record cap changes')
    parser.add_argument('--window-cadence',action='store_true',help='pace at30000/1001 and require the actual cadence report')
    args = parser.parse_args()
    try:
        result = run(args.reference.resolve(), args.receipt.resolve(), args.destination.resolve(), args.timeout,
                     match_movie_polls=args.match_movie_polls, variant_tape=args.variant_tape,
                     sound_exit_reference=args.sound_exit_reference, tick_cap=args.tick_cap, window_cadence=args.window_cadence,
                     static_input_reference=args.static_input_reference, verify_idle_retry=args.verify_idle_retry)
        print(json.dumps(result, indent=2))
    except (OSError, ValueError, KeyError) as error:
        parser.exit(1, str(error) + '\n')


if __name__ == '__main__':
    main()
