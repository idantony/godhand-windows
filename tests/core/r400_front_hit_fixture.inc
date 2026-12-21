#include "game_enemy_r400_wake.h"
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
