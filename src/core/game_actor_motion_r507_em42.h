#ifndef GH_GAME_ACTOR_MOTION_R507_EM42_H
#define GH_GAME_ACTOR_MOTION_R507_EM42_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r507_em42_word(const void *p)
{
  uint32_t x;
  memcpy(&x, p, 4);
  return x;
}
/* Physical EM1A MD0, selected as logical242 by its original EMS/TXE.
 * The exact stage5 rows distinguish it from native EM42 and EM43. */
static inline int gh_r507_em42_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x507 || e->b.work != b->work || m->work != b->work ||
      e->request.object_kind != 0x21a || e->request.dependency_kind != 0x242 ||
      e->request.dependency_flags || !gh_enemy_stage5_is_cem00_entry(&e->request, 0x507) || !e->published ||
      m != &e->initialize.model.model || e->initialize.model.occurrence != 0 || m->part_count != 40 ||
      m->native_identity != m || !m->ready || !m->parts_ready || !m->root.bytes ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x21a ||
      !e->resource.file_extent_known || e->resource.file_extent != 5870656u ||
      e->resource.size < 5870656u || b->resource != e->resource.bytes || b->resource_bytes != 5870656u ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r507_em42_word(p + 0x1644) == e->request.flags && gh_r507_em42_word(p + 0x1648) == 0x242 &&
         !gh_r507_em42_word(p + 0x164c) && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number &&
         (unsigned)(p[0x640] | p[0x641] << 8) == e->request.entry_number &&
         (gh_r507_em42_word(p + 0x2fc) >> 16) == 0x21a && gh_r507_em42_word(p + 0x564) == 0x242 &&
         !p[0x17c3];
}
/*436690[0/2/4/6]->218D04;4366E0[242-202]->218DF0.
 * After mode4 arrival436D00[242-202]->219BE4 restores35CC. */
static inline int gh_r507_em42_follow_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r507_em42_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const uint32_t mode = gh_r507_em42_word(p + 0x16c4);
  if ((gh_r507_em42_word(p + 0x2f4) & 0xffffu) != 0x1300 || p[0x2f7] ||
      (mode != 0 && mode != 2 && mode != 4 && mode != 6))
    return 0;
  unsigned row;
  if (p[0x2f6] <= 1)
    row = 0x35e4;
  else if (mode == 4 && (p[0x2f6] == 10 || p[0x2f6] == 11))
    row = 0x35cc;
  else
    return 0;
  return mot == gh_r507_em42_word(b->resource + row) && seq == gh_r507_em42_word(b->resource + row + 4);
}
#endif
