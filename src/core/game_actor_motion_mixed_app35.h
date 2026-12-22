#ifndef GH_MIXED_APP35_MOTION_H
#define GH_MIXED_APP35_MOTION_H
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
static int gh_mixed_app35_binding(const gh_actor_motion_bindings *b, unsigned *row)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || b->work != m->work || b->work->room != 0x803 ||
      m != &e->initialize.model.model || !gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->request.appearance != 35 ||
      e->object.view.bytes != m->root.bytes || m->root.size <= 0x17c3 || b->resource != e->resource.bytes ||
      !e->resource.file_extent_known || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_handle || b->borrowed_resource_entry)
    return 0;
  const uint8_t *p = m->root.bytes;
  uint32_t c, dep;
  memcpy(&c, p + 0x2f4, 4);
  memcpy(&dep, p + 0x564, 4);
  if ((c & 0xffffu) != 0x9500 || p[0x2f6] > 5 || p[0x2f7] || p[0x1650] != 35 ||
      p[0x17c3] != ((e->request.flags >> 29) & 1u) ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x803, dep))
    return 0;
  *row = p[0x2f6] >= 4   ? 0x3700
         : p[0x2f6] >= 2 ? 0x36f8
         : dep == 0x22c  ? 0x3710
         : dep == 0x21c  ? 0x3708
                         : 0x36f0;
  return e->resource.file_extent >= *row + 8;
}
static inline int gh_mixed_app35_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                            size_t candidate, uint32_t start, unsigned blend,
                                            uint16_t flags)
{
  unsigned row;
  if (!gh_mixed_app35_binding(b, &row))
    return 0;
  uint32_t mot, seq;
  memcpy(&mot, b->resource + row, 4);
  memcpy(&seq, b->resource + row + 4, 4);
  return !start && blend == (row == 0x36f8 || row == 0x3700 ? 3u : 0u) &&
         flags == 2u * b->model->root.bytes[0x17c3] && motion == mot && candidate == seq;
}
static inline int gh_mixed_803_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                          size_t candidate, uint32_t start, unsigned blend, uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || b->work != m->work || b->work->room != 0x803 ||
      !gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) || m != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m) || m->root.bytes != e->object.view.bytes ||
      m->root.size <= 0x17c3 || b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_handle || b->borrowed_resource_entry || start)
    return 0;
  const uint8_t *p = m->root.bytes;
  uint32_t c, dep;
  memcpy(&c, p + 0x2f4, 4);
  memcpy(&dep, p + 0x564, 4);
  if (!gh_enemy_mixed_matches_runtime(&e->request, 0x803, dep) || p[0x1650] != 35 ||
      p[0x17c3] != ((e->request.flags >> 29) & 1u) || flags != 2u * p[0x17c3] || p[0x2f7])
    return 0;
  unsigned rows[2] = {0}, count = 1;
  if ((c & 0xffffu) == 0 && p[0x2f6] <= 3) {
    rows[0] = dep == 0x244 ? 0x35cc : 0x10a8;
    rows[1] = dep == 0x244 ? 0x35d4 : 0x10b0;
    count = 2;
  } else if ((c & 0xffffu) == 0x800 && p[0x2f6] <= 1) {
    rows[0] = dep == 0x244 ? 0xdc : 0x10cc;
    rows[1] = rows[0] + 8;
    count = 2;
  } else if ((c & 0xffffu) == 0x500 && p[0x2f6] <= 1)
    rows[0] = dep == 0x244 ? 0x35d4 : 0x10b0;
  else if ((c & 0xffffu) == 0x600 && p[0x2f6] <= 1)
    rows[0] = dep == 0x244 ? 0x35e4 : 0x10c0;
  else
    return 0;
  if (blend != ((c & 0xffffu) == 0x800 ? 5u : 10u))
    return 0;
  for (unsigned i = 0; i < count; i++) {
    const unsigned row = rows[i];
    uint32_t mot, seq;
    if (e->resource.file_extent < row + 8)
      return 0;
    memcpy(&mot, b->resource + row, 4);
    memcpy(&seq, b->resource + row + 4, 4);
    if (motion == mot && candidate == seq)
      return 1;
  }
  return 0;
}
#endif
