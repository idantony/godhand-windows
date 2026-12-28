#include "game_actor_motion_r701_em26_pair.h"
static const gh_enemy_entry *r701_em26_player_lender(const gh_player_frame_bindings *b)
{
  gh_enemy_ems_live live = {0};
  if (!b || !b->enemies || !b->grab_attacker || !b->grab_attacker_handle || b->grab_attacker_retired ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202)
    return NULL;
  const gh_enemy_entry *e = &live.enemy202->entry;
  if (gh_r301_em71_escape_tail_lender(e, b->work)) {
    const uint8_t *p = b->player->view.bytes;
    const gh_actor_motion *m = b->model ? b->model->motion_owner : NULL;
    if (half(p + 0x2f4) != 0xc01 || p[0x2f6] != 7 || p[0x2f7] || !m || !m->bound || !m->complete ||
        !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 || m->flags ||
        !m->original_call.complete || !m->original_call.release_previous ||
        m->original_call.model != b->model || m->original_call.work != b->work ||
        m->original_call.resource != e->resource.bytes || m->original_call.start_frame_bits ||
        m->original_call.blend_frames != 3 || m->original_call.flags ||
        m->original_call.motion_offset != w(e->resource.bytes + 0x101c) ||
        m->original_call.candidate_offset != w(e->resource.bytes + 0x1020) ||
        !gh_r701_em26_pair_parameters(&m->b, m->motion.offset, m->sequence_offset, 0, 3, 0))
      return NULL;
  }
  return live.model == &e->initialize.model.model && &e->object.view == b->grab_attacker &&
                 e->b.init == b->init && gh_r701_em26_pair_lender(e, b->work) &&
                 b->grab_resource.bytes == e->resource.bytes && b->grab_resource.size == e->resource.size &&
                 b->grab_resource.file_extent_known &&
                 b->grab_resource.file_extent == e->resource.file_extent
             ? e
             : NULL;
}
/*129A9C mode1 retains Gene's yaw, turns the lender by PI and
 *places the same authored X/Z local vector. No new target query. */
static gh_player_frame_status r701_em26_place_mode1(gh_game_player_frame *s, uint32_t lx, uint32_t lz)
{
  const gh_player_frame_bindings *b = &s->b;
  gh_title_player_view *player = &b->player->view;
  const gh_title_player_view *a = b->grab_attacker;
  if (!player->alias_f0 || !a || !a->alias_f0)
    return fail(s, 0x1299f0, GH_PLAYER_FRAME_ARGUMENT);
  float yaw = number(w(player->bytes + 0x104)), enemy_yaw, sn, cs;
  volatile float opposite = yaw + number(0x40490fdb);
  uint32_t pc = 0;
  if (!isfinite(yaw) || gh_id_angle_reference_001f7d48(opposite, &enemy_yaw) ||
      gh_sdk_rotation_sincos_reference_0030a5d0(enemy_yaw, &sn, &cs, GH_STATIC_BINARY32_REFERENCE, &pc))
    return fail(s, pc ? pc : 0x1f7d48, GH_PLAYER_FRAME_NUMERIC);
  sf(a->bytes + 0x104, enemy_yaw);
  const float basis[16] = {cs, 0, -sn, 0, 0, 1, 0, 0, sn, 0, cs, 0, 0, 0, 0, 1};
  volatile float x = number(lx) * number(w(a->bytes + 0x110)), z = number(lz) * number(w(a->bytes + 0x118));
  const float local[3] = {x, 0, z};
  float out[4];
  if (gh_scene_at_apply_world_001508d8(basis, local, out))
    return fail(s, 0x30a2b0, GH_PLAYER_FRAME_NUMERIC);
  for (unsigned k = 0; k < 3; k += 2) {
    volatile float next = number(w(a->alias_f0 + 4 * k)) + out[k];
    if (!isfinite(next))
      return fail(s, 0x1299f0, GH_PLAYER_FRAME_NUMERIC);
    sf(player->alias_f0 + 4 * k, next);
  }
  memset(player->bytes + 0x550, 0, 12);
  memset(a->bytes + 0x550, 0, 12);
  return GH_PLAYER_FRAME_OK;
}
/*Original41C650's eight cases, with resumable native callee boundaries. */
static gh_player_frame_status hurt_r701_em26_0011c988(gh_game_player_frame *s)
{
  enum {
    PREPARE = 1,
    PLACE,
    BIND,
    SCORE,
    CONFIG,
    FOLLOW,
    CAMERA,
    SAMPLE,
    EXIT,
    DRAIN,
    TIMER,
    DAMAGE,
    VIBRATE,
    ROTATE,
    TRANSLATE,
    DONE
  };
  const gh_player_frame_bindings *b = &s->b;
  const gh_enemy_entry *e = r701_em26_player_lender(b);
  uint8_t *p = b->player->view.bytes;
  const gh_title_player_view *a = b->grab_attacker;
  uint32_t pc = 0;
  if (!e || half(p + 0x2f4) != 0xc01 || p[0x2f7] || p[0x2f6] > 7)
    return fail(s, 0x11c988, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->hurt_phase) {
    s->hurt_sample_phase = p[0x2f6];
    s->hurt_phase = PREPARE;
  }
  const unsigned phase = s->hurt_sample_phase;
  if (s->hurt_phase == PREPARE) {
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, &b->player->view, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_CALLEE);
    b->init->enemies[0x53c] = 2;
    if (!phase) {
      if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
        return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
      const gh_player_frame_status st = drop_carried_prop_0012b928(s);
      if (st)
        return st;
    }
    s->hurt_phase = (phase & 1) ? FOLLOW : PLACE;
  }
  if (s->hurt_phase == PLACE) {
    gh_player_frame_status st = phase < 4 ? place_grab_001299f0(s, a, 0xbda85879u, 0x3a6bedfau)
                                          : r701_em26_place_mode1(s, phase == 4 ? 0x3de809d5u : 0xbdce3bcdu,
                                                                  phase == 4 ? 0x3f39a027u : 0x3eb0f27cu);
    if (st)
      return st;
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND) {
    const unsigned row = gh_r701_em26_pair_row(phase);
    if (!b->initialize_motion)
      return fail(s, 0x23a300, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request req = {.player = b->player,
                                          .work = b->work,
                                          .model = b->model,
                                          .resource = b->grab_resource.bytes,
                                          .resource_bytes = b->grab_resource.size,
                                          .rate = b->rate,
                                          .motion_offset = w(b->grab_resource.bytes + row),
                                          .sequence_candidate_offset = w(b->grab_resource.bytes + row + 4),
                                          .start_frame_bits =
                                              phase >= 4 && !(gh_r301_em71_pair_source(e, b->work) ||
                                                              gh_r301_em71_escape_tail_lender(e, b->work))
                                                  ? 0x3f800000u
                                                  : 0,
                                          /* On EM71 both 11CD84 and 11CE5C pass f13=F20=0 to 23A300. */
                                          .blend_frames = phase >= 4 ? 3u : 0,
                                          .release_previous_sequence = 1};
    const gh_player_init_status st = b->initialize_motion(b->motion_context, &req, &pc);
    if (st)
      return fail(s, pc ? pc : 0x23a300,
                  st == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_CALLEE);
    s->hurt_phase = !phase ? SCORE : CONFIG;
  }
  if (s->hurt_phase == SCORE) {
    const gh_player_frame_status st = damage_score_001fa280(s, 320);
    if (st)
      return st;
    s->hurt_phase = CONFIG;
  }
  if (s->hurt_phase == CONFIG) {
    if (phase < 4) {
      put(p + 0x15b0, 10);
      put(p + 0x15c0, 0x3f800000);
      sh(p + 0x56e, 15);
    }
    p[0x2f6] = (uint8_t)(phase + 1);
    s->hurt_phase = FOLLOW;
  }
  if (s->hurt_phase == FOLLOW) {
    if (phase < 2 || (phase < 4 && half(p + 0x56e))) {
      if (phase >= 2)
        sh(p + 0x56e, (uint16_t)(half(p + 0x56e) - 1));
      float xyz[3];
      memcpy(xyz, b->player->view.alias_f0, 12);
      for (unsigned k = 0; k < 3; k++) {
        volatile float next = xyz[k] + number(w(a->bytes + 0x550 + 4 * k));
        if (!isfinite(next))
          return fail(s, 0x11cb30, GH_PLAYER_FRAME_NUMERIC);
        xyz[k] = next;
      }
      memcpy(b->player->view.alias_f0, xyz, 12);
    }
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == CAMERA) {
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status st = b->grab_camera(b->motion_context, b->model, &pc);
    if (st)
      return fail(s, pc ? pc : 0x124ec0, st);
    if (phase == 4 || phase == 5)
      sh(p + 0x434, (uint16_t)(half(p + 0x434) | 8));
    s->hurt_phase = SAMPLE;
  }
  if (s->hurt_phase == SAMPLE) {
    if (!b->advance_motion)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request req = {.player = b->player,
                                          .model = b->model,
                                          .work = b->work,
                                          .resource = b->resource,
                                          .resource_bytes = b->resource_bytes,
                                          .rate = b->rate};
    const gh_player_frame_status st = b->advance_motion(b->motion_context, &req, &s->motion_ended, &pc);
    if (st)
      return fail(s, pc ? pc : 0x157c18, st);
    if (phase < 2 && s->motion_ended)
      ++p[0x2f6];
    s->hurt_phase = phase >= 4 && s->motion_ended ? EXIT : phase >= 2 && phase < 4 ? DRAIN : ROTATE;
  }
  if (s->hurt_phase == EXIT) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status st = b->damage_camera_exit(b->damage_context, b, &pc);
    if (st)
      return fail(s, pc ? pc : 0x124f60, st);
    memset(p + 0x2f4, 0, 4);
    s->hurt_phase = ROTATE;
  }
  if (s->hurt_phase == DRAIN) {
    uint8_t *h = b->init->heat;
    const float current = number(w(h + 4)), minimum = number(w(h + 8)), drain = number(w(p + 0x15c0));
    volatile float difference = current - drain;
    float next = difference;
    if (next < minimum)
      next = minimum;
    uint32_t rank;
    if (!isfinite(current) || !isfinite(minimum) || !isfinite(drain) || !heat_rank(h, next, &rank))
      return fail(s, 0x2a9ad0, GH_PLAYER_FRAME_NUMERIC);
    sf(h + 4, next);
    put(h + 0x14, rank);
    s->hurt_phase = TIMER;
  }
  if (s->hurt_phase == TIMER) {
    const uint32_t remaining = w(p + 0x15b0);
    if (remaining) {
      put(p + 0x15b0, remaining - 1);
      s->hurt_phase = VIBRATE;
    } else {
      put(p + 0x15b0, 10);
      s->hurt_phase = DAMAGE;
    }
  }
  if (s->hurt_phase == DAMAGE) {
    volatile float power = number(w(a->bytes + 0x76c)) * 2.0f;
    if (!isfinite(power) || power < 0 || power >= 2147483648.0f)
      return fail(s, 0x12c0f8, GH_PLAYER_FRAME_NUMERIC);
    int32_t damage = (int32_t)power;
    /*11CCEC uses CVT.W.S under the enclosing player frame's native
     *FE_TONEAREST scope. Keep its nearest-even conversion for this newly
     *admitted EM71 path; a plain C cast would truncate fractional scales. */
    if (gh_r301_em71_pair_source(e, b->work)) {
      const float rounded = nearbyintf(power);
      if (!isfinite(rounded) || rounded < 0 || rounded >= 2147483648.0f)
        return fail(s, 0x11ccec, GH_PLAYER_FRAME_NUMERIC);
      damage = (int32_t)rounded;
    }
    const gh_player_frame_status st = damage_hp_0012c0f8(s, damage);
    if (st)
      return st;
    if ((int16_t)half(p + 0x54a) < 1)
      sh(p + 0x54a, 1);
    s->hurt_phase = VIBRATE;
  }
  if (s->hurt_phase == VIBRATE) {
    const gh_player_frame_status st = hurt_vibration_0012c348(s, 4);
    if (st)
      return st;
    s->hurt_phase = ROTATE;
  }
  if (s->hurt_phase == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = TRANSLATE;
  }
  if (s->hurt_phase == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_UNSUPPORTED);
    s->hurt_phase = DONE;
  }
  return GH_PLAYER_FRAME_OK;
}
