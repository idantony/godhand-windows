#ifndef GH_GAME_ENEMY_UNARMED_MOTION_H
#define GH_GAME_ENEMY_UNARMED_MOTION_H

#include "game_enemy_actor.h"
#include "game_enemy_placement_flags.h"
#include <string.h>

static inline uint32_t gh_unarmed_word(const uint8_t *p)
{
  uint32_t value;
  memcpy(&value, p, sizeof(value));
  return value;
}

/* Keep equipment dispatch distinct from authentication. A failed
 * resource check on an unarmed caller must not select another backend. */
static inline int gh_motion_hands_empty(const gh_enemy_actor *actor, const uint8_t *p)
{
  const gh_enemy_timers *t = &actor->timers;
  return !gh_unarmed_word(p + 0x6ec) && !gh_unarmed_word(p + 0x6f0) && !t->held && !t->loose &&
         !t->room_weapon_handle && !t->room_weapon_factory && !t->room_weapon_stage &&
         !t->room_weapon_drop_stage && !gh_enemy_timers_weapon_kind(t);
}

/* 2147D0 and 21A538 use the registered actor's own dependency after 2082C0.
 * Entry registration verifies the manager, original EMS request, active
 * dependency and model. Equipment has a separate right-hand override. */
static inline const gh_enemy_actor *gh_own_motion_actor(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->model->root.bytes || b->model->root.size < 0x1978 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return NULL;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  int16_t hp;
  memcpy(&hp, p + 0x54a, sizeof(hp));
  if (p[0x17c3] > 1 || hp <= 0 || b->work != e->b.work || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || p[0x1650] != e->request.appearance ||
      !gh_enemy_placement_flags_match(e->request.flags, gh_unarmed_word(p + 0x1644)) ||
      gh_unarmed_word(p + 0x1648) != e->request.dependency_kind ||
      gh_unarmed_word(p + 0x164c) != e->request.dependency_flags ||
      (e->exchange_item && !gh_enemy_entry_has_exchange_item(e)) ||
      !gh_enemy_entry_matches_spawn(e, b->work, e->b.init) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return NULL;
  return gh_enemy_actor_motion_owner(b->model);
}

static inline const gh_enemy_actor *gh_unarmed_motion_actor(const gh_actor_motion_bindings *b)
{
  const gh_enemy_actor *actor = gh_own_motion_actor(b);
  return actor && gh_motion_hands_empty(actor, b->model->root.bytes) ? actor : NULL;
}

/* 223470 keeps the rank selected at issue. The effect, hit area and
 * counter may outlive the AI action which issued the clip. */
static inline int gh_unarmed_capture_pair(const gh_actor_motion_bindings *b, size_t motion, size_t seq)
{
  return b && b->resource && b->resource_bytes >= 0x6f4 && motion == gh_unarmed_word(b->resource + 0x6e8) &&
         (seq == gh_unarmed_word(b->resource + 0x6ec) || seq == gh_unarmed_word(b->resource + 0x6f0));
}

static inline int gh_issued_unarmed_capture(const gh_enemy_entry *e, const gh_actor_motion *m)
{
  return e && m && m->blend_frames == 3 && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
         gh_unarmed_capture_pair(&m->b, m->motion.offset, m->sequence_offset);
}

#endif
