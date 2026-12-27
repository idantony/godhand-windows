#ifndef GH_GAME_ACTOR_MOTION_R408_BRIDGE_HOME_H
#define GH_GAME_ACTOR_MOTION_R408_BRIDGE_HOME_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r408_home_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
/* REL388's real leader1, after the script-issued mode15 goto. The
 * EM0A/MD0 wrapper retains its original request while44000000 is live. */
static inline int gh_r408_bridge_em0a_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x408 || e->b.work != b->work || m->work != b->work ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x408) || e->request.object_kind != 0x20a ||
      e->request.dependency_kind != 0x240 || e->request.dependency_flags || e->request.appearance ||
      e->request.flags != 0x54000000u || e->request.entry_number < 1 || e->request.entry_number > 4 || e->initialize.model.occurrence ||
      m != &e->initialize.model.model || m->native_identity != m || m->root.bytes != e->object.view.bytes ||
      m->root.size < 0x186c || m->part_count != 30 || !m->ready || !m->parts_ready ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x20a ||
      !e->resource.file_extent_known || e->resource.file_extent != 4351616u ||
      e->resource.size < 4351616u || b->resource != e->resource.bytes || b->resource_bytes != 4351616u ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  const uint32_t flags = gh_r408_home_word(p + 0x1644);
  return (flags == 0x54000000u || flags == 0x44000000u) && gh_r408_home_word(p + 0x1648) == 0x240 &&
         !gh_r408_home_word(p + 0x164c) && !p[0x1650] && p[0x1651] == e->request.entry_number && p[0x640] == e->request.entry_number && !p[0x641] &&
         p[0x2fe] == 0x0a && p[0x2ff] == 2 && gh_r408_home_word(p + 0x564) == 0x240 && !p[0x17c3] &&
         !gh_r408_home_word(p + 0x6e4) && !gh_r408_home_word(p + 0x6e8) && !gh_r408_home_word(p + 0x6ec) &&
         !gh_r408_home_word(p + 0x6f0);
}
/* Keep mode15's existing leader-only API narrow. */
static inline int gh_r408_bridge_home_resource(const gh_actor_motion_bindings *b)
{
  return gh_r408_bridge_em0a_resource(b) && b->model->enemy_entry->request.entry_number == 1;
}
/*435500[240-202]->213794: original C0/C4 normal approach. */
static inline int gh_r408_bridge_approach_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                     size_t seq, uint32_t start, unsigned blend,
                                                     uint16_t flags)
{
  if (!gh_r408_bridge_em0a_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r408_home_word(p + 0x2f4) & 0xffffu) == 0x600 && p[0x2f6] <= 1 && !p[0x2f7] &&
         mot == gh_r408_home_word(b->resource + 0xc0) && seq == gh_r408_home_word(b->resource + 0xc4);
}
/*434670/434870/434A70[240-202]:98/B0, start0/blend10/release1.*/
static inline int gh_r408_bridge_home_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r408_bridge_home_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r408_home_word(p + 0x2f4) & 0xff00ffffu) != 0x300u || p[0x2f6] > 3 ||
      gh_r408_home_word(p + 0x16c4) != 15)
    return 0;
  const unsigned row = p[0x2f6] >= 2 ? 0xb0 : 0x98;
  return mot == gh_r408_home_word(b->resource + row) && seq == gh_r408_home_word(b->resource + row + 4);
}
static inline int gh_r408_bridge_home_bound(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r408_bridge_home_resource(&m->b) ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  for (unsigned row = 0x98; row <= 0xb0; row += 0x18)
    if (m->motion.offset == gh_r408_home_word(m->b.resource + row) &&
        m->sequence_offset == gh_r408_home_word(m->b.resource + row + 4))
      return 1;
  return 0;
}
#endif
