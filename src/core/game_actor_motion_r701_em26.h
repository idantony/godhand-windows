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
static inline int gh_r701_em26_attack_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r701_em26_resource(&m->b) || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned rows[] = {0xe24, 0xe30, 0xe00, 0xdf4};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_r702_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r701_em26_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r701_em26_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r702_word(p + 0x2f4) & 65535u;
  /*23513C: unlike the common rank5 choice this EM0F-family pair
   *always retains FF0. Original235670 t1=0 releases the old SEQ. */
  if (mode == 0x4b00 && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && !flags && blend == 10)
    return gh_r702_pair(b, mot, seq, 0xfec);
  if (mode == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 && !p[0x17c3] && !flags && blend == 10)
    return (p[0x2f7] != 1 && gh_r702_pair(b, mot, seq, gh_enemy_sidestep_row(0x226, 0, 0))) ||
           (p[0x2f7] != 0 && gh_r702_pair(b, mot, seq, gh_enemy_sidestep_row(0x226, 1, 0)));
  if (p[0x17c3] > 1 || p[0x2f7] || flags != 2u * p[0x17c3])
    return 0;
  if (mode == 0x1500 && p[0x2f6] <= 1 && blend == 10) {
    const unsigned rows[] = {0xe24, 0xe30, 0xe00, 0xdf4};
    for (unsigned i = 0; i < 4; i++)
      if (mot == gh_r702_word(b->resource + rows[i]) && (seq == gh_r702_word(b->resource + rows[i] + 4) ||
                                                         seq == gh_r702_word(b->resource + rows[i] + 8)))
        return 1;
    return 0;
  }
  if ((mode == 0x6b00 || mode == 0x6c00) && p[0x2f6] <= 1 && blend == 10)
    return gh_r702_pair(b, mot, seq, 0xf94);
  if (mode != 0x8700 || p[0x2f6] > 3 || blend || mot != gh_r702_word(b->resource + 0xd78))
    return 0;
  return p[0x2f6] <= 1 ? seq == SIZE_MAX : seq == gh_r702_word(b->resource + 0xd7c);
}
#endif
