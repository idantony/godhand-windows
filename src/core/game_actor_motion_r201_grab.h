#ifndef GH_GAME_ACTOR_MOTION_R201_GRAB_H
#define GH_GAME_ACTOR_MOTION_R201_GRAB_H
#include "game_actor_motion_r201_wave456.h"
#include "game_enemy_actor.h"
/*439DC0/439FE0: EM08's real206 and200 use50C/4D/arg2;
 *202 uses7CC/4E/arg3. Physical MD occurrence remains the acquired one. */
static inline unsigned gh_r201_wave_grab_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r201_wave456_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (a->stage != 13 || b->model->motion_owner != &a->motion.motion || a->timers.held || a->timers.loose ||
      a->timers.room_weapon_handle || a->timers.room_weapon_factory || a->timers.room_weapon_stage ||
      a->timers.room_weapon_drop_stage || gh_r202_entry_word(p + 0x6e4) || gh_r202_entry_word(p + 0x6e8) ||
      gh_r202_entry_word(p + 0x6ec) || gh_r202_entry_word(p + 0x6f0))
    return 0;
  return e->request.dependency_kind == 0x202 ? 2u : 1u;
}
static inline int gh_r201_wave_grab_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  const unsigned family = gh_r201_wave_grab_resource(b);
  if (!family || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r202_entry_word(p + 0x2f4) & 65535u, phase = p[0x2f6];
  if (p[0x2f7] || p[0x17c3] > 1)
    return 0;
  if (mode == 0x4b00 && phase <= 1 && blend == 10 && flags == 2u * p[0x17c3]) {
    const unsigned row = family == 1 ? 0x50c : 0x7cc;
    return mot == gh_r202_entry_word(b->resource + row) &&
           (seq == gh_r202_entry_word(b->resource + row + 4) ||
            seq == gh_r202_entry_word(b->resource + row + 8));
  }
  if (family == 1)
    return mode == 0x4d00 && phase <= 1 && !blend && !flags &&
           mot == gh_r202_entry_word(b->resource + 0x518) && seq == gh_r202_entry_word(b->resource + 0x51c);
  if (mode != 0x4e00 || phase > 7 || flags || blend != (phase >= 4 ? 3u : 0u))
    return 0;
  const unsigned row = phase >= 4 ? 0x7e0 : phase >= 2 ? 0x7d8 : 0x7e8;
  return (mot == gh_r202_entry_word(b->resource + row) &&
          seq == gh_r202_entry_word(b->resource + row + 4)) ||
         (phase >= 4 && phase <= 5 && mot == gh_r202_entry_word(b->resource + 0x7f0) &&
          seq == gh_r202_entry_word(b->resource + 0x7f4));
}
static inline unsigned gh_r201_wave_grab_row(const gh_actor_motion *m)
{
  const unsigned family = m ? gh_r201_wave_grab_resource(&m->b) : 0;
  if (!family || !m->bound || !m->complete || !m->sequence_valid || m->motion.frames != 61 ||
      m->start_frame_bits || m->blend_frames != 10 || m->b.model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = family == 1 ? 0x50c : 0x7cc;
  return m->motion.offset == gh_r202_entry_word(m->b.resource + row) &&
                 (m->sequence_offset == gh_r202_entry_word(m->b.resource + row + 4) ||
                  m->sequence_offset == gh_r202_entry_word(m->b.resource + row + 8))
             ? row
             : 0;
}
#endif
