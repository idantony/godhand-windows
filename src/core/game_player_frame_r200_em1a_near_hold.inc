#include "game_actor_motion_r200_em1a_pair.h"
static int r200_em1a_player15_owner(const gh_player_frame_bindings *b)
{
  gh_enemy_ems_live live = {0};
  if (!b->enemies || !b->grab_attacker_handle || b->grab_attacker_retired || !b->grab_attacker ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 || live.devil)
    return 0;
  const gh_enemy_entry *e = &live.enemy202->entry;
  const gh_object_view *r = &e->resource;
  return live.model == &e->initialize.model.model && live.actor == &e->object &&
         &live.actor->view == b->grab_attacker && e->handle == b->grab_attacker_handle &&
         e->b.work == b->work && e->b.init == b->init && gh_r200_em1a_pair_lender(live.model) &&
         r->bytes == b->grab_resource.bytes && r->size == b->grab_resource.size &&
         b->grab_resource.file_extent_known && r->file_extent == b->grab_resource.file_extent &&
         r->source.owner == b->grab_resource.source.owner &&
         r->source.owner_identity == b->grab_resource.source.owner_identity &&
         r->source.kind == b->grab_resource.source.kind &&
         r->source.generation == b->grab_resource.source.generation;
}
/*11F0D0, original PL00 selector15. Each retry cursor surrounds a real
 * operation; the two SEQ contact latches and the low-HP200 gate stay original. */
static gh_player_frame_status hurt_r200_near_0011f0d0(gh_game_player_frame *s)
{
  enum {
    PREP = 1,
    DROP,
    PLACE,
    BIND,
    SCORE,
    CAMERA,
    SAMPLE,
    END,
    ROTATE,
    TRANSLATE,
    CONTACT1,
    DAMAGE1,
    RUMBLE1,
    CONTACT2,
    DAMAGE2,
    FADE2,
    PENALTY2,
    FLAG2,
    RUMBLE2,
    GATE,
    KILL_BIND,
    KILL_HP,
    KILL_RUMBLE,
    KILL_FADE,
    KILL_SCORE,
    KILL_PHASE
  };
  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *actor = &b->player->view;
  uint8_t *p = actor->bytes;
  const gh_title_player_view *a = b->grab_attacker;
  uint32_t pc = 0;
  gh_player_frame_status z;
  if (!r200_em1a_player15_owner(b) || half(p + 0x2f4) != 0x1501 || p[0x2f6] > 3 || p[0x2f7])
    return fail(s, 0x11f0d0, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->hurt_phase)
    s->hurt_phase = PREP;
  if (s->hurt_phase == PREP) {
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, actor, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    b->init->enemies[0x53c] = 2;
    s->hurt_phase = !p[0x2f6] ? DROP : p[0x2f6] == 2 ? KILL_BIND : CAMERA;
  }
  if (s->hurt_phase == DROP) {
    if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
      return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = drop_carried_prop_0012b928(s)))
      return z;
    s->hurt_phase = PLACE;
  }
  if (s->hurt_phase == PLACE) {
    if ((z = place_grab_001299f0(s, a, 0x3dc67382u, 0x3f19ad43u)))
      return z;
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND || s->hurt_phase == KILL_BIND) {
    const int kill = s->hurt_phase == KILL_BIND;
    const unsigned row = kill ? 0x147c : 0x1474, slot = kill ? 29 : 28;
    uint32_t target;
    if (!elf_word(b, 0x43a4a0 + slot * 4, &target) || target != (kill ? 0x23a55cu : 0x23a52cu) ||
        !b->initialize_motion)
      return fail(s, 0x23a300, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_object_view *r = &b->grab_resource;
    const gh_player_motion_request req = {.player = b->player,
                                          .work = b->work,
                                          .model = b->model,
                                          .resource = r->bytes,
                                          .resource_bytes = r->size,
                                          .rate = b->rate,
                                          .motion_offset = w(r->bytes + row),
                                          .sequence_candidate_offset = w(r->bytes + row + 4),
                                          .release_previous_sequence = 1};
    const gh_player_init_status e = b->initialize_motion(b->motion_context, &req, &pc);
    if (e)
      return fail(s, pc ? pc : 0x2a8578,
                  e == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_CALLEE);
    if (kill)
      s->hurt_phase = KILL_HP;
    else {
      put(p + 0x15b4, 1);
      put(p + 0x15b0, 1);
      sh(p + 0x56e, 60);
      s->hurt_phase = SCORE;
    }
  }
  if (s->hurt_phase == SCORE) {
    if ((z = damage_score_001fa280(s, -320)))
      return z;
    ++p[0x2f6];
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == KILL_HP) {
    sh(p + 0x54a, 0);
    s->hurt_phase = KILL_RUMBLE;
  }
  if (s->hurt_phase == KILL_RUMBLE) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
    s->hurt_phase = KILL_FADE;
  }
  if (s->hurt_phase == KILL_FADE) {
    if (!b->death_fade)
      return fail(s, 0x2ca718, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->death_fade(b->damage_context, &pc)))
      return fail(s, pc ? pc : 0x2ca718, z);
    s->hurt_phase = KILL_SCORE;
  }
  if (s->hurt_phase == KILL_SCORE) {
    if ((z = damage_score_001fa280(s, -1000)))
      return z;
    s->hurt_phase = KILL_PHASE;
  }
  if (s->hurt_phase == KILL_PHASE) {
    ++p[0x2f6];
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == CAMERA) {
    if (p[0x2f6] == 3)
      sh(p + 0x434, half(p + 0x434) | 8u);
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->grab_camera(b->motion_context, b->model, &pc)))
      return fail(s, pc ? pc : 0x124ec0, z);
    s->hurt_phase = SAMPLE;
  }
  if (s->hurt_phase == SAMPLE) {
    if (!b->advance_motion)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request req = {.player = b->player,
                                          .work = b->work,
                                          .model = b->model,
                                          .resource = b->resource,
                                          .resource_bytes = b->resource_bytes,
                                          .rate = b->rate};
    if ((z = b->advance_motion(b->motion_context, &req, &s->motion_ended, &pc)))
      return fail(s, pc ? pc : 0x157c18, z);
    s->hurt_sample_phase = p[0x2f6];
    s->hurt_phase = s->motion_ended ? END : ROTATE;
  }
  if (s->hurt_phase == END) {
    if (s->hurt_sample_phase == 3)
      b->work->flags |= 8u;
    else {
      if ((int16_t)half(p + 0x54a) <= 0)
        sh(p + 0x54a, 1);
      if (!b->damage_camera_exit)
        return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
      if ((z = b->damage_camera_exit(b->damage_context, b, &pc)))
        return fail(s, pc ? pc : 0x124f60, z);
      put(p + 0x2f4, 0);
    }
    s->hurt_phase = ROTATE;
  }
  if (s->hurt_phase == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(actor, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = TRANSLATE;
  }
  if (s->hurt_phase == TRANSLATE) {
    if (gh_player_root_translation_0014f928(actor, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    if (s->hurt_sample_phase == 3)
      return GH_PLAYER_FRAME_OK;
    s->hurt_phase = CONTACT1;
  }
  if (s->hurt_phase == CONTACT1) {
    if ((half(p + 0x3ac) & 1u) && w(p + 0x15b4)) {
      put(p + 0x15b4, 0);
      s->hurt_phase = DAMAGE1;
    } else {
      put(p + 0x15b4, 1);
      s->hurt_phase = CONTACT2;
    }
  }
near_damage:
  if (s->hurt_phase == DAMAGE1 || s->hurt_phase == DAMAGE2) {
    const int second = s->hurt_phase == DAMAGE2;
    volatile float power = number(w(a->bytes + 0x76c)) * (second ? 8.0f : 3.0f);
    if (!isfinite(power) || power < -2147483648.0f || power >= 2147483648.0f)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
    if ((z = damage_hp_0012c0f8(s, (int32_t)power)))
      return z;
    if (!second)
      s->hurt_phase = RUMBLE1;
    else if ((int16_t)half(p + 0x54a) <= 0) {
      sh(p + 0x54a, 1);
      s->hurt_phase = FADE2;
    } else
      s->hurt_phase = RUMBLE2;
  }
  if (s->hurt_phase == RUMBLE1) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
    s->hurt_phase = CONTACT2;
  }
  if (s->hurt_phase == CONTACT2) {
    if ((half(p + 0x3ac) & 2u) && w(p + 0x15b0)) {
      put(p + 0x15b0, 0);
      s->hurt_phase = DAMAGE2;
      /* Resume the second actual debit without replaying contact1. */
      goto near_damage;
    }
    s->hurt_phase = GATE;
  }
  if (s->hurt_phase == FADE2) {
    if (!b->death_fade)
      return fail(s, 0x2ca718, GH_PLAYER_FRAME_UNSUPPORTED);
    if ((z = b->death_fade(b->damage_context, &pc)))
      return fail(s, pc ? pc : 0x2ca718, z);
    s->hurt_phase = PENALTY2;
  }
  if (s->hurt_phase == PENALTY2) {
    if ((z = damage_score_001fa280(s, -1000)))
      return z;
    s->hurt_phase = FLAG2;
  }
  if (s->hurt_phase == FLAG2) {
    sh(p + 0x434, half(p + 0x434) | 8u);
    s->hurt_phase = RUMBLE2;
  }
  if (s->hurt_phase == RUMBLE2) {
    if ((z = hurt_vibration_0012c348(s, 2)))
      return z;
    s->hurt_phase = GATE;
  }
  if (s->hurt_phase == GATE) {
    if ((half(p + 0x3ac) & 0x200u) && (int16_t)half(p + 0x54a) < 9)
      p[0x2f6] = 2;
  }
  return GH_PLAYER_FRAME_OK;
}
