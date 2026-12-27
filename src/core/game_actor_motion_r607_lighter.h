#ifndef GH_GAME_ACTOR_MOTION_R607_LIGHTER_H
#define GH_GAME_ACTOR_MOTION_R607_LIGHTER_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_enemy_home_rows.h"
#include <string.h>
static inline uint32_t gh_r607_light_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
/* REL4A0's genuine inline actor. No saved EMS row or ordinary stamp is
 * substituted; the published actor still owns its native EM42 MD0 resource. */
static inline int gh_r607_lighter_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x607 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->motion_owner == NULL ||
      !gh_enemy_entry_model_has_registered_resource(m) || !m->root.bytes || m->root.size < 0x1978 ||
      m->root.bytes != e->object.view.bytes || m->part_count != 30 || e->initialize.model.occurrence ||
      e->request.object_kind != 0x242 || e->request.dependency_kind != 0x201 ||
      e->request.dependency_flags || e->request.appearance || e->request.entry_number != 255 ||
      e->request.flags != 0x44000020u || !gh_enemy_stage6_is_cem00_entry(&e->request, 0x607) ||
      e->resource.kind != 0x242 || e->resource.file_extent != 4803968u ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_handle ||
      b->borrowed_resource_pools || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (gh_r607_light_word(p + 0x2fc) >> 16) == 0x242 &&
         (gh_r607_light_word(p + 0x640) & 65535u) == 255 && !p[0x1650] && p[0x1651] == 255 && !p[0x17c3] &&
         gh_r607_light_word(p + 0x1644) == 0x44000020u && gh_r607_light_word(p + 0x1648) == 0x201 &&
         !gh_r607_light_word(p + 0x164c) && gh_r607_light_word(p + 0x564) == 0x201;
}
static inline int gh_r607_lighter_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r607_lighter_resource(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  unsigned state = gh_r607_light_word(p + 0x2f4) & 65535u;
  if (p[0x2f7])
    return 0;
  unsigned rows[2] = {0, 0};
  unsigned count = 0;
  if (state == 0x100 && p[0x2f6] <= 3) {
    if (p[0x2f6] < 2) {
      if (blend)
        return 0;
      rows[count++] = 0x44c;
      rows[count++] = 0x98;
    } else {
      if (blend != 10)
        return 0;
      rows[count++] = 0x414;
    }
  } else if (state == 0x300 && p[0x2f6] <= 3 && blend == 10) {
    rows[count++] = gh_enemy_home_row(0x201, p[0x2f6] >= 2, 0, 0);
    rows[count++] = gh_enemy_home_row(0x201, p[0x2f6] >= 2, 0, 1);
  } else if ((state == 0x1300 || state == 0x600) && p[0x2f6] <= 1 && blend == 10) {
    /*219388's actual supplied right-hand Zippo override. The behavior
   * caller proves the live typed3B7 or unarmed C0 selection separately. */
    rows[count++] = 0x4f4;
    rows[count++] = 0xc0;
  } else if (state == 0x7500 && p[0x2f6] <= 3 && blend == 3) {
    /* 2405DC underflows for runtime201:240604 uses104/108;
   * the landing default240974 uses10C/110. Both start0/mix3. */
    rows[count++] = p[0x2f6] >= 2 ? 0x10c : 0x104;
  } else
    return 0;
  for (unsigned i = 0; i < count; i++)
    if (rows[i] && mot == gh_r607_light_word(b->resource + rows[i]) &&
        seq == gh_r607_light_word(b->resource + rows[i] + 4))
      return 1;
  return 0;
}
#endif
