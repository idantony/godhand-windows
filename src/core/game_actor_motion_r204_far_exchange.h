#ifndef GH_GAME_ACTOR_MOTION_R204_FAR_EXCHANGE_H
#define GH_GAME_ACTOR_MOTION_R204_FAR_EXCHANGE_H
#include "game_actor_motion.h"
#include "game_enemy_actor.h"
#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include "game_enemy_placement_flags.h"
#include <string.h>
static inline uint32_t gh_r204_far_word(const uint8_t *p)
{
  uint32_t x;
  memcpy(&x, p, 4);
  return x;
}
static inline unsigned gh_r204_far_half(const uint8_t *p)
{
  uint16_t x;
  memcpy(&x, p, 2);
  return x;
}
/* The authored205/200 request with dependency flag1 publishes native227.
 * This certificate mirrors r204_far_exchange; it never admits another room. */
static inline int gh_r204_far_exchange_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_bundle_entry md;
  if (!e || m != &e->initialize.model.model || m->native_identity != m || !b->work ||
      b->work->room != 0x204 || m->work != b->work || e->b.work != b->work ||
      e->request.object_kind != 0x205 || e->request.entry_number != 12 ||
      e->request.dependency_kind != 0x200 || e->request.dependency_flags != 1 || e->request.appearance ||
      !gh_enemy205_is_r204_entry(&e->request, 0x204) || e->initialize.model.occurrence ||
      e->resource.kind != 0x205 || !e->resource.file_extent_known || e->resource.file_extent != 5064320u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_entry_has_exchange_item(e) || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || m->root.bytes != e->object.view.bytes ||
      m->root.size < 0x1978 || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_pools || b->borrowed_resource_handle || b->borrowed_resource_snapshot_known ||
      gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 0, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size)
    return 0;
  const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)e;
  const uint8_t *p = m->root.bytes;
  return a->stage == 13 && m->motion_owner == &a->motion.motion && m->pools == e->b.pools &&
         gh_r204_far_half(p + 0x2fe) == 0x205 && gh_r204_far_word(p + 0x564) == 0x227 &&
         gh_r204_far_half(p + 0x640) == 12 && !p[0x1650] && p[0x1651] == 12 &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r204_far_word(p + 0x1644)) &&
         gh_r204_far_word(p + 0x1648) == 0x200 && gh_r204_far_word(p + 0x164c) == 1 &&
         !gh_r204_far_word(p + 0x6ec) && !gh_r204_far_word(p + 0x6f0) && !gh_r204_far_word(p + 0x708) &&
         !gh_enemy_timers_held_weapon(&a->timers) && !gh_enemy_timers_room_weapon(&a->timers);
}
static inline int gh_r204_far_exchange_attack_pair(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq)
{
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x6b8};
  for (unsigned i = 0; i < 8; i++)
    if (mot == gh_r204_far_word(b->resource + rows[i]) &&
        ((i != 7 && seq == gh_r204_far_word(b->resource + rows[i] + 4)) ||
         seq == gh_r204_far_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r204_far_exchange_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                  uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r204_far_exchange_resource(b) || start || blend != 10 || flags || b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r204_far_half(p + 0x2f4);
  if (p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (state == 0x1500)
    return gh_r204_far_exchange_attack_pair(b, mot, seq);
  if (state == 0x6b00 || state == 0x6c00) {
    static const uint16_t rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
    for (unsigned i = 0; i < 6; i++)
      if ((state == 0x6c00 || i != 4) && mot == gh_r204_far_word(b->resource + rows[i]) &&
          seq == gh_r204_far_word(b->resource + rows[i] + 4))
        return 1;
  }
  return 0;
}
static inline int gh_r204_far_exchange_attack_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r204_far_exchange_resource(&m->b) || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags || m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0) ||
      !gh_r204_far_exchange_attack_pair(&m->b, m->motion.offset, m->sequence_offset))
    return 0;
  gh_motion_view clip;
  return !gh_motion_open_mtb3(m->b.resource, m->b.resource_bytes, m->motion.offset, &clip) &&
         clip.frames == m->motion.frames && clip.count == m->motion.count && clip.flags == m->motion.flags;
}
#endif
