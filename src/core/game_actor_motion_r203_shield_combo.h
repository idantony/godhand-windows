#ifndef GH_GAME_ACTOR_MOTION_R203_SHIELD_COMBO_H
#define GH_GAME_ACTOR_MOTION_R203_SHIELD_COMBO_H
#include "game_actor_motion_arena_boss.h"
#include "game_enemy_row2.h"
/* The R803 app35 shield carrier shares the EM1C shield rows after entry. */
static inline int gh_r803_shield_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !b->work || b->work->room != 0x803 || !b->model || !b->resource ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_actor_model *m = b->model;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = m->root.bytes;
  uint32_t dep, occupied, other;
  if (!e || !p || e->b.work != b->work || m->work != b->work || m != &e->initialize.model.model ||
      m->native_identity != m || m->root.size < 0x1978 || e->object.view.bytes != p ||
      b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes < 0x11b8 ||
      b->borrowed_resource_handle || b->borrowed_resource_entry || b->borrowed_resource_snapshot_known ||
      b->borrowed_resource_pools || b->borrowed_resource_owner || p[0x17c3] || p[0x1650] != 35 ||
      p[0x640] != 2 || p[0x641])
    return 0;
  memcpy(&dep, p + 0x564, 4);
  memcpy(&occupied, p + 0x6ec, 4);
  memcpy(&other, p + 0x6f0, 4);
  return dep == 0x21c && !occupied && !other && gh_enemy_mixed_matches_runtime(&e->request, 0x803, dep) &&
         gh_enemy_entry_model_requests_weapon(m, 0x366);
}
/* 437B80 chooses the short/alternate kick. The shield attack
 * preempts that dispatch. Match the issued sequence across Heat changes. */
static inline unsigned gh_em1c_combo_row(const gh_actor_motion_bindings *b, size_t motion, size_t seq)
{
  static const uint16_t rows[] = {0x1140, 0x117c, 0x11c4};
  for (unsigned i = 0; b && b->resource && i < sizeof(rows) / sizeof(rows[0]); i++) {
    const unsigned row = rows[i];
    if (b->resource_bytes < row + 12)
      continue;
    uint32_t pair[3];
    memcpy(pair, b->resource + row, sizeof(pair));
    if (motion == pair[0] && (seq == pair[1] || seq == pair[2]))
      return row;
  }
  return 0;
}
static inline int gh_r203_shield_combo_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                  size_t seq, uint32_t start, unsigned blend,
                                                  uint16_t flags)
{
  if (!b || (!gh_actor_motion_r203_em1c_binding(b)&&!gh_r803_shield_binding(b)) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x2f5] != 0x16 || p[0x2f7] || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  return gh_em1c_combo_row(b,motion,seq)!=0;
}
static inline int gh_r203_shield_combo_pair(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !m->original_call.complete ||
      !m->original_call.release_previous || m->original_call.start_frame_bits ||
      (!gh_actor_motion_r203_em1c_binding(&m->b)&&!gh_r803_shield_binding(&m->b)) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 10)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x17c3] > 1 || m->flags != 2u * p[0x17c3])
    return 0;
  return (int)gh_em1c_combo_row(&m->b,m->motion.offset,m->sequence_offset);
}
#endif
