#ifndef GH_R300_MD2_SQUARE_DEATH_H
#define GH_R300_MD2_SQUARE_DEATH_H
#include "game_actor_motion.h"
#include "game_enemy_actor.h"
#include "game_enemy_entry.h"
#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include "registered_em27_room363.h"
#include "game_actor_motion_r301_em0c_square_death.h"
#include <string.h>
static inline uint32_t gh_r300_d2_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
static inline unsigned gh_r300_d2_half(const uint8_t *p)
{
  uint16_t n;
  memcpy(&n, p, 2);
  return n;
}
/* The two EM0B guards share the paid Square and fade path. Their
 * MD, retained equipment and the 443AC0 death rows differ.
 * Keep this identity through C1 release; do not infer a new death from HP0. */
static inline int gh_r300_md2_square_death_resource(const gh_actor_motion_bindings *b)
{
  if(gh_r301_em0c_square_death_paid(b))return 1;
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x300 || m != &e->initialize.model.model ||
      m->native_identity != m || m->work != b->work || e->b.work != b->work || m->pools != e->b.pools ||
      !m->root.bytes || m->root.size < 0x1978 || m->root.bytes != e->object.view.bytes ||
      e->request.object_kind != 0x20b || e->request.dependency_flags || e->request.appearance ||
      (e->request.entry_number != 1 && e->request.entry_number != 2) ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->resource.kind != 0x20b ||
      !e->resource.file_extent_known || e->resource.file_extent != 5366464u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)e;
  gh_bundle_entry md;
  const unsigned shield = e->request.entry_number == 2;
  const unsigned dep = shield ? 0x21e : 0x245, occurrence = shield ? 3 : 2;
  if (shield) {
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&a->timers);
    gh_object_view weapon;
    if (!held || !held->weapon || !gh_enemy_entry_model_requests_weapon(m, 0x366) ||
        !gh_registered_equipment_owner(e, held, 0x366) ||
        !gh_registered_equipment_resource(held->weapon, &weapon))
      return 0;
  } else if (a->timers.held)
    return 0;
  if (a->stage != 13 || m->motion_owner != &a->motion.motion ||
      e->initialize.model.occurrence != occurrence || e->request.dependency_kind != dep ||
      gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", occurrence, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size || a->timers.loose ||
      a->timers.room_weapon_handle || a->timers.room_weapon_factory || a->timers.room_weapon_stage ||
      a->timers.room_weapon_drop_stage)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned before = gh_r300_d2_word(p + 0x17ac), power = gh_r300_d2_word(p + 0x17b4);
  const unsigned slots[] = {0x6e4, 0x6e8, 0x6ec, 0x6f0, 0x700, 0x704, 0x708, 0x70c, 0x730, 0x738};
  for (unsigned n = 0; n < sizeof(slots) / sizeof(*slots); n++)
    if (gh_r300_d2_word(p + slots[n]))
      return 0;
  return gh_r300_d2_half(p + 0x2fe) == 0x20b && gh_r300_d2_half(p + 0x640) == e->request.entry_number &&
         gh_r300_d2_word(p + 0x564) == dep && gh_r300_d2_word(p + 0x1648) == dep &&
         gh_r300_d2_word(p + 0x164c) == e->request.dependency_flags &&
         gh_r300_d2_word(p + 0x1644) == e->request.flags && !p[0x1650] &&
         p[0x1651] == e->request.entry_number && !gh_r300_d2_half(p + 0x54a) &&
         (power == 3 || power == 4 || power == 6) && before > 0 && before <= power &&
         before <= gh_r300_d2_half(p + 0x548) && p[0x17c3] <= 1 && p[0x2f4] == 2 &&
         (p[0x2f5] == 0 || p[0x2f5] == 2) && !p[0x2f7];
}
static inline unsigned gh_r300_md2_square_death_row(const gh_actor_motion *m)
{
  if (!m || !gh_r300_md2_square_death_resource(&m->b))
    return 0;
  const int shield = gh_r300_d2_word(m->b.model->root.bytes + 0x564) == 0x21e;
  const unsigned rows[2] = {shield ? 0x1338 : 0xacc, shield ? 0x1340 : 0xad4},
                 frames[2] = {shield ? 55 : 56, shield ? 36 : 61};
  for (unsigned n = 0; n < 2; n++)
    if (m->motion.offset == gh_r300_d2_word(m->b.resource + rows[n]) &&
        m->sequence_offset == gh_r300_d2_word(m->b.resource + rows[n] + 4) && m->motion.frames == frames[n])
      return rows[n];
  return 0;
}
static inline int gh_r300_md2_square_death_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                      size_t seq, uint32_t start, uint32_t blend,
                                                      uint16_t flags)
{
  if (!gh_r300_md2_square_death_resource(b) || start || blend != 5 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  if (gh_r300_d2_word(b->model->root.bytes + 0x564) == 0x21e)
    return (mot == gh_r300_d2_word(b->resource + 0x1338) && seq == gh_r300_d2_word(b->resource + 0x133c)) ||
           (mot == gh_r300_d2_word(b->resource + 0x1340) && seq == gh_r300_d2_word(b->resource + 0x1344));
  return (mot == gh_r300_d2_word(b->resource + 0xacc) && seq == gh_r300_d2_word(b->resource + 0xad0)) ||
         (mot == gh_r300_d2_word(b->resource + 0xad4) && seq == gh_r300_d2_word(b->resource + 0xad8));
}
static inline int gh_r300_md2_square_death_bound(const gh_actor_motion *m)
{
  return m && m->bound && m->complete && m->sequence_valid && gh_r300_md2_square_death_row(m) &&
         gh_r300_md2_square_death_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                             m->start_frame_bits, m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
