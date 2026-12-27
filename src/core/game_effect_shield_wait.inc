#include "game_actor_motion_r203_shield48.h"
/* Original1CB390's OM66 sweep. Resolve both native handles before any
 * captured owner access; preserve the two resource generations after C1 changes. */
static int r601_shield_resource_same(const gh_object_view *a, const gh_object_view *b)
{
  return a->bytes == b->bytes && a->file_extent_known && b->file_extent_known &&
         a->file_extent == b->file_extent && a->source.owner && a->source.owner == b->source.owner &&
         a->source.owner_identity == b->source.owner_identity &&
         a->source.generation == b->source.generation && a->source.kind == b->source.kind &&
         !gh_game_objects_validate_source(a->source.owner, &a->source, a->bytes, a->file_extent);
}
static int r601_shield_effect_live(const r601_shield_effect_owner *o)
{
  void *parent = NULL, *child = NULL;
  if (!o || !o->pools || !o->factory || !o->attachment || !o->parent || !o->model || !o->handle ||
      !o->parent_handle ||
      gh_room_object_lookup(o->pools, o->parent_handle, GH_ROOM_OBJECT_ENEMY, o->parent, &parent) ||
      parent != &o->parent->object ||
      gh_room_object_lookup(o->pools, o->handle, GH_ROOM_OBJECT_ENEMY_WEAPON, o->factory, &child) ||
      child != &o->factory->object)
    return 0;
  const gh_enemy_weapon_init *a = o->attachment;
  const gh_actor_model *m = o->model;
  return a->weapon == o->factory && m == &a->model && m->native_identity == m && m->ready &&
         a->parent_model == &o->parent->initialize.model.model && a->parent == &o->parent->object.view &&
         m->external_owner == a && m->external_parent == a->parent_model && a->attach_stage == 5 &&
         o->factory->kind == 0x366 && o->factory->handle == o->handle &&
         o->factory->bindings.pools == o->pools && m->root.bytes == o->factory->object.view.bytes &&
         m->script.bytes == o->md.bytes && m->script.size == o->md.size &&
         r601_shield_resource_same(&o->resource, &o->factory->resource) &&
         r601_shield_resource_same(&o->parent_resource, &o->parent->resource);
}
static int r601_shield_effect_birth(const gh_actor_model *m, r601_shield_effect_owner *out)
{
  if (!m || !out || !m->external_owner || !m->external_parent || !m->root.bytes || m->root.size < 0x790 ||
      m->part_count <= 9 || m->native_identity != m || !m->ready)
    return 0;
  const gh_enemy_entry *e = m->external_parent->enemy_entry;
  const gh_enemy_weapon_init *a = m->external_owner;
  const int r302=e&&e->b.work&&e->b.work->room==0x302&&m->external_parent->motion_owner&&
      gh_r302_shield48_resource(&m->external_parent->motion_owner->b);
  const int r203=e&&e->b.work&&m->external_parent->motion_owner&&
      (gh_actor_motion_r203_em1c_binding(&m->external_parent->motion_owner->b)||
       gh_r803_shield_binding(&m->external_parent->motion_owner->b)||r302);
  if (!e || !e->b.work || (!r203&&(e->b.work->room != 0x601 || e->request.object_kind != 0x20d ||
      e->request.dependency_kind != 0x21a || e->request.appearance != 29 || e->request.entry_number != 1 ||
      !gh_enemy_stage6_is_cem00_entry(&e->request, e->b.work->room))) ||
      !gh_enemy_entry_model_has_registered_resource(m->external_parent) ||
      !gh_enemy_entry_model_requests_weapon(m->external_parent, 0x366) ||
      !gh_registered_equipment_owner(e, a, 0x366) || &a->model != m || !a->weapon ||
      m->root.bytes != a->weapon->object.view.bytes)
    return 0;
  const gh_actor_motion *motion = &a->shield_motion, *parent = m->external_parent->motion_owner;
  const gh_actor_motion_invocation *call = &motion->original_call;
  const gh_object_view *r = &a->weapon->resource;
  const uint8_t *p = m->root.bytes, *ep = e->object.view.bytes;
  const unsigned parent_row = r203 && parent
                                  ? (w(ep + 0x2f4) == 0x11600u ? (unsigned)gh_r203_shield_combo_pair(parent)
                                     : w(ep + 0x2f4) == 0x14800u ? gh_r203_shield48_pair(parent)
                                                                 : 0)
                                  : 0;
  const unsigned birth_row = parent_row == 0x1170 && r302 ? 0x14
                             : parent_row == 0x117c   ? 0x1c
                             : parent_row == 0x1188 ? 0x24
                             : parent_row == 0x11a8 ? 0x40
                                                    : 0;
  const unsigned child_phase = parent_row == 0x1170 && r302 ? 2
                               : parent_row == 0x117c   ? 4
                               : parent_row == 0x1188 ? 6
                               : parent_row == 0x11a8 ? 14
                                                      : 0;
  if (!parent || (r302&&parent_row!=0x1170&&parent_row!=0x1188) ||
      (r203 ? (!birth_row || !child_phase)
            : (w(ep + 0x2f4) != 0x39300 || !gh_actor_motion_matches_enemy_call(e, parent, 0, 1, 0) ||
               parent->blend_frames != 10 || parent->flags || e->resource.file_extent < 0x11b8 ||
               parent->motion.offset != w(e->resource.bytes + 0x11a8) ||
               parent->sequence_offset != w(e->resource.bytes + 0x11b4))) ||
      (r203
           ? (p[0x2f7] > 1 || w(p + 0x2f4) != (0x600u | (child_phase << 16) | (p[0x2f7] ? 0x01000000u : 0)))
           : w(p + 0x2f4) != 0x000e0600u) ||
      h(p + 0x570) || w(p + 0x574) != 2 ||
      !gh_registered_equipment_resource(a->weapon, &(gh_object_view){0}) || r->file_extent < 0x44 ||
      !motion->bound || !motion->complete || (!r203 && motion->sequence_valid) ||
      motion->sequence_offset != (r203 && p[0x2f7] ? w(r->bytes + birth_row + 4) : SIZE_MAX) ||
      motion->b.model != m || motion->b.work != e->b.work || motion->b.resource != r->bytes ||
      motion->b.resource_bytes != r->file_extent ||
      motion->motion.offset != w(r->bytes + (r203 ? birth_row : 0x40)) || !call->complete ||
      !call->release_previous || call->model != m || call->work != e->b.work ||
      call->resource != r->bytes || call->resource_bytes != r->file_extent ||
      call->motion_offset != motion->motion.offset || call->candidate_offset != motion->sequence_offset ||
      call->start_frame_bits || call->blend_frames || call->flags)
    return 0;
  gh_bundle_entry md;
  if (gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 0, &md) || md.bytes != m->script.bytes ||
      md.size != m->script.size)
    return 0;
  *out = (r601_shield_effect_owner){.pools = e->b.pools,
                                    .factory = a->weapon,
                                    .attachment = a,
                                    .parent = e,
                                    .model = m,
                                    .handle = a->weapon->handle,
                                    .parent_handle = e->handle,
                                    .resource = *r,
                                    .parent_resource = e->resource,
                                    .md = m->script};
  return r601_shield_effect_live(out);
}
static unsigned r203_shield_effect_count(unsigned index)
{return index==0x64||index==0x65?6:index==0x62||index==0x63?16:index==0x77||index==0x78?7:index==0x93||index==0x94?5:0;}
static unsigned r203_shield_effect_index(const gh_actor_model*m)
{
 if(!m||!m->root.bytes)return 0;const unsigned phase=m->root.bytes[0x2f6]&~1u;
 return (phase==2?0x64u:phase==4?0x62u:phase==6?0x77u:phase==14?0x93u:0u)+(m->root.bytes[0x2f7]?1u:0u);
}
static unsigned r203_shield_effect_row_index(const gh_game_effects*effects,gh_effect_view row)
{
  /* Original CORE EFF1/TBL1 bank58: every byte of six rows per
   *normal/Heat table. Captured handles/epochs own the later trail. */
  if (effects && row.bytes && row.size == 0x2f0) {
    static const uint64_t hashes[2][6] = {
        {UINT64_C(0x1ff69d26735ad12c), UINT64_C(0x5497e6022bcb1cc2), UINT64_C(0xfae842003eab0636),
         UINT64_C(0x5f47f454cd9b2695), UINT64_C(0x58dbd2375074e9e8), UINT64_C(0xb5c0ba1f8fd8353f)},
        {UINT64_C(0xd2affde601e8d0de), UINT64_C(0xa19de5047f23a795), UINT64_C(0x534a988fbf3f7bce),
         UINT64_C(0x8a287c0ab471674e), UINT64_C(0x6bff70ef24133ae3), UINT64_C(0xb266c4846f5ced57)}};
    for (unsigned hot = 0; hot < 2; hot++) {
      gh_effect_view est;
      if (gh_effect_est_at_00306030(effects, 0x58, 0x64 + hot, &est) || !est.bytes ||
          est.size != 16 + 6 * 0x2f0 || w(est.bytes + 4) != 6)
        continue;
      for (unsigned i = 0; i < 6; i++)
        if (row.bytes == est.bytes + 16 + i * 0x2f0) {
          uint64_t hash = UINT64_C(0xcbf29ce484222325);
          for (unsigned j = 0; j < 0x2f0; j++)
            hash = (hash ^ row.bytes[j]) * UINT64_C(0x100000001b3);
          return hash == hashes[hot][i] ? 0x64 + hot : 0;
        }
    }
  }

  static const struct {
    unsigned index, count;
    uint32_t head[16], flags[16];
    uint8_t type[16], part[16], texture[16];
  } known[] = {{0x62,
                16,
                {0x1e3e8010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u, 0x1ef68010u,
                 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u,
                 0x1ef68010u, 0x1ef60010u},
                {0x00800000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00800000u, 0x00c00000u, 0x00c00000u,
                 0x00c00000u, 0x00800000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00800000u, 0x00c00000u,
                 0x00c00000u, 0x00c00000u},
                {9, 26, 26, 26, 9, 26, 26, 26, 9, 26, 26, 26, 9, 26, 26, 26},
                {9, 4, 4, 3, 9, 4, 4, 3, 9, 4, 4, 3, 9, 4, 4, 3},
                {15, 132, 132, 7, 15, 132, 132, 7, 15, 132, 132, 7, 15, 132, 132, 7}},
               {0x63,
                16,
                {0x1e3e8010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u, 0x1ef68010u,
                 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u,
                 0x1ef68010u, 0x1ef60010u},
                {0x00800000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00800000u, 0x00c00000u, 0x00c00000u,
                 0x00c00000u, 0x00800000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00800000u, 0x00c00000u,
                 0x00c00000u, 0x00c00000u},
                {9, 26, 26, 26, 9, 26, 26, 26, 9, 26, 26, 26, 9, 26, 26, 26},
                {9, 4, 4, 3, 9, 4, 4, 3, 9, 4, 4, 3, 9, 4, 4, 4},
                {15, 132, 132, 7, 15, 132, 132, 7, 15, 132, 132, 7, 15, 132, 132, 7}},
               {0x77,
                7,
                {0x1e3e8010u, 0x1e3e8010u, 0x1ef68010u, 0x1efe0010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u},
                {0x00800000u, 0x00800000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00c00000u},
                {9, 9, 26, 26, 26, 26, 26},
                {9, 9, 9, 9, 4, 4, 3},
                {15, 132, 7, 132, 132, 132, 7}},
               {0x78,
                7,
                {0x1e3e8010u, 0x1e3e8010u, 0x1ef68010u, 0x1efe0010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u},
                {0x00800000u, 0x00800000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00c00000u},
                {9, 9, 26, 26, 26, 26, 26},
                {9, 9, 9, 9, 4, 4, 3},
                {15, 132, 7, 132, 132, 132, 7}},
               {0x93,
                5,
                {0x1e3e8010u, 0x1ef68010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u},
                {0x00800000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00c00000u},
                {9, 26, 26, 26, 26},
                {9, 9, 4, 4, 4},
                {15, 7, 132, 132, 7}},
               {0x94,
                5,
                {0x1e3e8010u, 0x1ef68010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u},
                {0x00800000u, 0x00c00000u, 0x00c00000u, 0x00c00000u, 0x00c00000u},
                {9, 26, 26, 26, 26},
                {9, 9, 4, 4, 4},
                {15, 7, 132, 132, 7}}};
  if (!effects || !row.bytes || row.size != 0x2f0)
    return 0;
  for (unsigned j = 0; j < sizeof(known) / sizeof(known[0]); j++) {
    gh_effect_view est;
    if (gh_effect_est_at_00306030(effects, 0x58, known[j].index, &est) || !est.bytes ||
        est.size != 16 + known[j].count * 0x2f0 || w(est.bytes + 4) != known[j].count)
      continue;
    const uintptr_t first = (uintptr_t)(est.bytes + 16), at = (uintptr_t)row.bytes;
    if (at < first || at - first >= known[j].count * 0x2f0 || (at - first) % 0x2f0)
      continue;
    const unsigned i = (unsigned)((at - first) / 0x2f0);
    return w(row.bytes) == known[j].head[i] && w(row.bytes + 4) == known[j].flags[i] &&
                   row.bytes[0x133] == known[j].type[i] && row.bytes[0xbe] == known[j].part[i] &&
                   row.bytes[0x12e] == known[j].texture[i] && !row.bytes[0x128] && !row.bytes[0x136]
               ? known[j].index
               : 0;
  }
  return 0;
}
static int r601_shield_effect_row(const gh_game_effects*e,gh_effect_view row)
{return r203_shield_effect_row_index(e,row)!=0;}
static int r601_shield_effect_request(const gh_effect_create_call *c)
{
  return c && c->configuration_model && c->request.bank == 0x58 && r203_shield_effect_count(c->request.index) &&
         !c->request.mode && c->request.selector == -1;
}
gh_effect_status gh_effect_create_shield_wait_002a8608(gh_effect_create_call *c,
                                                       const gh_actor_model *model)
{
  r601_shield_effect_owner owner;
  if (!r601_shield_effect_birth(model, &owner))
    return GH_EFFECT_UNSUPPORTED;
  const gh_effect_create_request request = {
      .bank = 0x58, .index = 0x93, .actor = &owner.factory->object.view, .mode = 0, .selector = -1};
  const gh_effect_status status = gh_effect_create_begin(c, &request);
  if (!status)
    c->configuration_model = model;
  return status;
}
