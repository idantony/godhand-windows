#include "registered_em27_room363.h"

/* The two fixtures publish different genuine EMS factories. A copy or a
 * changed generation must fail before consuming the wait draw or damage. */
static int check_md4_hand_weapon(gh_enemy_actor *enemy, unsigned expected)
{
  gh_enemy_entry *entry = &enemy->entry;
  gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon_runtime(&enemy->timers);
  const gh_game_mt before = entry->b.init->random;
  const unsigned flags = entry->request.flags & 255u;
  CHECK(gh_em02_spawn_hand(entry, flags) == expected && !gh_em02_spawn_hand(entry, flags ^ 6u));
  CHECK(held && held->weapon && held->weapon->kind == expected && gh_registered_em02_held(entry, held));
  gh_enemy_weapon *weapon = held->weapon;
  const gh_enemy_weapon_init copy = *held;
  CHECK(!gh_registered_em02_held(entry, &copy) && !gh_registered_em02_loose(entry, held));
  const uint16_t kind = weapon->kind;
  weapon->kind = kind == 0x362 ? 0x363 : 0x362;
  CHECK(!gh_registered_em02_held(entry, held));
  weapon->kind = kind;
  ++weapon->resource.source.generation;
  CHECK(!gh_registered_em02_held(entry, held));
  --weapon->resource.source.generation;
  weapon->loose_source_handle = entry->handle;
  CHECK(!gh_registered_em02_held(entry, held));
  weapon->loose_source_handle = 0;
  CHECK(gh_registered_em02_held(entry, held) && !memcmp(&before, &entry->b.init->random, sizeof(before)));
  return 0;
}
