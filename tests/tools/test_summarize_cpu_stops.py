"""Offline stop triage over small, hash-bound raw/state traces."""
import contextlib
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

SCRIPT = Path(__file__).resolve().parents[2] / 'tools/summarize-cpu-stops.py'
SPEC = importlib.util.spec_from_file_location('cpu_stops', SCRIPT)
stops = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(stops)
PC = '0020A7E0'
PLAYER_PC = '0012C0F8'
SOUND_PC = '002CBF78'


def strict(guard='hit.reaction', state=6400, **extra):
    return 'NATIVE_FRONTIER', dict(pc=PC, status=4, function='hit', guard=guard,
                                   stage=3, rank=1, receiver=dict(state=state), **extra)


def view(kind, stamp, dependency, state, hp):
    return dict(kind=kind, stamp=stamp, dependency=dependency, state=state, phase=1, variant=0,
                state_word=state | 0x10000, hp=hp)


def player_chain(move=0x4500, power=20, player_state=0):
    reject = dict(pc=PLAYER_PC, room=259, stamp=5, source_kind=516, dependency=522,
                  source_move=move, phase=1, registered_r200=0, take_flags=3, take_kind=66,
                  take_power=power, take_bank=0, take_cue=246, residual=power // 4)
    frame = dict(pc=PLAYER_PC, file='player.c', line=88, function='damage_frame', status=4,
                 stage=10, damage_stage=4, room=259, work_clock=3, pending_known=True,
                 damage=power - power // 4, pending_damage=power - power // 4, residual=power // 4,
                 damage_kind=66, take_give=66, pending_give=66, take_binding_known=True,
                 take_flags=3, take_program=246, take_power=power, take_bank=0,
                 source_kind=516, source_stamp=5, source_dependency=522, source_sequence=2305,
                 source_state=move | 0x10000, source_status=0, owner_status=0, source_is_player=False,
                 take_owner_is_player=True, hp=84, state=player_state | 0x10000,
                 source=view(516, 5, 522, move, 148), owner=view(256, None, None, player_state, 84),
                 sound={'bank': 0, 'program': 291})
    return (stops.TAKE, reject), (stops.PLAYER, frame)


def enemy_chain(source_stamp=3, effect=46):
    damage = dict(pc=PC, file='damage.c', line=1927, function='environment_hit')
    caller = dict(pc=PC, file='move.c', line=500, function='hit', guard='enemy_take.caller',
                  room=259, work_clock=3, stage=0, rank=1, status=4, source_is_player=False,
                  receiver_guard_fields=dict(behavior=8, status=16, sequence_flags=1),
                  receiver=view(516, 7, 515, 0, 74), source=view(516, source_stamp, 512, 769, 0),
                  player=view(256, None, None, 8960, 100),
                  contact=dict(effect=effect, power=10, bank=4294967295, program=0, flags=3))
    move = dict(pc=PC, stage=2, status=4, room=259, stamp=7, dependency=515,
                runtime_dependency=515, state=0, phase=1, variant=0, hp=74,
                flags16d0=8, flags16d4=16, death_context={'sequence_flags': 1})
    return (stops.DAMAGE, damage), (stops.STRICT, caller), (stops.ENEMY, move)


def paired_hit(*, stamp=7, motion=96, sequence=128, mask=0, behavior=8, power=10, heat=0, tick=3):
    _, (_, caller), move = enemy_chain()
    actor = view(256, None, None, 0x0b00, 7)
    caller.update(work_clock=tick, source_is_player=True, source=actor, player=actor, heat_active=heat,
                  player_guard_fields=dict(skill=37, boost=0, input_action=1312), call_effect=None)
    caller['receiver'].update(stamp=stamp, state=0x4700, state_word=0x14700)
    caller['receiver_guard_fields'].update(mode=1, behavior=behavior, sequence_flags=mask, timer_bits=0,
        counter_selector=1, hit_selector=0, dodge_selector=1, threshold_selector=1, saved_hp=0,
        retained_power=0, item560=65535)
    caller['contact']['power'] = power
    hit = dict(caller, file='damage.c', line=42, guard='hit.source', call_effect=0)
    move[1].update(stamp=stamp, state=0x4700, flags16d0=behavior, death_context=dict(
        motion_offset=motion, sequence_offset=sequence, sequence_flags=mask, sample430=1, last_sample_bits=0,
        resource_extent=512, end_count=0, call_start=0, call_blend=3, call_flags=0, call_release=0,
        registered=1, parts_ready=1, resource_same=1, bound=1, complete=1, sequence_valid=1,
        call_complete=1, call_same_owner=1, call_motion=motion, call_candidate=sequence))
    damage = (stops.DAMAGE, dict(pc=PC, function='hit', file='damage.c', line=42))
    return damage, (stops.STRICT, hit), (stops.STRICT, caller), move


def sound_chain(player=False):
    bank, program, frame = (0, 0x11c, 25) if player else (8, 6, 9)
    actor = view(256, 0, 0, 0x801, 82) if player else view(516, 5, 522, 0x1500, 148)
    if player:
        actor.update(phase=3, state_word=0x30801)
    motion = dict(bound=1, complete=1, sequence_valid=1, stage=1, pending=4, owner_matches=1,
                  request_matches=1, model_matches=1, work_matches=1,
                  resource_bytes=8192, motion_offset=256, sequence_offset=512)
    seq = dict(bank=bank, program=program, part=-1, flags=0, actor=actor,
               claims_sequence=1, valid_sequence=int(not player), resolved_origin=int(not player),
               record_index=int(not player), record_words=[program << 16 | frame, 0, int(not player)],
               motion=motion)
    voice = dict(bank=bank, program=program, part=-1, flags=0, kind=actor['kind'], update=0,
                 dependency=actor['dependency'], actor_state_known=1, actor_state=actor['state'],
                 actor_phase=actor['phase'], actor_variant=0)
    request = dict(requested_bank=bank, requested_program=program, part=-1, actor=actor, status=3,
                   disposition='request_failed', returned_handle=0, frontier=int(SOUND_PC, 16),
                   sequence_origin=1, resolved_origin=1)
    if player:
        stop = (stops.PLAYER, dict(pc=SOUND_PC, stage=15, function='hurt_paired_grab', hp=82, state=0x30801,
                                   sound=dict(bank=0, program=0xd7), owner=actor, take_owner_is_player=True))
    else:
        stop = (stops.ENEMY, dict(pc=SOUND_PC, stage=10, hp=148, stamp=5, runtime_dependency=522,
                                  state=0x1500, phase=1, variant=0,
                                  death_context=dict(motion_offset=256, sequence_offset=512)))
    return (stops.REQUEST, request), (stops.SEQUENCE, seq), stop, voice


def voice_line(voice):
    return stops.VOICE + ' ' + json.dumps(voice)


class StopSummaryTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)

    def case(self, name, *markers, earlier=(), card='a', comparison=None, post=(), pc=PC, player=None,
             ticks=3, seconds=2.25, exit_code=4):
        path = self.root / name
        path.mkdir()
        rows = []
        for tick in range(1, ticks + 1):
            observations = earlier if tick == 1 else markers if tick == ticks else ()
            rows.append(f'QA_R200_APPLIED {tick - 1} 0 0 0 0 0 0 0 1')
            rows.extend(tag + ' ' + json.dumps(row) for tag, row in observations)
            stopped = tick == ticks and exit_code == 4
            state = dict(tick=tick, phase=int(stopped), room=259,
                         frontier=pc if stopped else '00000000')
            if tick == ticks and player is not None:
                state['player'] = player
            rows.append('QA_NATIVE_STATE ' + json.dumps(state))
        rows.extend(post)
        rows.append('CPU replay host cleanup complete')
        data = ('\n'.join(rows) + '\n').encode()
        (path / 'stderr.log').write_bytes(data)
        digest = hashlib.sha256(data).hexdigest()
        launch = dict(through_tick=1, baseline_sha256='b'*64, exe_sha256='e'*64,
                      tape_sha256='d'*64, card_before={'slot': card*64})
        (path / 'launch.json').write_bytes(json.dumps(launch).encode())
        counts = dict(raw=1, state=1)
        report = dict(from_tick=1, through_tick=1, status='matched', matched=counts,
                      raw_from_index=0, raw_through_index=0, explicitly_ignored_fields=[],
                      selected_fields='all JSON fields', buffered_unconsumed_bytes=0,
                      consumed_complete_bytes=len(data), consumed_prefix_sha256=digest,
                      baseline_sha256=launch['baseline_sha256'], elapsed_seconds=seconds, child_exit=exit_code)
        report.update(comparison or {})
        raw = json.dumps(report).encode()
        (path / 'comparison.json').write_bytes(raw)
        proof = dict(status='verified-prefix', through_tick=1, compared=counts, seconds=seconds,
                     host_cleanup={'status': 'complete'}, terminal=state, applied_samples=ticks,
                     exit=exit_code, trace_sha256=digest, comparison_sha256=hashlib.sha256(raw).hexdigest())
        (path / 'verification.json').write_bytes(json.dumps(proof).encode())
        return path

    def route(self, name, *markers, ticks=3, seconds=2.25, exit_code=4, cap=9):
        case = self.case(name, *markers, ticks=ticks, seconds=seconds, exit_code=exit_code)
        launch = json.loads((case / 'launch.json').read_bytes())
        launch.update(argv=['exe', 'iso', 'ffmpeg', 'card', str(cap), '--raw-r200-tape', 'tape'],
                      reference='local')
        (case / 'launch.json').write_text(json.dumps(launch))
        proof = (case / 'verification.json').read_bytes()
        state = json.loads(proof)['terminal']
        output = dict(room='0103', phase=state['phase'], frontier=state['frontier'], ticks=ticks,
                      probe_complete=exit_code == 0)
        (case / 'stdout.log').write_text(json.dumps(output))
        return dict(name=name, passed=True, unit='raw/state pairs', matched=1, reference='local',
                    terminal_tick=ticks, room=259, frontier=state['frontier'], requested_options={'tick_cap': cap},
                    verification_sha256=hashlib.sha256(proof).hexdigest())

    def batch(self, *routes):
        path = self.root / 'results.json'
        path.write_text(json.dumps(dict(routes=routes, executable_sha256='e'*64,
                                        passed=all(r['passed'] for r in routes))))
        return path

    def test_triage_across_batches_keeps_actor_motion_and_behavior_variants(self):
        first = self.batch(self.route('aligned', *paired_hit(), seconds=3),
                           self.route('seq', *paired_hit(sequence=168)),
                           self.route('mask', *paired_hit(mask=0x900)),
                           self.route('behavior', *paired_hit(behavior=4)),
                           self.route('mot', *paired_hit(motion=100)),
                           self.route('heat', *paired_hit(heat=1)),
                           self.route('power', *paired_hit(power=12)))
        self.root = self.root / 'other'
        self.root.mkdir()
        second = self.batch(self.route('aligned', *paired_hit(stamp=9, tick=4), seconds=1, ticks=4))
        with patch.object(stops.cpu, '_complete_bound', side_effect=AssertionError('full decode')):
            result = stops.triage_batches([first, second.parent])
        self.assertEqual(result['excluded'], [])
        self.assertEqual(len(result['groups']), 1)
        variants = result['groups'][0]['variants']
        self.assertEqual(len(variants), 7)
        self.assertEqual([r['stamp'] for r in variants[0]['runs']], [9, 7])
        self.assertIn('other/aligned@4', stops.triage_text(result))
        self.assertIn('mask=0x900', stops.triage_text(result))
        with self.assertRaisesRegex(ValueError, 'duplicate batch'):
            stops.triage_batches([second, second.parent])
        for file, key in ((second, 'executable_sha256'), (self.root / 'aligned/launch.json', 'exe_sha256')):
            data = json.loads(file.read_bytes())
            data[key] = 'f'*64
            file.write_text(json.dumps(data))
        self.assertEqual(len(stops.triage_batches([first, second])['groups']), 2)

    def test_triage_separates_unknown_and_inconsistent_witnesses(self):
        missing = paired_hit()
        del missing[-1][1]['death_context']['call_complete']
        stale = paired_hit()
        stale[-1][1]['death_context']['call_motion'] += 4
        path = self.batch(self.route('unknown', *missing), self.route('same', *missing),
                          self.route('stale', *stale), self.route('ok', *paired_hit()),
                          self.route('cap', ticks=3, cap=3, exit_code=3))
        result = stops.triage_batches([path])
        self.assertEqual(result['excluded'], [])
        self.assertEqual(result['totals']['runs'], 4)
        variants = result['groups'][0]['variants']
        self.assertEqual(len(variants), 4)
        self.assertEqual(sum('single_case' in v['context'] for v in variants), 3)

    def test_triage_cli_rejects_changed_trace_and_reports_other_routes(self):
        path = self.batch(self.route('bad', *paired_hit()), self.route('good', *paired_hit()))
        log = self.root / 'bad/stderr.log'
        log.write_bytes(log.read_bytes().replace(b'APPLIED 0 0', b'APPLIED 0 1', 1))
        out = self.root / 'summary.json'
        with patch.object(sys, 'argv', [str(SCRIPT), '--triage', '--batch', str(path), '--output', str(out)]), \
                contextlib.redirect_stdout(io.StringIO()) as text:
            self.assertEqual(stops.main(), 65)
        self.assertIn('good@3', text.getvalue())
        result = json.loads(out.read_bytes())
        self.assertEqual(result['totals']['runs'], 1)
        self.assertIn('trace_sha256', result['excluded'][0]['error'])

    def test_tail_needs_one_matching_terminal_pair_and_cleanup(self):
        case = self.case('sample', *paired_hit())
        log = case / 'stderr.log'
        terminal = json.loads((case / 'verification.json').read_bytes())['terminal']
        good = log.read_bytes()
        for bad in (good + b'CPU replay host cleanup complete\n', good.rsplit(b'CPU replay', 1)[0],
                    good.replace(b'"tick": 3', b'"tick": 4'), good.replace(b'APPLIED 2 ', b'APPLIED 1 ')):
            log.write_bytes(bad)
            with self.assertRaises(ValueError):
                stops.terminal_markers(log, terminal, check_tail=True)

    def test_batch_separates_stop_variants_and_ranks_by_measured_time_and_tick(self):
        path = self.batch(self.route('long', strict(), ticks=8, seconds=12),
                          self.route('short', strict(), ticks=3, seconds=3),
                          self.route('fast', strict(state=22), ticks=4, seconds=2),
                          self.route('other', strict('hit.other'), ticks=6, seconds=7))
        result = stops.summarize_batch(path)
        self.assertEqual(result['earliest_observed_stop']['name'], 'short')
        self.assertEqual(result['totals']['runs'], 4)
        group, other = result['groups']
        self.assertEqual(group['timing'], dict(fastest='fast', shortest='short', longest='long',
                                               long_over_short_seconds=4.0))
        self.assertEqual([v['timing']['fastest'] for v in group['variants']], ['short', 'fast'])
        self.assertEqual(group['diagnostic_order'], ['fast', 'short', 'long'])
        self.assertIsNone(other['timing']['long_over_short_seconds'])
        self.assertIn('variants=2', stops.batch_text(result))

    def test_batch_caps_and_probe_completion_are_not_stops_or_unknown(self):
        cap = self.route('cap', exit_code=3, cap=3)
        end = self.route('end', exit_code=0)
        self.batch(cap, end)
        result = stops.summarize_batch(self.root)
        self.assertFalse(result['groups'])
        self.assertEqual([r['outcome'] for r in result['routes']], ['tick-cap', 'probe-complete'])
        self.assertEqual(result['routes'][0]['completed_after_prefix'], 2)
        self.assertIsNone(result['earliest_observed_stop'])
        self.assertEqual(stops.summarize([self.root / 'cap'])['totals']['runs'], 0)
        output = self.root / 'summary.json'
        with patch.object(sys, 'argv', [str(SCRIPT), '--batch', str(self.root), '--output', str(output)]), \
                contextlib.redirect_stdout(io.StringIO()) as text:
            self.assertEqual(stops.main(), 0)
            self.assertIn('tick-cap matched=1..1', text.getvalue())
            self.assertEqual(len(json.loads(output.read_bytes())['batches']), 1)

    def test_batch_unknown_routes_cannot_influence_ranking(self):
        bad_hash = dict(self.route('tamper', strict()), verification_sha256='a'*64)
        bad_cap = self.route('early', exit_code=3)
        bad_probe = self.route('conflict', exit_code=0)
        output = self.root / 'conflict' / 'stdout.log'
        output.write_text(json.dumps(dict(json.loads(output.read_bytes()), probe_complete=False)))
        good = self.route('valid', strict(), ticks=8)
        result = stops.summarize_batch(self.batch(
            bad_hash, bad_cap, bad_probe, self.route('unattributed'), dict(name='failed', passed=False),
            dict(self.route('prefix', strict()), matched=True), good))
        self.assertEqual(len(result['excluded']), 6)
        self.assertEqual(result['earliest_observed_stop']['name'], 'valid')
        self.assertEqual(result['totals']['runs'], 1)
        self.assertEqual(result['groups'][0]['diagnostic_order'], ['valid'])
        self.assertIsNone(result['groups'][0]['timing']['long_over_short_seconds'])
        for routes in ((good, good), (dict(good, name='../other'),)):
            with self.assertRaises(ValueError):
                stops.summarize_batch(self.batch(*routes))

    def test_first_guard_groups_variants_and_preserves_run_identities(self):
        caller = strict('enemy_take.caller')
        cases = [self.case('long', strict(line=4123), caller),
                 self.case('short', strict(line=4170), caller, card='c'),
                 self.case('changed', strict(state=1793), strict('enemy_take.caller', state=1793)),
                 self.case('other', strict('hit.source'), caller)]
        result = stops.summarize(cases)
        self.assertEqual(result['excluded'], [])
        self.assertEqual(result['totals'], dict(runs=4, matched_pairs=4, applied_samples=12,
                                               completed_after_prefix=4, sum_run_seconds=9.0))
        self.assertEqual(result['frontier_evidence_args'], ['--address', PC])
        first, other = result['groups']
        self.assertEqual(first['reason']['guard'], 'hit.reaction')
        self.assertEqual(other['reason']['guard'], 'hit.source')
        self.assertEqual([v['context']['receiver.state'] for v in first['variants']], [6400, 1793])
        long, short = first['variants'][0]['runs']
        self.assertEqual(long['marker']['line'], 4123)
        self.assertEqual(short['marker']['line'], 4170)
        self.assertNotEqual(long['recorded_inputs']['card_manifest_sha256'],
                            short['recorded_inputs']['card_manifest_sha256'])

    def test_sequence_stop_uses_failed_request_and_preserves_unverified_claim(self):
        request, sequence, enemy, voice = sound_chain()
        _, claim, player, snapshot = sound_chain(player=True)
        success = (stops.REQUEST, dict(status=0, disposition='voice_prepared', requested_program=180))
        result = stops.summarize([
            self.case('enemy', success, request, sequence, enemy, pc=SOUND_PC, post=[voice_line(voice)]),
            self.case('player', claim, player, pc=SOUND_PC, post=[voice_line(snapshot)],
                      player=[82, 1, 0, 1, 8, 3])])
        self.assertEqual(result['excluded'], [])
        self.assertEqual(result['frontier_evidence_args'], ['--address', SOUND_PC])
        by_tag = {g['reason']['tag']: g['variants'][0]['context'] for g in result['groups']}
        e, p = by_tag[stops.ENEMY], by_tag[stops.PLAYER]
        self.assertEqual((e['voice.bank'], e['voice.program'], e['seq.raw_bank']), (8, 6, 1))
        self.assertEqual((e['actor.kind'], e['actor.state'], e['actor.phase']), (516, 0x1500, 1))
        self.assertEqual((e['seq.record_index'], e['seq.frame'], e['seq.valid_sequence']), (1, 9, 1))
        self.assertEqual((p['voice.bank'], p['voice.program'], p['sound.program']), (0, 0x11c, 0xd7))
        self.assertEqual((p['seq.record_index'], p['seq.frame'], p['seq.valid_sequence']), (0, 25, 0))
        self.assertIn('seq_claim[record_index=0 frame=25', stops.summary_text(result))
        self.assertIn('frame_sound[bank=0x0 program=0xD7]', stops.summary_text(result))

    def test_no_sequence_or_voice_from_prior_ticks_or_unpaired_diagnostics(self):
        request, seq, stop, voice = sound_chain()
        cases = [self.case('old', stop, pc=SOUND_PC, earlier=[request, seq], post=[voice_line(voice)]),
                 self.case('no_pc', seq, stop, pc=SOUND_PC),
                 self.case('request_only', request, stop, pc=SOUND_PC)]
        result = stops.summarize(cases)
        self.assertEqual(result['excluded'], [])
        group, = result['groups']
        self.assertEqual(len(group['variants']), 2)
        first, second = group['variants']
        self.assertEqual(len(first['runs']), 2)
        self.assertNotIn('voice.bank', first['context'])
        self.assertEqual(second['context']['voice.program'], 6)
        self.assertNotIn('seq.frame', second['context'])

    def test_same_voice_at_frame_zero_is_a_distinct_variant(self):
        _, seq, stop, voice = sound_chain()
        zero = (stops.SEQUENCE, dict(seq[1], record_words=[6 << 16, 0, 1]))
        result = stops.summarize([self.case(name, record, stop, pc=SOUND_PC, post=[voice_line(voice)])
                                  for name, record in [('zero', zero), ('nine', seq)]])
        self.assertEqual(result['excluded'], [])
        group, = result['groups']
        self.assertEqual([v['context']['seq.frame'] for v in group['variants']], [0, 9])

    def test_conflicting_voice_actor_record_or_marker_order_is_excluded(self):
        request, seq, stop, voice = sound_chain()
        direct, claim, player, snapshot = sound_chain(player=True)
        tail = [voice_line(voice)]
        cases = [self.case('late', stop, seq, pc=SOUND_PC, post=tail),
                 self.case('unresolved', (stops.REQUEST, dict(direct[1], sequence_origin=0, resolved_origin=0)),
                           claim, player, pc=SOUND_PC, post=[voice_line(snapshot)]),
                 self.case('two', seq, seq, stop, pc=SOUND_PC, post=tail),
                 self.case('second_voice', seq, stop, pc=SOUND_PC, post=tail * 2),
                 self.case('wrong_program', seq, stop, pc=SOUND_PC, post=[voice_line(dict(voice, program=180))]),
                 self.case('wrong_phase', seq, stop, pc=SOUND_PC, post=[voice_line(dict(voice, actor_phase=2))]),
                 self.case('wrong_pc', (stops.REQUEST, dict(request[1], frontier=0)), seq, stop,
                           pc=SOUND_PC, post=tail)]
        for i, change in enumerate((dict(record_words=[0, 1, False]), dict(record_words=[1, 0]),
                                    dict(record_index=True), dict(flags=False),
                                    dict(record_index=100000), dict(actor=dict(seq[1]['actor'], stamp=6)),
                                    dict(motion=dict(seq[1]['motion'], sequence_offset=144)),
                                    dict(motion=dict(seq[1]['motion'], owner_matches=0)))):
            cases.append(self.case(str(i), (stops.SEQUENCE, dict(seq[1], **change)), stop,
                                   pc=SOUND_PC, post=tail))
        result = stops.summarize(cases)
        self.assertEqual(len(result['excluded']), len(cases))
        self.assertEqual(result['totals']['runs'], 0)

    def test_take_uses_packet_and_source_not_cached_sound(self):
        cases = [self.case(str(i), *chain, pc=PLAYER_PC) for i, chain in enumerate((
            player_chain(), player_chain(move=0x1a00), player_chain(power=40), player_chain(player_state=2816)))]
        result = stops.summarize(cases)
        self.assertEqual(result['excluded'], [])
        group, = result['groups']
        self.assertEqual(group['reason']['tag'], stops.TAKE)
        self.assertEqual(len(group['variants']), 4)
        first = group['variants'][0]
        self.assertEqual(first['runs'][0]['marker']['rejection'], player_chain()[0][1])
        self.assertEqual(first['context']['take_program'], 246)
        self.assertNotIn('sound.program', first['context'])
        self.assertIn('move=0x4500', stops.summary_text(result))

    def test_take_needs_consistent_terminal_frame_and_actors(self):
        take, frame = player_chain()
        cases = [self.case('missing', take, pc=PLAYER_PC),
                 self.case('historical', take, earlier=[frame], pc=PLAYER_PC),
                 self.case('reversed', frame, take, pc=PLAYER_PC),
                 self.case('mixed', take, frame, (stops.ENEMY, dict(pc=PLAYER_PC, stage=2)), pc=PLAYER_PC),
                 self.case('terminal', take, frame, pc=PLAYER_PC, player=[84, 1, 0, 0, 11, 1])]
        for i, change in enumerate((dict(take_power=40), dict(source_stamp=7), dict(take_program=245),
                                    dict(take_bank=False), dict(pending_damage=1), dict(pending_give=67),
                                    dict(damage_stage=3), dict(work_clock=2), dict(source=None),
                                    dict(source=dict(frame[1]['source'], phase=2)), dict(take_owner_is_player=1))):
            cases.append(self.case(str(i), take, (stops.PLAYER, dict(frame[1], **change)), pc=PLAYER_PC))
        result = stops.summarize(cases)
        self.assertEqual(len(result['excluded']), len(cases))
        self.assertFalse(result['frontier_evidence_args'])

    def test_specific_damage_precedes_caller_and_separates_contact_variants(self):
        cases = [self.case(str(i), *chain) for i, chain in enumerate((
            enemy_chain(), enemy_chain(), enemy_chain(source_stamp=2), enemy_chain(effect=45)))]
        result = stops.summarize(cases)
        self.assertEqual(result['excluded'], [])
        group, = result['groups']
        self.assertEqual(group['reason']['function'], 'environment_hit')
        self.assertNotIn('guard', group['reason'])
        self.assertEqual([len(v['runs']) for v in group['variants']], [2, 1, 1])
        first = group['variants'][0]
        self.assertEqual(first['context']['source.stamp'], 3)
        self.assertEqual(first['context']['receiver.stamp'], 7)
        self.assertEqual(first['context']['contact.effect'], 46)
        self.assertEqual(first['runs'][0]['marker']['line'], 1927)
        self.assertEqual(first['runs'][0]['marker']['caller']['line'], 500)

    def test_scenery_source_has_no_enemy_identity(self):
        damage, caller, move = enemy_chain(effect=0x53)
        source = dict(view(0x307, None, None, 0x102, 65524), phase=0, state_word=0x102,
                      original_vtable=0x423608, handle=None)
        def chain(obj):
            return [damage, (stops.STRICT, dict(caller[1], source=obj)), move]

        good = self.case('scenery', *chain(source))
        result = stops.summarize([good])
        self.assertEqual(result['excluded'], [])
        context = result['groups'][0]['variants'][0]['context']
        self.assertEqual(context['source.kind'], 0x307)
        self.assertIsNone(context['source.stamp'])
        self.assertEqual(context['receiver.stamp'], 7)
        for field in ('handle', 'stamp', 'dependency', 'original_vtable'):
            with self.subTest(missing=field), self.assertRaises(ValueError):
                stops.rejection_chain(chain({k: v for k, v in source.items() if k != field}))
        for change in (dict(kind=0x202), dict(dependency=0x203), dict(stamp=0), dict(handle=1),
                       dict(original_vtable=0x4479c8), dict(original_vtable=0), dict(state_word=3)):
            with self.subTest(change=change), self.assertRaises(ValueError):
                stops.rejection_chain(chain(dict(source, **change)))

    def test_conflicting_or_partial_enemy_chains_never_earn_credit(self):
        damage, caller, move = enemy_chain()
        cases = [self.case('foreign', caller, move, earlier=[damage]),
                 self.case('partial', damage, caller), self.case('late', caller, damage, move),
                 self.case('double', damage, damage, caller, move),
                 self.case('wrong_site', damage, strict()),
                 self.case('no_contact', damage, (stops.STRICT, dict(caller[1], contact={})), move)]
        for key in ('state', 'stamp', 'phase', 'runtime_dependency', 'hp', 'status', 'flags16d0', 'flags16d4'):
            cases.append(self.case(key, damage, caller, (stops.ENEMY, dict(move[1], **{key: 0x99}))))
        result = stops.summarize(cases)
        self.assertEqual(len(result['excluded']), len(cases))
        self.assertEqual(result['totals']['runs'], 0)

    def test_guard_beats_caller_and_primary_site_must_agree(self):
        _, caller, move = enemy_chain()
        first = dict(caller[1], file='damage.c', line=42, guard='hit.source', call_effect=0)
        caller[1]['call_effect'] = None  # phase zero only exposes effect at the inner guard
        damage = (stops.DAMAGE, dict(pc=PC, function='hit', file='damage.c', line=42))
        guard = (stops.STRICT, first)
        changed = (stops.STRICT, dict(first, source=dict(first['source'], stamp=2)))
        cases = [self.case('correct', damage, guard, caller, move),
                 self.case('different_location', damage, (stops.STRICT, dict(first, line=43)), caller, move),
                 self.case('different_source', damage, changed, caller, move),
                 self.case('wrong_order', guard, damage, caller, move)]
        result = stops.summarize(cases)
        self.assertEqual(result['totals']['runs'], 1)
        self.assertEqual(result['groups'][0]['reason']['guard'], 'hit.source')
        self.assertEqual(result['groups'][0]['variants'][0]['context']['call_effect'], 0)

    def test_fallback_is_confined_to_terminal_frame(self):
        player = ('QA_PLAYER_FRAME_STOP', dict(pc=PC, stage=10, damage_stage=4, take_program=246,
                                                sound={'program': 291}))
        enemy = ('QA_ENEMY_STOP', dict(pc=PC, stage=10, dependency=515, runtime_dependency=515))
        result = stops.summarize([self.case('player', player, earlier=[strict()]),
                                  self.case('enemy', enemy)])
        self.assertEqual(result['excluded'], [])
        groups = {g['reason']['tag']: g['variants'][0]['context'] for g in result['groups']}
        self.assertEqual(groups[player[0]], {'take_program': 246, 'sound.program': 291})
        self.assertEqual(groups[enemy[0]]['runtime_dependency'], 515)

    def test_effect_status_and_outer_motion_status_are_different_enums(self):
        _, (_, caller), (_, move) = enemy_chain()
        inner = dict(caller, pc='00306528', guard='sequence_effect.begin',
                     function='gh_enemy_sequence_effects_0014fb48', status=3,
                     effect_call=dict(bank=88, index=89))
        outer = dict(move, pc=inner['pc'])
        def pair(a, b):
            return [(stops.STRICT, a), (stops.ENEMY, b)]
        for status in (1, 2, 3):
            rows = pair(dict(inner, status=status), outer)
            self.assertEqual(stops.rejection_chain(rows)[stops.STRICT]['status'], status)
            detail = stops.contact_variant(rows, {}, dict(case='fx'))
            self.assertEqual(detail['separate'], 'no paired player contact')
        for bad in (dict(status=2), dict(stamp=8), dict(runtime_dependency=512), dict(room=261),
                    dict(pc='0024C0F0'), dict(phase=2), dict(hp=75)):
            with self.assertRaises(ValueError):
                stops.rejection_chain(pair(inner, dict(outer, **bad)))
        for bad in (dict(status=0), dict(status=5), dict(function='other'), dict(guard='hit'),
                    dict(effect_call=None), dict(status=True)):
            with self.assertRaises(ValueError):
                stops.rejection_chain(pair(dict(inner, **bad), outer))

    def test_ambiguous_and_missing_records_have_no_navigation_or_credit(self):
        cases = [self.case('historical', earlier=[strict()]),
                 self.case('caller', strict('enemy_take.caller')),
                 self.case('wrong_pc', strict(), ('QA_ENEMY_STOP', dict(pc='12345678', stage=2))),
                 self.case('two', strict(), strict('hit.other')),
                 self.case('mismatched', strict(), strict('enemy_take.caller', state=1793)),
                 self.case('conflicting', strict(), ('QA_ENEMY_STOP', dict(pc=PC, stage=2, status=1))),
                 self.case('late', strict(), post=['NATIVE_FRONTIER {']),
                 self.case('unknown', ('QA_ENEMY_STOP', dict(pc=PC))),
                 self.root / 'missing']
        result = stops.summarize(cases)
        self.assertEqual(len(result['excluded']), len(cases))
        self.assertEqual(result['groups'], [])
        self.assertEqual(result['frontier_evidence_args'], [])
        self.assertEqual(result['totals']['matched_pairs'], 0)

    def test_no_stop_without_current_sample_in_tail_window(self):
        case = self.case('old', strict(), post=['timing'] * 200)
        result = stops.summarize([case])
        self.assertEqual(len(result['excluded']), 1)
        self.assertNotIn('0/0', stops.summary_text(result))

    def test_rejects_conflicts_even_when_comparison_hash_matches(self):
        for index, conflict in enumerate([dict(through_tick=3), dict(raw_from_index=1),
                                          dict(baseline_sha256='c'*64), dict(elapsed_seconds=9),
                                          dict(selected_fields=['tick']), dict(matched=dict(raw=True, state=1)),
                                          dict(explicitly_ignored_fields=['scene'])]):
            with self.subTest(conflict=conflict):
                case = self.case(str(index), strict(), comparison=conflict)
                self.assertEqual(stops.summarize([case])['totals']['runs'], 0)

    def test_tamper_and_duplicate_paths_do_not_hide_valid_cases(self):
        valid = self.case('valid', strict())
        damaged = self.case('damaged', strict())
        with (damaged / 'stderr.log').open('ab') as stream:
            stream.write(b'changed\n')
        changed = self.case('changed', strict())
        with (changed / 'comparison.json').open('ab') as stream:
            stream.write(b'\n')
        result = stops.summarize([valid, valid, damaged, changed])
        self.assertEqual(result['totals']['runs'], 1)
        self.assertEqual(len(result['excluded']), 3)

    def test_output_is_exclusive_and_partial_results_exit_nonzero(self):
        case = self.case('valid', strict())
        output = self.root / 'out.json'
        with patch.object(sys, 'argv', [str(SCRIPT), str(case), '--output', str(output)]), \
                contextlib.redirect_stdout(io.StringIO()) as text, contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(stops.main(), 0)
            self.assertIn('--address ' + PC, text.getvalue())
            saved = output.read_bytes()
            self.assertEqual(stops.main(), 65)
            self.assertEqual(saved, output.read_bytes())
            sys.argv = [str(SCRIPT), str(case), str(self.root / 'missing')]
            self.assertEqual(stops.main(), 65)


if __name__ == '__main__':
    unittest.main()
