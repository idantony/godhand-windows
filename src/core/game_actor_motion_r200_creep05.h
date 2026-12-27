#ifndef GH_GAME_ACTOR_MOTION_R200_CREEP05_H
#define GH_GAME_ACTOR_MOTION_R200_CREEP05_H
#include "game_actor_motion_r200_em1a_group.h"
/*4352E0: native200 ->213198 B0; native21A ->2131D8 10B0.
 * Keep the registered REL request, own EM01 resource and independent hand slots. */
static inline __attribute__((unused)) int gh_r200_creep05_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x200 || !gh_enemy_entry_model_is_r200(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = e->request.dependency_kind;
  return p && b->model->root.size > 0x17c3 && b->model->native_identity == b->model &&
         b->model == &e->initialize.model.model && b->work == e->b.work && b->model->pools == e->b.pools &&
         e->request.object_kind == 0x201 && (dep == 0x200 || dep == 0x21a) &&
         !e->request.dependency_flags && !e->request.appearance && gh_r200_1a_half(p + 0x2fe) == 0x201 &&
         gh_r200_1a_word(p + 0x564) == dep && gh_r200_1a_half(p + 0x640) == e->request.entry_number &&
         p[0x1651] == e->request.entry_number && !p[0x1650] &&
         gh_r200_1a_word(p + 0x1644) == e->request.flags && gh_r200_1a_word(p + 0x1648) == dep &&
         !gh_r200_1a_word(p + 0x164c) && p[0x17c3] <= 1 && e->resource.file_extent_known &&
         e->resource.file_extent == 5101120u && e->resource.file_extent <= e->resource.size &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known &&
         !gh_r200_1a_word(p + 0x6ec) && !gh_r200_1a_word(p + 0x6f0);
}
static inline __attribute__((unused)) int gh_r200_creep05_parameters(const gh_actor_motion_bindings *b,
                                                                     size_t motion, size_t sequence,
                                                                     uint32_t start, uint32_t blend,
                                                                     uint16_t flags)
{
  if (!gh_r200_creep05_resource(b) || start || blend != 10 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const unsigned state = gh_r200_1a_half(p + 0x2f4), dep = gh_r200_1a_word(p + 0x564);
  if (state == 0x500) {
    const unsigned row = dep == 0x21a ? 0x10b0 : 0xb0;
    return motion == gh_r200_1a_word(b->resource + row) &&
           sequence == gh_r200_1a_word(b->resource + row + 4);
  }
  /*23B9EC and23C6A4 use one MT draw.6B omits the fifth row;
  *6C includes it without implying a held object.23D134 releases SEQ. */
  if (dep != 0x200 || (state != 0x6b00 && state != 0x6c00))
    return 0;
  for (unsigned row = 0x3c4; row <= 0x3ec; row += 8) {
    if (state == 0x6b00 && row == 0x3e4)
      continue;
    if (motion == gh_r200_1a_word(b->resource + row) && sequence == gh_r200_1a_word(b->resource + row + 4))
      return 1;
  }
  return 0;
}
#endif
