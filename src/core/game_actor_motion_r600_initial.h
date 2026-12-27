#ifndef GH_GAME_ACTOR_MOTION_R600_INITIAL_H
#define GH_GAME_ACTOR_MOTION_R600_INITIAL_H
#include "game_actor_motion_r701_walk.h"
#include "game_enemy_placement_flags.h"
/* Original R600 initial EMS, distinct from REL13C8's stamps20..30.
 * This pure resource certificate is used only by an actual209E10 receipt. */
static inline int gh_r600_initial_request(const gh_enemy_request *r)
{
  if (!r || r->object_kind != 0x20d || !gh_enemy_stage6_is_cem00_entry(r, 0x600))
    return 0;
  /* Exact original st6/r600.dat EMS tuples; SetEm consumes80000000.
  * The packed row stores appearance/dependency/kind/stamp in that order. */
  static const struct {
    uint8_t stamp, appearance, df;
    uint16_t dep;
    uint32_t flags;
  } rows[] = {{0, 0, 0, 0x201, 0x44000000},  {1, 0, 0, 0x201, 0x44000000}, {2, 0, 0, 0x21a, 0x54000000},
              {3, 0, 0, 0x21a, 0x54000000},  {4, 2, 0, 0x21a, 0x44000008}, {6, 2, 1, 0x21a, 0x44000000},
              {7, 0, 0, 0x201, 0x54000000},  {8, 0, 0, 0x210, 0x54000000}, {11, 0, 0, 0x201, 0x54000004},
              {12, 0, 0, 0x21a, 0x54000008}, {17, 5, 1, 0x201, 0x04008000}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (r->entry_number == rows[i].stamp && r->appearance == rows[i].appearance &&
        r->dependency_kind == rows[i].dep && r->dependency_flags == rows[i].df && r->flags == rows[i].flags)
      return 1;
  return 0;
}
static inline int gh_r600_initial_md_matches(const gh_enemy_entry *e)
{
  unsigned occurrence = 0;
  return e && gh_r600_initial_request(&e->request) &&
         !gh_enemy_model_occurrence_002ddea0(e->request.object_kind, e->request.dependency_kind,
                                             &occurrence) &&
         e->initialize.model.occurrence == occurrence;
}
static inline int gh_r600_initial_resource_state(const gh_actor_motion_bindings *b, int marked)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const uint8_t *p = m ? m->root.bytes : NULL;
  if (!e || !p || !b->work || b->work->room != 0x600 || m->work != b->work || e->b.work != b->work ||
      m != &e->initialize.model.model || m->native_identity != m || m->root.bytes != e->object.view.bytes ||
      m->root.size < 0x1978 || m->part_count != 30 || !gh_r600_initial_md_matches(e) ||
      e->resource.kind != 0x20d || !e->resource.file_extent_known || e->resource.file_extent != 5121344u ||
      e->resource.file_extent > e->resource.size ||
      !(marked ? gh_enemy_entry_model_has_r600_death_tail_resource(m)
               : gh_enemy_entry_model_has_registered_resource(m)) ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  unsigned selection = 0;
  uint32_t runtime = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(runtime, e->request.dependency_flags, &selection, &runtime);
  return (gh_r701_word(p + 0x2fc) >> 16) == 0x20d && gh_r701_word(p + 0x564) == runtime && p[0x17c3] <= 1 &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number &&
         /*2736F8 changes both the live actor and saved EMS after entry.
          * The immutable authored request keeps54000000/04008000. */
         gh_enemy_placement_flags_match(e->request.flags, gh_r701_word(p + 0x1644)) &&
         gh_r701_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r701_word(p + 0x164c) == e->request.dependency_flags;
}
/* 435500:213794 (201/228) and2137F0 (21A/22C).  The210
 * 213974 sound/MD3 branch is deliberately a separate native path. */
static inline unsigned gh_r600_initial_approach_row(const gh_actor_motion_bindings *b)
{
  if (!gh_r600_initial_resource_state(b, 0))
    return 0;
  const unsigned dep = gh_r701_word(b->model->root.bytes + 0x564);
  return dep == 0x201 || dep == 0x228 ? 0xc0 : dep == 0x21a || dep == 0x22c ? 0x10c0 : 0;
}
static inline int gh_r600_initial_approach_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                      size_t seq, uint32_t start, unsigned blend,
                                                      uint16_t flags)
{
  const unsigned row = gh_r600_initial_approach_row(b);
  return row && !start && blend == 10 && flags == 2u * b->model->root.bytes[0x17c3] &&
         mot == gh_r701_word(b->resource + row) && seq == gh_r701_word(b->resource + row + 4);
}
#endif
