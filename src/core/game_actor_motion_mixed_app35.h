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
/* 439DC0[22C-202] ->235444; both23549C/2354E4 bind with mirror2. */
static inline int gh_mixed_803_grab_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                               size_t candidate, uint32_t start, unsigned blend,
                                               uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || b->work != m->work || b->work->room != 0x803 ||
      m != &e->initialize.model.model || !gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x22c) || e->request.appearance != 35 ||
      !gh_enemy_entry_model_has_registered_resource(m) || m->root.bytes != e->object.view.bytes ||
      m->root.size <= 0x17c3 || b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_handle || b->borrowed_resource_entry || b->borrowed_resource_pools || start ||
      blend != 10 || flags != 2)
    return 0;
  const uint8_t *p = m->root.bytes;
  uint32_t state, dep;
  memcpy(&state, p + 0x2f4, 4);
  memcpy(&dep, p + 0x564, 4);
  if ((state & 0xffffu) != 0x4b00 || p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x1650] != 35 || p[0x17c3] != 1 ||
      dep != 0x22c)
    return 0;
  const unsigned row = p[0x2f7] ? 0x1494 : 0x1460;
  uint32_t pair[3];
  if (e->resource.file_extent < row + sizeof(pair))
    return 0;
  memcpy(pair, b->resource + row, sizeof(pair));
  return motion == pair[0] && (candidate == pair[1] || candidate == pair[2]);
}
/* 232500 original21C uses1134 or1158, with rank5 alternateSEQ. */
static inline int gh_mixed_803_wide_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                               size_t candidate, uint32_t start, unsigned blend,
                                               uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || b->work != m->work || b->work->room != 0x803 ||
      m != &e->initialize.model.model || !gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x21c) || e->request.appearance != 35 ||
      !gh_enemy_entry_model_has_registered_resource(m) || m->root.bytes != e->object.view.bytes ||
      m->root.size <= 0x17c3 || b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_handle || b->borrowed_resource_entry || b->borrowed_resource_pools || start ||
      blend != 10 || flags)
    return 0;
  const uint8_t *p = m->root.bytes;
  uint32_t state, dep;
  memcpy(&state, p + 0x2f4, 4);
  memcpy(&dep, p + 0x564, 4);
  if ((state & 0xffffu) != 0x4500 || p[0x2f6] > 1 || p[0x2f7] || p[0x1650] != 35 || p[0x17c3] ||
      dep != 0x21c)
    return 0;
  static const unsigned rows[] = {0x1134, 0x1158};
  for (unsigned i = 0; i < 2; i++) {
    uint32_t pair[3];
    if (e->resource.file_extent < rows[i] + sizeof(pair))
      return 0;
    memcpy(pair, b->resource + rows[i], sizeof(pair));
    if (motion == pair[0] && (candidate == pair[1] || candidate == pair[2]))
      return 1;
  }
  return 0;
}
/* Registered R803 original EM44,437150[244-202] ->21B8B0. */
static inline int gh_mixed_803_em44_melee_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                     size_t candidate, uint32_t start, unsigned blend,
                                                     uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || b->work != m->work || b->work->room != 0x803 ||
      m != &e->initialize.model.model || !gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x244) || e->request.appearance != 35 ||
      !gh_enemy_entry_model_has_registered_resource(m) || m->root.bytes != e->object.view.bytes ||
      m->root.size <= 0x17c3 || b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_handle || b->borrowed_resource_entry || b->borrowed_resource_pools || start ||
      blend != 10 || flags)
    return 0;
  const uint8_t *p = m->root.bytes;
  uint32_t state, dep;
  memcpy(&state, p + 0x2f4, 4);
  memcpy(&dep, p + 0x564, 4);
  if ((state & 0xffffu) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] || p[0x1650] != 35 || p[0x1651] ||
      p[0x17c3] || dep != 0x244)
    return 0;
  static const unsigned rows[] = {0x3684, 0x366c, 0x365c};
  for (unsigned i = 0; i < 3; i++) {
    uint32_t pair[3];
    if (e->resource.file_extent < rows[i] + sizeof(pair))
      return 0;
    memcpy(pair, b->resource + rows[i], sizeof(pair));
    if (motion == pair[0] && (candidate == pair[1] || candidate == pair[2]))
      return 1;
  }
  return 0;
}
static inline int gh_mixed_803_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                          size_t candidate, uint32_t start, unsigned blend, uint16_t flags)
{
  if (b && b->model && b->model->enemy_entry && b->model->work && b->model->work->room == 0x803) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    if (p && b->model->root.size > 0x17c3 && gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) &&
        gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x21c) &&
        gh_enemy_entry_model_has_registered_resource(b->model) && b->resource == e->resource.bytes &&
        b->resource_bytes == e->resource.file_extent && b->resource_bytes >= 0x10e4 &&
        !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
        p[0x2f4] == 0 && p[0x2f5] == 0xa && p[0x2f6] <= 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
        blend == 3 && flags == (0x40u | 2u * p[0x17c3]) && start == (p[0x2f7] ? 0u : 0x40400000u)) {
      uint32_t pair[2];
      memcpy(pair, b->resource + 0x10dc, 8);
      return motion == pair[0] && candidate == pair[1];
    }
  }
  if(gh_mixed_803_grab_parameters(b,motion,candidate,start,blend,flags))return 1;
  if(gh_mixed_803_wide_parameters(b,motion,candidate,start,blend,flags))return 1;
  if(gh_mixed_803_em44_melee_parameters(b,motion,candidate,start,blend,flags))return 1;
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
      p[0x17c3] != ((e->request.flags >> 29) & 1u) || flags != 2u * p[0x17c3])
    return 0;
  /* Original214298 chooses435940/435B40 before inspecting variant at214724.
   * Variant1 suppresses only the trailing rank-based attack retry, not the
   * turn C1. Both native22C turn directions retain start0/blend5/mirror2. */
  if (p[0x2f7] && !((c & 0xffffu) == 0x900 && dep == 0x22c && p[0x2f7] <= 2) &&
      !((c & 0xffffu) == 0x800 && dep == 0x22c && p[0x2f7] == 1))
    return 0;
  if ((c & 0xffffu) == 0x1500 && p[0x2f6] <= 1 && dep == 0x22c && p[0x17c3] == 1 && blend == 10) {
    /* 21BA1C selects the row, 21F5A4 selects its normal or high-heat sequence. */
    static const uint16_t attack_rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
    for (unsigned i = 0; i < sizeof(attack_rows) / sizeof(*attack_rows); i++) {
      uint32_t entry[3];
      if (e->resource.file_extent < attack_rows[i] + sizeof(entry))
        return 0;
      memcpy(entry, b->resource + attack_rows[i], sizeof(entry));
      if (motion == entry[0] && (candidate == entry[1] || candidate == entry[2]))
        return 1;
    }
    return 0;
  }
  /*258DF8 original EM44 body-reaction rows. */
  if ((c & 0xffffu) == 0x1101 && dep == 0x244 && !p[0x2f7] && p[0x2f6] <= 1 && blend == 3) {
    static const unsigned body_rows[] = {0x5f8, 0x600};
    for (unsigned i = 0; i < 2; ++i) {
      uint32_t pair[2];
      if (b->resource_bytes < body_rows[i] + sizeof(pair))
        return 0;
      memcpy(pair, b->resource + body_rows[i], sizeof(pair));
      if (motion == pair[0] && candidate == pair[1])
        return 1;
    }
    return 0;
  }
  if ((c & 0xffffu) == 0x1101 && dep == 0x22c && !p[0x2f7] && p[0x2f6] <= 1 && blend == 3) {
    static const unsigned body_rows[] = {0x1350, 0x1358};
    for (unsigned i = 0; i < 2; i++) {
      uint32_t pair[2];
      if (b->resource_bytes < body_rows[i] + sizeof(pair))
        return 0;
      memcpy(pair, b->resource + body_rows[i], sizeof(pair));
      if (motion == pair[0] && candidate == pair[1])
        return 1;
    }
    return 0;
  }
  unsigned rows[2] = {0}, count = 1;
  if ((c & 0xffffu) == 0 && p[0x2f6] <= 3) {
    rows[0] = dep == 0x244 ? 0x35cc : 0x10a8;
    rows[1] = dep == 0x244 ? 0x35d4 : 0x10b0;
    count = 2;
  } else if (((c & 0xffffu) == 0x6b00 || (c & 0xffffu) == 0x6c00) && p[0x2f6] <= 1 && dep == 0x22c) {
    rows[0] = 0x13e8;
    rows[1] = 0x13f0;
    count = 2;
  } else if ((c & 0xffffu) == 0x1300 && p[0x2f6] <= 1 && dep == 0x244) {
    rows[0] = 0x35d4;
  } else if ((c & 0xffffu) == 0x700 && p[0x2f6] <= 1 &&
             ((dep == 0x22c && p[0x17c3] == 1) || (dep == 0x21c && !p[0x17c3]))) {
    rows[0] = (unsigned)gh_enemy_chase_motion_row_00213ea8(dep);
  } else if ((c & 0xffffu) == 0x900 && p[0x2f6] <= 1 && dep == 0x22c) {
    rows[0] = 0x10e4;
    rows[1] = 0x10ec;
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
