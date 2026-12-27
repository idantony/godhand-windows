#ifndef GH_GAME_ACTOR_MOTION_R205_CARRIERS_H
#define GH_GAME_ACTOR_MOTION_R205_CARRIERS_H
#include "game_actor_motion_r202_entry.h"
#include "game_enemy_home_rows.h"
#include "game_enemy_actor.h"
#include "registered_em27_room363.h"
/* Original R205 EMS0/1 reuseEM01, but retain their own authored TXE
 * selection and native229/228. No R200 room/stamp alias is invented. */
static inline int gh_r205_carrier_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x205 || b->work != e->b.work || m->work != e->b.work ||
      m != &e->initialize.model.model || m->native_identity != m || m->root.bytes != e->object.view.bytes ||
      m->root.size < 0x1898 || !m->parts_ready || !m->part_count ||
      !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, 0x205) || e->request.object_kind != 0x201 ||
      e->request.entry_number > 1 || e->request.appearance || e->request.dependency_flags != 1 ||
      e->resource.kind != 0x201 || !e->resource.file_extent_known || e->resource.file_extent != 5101120u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const unsigned stamp = e->request.entry_number;
  const uint8_t *p = e->object.view.bytes;
  const unsigned authored = stamp ? 0x201u : 0x202u, native = stamp ? 0x228u : 0x229u,
                 occurrence = stamp ? 1u : 4u;
  const uint32_t flags = stamp ? 0x40000000u : 0x40000010u;
  gh_bundle_entry md;
  return e->request.dependency_kind == authored && e->request.flags == flags &&
         e->initialize.model.occurrence == occurrence &&
         !gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", occurrence, &md) &&
         md.bytes == m->script.bytes && md.size == m->script.size &&
         e->object.view.original_vtable214 == 0x4479c8 && gh_r202_entry_word(p + 0x214) == 0x4479c8 &&
         (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x201 && gh_r202_entry_word(p + 0x564) == native &&
         gh_r202_entry_word(p + 0x1644) == flags && gh_r202_entry_word(p + 0x1648) == authored &&
         gh_r202_entry_word(p + 0x164c) == 1 && !p[0x1650] && p[0x1651] == stamp &&
         (uint16_t)gh_r202_entry_word(p + 0x640) == stamp;
}
/* Original229 carries a real registered OM368, rather than an empty held slot. */
static inline __attribute__((unused)) int gh_r205_carrier_368(const gh_actor_motion_bindings *b)
{
  if (!gh_r205_carrier_resource(b) || b->model->enemy_entry->request.entry_number)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)e;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&a->timers);
  gh_object_view r;
  return !a->timers.loose && !a->timers.room_weapon_handle && !a->timers.room_weapon_factory &&
         !a->timers.room_weapon_stage && !gh_r202_entry_word(b->model->root.bytes + 0x6ec) &&
         !gh_r202_entry_word(b->model->root.bytes + 0x6f0) &&
         gh_registered_equipment_owner(e, held, 0x368) &&
         gh_registered_equipment_resource(held->weapon, &r);
}
static inline int gh_r205_carrier_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r205_carrier_resource(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r202_entry_word(p + 0x2f4) & 65535u;
  /* 2147D0 chooses one of two sidestep pairs. Variant 2 has already
   * consumed its draw in the caller and may use either side. */
  if (mode == 0x900 && blend == 10 && p[0x2f6] <= 1 && p[0x2f7] <= 2 && p[0x17c3] <= 1 &&
      flags == 2u * p[0x17c3]) {
    const unsigned dep = gh_r202_entry_word(p + 0x564);
    const int armed = dep == 0x229;
    if (armed && !gh_r205_carrier_368(b))
      return 0;
    for (unsigned side = 0; side < 2; side++) {
      if (p[0x2f7] != 2 && p[0x2f7] != side)
        continue;
      const unsigned offset = gh_enemy_sidestep_row(dep, (int)(side ^ p[0x17c3]), armed);
      if (mot == gh_r202_entry_word(b->resource + offset) &&
          seq == gh_r202_entry_word(b->resource + offset + 4))
        return 1;
    }
    return 0;
  }
  if (p[0x17c3] > 1 || flags != 2u * p[0x17c3] || p[0x2f7])
    return 0;
  unsigned row = 0;
  if (mode == 0x6b00 || mode == 0x6c00) {
    if (blend != 10 || p[0x2f6] > 1)
      return 0;
    static const uint16_t rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++) {
      if (mode == 0x6b00 && rows[i] == 0x3e4 && !gh_r205_carrier_368(b))
        continue;
      if (mot == gh_r202_entry_word(b->resource + rows[i]) &&
          seq == gh_r202_entry_word(b->resource + rows[i] + 4))
        return 1;
    }
    return 0;
  }
  /* 211EE8/21251C override the dependency rows for real held368. */
  if (mode == 0 && blend == 10 && p[0x2f6] <= 3 && gh_r205_carrier_368(b)) {
    row = p[0x2f6] < 2 ? 0x44c : 0x454;
    return mot == gh_r202_entry_word(b->resource + row) && seq == gh_r202_entry_word(b->resource + row + 4);
  }
  /*434C70/434E70/435070 select98/B0 for228,648/650 for229.*/
  if (mode == 0 && blend == 10 && p[0x2f6] <= 3) {
    const unsigned md0 = gh_r202_entry_word(p + 0x564) == 0x228;
    row = p[0x2f6] < 2 ? (md0 ? 0x98u : 0x648u) : (md0 ? 0xb0u : 0x650u);
  } else if (mode == 0x100 && p[0x2f6] <= 1 && !blend && !flags)
    row = 0x98;
  return row && mot == gh_r202_entry_word(b->resource + row) &&
         seq == gh_r202_entry_word(b->resource + row + 4);
}
#endif
