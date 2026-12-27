import importlib.util
import contextlib
import gzip
import hashlib
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

SCRIPT = Path(__file__).resolve().parents[2] / 'tools/summarize-cpu-frontier.py'
SPEC = importlib.util.spec_from_file_location('cpu_frontier_summary', SCRIPT)
MODULE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MODULE)


class CpuFrontierSummaryTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.case = Path(self.temp.name)

    def rows(self, *rows):
        (self.case / 'stderr.log').write_text(''.join(
            tag + ' ' + json.dumps(value) + '\n' for tag, value in rows), encoding='utf-8')

    def summary(self, **kwargs):
        return MODULE.summarize(self.case, **kwargs)

    def test_same_room_retry_and_sound_delay_are_distinct_observations(self):
        state = lambda tick, phase: ('QA_NATIVE_STATE', dict(tick=tick, state=phase, room=0x103))
        wait = lambda tick, ready: ('QA_SOUND_EXIT_WAIT', dict(
            tick=tick, epoch=7, room=0x103, next_room=0x103, raw_ready=ready,
            exposed_ready=0, se_nodes=1-ready))
        self.rows(state(1, 4), state(2, 4), state(3, 5), wait(3, 0),
                  state(4, 5), wait(4, 1), state(5, 4))
        raw = self.case / 'stderr.log'
        packed = self.case / 'stderr.full.log.gz'
        packed.write_bytes(gzip.compress(raw.read_bytes() +
            b'QA_PERIPHERAL_INPUT 6 0 1 1 0 0 0 0 0 0 0 1\r\n'))
        raw.unlink()
        result = self.summary()['timeline']
        self.assertEqual([r['tick'] for r in result['recent_rooms']], [1, 5])
        self.assertEqual(result['recent_extra_inputs'], [{'tick': 6, 'ordinal': 0}])
        self.assertEqual(result['recent_sound_waits'], [dict(
            epoch=7, room=0x103, next_room=0x103, first_tick=3, last_tick=4,
            peak_se_nodes=1, blocked_polls=1, first_raw_ready=4)])
        self.assertEqual(result['invalid_records'], 0)

    def test_room_timeline_is_bounded_and_does_not_bridge_gaps(self):
        self.rows(*(('QA_NATIVE_STATE', dict(tick=t, room=t % 2, state=4)) for t in range(1, 140)),
                  ('QA_NATIVE_STATE', dict(tick=150, room=1, state=4)),
                  ('QA_SOUND_EXIT_WAIT', dict(tick=True)))
        with (self.case / 'stderr.log').open('ab') as log:
            log.write(b'QA_PERIPHERAL_INPUT 150 2\nQA_NATIVE_STATE malformed\n')
        result = self.summary()['timeline']
        self.assertEqual(result['room_entries'], 140)
        self.assertEqual(len(result['recent_rooms']), 128)
        self.assertEqual(result['recent_rooms'][-1], {'tick': 150, 'room': 1})
        self.assertEqual(result['state_tick_gaps'], 1)
        self.assertEqual(result['invalid_records'], 3)
        self.assertEqual(result['extra_input_samples'], 0)

    def test_compressed_full_log_keeps_both_hashes_and_original_line_numbers(self):
        self.rows(('NATIVE_FRONTIER', {'pc': '0020A178', 'room': 0x301}),
                  ('QA_NATIVE_STATE', {'tick': 17, 'room': 0x301, 'frontier': '0020A178'}))
        raw = self.case / 'stderr.log'
        data = raw.read_bytes()
        plain = self.summary()
        archive = self.case / 'stderr.full.log.gz'
        archive.write_bytes(gzip.compress(data))
        raw.unlink()
        packed = self.summary()
        self.assertEqual(packed['observations'], plain['observations'])
        self.assertEqual(packed['last_native_frontier'], plain['last_native_frontier'])
        self.assertEqual(packed['log']['sha256'], MODULE.digest(archive))
        self.assertEqual(packed['log']['plain_sha256'], hashlib.sha256(data).hexdigest())
        self.assertFalse(raw.exists())

    def test_plain_trace_takes_precedence_over_stale_or_truncated_archive(self):
        self.rows(('QA_NATIVE_STATE', {'tick': 18}))
        raw = self.case / 'stderr.log'
        (self.case / 'stderr.full.log.gz').write_bytes(gzip.compress(raw.read_bytes())[:-5])
        self.assertEqual(self.summary()['log']['path'], str(raw.resolve()))
        raw.unlink()
        with self.assertRaises(EOFError):
            self.summary()

    def test_native_frontier_hex_view_preserves_raw_guard_values(self):
        value = dict(pc='0020A178', status=4, room=0x301,
                     receiver=dict(kind=0x270, dependency=0x271, state_word=0x11500,
                                   position_bits=[1065353216, 0, 0]),
                     receiver_guard_fields=dict(behavior=606076930, status=0x08001400,
                                                sequence_flags=0xC0, timer_bits=1065353216),
                     contact=dict(effect=7, flags=3), work_clock=83980)
        self.rows(('NATIVE_FRONTIER', value))
        result = self.summary()
        frontier = result['last_native_frontier']
        self.assertEqual(frontier['value'], value)
        self.assertEqual(result['observations']['NATIVE_FRONTIER']['value'], value)
        display = frontier['hex_fields']
        self.assertEqual(display['receiver_guard_fields.behavior'], '0x24200002')
        self.assertEqual(display['receiver_guard_fields.status'], '0x08001400')
        self.assertEqual(display['receiver_guard_fields.sequence_flags'], '0x000000C0')
        self.assertEqual(display['receiver.dependency'], '0x00000271')
        self.assertEqual(display['receiver.state_word'], '0x00011500')
        self.assertEqual(display['room'], '0x00000301')
        self.assertNotIn('receiver_guard_fields.timer_bits', display)
        self.assertNotIn('receiver.position_bits', display)
        self.assertNotIn('work_clock', display)
        self.assertEqual(frontier['association'], 'unassociated_missing_tick_or_terminal')

    def test_native_frontier_hex_view_rejects_bad_values_and_handles_missing(self):
        for bad in (None, True, False, -1, 0x100000000, 606076930.0, '606076930', [], {}):
            with self.subTest(bad=bad):
                self.assertEqual(MODULE.native_frontier_hex_fields(
                    dict(receiver_guard_fields=dict(behavior=bad))), {})
        self.assertEqual(MODULE.native_frontier_hex_fields(None), {})
        self.assertEqual(MODULE.native_frontier_hex_fields({}), {})
        self.assertEqual(MODULE.native_frontier_hex_fields(dict(receiver_guard_fields=[])), {})
        self.assertEqual(MODULE.native_frontier_hex_fields(dict(
            receiver_guard_fields=dict(behavior=0x04200000))),
            {'receiver_guard_fields.behavior': '0x04200000'})
        self.assertEqual(MODULE.native_frontier_hex_fields(dict(contact=dict(flags=0xFFFFFFFF))),
                         {'contact.flags': '0xFFFFFFFF'})
        self.assertEqual(self.summary()['last_native_frontier']['hex_fields'], {})

    def test_terminal_hp_and_old_gate_have_distinct_clocks_and_labels(self):
        self.rows(('QA_R100_GATE', dict(tick=21666, counter=22)),
                  ('QA_NATIVE_STATE', dict(tick=26329, room=261, player=[16, 20899])))
        text = self.summary()['summary_text']
        self.assertIn('room 261(0x0105) player HP 16', text)
        self.assertIn('last observed R100 gate: tick 21666 counter 22', text)
        for missing in ([], [False], '22', None):
            self.rows(('QA_NATIVE_STATE', dict(tick=26329, player=missing)))
            self.assertIn('player HP missing', self.summary()['summary_text'])

    def test_credit_does_not_imply_an_award_on_the_same_tick(self):
        self.rows(('QA_ITEM_AWARD', dict(tick=9023, room=256, kind=964, money=400, bank=0, program=212)),
                  ('QA_ITEM_CREDIT', dict(tick=27019, room=261, kind=982, price=200, before=400, after=600)))
        text = self.summary()['summary_text']
        self.assertIn('last item credit: tick 27019 room 261(0x0105) kind 982(0x03D6) price 200 money 400 -> 600', text)
        self.assertIn('last item award: tick 9023 room 256(0x0100)', text)
        self.assertNotIn('last item award: tick 27019', text)

    def test_guard_contact_reports_temporary_hp_and_clock(self):
        self.rows(('QA_REGISTERED_COUNTER69_TAKE', dict(work_clock=25754, rank=1, state=0x1016900,
                    sequence=0, effect=18, power=12, previous_hp=33, hp=21, timer_bits=1109076522, rng_index=376)),
                  ('QA_NATIVE_STATE', dict(tick=25753)))
        text = self.summary()['summary_text']
        self.assertIn('last guard contact: clock 25754 rank 1', text)
        self.assertIn('SEQ 0(0x0000) effect/power 18/12 HP 33 -> 21 before reaction', text)
        self.assertIn('RNG index 376', text)

    def test_prop_ownership_is_separate_from_later_failed_pickup(self):
        self.rows(('QA_PLAYER_PROP', dict(event='pickup', tick=6, handle=865, kind=777)),
                  ('QA_PLAYER_PROP', dict(event='drop', tick=9, room=261, handle=865, kind=777, state=512,
                                          give=1, flags=4)),
                  ('QA_PLAYER_PROP_STOP', dict(pc='001C8AB0', handle=866, kind=778,
                                               vtable='004238D8', reverse=0)))
        result = self.summary()
        self.assertEqual(result['observations']['QA_PLAYER_PROP']['count'], 2)
        self.assertIn('last prop event: drop tick 9 room 261(0x0105) handle 865 kind 777(0x0309)', result['summary_text'])
        self.assertIn('last prop request stop: pc 001C8AB0 handle 866 kind 778(0x030A)', result['summary_text'])

    def test_same_pcm_frontier_keeps_distinct_direct_and_sequence_records(self):
        for request, selected, kind, offset in [('2/0', '2/0', '0309', '0000CAB0'),
                                               ('0/204', '3/4', '0100', '00002440')]:
            (self.case / 'stderr.log').write_text(
                f'QA_SE_PCM where=FAIL line=17 request={request} selected={selected} room=0105 kind={kind} '
                f'state=00000002 sample={offset},00003E80,5FC080FF,00000000\n'
                'QA_NATIVE_STATE {"tick":12,"frontier":"000035FC"}\n')
            result = self.summary()
            self.assertIn(f'last PCM check: line 17 request {request} selected {selected} room 0105 '
                          f'kind {kind} state 00000002 sample {offset}', result['summary_text'])
            self.assertIsNone(result['voice_stage']['pcm_metadata_matches_last_request'])

    def test_missing_is_not_negative_observation_or_tick_prediction(self):
        self.rows(('QA_NATIVE_STATE', {'tick': 99999, 'frontier': '00000000'}))
        result = self.summary()
        self.assertEqual(result['comparison']['file']['status'], 'missing')
        self.assertEqual(result['voice_stage']['status'], 'not_observed')
        self.assertEqual(result['observations']['QA_ENEMY_STOP']['status'], 'not_observed')
        self.assertEqual(result['identity']['current_source']['status'], 'not_checked')

    def test_same_frontier_preserves_different_retained_packets(self):
        for power, program, hp, tick in [(6, 10, 330, 10170), (3, 100, 321, 10180),
                                          (4, 100, 316, 10190)]:
            self.rows(('QA_R100_DEVIL_TAKE_PREFLIGHT',
                       dict(work_clock=tick, effect=7, power=power, program=program,
                            bank=0, hp=hp, heat_active=1, receiver_state=65537)),
                      ('QA_ENEMY_DAMAGE_STOP', dict(pc='0020A178')),
                      ('QA_NATIVE_STATE', dict(tick=tick, room=258, frontier='0020A178')))
            result = self.summary()
            self.assertIn(f'clock {tick} effect/power 7/{power} bank/program 0/{program}',
                          result['summary_text'])
            self.assertIn(f'Heat 1 HP {hp}', result['summary_text'])
            self.assertEqual(result['observations']['QA_ENEMY_DAMAGE_STOP']['value']['pc'], '0020A178')

    def test_latest_preflight_uses_line_order_and_never_relabels_an_old_record(self):
        self.rows(('QA_R100_NORMAL_TAKE_PREFLIGHT', dict(work_clock=22, hp=95)),
                  ('QA_R100_DEVIL_TAKE_PREFLIGHT', dict(work_clock=20, hp=81)),
                  ('QA_NATIVE_STATE', dict(tick=38, room=258)))
        self.assertIn('last Take preflight: clock 20 ', self.summary()['summary_text'])
        with (self.case / 'stderr.log').open('a', encoding='utf-8') as out:
            out.write('QA_R100_NORMAL_TAKE_PREFLIGHT {\n')
        text = self.summary()['summary_text']
        self.assertIn('last Take preflight: malformed at line 4', text)
        self.assertNotIn('HP 81', text)

    def test_effect_stop_preserves_request_and_source_even_if_terminal_pc_differs(self):
        self.rows(('QA_EFFECT_CREATE_STOP', dict(pc='003066D0', stage=2, bank=88, index=18,
                   function='validate', line=24, row=0, count=4, positioned=1)),
                  ('QA_NATIVE_STATE', dict(tick=25, frontier='00000000')))
        text = self.summary()['summary_text']
        self.assertIn('terminal: tick 25 frontier 00000000', text)
        self.assertIn('last effect creation stop: pc 003066D0 at validate line 24 stage 2', text)
        self.assertIn('bank/index 88(0x0058)/18(0x0012) row 0 of 4 positioned 1', text)
        self.rows(('QA_EFFECT_CREATE_STOP', dict(bank=88)), ('QA_EFFECT_CREATE_STOP', 'invalid'))
        self.assertNotIn('last effect creation stop:', self.summary()['summary_text'])

    def test_emitter_update_and_original_creation_are_separate_observations(self):
        self.rows(('QA_EFFECT_CREATE_STOP', dict(pc='003066D0', bank=0, index=64)),
                  ('CPU_REPLAY_EFFECT', dict(pc='002B61B0', emitter_slot=22, bank=88,
                   index=47, est_part=21, actor_stamp=2, actor_dependency=551)))
        text = self.summary()['summary_text']
        self.assertIn('last effect creation stop: pc 003066D0', text)
        self.assertIn('last replay effect: pc 002B61B0 slot 22 bank/index 88(0x0058)/47(0x002F)', text)
        self.assertIn('part 21 actor 2 dependency 551(0x0227)', text)

    def test_retired_pair_request_is_separate_from_active_signal(self):
        observed = dict(known=1, pair_request_5a5=1, pair_signal_5a2=0,
                        inhibit_5b5=0, grab_53c=0, evade_53d=0)
        self.rows(('QA_ENEMY_STOP', dict(decision_context=observed)))
        self.assertIn("enemy manager pair_request_5a5=01 pair_signal_5a2=00 "
                      "inhibit_5b5=00 grab_53c=00 evade_53d=00", self.summary()['summary_text'])
        for invalid in ({}, dict(known=0), dict(known=True), dict(pair_signal_5a2=256),
                        dict(inhibit_5b5=None), dict(evade_53d=-1)):
            sample = dict(observed, **invalid) if invalid else {}
            self.rows(('QA_ENEMY_STOP', dict(decision_context=sample)))
            self.assertNotIn("enemy manager ", self.summary()['summary_text'])

    def test_move_context_requires_a_valid_actor_snapshot(self):
        move = dict(stage=46, home_mode=0, timer_bits=0, distance_bits=0x4342ce8a)
        for known in (0, 1):
            self.rows(('QA_ENEMY_STOP', dict(move_context=dict(move, known=known))))
            text = self.summary()['summary_text']
            self.assertEqual('stage 46 home mode 0 timer bits 00000000 distance bits 4342CE8A' in text,
                             bool(known))

    def test_first_difference_and_requested_runtime_are_retained(self):
        first = {'tick': 13801, 'field': '$["frontier"]', 'expected': '00000000', 'actual': '002CBF78'}
        (self.case / 'comparison.json').write_text(json.dumps({'status': 'different', 'first_difference': first}))
        self.rows(('CPU_REPLAY_VOICE', {'bank': 0, 'program': 7}),
                  ('QA_ENEMY_STOP', {'dependency': 0x200, 'runtime_dependency': 0x227,
                    'death_context': {'default_counter': 0, 'call_complete': 1, 'call_same_owner': 1, 'call_release': 1}}))
        result = self.summary()
        self.assertEqual(result['comparison']['first_difference'], first)
        self.assertEqual(result['voice_stage']['status'], 'request_context_only')
        self.assertIn('512(0x0200)/551(0x0227)', result['summary_text'])

    def test_failure_never_inherits_unrelated_queued_voice(self):
        self.rows(('NATIVE_ATTACHED_SOUND_REQUEST', {'returned_handle': 9, 'disposition': 'voice_prepared', 'pcm_frames': 20}),
                  ('NATIVE_ATTACHED_SOUND_LIFECYCLE', {'original_handle': 9, 'native_voice': 2, 'decision': 'queued'}),
                  ('NATIVE_ATTACHED_SOUND_REQUEST', {'returned_handle': 0, 'requested_program': 180, 'status': 3, 'disposition': 'request_failed'}))
        result = self.summary()
        self.assertEqual(result['voice_stage']['status'], 'request_failed')
        self.assertEqual(result['voice_stage']['matching_lifecycle']['status'], 'not_observed')
        self.assertEqual(result['observations']['NATIVE_ATTACHED_SOUND_LIFECYCLE']['status'], 'observed')

    def test_prepared_and_same_handle_submission_are_distinct(self):
        prepared = ('NATIVE_ATTACHED_SOUND_REQUEST', {'returned_handle': 12, 'disposition': 'voice_prepared', 'pcm_frames': 32})
        self.rows(prepared, ('NATIVE_ATTACHED_SOUND_LIFECYCLE', {'original_handle': 11, 'native_voice': 1, 'decision': 'queued'}))
        self.assertEqual(self.summary()['voice_stage']['status'], 'prepared_observed')
        self.rows(prepared, ('NATIVE_ATTACHED_SOUND_LIFECYCLE', {'original_handle': 12, 'native_voice': 1, 'decision': 'queued'}))
        self.assertEqual(self.summary()['voice_stage']['status'], 'submitted_observed')
        self.assertFalse(self.summary()['voice_stage']['audibility_claimed'])

    def test_recorded_request_stage_does_not_claim_cpu_context_identity(self):
        self.rows(('CPU_REPLAY_VOICE', {'bank': 0, 'program': 7}),
                  ('NATIVE_ATTACHED_SOUND_REQUEST', {'requested_bank': 0, 'requested_program': 180, 'returned_handle': 12, 'disposition': 'voice_prepared', 'pcm_frames': 32}))
        result = self.summary()
        self.assertEqual(result['voice_stage']['applies_to'], 'last_attached_request')
        self.assertIn('CPU bank/program 0(0x0000)/7(0x0007)', result['summary_text'])
        self.assertIn('recorded request 0(0x0000)/180(0x00B4)', result['summary_text'])

    def test_truncated_last_request_does_not_fall_back_to_old_success(self):
        self.rows(('NATIVE_ATTACHED_SOUND_REQUEST', {'returned_handle': 1, 'disposition': 'voice_prepared', 'pcm_frames': 32}))
        with (self.case / 'stderr.log').open('a') as f:
            f.write('NATIVE_ATTACHED_SOUND_REQUEST {"status":')
        result = self.summary()
        self.assertEqual(result['voice_stage']['status'], 'unknown_malformed_request')
        self.assertIsNone(result['observations']['NATIVE_ATTACHED_SOUND_REQUEST']['value'])
        self.assertEqual(result['observations']['NATIVE_ATTACHED_SOUND_REQUEST']['count'], 2)

    def test_partial_pcm_metadata_and_nonfinite_tag_remain_explicit(self):
        (self.case / 'stderr.log').write_text('QA_SE_PCM where=DUPLICATE_FAILURE request=0/180 descriptor=00000000\nCPU_REPLAY_VOICE {"program":NaN}\n')
        result = self.summary()
        self.assertEqual(result['observations']['QA_SE_PCM']['status'], 'partial')
        self.assertIsNone(result['observations']['QA_SE_PCM']['value']['descriptor_words'])
        self.assertEqual(result['observations']['CPU_REPLAY_VOICE']['status'], 'malformed')

    def test_recorded_source_drift_is_detected_without_running_any_command(self):
        source = self.case / 'source';source.mkdir();f = source / 'actor.c';f.write_text('original')
        receipt = self.case / 'receipt.json'
        build = self.case / 'build-report.json'
        build.write_text(json.dumps({'source_sha256': {'actor.c': MODULE.digest(f)}}))
        receipt.write_text(json.dumps({'report_sha256': MODULE.digest(build), 'command': ['NEVER_EXECUTE_ME']}))
        same = self.summary(source=source, receipt=receipt)
        self.assertEqual(same['identity']['current_source']['status'], 'matched_compiled_inputs')
        f.write_text('changed')
        changed = self.summary(source=source, receipt=receipt)
        self.assertEqual(changed['identity']['current_source']['status'], 'different')
        self.assertEqual(changed['identity']['current_source']['changed'], ['actor.c'])

    def test_source_map_cannot_escape_selected_root_and_output_is_stable(self):
        receipt = self.case / 'receipt.json';receipt.write_text('{}')
        (self.case / 'build-report.json').write_text(json.dumps({'source_sha256': {'../outside.c': 'x'}}))
        result = self.summary(source=self.case / 'source', receipt=receipt)
        self.assertEqual(result['identity']['current_source']['status'], 'invalid_map')
        self.assertEqual(json.dumps(result, sort_keys=True), json.dumps(self.summary(source=self.case / 'source', receipt=receipt), sort_keys=True))

    def frontier(self, **extra):
        value = dict(pc='0020A7E0', guard='reaction_state', stage=3, rank=1, status=4,
                     work_clock=10470, receiver=dict(handle=413, hp=118, state_word=16869632),
                     player=dict(hp=86), contact=dict(effect=7, power=6, program=10, bank=0))
        value.update(extra)
        return value

    def raw(self, tick):
        with (self.case / 'stderr.log').open('a') as out:
            out.write(f'QA_R200_APPLIED {tick-1} 0 0 0 0 0 0 0 1\n')

    def append(self, tag, value):
        with (self.case / 'stderr.log').open('a') as out:
            out.write(tag + ' ' + json.dumps(value) + '\n')

    def test_last_strict_failure_keeps_first_guard_and_final_caller(self):
        self.rows()
        self.raw(10469)
        self.append('NATIVE_FRONTIER', self.frontier())
        self.append('NATIVE_FRONTIER', self.frontier(guard='enemy_take.caller'))
        self.append('QA_NATIVE_STATE', dict(tick=10469, frontier='0020A7E0'))
        result = self.summary();last = result['last_native_frontier']
        self.assertTrue(last['terminal_match'])
        self.assertEqual(last['value']['guard'], 'enemy_take.caller')
        self.assertEqual(last['first_rejection']['value']['guard'], 'reaction_state')
        self.assertIn('stage/rank 3/1', result['summary_text'])
        self.assertIn('contact effect/power 7/6 bank/program 0/10', result['summary_text'])
        self.assertIn('HP 118 player HP 86', result['summary_text'])
        self.assertIn('first strict guard: reaction_state', result['summary_text'])
        self.assertEqual(last['applied_tick'], 10469)  # work_clock is a different clock.

    def test_old_frontier_same_pc_never_becomes_current_failure(self):
        self.rows();self.raw(1)
        self.append('NATIVE_FRONTIER', self.frontier())
        self.append('QA_NATIVE_STATE', dict(tick=1, frontier='0020A7E0'))
        self.raw(2)
        self.append('QA_NATIVE_STATE', dict(tick=2, frontier='0020A7E0'))
        result = self.summary()
        self.assertFalse(result['last_native_frontier']['terminal_match'])
        self.assertNotIn('strict failure: pc', result['summary_text'])

    def test_current_frame_different_terminal_pc_is_not_attributed(self):
        self.rows();self.raw(9)
        self.append('NATIVE_FRONTIER', self.frontier())
        self.append('QA_NATIVE_STATE', dict(tick=9, frontier='00123456'))
        result = self.summary()
        self.assertFalse(result['last_native_frontier']['terminal_match'])
        self.assertNotIn('strict failure: pc', result['summary_text'])

    def test_malformed_new_raw_marker_breaks_old_frame_association(self):
        self.rows();self.raw(9)
        self.append('NATIVE_FRONTIER', self.frontier())
        with (self.case / 'stderr.log').open('a') as out:
            out.write('QA_R200_APPLIED invalid\n')
        self.append('NATIVE_FRONTIER', self.frontier(guard='unassociated'))
        self.append('QA_NATIVE_STATE', dict(tick=9, frontier='0020A7E0'))
        result = self.summary()
        self.assertIsNone(result['last_native_frontier']['terminal_match'])
        self.assertNotIn('first_rejection', result['last_native_frontier'])

    def test_first_guard_is_not_borrowed_from_another_frame_or_pc(self):
        self.rows();self.raw(1)
        self.append('NATIVE_FRONTIER', self.frontier(guard='old'))
        self.raw(2)
        self.append('NATIVE_FRONTIER', self.frontier(pc='00123456', guard='unrelated'))
        self.append('NATIVE_FRONTIER', self.frontier(guard='current'))
        self.append('QA_NATIVE_STATE', dict(tick=2, frontier='0020A7E0'))
        self.assertEqual(self.summary()['last_native_frontier']['first_rejection']['value']['guard'], 'current')

    def test_last_malformed_or_nonfailure_frontier_does_not_fall_back(self):
        for tail in ('{', '{"pc":"0020A7E0","status":0}\n',
                     '{"pc":"00000000","status":4}\n', '{"pc":12345678,"status":4}\n', '{"pc":"0020A7E0","status":NaN}\n',
                     '{"pc":"0020A7E0","status":4}'):
            self.rows();self.raw(1)
            self.append('NATIVE_FRONTIER', self.frontier())
            with (self.case / 'stderr.log').open('a') as out:
                out.write('NATIVE_FRONTIER ' + tail)
            result = self.summary()
            self.assertEqual(result['last_native_frontier']['status'], 'malformed')
            self.assertIsNone(result['last_native_frontier']['value'])
            self.assertNotIn('HP 118', result['summary_text'])

    def test_missing_frontier_optional_fields_and_missing_tick_are_explicit(self):
        self.rows(('NATIVE_FRONTIER', dict(pc='0020A7E0', status=4)))
        result = self.summary()
        self.assertIsNone(result['last_native_frontier']['terminal_match'])
        self.assertNotIn('strict failure: pc', result['summary_text'])
        self.rows();self.raw(1)
        self.append('NATIVE_FRONTIER', dict(pc='0020A7E0', status=4, receiver=None, contact=None))
        self.append('QA_NATIVE_STATE', dict(tick=1, frontier='0020A7E0'))
        self.assertIn('contact effect/power None/None', self.summary()['summary_text'])
        self.rows()
        self.assertEqual(self.summary()['last_native_frontier']['status'], 'not_observed')

    def test_cli_refuses_to_overwrite_an_input_or_existing_artifact(self):
        self.rows(('CPU_REPLAY_VOICE', {'program': 180}))
        original = (self.case / 'stderr.log').read_bytes()
        with patch('sys.argv', [str(SCRIPT), str(self.case), '--output', str(self.case / 'stderr.log')]), contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(MODULE.main(), 65)
        self.assertEqual((self.case / 'stderr.log').read_bytes(), original)


if __name__ == '__main__':
    unittest.main()
