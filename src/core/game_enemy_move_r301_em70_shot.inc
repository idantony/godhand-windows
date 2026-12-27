#include "game_om_r301_em70_projectile.h"
#include "game_enemy_r301_em70_shot.h"
int gh_enemy_r301_em70_shot_source(const gh_enemy_entry *e)
{
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return m && m->motion_owner && s && s->enemy && s->runtime.entry == e && e == &s->enemy->entry &&
         s->runtime.motion == m->motion_owner && gh_r301_em70_dash3f_resource(&m->motion_owner->b) &&
         e->request.entry_number <= 4 && word(m->root.bytes + 0x564) >= 0x270 &&
         word(m->root.bytes + 0x564) <= 0x274 && s->pending_ai_pc == 0x22b9e0 &&
         s->substate67_stage == 238 && half(m->root.bytes + 0x2f4) == 0x3800 && m->root.bytes[0x2f6] <= 5 &&
         gh_r603_attack_parameters(&m->motion_owner->b, m->motion_owner->motion.offset,
                                   m->motion_owner->sequence_offset, m->motion_owner->start_frame_bits,
                                   m->motion_owner->blend_frames, m->motion_owner->flags) &&
         completed_registered_motion_call(s, 0, 3, 2u * m->root.bytes[0x17c3]) &&
         (half(m->root.bytes + 0x3ac) & 1u) && number(word(m->root.bytes + 0x600)) <= 0 &&
         positive_hp(m->root.bytes);
}
int gh_enemy_r301_em70_shot_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return m && m->motion_owner && s && q && s->enemy && s->runtime.entry == e && e == &s->enemy->entry &&
         s->runtime.motion == m->motion_owner && gh_r301_em70_dash3f_resource(&m->motion_owner->b) &&
         e->request.entry_number <= 4 && word(m->root.bytes + 0x564) >= 0x270 &&
         word(m->root.bytes + 0x564) <= 0x274 && s->pending_ai_pc == 0x22b9e0 &&
         s->substate67_stage == 239 && s->r301_shot_stage == 4 && s->projectile_create[0].complete &&
         q == &s->reaction_sound && q->model == m && q->actor == &e->object.view && q->bank == 1 &&
         q->program == 0x22 && !q->other_actor && !q->part && !q->argument7 && !q->argument8 &&
         !q->sequence_owner && !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
static gh_actor_motion_status r301_em70_shot(gh_enemy202_move *s)
{
  gh_om_factory *f = s->projectile_factory;
  gh_enemy_entry *e = s->runtime.entry;
  if (!f)
    return stop(s, 0x26bef0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_om_object *o = NULL;
  uint32_t pc = 0;
  if (!s->r301_shot_stage) {
    gh_scene_placement_status z = gh_om_factory_create_r301_em70_3be(f, &s->projectile_create[0], e, &o);
    if (z)
      return stop(s, f->frontier ? f->frontier : 0x30fa98, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!o) {
      s->r301_shot_stage = 4;
      return GH_ACTOR_MOTION_OK;
    }
    s->r301_shot_stage = 1;
  }
  o = s->projectile_create[0].object;
  if (!o)
    return stop(s, 0x30fa98, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->r301_shot_stage == 1) {
    const unsigned heat = heat_category(s);
    const gh_actor_part *part = NULL;
    gh_actor_model *m = &e->initialize.model.model;
    if (!heat || heat > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    if (m->part_count > 4) {
      if (gh_actor_model_part_at(m, 4, &part) || !part || !part->alias_f0)
        return stop(s, 0x26c46c, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(s->r301_shot_origin, part->alias_f0, 12);
    } else {
      const float local[3] = {0, 1.3f, 1.2f};
      float world[4], matrix[16];
      memcpy(matrix, m->root.bytes + 0x80, 64);
      if (gh_scene_at_apply_world_001508d8(matrix, local, world))
        return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
      memcpy(s->r301_shot_origin, world, 12);
    }
    float sn, cs;
    if (gh_sdk_rotation_sincos_reference_0030a5d0(number(word(m->root.bytes + 0x104)), &sn, &cs,
                                                  GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x26c4e8, GH_ACTOR_MOTION_CALLEE);
    const float speed = heat == 5 ? 1.0f : .8f;
    s->r301_shot_velocity[0] = mul(sn, speed);
    s->r301_shot_velocity[1] = 0;
    s->r301_shot_velocity[2] = mul(cs, speed);
    if (fesetenv(&env))
      return stop(s, 0x26c4e8, GH_ACTOR_MOTION_CALLEE);
    for (unsigned i = 0; i < 3; i++)
      if (!isfinite(s->r301_shot_origin[i]) || !isfinite(s->r301_shot_velocity[i]))
        return stop(s, 0x26c4ec, GH_ACTOR_MOTION_UNSUPPORTED);
    s->r301_shot_heat = (uint8_t)heat;
    s->r301_shot_stage = 2;
  }
  if (s->r301_shot_stage == 2) {
    gh_scene_placement_status z = gh_om_factory_initialize_runtime_3be(f, o);
    if (z)
      return stop(s, f->frontier ? f->frontier : 0x1b90d0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->r301_shot_stage = 3;
  }
  if (s->r301_shot_stage == 3) {
    gh_om3be_state *state = (gh_om3be_state *)o->initialization;
    gh_scene_placement_status z = gh_om3be_launch_r301_em70_001bb548(
        state, e, s->r301_shot_origin, s->r301_shot_velocity, s->r301_shot_heat, &s->impact_bindings);
    if (z)
      return stop(s, state->common.frontier ? state->common.frontier : 0x1bb8ac,
                  GH_ACTOR_MOTION_UNSUPPORTED);
    s->r301_shot_stage = 4;
  }
  return GH_ACTOR_MOTION_OK;
}
