#ifndef GH_R301_EM0C_SQUARE_DEATH_H
#define GH_R301_EM0C_SQUARE_DEATH_H
#include "game_actor_motion_r301_em0c_jump.h"
#include "game_enemy_actor.h"
/* The original paid fields outlive the consumed Take. Only actual
 * Square3/6 saturation on REL11C8's two MD2 entrants is admitted. */
static inline int gh_r301_em0c_square_death_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_em0c_jump_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned before = gh_r702_word(p + 0x17ac), paid = gh_r702_word(p + 0x17b4);
  if (a->stage != 13 || b->model->motion_owner != &a->motion.motion || a->timers.held || a->timers.loose ||
      a->timers.room_weapon_factory || a->timers.room_weapon_handle || a->timers.room_weapon_stage ||
      a->timers.room_weapon_drop_stage || (gh_r702_word(p + 0x548) >> 16) ||
      !(gh_r702_word(p + 0x548) & 65535u) || !before || before > (gh_r702_word(p + 0x548) & 65535u) ||
      !((paid == 3 && before <= 3) || (paid == 6 && before <= 6)) || p[0x2f4] != 2 ||
      (p[0x2f5] != 0 && p[0x2f5] != 2) || p[0x2f7] || p[0x17c3] > 1)
    return 0;
  static const unsigned slots[] = {0x6e4, 0x6e8, 0x6ec, 0x6f0, 0x700, 0x704, 0x708, 0x70c, 0x730, 0x738};
  for (unsigned i = 0; i < sizeof(slots) / sizeof(*slots); i++)
    if (gh_r702_word(p + slots[i]))
      return 0;
  return 1;
}
#endif
