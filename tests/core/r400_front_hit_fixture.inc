#include "game_enemy_r400_wake.h"
#include "game_effects_frame.h"
static uint32_t r400_fx_clock(void *context){(void)context;return 0;}
static gh_actor_motion_status r400_square_sample(void *context, const gh_motion_sound_request *req,
                                                 uint32_t *handle, uint32_t *pc)
{
  r400_wake_rig *r = context;
  C(!req->sequence_owner && req->bank == 1 && !req->program &&
    gh_enemy_r400_square_sound_request(req->model, req));
  gh_motion_sound_request copy = *req;
  C(!gh_enemy_r400_square_sound_request(req->model, &copy));
  r->actor->entry.resource.source.generation++;
  C(!gh_enemy_r400_square_sound_request(req->model, req));
  r->actor->entry.resource.source.generation--;
  *pc = 0;
  gh_voice_status status =
      gh_se_voice_request_attached(r->voices, r, req, req->model, -1, (int16_t)r->bank, req->program, 0, 0,
                                   r400_wake_env, r, r400_wake_draw, r, handle);
  if (status) {
    *pc = gh_se_voice_frontier(r->voices);
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  gh_se_voice_info info;
  C(*handle && !gh_se_voice_query(r->voices, *handle, &info) && info.pending && info.frames &&
    info.rate == 11025);
  r->actor->entry.resource.source.generation++;
  C(gh_se_voice_update(r->voices) != GH_VOICE_OK);
  r->actor->entry.resource.source.generation--;
  C(!gh_se_voice_update(r->voices) && !gh_se_voice_query(r->voices, *handle, &info) && !info.pending &&
    info.native_voice);
  C(!gh_se_voice_abort_attached_owner(r->voices, r));
  r->pcm++;
  return GH_ACTOR_MOTION_OK;
}
static void check_r400_square_recovery(r400_wake_rig *rig, gh_enemy_actor *a, gh_title_player_view *player,
                                       gh_scene_nearcheck *nav, gh_scene_at_manager *at,
                                       const gh_bundle *room, const gh_object_opacity_environment *opacity,
                                       gh_effect_create_bindings *fx, const uint8_t *elf, size_t elf_bytes)
{
  gh_game_init_state *init = a->entry.b.init;
  const gh_enemy_actor saved = *a;
  gh_actor_motion *m = &a->motion.motion;
  gh_hitarea_object *body = &a->hitareas.units[0];
  uint8_t *p = a->entry.object.view.bytes;
  gh_game_init_state *old = malloc(sizeof(*old));
  uint8_t *raw = malloc(a->entry.object.view.size), *hit = malloc(body->size), *pl = malloc(player->size);
  C(old && raw && hit && pl);
  *old = *init;
  memcpy(raw, p, a->entry.object.view.size);
  memcpy(hit, body->bytes, body->size);
  memcpy(pl, player->bytes, player->size);
  gh_title_player_view *source = init->hitarea_native->last_hit_actors[body->index];
  const unsigned pcm = rig->pcm, draws = rig->draws;
  m->b.sound = r400_square_sample;
  put(p + 0x54c, 0);
  const uint16_t hp = 148, kind = 0x100;
  memcpy(p + 0x54a, &hp, 2);
  put(player->bytes + 0x2f4, 0x10b00);
  put(player->bytes + 0x5fc, 0);
  memcpy(player->bytes + 0x2fe, &kind, 2);
  init->hitarea_native->last_hit_actors[body->index] = player;
  put(body->bytes + 0x40, 0);
  put(body->bytes + 0x44, 0x70064);
  put(body->bytes + 0x4c, 3);
  put(body->bytes + 0x60, 3);
  gh_enemy202_hit_call contact = {0};
  uint32_t pc = 0;
  C(!gh_enemy202_hit_0020a178(&contact, a, player, 1, &pc) && contact.reacted && word(p + 0x2f4) == 1 &&
    r400_take_half(p + 0x54a) == 145);
  C(!gh_enemy202_hit_stun_0028ed28(a, &pc));
  contact.phase = 9;
  C(!gh_enemy202_impact_00271810(&contact, a, player, &pc) && contact.phase == 10);
  for (unsigned frame = 0; frame < 36 && r400_take_half(p + 0x2f4) == 1; frame++) {
    gh_enemy202_move next = {0};
    C(!gh_enemy202_move_bind_navigation(&next, nav) && !gh_enemy202_move_bind_scene_jump(&next, at, room) &&
      !gh_enemy202_move_bind_opacity(&next, opacity) && !gh_enemy202_move_bind_impact(&next, fx) &&
      !gh_enemy202_move_bind_player_aux_698(&next, NULL));
    if (!frame)
      next.stage = 8;
    gh_actor_motion_status result = gh_enemy202_move_00208be0(&next, a, player, elf, elf_bytes);
    if (result)
      fprintf(stderr, "R400 square frame%u status%d stage%u pc%X phase%u state%X row%X hp%u calls%u\n",
              frame, result, next.stage, next.frontier, next.state1_phase, word(p + 0x2f4),
              (unsigned)next.reaction_resource_offset, r400_take_half(p + 0x54a), rig->pcm - pcm);
    C(!result && next.original_returned && r400_take_half(p + 0x54a) == 145);
    if (!frame) {
      C(m->original_call.complete && m->original_call.blend_frames == 2 &&
        m->original_call.release_previous);
      C((m->motion.offset == word(m->b.resource + 0x1238) &&
         m->sequence_offset == word(m->b.resource + 0x123c)) ||
        (m->motion.offset == word(m->b.resource + 0x1240) &&
         m->sequence_offset == word(m->b.resource + 0x1244)));
    }
  }
  C(!r400_take_half(p + 0x2f4) && rig->pcm == pcm + 1);
  /* 437150 maps 248 and 21A to the same four-row attack. Start each
   * selection after recoil. The two grabs issue both local 4 and 6. */
  const gh_enemy_actor recovered = *a;
  uint8_t *idle = malloc(a->entry.object.view.size);
  C(idle);
  memcpy(idle, p, a->entry.object.view.size);
  const uint16_t rows[] = {0x1134, 0x114c, 0x1158, 0x1164, 0x1460, 0x1494};
  const unsigned cues[] = {10, 12, 6, 14, 25, 21};
  for (unsigned sample = 0; sample < 10; sample++) {
    const unsigned variant=sample<6?sample:sample-6;
    *a = recovered;
    memcpy(p, idle, a->entry.object.view.size);
    p[0x17c3] = sample>=6;
    m->b.sound = r400_wake_voice;
    unsigned seed = 0;
    for (; variant < 4 && seed < 256; seed++) {
      uint32_t x, y;
      gh_game_mt mt;
      gh_game_mt_seed_0030f2b0(&mt, seed);
      C(!gh_game_mt_next_0030f348(&mt, &x) && !gh_game_mt_next_0030f348(&mt, &y));
      if (((x & 3u) ? 1u + y % 3u : 0u) == variant)
        break;
    }
    C(seed < 256);
    gh_game_mt_seed_0030f2b0(&init->random, seed);
    const int grab = variant >= 4;
    put(p + 0x2f4, grab ? 0x4b00 : 0x1500);
    if (grab)
      p[0x186b] = variant == 5 ? 4 : 1;
    const uint32_t state = grab ? (variant == 5 ? 0x1014b00 : 0x14b00) : 0x11500;
    const unsigned before = rig->attacks;
    for (unsigned i = 0; i < cues[variant] + 3 && rig->attacks < before + 1u + grab; i++) {
      gh_enemy202_move step = {0};
      C(!gh_enemy202_move_bind_navigation(&step, nav) &&
        !gh_enemy202_move_bind_scene_jump(&step, at, room) &&
        !gh_enemy202_move_bind_opacity(&step, opacity) && !gh_enemy202_move_bind_impact(&step, fx) &&
        !gh_enemy202_move_bind_player_aux_698(&step, NULL));
      gh_actor_motion_status result = gh_enemy202_move_00208be0(&step, a, player, elf, elf_bytes);
      if (result)
        fprintf(stderr, "R400 strike%u tick%u status%d pc%X state%X\n", variant, i, result, step.frontier,
                word(p + 0x2f4));
      C(!result && step.original_returned && word(p + 0x2f4) == state &&
        m->original_call.release_previous && m->original_call.blend_frames == 10 && m->flags == 2u*p[0x17c3]);
      C(m->motion.offset == word(m->b.resource + rows[variant]) &&
        m->sequence_offset == word(m->b.resource + rows[variant] + 4));
    }
    C(rig->attacks == before + 1u + grab);
    if (variant == 1) {
      gh_game_effects *effects = fx->storage.effects;
      unsigned slot, count = 0;
      for (unsigned j = 0; j < 256; j++) {
        gh_effect_emitter_view v;
        if (gh_effect_create_emitter_at(effects, j, &v) || v.actor != &a->entry.object.view)
          continue;
        C(word(v.payload + 0x18c) == 0x660058u && gh_effect_em00_attack_emitter_is_bound(&v));
        count++;
      }
      C(count == 4);
      C(!gh_game_effect_release_00306200(&fx->storage, &a->entry.object.view, 0, 2, &pc, &slot));
      gh_effects_frame_globals globals = {0};
      gh_game_scene_aux profile = {0};
      gh_camera_envelope camera = {0};
      C(!gh_game_camera_envelope_from_elf(&camera, elf, elf_bytes, &pc));
      C(!gh_effects_frame_globals_from_elf(&globals, elf, elf_bytes));
      gh_effects_frame_bindings frame_bind = {.storage = fx->storage,
                                              .work = fx->work,
                                              .init = init,
                                              .current_player = player,
                                              .globals = &globals,
                                              .profile = &profile,
                                              .clock = r400_fx_clock,
                                              .atan_coeff = camera.atan_coeff,
                                              .policy = GH_STATIC_BINARY32_REFERENCE};
      int live = 1;
      for (unsigned j = 0; j < 4 && live; j++) {
        /* Only drain the strike here. Starting room emitters would leave
         * them borrowing this isolated test's temporary frame globals. */
        gh_game_effects_frame frame = {.region_stage = 4};
        gh_effect_status status = gh_game_effects_frame_update_0030f228(&frame, &frame_bind);
        if (status)
          fprintf(stderr, "R400 strike effects status%u pc%X slot%u\n", status, frame.frontier,
                  frame.emitter_index);
        C(!status && !gh_effect_create_actor_has_live_refs(effects, &a->entry.object.view, &live));
      }
      C(!live);
    }
    if(sample<4){const r400_wake_rig old_rig=*rig;
      C(gh_enemy_r400_standing_lethal_sample(a));
      check_r400_wait_give07(a,player,nav,at,room,opacity,fx,elf,elf_bytes,&rig->draws);*rig=old_rig;}
  }
  free(idle);
  fprintf(
      stderr,
      "PASS R400 21BA1C four attack rows, 235444 both grabs, local4/6 PCM, expired resource and descriptor negatives\n");
  rig->draws = draws;
  rig->pcm = pcm;
  *a = saved;
  *init = *old;
  memcpy(p, raw, a->entry.object.view.size);
  memcpy(body->bytes, hit, body->size);
  memcpy(player->bytes, pl, player->size);
  init->hitarea_native->last_hit_actors[body->index] = source;
  free(old);
  free(raw);
  free(hit);
  free(pl);
  fprintf(stderr, "PASS R400 real front hit 148 -> 145, original reaction and voice, returned to idle\n");
}
