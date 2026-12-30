#ifndef GH_GAME_ENEMY_SIDESTEP_H
#define GH_GAME_ENEMY_SIDESTEP_H

#include "game_enemy_actor.h"
#include "game_enemy_home_rows.h"
#include "../assets/elf_file_span.h"
#include "game_enemy_placement_flags.h"
#include <string.h>

static inline uint32_t gh_sidestep_word(const uint8_t *p)
{
  uint32_t value;
  memcpy(&value, p, sizeof(value));
  return value;
}

/* 2147D0 uses the registered actor's own dependency after 2082C0.
 * Entry registration verifies the manager, original EMS request, active
 * dependency and model. Equipment has a separate right-hand override. */
static inline const gh_enemy_actor *gh_unarmed_sidestep_actor(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->model->root.bytes || b->model->root.size < 0x1978 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return NULL;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  int16_t hp;
  memcpy(&hp, p + 0x54a, sizeof(hp));
  if (p[0x17c3] > 1 || hp <= 0 || gh_sidestep_word(p + 0x6ec) || gh_sidestep_word(p + 0x6f0) ||
      b->work != e->b.work || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || p[0x1650] != e->request.appearance ||
      !gh_enemy_placement_flags_match(e->request.flags, gh_sidestep_word(p + 0x1644)) ||
      gh_sidestep_word(p + 0x1648) != e->request.dependency_kind ||
      gh_sidestep_word(p + 0x164c) != e->request.dependency_flags ||
      (e->exchange_item && !gh_enemy_entry_has_exchange_item(e)) ||
      !gh_enemy_entry_matches_spawn(e, b->work, e->b.init) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return NULL;
  const gh_enemy_actor *actor = gh_enemy_actor_motion_owner(b->model);
  if (!actor)
    return NULL;
  const gh_enemy_timers *t = &actor->timers;
  return t->held || t->loose || t->room_weapon_handle || t->room_weapon_factory || t->room_weapon_stage ||
                 t->room_weapon_drop_stage || gh_enemy_timers_weapon_kind(t)
             ? NULL
             : actor;
}

/* Check both words of one 435D60 row together. Selector 2 is sampled
 * exactly once by Move. Validation consumes no random numbers. After
 * 2705D8 replaces the selector the completed call retains its side. */
static inline unsigned gh_bound_sidestep_row(const gh_actor_motion_bindings *b, size_t motion,
                                             size_t sequence, int after_choice)
{
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_sidestep_word(p + 0x564);
  const unsigned variant = after_choice ? 2u : p[0x2f7];
  for (unsigned side = 0; side < 2; ++side) {
    if (variant != 2 && (variant ^ p[0x17c3]) != side)
      continue;
    const unsigned row = gh_enemy_sidestep_row(dep, (int)side, 0);
    if (row + 8 <= b->resource_bytes && motion == gh_sidestep_word(b->resource + row) &&
        sequence == gh_sidestep_word(b->resource + row + 4))
      return row;
  }
  return 0;
}
/* 214C68 loads one of three continuations from 435F60. The unsigned
 * bounds check in 214C70 also sends dependencies below 214 to 214C94. */
typedef enum { GH_STEP_INVALID, GH_STEP_ATTACK, GH_STEP_RETURN, GH_STEP_TIMED } gh_sidestep_exit;

static inline gh_sidestep_exit gh_sidestep_after_root(const void *elf, size_t bytes, uint32_t dependency)
{
  const uint32_t index = dependency - 0x214u;
  if (index >= 0x66u)
    return GH_STEP_ATTACK;
  const uint8_t *target = gh_elf_file_span(elf, bytes, 0x435f60u + index * 4u, 4);
  if (!target)
    return GH_STEP_INVALID;
  switch (gh_elf_le32(target)) {
  case 0x214c94:
    return GH_STEP_ATTACK;
  case 0x214dc0:
    return GH_STEP_RETURN;
  case 0x214d20:
    return GH_STEP_TIMED;
  default:
    return GH_STEP_INVALID;
  }
}

/* 436100 uses a nonzero test at rank one and unsigned SLTIU limits
 * for the four other Heat categories. */
static inline int gh_sidestep_attack_open(unsigned heat, uint32_t counter)
{
  if (heat < 2 || heat > 5)
    return counter == 0;
  return counter < (heat == 2 ? 2u : heat == 5 ? 100u : 3u);
}
#endif
