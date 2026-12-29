#ifndef GH_R301_EM0C_REVERSE44_H
#define GH_R301_EM0C_REVERSE44_H
#include "game_actor_motion_r301_em0c_jump.h"
#include "game_enemy_actor.h"
/*4398E0[20C-209]->231BCC: 8FC/900 (Heat904), no MT;
 *power20/shape0/Give3E, CORE:F0 instead of default231BB0's silent cue.*/
static inline int gh_r301_em0c_reverse44_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_em0c_jump_resource(b))
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(b->model->enemy_entry);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return !a->timers.held && !a->timers.loose && !a->timers.room_weapon_handle &&
         !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         !a->timers.room_weapon_drop_stage && !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) &&
         !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}
static inline int gh_r301_em0c_reverse44_clip(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em0c_reverse44_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.frames != 61 || m->start_frame_bits ||
      m->blend_frames != 3 || m->b.model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return m->motion.offset == gh_r702_word(m->b.resource + 0x8fc) &&
         (m->sequence_offset == gh_r702_word(m->b.resource + 0x900) ||
          m->sequence_offset == gh_r702_word(m->b.resource + 0x904));
}
static inline int gh_r301_em0c_reverse44_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                    size_t seq, uint32_t start, unsigned blend,
                                                    uint16_t flags)
{
  if (!gh_r301_em0c_reverse44_resource(b) || start || blend != 3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r702_word(p + 0x2f4) & 65535u) == 0x4400 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && mot == gh_r702_word(b->resource + 0x8fc) &&
         (seq == gh_r702_word(b->resource + 0x900) || seq == gh_r702_word(b->resource + 0x904));
}
#endif
