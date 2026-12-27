#ifndef GH_GAME_ACTOR_MOTION_R200_MD4_IDLE_H
#define GH_GAME_ACTOR_MOTION_R200_MD4_IDLE_H
#include "game_actor_motion_r200_em1a_group.h"
/*434C70[202-202] ->211CCC:648;434E70/435070 ->21225C/2123B4:650.
 *R200's authenticated cEm01 placements borrow their own EM01 MD4,
 *and276468 retains the real mirror after a received hit. */
static inline __attribute__((unused)) int gh_r200_md4_idle_parameters(const gh_actor_motion_bindings *b,
                                                                      size_t motion, size_t sequence,
                                                                      uint32_t start, uint32_t blend,
                                                                      uint16_t flags)
{
  if (!b || !b->model || !b->work || b->work->room != 0x200 || start || (blend != 10 && blend != 5) ||
      !gh_enemy_entry_model_is_r200(b->model) || !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!p || b->model->root.size <= 0x17c3 || b->model->native_identity != b->model ||
      b->model != &e->initialize.model.model || b->model->pools != e->b.pools || b->work != e->b.work ||
      e->request.object_kind != 0x201 || e->request.dependency_kind != 0x202 ||
      e->request.dependency_flags || e->request.flags || e->request.appearance ||
      e->initialize.model.occurrence != 4 || gh_r200_1a_half(p + 0x2fe) != 0x201 ||
      gh_r200_1a_word(p + 0x564) != 0x202 || gh_r200_1a_half(p + 0x640) != e->request.entry_number ||
      p[0x1651] != e->request.entry_number || p[0x1650] || gh_r200_1a_word(p + 0x1644) ||
      gh_r200_1a_word(p + 0x1648) != 0x202 || gh_r200_1a_word(p + 0x164c) || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3] || gh_r200_1a_word(p + 0x6ec) || gh_r200_1a_word(p + 0x6f0) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5101120u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const unsigned state = gh_r200_1a_half(p + 0x2f4), phase = p[0x2f6], variant = p[0x2f7];
  unsigned lo = 0, hi = 0;
  if (!state && phase <= 3 && !variant && blend == 10)
    lo = hi = phase >= 2 ? 0x650 : 0x648;
  else if (phase <= 1) {
    if (state == 0x500 && !variant && blend == 10)
      lo = hi = 0x650;
    else if (state == 0x600 && !variant && blend == 10)
      lo = hi = 0x660;
    else if (state == 0x700 && variant <= 1 && blend == 10)
      lo = hi = 0x658;
    else if (state == 0x800 && variant <= 1 && blend == 5) {
      lo = 0x67c;
      hi = 0x684;
    } else if (state == 0x900 && variant <= 2 && blend == 10) {
      /*214BA0: preserve original variant/mirror XOR, no random draw here. */
      const unsigned side = variant ^ p[0x17c3];
      lo = variant == 2 ? 0x66c : side ? 0x674 : 0x66c;
      hi = variant == 2 ? 0x674 : lo;
    } else if ((state == 0x6b00 || state == 0x6c00) && !variant && blend == 10) {
      for (unsigned r = 0x3c4; r <= 0x3ec; r += 8) {
        if (state == 0x6b00 && r == 0x3e4)
          continue;
        if (motion == gh_r200_1a_word(b->resource + r) && sequence == gh_r200_1a_word(b->resource + r + 4))
          return 1;
      }
      return 0;
    }
  }
  return lo && ((motion == gh_r200_1a_word(b->resource + lo) &&
                 sequence == gh_r200_1a_word(b->resource + lo + 4)) ||
                (motion == gh_r200_1a_word(b->resource + hi) &&
                 sequence == gh_r200_1a_word(b->resource + hi + 4)));
}
#endif
