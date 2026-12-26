#ifndef GH_R702_LETHAL19_DEATH_H
#define GH_R702_LETHAL19_DEATH_H
#include "game_actor_motion_r702_lethal19.h"
#include "game_enemy_actor.h"
/*443AC0[224-205]=25EA54: one draw selects1760/1768.
 *25EB20 binds blend five/raw t1 zero (release). */
/* 25E790 uses the default 338/340 pair for the plain EM01
 * receiver. MD2, EM25 and EM24 select their own two rows through 443AC0. */
static inline unsigned gh_r702_body_death_base(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry)
    return 0;
  /* 443AC0 routes both EM44 partners to 25EAF0.
   * EM44's leader uses the default 25E8A0 pair. */
  if (gh_r803_em1c_take19_binding(b) || gh_r803_em2c_take19_binding(b))
    return 0x1338;
  if (gh_r803_native_take19_binding(b))
    return 0x338;
  /*443AC0 selects original25E8A0 for202/203/216/217:338/340. */
  if(gh_r506_native_resource(b))return gh_r702_word(b->model->root.bytes+0x564)==0x20e?0xacc:0x338;
  if (gh_r501_em17_resource(b))
    return 0x338;
  /*443AC0:201 defaults25E8A0;21A/22C select25EAF0. */
  if (gh_r600_reinforcement_resource(b))
    return gh_r600_md0_dependency(gh_r702_word(b->model->root.bytes + 0x564)) ? 0x338 : 0x1338;
  const unsigned stamp = b->model->enemy_entry->request.entry_number;
  if ((stamp == 6 || stamp == 9) && gh_r702_plain_binding(b))
    return 0x338;
  if (gh_r702_md2_binding(b))
    return 0xacc;
  if ((stamp == 1 || stamp == 4 || stamp == 7 || stamp == 10) && gh_r702_em25_binding(b))
    return 0x1338;
  return gh_r702_em24_binding(b) ? 0x1760 : 0;
}
static inline int gh_r702_body_death_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                size_t sequence, uint32_t start, unsigned blend,
                                                uint16_t flags)
{
  const unsigned base=gh_r702_body_death_base(b);
  if (!base || start || blend != 5)return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r702_word(p + 0x2f4) & 0xffffu;
  return (state == 2 || state == 0x202) && !p[0x2f7] && !p[0x54a] && !p[0x54b] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && gh_r702_word(p + 0x17ac) > 0 && gh_r702_word(p + 0x17ac) <= 10 &&
         (gh_r702_word(p + 0x17b4) == 10 ||
          (gh_r600_reinforcement_resource(b) &&
           (gh_r702_word(p + 0x17b4) == 1 || gh_r702_word(p + 0x17b4) == 3 || gh_r702_word(p + 0x17b4) == 4) &&
           gh_r702_word(p + 0x17ac) <= gh_r702_word(p + 0x17b4)) ||
          ((gh_r501_em17_resource(b)||gh_r506_native_resource(b)) && (gh_r702_word(p + 0x17b4) == 3 || gh_r702_word(p + 0x17b4) == 4) &&
           gh_r702_word(p + 0x17ac) <= gh_r702_word(p + 0x17b4))) &&
         /*443AC0[225-205]->25EAF0 selects1338/1340 with one MT.
          * Both native standing-death arms bind blend5/release1. */
         (gh_r702_pair(b, motion, sequence, base) || gh_r702_pair(b, motion, sequence, base + 8));
}
/*443CA0:225->25F02C,228->25EDF4. Own EM1E rows, not boss death clips. */
static inline int gh_r702_19_death_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                              size_t sequence, uint32_t start, unsigned blend,
                                              uint16_t flags)
{
  if(gh_r702_body_death_parameters(b,motion,sequence,start,blend,flags))return 1;
  if (b && b->model && gh_enemy_r600_wall_timeout_death(b->model)) {
    const uint8_t *p = b->model->root.bytes;
    if ((gh_r702_word(p + 0x2f4) & 65535u) == 0x202u && p[0x2f7] <= 1 && !p[0x54a] && !p[0x54b] && !start &&
        blend == 5 && p[0x17c3] <= 1 && flags == 2u * p[0x17c3]) {
      if (gh_r600_md0_dependency(gh_r702_word(p + 0x564)))
        return gh_r702_pair(b, motion, sequence, 0x370) || gh_r702_pair(b, motion, sequence, 0x378) ||
               gh_r702_pair(b, motion, sequence, 0x380) || gh_r702_pair(b, motion, sequence, 0x388);
      return gh_r702_pair(b, motion, sequence, 0x1390) || gh_r702_pair(b, motion, sequence, 0x1398);
    }
  }
  if (b && b->model && gh_enemy_r600_void_death(b->model)) {
    const uint8_t *p = b->model->root.bytes;
    if ((gh_r702_word(p + 0x2f4) & 65535u) == 0x202u && p[0x2f7] <= 1 && !p[0x54a] && !p[0x54b] && !start &&
        blend == 5 && p[0x17c3] <= 1 && flags == 2u * p[0x17c3]) {
      if (gh_r702_word(p + 0x564) == 0x201)
        return gh_r702_pair(b, motion, sequence, 0x370) || gh_r702_pair(b, motion, sequence, 0x378) ||
               gh_r702_pair(b, motion, sequence, 0x380) || gh_r702_pair(b, motion, sequence, 0x388);
      return gh_r702_pair(b, motion, sequence, 0x1390) || gh_r702_pair(b, motion, sequence, 0x1398);
    }
  }
  if (!gh_stage7_take19_owner(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r702_word(p + 0x2f4) & 0xffffu;
  if ((state != 0x102 && state != 0x202) || p[0x2f7] || p[0x54a] || p[0x54b] || !gh_r702_word(p + 0x17ac) ||
      gh_r702_word(p + 0x17ac) > gh_r702_word(p + 0x17b4) ||
      (gh_r702_word(p + 0x17b4) != 10 && gh_r702_word(p + 0x17b4) != 20) || start || blend != 5 ||
      p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  /*443CA0[211-205]->25EFFC selects EM11 F64/F6C from sampled200. */
  if(gh_r605_em11_resource(b))return gh_r702_pair(b,motion,sequence,0xf64)||gh_r702_pair(b,motion,sequence,0xf6c);
  if(gh_stage7_take19_md2(b))return gh_r702_pair(b,motion,sequence,0xb3c)||gh_r702_pair(b,motion,sequence,0xb44);
  if ((gh_stage7_take19_em24(b)||gh_r702_em09_binding(b)))
    return gh_r702_pair(b, motion, sequence, 0x17b0) || gh_r702_pair(b, motion, sequence, 0x17b8);
  if (gh_stage7_take19_em25(b) || gh_r600_md4_take19(b))
    return gh_r702_pair(b, motion, sequence, 0x1390) || gh_r702_pair(b, motion, sequence, 0x1398);
  return gh_r702_pair(b, motion, sequence, 0x370) || gh_r702_pair(b, motion, sequence, 0x378) ||
         gh_r702_pair(b, motion, sequence, 0x380) || gh_r702_pair(b, motion, sequence, 0x388);
}
static inline int gh_r702_19_bound_death(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid &&
         gh_r702_19_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                     m->blend_frames, m->flags);
}
#endif
