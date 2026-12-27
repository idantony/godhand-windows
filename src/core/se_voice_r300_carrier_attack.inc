#include "game_actor_motion_r300_carrier_attack.h"
#include "game_enemy_move.h"
/* The authored204/1 retains physical EM0B MD4 but SeCall resolves live22B
 * to EM2B.SES. This pure identity also retains a submitted jump voice after
 * the carrier has landed or taken its actual lethal hit. */
static int r300_carrier_attack_audio_resource(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !m->work || m->work->room != 0x300 || m->native_identity != m ||
      m != &e->initialize.model.model || m->work != e->b.work || m->pools != e->b.pools || !m->root.bytes ||
      m->root.size < 0x1978 || m->root.bytes != e->object.view.bytes || e->request.object_kind != 0x20b ||
      e->request.dependency_kind != 0x204 || e->request.dependency_flags != 1 || e->request.entry_number ||
      e->request.appearance || e->request.flags != 0x10000000u ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->initialize.model.occurrence != 4 ||
      m->part_count != 30 || e->resource.kind != 0x20b || !e->resource.file_extent_known ||
      e->resource.file_extent != 5366464u || e->resource.file_extent > e->resource.size ||
      !gh_enemy_entry_model_has_registered_resource(m) || t->b.model != m ||
      t->b.resource != e->resource.bytes || t->b.resource_bytes != e->resource.file_extent ||
      t->b.borrowed_resource_owner || t->b.borrowed_resource_entry || t->b.borrowed_resource_pools ||
      t->b.borrowed_resource_handle || t->b.borrowed_resource_snapshot_known)
    return 0;
  gh_bundle_entry md;
  if (gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 4, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size)
    return 0;
  const uint8_t *p = m->root.bytes;
  return h(p + 0x2fe) == 0x20b && !h(p + 0x640) && !p[0x1650] && !p[0x1651] && w(p + 0x564) == 0x22b &&
         w(p + 0x1648) == 0x204 && w(p + 0x164c) == 1 &&
         gh_enemy_placement_flags_match(e->request.flags, w(p + 0x1644));
}
static int r300_carrier_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                     const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !t || !v->source_owner || v->part_index != -1 || !r300_carrier_attack_audio_resource(m))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5366464u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  } else {
    if (v->direct_request)
      return 0;
    if (!o || v->request_key != &t->pending_sound || o->model != m || o->resource != e->resource.bytes ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != t->sequence_offset ||
        o->source_flags || o->variations || o->program != v->requested_program)
      return 0;
    unsigned row = gh_r300_carrier_attack_bound(t) ? gh_r300_carrier_attack_row(t) : 0;
    if (!row)
      return 0;
    static const struct {
      uint16_t row;
      uint8_t index, count, literal[12];
    } records[] = {{0x12c, 0, 3, {18, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x12c, 1, 3, {19, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x12c, 2, 3, {14, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x12c, 0, 3, {18, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x12c, 1, 3, {19, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x12c, 2, 3, {14, 0, 4, 0, 0, 0, 0, 0, 1, 128, 0, 0}},
                   {0x144, 0, 5, {19, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 1, 5, {26, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 2, 5, {5, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x144, 3, 5, {14, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 4, 5, {20, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 0, 5, {19, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 1, 5, {26, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 2, 5, {5, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x144, 3, 5, {14, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 4, 5, {20, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x150, 0, 2, {20, 0, 135, 0, 0, 0, 0, 0, 0, 128, 0, 0}},
                   {0x150, 1, 2, {7, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x150, 0, 2, {20, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x150, 1, 2, {7, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x18c, 0, 4, {15, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 1, 4, {20, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 2, 4, {27, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 3, 4, {7, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x18c, 0, 4, {15, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 1, 4, {20, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 2, 4, {27, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 3, 4, {7, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x19c, 0, 5, {15, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 1, 5, {14, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x19c, 2, 5, {29, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 3, 5, {22, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 4, 5, {20, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 0, 5, {15, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 1, 5, {14, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x19c, 2, 5, {29, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 3, 5, {22, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 4, 5, {20, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 0, 4, {24, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 1, 4, {39, 0, 170, 0, 0, 0, 0, 0, 0, 128, 0, 0}},
                   {0x1ac, 2, 4, {22, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x1ac, 3, 4, {45, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 0, 4, {24, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 1, 4, {39, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 2, 4, {22, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x1ac, 3, 4, {45, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 0, 6, {15, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x21c, 1, 6, {34, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x21c, 2, 6, {16, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 3, 6, {35, 0, 132, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 4, 6, {53, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 5, 6, {64, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 0, 6, {15, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x21c, 1, 6, {34, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x21c, 2, 6, {16, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 3, 6, {35, 0, 132, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 4, 6, {53, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 5, 6, {64, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
    int found = 0;
    for (unsigned n = 0; n < sizeof(records) / sizeof(*records); n++) {
      uint32_t words[3];
      memcpy(words, records[n].literal, 12);
      if (row == records[n].row && o->record_index == records[n].index &&
          o->source_bank == (records[n].literal[8] & 15u) &&
          o->source_program == h(records[n].literal + 2) &&
          literal_pending_sound_row(t, records[n].count, records[n].index, words))
        found = 1;
    }
    if (!found)
      return 0;
  }
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned local = v->requested_bank > 0;
  if (local) {
    int32_t bank = -1;
    if ((base != 4 && base != 6) || v->variants != 1 || selected < base || selected > base + 1 ||
        gh_enemy_se_resolve_002cb418(e->b.banks, 0x22b, &bank) || bank != v->info.bank ||
        v->requested_bank != bank)
      return 0;
  } else {
    if (v->direct_request || v->info.bank)
      return 0;
    if (base == 0xaa || base == 0xac || base == 0xb9 || base == 0xb6 || base == 0xb0) {
      if (v->variants != 1 || selected < base || selected > base + 1)
        return 0;
    } else if (v->variants || selected != base ||
               (base != 0x83 && base != 0x84 && base != 0x85 && base != 0x87))
      return 0;
  }
  static const struct {
    uint8_t core, program, descriptor[48], sample[16];
  } profiles[] = {
      {0,
       4,
       {0,  0,   0,   0, 3, 0, 42, 2, 80,  2, 0, 0, 0, 0, 32, 0, 127, 0,   127, 0, 64, 0, 90, 0,
        56, 255, 200, 0, 0, 0, 6,  0, 133, 1, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {240, 149, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {0,
       5,
       {0,  0,   0,   0, 4, 0, 42, 2, 80,  2, 0, 0, 0, 0, 32, 0, 127, 0,   127, 0, 64, 0, 90, 0,
        56, 255, 200, 0, 0, 0, 6,  0, 133, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {80, 160, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {0,
       6,
       {0,  0,   0,   0, 5, 0, 42, 2, 80,  2, 0, 0, 0, 0, 32, 0, 127, 0,   127, 0, 64, 0, 90, 0,
        56, 255, 200, 0, 0, 0, 6,  0, 133, 1, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {160, 168, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {0,
       7,
       {0,  0,   0,   0, 6, 0, 42, 2, 80,  2, 0, 0, 0, 0, 32, 0, 127, 0,   127, 0, 64, 0, 90, 0,
        56, 255, 200, 0, 0, 0, 6,  0, 133, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {112, 183, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {1,
       131,
       {0,   0, 0,   0, 86, 0, 11, 2, 70, 2, 0, 0, 0, 0, 32, 0, 60,  0,   60, 0, 64, 0, 90, 0,
        128, 0, 128, 0, 0,  0, 0,  0, 4,  0, 0, 0, 1, 3, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {144, 6, 10, 0, 128, 62, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       132,
       {0,   0, 0,   0, 87, 0, 11, 2, 70, 2, 0, 0, 0, 0, 32, 0, 90,  0,   90, 0, 64, 0, 90, 0,
        128, 0, 128, 0, 0,  0, 0,  0, 4,  0, 0, 0, 1, 3, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {160, 73, 10, 0, 128, 62, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       133,
       {0,   0,   0,   0, 88, 0, 11, 2, 70, 2, 0, 0, 0, 0, 32, 0, 70,  0,   70, 0, 64, 0, 90, 0,
        128, 255, 128, 0, 0,  0, 0,  0, 4,  0, 0, 0, 1, 3, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {96, 47, 10, 0, 128, 62, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       135,
       {0,   0, 0,   0, 90, 0, 11, 2, 70, 2, 0, 0, 0, 0, 32, 0, 90,  0,   90, 0, 64, 0, 90, 0,
        128, 0, 128, 0, 0,  0, 0,  0, 4,  0, 0, 0, 1, 3, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {208, 30, 10, 0, 128, 62, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       170,
       {0, 0,   0, 0, 99, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 25,  0,   55, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,  0, 1,  0, 5,  1, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {128, 148, 8, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       171,
       {0, 0,   0, 0, 100, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 25,  0,   55, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 1,  0, 5,  0, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {240, 154, 8, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       172,
       {0, 0,   0, 0, 101, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 45,  0,   75, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 1,  0, 5,  1, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {240, 157, 8, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       173,
       {0, 0,   0, 0, 102, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 45,  0,   75, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 1,  0, 5,  0, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {240, 157, 8, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       185,
       {0,   0,   0,  0, 112, 0, 28, 2, 65, 2, 0, 0, 0, 0, 16, 0, 50,  0,   80, 0, 64, 0, 90, 0,
        226, 255, 30, 0, 0,   0, 1,  0, 5,  1, 3, 0, 0, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {176, 185, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       186,
       {0,   0,   0,  0, 113, 0, 28, 2, 65, 2, 0, 0, 0, 0, 16, 0, 50,  0,   80, 0, 64, 0, 90, 0,
        226, 255, 30, 0, 0,   0, 1,  0, 5,  0, 3, 0, 0, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {176, 185, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       182,
       {0, 0,   0, 0, 109, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 50,  0,   80, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 1,  0, 5,  1, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {240, 211, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       183,
       {0, 0,   0, 0, 110, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 50,  0,   80, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 1,  0, 5,  0, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {160, 217, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       176,
       {0, 0,   0, 0, 105, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 40,  0,   80, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 1,  0, 5,  1, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {0, 207, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       177,
       {0, 0,   0, 0, 106, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 40,  0,   80, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 1,  0, 5,  0, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {0, 207, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}}};
  for (unsigned n = 0; n < sizeof(profiles) / sizeof(*profiles); n++) {
    if (profiles[n].core != (!local) || selected != profiles[n].program)
      continue;
    return w(v->descriptor) == (selected << 16 | (uint16_t)v->info.bank) &&
           !memcmp(v->descriptor + 4, profiles[n].descriptor + 4, 44) &&
           (!sample || !memcmp(sample, profiles[n].sample, 16));
  }
  return 0;
}
