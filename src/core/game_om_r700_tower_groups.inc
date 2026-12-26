#include "game_scene_dynamic.h"
#include "../assets/elf_file_span.h"
/* OL0E's four original420FA8 groups and1733B0 fragments. The raw
 * +50 target pointer is represented by the same typed model part index,
 * as in the existing fragment_tick_records backend. */
static gh_object_step_status om_break_room_object_001b7908(gh_om_frame_state *, const gh_boot_work *,
                                                           uint32_t *);
static gh_object_step_status r700_tower_group(gh_om_frame_state *s, unsigned group, unsigned mode,
                                              uint32_t *f)
{
  gh_om_init_state *c = common(s);
  gh_actor_model *m = &c->model;
  uint8_t *p = s->object->view.bytes;
  uint32_t pc = 0;
  const uint8_t *ranges = gh_elf_file_span(c->bindings->elf, c->bindings->elf_bytes, 0x420fa8, 8);
  if (!ranges || group >= 4 || mode < 2 || mode > 3 || !s->runtime.fragment_atan_coeff ||
      !s->runtime.init || s->runtime.init->random.index > 624 || m->part_count != p[0x2b4])
    return fail(s, 0x1736a8, f, GH_OBJSTEP_ARGUMENT);
  const unsigned first = ranges[group * 2], count = ranges[group * 2 + 1];
  if (first + count > 20 || first + count > m->part_count)
    return fail(s, 0x1737f0, f, GH_OBJSTEP_ARGUMENT);
  const uint32_t mask = 0x80000000u >> group;
  /* A completed group is a retained receipt when a later callback suspends. */
  if (word(p + 0xd90) & mask)
    return GH_OBJSTEP_OK;
  if (group == 0) {
    if (c->hitarea_created && gh_hitarea_object_set_active_001fd668(&c->hitarea, 0, &pc))
      return fail(s, pc ? pc : 0x1fd668, f, GH_OBJSTEP_CALLEE);
  } else if (group == 1 && word(p + 0x604))
    return fail(s, 0x1fd668, f, GH_OBJSTEP_UNSUPPORTED);
  for (unsigned i = 0; i < m->script.mesh_count; i++) {
    const gh_actor_node_packets *packet;
    if (gh_actor_model_packet_at(m, i, &packet))
      return fail(s, 0x14b6f8, f, GH_OBJSTEP_CALLEE);
    uint8_t *node = packet->node;
    uint32_t flags = word(node + 0x380);
    if (node[0x40c] == group)
      put(node + 0x380, flags | 0x2001u);
    if (node[0x40c] == (group | 0x40u))
      put(node + 0x380, (flags & ~1u) | 0x2000u);
  }
  put(p + 0x250, word(p + 0x250) | 0x10000u);
  gh_game_mt random = s->runtime.init->random;
  for (unsigned part = first; part < first + count; part++) {
    float velocity[3], spin[3];
    /*1733B0 adds three velocity draws (Y unsigned), then three spin
   * draws to the original5C0*.02 spin supplied by1736A8. */
    for (unsigned axis = 0; axis < 3; axis++)
      velocity[axis] = mul(fragment_random(&random, axis == 1), 0.05f);
    for (unsigned axis = 0; axis < 3; axis++)
      spin[axis] = add(mul(number(p + 0x5c0 + axis * 4), 0.02f), mul(fragment_random(&random, 0), 0.08f));
    gh_object_step_status status = om_break_seed_part(s, m, part, velocity, spin, 1, f);
    if (status)
      return status;
    put(p + 0x610 + part * 0x60 + 0x4c, 0x3f800000u);
  }
  s->runtime.init->random = random;
  put(p + 0xd90, word(p + 0xd90) | mask);
  return GH_OBJSTEP_OK;
}

static gh_object_step_status r700_tower_break_groups(gh_om_frame_state *s, uint32_t *f)
{
  gh_ol0e_state *tower = (gh_ol0e_state *)s->object->initialization;
  gh_om_init_state *c = common(s);
  gh_actor_model *m = &c->model;
  uint8_t *p = s->object->view.bytes;
  uint32_t pc = 0;
  const uint8_t *ranges = gh_elf_file_span(c->bindings->elf, c->bindings->elf_bytes, 0x420fa8, 8);
  if (!ranges || !s->runtime.fragment_atan_coeff || !s->runtime.init ||
      gh_ol0e_registered_owner(m, NULL) != s->object || m->part_count != p[0x2b4] || m->part_count < 20)
    return fail(s, 0x172850, f, GH_OBJSTEP_ARGUMENT);
  if (!p[0x2f5]) {
    if (s->om35d_activation_stage == 4) {
      const int group = (int8_t)p[0xd9a];
      if (group < 0 || group > 3)
        return fail(s, 0x173638, f, GH_OBJSTEP_ARGUMENT);
      if (!group) {
        gh_object_step_status e = r700_tower_group(s, 0, 2, f);
        if (e)
          return e;
      }
      /*173638 independently disables the group's receiving area. */
      if (!group) {
        if (c->hitarea_created && gh_hitarea_object_set_active_001fd668(&c->hitarea, 0, &pc))
          return fail(s, pc ? pc : 0x1fd668, f, GH_OBJSTEP_CALLEE);
      } else if (group == 1 && word(p + 0x604))
        return fail(s, 0x1fd668, f, GH_OBJSTEP_UNSUPPORTED);
      put(p + 0xd90, word(p + 0xd90) | (0x80000000u >> (unsigned)group));
      /*172950 examines the original single top group, not a model-count loop. */
      if (!(word(p + 0xd90) & 0x80000000u)) {
        p[0x2f4] = p[0x2f5] = p[0x2f6] = p[0x2f7] = 0;
        return GH_OBJSTEP_OK;
      }
      s->special_phase = 3;
      s->om35d_activation_stage = 5;
    }
    if (s->om35d_activation_stage == 5) {
      gh_object_step_status e = om_break_room_object_001b7908(s, s->factory->bindings.work, f);
      if (e)
        return e;
      s->om35d_activation_stage = 6;
    }
    if (s->om35d_activation_stage == 6) {
      if (tower->box) {
        gh_scene_dynamic_box_view view;
        if (!c->bindings->dynamic ||
            gh_scene_dynamic_box_view_at(c->bindings->dynamic, tower->box, &view) ||
            view.actor != &s->object->view || view.matrix != p + 0x80 ||
            gh_scene_dynamic_box_abort(c->bindings->dynamic, tower->box))
          return fail(s, 0x12ec58, f, GH_OBJSTEP_CALLEE);
      }
      if (word(p + 0xda8))
        return fail(s, 0x12ec58, f, GH_OBJSTEP_ARGUMENT);
      gh_game_mt random = s->runtime.init->random;
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&random, &draw))
        return fail(s, 0x31cfe0, f, GH_OBJSTEP_CALLEE);
      s->ol21.delta[0] = (draw & 1u) ? 0.04f : -0.04f;
      s->ol21.delta[1] = mul(fragment_random(&random, 0), 0.01f);
      s->ol21.delta[2] = mul(fragment_random(&random, 0), 0.02f);
      s->runtime.init->random = random;
      s->om35d_activation_stage = 7;
    }
    if (s->om35d_activation_stage == 7) {
      /*172A5C's top-cap arm is masked by the top break bit set above.
    *172BF0 always detaches group1's first part with gravity-.016. */
      const unsigned cap = ranges[2];
      const float velocity[3] = {0, 0, 0};
      gh_object_step_status e = om_break_seed_part(s, m, cap, velocity, s->ol21.delta, 0, f);
      if (e)
        return e;
      uint8_t *record = p + 0x610 + cap * 0x60;
      put(record + 0x58, 0xbc83126fu);
      put(record + 0x4c, 0x3f800000u);
      s->om35d_activation_stage = 8;
    }
    if (s->om35d_activation_stage == 8) {
      /* The optional positioned effect is not an integer actor effect. */
      if (word(p + 0x5ec))
        return fail(s, 0x306838, f, GH_OBJSTEP_UNSUPPORTED);
      if (!s->runtime.break_sound)
        return fail(s, 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
      s->break_sound =
          (gh_motion_sound_request){.model = m, .actor = &s->object->view, .bank = 2, .program = 4};
      if (tower->pending_frame && tower->pending_frame != s)
        return fail(s, 0x2cba48, f, GH_OBJSTEP_ARGUMENT);
      uint32_t handle = 0;
      tower->pending_frame = s;
      const gh_actor_motion_status e =
          s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, &pc);
      tower->pending_frame = NULL;
      if (e)
        return fail(s, pc ? pc : 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
      s->om35d_activation_stage = 9;
    }
    if (s->om35d_activation_stage == 9) {
      if (word(p + 0x604))
        return fail(s, 0x1fd668, f, GH_OBJSTEP_UNSUPPORTED);
      put(p + 0x5c0, 0);
      put(p + 0x5c4, 0x41400000u);
      put(p + 0x5c8, 0);
      sh(p + 0xd94, 33);
      p[0x2f5] = 1;
      p[0x2f6] = p[0x2f7] = 0;
      s->om35d_activation_stage = 10;
    }
  }
  if (p[0x2f5] == 1) {
    const unsigned cap = ranges[2];
    uint8_t *record = p + 0x610 + cap * 0x60;
    sh(p + 0xd94, (uint16_t)(half(p + 0xd94) - 1u));
    /*172DF4 compares the cap's translated Y against captured root D9C. */
    if (number(record + 4) < number(p + 0xd9c)) {
      const float bounce = mul(number(record + 0x24), -0.5f);
      memcpy(record + 0x24, &bounce, 4);
      const float spin = number(record + 0x30) > 0 ? 0.06f : -0.06f;
      memcpy(record + 0x30, &spin, 4);
      p[0x2f5] = 2;
      p[0x2f6] = p[0x2f7] = 0;
    }
    return GH_OBJSTEP_OK;
  }
  if (p[0x2f5] == 3) {
    if (!(word(p + 0xd90) & 0x80000000u)) {
      gh_object_step_status e = r700_tower_group(s, 0, 2, f);
      if (e)
        return e;
    }
    /*173088 publishes parent-world * each original local matrix. */
    float world[11][16];
    const unsigned first = ranges[6], count = ranges[7], cap = ranges[2];
    if (count > 11 || first + count > m->part_count)
      return fail(s, 0x173084, f, GH_OBJSTEP_ARGUMENT);
    float parent[16];
    memcpy(parent, m->parts[cap].bytes + 0x80, 64);
    for (unsigned i = 0; i < count; i++) {
      float local[16];
      memcpy(local, m->parts[first + i].bytes, 64);
      if (gh_actor_matrix_product_00147548(parent, local, world[i], GH_STATIC_BINARY32_REFERENCE, &pc))
        return fail(s, pc ? pc : 0x147548, f, GH_OBJSTEP_CALLEE);
    }
    for (unsigned i = 0; i < count; i++)
      memcpy(m->parts[first + i].bytes + 0x80, world[i], 64);
    gh_object_step_status e = r700_tower_group(s, 1, 3, f);
    if (e)
      return e;
    sh(p + 0xd94, 25);
    p[0x2f5] = 4;
    p[0x2f6] = p[0x2f7] = 0;
    return GH_OBJSTEP_OK;
  }
  return GH_OBJSTEP_OK;
}

static gh_object_step_status r700_tower_fragments_tick(gh_om_frame_state *s, uint32_t *f)
{
  gh_om_init_state *c = common(s);
  int active = 0;
  for (unsigned i = 0; i < 20; i++)
    active |= s->object->view.bytes[0x610 + i * 0x60 + 0x54] == 1;
  if (!active)
    return GH_OBJSTEP_OK;
  if (!c || gh_ol0e_registered_owner(&c->model, NULL) != s->object || !s->runtime_bound ||
      !s->runtime.init || s->runtime.init != c->bindings->init)
    return fail(s, 0x292f50, f, GH_OBJSTEP_ARGUMENT);
  return fragment_tick_records(s, s->factory->bindings.work, &c->model, s->object->view.bytes + 0x610, 0,
                               20, f);
}
