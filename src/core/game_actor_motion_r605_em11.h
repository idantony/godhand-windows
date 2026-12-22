#ifndef GH_R605_EM11_ATTACK_H
#define GH_R605_EM11_ATTACK_H
#include "game_actor_motion_r702_native.h"
static inline int gh_r605_em11_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x605 || m != &e->initialize.model.model || e->b.work != b->work ||
      m->work != b->work || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 31 || e->request.object_kind != 0x211 || e->request.dependency_kind != 0x211 ||
      e->request.dependency_flags || e->request.entry_number || e->request.appearance ||
      e->resource.kind != 0x211 || !gh_enemy_entry_model_has_registered_resource(m) ||
      !e->resource.file_extent_known || e->resource.file_extent != 4300032u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r702_word(p + 0x564) == 0x211 && (gh_r702_word(p + 0x2fc) >> 16) == 0x211 &&
         gh_r702_word(p + 0x1644) == e->request.flags && !gh_r702_word(p + 0x164c) && !p[0x640] &&
         !p[0x641] && !p[0x1650] && !p[0x1651] && p[0x17c3] <= 1;
}
static inline int gh_r605_em11_binding(const gh_actor_motion_bindings *b)
{
  return gh_r605_em11_resource(b) && !b->model->root.bytes[0x17c3];
}
static inline int gh_r605_em11_attack_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r605_em11_binding(&m->b) || m->blend_frames != 10 || m->flags || m->start_frame_bits ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  const unsigned rows[] = {0xdf4, 0xe00, 0xe24, 0xe30};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_r702_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r605_em11_attack_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                 size_t sequence, uint32_t start, unsigned blend,
                                                 uint16_t flags)
{
  if (!start && blend == 3 && gh_r605_em11_resource(b)) {
    const uint8_t *root = b->model->root.bytes;
    return gh_r702_word(root + 0x2f4) == 0x01000a00u && flags == (0x40u | 2u * root[0x17c3]) &&
           motion == gh_r702_word(b->resource + 0xd08) && sequence == gh_r702_word(b->resource + 0xd0c);
  }
  if (!gh_r605_em11_binding(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r702_word(p + 0x2f4) & 65535u) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const unsigned rows[] = {0xdf4, 0xe00, 0xe24, 0xe30};
  for (unsigned i = 0; i < 4; i++)
    if (motion == gh_r702_word(b->resource + rows[i]) &&
        (sequence == gh_r702_word(b->resource + rows[i] + 4) ||
         sequence == gh_r702_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
#endif
