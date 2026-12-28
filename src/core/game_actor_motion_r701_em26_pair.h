#ifndef GH_GAME_ACTOR_MOTION_R701_EM26_PAIR_H
#define GH_GAME_ACTOR_MOTION_R701_EM26_PAIR_H
#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_r605_em11.h"
#include "game_actor_motion_r301_em71_pair.h"
static inline unsigned gh_r701_em26_pair_row(unsigned phase)
{
  return phase < 2 ? 0x102c : phase < 4 ? 0x1014 : phase < 6 ? 0x1024 : phase < 8 ? 0x101c : 0;
}
static inline int gh_r701_em26_pair_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  if(gh_r301_em71_pair_source(e,work)||gh_r301_em71_escape_tail_lender(e,work))return 1;
  return e && work && e->b.work == work && e->published && m->motion_owner &&
         m->motion_owner->b.model == m &&
         ((work->room == 0x101 && gh_r101_em0f_pair_resource(&m->motion_owner->b)) ||
          (work->room == 0x700 && gh_r700_wave_walk_binding(&m->motion_owner->b)) ||
          (work->room == 0x701 && gh_r701_em26_resource(&m->motion_owner->b)) ||
          (work->room == 0x605 && gh_r605_em11_binding(&m->motion_owner->b)));
}
static inline int gh_r701_em26_pair_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!b || !b->model || !b->model->root.bytes || b->model->root.size < GH_TITLE_PLAYER_BYTES ||
      b->model->native_identity != b->model || b->model->enemy_entry ||
      gh_r702_word(b->model->root.bytes + 0x214) != 0x41d220 ||
      (gh_r702_word(b->model->root.bytes + 0x2fc) >> 16) != 0x100 ||
      (gh_r702_word(b->model->root.bytes + 0x2f4) & 65535u) != 0xc01 || b->model->root.bytes[0x2f7] ||
      !b->borrowed_resource_owner || !b->borrowed_resource_entry || !b->borrowed_resource_pools ||
      !b->borrowed_resource_handle)
    return 0;
  const gh_enemy_entry *e = b->borrowed_resource_entry;
  void *registered = NULL;
  if (gh_room_object_lookup(b->borrowed_resource_pools, b->borrowed_resource_handle, GH_ROOM_OBJECT_ENEMY,
                            e, &registered) ||
      registered != &e->object || e->handle != b->borrowed_resource_handle ||
      e->b.pools != b->borrowed_resource_pools || !gh_r701_em26_pair_lender(e, b->work) ||
      b->model->work != b->work || b->borrowed_resource_owner != &e->initialize.model.model ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.size)
    return 0;
  const unsigned phase = b->model->root.bytes[0x2f6], row = gh_r701_em26_pair_row(phase);
  /*11CA78 indexB uses102C/1030;11CBC4 indexC uses1014/1018.
   *Both original23A300 calls use start0/blend0/flags0/release1.
   *11CD88 indexD uses1024/1028 at start0/blend3 for the real EM71 pair.
   *11CE60 index E selects 101C/1020 with the same blend on escape. */
  if(gh_r301_em71_escape_tail_lender(e,b->work)&&phase!=7)return 0;
  if (gh_r301_em71_pair_source(e, b->work)) {
    const uint8_t *owner = e->object.view.bytes;
    if ((gh_r702_word(owner + 0x2f4) & 0xffffu) == 0x6c00u) {
      if (phase != 5 && phase != 7)
        return 0;
    } else if ((phase >= 6) != (owner[0x2f6] >= 6))
      return 0;
  }
  return row && !flags &&
         start == (phase >= 4 && !(gh_r301_em71_pair_source(e, b->work)||gh_r301_em71_escape_tail_lender(e,b->work)) ? 0x3f800000u : 0u) &&
         blend == (phase >= 4 ? 3u : 0u) && mot == gh_r702_word(b->resource + row) &&
         seq == gh_r702_word(b->resource + row + 4);
}
#endif
