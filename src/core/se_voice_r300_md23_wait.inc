#include "game_enemy_move.h"
#include "game_enemy_row2.h"
/* R300 physical EM0B keeps MD2/MD3 while original emNo chooses EM45 or
 * the21E/22F shared SES. Authenticate that request before its live TXE. */
static unsigned r300_md23_wait_source(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x300 || m != &e->initialize.model.model ||
      m->native_identity != m || !m->root.bytes || m->root.bytes != e->object.view.bytes ||
      m->pools != e->b.pools || m->work != e->b.work || e->request.object_kind != 0x20b ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->resource.kind != 0x20b ||
      !e->resource.file_extent_known || e->resource.file_extent != 5366464u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned stamp = e->request.entry_number;
  unsigned selection = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &selection, &dep);
  if (h(p + 0x2fe) != 0x20b || h(p + 0x640) != stamp || p[0x1650] != e->request.appearance ||
      p[0x1651] != stamp || w(p + 0x1648) != e->request.dependency_kind ||
      w(p + 0x164c) != e->request.dependency_flags || w(p + 0x1644) != e->request.flags ||
      w(p + 0x564) != dep || e->request.appearance)
    return 0;
  if ((stamp == 1 || stamp == 13) && dep == 0x245 && e->initialize.model.occurrence == 2)
    return 2;
  if ((stamp == 2 || stamp == 3 || stamp == 7) && (dep == 0x21e || dep == 0x22f) &&
      e->initialize.model.occurrence == 3)
    return 3;
  return 0;
}
static unsigned r300_md23_wait_row(const gh_actor_model *m, unsigned md)
{
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!t || !e || t->b.model != m || t->b.borrowed_resource_owner || t->b.borrowed_resource_entry ||
      t->b.borrowed_resource_pools || t->b.borrowed_resource_handle || t->b.resource != e->resource.bytes ||
      t->b.resource_bytes != e->resource.file_extent || m->root.bytes[0x17c3] > 1 ||
      t->blend_frames != 10 || t->start_frame_bits || t->flags != 2u * m->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0))
    return 0;
  static const struct {
    uint16_t row, frames;
  } rows[] = {{0xb84, 126}, {0xb8c, 129}, {0xb94, 156}, {0xb9c, 127}, {0xba4, 147}, {0xbac, 101},
              {0xbb4, 61},  {0xbbc, 61},  {0xbc4, 141}, {0x13e8, 91}, {0x13f0, 78}};
  for (unsigned n = 0; n < sizeof(rows) / sizeof(*rows); n++) {
    const unsigned row = rows[n].row;
    if ((md == 2 ? (row < 0xb84 || row >= 0xbcc) : (row != 0x13e8 && row != 0x13f0)))
      continue;
    if (t->motion.offset == w(e->resource.bytes + row) &&
        t->sequence_offset == w(e->resource.bytes + row + 4) && t->motion.frames == rows[n].frames)
      return row;
  }
  return 0;
}
static int r300_md23_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const unsigned md = r300_md23_wait_source(m);
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!md || !e || !t || !v->source_owner || v->part_index != -1)
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5366464u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  } else {
    const unsigned row = r300_md23_wait_row(m, md);
    if (md == 2 && v->direct_request && v->requested_program == 0x2a) {
      /* 20A6F0 schedules 1:2A on 245. The post-hit call precedes
    * the next AI dispatch and still owns the interrupted C1. */
      const gh_enemy202_move *s = e->reaction_move;
      const gh_motion_sound_request *r = v->request_key;
      const uint8_t *p = m->root.bytes;
      if (o || !s || !s->enemy || s->stage != 2 || s->damage.phase != 11 || s->runtime.entry != e ||
          e != &s->enemy->entry || t != s->runtime.motion || r != &s->hit_sound || r->bank != 1 ||
          r->program != 0x2a || r->model != m || r->actor != &e->object.view || r->other_actor || r->part ||
          r->argument7 || r->argument8 || r->sequence_owner || e->request.entry_number != 1 ||
          h(p + 0x54a) || w(p + 0x2f4) != 2 || !w(p + 0x17ac) || w(p + 0x17ac) > w(p + 0x17b4) ||
          w(p + 0x17c4) != 1 || h(p + 0x17c8) != 0x2a || !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0))
        return 0;
    } else if (!row)
      return 0;
    else if (v->direct_request) {
      const gh_enemy202_move *s = e->reaction_move;
      const gh_motion_sound_request *r = v->request_key;
      if (o || !s || !s->enemy || s->runtime.entry != e || s->runtime.entry != &s->enemy->entry ||
          s->runtime.motion != t || s->runtime.timers != &s->enemy->timers || s->substate67_stage != 109 ||
          (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620) ||
          s->substate67_phase != (s->pending_ai_pc == 0x23c620 ? 0x6c : 0x6b) || r != &s->reaction_sound ||
          r->model != m || r->actor != &e->object.view || r->bank != 1 || r->other_actor || r->part ||
          r->argument7 || r->argument8 || r->sequence_owner || r->sequence_record_index ||
          r->sequence_surface || memcmp(r->sequence_record, (const uint8_t[12]){0}, 12) ||
          h(m->root.bytes + 0x424) || !(h(m->root.bytes + 0x3ac) & 3u) || w(m->root.bytes + 0x5f0) ||
          (r->program != 10 && r->program != 11) || v->requested_program != r->program)
        return 0;
    } else {
      if (!o || v->request_key != &t->pending_sound || o->model != m || o->resource != e->resource.bytes ||
          o->resource_bytes != e->resource.file_extent || o->sequence_offset != t->sequence_offset ||
          o->source_flags || o->variations || o->program != v->requested_program)
        return 0;
      static const struct {
        uint16_t row;
        uint8_t index, count, literal[12];
      } records[] = {{0xb84, 0, 1, {20, 0, 11, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0xb8c, 0, 1, {20, 0, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0xb94, 0, 3, {31, 0, 142, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0xb94, 1, 3, {80, 0, 142, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0xb94, 2, 3, {17, 0, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0xb9c, 0, 2, {41, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0xb9c, 1, 2, {69, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0xba4, 0, 3, {30, 0, 11, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0xba4, 1, 3, {34, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0xba4, 2, 3, {97, 0, 42, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0xbac, 0, 1, {38, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0x13e8, 0, 3, {9, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x13e8, 1, 3, {17, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x13e8, 2, 3, {83, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x13f0, 0, 1, {9, 0, 16, 0, 0, 0, 0, 0, 1, 0, 0, 0}}};
      int found = 0;
      for (unsigned n = 0; n < sizeof(records) / sizeof(*records); n++) {
        const uint8_t *lit = records[n].literal;
        uint32_t words[3];
        memcpy(words, lit, 12);
        if (row == records[n].row && o->record_index == records[n].index &&
            o->source_bank == (lit[8] & 15u) && o->source_program == h(lit + 2) &&
            literal_pending_sound_row(t, records[n].count, records[n].index, words))
          found = 1;
      }
      if (!found)
        return 0;
    }
  }
  /* AA remains the original terrain-mapped CORE family, not local17. */
  if (!v->requested_bank && v->requested_program != 0x8e)
    return md == 3 && v->info.bank == 0 &&
           core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
  int32_t bank = 0;
  if (v->requested_bank) {
    if (gh_enemy_se_resolve_002cb418(e->b.banks, w(m->root.bytes + 0x564), &bank) || bank != v->info.bank ||
        v->requested_bank != bank)
      return 0;
  } else if (v->info.bank)
    return 0;
  static const struct {
    uint8_t md, core, program, descriptor[48], sample[16];
  } profiles[] = {
      {2,
       0,
       4,
       {0, 0, 0, 0, 3, 0, 42, 2, 80,  2, 0, 0, 0, 0, 32, 0, 125, 0,   125, 0, 64, 0, 90, 0,
        0, 0, 0, 0, 0, 0, 6,  0, 133, 1, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {192, 162, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {2,
       0,
       5,
       {0, 0, 0, 0, 4, 0, 42, 2, 80,  2, 0, 0, 0, 0, 32, 0, 125, 0,   125, 0, 64, 0, 90, 0,
        0, 0, 0, 0, 0, 0, 6,  0, 133, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {0, 173, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {2,
       0,
       6,
       {0, 0, 0, 0, 5, 0, 42, 0, 80,  2, 0, 0, 0, 0, 32, 0, 125, 0,   125, 0, 64, 0, 90, 0,
        0, 0, 0, 0, 0, 0, 6,  0, 133, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {144, 185, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {2,
       0,
       10,
       {0, 0, 0, 0, 8, 0, 43, 2, 85,  2, 0, 0, 0, 0, 32, 0, 120, 0,   120, 0, 64, 0, 90, 0,
        0, 0, 0, 0, 0, 0, 3,  0, 133, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {64, 104, 1, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {2,
       0,
       11,
       {0, 0, 0, 0, 9, 0, 43, 2, 85,  2, 0, 0, 0, 0, 32, 0, 120, 0,   120, 0, 64, 0, 90, 0,
        0, 0, 0, 0, 0, 0, 3,  0, 133, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {144, 131, 1, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {2,
       0,
       42,
       {0,   0,   0,   0, 17, 0, 32,  4, 80, 2, 0, 0, 0, 0, 17, 0, 110, 0,   110, 0, 64, 0, 90, 0,
        128, 255, 128, 0, 0,  0, 255, 0, 5,  1, 1, 0, 0, 3, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {0, 0, 0, 0, 128, 62, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {2,
       0,
       43,
       {0, 0,   0,   0, 18, 0, 33,  4, 80, 2, 0, 0, 0, 0, 17, 0, 110, 0,   110, 0, 64, 0, 90, 0,
        0, 254, 128, 0, 0,  0, 255, 0, 5,  0, 1, 0, 0, 3, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {128, 43, 0, 0, 128, 62, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {3,
       0,
       10,
       {0,  0,   0,   0, 8, 0, 43, 2, 85,  2, 0, 0, 0, 0, 32, 0, 125, 0,   125, 0, 64, 0, 90, 0,
        56, 255, 100, 0, 0, 0, 3,  0, 133, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {144, 161, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {3,
       0,
       11,
       {0,  0,   0,   0, 9, 0, 43, 2, 85,  2, 0, 0, 0, 0, 32, 0, 125, 0,   125, 0, 64, 0, 90, 0,
        56, 255, 100, 0, 0, 0, 3,  0, 133, 0, 1, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {176, 199, 0, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {3,
       0,
       16,
       {0,  0,   0,   0, 12, 0, 43, 2, 85,  2, 0,  0, 0, 0, 32, 0, 125, 0,   125, 0, 64, 0, 90, 0,
        56, 255, 100, 0, 0,  0, 3,  0, 133, 0, 60, 0, 0, 4, 0,  0, 255, 255, 0,   0, 0,  0, 0,  0},
       {128, 66, 1, 0, 17, 43, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0}},
      {2,
       1,
       142,
       {0,   0, 0,   0, 93, 0, 11, 2, 70, 2, 0, 0, 0, 0, 32, 0, 90,  0,   90, 0, 64, 0, 90, 0,
        128, 0, 128, 0, 0,  0, 6,  0, 5,  0, 3, 0, 0, 3, 0,  0, 255, 255, 0,  0, 0,  0, 0,  0},
       {32, 116, 5, 0, 128, 62, 0, 0, 255, 128, 192, 95, 0, 0, 0, 0}}};
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned variants = md == 2 && base == 42 ? 1u : 0u;
  if (v->variants != variants || selected < base || selected > base + variants)
    return 0;
  for (unsigned n = 0; n < sizeof(profiles) / sizeof(*profiles); n++) {
    if (md != profiles[n].md || profiles[n].core != (v->info.bank == 0) || selected != profiles[n].program)
      continue;
    return w(v->descriptor) == (selected << 16 | (uint16_t)v->info.bank) &&
           !memcmp(v->descriptor + 4, profiles[n].descriptor + 4, 44) &&
           (!sample || !memcmp(sample, profiles[n].sample, 16));
  }
  return 0;
}
