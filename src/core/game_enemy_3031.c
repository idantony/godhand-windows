#include "game_enemy_3031.h"
#include "game_enemy_factory.h"
#include "game_actor_model_nodes.h"
#include "game_actor_motion_step.h"
#include "game_player_root_delta.h"
#include <fenv.h>
#include <math.h>
#include <string.h>
static uint32_t word(const void *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static void put(void *p, uint32_t v)
{
  memcpy(p, &v, 4);
}
static void half(void *p, uint16_t v)
{
  memcpy(p, &v, 2);
}
static gh_actor_model_status stop(gh_enemy3031 *s, uint32_t pc)
{
  s->frontier = pc;
  return GH_ACTOR_MODEL_UNSUPPORTED;
}
int gh_enemy3031_is_entry(const gh_enemy_request *r, uint16_t room)
{
  if (!r || r->appearance || r->dependency_flags)
    return 0;
  /* 3100EC sends232 to the same311B18/313580/278018 cEm32
   * factory as231. Only the real R401 EMS1 is added here. */
  if (room == 0x401)
    return r->object_kind == 0x232 && r->dependency_kind == 0x232 && r->entry_number == 1 &&
           r->flags == 0x44080000u;
  if (room == 0x600)
    return r->object_kind == 0x231 && r->dependency_kind == 0x231 && r->entry_number >= 59 &&
           r->entry_number <= 63 && !r->flags;
  return room == 0x608 && r->object_kind == 0x230 && r->dependency_kind == 0x230 && r->entry_number == 1 &&
         r->flags == 0x20000u;
}
gh_title_player_status gh_enemy3031_allocate(gh_game_title_player *actor, gh_heap *heap,
                                             const gh_boot_work *work, unsigned kind, int *present)
{
  if (!actor || !heap || !work || !present || (kind != 0x230 && kind != 0x231 && kind != 0x232))
    return GH_PLAYER_ARGUMENT;
  *present = 0;
  if (actor->allocation.pointer || actor->arena_allocation.pointer)
    return GH_PLAYER_BUSY;
  if (word((const uint8_t *)work + 0x594) & 0x100000u)
    return GH_PLAYER_OK;
  const size_t size = kind == 0x230 ? 0x1570u : 0x15b0u;
  gh_r207_allocation allocation;
  gh_mem_error got = gh_heap_allocate(heap, size, 16, &allocation);
  if (got == GH_MEM_CAPACITY)
    return GH_PLAYER_OK;
  if (got)
    return GH_PLAYER_MEMORY;
  memset(allocation.pointer, 0, size);
  gh_title_player_view view;
  gh_title_player_status status = gh_enemy_base_construct_0028eb00(allocation.pointer, size, &view);
  if (status) {
    (void)gh_heap_release(heap, allocation);
    return status;
  }
  uint8_t *p = allocation.pointer;
  put(p + 0x214, kind == 0x230 ? 0x447ba0 : 0x447d48);
  put(p + 0x4ac, kind == 0x230 ? 0x447b88 : 0x447cb0);
  memset(p + 0x1530, 0, 0x30);
  if (kind == 0x231 || kind == 0x232)
    memset(p + 0x1590, 0, 0x20);
  view.original_vtable214 = word(p + 0x214);
  view.original_kind4ac = word(p + 0x4ac);
  view.initial_memory = GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO;
  *actor = (gh_game_title_player){.allocation = allocation,
                                  .heap = heap,
                                  .view = view,
                                  .ready = 1,
                                  .allocation_domain = GH_PLAYER_ALLOCATION_DEFAULT_HEAP};
  *present = 1;
  return GH_PLAYER_OK;
}
/* Original279938/277F80 always search MD0 and TM3 occurrence0. */
gh_actor_model_status gh_enemy3031_initialize(gh_enemy3031 *s, const gh_enemy_actor_bindings *b,
                                              int *original)
{
  if (!s || !b || !original)
    return GH_ACTOR_MODEL_ARGUMENT;
  *original = 0;
  gh_enemy_entry *e = &s->entry;
  const gh_enemy_entry_bindings *eb = &e->b;
  gh_title_player_view *root = &e->object.view;
  uint8_t *p = root->bytes;
  const unsigned kind = e->request.object_kind;
  const gh_object_view *r = &e->resource;
  gh_actor_model *m = &s->model.model;
  uint32_t pc = 0;
  if (e->stage != 8 || !p || !eb->work || !gh_enemy3031_is_entry(&e->request, eb->work->room) ||
      root->size != (kind == 0x230 ? 0x1570u : 0x15b0u) ||
      root->original_vtable214 != (kind == 0x230 ? 0x447ba0u : 0x447d48u) || r->kind != kind || !r->bytes ||
      !r->file_extent_known || r->file_extent > r->size || r->file_extent < 0x5c ||
      (kind == 0x232 && r->file_extent != 86464u) ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return stop(s, kind == 0x230 ? 0x277348 : 0x278110);
  if (!s->stage) {
    put(p + 0x564, e->request.dependency_kind);
    put(p + 0x424, 0);
    gh_bundle_error error = gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 0, &s->model.geometry);
    if (error && error != GH_BUNDLE_NOT_FOUND)
      return stop(s, 0x31ccf0);
    error = gh_enemy_bundle_find(r->bytes, r->file_extent, "TM3", 0, &s->model.texture);
    if (error && error != GH_BUNDLE_NOT_FOUND)
      return stop(s, 0x31ccf0);
    s->model.resource = r->bytes;
    s->model.occurrence = 0;
    s->stage = 1;
  }
  if (s->stage == 1) {
    if (!s->model.texture.bytes) {
      s->stage = 15;
      return GH_ACTOR_MODEL_OK;
    }
    gh_actor_model_status status = gh_actor_model_bind_packet_inputs(m, eb->packet_heap, eb->fog_rgb);
    int ready = 0;
    if (!status)
      status = gh_actor_model_initialize_00149738(m, root, eb->work, eb->pools,
                                                  s->model.geometry.bytes ? &s->model.geometry : NULL,
                                                  &s->model.texture, 0, 0, eb->policy, &ready);
    if (status) {
      s->frontier = m->frontier ? m->frontier : 0x149738;
      return status;
    }
    if (!ready) {
      s->stage = 15;
      return GH_ACTOR_MODEL_OK;
    }
    s->model.stage = 2;
    m->enemy_entry = e;
    e->heavy_model = m;
    s->stage = 2;
  }
  if (s->stage == 2) {
    int ready = 0;
    gh_actor_model_status status = gh_enemy_base_initialize_0028ebf0(&s->base, root, &e->request, 0,
                                                                     b->cockpit, &eb->init->random, &ready);
    if (status) {
      s->frontier = s->base.frontier;
      return status;
    }
    put(p + 0x2f4, kind == 0x230 ? 0x100u : 0);
    if (kind == 0x231 || kind == 0x232) {
      put(p + 0x1580, 0);
      put(p + 0x1584, 0);
    }
    s->stage = 3;
  }
  if (s->stage == 3) {
    const size_t row = kind == 0x230 ? 0x54 : 0xc;
    const gh_actor_motion_bindings mb = {.model = m,
                                         .work = eb->work,
                                         .resource = r->bytes,
                                         .resource_bytes = r->file_extent,
                                         .ik_globals = b->ik,
                                         .save = eb->save,
                                         .save_binding_known = 1};
    /* Original fresh C1 has NULL old motion/SEQ. motion_call requires an
   * already completed current clip, so use its same native begin body here. */
    gh_actor_motion_status status = gh_actor_motion_begin_parameters_002a8578(
        &s->motion, &mb, word(r->bytes + row), word(r->bytes + row + 4), 0, 0, 0);
    if (status)
      return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578);
    s->motion.original_call = (gh_actor_motion_invocation){.model = m,
                                                           .work = eb->work,
                                                           .resource = r->bytes,
                                                           .resource_bytes = r->file_extent,
                                                           .motion_offset = word(r->bytes + row),
                                                           .candidate_offset = word(r->bytes + row + 4),
                                                           .complete = 1,
                                                           .release_previous = 1};
    s->stage = 4;
  }
  if (s->stage == 4) {
    int ended;
    if (!b->canonical_rate)
      return stop(s, 0x157c18);
    if (gh_actor_motion_step_00157c18(&s->motion, *b->canonical_rate, eb->policy, &ended, &pc))
      return stop(s, pc ? pc : 0x157c18);
    s->stage = 5;
  }
  if (s->stage == 5) {
    gh_actor_model_status status = gh_actor_model_update_hierarchy_00149eb8(m, eb->policy);
    if (status) {
      s->frontier = m->frontier ? m->frontier : 0x149eb8;
      return status;
    }
    s->stage = 6;
  }
  if (s->stage == 6) {
    gh_motion_solve_bindings solve = {.model = m,
                                      .work = eb->work,
                                      .actors = b->actors,
                                      .ray = b->ray,
                                      .context = b->ray_context,
                                      .ik_globals = b->ik,
                                      .atan_coeff = b->atan_coeff};
    if (gh_actor_motion_solve_00152a20(&s->solve, &solve, eb->policy, &pc))
      return stop(s, pc ? pc : 0x152a20);
    s->stage = 7;
  }
  if (s->stage == 7) {
    gh_actor_model_status status = gh_actor_finish_model_resume_0014a038(&s->finish, m, eb->policy);
    if (status) {
      s->frontier = m->frontier ? m->frontier : 0x14a038;
      return status;
    }
    s->stage = 8;
  }
  if (s->stage == 8) {
    if (kind == 0x231 || kind == 0x232) {
      p[0x616] = 1;
      p[0x531] = 0xff;
    }
    if (gh_collision_solid_set_enabled_001351d8(b->solids, root, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8);
    p[0x140] = 4;
    half(p + 0x54a, 1);
    half(p + 0x548, 1);
    put(p + 0x670, 0);
    s->stage = 9;
  }
  if (s->stage == 9) {
    if (kind == 0x231 || kind == 0x232) {
      int nonnull;
      if (gh_hitarea_object_create_001fe218(eb->init, root, 1, &s->hitarea, &nonnull, &pc))
        return stop(s, pc ? pc : 0x1fe218);
      s->hitarea_created = 1;
    }
    s->stage = 10;
  }
  if (s->stage == 10) {
    if (kind == 0x231 || kind == 0x232) {
      const gh_actor_part *part;
      const uint32_t local[] = {0, 0, 0};
      if (gh_actor_model_part_at(m, 1, &part))
        return stop(s, 0x1fdaf0);
      if (gh_hitarea_add_sphere_001fdaf0(&s->hitarea, &b->shapes, part->bytes + 0x80, local, 0x3e800000,
                                         &s->hit_index, &pc))
        return stop(s, pc ? pc : 0x1fdaf0);
      put(p + 0x674, (uint32_t)s->hit_index);
    }
    s->stage = 11;
  }
  if (s->stage == 11) {
    if (gh_collision_solid_create_unit_001346f8(b->solids, b->default_heap, root, 5, 0x3e4ccccd, &s->unit,
                                                &pc))
      return stop(s, pc ? pc : 0x1346f8);
    s->stage = 12;
  }
  if (s->stage == 12) {
    const uint32_t local[] = {0, 0x3f000000, 0};
    if (gh_collision_solid_create_sphere_00134880(b->solids, root, p + 0x80, local, 0x3f000000, &s->sphere,
                                                  &pc))
      return stop(s, pc ? pc : 0x134880);
    s->stage = 13;
  }
  if (s->stage == 13) {
    if (kind == 0x231 || kind == 0x232) {
      static const uint8_t names[2][8] = {{'R', 'H', '_', '0', '0', 0, 0, 0},
                                          {'R', 'H', '_', '0', '1', 0, 0, 0}};
      for (unsigned i = 0; i < 2; i++) {
        int nonnull;
        if (gh_actor_model_find_mesh_0014b730(m, names[i], 8, &s->nodes[i], &nonnull))
          return stop(s, 0x14b730);
        put(p + 0x156c + 4 * i, 0);
      }
      if (s->nodes[0].bytes && gh_actor_model_node_or_flags(m, (unsigned)s->nodes[0].mesh_index, 0x380, 1))
        return stop(s, 0x278320);
    }
    p[0x617] = 1;
    put(p + 0x1564, 0x3ca3d70a);
    put(p + 0x1568, 0);
    s->stage = 14;
  }
  s->frontier = 0;
  *original = s->stage == 14;
  return GH_ACTOR_MODEL_OK;
}
gh_actor_model_status gh_enemy3031_abort_native(gh_enemy3031 *s, const gh_enemy_actor_bindings *b)
{
  if (!s || !b)
    return GH_ACTOR_MODEL_ARGUMENT;
  uint32_t pc = 0;
  if (s->unit) {
    if (gh_collision_solid_release_unit_001347e8(b->solids, &s->entry.object.view, &pc))
      return stop(s, pc ? pc : 0x1347e8);
    s->unit = NULL;
    s->sphere = NULL;
  }
  if (s->hitarea_created) {
    if (gh_hitarea_shapes_abort_object(&s->hitarea, &pc) ||
        gh_hitarea_object_release_empty_001fe278(&s->hitarea, &pc))
      return stop(s, pc ? pc : 0x1fe278);
    s->hitarea_created = 0;
  }
  gh_actor_model_status status = gh_enemy_model_release_prefix(&s->model);
  if (!status)
    status = gh_enemy_entry_abort_prefix(&s->entry);
  return status;
}

static int model_owner_mode(const gh_actor_model *model, int retained)
{
  if (!model || !model->enemy_entry || !model->work || !model->root.bytes)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_object_view *r = &e->resource;
  const unsigned kind = e->request.object_kind;
  void *registered = NULL;
  gh_bundle_entry md;
  if (!e->b.init || e->slot < 0 || e->slot >= 64)
    return 0;
  const int owns = e->b.init->enemy_actors[e->slot] == &e->object;
  const uint32_t flags = word(model->root.bytes + 0x250), vt = word(model->root.bytes + 0x214);
  const gh_enemy3031 *s = (const gh_enemy3031 *)(const void *)e;
  const int base_vtable = retained && s->retirement_started && (flags & 0x80000002u) == 0x80000002u &&
                          (vt == 0x44a660 || vt == 0x44ae28 || vt == 0x41ebe8 || vt == 0x41eaf0);
  return e->heavy_model == model && e->stage == 8 && e->handle &&
         ((e->published && owns) ||
          (retained && !e->published && !owns && (flags & 0x80000002u) == 0x80000002u)) &&
         model->work == e->b.work && model->pools == e->b.pools && e->b.init && &s->model.model == model &&
         gh_enemy3031_is_entry(&e->request, model->work->room) &&
         model->root.bytes == e->object.view.bytes && model->root.size == e->object.view.size &&
         model->root.original_vtable214 == (kind == 0x230 ? 0x447ba0u : 0x447d48u) &&
         (vt == model->root.original_vtable214 || base_vtable) &&
         word(model->root.bytes + 0x564) == e->request.dependency_kind &&
         (word(model->root.bytes + 0x2fc) >> 16) == kind &&
         (word(model->root.bytes + 0x640) & 65535u) == e->request.entry_number &&
         !gh_room_object_lookup(e->b.pools, e->handle, GH_ROOM_OBJECT_ENEMY, e, &registered) &&
         registered == &e->object && r->kind == kind && r->file_extent_known && r->file_extent <= r->size &&
         (kind != 0x232 || r->file_extent == 86464u) &&
         !gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) &&
         !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 0, &md) && model->script.bytes == md.bytes &&
         model->script.size == md.size;
}
int gh_enemy3031_model_owner(const gh_actor_model *model)
{
  return model_owner_mode(model, 0);
}
/* Original447D48+D8/DC: this method sets1560 bit2 and returns.
 * It does not resume the actor or replace its current action/animation. */
gh_actor_motion_status gh_enemy3031_start_action_00279c88(gh_enemy3031 *s, uint32_t *frontier)
{
  if (!frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = 0x279c88;
  if (!s || s->entry.request.object_kind != 0x231 || !s->entry.b.work || s->entry.b.work->room != 0x600 ||
      s->entry.request.entry_number < 0x3b || s->entry.request.entry_number > 0x3f ||
      s->entry.request.appearance || s->entry.request.flags || s->entry.request.dependency_kind != 0x231 ||
      s->entry.request.dependency_flags || !gh_enemy3031_model_owner(&s->model.model) ||
      s->entry.object.view.size < 0x1564 || s->entry.object.view.original_vtable214 != 0x447d48 ||
      word(s->entry.object.view.bytes + 0x214) != 0x447d48)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  put(s->entry.object.view.bytes + 0x1560, word(s->entry.object.view.bytes + 0x1560) | 4u);
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}
int gh_enemy3031_model_retained(const gh_actor_model *model)
{
  return model_owner_mode(model, 1);
}
/* Original R608 EM30 first-loop 1:2, selected native part20. Lifetime proof
 * stays valid while the real manager mark retains its model for Effects. */
int gh_enemy3031_em30_effect_row_bound(const gh_game_effects *effects, gh_effect_view row)
{
  if (!row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(effects, 1, 2, &est) || !est.bytes || est.size != 0x300 ||
      word(est.bytes + 4) != 1 || row.bytes != est.bytes + 16)
    return 0;
  const uint8_t *r = row.bytes;
  return word(r) == 0x1e3e8010u && word(r + 4) == 0x00e00000u && word(r + 0xbc) == 0x00141401u &&
         word(r + 0xc0) == 0xffff0000u && word(r + 0x128) == 0xff000100u &&
         word(r + 0x12c) == 0xff000101u && word(r + 0x130) == 1 && !word(r + 0x134) && !r[0x28e];
}
int gh_enemy3031_em30_emitter_bound(const gh_game_effects *effects, const gh_effect_emitter_view *v)
{
  if (!v || !v->initialized || !v->payload || v->payload_size != 0x260 ||
      word(v->payload + 0x18c) != 0x20001u || word(v->payload + 0x110) || !v->model ||
      !gh_enemy3031_model_retained(v->model) || !v->actor || v->actor != v->selector ||
      v->model->work->room != 0x608 || v->model->root.bytes != v->actor->bytes ||
      v->model->enemy_entry->request.object_kind != 0x230 || v->model->part_count <= 20 ||
      v->part != v->model->parts + 20 || !v->record.bytes || v->record.size != 0x2f0)
    return 0;
  return gh_enemy3031_em30_effect_row_bound(effects, v->record);
}

gh_actor_motion_status gh_enemy3031_mark_solid(gh_enemy3031 *s, gh_game_collision_solids *solids,
                                               uint32_t *pc)
{
  if (!s || !pc || !gh_enemy3031_model_retained(&s->model.model))
    return GH_ACTOR_MOTION_ARGUMENT;
  if (s->unit) {
    if (gh_collision_solid_release_unit_001347e8(solids, &s->entry.object.view, pc))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    s->unit = NULL;
    s->sphere = NULL;
  }
  return GH_ACTOR_MOTION_OK;
}
int gh_enemy3031_shadow_absent(const gh_actor_model *model)
{
  if (!gh_enemy3031_model_owner(model))
    return 0;
  /* The native entry is the first member of this independent typed owner. */
  const gh_enemy3031 *s = (const gh_enemy3031 *)(const void *)model->enemy_entry;
  return &s->model.model == model && s->shadow_constructor_empty && s->stage == 14 &&
         s->entry.object.view.initial_memory == GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO &&
         !word(model->root.bytes + 0x44c) && !word(model->root.bytes + 0x450);
}
int gh_enemy3031_motion_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t candidate,
                                   uint32_t start, unsigned blend, uint16_t flags)
{
  if (!b || !gh_enemy3031_model_owner(b->model) || flags || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const gh_object_view *r = &e->resource;
  size_t row = 0;
  float frame;
  memcpy(&frame, &start, 4);
  if (b->resource != r->bytes || b->resource_bytes != r->file_extent)
    return 0;
  const gh_actor_motion *current = b->model->motion_owner;
  if (!start && !blend && (!current || (!current->complete && !current->original_call.complete)) &&
      word(p + 0x2f4) == (e->request.object_kind == 0x230 ? 0x100u : 0)) {
    const size_t initial = e->request.object_kind == 0x230 ? 0x54 : 0xc;
    return r->file_extent >= initial + 8 && motion == word(r->bytes + initial) &&
           candidate == word(r->bytes + initial + 4);
  }
 if(e->request.object_kind==0x230&&word(p+0x2f4)==0x100&&!start&&blend==3)
  return r->file_extent>=0x5c&&motion==word(r->bytes+0x54)&&candidate==word(r->bytes+0x58);
 if ((e->request.object_kind == 0x232 || e->request.object_kind == 0x231) && word(p + 0x2f4) == 0x200 &&
     !start && !blend) {
   const int flight = e->request.object_kind == 0x232
                          ? r->file_extent == 86464u
                          : (e->b.work->room == 0x600 && e->request.entry_number >= 0x3b &&
                             e->request.entry_number <= 0x3f && !e->request.flags &&
                             !e->request.appearance && e->request.dependency_kind == 0x231 &&
                             !e->request.dependency_flags && r->file_extent == 58816u);
   return flight && motion == word(r->bytes + 0x24) && candidate == word(r->bytes + 0x28);
 }
 if((e->request.object_kind!=0x231&&e->request.object_kind!=0x232)||p[0x2f4]||p[0x2f7]>1)return 0;
  if (!p[0x2f5] && (!p[0x2f6] || p[0x2f6] == 2)) {
    row = p[0x2f6] ? 0x14 : 0xc;
    if (blend != 5 || !isfinite(frame) || frame < 0 || frame > 239 || floorf(frame) != frame ||
        (p[0x2f6] && start))
      return 0;
  } else if (p[0x2f5] == 1 && !p[0x2f6]) {
    row = 0x1c;
    if (start || blend != 2)
      return 0;
  } else
    return 0;
  return r->file_extent >= row + 8 && motion == word(r->bytes + row) &&
         candidate == word(r->bytes + row + 4);
}
static gh_actor_motion_status move_stop(gh_enemy3031 *s, uint32_t pc)
{
  s->frontier = pc;
  return GH_ACTOR_MOTION_UNSUPPORTED;
}
static float number(const void *p)
{
  float v;
  memcpy(&v, p, 4);
  return v;
}
static void put_number(void *p, float v)
{
  memcpy(p, &v, 4);
}
static int arithmetic_begin(fenv_t *env)
{
  if (feholdexcept(env))
    return 0;
  if (!fesetround(FE_TOWARDZERO))
    return 1;
  (void)fesetenv(env);
  return 0;
}

#include "game_enemy_r401_em32_flight.inc"

/* Original14FBFC skips bit4 records after a completed motion loop (436). */
static gh_actor_motion_status sequence_effects_gate(gh_enemy3031 *s, const gh_enemy_actor_bindings *b)
{
  const uint8_t *p = s->entry.object.view.bytes;
  const unsigned count = word(p + 0x3ac) >> 16;
  if (count > 8)
    return move_stop(s, 0x14fb48);
  for (unsigned i = 0; i < count; i++) {
    const uint8_t *r = p + 0x3b0 + i * 12;
    if ((r[9] & 4u) && p[0x436])
      continue;
    static const uint8_t record[12] = {1, 2, 0, 0, 0, 0, 0, 0, 255, 7, 0, 0};
    const gh_actor_motion_invocation *call = &s->motion.original_call;
    const gh_object_view *resource = &s->entry.resource;
    if (count != 1 || i || s->entry.request.object_kind != 0x230 || s->entry.b.work->room != 0x608 ||
        !gh_enemy3031_model_owner(&s->model.model) || memcmp(r, record, 12) || !call->complete ||
        call->model != &s->model.model || call->resource != resource->bytes ||
        call->resource_bytes != resource->file_extent ||
        call->motion_offset != word(resource->bytes + 0x54) ||
        call->candidate_offset != word(resource->bytes + 0x58) || !b->spawn_effect)
      return move_stop(s, 0x14fb48);
    if (s->sequence_effect_done)
      continue;
    gh_effect_status status = GH_EFFECT_OK;
    if (!s->sequence_effect.active) {
      const gh_effect_create_request request = {1, 2, &s->entry.object.view, 0, -1};
      status = gh_effect_create_begin(&s->sequence_effect, &request);
      if (!status) {
        s->sequence_effect.configuration_nested_scale = word(p + 0x114);
        s->sequence_effect.configuration_scale_explicit = 1;
        s->sequence_effect.configuration_nested_flags = (p[0x434] & 2u) ? 0x80u : 0;
      }
    }
    gh_effect_create_bindings bindings = *b->spawn_effect;
    bindings.model = &s->model.model;
    if (!status)
      status = gh_game_effect_create_00306528(&s->sequence_effect, &bindings);
    if (status || !s->sequence_effect.complete)
      return move_stop(s, s->sequence_effect.frontier ? s->sequence_effect.frontier : 0x306528);
    s->sequence_effect_done = 1;
  }
  return GH_ACTOR_MOTION_OK;
}

/* Actual277568 initial substate1 ->277A48, with its own solid and
 * gravity tail. The231 flight class never enters these terrain helpers. */
static gh_actor_motion_status move_230(gh_enemy3031 *s, const gh_enemy_actor_bindings *b,
                                       const gh_title_player_view *player,
                                       const gh_player_target_bindings *targets,
                                       gh_motion_sound_consumer sound, void *sound_context)
{
  gh_enemy_entry *e = &s->entry;
  gh_title_player_view *root = &e->object.view;
  uint8_t *p = root->bytes;
  gh_actor_model *m = &s->model.model;
  uint32_t pc = 0;
  const gh_static_transform_policy policy = e->b.policy;
  if (!s->move_stage) {
    s->call = (gh_actor_motion_call){0};
    s->solve = (gh_motion_solve){0};
    s->finish = (gh_actor_finish_model_call){0};
    s->solid_frame = (gh_collision_solid_frame){0};
    s->wall = (gh_player_terrain_call){0};
    s->floor = (gh_player_terrain_call){0};
    s->terrain_sphere = (gh_terrain_sphere_call){.work = e->b.work};
    s->sequence_effect = (gh_effect_create_call){0};
    s->sequence_effect_done = 0;
    if (word((const uint8_t *)e->b.work + 0x5e4) & 0x40000000u) {
      s->move_returned = 1;
      return GH_ACTOR_MOTION_OK;
    }
    if (!root->alias_f0 || !player->alias_f0)
      return move_stop(s, 0x1f7eb0);
    fenv_t env;
    if (!arithmetic_begin(&env))
      return move_stop(s, 0x1f7eb0);
    const float x = number(player->alias_f0) - number(root->alias_f0),
                z = number(player->alias_f0 + 8) - number(root->alias_f0 + 8);
    volatile float xx = x * x, zz = z * z;
    const float distance = xx + zz;
    if (fesetenv(&env) || !isfinite(distance))
      return move_stop(s, 0x1f7eb0);
    put_number(p + 0x618, distance);
    put(p + 0x1560, word(p + 0x1560) & ~1u);
    s->move_stage = 40;
  }
  if (s->move_stage == 40) {
    if (gh_collision_solid_set_enabled_001351d8(b->solids, root, 0, &pc))
      return move_stop(s, pc ? pc : 0x1351d8);
    /* Original states1/2 point at JR RA/NOP277F08/277F10. */
    if (p[0x2f4] == 1 || p[0x2f4] == 2)
      s->move_stage = 46;
    else if (p[0x2f4])
      return move_stop(s, 0x277568);
    else {
      if (p[0x2f5] >= 5)
        p[0x2f5] = 0;
      if (p[0x2f5] != 1) {
        static const uint32_t callee[] = {0x277858, 0x277a48, 0x277b18, 0x277c48, 0x277d38};
        return move_stop(s, callee[p[0x2f5]]);
      }
      s->move_stage = p[0x2f6] == 0 ? 41 : p[0x2f6] == 1 ? 42 : 45;
    }
  }
  if (s->move_stage == 41) {
    if (!s->call.active) {
      gh_actor_motion_bindings mb = s->motion.b;
      mb.effect = b->effect;
      mb.context = b->effect_context;
      mb.sound = sound;
      mb.sound_context = sound_context;
      gh_actor_motion_status result = gh_actor_motion_call_open_parameters_002a8578(
          &s->call, &s->motion, &mb, word(e->resource.bytes + 0x54), word(e->resource.bytes + 0x58), 0, 3,
          0, 1);
      if (result) {
        s->frontier = s->call.frontier ? s->call.frontier : 0x2a8578;
        return result;
      }
    }
    gh_actor_motion_status result = gh_actor_motion_call_step_002a8578(&s->call);
    if (result) {
      s->frontier = s->call.frontier ? s->call.frontier : 0x2a8578;
      return result;
    }
    ++p[0x2f6];
    s->move_stage = 42;
  }
  if (s->move_stage == 42) {
    int ended;
    if (!b->canonical_rate)
      return move_stop(s, 0x157c18);
    gh_actor_motion_status result =
        gh_actor_motion_step_00157c18(&s->motion, *b->canonical_rate, policy, &ended, &pc);
    if (result) {
      s->frontier = pc ? pc : 0x157c18;
      return result;
    }
    s->move_stage = 43;
  }
  if (s->move_stage == 43) {
    if (gh_player_root_rotation_0014f9f0(root, e->b.work, policy, &pc))
      return move_stop(s, pc ? pc : 0x14f9f0);
    s->move_stage = 44;
  }
  if (s->move_stage == 44) {
    if (gh_player_root_translation_0014f928(root, e->b.work, policy, &pc))
      return move_stop(s, pc ? pc : 0x14f928);
    s->move_stage = 45;
  }
  if (s->move_stage == 45) {
    if (!targets || targets->pools != e->b.pools || targets->actors != b->actors ||
        targets->player != player)
      return move_stop(s, 0x2ddab0);
    float origin[3], target[3];
    memcpy(origin, root->alias_f0, 12);
    gh_player_target found = {0};
    const gh_player_target_status queried =
        gh_ground_weapon_from_002ddab0(targets, origin, 10, 0, &found, target, &pc);
    if (queried)
      return move_stop(s, pc ? pc : 0x2ddab0);
    if (found.handle)
      put(p + 0x2f4, 0x200);
    s->move_stage = 46;
  }
  if (s->move_stage == 46) {
    gh_actor_motion_status result = sequence_effects_gate(s, b);
    if (result)
      return result;
    s->move_stage = 47;
  }
  if (s->move_stage == 47) {
    gh_actor_model_status result = gh_actor_model_update_hierarchy_00149eb8(m, policy);
    if (result)
      return move_stop(s, m->frontier ? m->frontier : 0x149eb8);
    s->move_stage = 48;
  }
  if (s->move_stage == 48) {
    gh_motion_solve_bindings solve = {.model = m,
                                      .work = e->b.work,
                                      .actors = b->actors,
                                      .ray = b->ray,
                                      .context = b->ray_context,
                                      .ik_globals = b->ik,
                                      .atan_coeff = b->atan_coeff};
    if (gh_actor_motion_solve_00152a20(&s->solve, &solve, policy, &pc))
      return move_stop(s, pc ? pc : 0x152a20);
    s->move_stage = 49;
  }
  if (s->move_stage == 49) {
    if (gh_actor_finish_model_resume_0014a038(&s->finish, m, policy))
      return move_stop(s, m->frontier ? m->frontier : 0x14a038);
    s->move_stage = 50;
  }
  if (s->move_stage == 50) {
    int hit;
    if (gh_collision_solid_step_resume_001348e8(b->solids, root, policy, &s->solid_frame, &hit, &pc))
      return move_stop(s, pc ? pc : 0x1348e8);
    s->move_stage = (word(p + 0x1560) & 1u) ? 54 : 51;
  }
  gh_player_terrain_bindings terrain = {b->actors, root, gh_terrain_sphere_query_001321d8,
                                        &s->terrain_sphere};
  if (s->move_stage == 51) {
    float result[3];
    int hit;
    if (gh_player_terrain_wall_00132da0(&s->wall, &terrain, .4f, 0, result, NULL, 0, NULL, &hit, &pc))
      return move_stop(s, pc ? pc : 0x132da0);
    if (hit) {
      put_number(root->alias_f0, result[0]);
      put_number(root->alias_f0 + 8, result[2]);
    }
    s->move_ground_y = number(root->alias_f0 + 4);
    s->move_stage = 52;
  }
  if (s->move_stage == 52) {
    float result[3], normal[3];
    int hit;
    if (gh_player_terrain_floor_001329c0(&s->floor, &terrain, 10, result, normal, NULL, &hit, &pc))
      return move_stop(s, pc ? pc : 0x1329c0);
    if (hit)
      s->move_ground_y = result[1];
    s->move_stage = 53;
  }
  if (s->move_stage == 53) {
    fenv_t env;
    if (!arithmetic_begin(&env))
      return move_stop(s, 0x27771c);
    volatile float velocity = number(p + 0x1568) - number(p + 0x1564);
    float y = number(root->alias_f0 + 4) + velocity;
    if (fesetenv(&env) || !isfinite(y) || !isfinite(velocity) || !isfinite(s->move_ground_y))
      return move_stop(s, 0x27771c);
    if (y < s->move_ground_y) {
      y = s->move_ground_y;
      velocity = 0;
    }
    put_number(p + 0x1568, velocity);
    put_number(root->alias_f0 + 4, y);
    s->move_stage = 54;
  }
  if (s->move_stage == 54) {
    memcpy(p + 0x490, root->alias_f0, 12);
    s->move_stage = 55;
  }
  s->move_returned = 1;
  s->frontier = 0;
  return GH_ACTOR_MOTION_OK;
}

/* First recovered 278390 invocation. Unknown flight/death/attachment paths
 * retain their real callee frontier instead of returning success. */
gh_actor_motion_status gh_enemy3031_move(gh_enemy3031 *s, const gh_enemy_actor_bindings *b,
 const gh_title_player_view *player,gh_frame_random *random,const gh_player_target_bindings *targets,gh_motion_sound_consumer sound,void *sound_context)
{
  if (!s || !b || !player)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (s->move_returned)
    return GH_ACTOR_MOTION_OK;
  gh_enemy_entry *e = &s->entry;
  gh_title_player_view *root = &e->object.view;
  uint8_t *p = root->bytes;
  gh_actor_model *m = &s->model.model;
  uint32_t pc = 0;
  const gh_static_transform_policy policy = e->b.policy;
  if (!gh_enemy3031_model_owner(m))
    return move_stop(s, 0x278390);
 if(e->request.object_kind==0x230)return move_230(s,b,player,targets,sound,sound_context);
  if (!s->move_stage) {
    s->move_ended = 0;
    s->call = (gh_actor_motion_call){0};
    s->solve = (gh_motion_solve){0};
    s->finish = (gh_actor_finish_model_call){0};
    if (word((const uint8_t *)e->b.work + 0x5e4) & 0x40000000u) {
      s->move_returned = 1;
      return GH_ACTOR_MOTION_OK;
    }
    float origin[3], target[3];
    fenv_t env;
    if (!root->alias_f0 || !player->alias_f0 || !arithmetic_begin(&env))
      return move_stop(s, 0x1f7eb0);
    memcpy(origin, root->alias_f0, 12);
    memcpy(target, player->alias_f0, 12);
    volatile float x = target[0] - origin[0], z = target[2] - origin[2];
    volatile float xx = x * x, zz = z * z;
    float distance = xx + zz;
    if (fesetenv(&env) || !isfinite(distance))
      return move_stop(s, 0x1f7eb0);
    put_number(p + 0x618, distance);
    /* Original278574 returns before inspecting Take for dependency232. */
    if (word(p+0x564)!=0x232 && (int16_t)(word(p + 0x548) >> 16) > 0 && s->hitarea_created && s->hitarea.bytes &&
        (word(s->hitarea.bytes + 0x60) & 1u) && number(p + 0x54c) <= 0)
      put(p + 0x2f4, 0x100);
    put(p + 0x1560, word(p + 0x1560) & ~2u);
    if (p[0x2f4])
      return move_stop(s, p[0x2f4] == 1 ? 0x279670 : 0x279678);
    if (p[0x2f5] >= 6)
      p[0x2f5] = 0;
    if (p[0x2f5] > 1 && !((e->request.object_kind==0x232||e->request.object_kind==0x231) && p[0x2f5]==2)) {
      static const uint32_t callees[] = {0x278690, 0x278878, 0x278940, 0x278c30, 0x279390, 0x278e18};
      return move_stop(s, callees[p[0x2f5]]);
    }
    if (p[0x2f5])
      put_number(p + 0x54c, 3);
    s->move_stage = 1;
  }
  if (s->move_stage == 1) {
    s->move_row = 0;
    s->move_start = 0;
    if (!p[0x2f5]) {
      if (!p[0x2f6]) {
        s->move_row = 0xc;
        if (!p[0x2f7]) {
          uint8_t byte;
          if (gh_frame_random_byte_0031cef8(random, &byte))
            return move_stop(s, 0x31cef8);
          const float frame = (float)(byte % 240u);
          memcpy(&s->move_start, &frame, 4);
        }
        p[0x2f7] = 1;
      } else if (p[0x2f6] == 2)
        s->move_row = 0x14;
    } else if (!p[0x2f6])
      s->move_row = p[0x2f5]==2 ? 0x24 : 0x1c;
    s->move_stage = s->move_row ? 2 : 3;
  }
  if (s->move_stage == 2) {
    if (!s->call.active) {
      gh_actor_motion_bindings mb = s->motion.b;
      mb.effect = b->effect;
      mb.context = b->effect_context;
      mb.sound = sound;
      mb.sound_context = sound_context;
      const uint8_t *row = e->resource.bytes + s->move_row;
      gh_actor_motion_status result = gh_actor_motion_call_open_parameters_002a8578(
          &s->call, &s->motion, &mb, word(row), word(row + 4), s->move_start,
          p[0x2f5]==2 ? 0 : p[0x2f5] ? 2 : 5, 0, 1);
      if (result) {
        s->frontier = s->call.frontier ? s->call.frontier : 0x2a8578;
        return result;
      }
    }
    gh_actor_motion_status result = gh_actor_motion_call_step_002a8578(&s->call);
    if (result) {
      s->frontier = s->call.frontier ? s->call.frontier : 0x2a8578;
      return result;
    }
    if((e->request.object_kind==0x232||e->request.object_kind==0x231)&&p[0x2f5]==2)r401_em32_flight_begin(s);
    ++p[0x2f6];
    s->move_stage = 3;
  }
  if (s->move_stage == 3) {
    if ((e->request.object_kind == 0x232 || e->request.object_kind == 0x231) && p[0x2f5] == 2) {
      gh_actor_motion_status result = r401_em32_flight_step(s, b, player);
      if (result)
        return result;
      s->move_stage = 5;
    } else if (p[0x2f6] == 1 || (!p[0x2f5] && p[0x2f6] == 3)) {
      int ended;
      if (!b->canonical_rate)
        return move_stop(s, 0x157c18);
      gh_actor_motion_status result =
          gh_actor_motion_step_00157c18(&s->motion, *b->canonical_rate, policy, &ended, &pc);
      if (result) {
        s->frontier = pc ? pc : 0x157c18;
        return result;
      }
      s->move_ended = (uint8_t)(ended != 0);
      s->move_stage = 4;
    } else
      s->move_stage = 6;
  }
  if (s->move_stage == 4) {
    if (s->move_ended) {
      if (p[0x2f5])
        put(p + 0x2f4, 0x200);
      else {
        uint8_t byte;
        if (gh_frame_random_byte_0031cef8(random, &byte))
          return move_stop(s, 0x31cef8);
        if (p[0x2f6] == 1) {
          if (byte & 1u)
            p[0x2f6] = 2;
        } else if (!(byte & 1u))
          p[0x2f6] = 0;
      }
    }
    s->move_stage = 5;
  }
  if (s->move_stage == 5) {
    if (gh_player_root_rotation_0014f9f0(root, e->b.work, policy, &pc))
      return move_stop(s, pc ? pc : 0x14f9f0);
    s->move_stage = 6;
  }
  if (s->move_stage == 6) {
    /* 278690's unknown phase does no root delta; valid phases all do. */
    if (s->move_ended || p[0x2f6] <= 3) {
      if (gh_player_root_translation_0014f928(root, e->b.work, policy, &pc))
        return move_stop(s, pc ? pc : 0x14f928);
    }
    if (!p[0x2f5] && (number(p + 0x618) < 225 || (word(p + 0x1560) & 4u)))
      put(p + 0x2f4, 0x100);
    s->move_stage = 7;
  }
  if (s->move_stage == 7) {
    const int alternate = (word(p + 0x3ac) & 0x8000u) != 0;
    for (unsigned i = 0; i < 2; i++)
      if (s->nodes[i].bytes && gh_actor_model_node_mask_flags(m, (unsigned)s->nodes[i].mesh_index, 0x380,
                                                              ~1u, (i == (unsigned)alternate) ? 1u : 0u))
        return move_stop(s, 0x278470);
  gh_actor_motion_status gate=sequence_effects_gate(s,b);if(gate)return gate;
  if(word(p+0x1580))
      return move_stop(s, 0x279b20);
    s->move_stage = 8;
  }
  if (s->move_stage == 8) {
    gh_actor_model_status result = gh_actor_model_update_hierarchy_00149eb8(m, policy);
    if (result)
      return move_stop(s, m->frontier ? m->frontier : 0x149eb8);
    s->move_stage = 9;
  }
  if (s->move_stage == 9) {
    gh_motion_solve_bindings solve = {.model = m,
                                      .work = e->b.work,
                                      .actors = b->actors,
                                      .ray = b->ray,
                                      .context = b->ray_context,
                                      .ik_globals = b->ik,
                                      .atan_coeff = b->atan_coeff};
    if (gh_actor_motion_solve_00152a20(&s->solve, &solve, policy, &pc))
      return move_stop(s, pc ? pc : 0x152a20);
    s->move_stage = 10;
  }
  if (s->move_stage == 10) {
    if (gh_actor_finish_model_resume_0014a038(&s->finish, m, policy))
      return move_stop(s, m->frontier ? m->frontier : 0x14a038);
    s->move_stage = 11;
  }
  if (s->move_stage == 11) {
    if (gh_collision_solid_set_enabled_001351d8(b->solids, root, 0, &pc))
      return move_stop(s, pc ? pc : 0x1351d8);
    memcpy(p + 0x490, root->alias_f0, 12);
    s->move_stage = 12;
  }
  s->move_returned = 1;
  s->frontier = 0;
  return GH_ACTOR_MOTION_OK;
}
