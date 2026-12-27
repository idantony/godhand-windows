#ifndef GH_R200_SQUARE_H
#define GH_R200_SQUARE_H
#include "game_actor_motion_arena_boss.h"
#include "game_actor_sequence.h"
#include "game_enemy_row2.h"
#include "game_enemy_model.h"
static inline uint32_t gh_r200_square_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline int gh_r200_square_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->work || b->work->room != 0x200 ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *a = b->model->root.bytes;
  return gh_enemy201_is_r200_entry(&e->request, 0x200) && e->request.entry_number == 1 &&
         e->request.dependency_kind == 0x202 && !e->request.flags && !e->request.dependency_flags &&
         b->model == &e->initialize.model.model && b->model->root.size >= 0x17d0 &&
         a == e->object.view.bytes && gh_r200_square_word(a + 0x564) == 0x202 &&
         gh_r200_square_word(a + 0x1648) == 0x202 && !gh_r200_square_word(a + 0x164c) && a[0x1651] == 1 &&
         a[0x640] == 1 && !a[0x641] && !a[0x1650] && a[0x17c3] <= 1 && b->resource == e->resource.bytes &&
         b->resource_bytes == 5101120u && b->resource_bytes == e->resource.file_extent &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known;
}
static inline unsigned gh_r200_square_row(const gh_actor_motion *m)
{
  if (!m || !gh_r200_square_resource(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *a = m->b.model->root.bytes;
  uint16_t count, flags;
  const uint8_t *interval = gh_twin_sample_intervals(m, a, 1, &count, &flags);
  if (m->flags != 2u * a[0x17c3] || !interval ||
      gh_actor_sequence_interval_mask(interval, count, m->sequence_time, m->sequence_window) != flags)
    return 0;
  /* All literal213..21FD50 own short pairs in EM01.DAT. The last
  * column distinguishes the original+4 and+8 sequence candidates. */
  static const unsigned rows[][5] = {{0x69c, 137, 5, 10, 4}, {0x6a4, 64, 5, 10, 4}, {0x6a4, 64, 5, 10, 8},
                                     {0x6b0, 123, 6, 10, 4}, {0x6dc, 81, 4, 10, 4}, {0x6dc, 81, 4, 10, 8},
                                     {0x6f4, 64, 4, 10, 4},  {0x6f4, 64, 4, 10, 8}, {0x774, 11, 0, 2, 4},
                                     {0x77c, 11, 0, 2, 4}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (m->motion.frames == rows[i][1] && count == rows[i][2] && m->blend_frames == rows[i][3] &&
        m->motion.offset == gh_r200_square_word(m->b.resource + rows[i][0]) &&
        m->sequence_offset == gh_r200_square_word(m->b.resource + rows[i][0] + rows[i][4]))
      return rows[i][0];
  return 0;
}
static inline int gh_r200_square_paid(const gh_actor_motion_bindings *b, int debit_ready)
{
  if (!gh_r200_square_resource(b))
    return 0;
  const uint8_t *a = b->model->root.bytes;
  const unsigned hp = (gh_r200_square_word(a + 0x548) >> 16);
  return (gh_r200_square_word(a + 0x2f4) & 65535u) == 1 && a[0x2f6] <= 3 && !a[0x2f7] && hp &&
         gh_r200_square_word(a + 0x17b4) == 3 &&
         gh_r200_square_word(a + 0x17ac) == (debit_ready ? hp : hp + 3u) &&
         gh_r200_square_word(a + 0x17ac) <= (gh_r200_square_word(a + 0x548) & 65535u);
}
static inline int gh_r200_square_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                            uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || blend != 2 || !gh_r200_square_paid(b, 0) || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  for (unsigned row = 0x774; row <= 0x77c; row += 8)
    if (mo == gh_r200_square_word(b->resource + row) && se == gh_r200_square_word(b->resource + row + 4))
      return 1;
  return 0;
}
/* Original24C3C8 binds the real11-frame recoil before Step. The old
 * sampled SEQ mask/cursor need not already belong to the new pair. */
static inline int gh_r200_square_recoil_bound(const gh_actor_motion *m)
{
  return m && m->motion.frames == 11 &&
         gh_r200_square_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                   m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
