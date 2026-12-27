#ifndef GH_GAME_ACTOR_MOTION_R204_3B7_DEATH_H
#define GH_GAME_ACTOR_MOTION_R204_3B7_DEATH_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_enemy_placement_flags.h"
#include <string.h>
static inline uint32_t gh_r204_death_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r204_death_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
/* Retain the registered MD0/MD4 owner after 26B228 ends its attachment. */
static inline int gh_r204_3b7_death_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x204 || m != &e->initialize.model.model ||
      m->native_identity != m || m->work != b->work || e->b.work != b->work || !m->root.bytes ||
      m->root.size < 0x1978 || m->root.bytes != e->object.view.bytes ||
      !gh_enemy205_is_r204_entry(&e->request, 0x204) ||
      !((!e->request.entry_number && e->request.dependency_kind == 0x202 &&
         e->initialize.model.occurrence == 4) ||
        ((e->request.entry_number == 3 || e->request.entry_number == 4) &&
         e->request.dependency_kind == 0x200 && !e->initialize.model.occurrence)) ||
      e->request.dependency_flags || e->request.appearance || e->resource.kind != 0x205 ||
      !e->resource.file_extent_known || e->resource.file_extent != 5064320u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_entry_model_requests_weapon(m, 0x3b7) || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r204_death_half(p + 0x2fe) == 0x205 &&
         gh_r204_death_word(p + 0x564) == e->request.dependency_kind &&
         gh_r204_death_half(p + 0x640) == e->request.entry_number && !p[0x1650] &&
         p[0x1651] == e->request.entry_number &&
         gh_enemy_placement_flags_match(e->request.flags, gh_r204_death_word(p + 0x1644)) &&
         gh_r204_death_word(p + 0x1648) == e->request.dependency_kind && !gh_r204_death_word(p + 0x164c) &&
         !gh_r204_death_half(p + 0x54a) && gh_r204_death_word(p + 0x17ac) > 0 &&
         gh_r204_death_word(p + 0x17ac) <= 3 && p[0x17c3] <= 1 &&
         (gh_r204_death_word(p + 0x17b4) == 3 ||
          (e->request.dependency_kind == 0x200 && gh_r204_death_word(p + 0x17b4) == 6)) &&
         p[0x2f4] == 2 && (p[0x2f5] == 0 || p[0x2f5] == 2) && !p[0x2f7];
}
static inline int gh_r204_3b7_death_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!gh_r204_3b7_death_resource(b) || start || blend != 5 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  return (mot == gh_r204_death_word(b->resource + 0x338) &&
          seq == gh_r204_death_word(b->resource + 0x33c)) ||
         (mot == gh_r204_death_word(b->resource + 0x340) && seq == gh_r204_death_word(b->resource + 0x344));
}
static inline int gh_r204_3b7_death_bound(const gh_actor_motion *m)
{
  if (!m ||
      !gh_r204_3b7_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags) ||
      !m->bound || !m->complete || !m->sequence_valid)
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  const unsigned frames = m->motion.offset == gh_r204_death_word(m->b.resource + 0x338) ? 41u : 39u;
  return m->motion.frames == frames && c->complete && c->release_previous == 1 && c->model == m->b.model &&
         c->work == m->b.work && c->resource == m->b.resource && c->resource_bytes == m->b.resource_bytes &&
         c->motion_offset == m->motion.offset && c->candidate_offset == m->sequence_offset &&
         !c->start_frame_bits && c->blend_frames == 5 && c->flags == m->flags;
}
#endif
