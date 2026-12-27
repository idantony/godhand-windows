#ifndef GH_GAME_ACTOR_MOTION_R301_DEVIL222_ATTACK_H
#define GH_GAME_ACTOR_MOTION_R301_DEVIL222_ATTACK_H
#include "game_actor_motion_r202_entry.h"
/* 437150[222-202] ->21E904. The child retains its own issued EM20
 * resource after the real EM70 parent retires; no parent-live dependency. */
static inline int gh_r301_devil222_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x301 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->native_identity != m || !m->ready || !m->parts_ready ||
      m->part_count != 36 || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      e->request.object_kind != 0x220 || e->request.dependency_kind != 0x222 ||
      e->request.entry_number != 0xff || e->request.appearance || e->request.flags ||
      e->request.dependency_flags || e->initialize.model.occurrence != 2 || e->resource.kind != 0x220 ||
      !e->resource.file_extent_known || e->resource.file_extent != 1240192u ||
      e->resource.size < e->resource.file_extent || !gh_enemy_entry_has_registered_transform_resource(e) ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (uint16_t)gh_r202_entry_word(p + 0x2fe) == 0x220 &&
         (uint16_t)gh_r202_entry_word(p + 0x640) == 0xff && gh_r202_entry_word(p + 0x564) == 0x222 &&
         p[0x17c3] <= 1;
}
static inline unsigned gh_r301_devil222_attack_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_devil222_resource(&m->b) || m->blend_frames != 10 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const uint8_t *r = m->b.resource;
  if (m->motion.frames == 61 && m->motion.offset == gh_r202_entry_word(r + 0x1c44) &&
      m->sequence_offset == gh_r202_entry_word(r + 0x1c4c))
    return 0x1c44;
  if (m->motion.frames == 48 && m->motion.offset == gh_r202_entry_word(r + 0x1c70) &&
      (m->sequence_offset == gh_r202_entry_word(r + 0x1c74) ||
       m->sequence_offset == gh_r202_entry_word(r + 0x1c78)))
    return 0x1c70;
  return 0;
}
static inline int gh_r301_devil222_attack_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                     size_t seq, uint32_t start, unsigned blend,
                                                     uint16_t flags)
{
  if (!gh_r301_devil222_resource(b) || start || blend != 10 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if ((uint16_t)gh_r202_entry_word(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  return (mot == gh_r202_entry_word(r + 0x1c44) && seq == gh_r202_entry_word(r + 0x1c4c)) ||
         (mot == gh_r202_entry_word(r + 0x1c70) &&
          (seq == gh_r202_entry_word(r + 0x1c74) || seq == gh_r202_entry_word(r + 0x1c78)));
}
#endif
