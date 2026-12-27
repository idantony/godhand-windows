#ifndef GH_R200_AT07_GOTO_H
#define GH_R200_AT07_GOTO_H
#include "game_actor_motion_r200_em1a_group.h"
/* REL0F00's two original cEmWrap::setGoto(mode2,arg0) recipients.
 *The same registered EM01 source survives200->227 texture exchange. */
static inline int gh_r200_at07_goto_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x200 || !gh_enemy_entry_model_is_r200(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *a = b->model->root.bytes;
  const unsigned stamp = e->request.entry_number;
  if ((stamp != 0x15 && stamp != 0x16) || e->request.flags != 0x40000000u || e->request.appearance ||
      e->request.dependency_kind != (stamp == 0x15 ? 0x200 : 0x21a) ||
      e->request.dependency_flags != (stamp == 0x15 ? 1 : 0) || b->model != &e->initialize.model.model ||
      !a || b->model->root.size < 0x1978 || a != e->object.view.bytes || b->model->work != b->work ||
      b->work != e->b.work || gh_r200_1a_half(a + 0x2fe) != 0x201 || gh_r200_1a_half(a + 0x640) != stamp ||
      a[0x1651] != stamp || a[0x1650] || gh_r200_1a_word(a + 0x1644) != e->request.flags ||
      gh_r200_1a_word(a + 0x1648) != e->request.dependency_kind ||
      gh_r200_1a_word(a + 0x164c) != e->request.dependency_flags ||
      gh_r200_1a_word(a + 0x564) != (stamp == 0x15 ? 0x227 : 0x21a) || gh_r200_1a_word(a + 0x16c4) != 2 ||
      !gh_r200_1a_half(a + 0x54a) || gh_r200_1a_half(a + 0x54a) >= 0x8000u || a[0x17c3] > 1 ||
      gh_r200_1a_word(a + 0x6e4) || gh_r200_1a_word(a + 0x6e8) || gh_r200_1a_word(a + 0x6ec) ||
      gh_r200_1a_word(a + 0x6f0) || gh_r200_1a_word(a + 0x708) || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes != 5101120u ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  return 1;
}
static inline unsigned gh_r200_at07_goto_row(const gh_actor_motion_bindings *b)
{
  return gh_r200_at07_goto_binding(b)
             ? (b->model->enemy_entry->request.entry_number == 0x15 ? 0xc0u : 0x10c0u)
             : 0;
}
static inline unsigned gh_r200_at07_goto_sequence_word(const gh_actor_motion_bindings *b)
{
  return b->model->enemy_entry->request.entry_number == 0x15 ? 8u : 4u;
}
static inline int gh_r200_at07_walk_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r200_at07_goto_binding(&m->b) || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] || m->motion.frames != 36 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = gh_r200_at07_goto_row(&m->b), seq = gh_r200_at07_goto_sequence_word(&m->b);
  return m->motion.offset == gh_r200_1a_word(m->b.resource + row) &&
         m->sequence_offset == gh_r200_1a_word(m->b.resource + row + seq);
}
/*211C08 can change phase before replacing its previous idle/turn C1.
 *Verify the real own pair rather than inventing a new action receipt. */
static inline int gh_r200_at07_idle_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r200_at07_goto_binding(&m->b) || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *a = m->b.model->root.bytes;
  if (gh_r200_1a_half(a + 0x2f4) || a[0x2f6] > 3 || a[0x2f7])
    return 0;
  const unsigned md0 = m->b.model->enemy_entry->request.entry_number == 0x15;
  const unsigned rows[2] = {md0 ? 0x98u : 0x10a8u, md0 ? 0xb0u : 0x10b0u};
  for (unsigned i = 0; i < 2; i++)
    if (m->motion.frames == (i     ? 61u
                             : md0 ? 101u
                                   : 121u) &&
        m->motion.offset == gh_r200_1a_word(m->b.resource + rows[i]) &&
        m->sequence_offset == gh_r200_1a_word(m->b.resource + rows[i] + 4))
      return 1;
  return 0;
}
static inline int gh_r200_at07_goto_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r200_at07_goto_binding(b) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *a = b->model->root.bytes;
  const unsigned state = gh_r200_1a_half(a + 0x2f4);
  if (a[0x2f6] > (state ? 1u : 3u))
    return 0;
  if (state == 0x1300 && !a[0x2f7] && blend == 10) {
    const unsigned row = gh_r200_at07_goto_row(b), seq = gh_r200_at07_goto_sequence_word(b);
    return mo == gh_r200_1a_word(b->resource + row) && se == gh_r200_1a_word(b->resource + row + seq);
  }
  if (!state && a[0x2f6] <= 3 && !a[0x2f7] && blend == 10) {
    const unsigned md0 = b->model->enemy_entry->request.entry_number == 0x15;
    const unsigned row = a[0x2f6] >= 2 ? (md0 ? 0xb0u : 0x10b0u) : (md0 ? 0x98u : 0x10a8u);
    return mo == gh_r200_1a_word(b->resource + row) && se == gh_r200_1a_word(b->resource + row + 4);
  }
  if (state == 0x800 && a[0x2f7] <= 1 && blend == 5) {
    const unsigned lo = b->model->enemy_entry->request.entry_number == 0x15 ? 0xdc : 0x10cc;
    for (unsigned row = lo; row <= lo + 8; row += 8)
      if (mo == gh_r200_1a_word(b->resource + row) && se == gh_r200_1a_word(b->resource + row + 4))
        return 1;
  }
  return 0;
}
#endif
