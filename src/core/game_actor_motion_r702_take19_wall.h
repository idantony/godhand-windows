#ifndef GH_R702_TAKE19_WALL_H
#define GH_R702_TAKE19_WALL_H
#include "game_actor_motion_r702_lethal19.h"
#include "game_actor_motion_r701_melee.h"
#include "game_actor_motion_r700_wave_take19.h"
/* R701 EM1D, EMS 203 with TXE 22A. 2511FC/2513F4 select 578/59C
 * (the alternate sequence is only for 801 and 806). 251718/251898
 * select the matching 584/5A8 recovery rows. */
static inline int gh_r701_txe22a_wall(const gh_actor_motion_bindings *b)
{
  return gh_r701_take19_owner(b) && gh_r701_melee_resource(b, 0x22a);
}
static inline int gh_r702_19_wall_scope(const gh_actor_motion_bindings *b)
{
  /* The EM0D reinforcements share the wall selector. MD0 enters from
   * 548/550/558 and MD4 retains its own flight rows before the handoff. */
  if (!gh_r700_em26_take19_resource(b) && !gh_r702_md2_binding(b) && !gh_r501_em17_resource(b) && !gh_r600_reinforcement_resource(b) &&
      !gh_r803_native_take19_binding(b) && !gh_r802_take19_binding(b) && !gh_stage7_take19_em24(b) &&
      !gh_stage7_take19_em25(b) && !gh_r701_txe22a_wall(b) &&
      !(gh_r702_native_binding(b) && (gh_r702_armed_binding(b) || gh_r702_plain_binding(b))))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned power = gh_r702_word(p + 0x17b4), before = gh_r702_word(p + 0x17ac);
  return (gh_r700_em26_take19_resource(b) || (!p[0x54a] && !p[0x54b] && before <= power)) &&
         p[0x17c3] <= 1 && (power == 10 || power == 20) && before &&
         before <= ((unsigned)p[0x548] | ((unsigned)p[0x549] << 8)) && gh_r702_word(p + 0x17a4) >= power &&
         gh_r702_word(p + 0x17a8) >= power;
}
/*43F110/310/510/710:224->16D8/16F8/16E0/1700;
 *225->12A0/12C0/12A8/12C8;228/default->578/59C/584/5A8. */
static inline unsigned gh_r702_19_wall_row(const gh_actor_motion_bindings *b, int recovery)
{
  if (!gh_r702_19_wall_scope(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r702_word(p + 0x2f4) & 0xffffu) != 0x401 || p[0x2f6] < 2 || p[0x2f6] > 5 || p[0x2f7] > 1)
    return 0;
  /*43F110/310/510/710[20D-205] select2512C8/25144C/25176C/2518C8.
   * Native MD2 keeps A30/A50 primary and A38/A58 recovery rows. */
  /*43F110/310/510/710[dep-202]:20F and226 share EM11 wall rows. */
  if(gh_r700_em26_take19_resource(b))return (p[0x2f7]?0xe94u:0xe74u)+(recovery?8u:0u);
  if(gh_r702_md2_binding(b))return (p[0x2f7]?0xa50u:0xa30u)+(recovery?8u:0u);
  if (gh_stage7_take19_em24(b))
    return (p[0x2f7] ? 0x16f8u : 0x16d8u) + (recovery ? 8u : 0u);
  if (gh_stage7_take19_em25(b))
    return (p[0x2f7] ? 0x12c0u : 0x12a0u) + (recovery ? 8u : 0u);
  return (p[0x2f7] ? 0x59cu : 0x578u) + (recovery ? 12u : 0u);
}
static inline int gh_r702_19_wall_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                             size_t sequence, uint32_t start, unsigned blend,
                                             uint16_t flags)
{
  const unsigned row = gh_r702_19_wall_row(b, b && b->model && b->model->root.bytes[0x2f6] >= 4);
  return row && !start && blend == 3 && flags == 2u * b->model->root.bytes[0x17c3] &&
         gh_r702_pair(b, motion, sequence, row);
}
static inline int gh_r702_19_bound_wall(const gh_actor_motion *m)
{
  if (!m || !m->b.model)
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  const unsigned row = gh_r702_19_wall_row(&m->b, p[0x2f6] == 5);
  return row && p[0x2f6] >= 3 && m->blend_frames == 3 && !m->start_frame_bits &&
         m->flags == 2u * p[0x17c3] &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) &&
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row);
}
static inline int gh_r702_19_wall_tail(const gh_actor_motion *m)
{
  if (!m || !gh_r702_19_wall_scope(&m->b))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  /* A successful 25FE30 clears the transform bit and enters 0202
   * with the same completed wall recovery, before 25E600 binds death. */
  const unsigned state = gh_r702_word(p + 0x2f4);
  const int transformed = state == 0x202u && !(gh_r702_word(p + 0x16d0) & 0x200u) &&
                          gh_r701_take19_owner(&m->b) &&
                          (gh_r701_txe22a_wall(&m->b) || gh_stage7_take19_em25(&m->b));
  const int wave=gh_r700_em26_take19_resource(&m->b)&&state==0xd01u;
  if ((state != 0x102u && !transformed && !wave) || (!(p[0x3ac] & 0x10u) && !p[0x436]) || m->blend_frames != 3 ||
      m->start_frame_bits || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  if(gh_r700_em26_take19_resource(&m->b))
    return gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,0xe7c)||
           gh_r702_pair(&m->b,m->motion.offset,m->sequence_offset,0xe9c);
  const unsigned a = gh_r702_md2_binding(&m->b)     ? 0xa38
                     : gh_stage7_take19_em24(&m->b) ? 0x16e0
                     : gh_stage7_take19_em25(&m->b) ? 0x12a8
                                                    : 0x584;
  const unsigned b = gh_r702_md2_binding(&m->b)     ? 0xa58
                     : gh_stage7_take19_em24(&m->b) ? 0x1700
                     : gh_stage7_take19_em25(&m->b) ? 0x12c8
                                                    : 0x5a8;
  return gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, a) ||
         gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, b);
}
#endif
