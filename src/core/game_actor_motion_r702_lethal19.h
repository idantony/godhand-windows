#ifndef GH_R702_LETHAL19_RECOIL_H
#define GH_R702_LETHAL19_RECOIL_H
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r702_em09.h"
#include "game_actor_motion_r702_em25.h"
#include "game_actor_motion_r802_take19.h"
#include "game_actor_motion_r803_em2c_take19.h"
#include "game_actor_motion_r803_em1c_take19.h"
#include "game_actor_motion_r805_attack.h"
#include "game_actor_motion_r605_em11.h"
#include "game_actor_motion_r701_walk.h"
#include "game_actor_motion_r700_wave_take19.h"
#include "game_actor_motion_r501_combat.h"
/* Both20C and24F use43E860->24FA18,43EA40->2502A8 and
 *443CA0->25EE6C. R805 keeps its own registered EM4F resource,
 *occurrence and EMS certificate; only the original row family is shared. */
/* REL13C8 EM0D MD4 keeps21A or its real TXE22C, separate from
 *the MD0/201 reinforcement. Original recoil/death tables share EM1A rows. */
static inline int gh_r600_md4_take19(const gh_actor_motion_bindings *b)
{
  return gh_r600_reinforcement_resource(b) && (gh_r702_word(b->model->root.bytes + 0x564) == 0x21a ||
                                               gh_r702_word(b->model->root.bytes + 0x564) == 0x22c);
}
static inline int gh_stage7_take19_md2(const gh_actor_motion_bindings *b)
{
  return gh_r702_md2_binding(b) || gh_r805_em4f_attack_binding(b) ||
    (gh_r506_native_resource(b)&&gh_r702_word(b->model->root.bytes+0x564)==0x20e);
}
/* 24F638 and 25EA54 select by runtime emNo, independently of the room. */
/* The EM76 archive supplies a different occurrence for each fighter.
 * The 20D uses the original 9F8..A20 rows even with HP remaining. */
static inline int gh_r700_live_recoil19(const gh_actor_motion_bindings *b)
{
  return gh_r700_em26_take19_resource(b) || gh_r700_em24_recovery_binding(b) ||
         (gh_r700_em0d25_owner(b) && gh_r702_md2_binding(b));
}
static inline int gh_stage7_take19_owner(const gh_actor_motion_bindings *b)
{
  if(gh_r700_live_recoil19(b))return 1;
  if (gh_r506_native_resource(b)||gh_r501_em17_resource(b)||gh_r605_em11_resource(b)||gh_r802_take19_binding(b)||
      gh_r600_reinforcement_resource(b))
    return 1;
  if (gh_r805_em4f_attack_binding(b))
    return 1;
  if (gh_r803_em1c_take19_binding(b) || gh_r803_native_take19_binding(b))
    return 1;
  if (b && b->work && b->work->room == 0x701)
    return gh_r701_take19_owner(b);
  return gh_r702_em09_binding(b) ||
         (gh_r702_native_binding(b) &&
          (gh_r702_armed_binding(b) || gh_r702_plain_binding(b) || gh_r702_em25_binding(b) ||
           gh_r702_em24_binding(b) || gh_r702_md2_binding(b)));
}
static inline int gh_stage7_take19_em25(const gh_actor_motion_bindings *b)
{
  return gh_r803_em1c_take19_binding(b) || gh_r803_em2c_take19_binding(b) || gh_r702_em25_binding(b) ||
         (gh_r701_take19_owner(b) && gh_r702_word(b->model->root.bytes + 0x564) == 0x225);
}
static inline int gh_stage7_take19_em24(const gh_actor_motion_bindings *b)
{
  return gh_r702_em24_binding(b) || gh_r700_em24_recovery_binding(b) ||
         (gh_r701_take19_owner(b) && gh_r702_word(b->model->root.bytes + 0x564) == 0x224);
}
/* 43E860[228-205]=24F958; 43EA40[228-205]=250210.
 * The armed 43E790[228-227]=24F74C bypasses random weapon drop. */
static inline int gh_r702_19_recoil_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                               size_t sequence, uint32_t start, unsigned blend,
                                               uint16_t flags)
{
  if (!gh_stage7_take19_owner(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r702_word(p + 0x2f4) % 0x10000u != 0x301 ||
      (p[0x2f6]>3&&!(gh_r600_reinforcement_resource(b)&&p[0x2f6]<=5)) || p[0x2f7] ||
      ((!gh_r700_live_recoil19(b))&&(p[0x54a]||p[0x54b])) ||
      !gh_r702_word(p + 0x17ac) || (gh_r702_word(p + 0x17b4) != 10 && gh_r702_word(p + 0x17b4) != 20) ||
      ((!gh_r700_live_recoil19(b))&&gh_r702_word(p+0x17ac)>gh_r702_word(p+0x17b4)) ||
      p[0x17c3] > 1 || start ||
      flags != 2u * p[0x17c3])
    return 0;
  if (gh_r700_live_recoil19(b)) {
    const unsigned before = gh_r702_word(p + 0x17ac), power = gh_r702_word(p + 0x17b4);
    const unsigned hp = p[0x54a] | (unsigned)p[0x54b] << 8;
    if (before > (unsigned)(p[0x548] | (unsigned)p[0x549] << 8) ||
        hp != (before > power ? before - power : 0))
      return 0;
  }
  /*24F690..24F6CC: off-ground phase2 retains its flight C1 as4/5.
   *2507A4/B4 never binds a landing until the actual ground bit returns. */
  if (gh_r600_reinforcement_resource(b) && p[0x2f6] >= 4) {
    const unsigned base = gh_r600_md4_take19(b) ? 0x1270u : 0x548u;
    return blend == 2 &&
           (gh_r702_pair(b, motion, sequence, base) || gh_r702_pair(b, motion, sequence, base + 8) ||
            gh_r702_pair(b, motion, sequence, base + 16));
  }
  /*43E860[226-205] and43EA40[226-205] share these EM11 rows. */
  if (gh_r605_em11_resource(b)||gh_r700_em26_take19_resource(b)) {
    if (blend == 2 && p[0x2f6] <= 2)
      return gh_r702_pair(b, motion, sequence, 0xe3c) || gh_r702_pair(b, motion, sequence, 0xe44) ||
             gh_r702_pair(b, motion, sequence, 0xe4c);
    if (blend == 5 && p[0x2f6] >= 2)
      return gh_r702_pair(b, motion, sequence, 0xe54) || gh_r702_pair(b, motion, sequence, 0xe5c);
    return 0;
  }
  if (gh_stage7_take19_md2(b)) {
    /*24F638 advances phase1 to2 after the last9F8/A00/A08 sample.
     * The next Move still owns that completed blend2 C1; phase2 then
     * issues the distinct A10/A18/A20 landing with blend5. Keep the
     * original Take/resource receipt in the caller, rather than
     * mistaking the retained fall for a newly issued landing. */
    if (p[0x2f6] == 2 && blend == 2)
      return gh_r702_pair(b, motion, sequence, 0x9f8) || gh_r702_pair(b, motion, sequence, 0xa00) ||
             gh_r702_pair(b, motion, sequence, 0xa08);
    const unsigned base = p[0x2f6] >= 2 ? 0xa10u : 0x9f8u;
    if (blend != (p[0x2f6] >= 2 ? 5u : 2u))
      return 0;
    return gh_r702_pair(b, motion, sequence, base) || gh_r702_pair(b, motion, sequence, base + 8) ||
           gh_r702_pair(b, motion, sequence, base + 16);
  }
  if ((gh_stage7_take19_em24(b)||gh_r702_em09_binding(b))) {
    if (blend == 2 && p[0x2f6] <= 2)
      return gh_r702_pair(b, motion, sequence, 0x16b0) || gh_r702_pair(b, motion, sequence, 0x16b8);
    if (blend == 5 && p[0x2f6] >= 2)
      return gh_r702_pair(b, motion, sequence, 0x16c0) || gh_r702_pair(b, motion, sequence, 0x16c8);
    return 0;
  }
  if (gh_stage7_take19_em25(b) || gh_r600_md4_take19(b)) {
    if (blend == 2 && p[0x2f6] <= 2)
      return gh_r702_pair(b, motion, sequence, 0x1270) || gh_r702_pair(b, motion, sequence, 0x1278) ||
             gh_r702_pair(b, motion, sequence, 0x1280);
    if (blend == 5 && p[0x2f6] >= 2)
      return gh_r702_pair(b, motion, sequence, 0x1288) || gh_r702_pair(b, motion, sequence, 0x1290);
    return 0;
  }
  if (blend == 2 && p[0x2f6] <= 2)
    return gh_r702_pair(b, motion, sequence, 0x548) || gh_r702_pair(b, motion, sequence, 0x550) ||
           gh_r702_pair(b, motion, sequence, 0x558);
  if (blend == 5 && p[0x2f6] >= 2)
    return gh_r702_pair(b, motion, sequence, 0x560) || gh_r702_pair(b, motion, sequence, 0x568);
  return 0;
}
static inline int gh_r702_19_bound_recoil(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid &&
         gh_r702_19_recoil_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                      m->blend_frames, m->flags);
}
static inline int gh_r702_19_landing_tail(const gh_actor_motion *m)
{
  if (!m || !gh_stage7_take19_owner(&m->b))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  /* EM11's real25FE30 success publishes0202 while E54/E5C still owns
   * the completed landing sample. Preserve that call across death entry. */
  return (gh_r702_word(p + 0x2f4) == 0x102u ||
          (gh_r605_em11_resource(&m->b) && gh_r702_word(p + 0x2f4) == 0x202u)) &&
         !p[0x54a] && !p[0x54b] && p[0x17c3] <= 1 && !m->start_frame_bits && m->blend_frames == 5 &&
         m->flags == 2u * p[0x17c3] && m->bound && m->complete && m->sequence_valid &&
         (gh_r605_em11_resource(&m->b)
              ? (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xe54) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xe5c))
          : gh_stage7_take19_md2(&m->b)
              ? (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xa10) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xa18) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xa20))
          : (gh_stage7_take19_em24(&m->b) || gh_r702_em09_binding(&m->b))
              ? (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x16c0) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x16c8))
          : (gh_stage7_take19_em25(&m->b) || gh_r600_md4_take19(&m->b))
              ? (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1288) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x1290))
              : (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x560) ||
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x568)));
}
#endif
