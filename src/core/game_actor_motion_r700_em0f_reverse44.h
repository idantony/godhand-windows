#ifndef GH_GAME_ACTOR_MOTION_R700_EM0F_REVERSE44_H
#define GH_GAME_ACTOR_MOTION_R700_EM0F_REVERSE44_H
#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_r301_em0c_reverse44.h"
#include "game_enemy_actor.h"
static inline int gh_r700_em0f_reverse44_resource(const gh_actor_motion_bindings *b)
{
  if (gh_actor_motion_r203_em08_binding(b)) {
    const gh_enemy_actor *a = gh_enemy_actor_from_entry(b->model->enemy_entry);
    if (!a)
      return 0;
    const uint8_t *p = b->model->root.bytes;
    return b->resource_bytes == 3746112u && b->model->part_count == 29 &&
           b->model->enemy_entry->request.flags == 0x10000000u && !p[0x17c3] && !a->timers.held &&
           !a->timers.loose && !a->timers.room_weapon_handle && !a->timers.room_weapon_factory &&
           !a->timers.room_weapon_stage && !a->timers.room_weapon_drop_stage && !gh_r702_word(p + 0x6e4) &&
           !gh_r702_word(p + 0x6e8) && !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) &&
           !gh_r702_word(p + 0x708);
  }
  return gh_r700_wave_walk_binding(b) && b->model->enemy_entry->request.dependency_kind == 0x20f &&
         !b->model->enemy_entry->request.dependency_flags;
}
/*4398E0[20F-209] ->231BB0: the default8FC MOT,900/904 SEQ.
 *The completed invocation persists after2705D8 changes the selector. */
static inline int gh_r700_em0f_reverse44_clip(const gh_actor_motion *m)
{
  if(gh_r301_em0c_reverse44_clip(m))return 1;
  if (!m || !gh_r700_em0f_reverse44_resource(&m->b) || m->b.resource_bytes < 0x908)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  return p[0x17c3] <= 1 && m->blend_frames == 3 && !m->start_frame_bits && m->flags == 2u * p[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
         m->motion.frames == 61 && m->motion.offset == gh_r702_word(m->b.resource + 0x8fc) &&
         (m->sequence_offset == gh_r702_word(m->b.resource + 0x900) ||
          m->sequence_offset == gh_r702_word(m->b.resource + 0x904));
}
static inline int gh_r700_em0f_reverse44_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                    size_t seq, uint32_t start, unsigned blend,
                                                    uint16_t flags)
{
  if(gh_r301_em0c_reverse44_parameters(b,mot,seq,start,blend,flags))return 1;
  if (start || blend != 3 || !gh_r700_em0f_reverse44_resource(b) || b->resource_bytes < 0x908)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r702_word(p + 0x2f4) & 65535u) == 0x4400 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && mot == gh_r702_word(b->resource + 0x8fc) &&
         (seq == gh_r702_word(b->resource + 0x900) || seq == gh_r702_word(b->resource + 0x904));
}
#endif
