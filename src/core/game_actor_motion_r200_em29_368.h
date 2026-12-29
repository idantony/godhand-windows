#ifndef GH_GAME_ACTOR_MOTION_R200_EM29_368_H
#define GH_GAME_ACTOR_MOTION_R200_EM29_368_H
#include "game_actor_motion_r200_em1a_square.h"
#include "game_enemy_actor.h"
#include "registered_em27_room363.h"
/* Object201 pinsEM01; request202/1 changes behavior/TXE to229. */
static inline int gh_r200_em29_368_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x200 || !gh_enemy_entry_model_is_r200(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  if (!p || b->model->root.size < 0x1944 || a->stage != 13 || b->model != &e->initialize.model.model ||
      b->model->native_identity != b->model || b->model->motion_owner != &a->motion.motion ||
      b->work != e->b.work || e->request.object_kind != 0x201 || e->request.dependency_kind != 0x202 ||
      e->request.dependency_flags != 1 || e->request.flags != 0x10 || e->request.appearance ||
      e->request.entry_number != 17 || gh_r200_sq_half(p + 0x2fe) != 0x201 ||
      gh_r200_sq_word(p + 0x564) != 0x229 || gh_r200_sq_half(p + 0x640) != 17 ||
      gh_r200_sq_word(p + 0x1644) != 0x10 || gh_r200_sq_word(p + 0x1648) != 0x202 ||
      gh_r200_sq_word(p + 0x164c) != 1 || p[0x1650] || p[0x1651] != 17 || p[0x17c3] > 1 ||
      !e->resource.file_extent_known || e->resource.file_extent != 5101120u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known || a->timers.loose || a->timers.room_weapon_handle ||
      a->timers.room_weapon_factory || a->timers.room_weapon_stage)
    return 0;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&a->timers);
  gh_object_view r;
  return gh_registered_equipment_owner(e, held, 0x368) &&
         gh_registered_equipment_resource(held->weapon, &r);
}
static inline int gh_r200_em29_368_wait_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, uint32_t blend,
                                                   uint16_t flags)
{
  if (!gh_r200_em29_368_resource(b) || start || blend != 10 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  unsigned state = gh_r200_sq_half(p + 0x2f4), row;
  if (!state && p[0x2f6] <= 3 && !p[0x2f7])
    row = p[0x2f6] >= 2 ? 0x454 : 0x44c;
  else if ((state == 0x6b00 || state == 0x6c00) && p[0x2f6] <= 1 && !p[0x2f7])
    row = 0x3e4;
  else
    return 0;
  return mot == gh_r200_sq_word(b->resource + row) && seq == gh_r200_sq_word(b->resource + row + 4);
}
static inline int gh_r200_em29_368_wait_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid &&
         gh_r200_em29_368_wait_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                          m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
