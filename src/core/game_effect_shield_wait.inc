#include "game_actor_motion_r203_shield_combo.h"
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
  const int r203=e&&e->b.work&&e->b.work->room==0x203&&m->external_parent->motion_owner&&
      gh_actor_motion_r203_em1c_binding(&m->external_parent->motion_owner->b);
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
  if (!parent || (r203?(w(ep+0x2f4)!=0x00011600u||gh_r203_shield_combo_pair(parent)!=0x117c):
      (w(ep + 0x2f4) != 0x39300 || !gh_actor_motion_matches_enemy_call(e, parent, 0, 1, 0) ||
      parent->blend_frames != 10 || parent->flags || e->resource.file_extent < 0x11b8 ||
      parent->motion.offset != w(e->resource.bytes + 0x11a8) || parent->sequence_offset != w(e->resource.bytes + 0x11b4))) ||
      (r203?(p[0x2f7]>1||w(p+0x2f4)!=(p[0x2f7]?0x01040600u:0x00040600u)):w(p + 0x2f4) != 0x000e0600u) ||
      h(p + 0x570) || w(p + 0x574) != 2 ||
      !gh_registered_equipment_resource(a->weapon, &(gh_object_view){0}) || r->file_extent < 0x44 ||
      !motion->bound || !motion->complete || (!r203&&motion->sequence_valid) ||
      motion->sequence_offset != (r203&&p[0x2f7]?w(r->bytes+0x20):SIZE_MAX) || motion->b.model != m || motion->b.work != e->b.work ||
      motion->b.resource != r->bytes || motion->b.resource_bytes != r->file_extent ||
      motion->motion.offset != w(r->bytes + (r203?0x1c:0x40)) || !call->complete || !call->release_previous ||
      call->model != m || call->work != e->b.work || call->resource != r->bytes ||
      call->resource_bytes != r->file_extent || call->motion_offset != motion->motion.offset ||
      call->candidate_offset != motion->sequence_offset || call->start_frame_bits || call->blend_frames || call->flags)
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
static unsigned r203_shield_effect_row_index(const gh_game_effects *effects, gh_effect_view row)
{
  static const uint32_t heads[2][16] = {
      {0x1e3e8010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u, 0x1ef68010u,
       0x1ef60010u, 0x1e3e8010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u,
       0x1ef68010u, 0x1ef60010u},
      {0x1e3e8010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u, 0x1ef68010u,
       0x1ef60010u, 0x1e3e8010u, 0x1ef60010u, 0x1ef68010u, 0x1ef60010u, 0x1e3e8010u, 0x1ef60010u,
       0x1ef68010u, 0x1ef60010u}};
  if (!row.bytes || row.size != 0x2f0)
    return 0;
  for (unsigned index = 0x62; index <= 0x63; index++) {
    gh_effect_view est;
    if (gh_effect_est_at_00306030(effects, 0x58, index, &est) || !est.bytes ||
        est.size != 16 + 16 * 0x2f0 || w(est.bytes + 4) != 16)
      continue;
    const uintptr_t first = (uintptr_t)(est.bytes + 16), at = (uintptr_t)row.bytes;
    if (at < first || at - first >= 16 * 0x2f0 || (at - first) % 0x2f0)
      continue;
    const unsigned i = (unsigned)((at - first) / 0x2f0), part = i % 4 == 0 ? 9
                                                                : i % 4 == 3
                                                                    ? (index == 0x63 && i == 15 ? 4 : 3)
                                                                    : 4;
    return w(row.bytes) == heads[index - 0x62][i] && w(row.bytes + 4) == (i % 4 ? 0xc00000u : 0x800000u) &&
                   row.bytes[0xbe] == part && row.bytes[0x133] == (i % 4 ? 0x1a : 9) &&
                   row.bytes[0x12e] == (i % 4 == 0   ? 15
                                        : i % 4 == 3 ? 7
                                                     : 132) &&
                   !row.bytes[0x128] && !row.bytes[0x136]
               ? index
               : 0;
  }
  return 0;
}

static int r601_shield_effect_row(const gh_game_effects *effects, gh_effect_view row)
{
  if(r203_shield_effect_row_index(effects,row))return 1;
  gh_effect_view est;
  if (!row.bytes || row.size != 0x2f0 || gh_effect_est_at_00306030(effects, 0x58, 0x93, &est) ||
      !est.bytes || est.size != 16 + 5 * 0x2f0 || w(est.bytes + 4) != 5)
    return 0;
  static const uint32_t headers[] = {0x1e3e8010, 0x1ef68010, 0x1ef60010, 0x1ef68010, 0x1ef60010};
  static const uint8_t parts[] = {9, 9, 4, 4, 4}, textures[] = {15, 7, 132, 132, 7};
  for (unsigned i = 0; i < 5; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0)
      return w(row.bytes) == headers[i] && w(row.bytes + 4) == (i ? 0x00c00000u : 0x00800000u) &&
             row.bytes[0xbe] == parts[i] && row.bytes[0x133] == (i ? 0x1a : 9) &&
             row.bytes[0x12e] == textures[i] && !row.bytes[0x128] && !row.bytes[0x136];
  return 0;
}
static int r601_shield_effect_request(const gh_effect_create_call *c)
{
  return c && c->configuration_model && c->request.bank == 0x58 && (c->request.index == 0x93 || c->request.index == 0x62 || c->request.index == 0x63) &&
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
