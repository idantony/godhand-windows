#ifndef GH_GAME_ENEMY_R700_BODY_AIR_H
#define GH_GAME_ENEMY_R700_BODY_AIR_H
#include "game_actor_motion.h"
#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_r101_md3_square_air.h"
#include "game_actor_motion_r301_em70_square_air.h"
static inline int gh_r700_body_air_parameters(const gh_actor_motion_bindings *b, uint32_t motion,
                                              uint32_t sequence, uint32_t start, unsigned blend,
                                              unsigned flags, unsigned sample)
{
  if(gh_r301_em70_square_air_parameters(b,motion,sequence,start,blend,flags,sample))return 1;
  if(gh_r101_md3_square_air_parameters(b,motion,sequence,start,blend,flags,sample))return 1;
  if (start || blend != 3 || !gh_r700_wave_walk_binding(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = p[0x54a] + 256u * p[0x54b];
  return (gh_r702_word(p + 0x2f4) & 0xff00ffffu) == 0x01000801u &&
         /* On contact the phase advances before the last EB4 sample.
       The EBC call opens on the next Move. */
         (p[0x2f6] == sample || p[0x2f6] == sample + 2 || (sample && p[0x2f6] == 2)) && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && hp && hp < 0x8000 && gh_r702_word(p + 0x17b4) == 10 &&
         gh_r702_word(p + 0x17ac) == hp + 10u &&
         gh_r702_pair(b, motion, sequence, p[0x2f6] == sample + 2 ? 0xebc : 0xeb4);
}

int gh_r700_wave_body_air_sound(const gh_actor_model *, const gh_motion_sound_request *);
#endif
