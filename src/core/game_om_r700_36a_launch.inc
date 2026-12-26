#include "game_om_r700_36a_launch.h"
#include "game_enemy_move.h"
#include "game_actor_motion_late_take.h"
#include "sdk_rotation_trig.h"
/* Original26BBD0 and1D0140. No MT draw occurs in this launcher. */
static int r700_36a_launch_source(const gh_enemy_entry *e)
{
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  const gh_actor_motion *a = m ? m->motion_owner : NULL;
  const gh_late_boss *b = m ? gh_late_take_profile(m) : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!b || b->dependency != 0x276 || !a || !s || s->runtime.entry != e || s->runtime.motion != a ||
      s->pending_ai_pc != 0x22bd10 || s->substate67_stage != 224 || !e->published || !e->handle ||
      !gh_enemy_entry_model_has_registered_resource(m) || !a->bound || !a->complete || !a->sequence_valid ||
      a->start_frame_bits || a->blend_frames != 3 || a->flags ||
      !gh_actor_motion_matches_enemy_call(e, a, 0, 1, 0))
    return 0;
  const uint8_t *p = e->object.view.bytes, *r = e->resource.bytes;
  return m->root.bytes == p && half(p + 0x2f4) == 0x3900 && p[0x2f6] == 2 && p[0x2f7] <= 1 && !p[0x17c3] &&
         a->motion.offset == word(r + 0x233c) &&
         (a->sequence_offset == word(r + 0x2340) || a->sequence_offset == word(r + 0x2344));
}
gh_actor_motion_status gh_om_r700_native36a_0026bbd0(gh_om_r202_dagger_call *c, gh_om_factory *factory,
                                                     gh_enemy_entry *source, uint32_t *pc)
{
  if (!pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  *pc = 0;
  if (!c || !factory || !source || !r700_36a_launch_source(source) || !c->object || c->stage < 1 ||
      c->stage > 5)
    return r202_dagger_stop(pc, 0x26bbd0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_om_object *o = c->object;
  void *same = NULL;
  gh_actor_model *model = NULL;
  /* Runtime objects finish registration at stage 4. Their initializer
  * completes separately. Stage 7 belongs to placed scene objects. */
  if (!gh_om_r700_36a_resource(o) || o->stage != 4 || !o->initialization || o->initialization->stage != 6 ||
      !o->registered || !o->acquired ||
      gh_room_object_lookup(factory->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, factory, &same) ||
      same != o || factory->bindings.work != source->b.work || !factory->bindings.initializer ||
      factory->bindings.initializer->init != source->b.init ||
      gh_om_factory_model_at(factory, o->handle, &model) || model != &o->initialization->model ||
      !model->ready || !model->parts_ready || !model->part_count || model->external_owner ||
      model->external_parent || !o->view.alias_f0)
    return r202_dagger_stop(pc, 0x1d0140, GH_ACTOR_MOTION_UNSUPPORTED);
  if (c->stage > 1 && (c->factory != factory || c->source != source || c->source_handle != source->handle))
    return r202_dagger_stop(pc, 0x26bbd0, GH_ACTOR_MOTION_BUSY);
  if (c->complete)
    return c->stage == 5 ? GH_ACTOR_MOTION_OK : r202_dagger_stop(pc, 0x26bbd0, GH_ACTOR_MOTION_BUSY);
  uint8_t *p = o->view.bytes, *a = source->object.view.bytes;
  if (c->stage == 1) {
    const gh_actor_part *node = NULL;
    if (gh_actor_model_part_at(&source->initialize.model.model, 8, &node) || !node || !node->bytes ||
        source->initialize.model.model.part_count <= 8 || word(p + 0x600) || model->parts[0].parent != -1 ||
        !model->parts[0].parent_is_model)
      return r202_dagger_stop(pc, 0x26bc14, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned count = a[0x1869];
    if ((int8_t)count < 1 || (int8_t)count > 4)
      return r202_dagger_stop(pc, 0x26bc24, GH_ACTOR_MOTION_UNSUPPORTED);
    static const uint32_t positions[4][3] = {{0xbee1a36e, 0x3df79a6b, 0x3df62b6b},
                                             {0xbee1a36e, 0xbdf6c8b4, 0x3df79a6b},
                                             {0xbee1a36e, 0xbdf7ced9, 0xbdf5c28f},
                                             {0xbee1a36e, 0x3df5f6fd, 0xbdf7ced9}};
    float local[3], matrix[16], sine, cosine;
    memcpy(local, positions[count == 4 ? 0 : count], 12);
    memcpy(matrix, node->bytes + 0x80, 64);
    if (gh_scene_at_apply_world_001508d8(matrix, local, c->origin))
      return r202_dagger_stop(pc, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (gh_sdk_rotation_sincos_reference_0030a5d0(value(a + 0x104), &sine, &cosine,
                                                  GH_STATIC_BINARY32_REFERENCE, pc))
      return r202_dagger_stop(pc, *pc ? *pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
    const float yaw[16] = {cosine, 0, -sine, 0, 0, 1, 0, 0, sine, 0, cosine, 0, 0, 0, 0, 1};
    const float forward[3] = {0, 0, 0.1f};
    if (gh_scene_at_apply_world_001508d8(yaw, forward, c->velocity))
      return r202_dagger_stop(pc, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
    c->factory = factory;
    c->source = source;
    c->source_handle = source->handle;
    c->part = count;
    c->stage = 2;
  }
  if (c->stage == 2) {
    if (a[0x1869] != c->part)
      return r202_dagger_stop(pc, 0x26bd00, GH_ACTOR_MOTION_BUSY);
    a[0x1869] = (uint8_t)(c->part - 1u);
    memcpy(o->view.alias_f0, c->origin, 12);
    memcpy(p + 0x490, c->origin, 12);
    put_float(p + 0x24c, 1);
    put(p + 0x250, word(p + 0x250) & ~0x10u);
    put(p + 0x600, 0);
    put(p + 0x630, 0);
    memset(model->parts[0].bytes + 0x100, 0, 12);
    c->stage = 3;
  }
  if (c->stage == 3) {
    if (gh_actor_model_update_hierarchy_00149eb8(model, GH_STATIC_BINARY32_REFERENCE))
      return r202_dagger_stop(pc, model->frontier ? model->frontier : 0x149eb8,
                              GH_ACTOR_MOTION_UNSUPPORTED);
    c->stage = 4;
  }
  if (c->stage == 4) {
    ((gh_om382_state *)o->initialization)->r700_36a_launcher = source->handle;
    put(p + 0x670, source->handle);
    memcpy(p + 0x640, c->velocity, 12);
    p[0x2f4] = 0;
    p[0x2f5] = 0x11;
    p[0x2f6] = p[0x2f7] = 0;
    c->stage = 5;
    c->complete = 1;
  }
  return GH_ACTOR_MOTION_OK;
}
