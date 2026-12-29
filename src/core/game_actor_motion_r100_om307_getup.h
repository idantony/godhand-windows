#ifndef GH_GAME_ACTOR_MOTION_R100_OM307_GETUP_H
#define GH_GAME_ACTOR_MOTION_R100_OM307_GETUP_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include <math.h>
#include <string.h>
static inline uint32_t gh_r100_om307_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r100_om307_half(const uint8_t *p)
{
  uint16_t v;
  memcpy(&v, p, 2);
  return v;
}
/* Give53 and the unarmed launch share the terminal 5C0. This check does
 * not re-read a hit object which 255EB0/254450 have finished consuming. */
static inline int gh_r100_om307_getup_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x100 || b->model->work != b->work ||
      !gh_enemy_entry_model_is_default_counter(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!e || !p || b->model != &e->initialize.model.model || b->model->native_identity != b->model ||
      b->model->root.size < 0x1944 || e->object.view.bytes != p || e->b.work != b->work || !e->published ||
      e->request.object_kind != 0x202 || e->request.dependency_flags || e->request.appearance ||
      !((e->request.dependency_kind == 0x203 && e->request.entry_number == 19 &&
         e->initialize.model.occurrence == 1) ||
        (e->request.dependency_kind == 0x200 && e->request.entry_number == 20 &&
         !e->initialize.model.occurrence)) ||
      gh_r100_om307_word(p + 0x564) != e->request.dependency_kind ||
      gh_r100_om307_half(p + 0x640) != e->request.entry_number || p[0x1650] ||
      gh_r100_om307_half(p + 0x2fe) != 0x202 || gh_r100_om307_word(p + 0x16c4) ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      e->resource.kind != 0x202 || !e->resource.file_extent_known || e->resource.file_extent != 4681920u ||
      e->resource.file_extent > e->resource.size || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known || p[0x17c3] > 1 ||
      gh_r100_om307_word(p + 0x6ec) || gh_r100_om307_word(p + 0x6f0) || gh_r100_om307_word(p + 0x700) ||
      gh_r100_om307_word(p + 0x704))
    return 0;
  const unsigned hp = gh_r100_om307_half(p + 0x54a), before = gh_r100_om307_word(p + 0x17ac);
  const unsigned damage = gh_r100_om307_word(p + 0x17b4);
  /* 2722A0's wall collision costs another 10 without replacing
   * 20A524's original pre-launch health or the retained 25 power. */
  const unsigned loss = damage == 25 ? 35u : damage;
  if (damage != 10 && !((damage == 6 || damage == 25) && e->request.entry_number == 19 &&
                        before == gh_r100_om307_half(p + 0x548) && !gh_r100_om307_word(p + 0x708)))
    return 0;
  return hp && hp < 0x8000u && before == hp + loss && before <= gh_r100_om307_half(p + 0x548) &&
         gh_r100_om307_word(p + 0x17a4) >= damage && gh_r100_om307_word(p + 0x17a8) >= damage;
}
/*442430[203-202]=257A04, even with no held object: MD1 uses7A4/7AC.
 * MD0 is below the dispatch table and uses358/360/368. */
static inline unsigned gh_r100_om307_getup_row(const gh_actor_motion_bindings *b)
{
  if (!gh_r100_om307_getup_binding(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r100_om307_half(p + 0x2f4) == 0x1401)
    return gh_r100_om307_half(p + 0x3ac) & 0x200u ? 0x618u : 0x620u;
  if (gh_r100_om307_half(p + 0x2f4) != 0xd01)
    return 0;
  if (gh_r100_om307_word(p + 0x564) == 0x203)
    return gh_r100_om307_half(p + 0x3ac) & 0x200u ? 0x7a4u : 0x7acu;
  if (!(gh_r100_om307_half(p + 0x3ac) & 0x200u))
    return 0x360;
  float timer;
  memcpy(&timer, p + 0x17cc, 4);
  return !isfinite(timer) ? 0 : timer > 0 ? 0x358u : 0x368u;
}
static inline int gh_r100_om307_getup_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                 size_t sequence, uint32_t start, uint32_t blend,
                                                 uint16_t flags)
{
  unsigned row = gh_r100_om307_getup_row(b);
  if (!row)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return !start && blend == (gh_r100_om307_half(p + 0x2f4) == 0x1401 ? 3u : 10u) &&
         flags == 2u * p[0x17c3] && !p[0x2f7] && p[0x2f6] <= 1 &&
         motion == gh_r100_om307_word(b->resource + row) &&
         sequence == gh_r100_om307_word(b->resource + row + 4);
}
#endif
