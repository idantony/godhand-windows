#ifndef GH_GAME_ACTOR_MOTION_EM42_HOLD_H
#define GH_GAME_ACTOR_MOTION_EM42_HOLD_H
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_em42_hold_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
/* 43A4A0[23..25] selects EM42's paired player clips. */
static inline unsigned gh_em42_hold_row(unsigned phase)
{
  return phase == 0 ? 0x36d8 : phase == 2 ? 0x36e8 : phase == 4 ? 0x36e0 : 0;
}
static inline int gh_em42_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  if (!e || !work || work->room != 0x607 || e->b.work != work || !e->published || !e->handle ||
      e->request.object_kind != 0x242 || e->request.dependency_kind != 0x242 ||
      !gh_enemy_stage6_is_cem00_entry(&e->request, 0x607) || !e->object.view.bytes ||
      e->object.view.size < 0x1944 ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) || !e->resource.bytes ||
      !e->resource.file_extent_known || e->resource.file_extent < 0x36f0 ||
      e->resource.file_extent > e->resource.size)
    return 0;
  unsigned txe = 0;
  uint32_t dep = 0x242;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &txe, &dep);
  const uint8_t *p = e->object.view.bytes;
  return (dep == 0x242 || dep == 0x243) && gh_em42_hold_word(p + 0x564) == dep &&
         (uint16_t)gh_em42_hold_word(p + 0x640) == e->request.entry_number &&
         gh_em42_hold_word(p + 0x164c) == e->request.dependency_flags;
}
#endif
