#include "game_actor_motion_step.h"
/* Original EMA5 289958..289BB4; only shared numeric/geometry primitives. */
enum {
  EMA5_SAMPLE = 1,
  EMA5_HIERARCHY,
  EMA5_SOLVE,
  EMA5_FINISH,
  EMA5_DISABLE_SOLIDS,
  EMA5_SHADOW,
  EMA5_CREATE_HITAREA,
  EMA5_ADD_HIT_SPHERES,
  EMA5_CREATE_SOLID,
  EMA5_ADD_SOLID_SPHERE,
  EMA5_RANDOM_TIMER
};
static gh_actor_model_status ema5_pose_stop(gh_enemy2a2_pose *s, uint32_t frontier,
                                            gh_actor_model_status status)
{
  s->frontier = frontier;
  return status;
}

static int ema5_same_pose_bindings(const gh_enemy2a2_pose_bindings *a, const gh_enemy2a2_pose_bindings *b)
{
  return a->rate == b->rate && a->actors == b->actors && a->atan_coeff == b->atan_coeff &&
         a->init == b->init && a->shapes.pairs == b->shapes.pairs && a->shapes.math == b->shapes.math &&
         a->shapes.policy == b->shapes.policy && a->solids == b->solids && a->solid_heap == b->solid_heap;
}

static gh_actor_model_status ema5_pose_continue_00289958(gh_enemy2a2_pose *s, gh_enemy2a2_init *prefix,
                                                         const gh_enemy2a2_pose_bindings *b)
{
  if (!s || !prefix || !prefix->root || !prefix->motion.complete || prefix->frontier != 0x157c18 || !b ||
      !b->rate || !b->actors || !b->atan_coeff || !b->init || !b->shapes.pairs || !b->shapes.math ||
      !b->solids || !b->solid_heap)
    return GH_ACTOR_MODEL_ARGUMENT;
  gh_title_player_view *actor = prefix->root;
  gh_actor_model *model = &prefix->model.model;
  if (!actor->alias_f0 || model->root.bytes != actor->bytes || prefix->motion.b.model != model ||
      prefix->bindings.random != &b->init->random)
    return GH_ACTOR_MODEL_ARGUMENT;
  if (s->stage && (s->prefix != prefix || !ema5_same_pose_bindings(&s->bindings, b)))
    return GH_ACTOR_MODEL_BUSY;
  if (!s->stage) {
    s->prefix = prefix;
    s->bindings = *b;
    s->stage = EMA5_SAMPLE;
  }
  s->frontier = 0;
  uint32_t frontier = 0;
  const gh_static_transform_policy policy = prefix->bindings.policy;
  uint8_t *bytes = actor->bytes;
  if (s->stage == EMA5_SAMPLE) {
    int ended;
    gh_actor_motion_status status =
        gh_actor_motion_step_00157c18(&prefix->motion, *b->rate, policy, &ended, &frontier);
    if (status)
      return ema5_pose_stop(s, frontier ? frontier : 0x157c18, GH_ACTOR_MODEL_UNSUPPORTED);
    s->stage = EMA5_HIERARCHY;
  }
  if (s->stage == EMA5_HIERARCHY) {
    gh_actor_model_status status = gh_actor_model_update_hierarchy_00149eb8(model, policy);
    if (status)
      return ema5_pose_stop(s, model->frontier ? model->frontier : 0x149eb8, status);
    s->stage = EMA5_SOLVE;
  }
  if (s->stage == EMA5_SOLVE) {
    gh_motion_solve_bindings solve = {.model = model,
                                      .work = prefix->bindings.work,
                                      .actors = b->actors,
                                      .ik_globals = prefix->bindings.ik,
                                      .atan_coeff = b->atan_coeff};
    if (gh_actor_motion_solve_00152a20(&s->solve, &solve, policy, &frontier))
      return ema5_pose_stop(s, frontier ? frontier : 0x152a20, GH_ACTOR_MODEL_UNSUPPORTED);
    s->stage = EMA5_FINISH;
  }
  if (s->stage == EMA5_FINISH) {
    gh_actor_model_status status = gh_actor_finish_model_resume_0014a038(&s->finish, model, policy);
    if (status)
      return ema5_pose_stop(s, model->frontier ? model->frontier : 0x14a038, status);
    s->stage = EMA5_DISABLE_SOLIDS;
  }
  if (s->stage == EMA5_DISABLE_SOLIDS) {
    if (gh_collision_solid_set_enabled_001351d8(b->solids, actor, 0, &frontier))
      return ema5_pose_stop(s, frontier ? frontier : 0x1351d8, GH_ACTOR_MODEL_UNSUPPORTED);
    memcpy(bytes + 0x1590, actor->alias_f0, 12);
    bytes[0x140] = 4;
    s->stage = EMA5_SHADOW;
  }
  if (s->stage == EMA5_SHADOW) {
    if (gh_game_actor_shadow_initialize_0014ef50(&s->shadow, actor, 0x690, 0x3c3f68))
      return ema5_pose_stop(s, 0x14ef50, GH_ACTOR_MODEL_UNSUPPORTED);
    s->stage = EMA5_CREATE_HITAREA;
  }
  if (s->stage == EMA5_CREATE_HITAREA) {
    int nonnull;
    if (gh_hitarea_object_create_001fe218(b->init, actor, 1, &s->hitarea, &nonnull, &frontier))
      return ema5_pose_stop(s, frontier ? frontier : 0x1fe218, GH_ACTOR_MODEL_UNSUPPORTED);
    s->hitarea_created = 1;
    put(bytes + 0x670, 0); /* Original pointer is the typed B-unit view. */
    s->stage = EMA5_ADD_HIT_SPHERES;
  }
  if (s->stage == EMA5_ADD_HIT_SPHERES) {
    static const unsigned bone[] = {1, 3, 19, 23};
    const uint32_t zero[] = {0, 0, 0};
    for (; s->hit_cursor < 4; s->hit_cursor++) {
      unsigned i = s->hit_cursor;
      const gh_actor_part *part;
      if (gh_actor_model_part_at(model, bone[i], &part))
        return ema5_pose_stop(s, 0x1fdaf0, GH_ACTOR_MODEL_UNSUPPORTED);
      if (gh_hitarea_add_sphere_001fdaf0(&s->hitarea, &b->shapes, part->bytes + 0x80, zero, 0x3e800000,
                                         &s->hit_indices[i], &frontier))
        return ema5_pose_stop(s, frontier ? frontier : 0x1fdaf0, GH_ACTOR_MODEL_UNSUPPORTED);
      put(bytes + 0x674 + i * 4, (uint32_t)s->hit_indices[i]);
    }
    s->stage = EMA5_CREATE_SOLID;
  }
  if (s->stage == EMA5_CREATE_SOLID) {
    if (gh_collision_solid_create_unit_001346f8(b->solids, b->solid_heap, actor, 5, 0x3e4ccccd, &s->unit,
                                                &frontier))
      return ema5_pose_stop(s, frontier ? frontier : 0x1346f8, GH_ACTOR_MODEL_UNSUPPORTED);
    s->stage = EMA5_ADD_SOLID_SPHERE;
  }
  if (s->stage == EMA5_ADD_SOLID_SPHERE) {
    const uint32_t local[] = {0, 0x3f000000, 0};
    if (gh_collision_solid_create_sphere_00134880(b->solids, actor, bytes + 0x80, local, 0x3f000000,
                                                  &s->sphere, &frontier))
      return ema5_pose_stop(s, frontier ? frontier : 0x134880, GH_ACTOR_MODEL_UNSUPPORTED);
    put(bytes + 0x15a8, 0);
    put(bytes + 0x15a4, 0x3ca3d70a); /* Delay slot of JAL 31D000. */
    s->stage = EMA5_RANDOM_TIMER;
  }
  return ema5_pose_stop(s, 0x31d000, GH_ACTOR_MODEL_UNSUPPORTED);
}

gh_player_nodes_status gh_enemy_ema5_node_names_from_elf(gh_enemy2a2_node_names *out, const void *raw,
                                                         size_t extent)
{
  if (!out || !raw || out->initialized)
    return GH_PLAYER_NODES_ARGUMENT;
  if (extent < 52)
    return GH_PLAYER_NODES_BOUNDS;
  const uint8_t *elf = raw;
  if (memcmp(elf, "\177ELF\1\1\1", 7) || half(elf + 18) != 8)
    return GH_PLAYER_NODES_UNSUPPORTED;
  size_t table = word(elf + 28);
  unsigned stride = half(elf + 42), count = half(elf + 44);
  if (stride < 32 || table > extent || count > (extent - table) / stride)
    return GH_PLAYER_NODES_BOUNDS;
  const uint8_t *names = NULL;
  for (unsigned i = 0; i < count; i++) {
    const uint8_t *ph = elf + table + (size_t)i * stride;
    if (word(ph) != 1)
      continue;
    uint32_t offset = word(ph + 4), base = word(ph + 8), size = word(ph + 16);
    if (base > 0x448db8 || (uint64_t)base + size < 0x448df8)
      continue;
    if (names || offset > extent || size > extent - offset)
      return GH_PLAYER_NODES_BOUNDS;
    names = elf + offset + (0x448db8 - base);
  }
  if (!names)
    return GH_PLAYER_NODES_BOUNDS;
  gh_enemy2a2_node_names next = {0};
  memcpy(next.names, names, sizeof(next.names));
  next.initialized = 1;
  *out = next;
  return GH_PLAYER_NODES_OK;
}

/* Original2897F0 virtual call. Prefix success is an internal boundary only. */
gh_actor_model_status
gh_enemy_ema5_initialize_002897f0(gh_enemy2a2_virtual_init *s, gh_title_player_view *actor,
                                  const gh_enemy_request *request, uint32_t argument,
                                  const gh_object_view *resource, const gh_enemy2a2_init_bindings *ib,
                                  const gh_enemy2a2_pose_bindings *pb, const gh_enemy2a2_node_names *names,
                                  gh_em_numeric_policy policy, int *original_return)
{
  if (!s || !original_return || !ib || !ib->work || !gh_enemy_ema5_is_entry(request, ib->work->room))
    return GH_ACTOR_MODEL_ARGUMENT;
  *original_return = 0;
  int result = 0;
  gh_actor_model_status z =
      gh_enemy_ema5_initialize_prefix_002897f0(&s->prefix, actor, request, argument, resource, ib, &result);
  s->frontier = s->prefix.frontier;
  if (z || !result)
    return z;
  if (!pb || !names || !names->initialized || policy != GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)
    return GH_ACTOR_MODEL_ARGUMENT;
  if (!s->final.stage) {
    z = ema5_pose_continue_00289958(&s->pose, &s->prefix, pb);
    s->frontier = s->pose.frontier;
    if (z != GH_ACTOR_MODEL_UNSUPPORTED || s->frontier != 0x31d000)
      return z;
    s->final.pose = &s->pose;
    s->final.names = names;
    s->final.stage = 1;
  }
  gh_enemy2a2_final *f = &s->final;
  if (f->pose != &s->pose || f->names != names)
    return GH_ACTOR_MODEL_BUSY;
  uint8_t *p = actor->bytes;
  gh_actor_model *model = &s->prefix.model.model;
  if (f->stage == 1) {
    uint32_t timer;
    if (!ib->random || ib->random != &pb->init->random ||
        gh_game_mt_next_0030f348(ib->random, &f->timer_word) ||
        gh_enemy2a2_mt_timer_reference(f->timer_word, policy, &timer)) {
      s->frontier = 0x31d000;
      return GH_ACTOR_MODEL_UNSUPPORTED;
    }
    put(p + 0x15ac, timer);
    f->stage = 2;
  }
  if (f->stage == 2) {
    for (; f->cursor < 8; f->cursor++) {
      int nonnull;
      unsigned i = f->cursor;
      if (gh_actor_model_find_mesh_0014b730(model, names->names[i], 8, &f->nodes[i], &nonnull)) {
        s->frontier = 0x14b730;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
      put(p + 0x15b4 + 4 * i, 0); /* Actual mesh references remain typed. */
    }
    f->cursor = 0;
    f->stage = 3;
  }
  if (f->stage == 3) {
    for (; f->cursor < 8; f->cursor++) {
      const gh_player_mesh_reference *n = &f->nodes[f->cursor];
      if (n->bytes && gh_actor_model_node_or_flags(model, (unsigned)n->mesh_index, 0x380, 1)) {
        s->frontier = 0x289c74;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
    }
    f->cursor = 0;
    f->stage = 4;
  }
  if (f->stage == 4) {
    const unsigned visible[] = {0, 4};
    for (; f->cursor < 2; f->cursor++) {
      const gh_player_mesh_reference *n = &f->nodes[visible[f->cursor]];
      if (n->bytes && gh_actor_model_node_mask_flags(model, (unsigned)n->mesh_index, 0x380, ~1u, 0)) {
        s->frontier = 0x289d34;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
    }
    p[0x15f4] = 1;
    f->stage = 5;
  }
  if (f->stage == 5) {
    if (gh_game_mt_next_0030f348(ib->random, &f->loot_words[0])) {
      s->frontier = 0x31cef8;
      return GH_ACTOR_MODEL_ARGUMENT;
    }
    const unsigned low = f->loot_words[0] & 15;
    put(p + 0x560, low < 7 ? 0x3c1 : low < 13 ? 0x3c8 : low < 15 ? 0x3d1 : 0x3d0);
    f->stage = 6;
  }
  if (f->stage == 6) {
    if (gh_game_mt_next_0030f348(ib->random, &f->loot_words[1])) {
      s->frontier = 0x31cef8;
      return GH_ACTOR_MODEL_ARGUMENT;
    }
    if (!(f->loot_words[1] & 7))
      put(p + 0x560, 0x3d8);
    if (word(p + 0x1554) & 0x10000000u)
      put(p + 0x15a0, word(p + 0x15a0) | 0x40u);
    f->stage = 7;
    f->complete = 1;
  }
  s->frontier = 0;
  *original_return = 1;
  return GH_ACTOR_MODEL_OK;
}
