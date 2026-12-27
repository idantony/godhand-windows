#ifndef GH_GAME_ACTOR_MOTION_R301_CANNON_WAIT_H
#define GH_GAME_ACTOR_MOTION_R301_CANNON_WAIT_H
#include "game_actor_motion_r202_entry.h"
#include "game_enemy_placement_flags.h"
/* Original EM70 EMS rows8/9 are EM02/MD3+DF1 -> runtime229.
 * They borrow no boss/deck resource; own registered EM70 remains5085312. */
static inline int gh_r301_cannon_wait_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x301 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->native_identity != m || !m->ready || !m->parts_ready ||
      m->part_count != 30 || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      e->request.object_kind != 0x270 || e->request.dependency_kind != 0x202 ||
      e->request.dependency_flags != 1 || !gh_enemy_mixed_is_cem00_entry(&e->request, 0x301) ||
      !((e->request.entry_number == 8 && !e->request.appearance) ||
        (e->request.entry_number == 9 && e->request.appearance == 27)) ||
      e->initialize.model.occurrence != 3 || e->resource.kind != 0x270 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5085312u || e->resource.size < e->resource.file_extent ||
      !gh_enemy_entry_model_has_registered_resource(m) || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  uint32_t flags = gh_r202_entry_word(p + 0x1644);
  return gh_r202_entry_word(p + 0x564) == 0x229 && (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x270 &&
         (uint16_t)gh_r202_entry_word(p + 0x640) == e->request.entry_number &&
         p[0x1651] == e->request.entry_number && p[0x1650] == e->request.appearance && !p[0x17c3] &&
         gh_r202_entry_word(p + 0x1648) == 0x202 && gh_r202_entry_word(p + 0x164c) == 1 &&
         (flags == e->request.flags || flags == gh_enemy_cleared_placement_flags(e->request.flags));
}
static inline int gh_r301_cannon_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_cannon_wait_resource(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r202_entry_word(p + 0x2f4) & 65535u;
  /*434C70/434E70/435070[229-202] ->648/64C,650/654 both turns.
  * The same source owns2131A8 creep650 and2137A4 approach660. */
  if (!state && p[0x2f6] <= 3 && !p[0x2f7] && blend == 10) {
    const unsigned row = p[0x2f6] < 2 ? 0x648 : 0x650;
    return mot == gh_r202_entry_word(b->resource + row) && seq == gh_r202_entry_word(b->resource + row + 4);
  }
  if (state != 0x100 || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  const unsigned mo = blend == 0 ? 0x648 : blend == 10 ? 0x7b4 : 0;
  const unsigned so = blend == 0 ? 0x9c : 0x7b8;
  return mo && b->resource_bytes > so + 4 && b->resource_bytes > mo + 4 &&
         mot == gh_r202_entry_word(b->resource + mo) && seq == gh_r202_entry_word(b->resource + so);
}
#endif
