#include "game_actor_motion_r802_take19.h"
/* Shared 21A654 probes for the tracking-only and five-way switches.
 * Audio stays muted; native SE/PCM validation runs without private QA flags. */
static gh_actor_motion_status r402_melee_test_voice(void *opaque, const gh_motion_sound_request *request,
                                                    uint32_t *handle, uint32_t *pc)
{
  r400_wake_rig *r = opaque;
  *handle = 0;
  *pc = 0;
  if (request->bank != 1)
    return GH_ACTOR_MOTION_OK;
  gh_sequence_sound_proof proof = {0};
  C(gh_actor_motion_sequence_sound_proof(request, &proof) && proof.source_bank == 1);
  const unsigned program = (unsigned)request->program;
  C(program == 4 || program == 6 || program == 10 || program == 11 || program == 16);
  gh_actor_motion *m = &r->actor->motion.motion;
  const gh_game_mt mt = r->actor->entry.b.init->random;
  const unsigned draws = r->draws;
  const size_t candidate = m->original_call.candidate_offset;
  m->original_call.candidate_offset++;
  uint32_t denied = 0;
  C(gh_se_voice_request_attached_sequence_resolved(
        r->voices, r, request, request->model, -1, (int16_t)r->bank, request->program, request->argument7,
        (int32_t)request->argument8, r400_wake_env, r, r400_wake_draw, r, &denied, request,
        r->banks) != GH_VOICE_OK &&
    !denied);
  C(!gh_se_voice_abort_attached_owner(r->voices, r));
  m->original_call.candidate_offset = candidate;
  C(gh_se_voice_request_attached_sequence_resolved(
        r->voices, r, request, request->model, -1, r->bank == 8 ? 1 : 8, request->program,
        request->argument7, (int32_t)request->argument8, r400_wake_env, r, r400_wake_draw, r, &denied,
        request, r->banks) != GH_VOICE_OK &&
    !denied && gh_se_voice_frontier(r->voices) == 0x2cb418);
  C(!gh_se_voice_abort_attached_owner(r->voices, r));
  r->actor->entry.b.init->random = mt;
  r->draws = draws;
  const gh_voice_status status = gh_se_voice_request_attached_sequence_resolved(
      r->voices, r, request, request->model, -1, (int16_t)r->bank, request->program, request->argument7,
      (int32_t)request->argument8, r400_wake_env, r, r400_wake_draw, r, handle, request, r->banks);
  if (status)
    fprintf(stderr, "MD0 native voice program%u rowM%zx pc%X status%d\n", program, m->motion.offset,
            gh_se_voice_frontier(r->voices), status);
  C(!status && *handle);
  gh_se_voice_info info;
  C(!gh_se_voice_query(r->voices, *handle, &info) && info.pending && info.rate == 11025 && info.frames);
  r->actor->entry.resource.source.generation++;
  C(gh_se_voice_update(r->voices) != GH_VOICE_OK);
  r->actor->entry.resource.source.generation--;
  uint8_t *p = r->actor->entry.object.view.bytes;
  const uint32_t state = word(p + 0x2f4);
  put(p + 0x2f4, 0);
  C(!gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, *handle, &info) && !info.pending &&
    info.native_voice && info.rate == 11025);
  put(p + 0x2f4, state);
  C(!gh_se_voice_abort_attached_owner(r->voices, r));
  r->pcm++;
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status accept_test_release(void *ctx, const gh_title_player_view *actor,
                                                  int32_t kind, uint32_t mode, uint32_t *pc)
{
  (void)ctx;
  (void)mode;
  (void)pc;
  C(actor && kind == 0);
  return GH_ACTOR_MOTION_OK;
}

/* Retry an actual pending 21F658 through the normal AI owner. Hold
 * release at 306200 so the audio test can then finish the same call. */
static void verify_melee_retry(gh_enemy_actor *a, const gh_title_player_view *player, const void *elf,
                               size_t bytes, unsigned row, unsigned delta, gh_actor_motion_call *call)
{
  gh_enemy202_move move = {.stage = 10,
                           .pending_ai_pc = 0x21a538,
                           .substate67_stage = 161,
                           .substate67_phase = (uint8_t)delta,
                           .reaction_resource_offset = (uint16_t)row,
                           .substate67_motion = *call};
  uint8_t *p = a->entry.object.view.bytes;
  uint8_t *heat = a->entry.b.save.bytes + 0x1c;
  const uint8_t saved[] = {heat[0], heat[1], p[0x570], p[0x571]};
  const gh_game_mt mt = a->entry.b.init->random;
  gh_actor_motion_call *c = &move.substate67_motion;
  c->melee = (gh_melee_directory){word(p + 0x564), (uint16_t)row, (uint16_t)(row + delta)};
  c->next.effect = NULL;
  p[0x570] = p[0x571] = 0;
  heat[0] = delta == 4 ? 0 : 0xff;
  heat[1] = delta == 4 ? 0x80 : 0x7f;
  C(gh_enemy202_move_00208be0(&move, a, player, elf, bytes) == GH_ACTOR_MOTION_UNSUPPORTED &&
    move.frontier == 0x306200 && c->pending);
  heat[0] = delta == 4 ? 0xff : 0;
  heat[1] = delta == 4 ? 0x7f : 0x80;
  for (unsigned bad = 0; bad < 4; ++bad) {
    if (bad == 0)
      move.substate67_phase = 12 - delta;
    if (bad == 1)
      c->melee.sequence_row ^= 4;
    if (bad == 2)
      c->flags ^= 2;
    gh_actor_motion_status st = gh_enemy202_move_00208be0(&move, a, player, elf, bytes);
    const uint32_t pc = bad < 3 ? 0x21a538 : 0x306200;
    if (st != GH_ACTOR_MOTION_UNSUPPORTED || move.frontier != pc)
      fprintf(stderr, "retry row%X delta%u case%u status%d pc%X sub%u\n", row, delta, bad, st,
              move.frontier, move.substate67_stage);
    C(st == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == pc && move.substate67_stage == 161 &&
      !memcmp(&mt, &a->entry.b.init->random, sizeof(mt)) && c->candidate_offset == call->candidate_offset);
    if (bad == 0)
      move.substate67_phase = (uint8_t)delta;
    if (bad == 1)
      c->melee.sequence_row ^= 4;
    if (bad == 2)
      c->flags ^= 2;
  }
  c->next.effect = accept_test_release;
  C(!gh_actor_motion_call_step_002a8578(c) && c->complete && !c->pending &&
    c->current->sequence_offset == call->candidate_offset &&
    c->current->original_call.melee.sequence_row == row + delta);
  c->current->b.effect = c->next.effect = call->next.effect;
  *call = *c;
  heat[0] = saved[0];
  heat[1] = saved[1];
  p[0x570] = saved[2];
  p[0x571] = saved[3];
}
/* Exercise the same 2705D8 call in two actual enemy models. Change only
 * the host room after sampling. +16C0 takes the original escape branch
 * independently of navigation and consumes no additional draw. */
static void verify_wait_return(gh_enemy_actor *a, const gh_title_player_view *player, const void *elf,
                               size_t bytes, int six_c)
{
  gh_actor_motion *m = &a->motion.motion;
  uint8_t *p = a->entry.object.view.bytes;
  gh_boot_work *work = a->entry.b.work;
  const int16_t room = work->room;
  const uint16_t origin = a->entry.entry_room;
  const gh_game_mt mt = a->entry.b.init->random;
  int ended = 0;
  uint32_t pc = 0;
  /* Keep 6C at native rate and finish 6B in half-frame steps. */
  C(!gh_actor_motion_ended_sample(m));
  for (unsigned step = 0; step <= 2u * m->motion.frames && !ended; step++)
    C(!gh_actor_motion_step_00157c18(m, six_c ? 1 : .5f, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
  C(ended && p[0x436] == 1 && gh_actor_motion_ended_sample(m));
  if (six_c)
    work->room = 0x5fa;
  a->entry.entry_room = (uint16_t)work->room;
  put(p + 0x16c0, 0x3f800000);
  const uint32_t action = word(p + 0x2f4);
  for (unsigned i = 0; i < 5; i++) {
    gh_enemy202_move move = {.stage = 10,
                             .pending_ai_pc = six_c ? 0x23c620 : 0x23b968,
                             .substate67_stage = 105,
                             .substate67_phase = six_c ? 0x6c : 0x6b};
    if (i == 0)
      p[0x436] = 0;
    if (i == 1)
      m->sequence_pending = 1;
    if (i == 2)
      p[0x430] ^= 1;
    if (i == 3)
      m->original_call.candidate_offset++;
    const gh_actor_motion_status status = gh_enemy202_move_00208be0(&move, a, player, elf, bytes);
    const uint32_t current = word(p + 0x2f4);
    if (current != (i < 4 ? action : 0x1300u))
      fprintf(stderr, "wait return dep%X case%u status%d pc%X state%X sub%u\n", word(p + 0x564), i, status,
              move.frontier, current, move.substate67_stage);
    C(!memcmp(&mt, &a->entry.b.init->random, sizeof(mt)));
    if (i < 4)
      C(status == GH_ACTOR_MOTION_UNSUPPORTED && current == action &&
        move.frontier == (i == 3 ? move.pending_ai_pc : 0x2705d8));
    else
      /* The isolated fixture has no opacity service after the choice. */
      C(status == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x26ef60 && current == 0x1300u &&
        move.substate67_stage == 8);
    if (i == 0)
      p[0x436] = 1;
    if (i == 1)
      m->sequence_pending = 0;
    if (i == 2)
      p[0x430] ^= 1;
    if (i == 3)
      m->original_call.candidate_offset--;
  }
  work->room = room;
  a->entry.entry_room = origin;
}

static void verify_default_melee_audio(gh_disc *disc, gh_enemy_actor *a, const gh_title_player_view *player,
                                    const void *elf, size_t elf_bytes, int preload)
{
  gh_enemy_actor *old = malloc(sizeof(*old));
  uint8_t *p = a->entry.object.view.bytes, *raw = malloc(a->entry.object.view.size);
  C(old && raw);
  *old = *a;
  memcpy(raw, p, a->entry.object.view.size);
  gh_game_init_state *init = a->entry.b.init;
  const gh_game_mt mt = init->random;
  r400_wake_rig rig = {.actor = a};
  gh_dvd_jobs_init(&rig.dvd, disc);
  C(!gh_audio_registry_create(&rig.audio) && !gh_audio_startup_load(rig.audio, disc) &&
    !gh_sound_control_from_startup(&rig.control, disc, rig.audio));
  int32_t native;
  gh_se_mix mix;
  C(!gh_audio_output_create(&rig.output, &native) && !gh_audio_output_set_gain(rig.output, 0) &&
    !gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE) &&
    !gh_se_voice_create(rig.audio, rig.output, &mix, &rig.voices) &&
    !gh_se_voice_bind_pitch_reference(rig.voices, disc));
  gh_enemy_se_bindings sb = {.control = &rig.control,
                             .registry = rig.audio,
                             .disc = disc,
                             .dvd = &rig.dvd,
                             .default_heap = a->entry.b.room_heap,
                             .room_heap = a->entry.b.room_heap,
                             .voices = rig.voices};
  C(!gh_enemy_se_banks_from_startup(&sb, &rig.banks));
  gh_boot_work loading = *a->entry.b.work;
  put((uint8_t *)&loading + 0x5e4, word((uint8_t *)&loading + 0x5e4) & ~0x20000000u);
  const unsigned dependency = word(p + 0x564);
  const int alternate = dependency == 0x23a;
  const unsigned load_order[] = {0x240, 0x200, dependency};
  for (unsigned j = preload ? 0 : 2; j < 3; j++) {
    int ready = 0;
    C(!gh_enemy_se_request_002cb278(rig.banks, &loading, load_order[j], &rig.bank) && rig.bank > 0);
    for (unsigned poll = 0; poll < 32 && !ready; poll++)
      C(!gh_dvd_pump(&rig.dvd) && !gh_enemy_se_banks_update_002cf440(rig.banks) &&
        !gh_enemy_se_ready_002cb778(rig.banks, rig.bank, &ready));
    C(ready);
  }
  C(rig.bank == (preload ? 8 : 1));
  a->entry.b.banks = rig.banks;
  a->b.entry.banks = rig.banks;
  gh_actor_motion *m = &a->motion.motion;
  gh_actor_motion_bindings b = m->b;
  b.sound = r402_melee_test_voice;
  b.sound_context = &rig;
  static const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac,
                                  0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
  static const unsigned trigger[] = {14, 5, 7, 7, 14, 22, 2, 9, 17, 6, 7, 4};
  static const unsigned extra[] = {0x1dc, 0x1fc, 0x20c, 0x21c, 0x22c};
  static const unsigned first_sound[] = {14, 9, 5, 15, 12};
  unsigned tested = 0;
  for (unsigned i = 0; i < (alternate ? 17u : 12u); i++)
    for (unsigned hot = 0; hot < (i == 10 ? 1u : 2u); hot++) {
      const int strike = i < 6 || i >= 12;
      *a = *old;
      memcpy(p, raw, a->entry.object.view.size);
      a->entry.b.banks = rig.banks;
      a->b.entry.banks = rig.banks;
      put(p + 0x2f4, strike ? 0x1500u : hot ? 0x6b00u : 0x6c00u);
      p[0x17c3] = 0;
      unsigned row;
      if (i >= 12) {
        /* The second draw takes 21AA28. These third words produce
         * indices 0..4 after the game's tempering and remainder. */
        static const uint32_t words[] = {0, 3, 2, 4, 1};
        gh_game_mt stream = {.words = {0, 1, words[i - 12]}};
        gh_enemy_attack_selection choice;
        uint32_t pc;
        C(!gh_enemy_attack_select_0021a654(elf, elf_bytes, &stream, NULL, dependency, hot ? 5 : 1, 1, 0,
                                           &choice, &pc));
        C(stream.index == 3 && !pc && choice.row == extra[i - 12] &&
          choice.shape == (i == 12   ? 2
                           : i == 13 ? 7
                                     : 0));
        row = choice.row;
      } else
        row = rows[i];
      const size_t motion = word(b.resource + row), seq = word(b.resource + row + (strike && hot ? 8 : 4));
      gh_actor_motion_call call = {0};
      const gh_actor_motion_status opened =
          gh_actor_motion_call_open_parameters_002a8578(&call, m, &b, motion, seq, 0, 10, 0, 1);
      if (!strike) {
        C(!opened);
        const size_t wrong = word(b.resource + (row == 0x3c4 ? 0x3d0 : 0x3c8));
        C(wrong != seq && !gh_actor_motion_parameters_supported(&b, motion, wrong, 0, 10, 0));
        C(!gh_actor_motion_parameters_supported(&b, motion, seq, 0, 10, 2));
        if (hot)
          C(!gh_actor_motion_parameters_supported(&b, word(b.resource + 0x3e4), word(b.resource + 0x3e8), 0,
                                                  10, 0));
      }
      if (!opened && strike)
        verify_melee_retry(a, player, elf, elf_bytes, row, hot ? 8 : 4, &call);
      const gh_actor_motion_status bound = opened ? opened : gh_actor_motion_call_step_002a8578(&call);
      if (bound)
        fprintf(stderr, "MD0 bind row%X hot%u open%d bind%d pc%X stage%u rawstate%X\n", row, hot, opened,
                bound, call.frontier, call.stage, word(p + 0x2f4));
      C(!bound && call.complete && m->original_call.release_previous);
      p[0x2f6] = 1;
      C(gh_actor_motion_matches_enemy_call(&a->entry, m, 0, 1, 0) && m->blend_frames == 10 &&
        m->sequence_valid);
      if (alternate && strike) {
        C(gh_r802_take19_pair(m, p) && gh_r802_take19_pair(m, NULL));
        m->sequence_offset++;
        C(!gh_r802_take19_pair(m, p));
        m->sequence_offset--;
      }
      const unsigned before = rig.pcm;
      unsigned frame = 0;
      for (; frame < (i >= 12 ? first_sound[i - 12] : trigger[i]) + 3 && rig.pcm == before; frame++) {
        int ended = 0;
        uint32_t pc = 0;
        const gh_actor_motion_status sampled =
            gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
        if (sampled)
          fprintf(stderr, "MD0 row%X hot%u frame%u step%d pc%X\n", row, hot, frame, sampled, pc);
        C(!sampled);
      }
      C(rig.pcm == before + 1);
      if (row == 0x3c4)
        verify_wait_return(a, player, elf, elf_bytes, !hot);
      tested++;
    }
  C(tested == (alternate ? 33u : 23u) && rig.pcm == tested);
  C(!gh_enemy_se_banks_destroy(rig.banks));
  gh_se_voice_destroy(rig.voices);
  gh_audio_output_destroy(rig.output);
  gh_audio_registry_destroy(rig.audio);
  *a = *old;
  memcpy(p, raw, a->entry.object.view.size);
  init->random = mt;
  free(raw);
  free(old);
  printf("PASS default melee %X, bank %d, %u SEQs, muted PCM, stale C1 and generation rejection, deferred playback\n",
         dependency, (int)rig.bank, tested);
}
