#ifndef GH_ACTOR_MOTION_R701_EM26_H
#define GH_ACTOR_MOTION_R701_EM26_H
#include "game_actor_motion_r702_native.h"
static inline int gh_r701_em26_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || m->work != b->work || e->b.work != b->work || b->work->room != 0x701 ||
      e->request.object_kind != 0x21d || e->request.dependency_kind != 0x226 ||
      e->request.dependency_flags || (e->request.appearance != 0 && e->request.appearance != 17) ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) || m != &e->initialize.model.model ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 || m->part_count != 31 ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x21d ||
      !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (gh_r702_word(p + 0x2fc) >> 16) == 0x21d && gh_r702_word(p + 0x564) == 0x226 &&
         gh_r702_word(p + 0x1648) == 0x226 && !gh_r702_word(p + 0x164c) &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number;
}
static inline int gh_r701_em26_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r701_em26_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r702_word(p + 0x2f4) & 65535u;
  if (p[0x17c3] > 1 || p[0x2f7] || flags != 2u * p[0x17c3])
    return 0;
  if ((mode == 0x6b00 || mode == 0x6c00) && p[0x2f6] <= 1 && blend == 10)
    return gh_r702_pair(b, mot, seq, 0xf94);
  if (mode != 0x8700 || p[0x2f6] > 3 || blend || mot != gh_r702_word(b->resource + 0xd78))
    return 0;
  return p[0x2f6] <= 1 ? seq == SIZE_MAX : seq == gh_r702_word(b->resource + 0xd7c);
}
#endif
