#ifndef GH_GAME_ENEMY_R400_DEAD_RETIRE_H
#define GH_GAME_ENEMY_R400_DEAD_RETIRE_H
#include "game_enemy_actor.h"
#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r400_retire_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r400_retire_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
/* Original290770/312708 keeps the same registered actor until mode3.
 * This certifies only the observed completed stamp0 Give07 standing death. */
static inline int gh_r400_dead_retirement_owner(const gh_enemy_actor *enemy)
{
  if (!enemy)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  if (!e->b.work || e->b.work->room != 0x400 || !p || e->object.view.size < 0x1978 ||
      e->request.object_kind != 0x210 || e->request.entry_number || e->request.dependency_kind != 0x248 ||
      e->request.flags || e->request.dependency_flags || e->initialize.model.occurrence != 1 ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x400) ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->root.bytes != p ||
      model->motion_owner != m || m->b.model != model || e->object.view.original_vtable214 != 0x4479c8 ||
      gh_r400_retire_word(p + 0x214) != 0x4479c8 || gh_r400_retire_half(p + 0x2fe) != 0x210 ||
      gh_r400_retire_word(p + 0x564) != 0x248 || gh_r400_retire_half(p + 0x640) ||
      gh_r400_retire_word(p + 0x1644) || gh_r400_retire_word(p + 0x1648) != 0x248 ||
      gh_r400_retire_word(p + 0x164c) || p[0x1650] || p[0x1651] ||
      gh_r400_retire_word(p + 0x2f4) != 0x30202u || gh_r400_retire_half(p + 0x54a) || p[0x531] != 0xff ||
      (gh_r400_retire_word(p + 0x16d4) & 0x101002u) != 2u || !(gh_r400_retire_half(p + 0x62c) & 4u) ||
      !gh_r400_retire_word(p + 0x17ac) || gh_r400_retire_word(p + 0x17ac) > 3 ||
      gh_r400_retire_word(p + 0x17b4) != 3 || gh_r400_retire_half(p + 0x434) || !p[0x436] || p[0x17c3] ||
      enemy->timers.held || enemy->timers.loose || enemy->timers.room_weapon_handle ||
      gh_r400_retire_word(p + 0x6ec) || gh_r400_retire_word(p + 0x6f0) || !m->bound || !m->complete ||
      !m->sequence_valid || m->original_call.complete || (m->motion.flags & 1u) || !m->motion.frames ||
      e->resource.file_extent != 3634176u || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->motion.bytes != e->resource.bytes ||
      m->motion.size != e->resource.file_extent)
    return 0;
  float frame;
  memcpy(&frame, p + 0x430, 4);
  const uint8_t *r = e->resource.bytes;
  return frame == (float)(m->motion.frames - 1) &&
         ((m->motion.offset == gh_r400_retire_word(r + 0x1338) &&
           m->sequence_offset == gh_r400_retire_word(r + 0x133c)) ||
          (m->motion.offset == gh_r400_retire_word(r + 0x1340) &&
           m->sequence_offset == gh_r400_retire_word(r + 0x1344)));
}
#endif
