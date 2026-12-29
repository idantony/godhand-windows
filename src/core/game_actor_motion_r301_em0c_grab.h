#ifndef GH_R301_EM0C_GRAB_H
#define GH_R301_EM0C_GRAB_H
#include "game_actor_motion_r301_em0c_jump.h"
#include "game_enemy_actor.h"
static inline int gh_r301_em0c_grab_resource(const gh_actor_motion_bindings *b)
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
/*439DC0[20C-202]->234EF0: C5C,108frames, tracking40/brace30;
 *439FE0[20C-202]->23593C: real4C, PL00 arg0 after270DB0 succeeds.*/
static inline int gh_r301_em0c_grab_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em0c_grab_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.frames != 108 || m->start_frame_bits ||
      m->blend_frames != 10 || m->b.model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  return m->motion.offset == gh_r702_word(m->b.resource + 0xc5c) &&
         (m->sequence_offset == gh_r702_word(m->b.resource + 0xc60) ||
          m->sequence_offset == gh_r702_word(m->b.resource + 0xc64));
}
static inline int gh_r301_em0c_grab_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em0c_grab_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r702_word(p + 0x2f4) & 65535u) == 0x4b00 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && mot == gh_r702_word(b->resource + 0xc5c) &&
         (seq == gh_r702_word(b->resource + 0xc60) || seq == gh_r702_word(b->resource + 0xc64));
}
/* 235E18/236014/23606C: the attacker owns C68/C70/C78;
 * PL00 separately borrows C80/C88/C90 from this registered archive. */
static inline int gh_r301_em0c_hold_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r301_em0c_grab_resource(b) || start || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned phase = p[0x2f6];
  return (gh_r702_word(p + 0x2f4) & 65535u) == 0x4c00 && phase <= 5 && !p[0x2f7] && !p[0x17c3] &&
         blend == (phase < 2 ? 0u : 3u) && gh_r702_pair(b, mot, seq, 0xc68u + 8u * (phase / 2u));
}
#endif
