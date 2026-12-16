"""Group recorded CPU stops for investigation, without launching a replay."""
import argparse
import hashlib
import importlib.util
import json
import math
from pathlib import Path
import re
import sys

SPEC = importlib.util.spec_from_file_location('cpu_replay', Path(__file__).with_name('replay-startup-cpu-case.py'))
cpu = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(cpu)
watch = cpu.watch
STRICT = 'NATIVE_FRONTIER'
TAKE = 'QA_PLAYER_TAKE_REJECT'
PLAYER = 'QA_PLAYER_FRAME_STOP'
DAMAGE = 'QA_ENEMY_DAMAGE_STOP'
ENEMY = 'QA_ENEMY_STOP'
STOP_TAGS = (STRICT, TAKE, PLAYER, DAMAGE, ENEMY, 'QA_IMPACT_STOP')
ACTOR = ('kind', 'stamp', 'dependency', 'state', 'phase', 'variant', 'hp')
CONTACT = ('effect', 'power', 'bank', 'program', 'flags')
REQUEST = 'NATIVE_ATTACHED_SOUND_REQUEST'
SEQUENCE = 'NATIVE_SEQUENCE_SOUND_STOP'
VOICE = 'CPU_REPLAY_VOICE'


def record(data):
    value = json.loads(data, object_pairs_hook=watch.CORE.unique_object,
                       parse_constant=watch.CORE.invalid_constant)
    if not isinstance(value, dict):
        raise ValueError('expected a JSON object')
    return value


def select(row, *keys):
    return {key: row[key] for key in keys if key in row}


def recorded_inputs(launch):
    """Keep the recorded identities without following any paths in the receipt."""
    inputs = select(launch, 'exe_sha256', 'tape_sha256', 'movie_poll_schedule_sha256',
                    'sound_exit_schedule_sha256')
    card = launch.get('card_before', launch.get('profile_before'))
    if (not isinstance(card, dict) or 'exe_sha256' not in inputs or 'tape_sha256' not in inputs
            or any(not isinstance(v, str) or not re.fullmatch('[0-9a-f]{64}', v)
                   for v in (*inputs.values(), *card.values()))):
        raise ValueError('missing or invalid recorded inputs')
    canonical = json.dumps(card, sort_keys=True, separators=(',', ':')).encode('utf-8')
    return dict(inputs, card_before=card, card_manifest_sha256=hashlib.sha256(canonical).hexdigest())


def recorded_prefix(case, bound, proof, size, launch, exit_code):
    raw = (case / 'comparison.json').read_bytes()
    if hashlib.sha256(raw).hexdigest() != proof.get('comparison_sha256'):
        raise ValueError('comparison hash mismatch')
    comparison = record(raw)
    n = comparison.get('through_tick')
    if type(n) is not int or not 1 <= n <= bound['through_tick']:
        raise ValueError('comparison exceeds completed ticks or is empty')
    baseline = comparison.get('baseline_sha256')
    if (not isinstance(baseline, str) or not re.fullmatch('[0-9a-f]{64}', baseline)
            or baseline != launch.get('baseline_sha256')):
        raise ValueError('missing or conflicting baseline')
    counts = {'raw': n, 'state': n}
    expected = dict(status='matched', from_tick=1, raw_from_index=0, raw_through_index=n - 1,
                    matched=counts, explicitly_ignored_fields=[], selected_fields='all JSON fields',
                    buffered_unconsumed_bytes=0, consumed_complete_bytes=size,
                    consumed_prefix_sha256=bound['trace_sha256'], child_exit=exit_code)
    # JSON comparison distinguishes true from 1 and integral floats from integers.
    for row, fields in ((comparison, expected), (launch, dict(through_tick=n)),
                        (proof, dict(through_tick=n, compared=counts, exit=exit_code))):
        for key, value in fields.items():
            if json.dumps(row.get(key), sort_keys=True) != json.dumps(value, sort_keys=True):
                raise ValueError('missing or inconsistent ' + key)
    if comparison.get('first_difference') is not None:
        raise ValueError('comparison also reports a difference')
    if 'comparison_bound' in launch or 'comparison_bound' in proof:
        limit = launch.get('comparison_bound')
        if (not isinstance(limit, dict) or limit != proof.get('comparison_bound')
                or limit.get('trace_sha256') != baseline or limit.get('through_tick') != n):
            raise ValueError('conflicting recorded baseline bound')
    child = comparison.get('owned_child')
    if child is not None and (not isinstance(child, dict) or type(child.get('returncode')) is not int
                              or child['returncode'] != exit_code
                              or child.get('stopped_by_runner') is not False):
        raise ValueError('inconsistent recorded child exit')
    seconds = proof.get('seconds')
    if (type(seconds) not in (int, float) or not math.isfinite(seconds) or seconds < 0
            or type(comparison.get('elapsed_seconds')) not in (int, float)
            or seconds != comparison['elapsed_seconds']):
        raise ValueError('missing or conflicting run duration')
    return dict(case=str(case), tick=bound['terminal_tick'], matched_pairs=n,
                completed_after_prefix=bound['through_tick'] - n, seconds=seconds,
                baseline_sha256=baseline, trace_sha256=bound['trace_sha256'],
                recorded_inputs=recorded_inputs(launch))


def terminal_markers(path, terminal, *, stopped=True, sounds=None, check_tail=False):
    """Use only markers between the final applied sample and its state."""
    with path.open('rb') as stream:
        start = max(0, path.stat().st_size - 256 * 1024)
        stream.seek(start)
        if start:
            stream.readline()
        lines = stream.readlines()[-200:]
    markers = []
    in_frame = ended = False
    cleanup = 0
    for raw in lines:
        tag, _, body = raw.partition(b' ')
        tag = tag.decode('ascii', errors='replace').strip()
        if check_tail:
            if not raw.endswith(b'\n') or (ended and tag in (watch.RAW, watch.STATE)):
                raise ValueError('truncated or extra terminal data')
            if raw.startswith((b'CPU replay host cleanup', b'Native game services cleanup failed')):
                if not ended or raw.strip() != b'CPU replay host cleanup complete':
                    raise ValueError('failed or misplaced cleanup')
                cleanup += 1
        if tag == watch.RAW:
            if check_tail and in_frame:
                raise ValueError('unpaired terminal sample')
            in_frame = watch.raw_record(raw.decode('ascii'))[0] == terminal['tick']
        elif tag == watch.STATE and in_frame:
            if check_tail:
                require({'terminal': record(body)}, 'terminal', terminal)
            in_frame, ended = False, True
        elif sounds is not None and stopped and (in_frame or ended) and tag in (REQUEST, SEQUENCE, VOICE):
            # The probe prints its final voice snapshot after QA_NATIVE_STATE.
            # Request and sequence diagnostics belong inside the applied tick.
            event = record(body)
            if tag == REQUEST and type(event.get('status')) is int and event['status'] == 0:
                if event.get('disposition') == 'request_failed':
                    raise ValueError('conflicting sound request status')
                continue
            if (tag == VOICE) != ended or (in_frame and markers) or tag in sounds:
                raise ValueError('ambiguous or misplaced sound diagnostic')
            if tag == REQUEST and SEQUENCE in sounds:
                raise ValueError('sound failure after sequence stop')
            sounds[tag] = event
        elif tag in STOP_TAGS and ended:
            raise ValueError('stop marker after terminal state')
        elif tag in STOP_TAGS and in_frame:
            row = record(body)
            if not isinstance(row.get('pc'), str) or row['pc'].upper() != terminal['frontier'].upper():
                raise ValueError('conflicting terminal marker')
            for key, expected in (('room', terminal.get('room')), ('work_clock', terminal['tick']),
                                  ('tick', terminal['tick'])):
                if key in row and (type(row[key]) is not int or row[key] != expected):
                    raise ValueError('conflicting terminal ' + key)
            if 'status' in row or tag == STRICT:
                if type(row.get('status')) is not int or row['status'] <= 0:
                    raise ValueError('invalid rejection status')
            if tag in (PLAYER, STRICT):
                view = row.get('owner' if tag == PLAYER else 'player')
                if tag == STRICT or row.get('take_owner_is_player') is True:
                    check_player(view, terminal)
            markers.append((tag, row))
    if check_tail and cleanup != 1:
        raise ValueError('expected one terminal cleanup')
    if not ended or bool(markers) != stopped:
        raise ValueError('missing or conflicting stop evidence in terminal window')
    return markers


def require(row, key, expected):
    # In Python True == 1. Evidence must agree on both type and value.
    if key not in row or json.dumps(row[key], sort_keys=True) != json.dumps(expected, sort_keys=True):
        raise ValueError('missing or conflicting ' + key)


def check_player(view, terminal):
    # QA_NATIVE_STATE publishes HP and only the low three action bytes.
    if not isinstance(view, dict) or view.get('state') is None:
        return
    if 'player' in terminal:
        player = terminal['player']
        if not isinstance(player, list) or len(player) != 6 or any(type(v) is not int for v in player):
            raise ValueError('invalid terminal player')
        require(view, 'hp', player[0])
        require(view, 'state', player[3] | player[4] << 8)
        require(view, 'phase', player[5])
    if 'xyz' in terminal and view.get('position_bits') is not None:
        require(view, 'position_bits', terminal['xyz'])


def location(row):
    for key in ('file', 'function'):
        if not isinstance(row.get(key), str) or not row[key].strip() or not row[key].isprintable():
            raise ValueError('missing or invalid ' + key)
    if type(row.get('line')) is not int or row['line'] <= 0:
        raise ValueError('missing or invalid line')


def integers(row, keys):
    if not isinstance(row, dict):
        raise ValueError('missing marker object')
    for key in keys:
        if type(row.get(key)) is not int or not 0 <= row[key] <= 0xffffffff:
            raise ValueError('missing or invalid ' + key)


def actor(row, key, *, enemy):
    view = row.get(key)
    integers(view, ACTOR if enemy else ('kind', 'state', 'phase', 'variant', 'hp'))
    if view['state'] > 65535 or view['phase'] > 255 or view['variant'] > 255:
        raise ValueError('invalid ' + key + ' state')
    require(view, 'state_word', view['state'] | view['phase'] << 16 | view['variant'] << 24)
    return view


def sound_context(sounds, markers, terminal):
    """Bind a failure within the terminal tick. A trailing snapshot alone has no tick."""
    request, seq, voice = (sounds.get(tag) for tag in (REQUEST, SEQUENCE, VOICE))
    if request is None and (seq is None or voice is None):
        return {}
    if request is not None:
        require(request, 'frontier', int(terminal['frontier'], 16))
        require(request, 'disposition', 'request_failed')
        require(request, 'returned_handle', 0)
        integers(request, ('status', 'requested_bank', 'requested_program'))
        if not request['status']:
            raise ValueError('missing failed sound status')
    event = seq if seq is not None else request
    if seq is not None:
        integers(seq, ('bank', 'program', 'flags', 'claims_sequence', 'valid_sequence', 'resolved_origin'))
        if not seq['resolved_origin'] <= seq['valid_sequence'] <= seq['claims_sequence'] <= 1:
            raise ValueError('conflicting SEQ origin')
        # se_voice rejects failed claims at 2CBF78 before request_attached_origin.
        if seq['claims_sequence'] and not seq['valid_sequence'] and (
                request is not None or terminal['frontier'].upper() != '002CBF78'):
            raise ValueError('conflicting rejected SEQ claim')
        bank, program = seq['bank'], seq['program']
        if request is not None:
            for key, value in dict(requested_bank=bank, requested_program=program, part=seq['part'],
                                   actor=seq['actor'], sequence_origin=seq['valid_sequence'],
                                   resolved_origin=seq['resolved_origin']).items():
                require(request, key, value)
    else:
        bank, program = request['requested_bank'], request['requested_program']
    if type(event.get('part')) is not int:
        raise ValueError('invalid voice part')
    rows = dict(markers)
    enemy = ENEMY in rows
    view = actor(event, 'actor', enemy=enemy)
    if voice is not None:
        expected = dict(bank=bank, program=program, part=event['part'], kind=view['kind'],
                        actor_state_known=1, actor_state=view['state'], actor_phase=view['phase'],
                        actor_variant=view['variant'], update=0)
        if enemy:
            expected['dependency'] = view['dependency']
        if seq is not None:
            expected['flags'] = seq['flags']
        for key, value in expected.items():
            require(voice, key, value)
    if enemy:
        move = rows[ENEMY]
        for key in ('stamp', 'state', 'phase', 'variant', 'hp'):
            require(move, key, view[key])
        require(move, 'runtime_dependency', view['dependency'])
    elif PLAYER in rows:
        check_player(view, terminal)
        require(rows[PLAYER], 'state', view['state_word'])
        require(rows[PLAYER], 'hp', view['hp'])
        if rows[PLAYER].get('take_owner_is_player') is True:
            require(rows[PLAYER]['owner'], 'kind', view['kind'])
    else:
        return {}
    fields = {'voice.bank': bank, 'voice.program': program, 'voice.part': event['part']}
    for key in ('kind', 'state', 'phase', 'variant', 'hp'):
        fields['actor.' + key] = view[key]
    if seq is not None and seq['claims_sequence']:
        # record_words contains the pending 12-byte request even if the
        # sequence proof failed. Preserve that distinction through reporting.
        words, motion = seq['record_words'], seq['motion']
        if (not isinstance(words, list) or len(words) != 3 or
                any(type(v) is not int or not 0 <= v <= 0xffffffff for v in words)):
            raise ValueError('invalid SEQ record words')
        integers(seq, ('record_index',))
        integers(motion, ('motion_offset', 'sequence_offset', 'resource_bytes'))
        for key in ('bound', 'complete', 'sequence_valid', 'stage', 'owner_matches',
                    'request_matches', 'model_matches', 'work_matches'):
            require(motion, key, 1)
        require(motion, 'pending', 4)
        if (seq['record_index'] >= 65535 or motion['motion_offset'] + 8 > motion['resource_bytes'] or
                motion['sequence_offset'] + 32 + 12 * (seq['record_index'] + 1) > motion['resource_bytes']):
            raise ValueError('SEQ request outside motion resource')
        if enemy and 'death_context' in move:
            for key in ('motion_offset', 'sequence_offset'):
                require(move['death_context'], key, motion[key])
        fields.update({'seq.record_index': seq['record_index'], 'seq.frame': words[0] & 0xffff,
                       'seq.valid_sequence': seq['valid_sequence'], 'seq.resolved_origin': seq['resolved_origin'],
                       'seq.raw_bank': words[2] & 255, 'seq.raw_sound': words[0] >> 16,
                       'seq.motion_offset': motion['motion_offset'], 'seq.sequence_offset': motion['sequence_offset']})
    return fields


def player_take(take, frame):
    """The rejection reports the source move. The outer frame's state belongs to PL00."""
    location(frame)
    integers(take, ('room', 'stamp', 'source_kind', 'dependency', 'source_move', 'phase',
                    'registered_r200', 'take_flags', 'take_kind', 'take_power', 'take_bank',
                    'take_cue', 'residual'))
    integers(frame, ('work_clock', 'status', 'source_sequence'))
    source = actor(frame, 'source', enemy=True)
    owner = actor(frame, 'owner', enemy=False)
    for key, name in (('stamp', 'stamp'), ('source_kind', 'kind'), ('dependency', 'dependency'),
                      ('source_move', 'state'), ('phase', 'phase')):
        require(take, key, source[name])
    if take['pc'].upper() != '0012C0F8' or take['registered_r200'] > 1 or type(frame.get('damage')) is not int:
        raise ValueError('invalid player Take rejection')
    expected = dict(function='damage_frame', status=4, stage=10, damage_stage=4, room=take['room'],
                    pending_known=True, take_binding_known=True, take_owner_is_player=True,
                    source_is_player=False, source_status=0, owner_status=0,
                    source_kind=source['kind'], source_dependency=source['dependency'],
                    source_stamp=source['stamp'], source_state=source['state_word'],
                    state=owner['state_word'], hp=owner['hp'], pending_damage=frame['damage'],
                    take_give=take['take_kind'], pending_give=take['take_kind'],
                    damage_kind=take['take_kind'], take_program=take['take_cue'],
                    **select(take, 'take_power', 'take_bank', 'take_flags', 'residual'))
    for key, value in expected.items():
        require(frame, key, value)
    # Cached sound requests can precede this Take. Use the committed packet.
    context = select(frame, 'source_kind', 'source_dependency', 'source_stamp', 'source_sequence',
                     'take_power', 'take_bank', 'take_program', 'take_flags', 'damage', 'residual')
    context.update(select(take, 'take_kind', 'source_move', 'registered_r200'))
    context.update(source_phase=source['phase'], source_variant=source['variant'], source_hp=source['hp'])
    context.update({'player.' + k: owner[k] for k in ('state', 'phase', 'variant', 'hp')})
    if 'input' in frame:
        integers(frame['input'], ('sequence',))
        context['player.sequence'] = frame['input']['sequence']
    return context


def enemy_caller(caller, move):
    """The hit call's stage and Move's stage are separate cursors."""
    integers(caller, ('room', 'work_clock', 'stage', 'rank'))
    integers(caller.get('contact'), CONTACT)
    if type(caller.get('source_is_player')) is not bool:
        raise ValueError('unknown contact source')
    # gh_frontier_actor emits explicit null enemy slots for an OM source.
    # Keep the receiver and enemy-to-enemy records on the full layout.
    integers(caller.get('source'), ('kind',))
    scenery = not caller['source_is_player'] and 0x300 <= caller['source']['kind'] < 0x400
    source = actor(caller, 'source', enemy=not (caller['source_is_player'] or scenery))
    if scenery:
        integers(source, ('original_vtable',))
        if source['original_vtable'] in (0, 0x4479c8, 0x41d220):
            raise ValueError('invalid scenery source')
        for key in ('handle', 'stamp', 'dependency'):
            require(source, key, None)
    player = actor(caller, 'player', enemy=False)
    if caller['source_is_player']:
        for key in ACTOR:
            if key in player:
                require(source, key, player[key])
    receiver = actor(caller, 'receiver', enemy=True)
    integers(move, ('room', 'stage', 'status', 'dependency'))
    for key in ('stamp', 'state', 'phase', 'variant', 'hp'):
        require(move, key, receiver[key])
    # Request dependency can change at runtime. Compare the actor to +564.
    require(move, 'runtime_dependency', receiver['dependency'])
    if 'receiver_guard_fields' in caller:
        fields = caller['receiver_guard_fields']
        integers(fields, ('behavior', 'status', 'sequence_flags'))
        require(move, 'flags16d0', fields['behavior'])
        require(move, 'flags16d4', fields['status'])
        if 'death_context' in move:
            require(move['death_context'], 'sequence_flags', fields['sequence_flags'])


def effect_stop_pair(markers):
    """0014FB48 emits gh_effect_status before Move translates it to motion status."""
    if [tag for tag, _ in markers] != [STRICT, ENEMY]:
        return False
    (_, inner), (_, outer) = markers
    if (inner.get('guard') != 'sequence_effect.begin' or
            inner.get('function') != 'gh_enemy_sequence_effects_0014fb48' or
            inner.get('pc') != '00306528' or outer.get('pc') != inner['pc'] or
            type(inner.get('status')) is not int or inner['status'] not in (1, 2, 3) or
            type(outer.get('status')) is not int or outer['status'] != 4):
        return False
    integers(inner, ('room',))
    require(outer, 'room', inner['room'])
    receiver = inner.get('receiver')
    integers(receiver, ('stamp', 'state', 'phase', 'variant', 'hp', 'dependency'))
    for key in ('stamp', 'state', 'phase', 'variant', 'hp'):
        require(outer, key, receiver[key])
    require(outer, 'runtime_dependency', receiver['dependency'])
    integers(inner.get('effect_call'), ('bank', 'index'))
    return True


def rejection_chain(markers):
    """Validate nested emissions in log order before choosing the primary site."""
    if len({v['status'] for _, v in markers if 'status' in v}) > 1 and not effect_stop_pair(markers):
        raise ValueError('conflicting terminal rejection statuses')
    rows = {}
    for tag, row in markers:
        if tag == STRICT and row.get('guard') == 'enemy_take.caller':
            tag = 'caller'
        if tag in rows:
            raise ValueError('ambiguous terminal rejection chain')
        rows[tag] = row
    order = list(rows)
    if PLAYER in rows or TAKE in rows:
        if order not in ([PLAYER], [TAKE, PLAYER]):
            raise ValueError('incomplete or conflicting player stop')
        return rows
    nested = [DAMAGE, STRICT, 'caller', ENEMY]
    if [key for key in order if key in nested] != [key for key in nested if key in rows]:
        raise ValueError('out-of-order enemy stop chain')
    caller = rows.get('caller')
    if caller:
        if STRICT in rows:
            primary = rows[STRICT]
            for key in ('receiver', 'source', 'player', 'contact', 'source_is_player', 'stage', 'rank',
                        'work_clock', 'heat_active', 'call_effect'):
                # The phase-zero caller emits null before the hit effect is latched.
                if key == 'call_effect' and caller.get('stage') == 0 and caller.get(key) is None:
                    continue
                if key in primary:
                    require(caller, key, primary[key])
        elif order != [DAMAGE, 'caller', ENEMY]:
            raise ValueError('missing specific rejection before enemy caller')
        else:
            location(rows[DAMAGE])
            location(caller)
    if ENEMY in rows and (caller or (STRICT in rows and DAMAGE in rows)):
        enemy_caller(caller or rows[STRICT], rows[ENEMY])
    if DAMAGE in rows:
        damage = rows[DAMAGE]
        if not damage.get('function'):
            raise ValueError('missing enemy damage function')
        if STRICT in rows:
            for key in ('function', 'file', 'line'):
                if key in rows[STRICT]:
                    require(damage, key, rows[STRICT][key])
    return rows


def classify(markers):
    rows = rejection_chain(markers)
    caller = rows.get('caller')
    tag = next(key for key in STOP_TAGS if key in rows)
    row = rows[PLAYER] if tag == TAKE else rows[tag]
    marker = select(row, 'file', 'line')
    if 'file' in marker and (not isinstance(marker['file'], str) or not marker['file'].isprintable()):
        raise ValueError('invalid marker file')
    if 'line' in marker and (type(marker['line']) is not int or marker['line'] <= 0):
        raise ValueError('invalid marker line')
    if tag == DAMAGE and caller:
        marker['caller'] = select(caller, 'function', 'guard', 'stage', 'rank', 'file', 'line')
        row = dict(row, status=caller['status'])
    reason = select(row, 'function', 'guard', 'stage', 'rank', 'status', 'damage_stage', 'ai_pc')
    if tag == STRICT and (not isinstance(row.get('guard'), str) or not row['guard'].strip()
                          or row['guard'].endswith('.caller')):
        raise ValueError('missing specific strict guard')
    if tag != STRICT and not (row.get('function') or type(row.get('stage')) is int):
        raise ValueError('stop lacks function or stage')
    for key in ('function', 'guard', 'ai_pc'):
        if key in reason and (not isinstance(reason[key], str) or not reason[key].strip()
                              or not reason[key].isprintable()):
            raise ValueError('invalid marker ' + key)
    for key in ('stage', 'rank', 'damage_stage'):
        if key in reason and type(reason[key]) is not int:
            raise ValueError('invalid marker ' + key)
    reason = dict(pc=row['pc'].upper(), tag=tag, **reason)
    if tag == TAKE:
        marker['rejection'] = rows[TAKE]
        return reason, player_take(rows[TAKE], row), marker
    if tag == DAMAGE and caller:
        row = caller
    context = select(row, 'dependency', 'runtime_dependency', 'stamp', 'state', 'phase', 'variant', 'hp', 'resource_row',
                     'call_effect', 'damage_kind', 'source_kind', 'source_dependency', 'take_program',
                     'source_stamp', 'source_state', 'source_sequence', 'take_power', 'take_bank', 'take_flags')
    for key, fields in (('receiver', ACTOR), ('source', ACTOR), ('player', ACTOR),
                        ('contact', CONTACT), ('death_context', ('sequence_flags', 'motion_offset', 'sequence_offset')),
                        ('sound', ('bank', 'program')), ('effect_call', ('bank', 'index', 'selector'))):
        if row.get(key) is not None:
            if not isinstance(row[key], dict):
                raise ValueError('invalid state object ' + key)
            context.update({key + '.' + k: v for k, v in select(row[key], *fields).items()})
    if any(v is not None and type(v) is not int for v in context.values()):
        raise ValueError('invalid state variant')
    if row.get('source_is_player') is not None:
        if type(row['source_is_player']) is not bool:
            raise ValueError('invalid contact ownership')
        context['source_is_player'] = row['source_is_player']
    if tag == DAMAGE and caller:
        context.update({'caller.stage': caller['stage'], 'caller.rank': caller['rank']})
    return reason, context, marker


def batch_outcome(case, route, executable, launch, bound, proof, run):
    """Reconcile raw route receipts without opening a path named in a receipt."""
    terminal = proof['terminal']
    for key, expected in dict(unit='raw/state pairs', matched=run['matched_pairs'],
                              terminal_tick=run['tick'], room=run['room'], frontier=terminal['frontier'],
                              verification_sha256=bound['verification_sha256']).items():
        require(route, key, expected)
    require(launch, 'exe_sha256', executable)
    require(launch, 'reference', route['reference'])
    options = route.get('requested_options', {})
    if not isinstance(options, dict):
        raise ValueError('invalid route options')
    if 'comparison_bound' in proof or options.get('through_last_complete') or 'comparison_bound' in route:
        require(route, 'comparison_bound', proof['comparison_bound'])
        require(route, 'completed_after_prefix', run['completed_after_prefix'])
        require(route, 'terminal_phase', terminal['phase'])
    for key in ('movie_read_timing', 'sound_exit_waits', 'window_cadence'):
        if key in route or key in proof:
            require(route, key, proof[key])
    argv = launch['argv']
    if (not isinstance(argv, list) or len(argv) < 7 or argv[5] != '--raw-r200-tape'
            or not isinstance(argv[4], str) or not re.fullmatch('[1-9][0-9]*', argv[4])):
        raise ValueError('missing raw tape or tick limit')
    cap = int(argv[4])
    if 'tick_cap' in options:
        require(options, 'tick_cap', cap)
    code = proof['exit']
    stopped = code == 4
    if (type(code) is not int or code not in (0, 3, 4) or run['tick'] > cap
            or (code == 3 and run['tick'] != cap) or terminal['phase'] != int(stopped)
            or stopped != (terminal['frontier'] != '00000000')):
        raise ValueError('inconsistent exit, terminal phase, frontier or tick limit')
    output = record((case / 'stdout.log').read_bytes())
    for key, expected in dict(ticks=run['tick'], room=f"{run['room']:04X}", probe_complete=code == 0,
                              phase=terminal['phase'], frontier=terminal['frontier']).items():
        require(output, key, expected)
    run.update(name=route['name'], cap=cap, frontier=terminal['frontier'],
               outcome={0: 'probe-complete', 3: 'tick-cap', 4: 'stop'}[code])


def triage_bound(case):
    """Hash the trace but decode only its terminal window, never claim a fresh prefix check."""
    data = (case / 'verification.json').read_bytes()
    proof = record(data)
    require(proof, 'status', 'verified-prefix')
    require(proof, 'host_cleanup', {'status': 'complete'})
    terminal = proof['terminal']
    integers(terminal, ('tick', 'phase', 'room'))
    if terminal['phase'] not in (0, 1) or not re.fullmatch('[0-9a-fA-F]{8}', terminal['frontier']):
        raise ValueError('invalid terminal phase or PC')
    require(proof, 'applied_samples', terminal['tick'])
    require(proof, 'trace_sha256', cpu.digest(case / 'stderr.log'))
    return dict(terminal_tick=terminal['tick'], through_tick=terminal['tick'] - terminal['phase'],
                verification_sha256=hashlib.sha256(data).hexdigest(), trace_sha256=proof['trace_sha256']), proof


def inspect_case(case, route=None, executable=None, *, triage=False):
    path = case / 'stderr.log'
    before = path.stat()
    bound, proof = triage_bound(case) if triage else cpu._complete_bound(case, require_cleanup=True)
    terminal = proof['terminal']
    if not isinstance(terminal['frontier'], str) or (
            route is None and (terminal['phase'] != 1 or terminal['frontier'] == '00000000')):
        raise ValueError('no nonzero rejected terminal frontier')
    launch = record((case / 'launch.json').read_bytes())
    run = recorded_prefix(case, bound, proof, before.st_size, launch, 4 if route is None else proof['exit'])
    run['room'] = terminal.get('room')
    if route is not None:
        batch_outcome(case, route, executable, launch, bound, proof, run)
    sounds = {}
    markers = terminal_markers(path, terminal, stopped=terminal['phase'] == 1, sounds=sounds, check_tail=triage)
    if route is not None and 'terminal_source_stops' in proof:
        saved = proof['terminal_source_stops']
        if not isinstance(saved, list) or any(not isinstance(row, dict) for row in saved):
            raise ValueError('invalid recorded source markers')
        shared = (TAKE, PLAYER, DAMAGE, ENEMY)
        require({'markers': [row for row in saved if row.get('tag') in shared]}, 'markers',
                [dict(tag=tag, **row) for tag, row in markers if tag in shared])
    reason = context = None
    if markers:
        reason, context, run['marker'] = classify(markers)
        voice = sound_context(sounds, markers, terminal)
        if voice:
            context = {**voice, **context}
            run['marker']['sound_evidence'] = list(sounds)
        if triage:
            context = contact_variant(markers, context, run)
            reason['executable_sha256'] = executable
    after = path.stat()
    if (before.st_size, before.st_mtime_ns) != (after.st_size, after.st_mtime_ns):
        raise ValueError('trace changed during inspection')
    return reason, context, run


EVIDENCE_ERRORS = (OSError, ValueError, KeyError, TypeError, OverflowError, RecursionError)


def summarize(cases):
    stops, excluded, seen = [], [], set()
    for case in cases:
        try:
            case = Path(case).resolve()
            if case in seen:
                raise ValueError('duplicate case path')
            seen.add(case)
            stops.append(inspect_case(case))
        except EVIDENCE_ERRORS as error:
            excluded.append(dict(case=str(case), error=str(error)))
    return group_stops(stops, excluded)


def group_stops(stops, excluded):
    groups, runs = {}, []
    for reason, context, run in stops:
        runs.append(run)
        group = groups.setdefault(json.dumps(reason, sort_keys=True), dict(reason=reason, variants={}))
        variant = group['variants'].setdefault(json.dumps(context, sort_keys=True),
                                               dict(context=context, runs=[]))
        variant['runs'].append(run)
    ordered = sorted(groups.values(), key=lambda g: (-sum(len(v['runs']) for v in g['variants'].values()),
                                                     g['reason']['pc']))
    for group in ordered:
        group['variants'] = list(group['variants'].values())
    pcs = sorted({g['reason']['pc'] for g in ordered})
    matched = sum(run['matched_pairs'] for run in runs)
    applied = sum(run['tick'] for run in runs)
    totals = dict(runs=len(runs), matched_pairs=matched, applied_samples=applied,
                  completed_after_prefix=sum(run['completed_after_prefix'] for run in runs),
                  sum_run_seconds=round(math.fsum(run['seconds'] for run in runs), 6))
    return dict(schema_version=1, totals=totals, groups=ordered, excluded=excluded,
                frontier_evidence_args=['--address', ','.join(pcs)] if pcs else [],
                scope='Recorded stops only. Groups are investigation leads. Prefixes refer to each run\'s '
                      'own recorded baseline. No baseline replay, source identity, skip safety or savings inferred.')


def timing_choice(runs):
    """A scheduling hint within one rejection group and one recorded executable."""
    shortest = min(runs, key=lambda r: (r['tick'], r['seconds'], r['name']))
    longest = min(runs, key=lambda r: (-r['tick'], r['seconds'], r['name']))
    fastest = min(runs, key=lambda r: (r['seconds'], r['tick'], r['name']))
    ratio = None
    if longest['tick'] != shortest['tick'] and min(shortest['seconds'], longest['seconds']) > 0:
        ratio = round(longest['seconds'] / shortest['seconds'], 4)
    return dict(fastest=fastest['name'] if fastest['seconds'] > 0 else None,
                shortest=shortest['name'], longest=longest['name'], long_over_short_seconds=ratio)


def inspect_batch(path, *, triage=False):
    path = path.resolve()
    if path.is_dir():
        path /= 'results.json'
    batch = record(path.read_bytes())
    routes = batch['routes']
    if not isinstance(routes, list) or not routes or any(not isinstance(r, dict) for r in routes):
        raise ValueError('invalid routes in ' + str(path))
    names = [r.get('name') for r in routes]
    if (any(not isinstance(n, str) or not re.fullmatch('[a-z][a-z0-9-]{0,63}', n)
            or re.fullmatch('con|aux|nul|prn|(?:com|lpt)[1-9]', n) for n in names)
            or len(set(names)) != len(names)):
        raise ValueError('invalid or duplicate route names')
    require(batch, 'passed', all(r.get('passed') is True for r in routes))
    stops, excluded, outcomes = [], [], []
    for route in routes:
        case = path.parent / route['name']
        try:
            if route.get('passed') is not True:
                raise ValueError('route did not verify its prefix')
            if 'adopted_from' in route or case.resolve() != case:
                raise ValueError('only local cases supported, inspect the original batch')
            reason, context, run = inspect_case(case, route, batch['executable_sha256'], triage=triage)
        except EVIDENCE_ERRORS as error:
            excluded.append(dict(case=str(case), error=str(error)))
            outcomes.append(dict(name=route['name'], outcome='unknown'))
            continue
        outcomes.append(select(run, 'name', 'outcome', 'matched_pairs', 'completed_after_prefix',
                               'tick', 'cap', 'frontier', 'seconds'))
        if reason:
            # Within one build a distinct rejection site can share the same
            # PC and cursor. Group across builds only in legacy case mode.
            reason.update(select(run['marker'], 'file', 'line'))
            if not triage:
                context['room'] = run['room']
            stops.append((reason, context, run))
    return path, batch, stops, excluded, outcomes


def summarize_batch(path):
    path, batch, stops, excluded, outcomes = inspect_batch(path)
    result = group_stops(stops, excluded)
    for group in result['groups']:
        runs = [r for v in group['variants'] for r in v['runs']]
        group['timing'] = timing_choice(runs)
        for variant in group['variants']:
            variant['timing'] = timing_choice(variant['runs'])
        # Try the cheapest example of each distinct variant before repeats.
        leads = {v['timing']['fastest'] or v['timing']['shortest'] for v in group['variants']}
        priority = sorted(runs, key=lambda r: (r['name'] not in leads, r['seconds'] or math.inf,
                                               r['tick'], r['name']))
        group['diagnostic_order'] = [r['name'] for r in priority]
    first = min((r for r in outcomes if r['outcome'] == 'stop'), key=lambda r: r['tick'], default=None)
    result.update(batch=str(path), routes=outcomes, earliest_observed_stop=first,
                  executable_sha256=batch['executable_sha256'])
    return result


def contact_variant(markers, context, run):
    """Pair the hit guard with the outer Move's live resource and completed invocation."""
    rows = rejection_chain(markers)
    hit, move = rows.get(STRICT), rows.get(ENEMY)
    if move:
        run['stamp'] = move.get('stamp')
    if not hit or not move or 'caller' not in rows or hit.get('source_is_player') is not True:
        return dict(context, single_case=run['case'], separate='no paired player contact')
    guard, player = hit.get('receiver_guard_fields'), hit.get('player_guard_fields')
    dc = move.get('death_context')
    try:
        location(hit)
        enemy_caller(hit, move)
        integers(hit, ('rank', 'stage', 'heat_active', 'call_effect'))
        integers(guard, ('mode', 'sequence_flags', 'behavior', 'status', 'timer_bits', 'counter_selector',
                         'hit_selector', 'dodge_selector', 'threshold_selector', 'saved_hp', 'retained_power', 'item560'))
        integers(player, ('skill', 'boost', 'input_action'))
        integers(dc, ('motion_offset', 'sequence_offset', 'sequence_flags', 'sample430', 'last_sample_bits',
                      'resource_extent', 'end_count', 'call_start', 'call_blend', 'call_flags', 'call_release'))
        for key in ('registered', 'parts_ready', 'resource_same', 'bound', 'complete', 'sequence_valid',
                    'call_complete', 'call_same_owner'):
            require(dc, key, 1)
        for name, offset in (('call_motion', 'motion_offset'), ('call_candidate', 'sequence_offset')):
            require(dc, name, dc[offset])
            if not 0 < dc[offset] < dc['resource_extent']:
                raise ValueError('out-of-range ' + offset)
        require(rows['caller'], 'receiver_guard_fields', guard)
        require(rows['caller'], 'player_guard_fields', player)
        require(dc, 'sequence_flags', guard['sequence_flags'])
        if hit.get('effect_call') is not None or hit.get('decision_fields') is not None:
            raise ValueError('additional effect or decision context')
    except (KeyError, TypeError, ValueError) as error:
        return dict(context, single_case=run['case'], separate=str(error))
    # Keep the stamp, room and facing on the route, not in the contact key.
    run['pose'] = select(guard, 'yaw_bits', 'facing_bits')
    context.pop('receiver.stamp', None)
    context.update(heat=hit['heat_active'], request_dependency=move['dependency'], move_stage=move['stage'],
                   actor_guard={k: v for k, v in guard.items() if k not in run['pose']},
                   player_guard=player, motion=dc)
    return context


def triage_batches(paths):
    stops, excluded, batches, seen = [], [], [], set()
    for item in paths:
        path = item.resolve()
        if path.is_dir():
            path /= 'results.json'
        if path in seen:
            raise ValueError('duplicate batch ' + str(path))
        seen.add(path)
        path, batch, rows, errors, routes = inspect_batch(path, triage=True)
        batches.append(dict(path=str(path), executable_sha256=batch['executable_sha256'], routes=routes))
        for reason, context, run in rows:
            if 'rank' in reason:
                context['rank'] = reason.pop('rank')
            stops.append((reason, context, run))
        excluded.extend(errors)
    result = group_stops(stops, excluded)
    result.update(batches=batches, scope='Recorded contact leads only. Checked receipt hashes and terminal windows. '
                  'No prefix revalidation or equivalence inference. Keep all routes for regression.')
    for group in result['groups']:
        for variant in group['variants']:
            variant['runs'].sort(key=lambda r: (r['seconds'] or math.inf, r['tick'], r['case']))
        group['variants'].sort(key=lambda v: (-len(v['runs']), v['runs'][0]['seconds'] or math.inf))
    return result


def triage_text(result):
    routes = [r for batch in result['batches'] for r in batch['routes']]
    lines = [result['scope'], f"{len(routes)} routes, {result['totals']['runs']} stops, "
             f"{sum(r['outcome'] == 'tick-cap' for r in routes)} at cap, {len(result['excluded'])} excluded"]
    for group in result['groups']:
        reason = group['reason']
        site = reason.get('guard') or reason.get('function') or reason['tag']
        lines.append(f"{reason['pc']} {site} {reason.get('file', '?')}:{reason.get('line', '?')} "
                     f"exe={reason['executable_sha256'][:10]} variants={len(group['variants'])}")
        for variant in group['variants']:
            c = variant['context']
            if 'separate' in c:
                lines.append('  separate: ' + c['separate'])
            else:
                m, g = c['motion'], c['actor_guard']
                lines.append(f"  dep={c['receiver.dependency']:03X} mode={g['mode']} "
                             f"{c['receiver.state']:04X}p{c['receiver.phase']}v{c['receiver.variant']} "
                             f"HP={c['receiver.hp']} flags={g['behavior']:08X}/{g['status']:08X} "
                             f"MOT/SEQ=0x{m['motion_offset']:X}/0x{m['sequence_offset']:X} mask=0x{m['sequence_flags']:X} "
                             f"sample={m['last_sample_bits']:08X} blend={m['call_blend']} "
                             f"flags=0x{m['call_flags']:X} release={m['call_release']} "
                             f"source={c['source.state']:04X}p{c['source.phase']}v{c['source.variant']} "
                             f"Give={c['contact.effect']:02X}/{c['contact.power']} "
                             f"rank={c['rank']} heat={c['heat']} skill={c['player_guard']['skill']}")
            for r in variant['runs']:
                path = Path(r['case'])
                lines.append(f"    {path.parent.name}/{path.name}@{r['tick']} R{r['room']:03X} "
                             f"stamp={r.get('stamp', '?')} {r['seconds']:.3f}s")
    lines.extend(f"Excluded {row['case']} ({row['error']})" for row in result['excluded'])
    return '\n'.join(lines)


def context_text(context):
    groups = {}
    for key, value in context.items():
        if value is None:
            continue
        if 'voice.bank' in context:
            if key in ('state', 'phase', 'variant', 'hp') and value == context.get('actor.' + key):
                continue
            if key.startswith('death_context.') and value == context.get('seq.' + key.split('.')[1]):
                continue
        if key.startswith(('source_', 'take_')) and key != 'source_is_player':
            key = key.replace('_', '.', 1)
        group, _, name = key.rpartition('.')
        if group == 'sound':
            group = 'frame_sound'
        if group == 'seq' and context.get('seq.valid_sequence') == 0:
            group = 'seq_claim'
        if name in ('kind', 'dependency', 'runtime_dependency', 'state', 'move', 'sequence', 'raw_sound', 'raw_bank',
                    'effect', 'program', 'bank', 'motion_offset', 'sequence_offset', 'room', 'resource_row'):
            value = f'0x{value:X}'
        groups.setdefault(group, []).append(f'{name}={value}')
    return ' '.join(f"{group}[{' '.join(fields)}]" if group else ' '.join(fields)
                    for group, fields in groups.items())


def summary_text(result):
    totals = result['totals']
    lines = [f"{totals['runs']} stops in {len(result['groups'])} groups, {len(result['excluded'])} excluded"]
    if totals['runs']:
        lines.append(f"Matched to respective baselines {totals['matched_pairs']}/{totals['applied_samples']} applied, "
                     f"{totals['completed_after_prefix']} further completed ticks, "
                     f"{totals['sum_run_seconds']:.3f}s summed run time (overlapping runs counted separately)")
    for group in result['groups']:
        r = group['reason']
        lines.append(' '.join([r['pc'], r['tag']] + [f'{k}={v}' for k, v in r.items() if k not in ('pc', 'tag')]))
        if 'timing' in group:
            t = group['timing']
            ratio = t['long_over_short_seconds']
            lines.append(f"  fastest={t['fastest']} shortest={t['shortest']} longest={t['longest']} "
                         f"long/short={str(ratio) + 'x' if ratio is not None else 'n/a'} "
                         f"variants={len(group['variants'])} order={','.join(group['diagnostic_order'])}")
        for variant in group['variants']:
            fields = context_text(variant['context'])
            if fields:
                lines.append('  ' + fields)
            for run in sorted(variant['runs'], key=lambda entry: entry['seconds']):
                inputs = run['recorded_inputs']
                marker = run['marker']
                at = f" {marker['file']}:{marker['line']}" if 'file' in marker and 'line' in marker else ''
                lines.append(f"    {Path(run['case']).name}@{run['tick']}  {run['seconds']:.3f}s "
                             f"matched={run['matched_pairs']} exe={inputs['exe_sha256'][:10]} "
                             f"card={inputs['card_manifest_sha256'][:10]}{at}")
    if result['frontier_evidence_args']:
        lines.append('frontier-evidence.py arguments  ' + ' '.join(result['frontier_evidence_args']))
    lines.extend(f"Excluded {row['case']} ({row['error']})" for row in result['excluded'])
    return '\n'.join(lines)


def batch_text(result):
    lines = [result['batch']]
    for r in result['routes']:
        line = f"  {r['name']} {r['outcome']}"
        if r['outcome'] != 'unknown':
            line += (f" matched=1..{r['matched_pairs']} further={r['completed_after_prefix']} "
                     f"tick={r['tick']}/{r['cap']} pc={r['frontier']} {r['seconds']:.3f}s")
        lines.append(line)
    first = result['earliest_observed_stop']
    if first:
        lines.append(f"First observed stop after its prefix  {first['name']}@{first['tick']} {first['frontier']}")
    lines.append(summary_text(result))
    return '\n'.join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('cases', nargs='*', type=Path)
    parser.add_argument('--batch', action='append', type=Path,
                        help='Existing raw route batch directory or results.json, repeat for separate builds')
    parser.add_argument('--triage', action='store_true',
                        help='Group player contacts across --batch inputs by build and observed motion. '
                             'Hash traces, parse terminal windows only, print a compact list.')
    parser.add_argument('--output', type=Path, help='Fresh JSON file, with compact text on stdout')
    args = parser.parse_args()
    try:
        if bool(args.cases) == bool(args.batch):
            parser.error('supply case directories or --batch')
        if args.triage:
            if not args.batch:
                parser.error('--triage needs --batch')
            result = triage_batches(args.batch)
            excluded = bool(result['excluded'])
        elif args.batch:
            batches = [summarize_batch(path) for path in args.batch]
            result = dict(schema_version=1, batches=batches,
                          scope='Raw prefix matches only. Tick caps do not certify probe completion. '
                                'Timing ratios compare recorded route costs, including scheduling. '
                                'Keep all routes and variants for independent verification.')
            excluded = any(b['excluded'] for b in batches)
        else:
            result = summarize(args.cases)
            excluded = bool(result['excluded'])
        data = json.dumps(result, indent=2, allow_nan=False) + '\n'
        if args.output:
            with args.output.open('x', encoding='utf-8', newline='\n') as stream:
                stream.write(data)
        if args.triage:
            print(triage_text(result))
        elif args.output:
            if args.batch:
                print('\n'.join(batch_text(b) for b in batches))
                print(result['scope'])
            else:
                print(summary_text(result))
        else:
            print(data, end='')
        return 65 if excluded else 0
    except EVIDENCE_ERRORS as error:
        print(str(error), file=sys.stderr)
        return 65


if __name__ == '__main__':
    raise SystemExit(main())
