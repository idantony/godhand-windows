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
 * Same original standing death for the canonical unarmed R400 resource class. */
static inline int gh_r400_dead_retirement_phase(const gh_enemy_actor *enemy, int marked)
{
  if (!enemy || marked<0 || marked>2)
    return 0;
  const int dropping=marked==2, retired=marked==1;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  unsigned native_model;
  if (!e->b.work || e->b.work->room != 0x400 || !p || e->object.view.size < 0x1978 ||
      !gh_enemy_r400_em10_model(&e->request, gh_r400_retire_word(p + 0x564), &native_model) ||
      e->request.flags || e->initialize.model.occurrence != native_model ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x400) ||
      !(retired ? (gh_enemy_entry_model_has_marked_resource(model) ||
                  gh_enemy_entry_model_has_r400_death_tail_resource(model))
               : gh_enemy_entry_model_has_registered_resource(model)) ||
      model->root.bytes != p || model->motion_owner != m || m->b.model != model ||
      e->object.view.original_vtable214 != 0x4479c8 || gh_r400_retire_word(p + 0x214) != 0x4479c8 ||
      gh_r400_retire_half(p + 0x2fe) != 0x210 ||
      gh_r400_retire_half(p + 0x640) != e->request.entry_number ||
      gh_r400_retire_word(p + 0x1644) != e->request.flags ||
      gh_r400_retire_word(p + 0x1648) != e->request.dependency_kind ||
      gh_r400_retire_word(p + 0x164c) != e->request.dependency_flags || p[0x1650] ||
      p[0x1651] != e->request.entry_number ||
      gh_r400_retire_word(p + 0x2f4) != (dropping?0x202u:retired?0x40202u:0x30202u) || gh_r400_retire_half(p + 0x54a) ||
      p[0x531] != 0xff || (gh_r400_retire_word(p + 0x16d4) & 0x101002u) != 2u ||
      !(gh_r400_retire_half(p + 0x62c) & 4u) || !gh_r400_retire_word(p + 0x17ac) ||
      gh_r400_retire_word(p + 0x17ac) > 3 || gh_r400_retire_word(p + 0x17b4) != 3 ||
      gh_r400_retire_half(p + 0x434) || !p[0x436] || p[0x17c3] || enemy->timers.held ||
      enemy->timers.loose || enemy->timers.room_weapon_handle || gh_r400_retire_word(p + 0x6ec) ||
      gh_r400_retire_word(p + 0x6f0) || !m->bound || !m->complete || !m->sequence_valid ||
      m->original_call.complete || (m->motion.flags & 1u) || !m->motion.frames ||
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
/* 25F1F0 releases C1 before2923E8, and only increments phase0 after
 * the selected item factory returns. Reuse the same corpse/resource proof. */
static inline int gh_r400_dead_drop_owner(const gh_enemy_actor *enemy)
{
  if (!gh_r400_dead_retirement_phase(enemy, 2))
    return 0;
  const uint8_t *p = enemy->entry.object.view.bytes;
  return gh_r400_retire_word(p + 0x560) == 0xffffu && gh_r400_retire_half(p + 0x570) == 0xffffu &&
         gh_r400_retire_word(p + 0x574) == 2;
}
static inline int gh_r400_dead_retirement_owner(const gh_enemy_actor *enemy)
{
  return gh_r400_dead_retirement_phase(enemy, 0);
}
static inline int gh_r400_dead_marked_owner(const gh_enemy_actor *enemy)
{
  return gh_r400_dead_retirement_phase(enemy, 1);
}
#endif
