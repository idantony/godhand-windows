#ifndef GH_GAME_ACTOR_MOTION_R201_SOLO_LOCOMOTION_H
#define GH_GAME_ACTOR_MOTION_R201_SOLO_LOCOMOTION_H
#include "game_actor_motion_r201_wave456.h"
#include "game_enemy_actor.h"
/* Pure original solo unarmed source, shared by D08 birth and its retained
 * terminal callers. Equipment identity is not inferred from a room/stamp. */
static inline int gh_r201_solo_unarmed_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r201_solo_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return a->stage == 13 && b->model->motion_owner == &a->motion.motion && p[0x17c3] <= 1 &&
         !a->timers.held && !a->timers.loose && !a->timers.room_weapon_handle &&
         !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         !a->timers.room_weapon_drop_stage && !gh_r202_entry_word(p + 0x6e4) &&
         !gh_r202_entry_word(p + 0x6e8) && !gh_r202_entry_word(p + 0x6ec) &&
         !gh_r202_entry_word(p + 0x6f0) && !gh_r202_entry_word(p + 0x708);
}
static inline int gh_r201_solo_evade_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r201_solo_unarmed_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0xa00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 &&
         start == (p[0x2f7] ? 0u : 0x40c00000u) && blend == 3 && flags == (0x40u | 2u * p[0x17c3]) &&
         mot == gh_r202_entry_word(b->resource + 0xd08) && seq == gh_r202_entry_word(b->resource + 0xd0c);
}

/* 434C70/434E70/435070[20F] select CF8 idle, D18 negative turn,
 * D20 nonnegative turn. Preserve the actual EM08 MD3 registration. */
static inline int gh_r201_solo_idle_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r201_solo_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r202_entry_word(p + 0x2f4) & 0xffffu) == 0x500 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
      flags == 2u * p[0x17c3] && !gh_r202_entry_word(p + 0x6e4) && !gh_r202_entry_word(p + 0x6e8) &&
      !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0) && !gh_r202_entry_word(p + 0x708))
    return mot == gh_r202_entry_word(b->resource + 0xd00) && seq == gh_r202_entry_word(b->resource + 0xd04);
  if (gh_r202_entry_word(p + 0x2f4) > 0x30000u || (gh_r202_entry_word(p + 0x2f4) & 0xffffu) || p[0x2f7] ||
      p[0x17c3] > 1 || flags != 2u * p[0x17c3] || gh_r202_entry_word(p + 0x6e4) ||
      gh_r202_entry_word(p + 0x6e8) || gh_r202_entry_word(p + 0x6ec) || gh_r202_entry_word(p + 0x6f0) ||
      gh_r202_entry_word(p + 0x708))
    return 0;
  const unsigned first = p[0x2f6] >= 2 ? 0xd18 : 0xcf8, last = p[0x2f6] >= 2 ? 0xd20 : 0xcf8;
  for (unsigned row = first; row <= last; row += 8)
    if (mot == gh_r202_entry_word(b->resource + row) && seq == gh_r202_entry_word(b->resource + row + 4))
      return 1;
  return 0;
}
#endif
