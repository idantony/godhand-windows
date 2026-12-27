#include "game_actor_motion_r300_md4_square_death.h"
#include "game_enemy_move.h"
/* The authored204/1 retains physical EM0B MD4 but SeCall resolves live22B
 * to EM2B.SES. This pure identity also retains a submitted jump voice after
 * the carrier has landed or taken its actual lethal hit. */
static int r300_carrier_audio_resource(const gh_actor_model *m)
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
static int r300_carrier_jump_death_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                         const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !t || !v->source_owner || v->part_index != -1 || !r300_carrier_audio_resource(m))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5366464u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  } else if (v->direct_request) {
    if (o || !gh_enemy_r300_md4_death_sound_request(m, (const gh_motion_sound_request *)v->request_key))
      return 0;
  } else {
    if (!o || v->request_key != &t->pending_sound || o->model != m || o->resource != e->resource.bytes ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != t->sequence_offset ||
        o->source_flags || o->variations || o->program != v->requested_program)
      return 0;
    unsigned row = gh_r300_md4_square_death_bound(t) ? gh_r300_md4_square_death_row(t) : 0;
    const uint8_t *p = m->root.bytes;
    if (!row && h(p + 0x2f4) == 0x7500 && !p[0x2f7] && p[0x17c3] <= 1 && t->bound && t->complete &&
        t->sequence_valid && !t->start_frame_bits && t->blend_frames == 3 && t->flags == 2u * p[0x17c3] &&
        gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0)) {
      const unsigned jump = p[0x2f6] == 1 ? 0x104u : p[0x2f6] == 3 ? 0x10cu : 0u;
      if (jump && t->motion.offset == w(e->resource.bytes + jump) &&
          t->sequence_offset == w(e->resource.bytes + jump + 4) &&
          t->motion.frames == (jump == 0x104 ? 66u : 16u))
        row = jump;
    }
    if (!row)
      return 0;
    static const struct {
      uint16_t row;
      uint8_t index, count, literal[12];
    } records[] = {{0x104, 0, 2, {18, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x104, 1, 2, {22, 0, 142, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x10c, 0, 1, {1, 0, 174, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x338, 0, 1, {27, 0, 180, 0, 0, 0, 0, 0, 0, 128, 0, 0}},
                   {0x340, 0, 1, {17, 0, 180, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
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
    if ((v->direct_request ? base != 8 : base != 6) || v->variants != 1 || selected < base ||
        selected > base + 1 || gh_enemy_se_resolve_002cb418(e->b.banks, 0x22b, &bank) ||
        bank != v->info.bank || v->requested_bank != bank)
      return 0;
  } else if (v->direct_request || v->info.bank || v->variants || selected != base ||
             (base != 0x8e && base != 0xb4 && base != 0xae && base != 0xaf && base != 0xbb &&
              base != 0xb8 && base != 0xb2))
    return 0;
  static const struct {
    uint8_t core, program, descriptor[48], sample[16];
  } profiles[] = {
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
      {0,
       8,
       {0,  0,   0,   0, 7, 0, 46, 1, 95, 2, 0, 0, 0, 0, 32, 0, 90,  0,   90, 0, 64, 0, 90, 0,
        56, 255, 100, 0, 0, 0, 0,  0, 69, 1, 1, 0, 0, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {160, 241, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {0,
       9,
       {0,  0,   0,   0, 8, 0, 46, 1, 95, 2, 0, 0, 0, 0, 32, 0, 120, 0,   120, 0, 64, 0, 90, 0,
        56, 255, 100, 0, 0, 0, 0,  0, 69, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {144, 17, 1, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {1,
       142,
       {0,   0, 0,   0, 93, 0, 11, 2, 70, 2, 0, 0, 0, 0, 32, 0, 90,  0,   90, 0, 64, 0, 90, 0,
        128, 0, 128, 0, 0,  0, 6,  0, 5,  0, 3, 0, 0, 3, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {32, 116, 5, 0, 128, 62, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       180,
       {0,   0,   0,   0, 108, 0, 32, 4, 90, 2, 0, 0, 0, 0, 32, 0, 100, 0,   100, 0, 64, 0, 90, 0,
        128, 255, 128, 0, 0,   0, 1,  0, 5,  0, 6, 0, 1, 3, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {208, 230, 0, 0, 128, 62, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       174,
       {0, 0,   0, 0, 103, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 80,  0,   80, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 3,  0, 5,  0, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {144, 167, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       175,
       {0, 0,   0, 0, 104, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 60,  0,   60, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 3,  0, 5,  0, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {112, 255, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       187,
       {0, 0,   0, 0, 114, 0, 28, 2, 65, 2, 0, 0, 0, 0, 16, 0, 80,  0,   80, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 3,  0, 5,  0, 3, 0, 0, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {64, 194, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       184,
       {0, 0,   0, 0, 111, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 60,  0,   60, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 3,  0, 5,  0, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {0, 224, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}},
      {1,
       178,
       {0, 0,   0, 0, 107, 0, 28, 2, 60, 2, 0, 0, 0, 0, 16, 0, 90,  0,   90, 0, 64, 0, 90, 0,
        0, 255, 0, 1, 0,   0, 3,  0, 5,  0, 3, 0, 1, 4, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {224, 158, 9, 0, 176, 54, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}}};
  for (unsigned n = 0; n < sizeof(profiles) / sizeof(*profiles); n++) {
    if (profiles[n].core != (!local) || selected != profiles[n].program)
      continue;
    return w(v->descriptor) == (selected << 16 | (uint16_t)v->info.bank) &&
           !memcmp(v->descriptor + 4, profiles[n].descriptor + 4, 44) &&
           (!sample || !memcmp(sample, profiles[n].sample, 16));
  }
  return 0;
}
