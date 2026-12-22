#ifndef GH_R803_EM1C_TAKE19_H
#define GH_R803_EM1C_TAKE19_H
#include "game_actor_motion_r203_shield_combo.h"
#include "game_actor_motion_r702_native.h"
/*Runtime21C and22C share43E860->24FF2C,43EA40->250558,
 *443CA0[emNo-205]->25F02C. Keep the distinct shield owner receipt. */
static inline int gh_r803_em1c_take19_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r803_shield_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return b->model->part_count == 41 && e->resource.kind == 0x244 && e->resource.file_extent == 5387008u &&
         e->resource.file_extent <= e->resource.size && gh_r702_word(p + 0x1644) == e->request.flags &&
         gh_r702_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r702_word(p + 0x164c) == e->request.dependency_flags && p[0x1651] == e->request.entry_number;
}
static inline int gh_r803_em1c_take19_pair(const gh_actor_motion *m, const uint8_t *incoming)
{
  if (!m || !gh_r803_em1c_take19_binding(&m->b) || m->start_frame_bits || m->blend_frames != 10 || m->flags)
    return 0;
  if (incoming && incoming != m->b.model->root.bytes)
    return 0;
  const uint32_t state = incoming ? gh_r702_word(incoming + 0x2f4) : 0;
  /* The shield attack and combo selectors use a second sequence at row+8. */
  static const struct {
    uint32_t state;
    unsigned row;
    int alternate;
  } sources[] = {{0x11500, 0x114c, 1}, {0x11500, 0x1158, 1}, {0x11500, 0x1164, 1}, {0x11600, 0x1140, 1},
                 {0x11600, 0x117c, 1}, {0x14b00, 0x1544, 1}, {0x16c00, 0x13e8, 0}, {0x16c00, 0x13f0, 0}};
  for (unsigned i = 0; i < sizeof sources / sizeof sources[0]; i++) {
    if (incoming && state != sources[i].state)
      continue;
    const unsigned row = sources[i].row;
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row) ||
        (sources[i].alternate && m->motion.offset == gh_r702_word(m->b.resource + row) &&
         m->sequence_offset == gh_r702_word(m->b.resource + row + 8)))
      return 1;
  }
  return 0;
}
#endif
