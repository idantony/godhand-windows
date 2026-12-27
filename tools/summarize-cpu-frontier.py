"""Summarize one existing CPU case; never run, compare, or repair the game."""
import argparse
from collections import deque
import gzip
import zlib
import hashlib
import json
from pathlib import Path
import re
import sys

TAKE_TAGS = ('QA_R100_DEVIL_TAKE_PREFLIGHT', 'QA_R100_NORMAL_TAKE_PREFLIGHT')
TAGS = TAKE_TAGS + ('QA_ITEM_CREDIT', 'QA_ITEM_AWARD', 'QA_REGISTERED_COUNTER69_TAKE',
        'QA_NATIVE_STATE', 'QA_R100_GATE', 'CPU_REPLAY_VOICE', 'QA_ENEMY_STOP',
        'QA_ENEMY_DAMAGE_STOP', 'QA_ENEMY_HIT_STATE', 'QA_IMPACT_STOP', 'QA_EFFECT_CREATE_STOP', 'CPU_REPLAY_EFFECT',
        'QA_PLAYER_FRAME_STOP', 'QA_PLAYER_PROP', 'QA_PLAYER_PROP_STOP', 'NATIVE_FRONTIER', 'NATIVE_ATTACHED_SOUND_REQUEST',
        'NATIVE_ATTACHED_SOUND_LIFECYCLE', 'NATIVE_SEQUENCE_SOUND_STOP')


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()


def document(path):
    if not path.is_file():
        return {'status': 'missing', 'path': str(path)}, None
    fact = {'status': 'present', 'path': str(path), 'sha256': digest(path)}
    try:
        value = json.loads(path.read_text(encoding='utf-8-sig'), parse_constant=reject_constant)
        if not isinstance(value, dict):
            raise ValueError('expected object')
    except (ValueError, UnicodeError):
        fact['status'] = 'malformed'
        return fact, None
    return fact, value


def empty():
    return {'status': 'not_observed', 'count': 0, 'line': None, 'value': None}


def reject_constant(value):
    raise ValueError('nonfinite JSON constant: ' + value)


def number(value):
    return 'missing' if value is None else f'{value}(0x{value:04X})' if type(value) is int and value >= 0 else str(value)


class ReplayTimeline:
    """Keep recent room entries, sound waits and extra polls in the same log pass."""

    def __init__(self):
        self.rooms = deque(maxlen=128)
        self.exits = deque(maxlen=128)
        self.polls = deque(maxlen=16)
        self.entries = self.epochs = self.samples = self.invalid = self.gaps = 0
        self.last_tick = self.room = None

    def state(self, value):
        tick, room, state = (value.get(k) for k in ('tick', 'room', 'state'))
        if (any(type(i) is not int for i in (tick, room, state)) or tick < 1
                or not 0 <= room <= 0xffff):
            self.invalid += 1
            self.room = self.last_tick = None
            return
        if self.last_tick is not None and tick != self.last_tick + 1:
            self.gaps += 1
            self.room = None
        self.last_tick = tick
        if state == 4 and room != self.room:
            self.entries += 1
            self.rooms.append(dict(tick=tick, room=room))
        self.room = room if state == 4 else None

    def sound(self, payload):
        try:
            row = json.loads(payload, parse_constant=reject_constant)
            if not isinstance(row, dict):
                raise ValueError
            tick, epoch, room, dest, nodes, ready = (
                row.get(k) for k in ('tick', 'epoch', 'room', 'next_room', 'se_nodes', 'raw_ready'))
            if (any(type(i) is not int or i < 0 for i in (tick, epoch, room, dest, nodes, ready))
                    or ready > 1):
                raise ValueError
        except ValueError:
            self.invalid += 1
            return
        prev = self.exits[-1] if self.exits else None
        if (prev is None or (epoch, room, dest) != (prev['epoch'], prev['room'], prev['next_room'])
                or tick < prev['last_tick']):
            self.epochs += 1
            self.exits.append(dict(epoch=epoch, room=room, next_room=dest, first_tick=tick,
                                   blocked_polls=0, first_raw_ready=None, peak_se_nodes=0))
        current = self.exits[-1]
        current['last_tick'] = tick
        current['peak_se_nodes'] = max(nodes, current['peak_se_nodes'])
        if not ready:
            current['blocked_polls'] += 1
        elif current['first_raw_ready'] is None:
            current['first_raw_ready'] = tick

    def peripheral(self, payload):
        if not re.fullmatch(r'[0-9]{1,20} [0-9]{1,20}(?: -?[0-9]{1,10}){10}', payload):
            self.invalid += 1
            return
        tick, ordinal, _ = payload.split(' ', 2)
        self.samples += 1
        self.polls.append(dict(tick=int(tick), ordinal=int(ordinal)))

    def report(self):
        return dict(room_entries=self.entries, recent_rooms=list(self.rooms),
                    sound_wait_groups=self.epochs, recent_sound_waits=list(self.exits),
                    extra_input_samples=self.samples, recent_extra_inputs=list(self.polls),
                    invalid_records=self.invalid, state_tick_gaps=self.gaps)


def scan(path, timeline=None):
    observations = {tag: empty() for tag in TAGS + ('QA_SE_PCM',)}
    matched_lifecycle = empty()
    request_handle = None
    applied_tick = None
    frame_frontiers = {}
    if not path.is_file():
        return {'status': 'missing', 'path': str(path)}, observations, matched_lifecycle
    h = hashlib.sha256()
    compressed = path.suffix == '.gz'
    with (gzip.open(path, 'rb') if compressed else path.open('rb')) as stream:
        for number, raw in enumerate(stream, 1):
            h.update(raw)
            line = raw.decode('utf-8', errors='replace').rstrip('\r\n')
            tag, _, payload = line.partition(' ')
            if tag == 'QA_R200_APPLIED':
                match = re.fullmatch(r'(\d+)(?: -?\d+){8}', payload)
                # CPU raw sample index N is applied by the step producing state N+1.
                applied_tick = int(match[1]) + 1 if match else None
                frame_frontiers = {}
            if timeline is not None:
                if tag == 'QA_SOUND_EXIT_WAIT':
                    timeline.sound(payload)
                elif tag == 'QA_PERIPHERAL_INPUT':
                    timeline.peripheral(payload)
            if tag not in observations:
                continue
            old = observations[tag]
            row = {'status': 'observed', 'count': old['count'] + 1,
                   'line': number, 'value': None}
            try:
                if tag == 'QA_SE_PCM':
                    fields = dict(re.findall(r'(\w+)=([^\s]+)', payload))
                    value = {'fields': fields}
                    for key, count in (('descriptor', 12), ('sample', 4)):
                        words = fields.get(key, '').split(',')
                        complete = len(words) == count and all(
                            re.fullmatch('[0-9A-Fa-f]{8}', w) for w in words)
                        value[key + '_words'] = words if complete else None
                        if not complete:
                            row['status'] = 'partial'
                    if not fields:
                        raise ValueError('empty PCM record')
                else:
                    value = json.loads(payload, parse_constant=reject_constant)
                    if not isinstance(value, dict):
                        raise ValueError('expected object')
                if tag == 'NATIVE_FRONTIER':
                    row['applied_tick'] = applied_tick
                    if (not raw.endswith(b'\n') or not isinstance(value.get('pc'), str)
                            or not re.fullmatch(r'[0-9A-Fa-f]{8}', value['pc'])
                            or int(value['pc'], 16) == 0 or type(value.get('status')) is not int
                            or value['status'] <= 0):
                        raise ValueError('expected complete rejected frontier record')
                row['value'] = value
                if tag == 'NATIVE_FRONTIER' and applied_tick is not None:
                    key = value['pc'].upper()
                    if key not in frame_frontiers:
                        frame_frontiers[key] = dict(row)
                    row['first_rejection'] = frame_frontiers[key]
            except ValueError:
                row['status'] = 'malformed'
            observations[tag] = row
            if timeline is not None and tag == 'QA_NATIVE_STATE':
                timeline.state(row['value'] or {})
            if tag == 'NATIVE_ATTACHED_SOUND_REQUEST':
                request_handle = (row['value'] or {}).get('returned_handle')
                matched_lifecycle = empty()  # A previous cue is never this request's submit.
            elif tag == 'NATIVE_ATTACHED_SOUND_LIFECYCLE' and request_handle:
                if (row['value'] or {}).get('original_handle') == request_handle:
                    matched_lifecycle = dict(row)
    log = {'status': 'present', 'path': str(path), 'sha256': h.hexdigest()}
    if compressed:
        # Keep sha256 tied to the named artifact. Replay receipts hash the
        # original stream before compression, so preserve both identities.
        log.update(plain_sha256=h.hexdigest(), sha256=digest(path))
    return log, observations, matched_lifecycle


def native_frontier_hex_fields(value):
    """Format known integer fields for display while preserving raw evidence.

    Deliberately exclude float bit patterns, positions, clocks and HP. Unknown
    fields are not guessed to be masks or addresses. Invalid/missing values
    have no hex representation, including bool and signed/out-of-range ints.
    """
    if not isinstance(value, dict):
        return {}
    groups = {
        '': ('room', 'status'),
        'receiver': ('kind', 'dependency', 'state', 'state_word'),
        'source': ('kind', 'dependency', 'state', 'state_word'),
        'player': ('kind', 'dependency', 'state', 'state_word'),
        'receiver_guard_fields': ('sequence_flags', 'behavior', 'status'),
        'contact': ('effect', 'flags'),
    }
    result = {}
    for group, names in groups.items():
        fields = value.get(group) if group else value
        if not isinstance(fields, dict):
            continue
        for name in names:
            item = fields.get(name)
            if type(item) is int and 0 <= item <= 0xFFFFFFFF:
                result[(group + '.' if group else '') + name] = f'0x{item:08X}'
    return result


def native_frontier_summary(observations):
    # Retain the last record by line order, including malformed records. A PC
    # alone can recur thousands of frames later and never proves attribution.
    row = observations['NATIVE_FRONTIER']
    result = dict(row, terminal_match=None, association=row['status'])
    result['hex_fields'] = native_frontier_hex_fields(row.get('value'))
    if row['status'] != 'observed':
        return result
    state = observations['QA_NATIVE_STATE']
    terminal = state['value'] or {}
    if row.get('applied_tick') is None or state['status'] != 'observed':
        result['association'] = 'unassociated_missing_tick_or_terminal'
    else:
        result['terminal_match'] = (row['applied_tick'] == terminal.get('tick')
            and row['line'] < state['line']
            and row['value']['pc'].upper() == str(terminal.get('frontier', '')).upper())
        result['association'] = 'terminal_tick_and_pc' if result['terminal_match'] else 'historical_or_unmatched'
    return result


def source_identity(case, source=None, receipt=None):
    launch_fact, launch = document(case / 'launch.json')
    launch = launch or {}
    argv = launch.get('argv', launch.get('command', []))
    exe = Path(argv[0]) if isinstance(argv, list) and argv else None
    if exe and not exe.is_absolute():
        exe = case / exe
    receipt = Path(receipt).resolve() if receipt else exe.parent / 'receipt.json' if exe else None
    receipt_fact, recorded = document(receipt) if receipt else ({'status': 'not_identified'}, None)
    build_fact, build = document(receipt.with_name('build-report.json')) if receipt else ({'status': 'not_identified'}, None)
    inputs = launch.get('input_sha256', {})
    expected = launch.get('exe_sha256', inputs.get(str(exe)) if isinstance(inputs, dict) else None)
    executable = {'path': str(exe) if exe else None, 'recorded_sha256': expected,
                  'actual_sha256': digest(exe) if exe and exe.is_file() else None}
    executable['matches_launch'] = (executable['actual_sha256'] == expected
                                    if executable['actual_sha256'] and expected else None)
    executable['matches_receipt'] = (expected == recorded.get('executable_sha256')
                                    if expected and recorded else None)
    anchor = (build_fact.get('sha256') == recorded.get('report_sha256')
              if recorded and recorded.get('report_sha256') and build else None)
    mapping = (build or {}).get('source_sha256', {})
    source_map = {'status': 'recorded' if mapping else 'missing',
                  'file_count': len(mapping), 'build_report_matches_receipt': anchor,
                  'sha256': hashlib.sha256(json.dumps(mapping, sort_keys=True).encode()).hexdigest() if mapping else None}
    if source is None:
        for item in (recorded or {}).get('command', []):
            if Path(item).name == 'build-windows.py':
                source = Path(item).parent.parent
                break
    current = {'status': 'not_checked', 'path': str(source) if source else None}
    if source is not None and mapping:
        source = Path(source).resolve()
        changed, missing, unsafe = [], [], []
        for name, sha in sorted(mapping.items()):
            target = (source / name).resolve()
            if not target.is_relative_to(source):
                unsafe.append(name)
            elif not target.is_file():
                missing.append(name)
            elif digest(target) != sha:
                changed.append(name)
        current = {'status': 'invalid_map' if unsafe else 'different' if changed or missing else 'matched_compiled_inputs',
                   'path': str(source), 'checked_count': len(mapping),
                   'changed_count': len(changed), 'missing_count': len(missing),
                   'changed': changed[:20], 'missing': missing[:20], 'unsafe': unsafe[:20]}
    return {'launch': launch_fact, 'receipt': receipt_fact, 'build_report': build_fact,
            'executable': executable, 'compiled_source_map': source_map, 'current_source': current}


def summarize(case, *, source=None, receipt=None):
    case = Path(case).resolve()
    trace = case / 'stderr.log'
    if not trace.is_file() and (case / 'stderr.full.log.gz').is_file():
        trace = case / 'stderr.full.log.gz'
    timeline = ReplayTimeline()
    log, observations, lifecycle = scan(trace, timeline)
    comparison_fact, comparison = document(case / 'comparison.json')
    comparison = comparison or {}
    compared = {'file': comparison_fact, 'status': comparison.get('status'),
                'first_difference': comparison.get('first_difference'),
                'matched': comparison.get('matched'), 'through_tick': comparison.get('through_tick'),
                'explicitly_ignored_fields': comparison.get('explicitly_ignored_fields')}
    request = observations['NATIVE_ATTACHED_SOUND_REQUEST']
    r = request['value'] or {}
    life = lifecycle['value'] or {}
    if request['status'] == 'malformed':
        stage = 'unknown_malformed_request'
    elif r.get('disposition') == 'request_failed' or (type(r.get('status')) is int and r['status'] != 0):
        stage = 'request_failed'
    elif lifecycle['status'] == 'observed' and life.get('decision') == 'queued' and type(life.get('native_voice')) is int and life['native_voice'] > 0:
        stage = 'submitted_observed'
    elif r.get('disposition') == 'voice_prepared' and r.get('returned_handle') and r.get('pcm_frames', 0) > 0:
        stage = 'prepared_observed'
    elif request['status'] == 'observed':
        stage = 'request_observed'
    elif observations['CPU_REPLAY_VOICE']['status'] == 'observed':
        stage = 'request_context_only'
    elif observations['CPU_REPLAY_VOICE']['status'] == 'malformed':
        stage = 'unknown_malformed_context'
    else:
        stage = 'not_observed'
    terminal = observations['QA_NATIVE_STATE']['value'] or {}
    stop = observations['QA_ENEMY_STOP']['value'] or {}
    context = stop.get('death_context') if isinstance(stop.get('death_context'), dict) else {}
    voice = observations['CPU_REPLAY_VOICE']['value'] or {}
    pcm = observations['QA_SE_PCM']['value'] or {}
    fields = pcm.get('fields', {})
    request_key = f"{r.get('requested_bank')}/{r.get('requested_program')}"
    known_tuple = type(r.get('requested_bank')) is int and type(r.get('requested_program')) is int
    pcm_match = fields.get('request') == request_key if fields.get('request') and known_tuple else None
    # A gate record may be thousands of ticks older than the terminal
    # sample. Never interpret its counter as the current player's HP.
    player_state = terminal.get('player')
    hp = player_state[0] if isinstance(player_state, list) and player_state else None
    gate = observations['QA_R100_GATE']['value'] or {}
    lines = [f"comparison: {compared['status'] or comparison_fact['status']}"
             + (f"; checked through tick {compared['through_tick']}" if compared['through_tick'] is not None else '')
             + (f"; first difference tick {compared['first_difference'].get('tick')} {compared['first_difference'].get('field')}" if compared['first_difference'] else ''),
             f"terminal: tick {terminal.get('tick')} frontier {terminal.get('frontier')} phase {terminal.get('phase')} "
             + f"room {number(terminal.get('room'))} player HP {hp if type(hp) is int else 'missing'}",
             f"last request stage: {stage}; CPU bank/program {number(voice.get('bank'))}/{number(voice.get('program'))}; recorded request {number(r.get('requested_bank'))}/{number(r.get('requested_program'))}",
             (f"last enemy stop: request/runtime dep {number(stop.get('dependency'))}/{number(stop.get('runtime_dependency'))}; default_counter {context.get('default_counter')}; call complete/same_owner/release {context.get('call_complete')}/{context.get('call_same_owner')}/{context.get('call_release')}"
              if stop else 'last enemy stop: ' + observations['QA_ENEMY_STOP']['status'])]
    if timeline.rooms:
        tail = list(timeline.rooms)[-8:]
        lines.append('Recent rooms ' + ' -> '.join(f"R{v['room']:03X}@{v['tick']}" for v in tail))
    if timeline.exits:
        wait = timeline.exits[-1]
        lines.append(f"Last sound wait in R{wait['room']:03X} at {wait['first_tick']} "
                     f"had {wait['blocked_polls']} blocked polls and up to {wait['peak_se_nodes']} SE nodes")
    if timeline.polls:
        lines.append(f"Extra input samples {timeline.samples}, last at {timeline.polls[-1]['tick']}")
    if type(gate.get('tick')) is int and type(gate.get('counter')) is int:
        lines.append(f"last observed R100 gate: tick {gate['tick']} counter {gate['counter']}")
    effect = observations['QA_EFFECT_CREATE_STOP']['value'] or {}
    if effect:
        lines.append(f"last effect creation stop: pc {effect.get('pc')} "
                     f"at {effect.get('function')} line {effect.get('line')} stage {effect.get('stage')} "
                     f"bank/index {number(effect.get('bank'))}/{number(effect.get('index'))} "
                     f"row {effect.get('row')} of {effect.get('count')} positioned {effect.get('positioned')}")
    emitter = observations['CPU_REPLAY_EFFECT']['value'] or {}
    if emitter:
        lines.append(f"last replay effect: pc {emitter.get('pc')} slot {emitter.get('emitter_slot')} "
                     f"bank/index {number(emitter.get('bank'))}/{number(emitter.get('index'))} "
                     f"part {emitter.get('est_part')} actor {emitter.get('actor_stamp')} "
                     f"dependency {number(emitter.get('actor_dependency'))}")
    decision = stop.get('decision_context')
    manager_fields = ('pair_request_5a5', 'pair_signal_5a2', 'inhibit_5b5', 'grab_53c', 'evade_53d')
    if (isinstance(decision, dict) and type(decision.get('known')) is int
            and decision['known'] == 1 and all(type(decision.get(k)) is int
            and 0 <= decision[k] <= 255 for k in manager_fields)):
        lines.append("enemy manager " + " ".join(f"{k}={decision[k]:02X}" for k in manager_fields))
    move = stop.get('move_context')
    if isinstance(move, dict) and move.get('known') == 1 and all(
            type(move.get(k)) is int for k in ('stage', 'home_mode', 'timer_bits', 'distance_bits')):
        lines.append(f"last enemy movement: stage {move['stage']} home mode {move['home_mode']} "
                     f"timer bits {move['timer_bits']:08X} distance bits {move['distance_bits']:08X}")
    # Both legacy tag names contain R100 even on other maps. Use the
    # recorded terminal room and retain the contact's own clock separately.
    # A malformed later record must not silently inherit a previous packet.
    take_tag = max(TAKE_TAGS, key=lambda tag: observations[tag]['line'] or 0)
    take = observations[take_tag]
    if take['count']:
        if take['status'] == 'observed':
            v = take['value']
            lines.append(f"last Take preflight: clock {v.get('work_clock')} "
                         f"effect/power {v.get('effect')}/{v.get('power')} "
                         f"bank/program {v.get('bank')}/{v.get('program')} flags {v.get('take_flags')} "
                         f"Heat {v.get('heat_active')} HP {v.get('hp')} "
                         f"receiver {number(v.get('receiver_state'))} SEQ {number(v.get('sequence_flags'))} "
                         f"source {number(v.get('source_state'))}")
        else:
            lines.append(f"last Take preflight: {take['status']} at line {take['line']}")
    # A credited item can still be waiting for its cue. A prior award
    # might even be in another room. Never infer completion by pairing them.
    credit = observations['QA_ITEM_CREDIT']['value'] or {}
    if credit:
        lines.append(f"last item credit: tick {credit.get('tick')} room {number(credit.get('room'))} "
                     f"kind {number(credit.get('kind'))} price {credit.get('price')} "
                     f"money {credit.get('before')} -> {credit.get('after')}")
    award = observations['QA_ITEM_AWARD']['value'] or {}
    if award:
        lines.append(f"last item award: tick {award.get('tick')} room {number(award.get('room'))} "
                     f"kind {number(award.get('kind'))} money {award.get('money')} "
                     f"bank/program {award.get('bank')}/{award.get('program')}")
    guard = observations['QA_REGISTERED_COUNTER69_TAKE']['value'] or {}
    if guard:
        lines.append(f"last guard contact: clock {guard.get('work_clock')} rank {guard.get('rank')} "
                     f"state {number(guard.get('state'))} SEQ {number(guard.get('sequence'))} "
                     f"effect/power {guard.get('effect')}/{guard.get('power')} "
                     f"HP {guard.get('previous_hp')} -> {guard.get('hp')} before reaction "
                     f"timer bits {number(guard.get('timer_bits'))} RNG index {guard.get('rng_index')}")
    prop = observations['QA_PLAYER_PROP']['value'] or {}
    if prop:
        lines.append(f"last prop event: {prop.get('event')} tick {prop.get('tick')} room {number(prop.get('room'))} "
                     f"handle {prop.get('handle')} kind {number(prop.get('kind'))} state {number(prop.get('state'))} "
                     f"give {prop.get('give')} flags {number(prop.get('flags'))}")
    prop_stop = observations['QA_PLAYER_PROP_STOP']['value'] or {}
    if prop_stop:
        lines.append(f"last prop request stop: pc {prop_stop.get('pc')} handle {prop_stop.get('handle')} "
                     f"kind {number(prop_stop.get('kind'))} table {prop_stop.get('vtable')} reverse {prop_stop.get('reverse')}")
    player = observations['QA_PLAYER_FRAME_STOP']['value'] or {}
    if player:
        owner = player.get('owner') if isinstance(player.get('owner'), dict) else {}
        lines.append(f"last player stop: pc {player.get('pc')} owner_phase {owner.get('phase', 'missing')} work_clock {player.get('work_clock')}")
    frontier = native_frontier_summary(observations)
    v = frontier['value'] or {}
    lines.append(f"last strict frontier: {frontier['status']} at line {frontier['line']}; {frontier['association']}")
    if frontier['terminal_match'] is True:
        receiver = v.get('receiver') if isinstance(v.get('receiver'), dict) else {}
        contact = v.get('contact') if isinstance(v.get('contact'), dict) else {}
        player = v.get('player') if isinstance(v.get('player'), dict) else {}
        first = frontier.get('first_rejection', {})
        first_value = first.get('value') or {}
        lines.append(f"first strict guard: {first_value.get('guard')} stage/rank {first_value.get('stage')}/{first_value.get('rank')} at line {first.get('line')}; final guard {v.get('guard')} at line {frontier['line']}")
        lines.append(f"strict failure: pc {v.get('pc')} guard {v.get('guard')} stage/rank {v.get('stage')}/{v.get('rank')} "
                     f"receiver {receiver.get('handle')} kind {receiver.get('kind')} state {receiver.get('state_word')} "
                     f"HP {receiver.get('hp')} player HP {player.get('hp')}; "
                     f"contact effect/power {contact.get('effect')}/{contact.get('power')} "
                     f"bank/program {contact.get('bank')}/{contact.get('program')} flags {contact.get('flags')}; "
                     f"work_clock {v.get('work_clock')} Heat {v.get('heat_active')}")
        if frontier['hex_fields']:
            lines.append('strict field hex: ' + ' '.join(
                key + '=' + value for key, value in frontier['hex_fields'].items()))
    # The same 35FC stop can refer to a different actor, remapped bank
    # or sample. Preserve raw PCM tags even when no request was published.
    if fields:
        sample = pcm.get('sample_words')
        lines.append(f"last PCM check: line {fields.get('line', 'missing')} "
                     f"request {fields.get('request', 'missing')} selected {fields.get('selected', 'missing')} "
                     f"room {fields.get('room', 'missing')} kind {fields.get('kind', 'missing')} "
                     f"state {fields.get('state', 'missing')} sample {sample[0] if sample else 'missing'}")
    identity = source_identity(case, source, receipt)
    lines += [f"PCM metadata: {observations['QA_SE_PCM']['status']}; where {fields.get('where', 'missing')}; matches last request {pcm_match}",
              f"source: {identity['current_source']['status']} (compiled inputs only)"]
    return {'schema_version': 1, 'case': str(case), 'log': log,
            'comparison': compared, 'observations': observations,
            'timeline': timeline.report(),
            'last_native_frontier': frontier,
            'voice_stage': {'status': stage, 'matching_lifecycle': lifecycle,
                            'applies_to': 'last_attached_request' if request['count'] else 'CPU_context_or_missing',
                            'pcm_metadata_matches_last_request': pcm_match,
                            'audibility_claimed': False},
            'identity': identity, 'summary_text': '\n'.join(lines),
            'scope': 'Existing observations only; no replay, semantic diagnosis, source repair or strict-prefix acceptance.'}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('case', type=Path)
    parser.add_argument('--source', type=Path, help='Compare recorded compiled inputs with this source; otherwise use receipt source path')
    parser.add_argument('--receipt', type=Path, help='Explicit receipt when launch does not identify its adjacent receipt')
    parser.add_argument('--output', type=Path, help='Fresh JSON file; print short text to stdout')
    args = parser.parse_args()
    try:
        result = summarize(args.case, source=args.source, receipt=args.receipt)
        text = json.dumps(result, indent=2, sort_keys=True, allow_nan=False) + '\n'
        if args.output:
            with args.output.open('x', encoding='utf-8', newline='\n') as stream:
                stream.write(text)
            print(result['summary_text'])
        else:
            print(text, end='')
        return 0
    except (OSError, EOFError, zlib.error, ValueError, TypeError) as error:
        print(str(error), file=sys.stderr)
        return 65


if __name__ == '__main__':
    raise SystemExit(main())
