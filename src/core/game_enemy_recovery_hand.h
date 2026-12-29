#ifndef GH_GAME_ENEMY_RECOVERY_HAND_H
#define GH_GAME_ENEMY_RECOVERY_HAND_H

#include "game_enemy_timers.h"
#include "registered_em27_room363.h"

/* A drop changes the get-up row, but a detached object still has a
 * generation and a source. Never treat a broken attachment as empty. */
static inline int gh_enemy_recovery_hand(const gh_enemy_entry *entry, const gh_enemy_timers *t)
{
  if (!entry || !t || t->room_weapon_handle || t->room_weapon_factory || t->room_weapon_stage ||
      t->room_weapon_drop_stage || (t->held && t->loose))
    return 0;
  const unsigned dep = entry->request.dependency_kind;
  if (t->held) {
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(t);
    return dep == 0x202 ? gh_registered_em02_held(entry, held)
                        : dep == 0x203 && gh_registered_em03_owner361(entry) &&
                              gh_registered_equipment_owner(entry, held, 0x361);
  }
  if (t->loose) {
    const gh_enemy_weapon_init *loose = gh_enemy_timers_loose_weapon_runtime(t);
    return dep == 0x202 ? gh_registered_em02_loose(entry, loose)
                        : dep == 0x203 && gh_registered_em03_loose361(entry, loose);
  }
  return 1;
}

#endif
