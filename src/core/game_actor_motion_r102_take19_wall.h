#ifndef GH_GAME_ACTOR_MOTION_R102_TAKE19_WALL_H
#define GH_GAME_ACTOR_MOTION_R102_TAKE19_WALL_H
#include "game_enemy_actor.h"
#include "game_enemy_r700_wall_debit.h"
#include <string.h>
static inline uint32_t gh_r102_wall_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r102_wall_half(const uint8_t *p)
{
  return p[0] + 256u * p[1];
}
/* A queued voice or emitter can outlive the motion. Validate the same
 * registered model and issuing resource generation without consulting
 * the current action, the room or a particular archive's length. */
static inline int gh_md0_wall_source_live(const gh_actor_model *m, uint32_t handle,
                                          const gh_object_source_witness *birth)
{
  if (!m || !m->work || !m->enemy_entry || !handle || !birth || !birth->owner)
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_object_source_witness *now = &e->resource.source;
  return m == &e->initialize.model.model && e->handle == handle && e->b.work == m->work &&
         e->request.object_kind == 0x202 && e->request.dependency_kind == 0x200 &&
         !e->request.dependency_flags && !e->initialize.model.occurrence &&
         (gh_enemy_entry_model_has_registered_resource(m) || gh_enemy_entry_model_has_marked_resource(m)) &&
         e->resource.bytes && e->resource.file_extent >= 0x5b0u && birth->owner == now->owner &&
         birth->owner_identity == now->owner_identity && birth->generation == now->generation &&
         birth->bytes == now->bytes && birth->size == now->size && birth->kind == now->kind &&
         !gh_game_objects_validate_source(birth->owner, birth, e->resource.bytes, e->resource.file_extent);
}
/* The default MD0 wall table is selected by the model, independently
 * of the room. The retained Take and resource generation bind both
 * halves of the wall response even when the hit area has been reused. */
static inline int gh_r102_take19_receipt_resource(const gh_actor_motion_bindings *b, int paid)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->work ||
      b->model->work != b->work || !gh_enemy_entry_model_has_registered_resource(b->model) ||
      !gh_enemy_entry_model_is_default_counter(b->model) || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *enemy = (const gh_enemy_actor *)e;
  const uint8_t *p = b->model->root.bytes;
  const gh_object_source_witness *r = &enemy->r102_wall19.resource;
  if (!p || b->model->root.size < 0x1944 || enemy->r102_wall19.valid != (paid ? 2 : 1) ||
      b->model->motion_owner != &enemy->motion.motion ||
      !gh_md0_wall_source_live(b->model, enemy->r102_wall19.handle, r) ||
      e->request.flags != enemy->r102_wall19.request_flags ||
      gh_r102_wall_half(p + 0x640) != e->request.entry_number || p[0x1650] != e->request.appearance ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      !enemy->r102_wall19.source || enemy->r102_wall19.source->bytes != enemy->r102_wall19.source_bytes ||
      enemy->r102_wall19.stage > 8 ||
      enemy->r102_wall19.debit != (paid ? 0 : gh_enemy_wall_debit(enemy->r102_wall19.stage)) ||
      !enemy->r102_wall19.saved || enemy->r102_wall19.saved > gh_r102_wall_half(p + 0x548) ||
      (enemy->r102_wall19.power != 10 && enemy->r102_wall19.power != 20) ||
      enemy->r102_wall19.before != (enemy->r102_wall19.saved > enemy->r102_wall19.power
                                        ? enemy->r102_wall19.saved - enemy->r102_wall19.power
                                        : 0) ||
      enemy->r102_wall19.after != (paid ? enemy->r102_wall19.before
                                   : enemy->r102_wall19.before > enemy->r102_wall19.debit
                                       ? enemy->r102_wall19.before - enemy->r102_wall19.debit
                                       : 0) ||
      gh_r102_wall_half(p + 0x54a) != enemy->r102_wall19.after ||
      gh_r102_wall_word(p + 0x17ac) != enemy->r102_wall19.saved ||
      gh_r102_wall_word(p + 0x17b4) != enemy->r102_wall19.power || p[0x17c3] > 1 ||
      gh_r102_wall_word(p + 0x6e4) || gh_r102_wall_word(p + 0x6e8) || gh_r102_wall_word(p + 0x6ec) ||
      gh_r102_wall_word(p + 0x6f0) || enemy->timers.held || enemy->timers.loose ||
      enemy->timers.room_weapon_handle)
    return 0;
  return paid ? gh_r102_wall_half(p + 0x2f4) == 0x301 && (p[0x2f6] == 1 || p[0x2f6] == 2) && !p[0x2f7]
              : gh_r102_wall_half(p + 0x2f4) == 0x401 && p[0x2f6] >= 2 && p[0x2f6] <= 5 && p[0x2f7] <= 1;
}
static inline int gh_r102_wall_resource(const gh_actor_motion_bindings *b)
{
  return gh_r102_take19_receipt_resource(b, 0);
}
static inline unsigned gh_r102_wall_row(const gh_actor_motion_bindings *b, int recovery)
{
  if (!gh_r102_wall_resource(b))
    return 0;
  return (b->model->root.bytes[0x2f7] ? 0x59cu : 0x578u) + (recovery ? 12u : 0u);
}
static inline int gh_r102_wall_pair(const gh_actor_motion *m, unsigned row, unsigned blend)
{
  return m && row && m->bound && m->complete && m->sequence_valid && m->motion.bytes == m->b.resource &&
         m->motion.size == m->b.resource_bytes &&
         m->motion.offset == gh_r102_wall_word(m->b.resource + row) &&
         m->sequence_offset == gh_r102_wall_word(m->b.resource + row + 4) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) && !m->start_frame_bits &&
         m->blend_frames == blend && m->flags == 2u * m->b.model->root.bytes[0x17c3];
}
/* This proof survives the consumed Take packet and Move damage cursor. */
static inline int gh_r102_take19_wall_birth(const gh_actor_motion *m)
{
  return m && gh_r102_take19_receipt_resource(&m->b, 1) && !m->step_stage && !m->sequence_stage &&
         !m->sequence_pending &&
         (gh_r102_wall_pair(m, 0x548, 2) || gh_r102_wall_pair(m, 0x550, 2) ||
          gh_r102_wall_pair(m, 0x558, 2));
}
static inline int gh_r102_wall_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r102_wall_resource(&m->b))
    return 0;
  const unsigned phase = m->b.model->root.bytes[0x2f6];
  if (phase == 2)
    return gh_r102_wall_pair(m, 0x548, 2) || gh_r102_wall_pair(m, 0x550, 2) ||
           gh_r102_wall_pair(m, 0x558, 2);
  return gh_r102_wall_pair(m, gh_r102_wall_row(&m->b, phase == 5), 3);
}
#endif
