#ifndef GH_R200_GRAB_H
#define GH_R200_GRAB_H
#include "game_actor_motion_r200_square.h"
#include "game_actor_motion_r201_grab.h"
/* The same registered201/202 EM01 lender owns original234E24/2363E8.
 * Do not require the old Square ledger after native AI selected4B. */
static inline int gh_r200_grab_resource(const gh_actor_motion_bindings *b)
{
  if(gh_r201_wave_grab_resource(b)==2u)
   return (int16_t)gh_r202_entry_word(b->model->root.bytes+0x54a)>0;
  if (!gh_r200_square_resource(b))
    return 0;
  const uint8_t *a = b->model->root.bytes;
  const unsigned hp = gh_r200_square_word(a + 0x548) >> 16;
  return hp && hp < 0x8000u && !gh_r200_square_word(a + 0x6e4) && !gh_r200_square_word(a + 0x6e8) &&
         !gh_r200_square_word(a + 0x6ec) && !gh_r200_square_word(a + 0x6f0);
}
static inline int gh_r200_grab_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || !gh_r200_grab_resource(b))
    return 0;
  const uint8_t *a = b->model->root.bytes;
  const unsigned state = gh_r200_square_word(a + 0x2f4) & 65535u, phase = a[0x2f6];
  if (a[0x2f7])
    return 0;
  if (state == 0x4b00 && phase <= 1 && blend == 10 && flags == 2u * a[0x17c3])
    return mo == gh_r200_square_word(b->resource + 0x7cc) &&
           (se == gh_r200_square_word(b->resource + 0x7d0) ||
            se == gh_r200_square_word(b->resource + 0x7d4));
  if (state != 0x4e00 || phase > 7 || flags || blend != (phase >= 4 ? 3u : 0u))
    return 0;
  const unsigned row = phase >= 6 ? 0x7e0 : phase >= 4 ? 0x7e0 : phase >= 2 ? 0x7d8 : 0x7e8;
  return (mo == gh_r200_square_word(b->resource + row) &&
          se == gh_r200_square_word(b->resource + row + 4)) ||
         (phase >= 4 && phase <= 5 && mo == gh_r200_square_word(b->resource + 0x7f0) &&
          se == gh_r200_square_word(b->resource + 0x7f4));
}
static inline int gh_r200_grab_bound(const gh_actor_motion *m)
{
  return m &&
         gh_r200_grab_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                 m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
