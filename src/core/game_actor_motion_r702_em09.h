#ifndef GH_GAME_ACTOR_MOTION_R702_EM09_H
#define GH_GAME_ACTOR_MOTION_R702_EM09_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_home_rows.h"
#include <string.h>
static inline uint32_t gh_r702_09word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline int gh_r702_em09_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || m->work != b->work || b->work->room != 0x702 ||
      e->request.object_kind != 0x209 || e->request.dependency_kind != 0x209 ||
      e->request.dependency_flags || e->request.entry_number != 11 || e->request.appearance ||
      e->request.flags != 0x40000000u || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x702) ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 29 || e->initialize.model.occurrence ||
      !gh_enemy_entry_model_has_registered_resource(m) || !e->resource.file_extent_known ||
      e->resource.file_extent != 1108544u || e->resource.file_extent > e->resource.size ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (gh_r702_09word(p + 0x2fc) >> 16) == 0x209 && gh_r702_09word(p + 0x564) == 0x209 &&
         gh_r702_09word(p + 0x1648) == 0x209 && !gh_r702_09word(p + 0x164c) &&
         gh_r702_09word(p + 0x1644) == 0x40000000u && p[0x640] == 11 && !p[0x641] && !p[0x1650] &&
         p[0x1651] == 11 && !gh_r702_09word(p + 0x6ec) && !gh_r702_09word(p + 0x6f0);
}
/*435D60[209-202] ->214A34, shared with21F: alternate343C, base3444.*/
static inline int gh_r702_em09_sidestep_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                   size_t sequence, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!gh_r702_em09_binding(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r702_09word(p + 0x2f4) & 65535u) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2 || p[0x17c3])
    return 0;
  const unsigned row = p[0x2f7] == 1 ? 0x343c : 0x3444;
  if (motion == gh_r702_09word(b->resource + row) && sequence == gh_r702_09word(b->resource + row + 4))
    return 1;
  return p[0x2f7] == 2 && motion == gh_r702_09word(b->resource + 0x343c) &&
         sequence == gh_r702_09word(b->resource + 0x3440);
}
static inline int gh_r702_em09_wait_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                               size_t sequence, uint32_t start, unsigned blend,
                                               uint16_t flags)
{
  if (!gh_r702_em09_binding(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r702_09word(p + 0x2f4) & 0xffffu;
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3])
    return 0;
  return (motion == gh_r702_09word(b->resource + 0x34f4) &&
          sequence == gh_r702_09word(b->resource + 0x34f8)) ||
         (motion == gh_r702_09word(b->resource + 0x34fc) &&
          sequence == gh_r702_09word(b->resource + 0x3500));
}
#endif
