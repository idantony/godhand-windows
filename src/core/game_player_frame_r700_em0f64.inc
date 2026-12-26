#include "game_actor_motion_r700_em0f64.h"
static const gh_enemy_entry *r700_em0f64_player_lender(const gh_player_frame_bindings *b)
{
  gh_enemy_ems_live live = {0};
  if (!b || !b->enemies || !b->grab_attacker || !b->grab_attacker_handle || b->grab_attacker_retired ||
      gh_enemy_ems_live_at(b->enemies, b->grab_attacker_handle, &live) || !live.enemy202 || live.devil)
    return NULL;
  const gh_enemy_entry *e = &live.enemy202->entry;
  return e->b.init == b->init && live.actor == &e->object && live.model == &e->initialize.model.model &&
                 &e->object.view == b->grab_attacker && e->handle == b->grab_attacker_handle &&
                 gh_r700_em0f64_lender(e, b->work) && b->grab_resource.bytes == e->resource.bytes &&
                 b->grab_resource.size == e->resource.size && b->grab_resource.file_extent_known &&
                 b->grab_resource.file_extent == e->resource.file_extent &&
                 b->grab_resource.source.owner == e->resource.source.owner &&
                 b->grab_resource.source.generation == e->resource.source.generation
             ? e
             : NULL;
}
/* Original1209A0 has only two phases. Every call boundary is resumed
 * after commit, including the initial50 damage and one-shot vibration. */
static gh_player_frame_status hurt_r700_em0f64_001209a0(gh_game_player_frame *s)
{
  enum {
    PREPARE = 1,
    DROP,
    DAMAGE,
    SCORE,
    PLACE,
    BIND,
    FOLLOW,
    CAMERA,
    SAMPLE,
    EXIT_CAMERA,
    ROTATE,
    TRANSLATE,
    VIBRATE
  };
  const gh_player_frame_bindings *b = &s->b;
  const gh_enemy_entry *e = r700_em0f64_player_lender(b);
  uint8_t *p = b->player->view.bytes;
  const gh_title_player_view *a = b->grab_attacker;
  uint32_t pc = 0;
  if (!e || half(p + 0x2f4) != 0x1a01 || p[0x2f6] > 1 || p[0x2f7])
    return fail(s, 0x1209a0, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->hurt_phase)
    s->hurt_phase = PREPARE;
  if (s->hurt_phase == PREPARE) {
    put(p + 0x54c, 0x40a00000);
    put(p + 0x250, w(p + 0x250) | 0x10000u);
    if (!b->solids || gh_collision_solid_set_enabled_001351d8(b->solids, &b->player->view, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_CALLEE);
    b->init->enemies[0x53c] = 2;
    s->hurt_phase = p[0x2f6] ? FOLLOW : DROP;
  }
  if (s->hurt_phase == DROP) {
    if (!b->auxiliary_bindings_known || b->aux_698 || w(p + 0x698))
      return fail(s, 0x12ac28, GH_PLAYER_FRAME_UNSUPPORTED);
    gh_player_frame_status st = drop_carried_prop_0012b928(s);
    if (st)
      return st;
    s->hurt_phase = DAMAGE;
  }
  if (s->hurt_phase == DAMAGE) {
    fenv_t env;
    if (feholdexcept(&env) || fesetround(FE_TONEAREST))
      return fail(s, 0x120a38, GH_PLAYER_FRAME_NUMERIC);
    volatile float power = number(w(a->bytes + 0x76c)) * 50.0f;
    if (!isfinite(power) || power < 0 || power >= 2147483648.0f) {
      (void)fesetenv(&env);
      return fail(s, 0x120a38, GH_PLAYER_FRAME_NUMERIC);
    }
    const int32_t debit = (int32_t)nearbyintf(power);
    if (fesetenv(&env))
      return fail(s, 0x120a3c, GH_PLAYER_FRAME_NUMERIC);
    gh_player_frame_status st = damage_hp_0012c0f8(s, debit);
    if (st)
      return st;
    s->hurt_phase = SCORE;
  }
  if (s->hurt_phase == SCORE) {
    gh_player_frame_status st = damage_score_001fa280(s, 320);
    if (st)
      return st;
    s->hurt_phase = PLACE;
  }
  if (s->hurt_phase == PLACE) {
    gh_player_frame_status st = place_grab_001299f0(s, a, 0x3d813a93, 0x3f8f8a09);
    if (st)
      return st;
    s->hurt_phase = BIND;
  }
  if (s->hurt_phase == BIND) {
    uint32_t target;
    if (!elf_word(b, 0x43a524, &target) || target != 0x23a57c || !b->initialize_motion)
      return fail(s, 0x23a300, GH_PLAYER_FRAME_UNSUPPORTED);
    const unsigned row = (int16_t)half(p + 0x54a) > 0 ? 0x1064 : 0x106c;
    const gh_player_motion_request request = {.player = b->player,
                                              .work = b->work,
                                              .model = b->model,
                                              .resource = e->resource.bytes,
                                              .resource_bytes = e->resource.size,
                                              .rate = b->rate,
                                              .motion_offset = w(e->resource.bytes + row),
                                              .sequence_candidate_offset = w(e->resource.bytes + row + 4),
                                              .release_previous_sequence = 1};
    gh_player_init_status st = b->initialize_motion(b->motion_context, &request, &pc);
    if (st)
      return fail(s, pc ? pc : 0x2a8578,
                  st == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED : GH_PLAYER_FRAME_CALLEE);
    put(p + 0x15b0, 1);
    sh(p + 0x56e, 15);
    p[0x2f6] = 1;
    s->hurt_phase = FOLLOW;
  }
  if (s->hurt_phase == FOLLOW) {
    unsigned remaining = half(p + 0x56e);
    if (remaining) {
      float xyz[3];
      memcpy(xyz, b->player->view.alias_f0, 12);
      for (unsigned i = 0; i < 3; i++) {
        volatile float next = xyz[i] + number(w(a->bytes + 0x550 + 4 * i));
        if (!isfinite(next))
          return fail(s, 0x120b04, GH_PLAYER_FRAME_NUMERIC);
        xyz[i] = next;
      }
      sh(p + 0x56e, remaining - 1);
      memcpy(b->player->view.alias_f0, xyz, 12);
    }
    s->hurt_phase = CAMERA;
  }
  if (s->hurt_phase == CAMERA) {
    if (!b->grab_camera)
      return fail(s, 0x124ec0, GH_PLAYER_FRAME_UNSUPPORTED);
    gh_player_frame_status st = b->grab_camera(b->motion_context, b->model, &pc);
    if (st)
      return fail(s, pc ? pc : 0x124ec0, st);
    s->hurt_phase = SAMPLE;
  }
  if (s->hurt_phase == SAMPLE) {
    if (!b->advance_motion)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_motion_request request = {.player = b->player,
                                              .work = b->work,
                                              .model = b->model,
                                              .resource = b->resource,
                                              .resource_bytes = b->resource_bytes,
                                              .rate = b->rate};
    gh_player_frame_status st = b->advance_motion(b->motion_context, &request, &s->motion_ended, &pc);
    if (st)
      return fail(s, pc ? pc : 0x157c18, st);
    s->hurt_phase = ROTATE;
    if (s->motion_ended) {
      if ((int16_t)half(p + 0x54a) > 0)
        s->hurt_phase = EXIT_CAMERA;
      else
        b->work->flags |= 8u;
    }
  }
  if (s->hurt_phase == EXIT_CAMERA) {
    if (!b->damage_camera_exit)
      return fail(s, 0x124f60, GH_PLAYER_FRAME_UNSUPPORTED);
    gh_player_frame_status st = b->damage_camera_exit(b->damage_context, b, &pc);
    if (st)
      return fail(s, pc ? pc : 0x124f60, st);
    put(p + 0x2f4, 0);
    s->hurt_phase = ROTATE;
  }
  if (s->hurt_phase == ROTATE) {
    if (gh_player_root_rotation_0014f9f0(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f9f0, GH_PLAYER_FRAME_CALLEE);
    s->hurt_phase = TRANSLATE;
  }
  if (s->hurt_phase == TRANSLATE) {
    if (gh_player_root_translation_0014f928(&b->player->view, b->work, GH_STATIC_BINARY32_REFERENCE, &pc))
      return fail(s, pc ? pc : 0x14f928, GH_PLAYER_FRAME_CALLEE);
    if (!(half(p + 0x3ac) & 1u) || !w(p + 0x15b0))
      return GH_PLAYER_FRAME_OK;
    s->hurt_phase = VIBRATE;
  }
  if (s->hurt_phase == VIBRATE) {
    gh_player_frame_status st = hurt_vibration_0012c348(s, 2);
    if (st)
      return st;
    put(p + 0x15b0, 0);
    return GH_PLAYER_FRAME_OK;
  }
  return fail(s, 0x1209a0, GH_PLAYER_FRAME_UNSUPPORTED);
}
