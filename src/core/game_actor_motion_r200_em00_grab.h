#ifndef GH_GAME_ACTOR_MOTION_R200_EM00_GRAB_H
#define GH_GAME_ACTOR_MOTION_R200_EM00_GRAB_H
#include "game_actor_motion_r200_creep05.h"
#include "game_actor_motion_r201_grab.h"
#include "game_enemy_actor.h"
/* Native200 underflows439DC0 to234DE0: its physical object201 uses
 *EM01's50C catch and518 short hold, independently of the EMS stamp. */
static inline int gh_r200_em00_short_grab_resource(const gh_actor_motion_bindings *b)
{
  if(gh_r201_wave_grab_resource(b)==1u)
   return (int16_t)gh_r202_entry_word(b->model->root.bytes+0x54a)>0;
  if (!gh_r200_creep05_resource(b) || gh_r200_1a_word(b->model->root.bytes + 0x564) != 0x200)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return a->stage == 13 && b->model->motion_owner == &a->motion.motion &&
         (int16_t)gh_r200_1a_half(p + 0x54a) > 0 && !a->timers.held && !a->timers.loose &&
         !a->timers.room_weapon_handle && !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         !a->timers.room_weapon_drop_stage && !gh_r200_1a_word(p + 0x6e4) && !gh_r200_1a_word(p + 0x6e8);
}
static inline int gh_r200_em00_short_grab_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                     size_t seq, uint32_t start, uint32_t blend,
                                                     uint16_t flags)
{
  if (!gh_r200_em00_short_grab_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r200_1a_half(p + 0x2f4) == 0x4b00 && p[0x2f6] <= 1 && !p[0x2f7] && blend == 10 &&
      flags == 2u * p[0x17c3])
    return mot == gh_r200_1a_word(b->resource + 0x50c) &&
           (seq == gh_r200_1a_word(b->resource + 0x510) || seq == gh_r200_1a_word(b->resource + 0x514));
  if (gh_r200_1a_half(p + 0x2f4) == 0x4d00 && p[0x2f6] <= 1 && !p[0x2f7] && !blend && !flags)
    return mot == gh_r200_1a_word(b->resource + 0x518) && seq == gh_r200_1a_word(b->resource + 0x51c);
  return 0;
}
static inline int gh_r200_em00_short_catch_bound(const gh_actor_motion *m)
{
  return m && gh_r200_em00_short_grab_resource(&m->b) && m->bound && m->complete && m->sequence_valid &&
         m->motion.frames == 61 && m->motion.offset == gh_r200_1a_word(m->b.resource + 0x50c) &&
         (m->sequence_offset == gh_r200_1a_word(m->b.resource + 0x510) ||
          m->sequence_offset == gh_r200_1a_word(m->b.resource + 0x514)) &&
         !m->start_frame_bits && m->blend_frames == 10 && m->flags == 2u * m->b.model->root.bytes[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
