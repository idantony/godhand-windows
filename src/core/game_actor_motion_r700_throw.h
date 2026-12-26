#ifndef GH_GAME_ACTOR_MOTION_R700_THROW_H
#define GH_GAME_ACTOR_MOTION_R700_THROW_H
#include "game_actor_motion_r701_em26.h"
#include "game_om_initialize.h"
#include "game_om_frame.h"
/* Walking is unarmed.34/36's6E4/6E8 instead name real held OM364s. */
static inline int gh_r700_em0f_throw_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r700_wave_resource(b))
    return 0;
  const gh_actor_model *m = b->model;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = m->root.bytes;
  if (e->request.dependency_kind != 0x20f || e->request.dependency_flags || p[0x17c3] > 1 ||
      gh_r702_word(p + 0x6ec) || gh_r702_word(p + 0x6f0) || gh_r702_word(p + 0x708))
    return 0;
  const gh_room_pools *pools = e->b.pools;
  if (!pools || !pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity)
    return 0;
  for (unsigned hand = 0; hand < 2; hand++) {
    const uint32_t handle = gh_r702_word(p + 0x6e4 + hand * 4);
    if (!handle)
      continue;
    if (hand && handle == gh_r702_word(p + 0x6e4))
      return 0;
    int found = 0;
    for (size_t i = 0; i < pools->object_slots; i++) {
      const gh_room_object_binding *slot = pools->objects + i;
      if (slot->kind != GH_ROOM_OBJECT_OM || slot->handle != handle || !slot->owner || !slot->object)
        continue;
      const gh_om_factory *f = slot->owner;
      const gh_om_object *o = slot->object;
      const gh_om364_state *s = (const gh_om364_state *)o->initialization;
      if (f->bindings.pools != pools || f->bindings.work != e->b.work || !o->registered ||
          !o->runtime_created || o->runtime_kind != 0x364 || o->runtime_resource_id != 0xffff ||
          o->handle != handle || o->source.bytes || !s || s->setup_stage != 8 || s->common.object != o ||
          s->parent != m || s->parent_handle != e->handle || !o->view.bytes || o->view.size != 0x680 ||
          o->view.original_vtable214 != 0x4282f0 || gh_r702_word(o->view.bytes + 0x214) != 0x4282f0 ||
          gh_r702_word(o->view.bytes + 0x600) != e->handle ||
          gh_r702_word(o->view.bytes + 0x604) != (hand ? 16u : 10u) || !o->resource_manager ||
          !o->resource.file_extent_known || o->resource.kind != 0x364 || !o->resource.file_extent ||
          o->resource.file_extent > o->resource.size ||
          gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                          o->resource.file_extent))
        return 0;
      gh_actor_model *canonical = NULL;
      if (gh_om_factory_model_at(f, handle, &canonical) || canonical != &s->common.model ||
          canonical->root.bytes != o->view.bytes || canonical->pools != pools ||
          canonical->work != e->b.work)
        return 0;
      found = 1;
      break;
    }
    if (!found)
      return 0;
  }
  return 1;
}
/*22AE20/22B3EC's issued release1 call remains the same receiver
 *after20A178 replaces34/36 with0301, until24C0F0 releases both hands. */
/* 22AE18 and 22B40C use start0/blend3, original276468 mirror.
 * 2A8578 raw t1=0 invokes2A84A8 before binding (typed release1). */
static inline int gh_r700_em0f_throw_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em0f_throw_binding(b) || start || blend != 3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (flags != 2u * p[0x17c3])
    return 0;
  const unsigned action = ((unsigned)p[0x2f4] | (unsigned)p[0x2f5] << 8);
  unsigned row;
  if (action == 0x3400 && !p[0x2f6] && p[0x2f7] <= 1)
    row = p[0x2f7] ? 0xdd0 : 0xdc4;
  else if (action == 0x3600 && !(p[0x2f6] & 1u) && p[0x2f6] <= 4 && !p[0x2f7])
    row = 0xddc + 4u * p[0x2f6];
  else
    return 0;
  return mot == gh_r702_word(b->resource + row) &&
         (seq == gh_r702_word(b->resource + row + 4) ||
          (row == 0xdc4 && seq == gh_r702_word(b->resource + row + 8)));
}
static inline unsigned gh_r700_em0f_throw_issued_call(const gh_actor_motion *m)
{
  if (!m || !gh_r700_em0f_throw_binding(&m->b) || m->b.model->motion_owner != m || !m->bound ||
      !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const unsigned rows[] = {0xdc4, 0xdd0, 0xddc, 0xde4, 0xdec};
  for (unsigned i = 0; i < 5; i++)
    if (m->motion.offset == gh_r702_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 4) ||
         (!i && m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 8))))
      return rows[i];
  return 0;
}
#endif
