#ifndef GH_GAME_ACTOR_MOTION_R701_LONG_H
#define GH_GAME_ACTOR_MOTION_R701_LONG_H
#include "game_enemy_entry.h"
#include <string.h>
static inline uint32_t gh_r701_long_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
/* The registered EM1D/MD4 lifetime is also the lender of PL00+694.
 * is_long_grab_lender retains its immutable EMS, MD and source generation. */
static inline int gh_r701_em16_long_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !b->work || (b->work->room != 0x501 && b->work->room != 0x701) ||
      !b->model || b->model->work != b->work || b->model->native_identity != b->model ||
      !gh_enemy_entry_model_is_long_grab_lender(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  /*Same original2363E8 alignment/loop/release rows in R501's own
   *pack217/MD3 EM03. The lender certificate retains its exact rewritten
   *EMS[1]#2 identity; no generic room or arbitrary enemy admission. */
  const int scope =
      e &&
      ((b->work->room == 0x701 && e->request.object_kind == 0x21d && e->request.dependency_kind == 0x216) ||
       (b->work->room == 0x501 && e->request.object_kind == 0x217 && e->request.dependency_kind == 0x203 &&
        e->request.entry_number == 2));
  return scope && e->b.work == b->work && b->model == &e->initialize.model.model &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known;
}

/*2363E8: initial alignment7E8, loop7D8, release7E0 or dead-player7F0.
 * Odd phases retain the C1 issued by the preceding even phase. */
static inline int gh_r701_em16_long_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                               size_t candidate, uint32_t start, uint32_t blend,
                                               uint16_t flags)
{
  if (!gh_r701_em16_long_binding(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned phase = p[0x2f6];
  if ((gh_r701_long_word(p + 0x2f4) & 65535u) != 0x4e00 || phase > 7 || p[0x2f7] ||
      blend != (phase < 4 ? 0u : 3u))
    return 0;
  const size_t row = phase < 2 ? 0x7e8 : phase < 4 ? 0x7d8 : 0x7e0;
  const uint8_t *r = b->resource;
  return (motion == gh_r701_long_word(r + row) && candidate == gh_r701_long_word(r + row + 4)) ||
         ((phase == 4 || phase == 5) && motion == gh_r701_long_word(r + 0x7f0) &&
          candidate == gh_r701_long_word(r + 0x7f4));
}
#endif
