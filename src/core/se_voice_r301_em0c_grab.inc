#include "game_actor_motion_r301_em0c_grab.h"
/* 235DB8 own C68/C70/C78, not the approach C5C. All records and
 * SYS descriptors are read from the original EM70/EM0C/CORE archives. */
static int r301_em0c_hold_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r301_em0c_grab_resource(&m->b) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->info.bank != v->requested_bank)
    return 0;
  const int local = v->requested_bank > 0 && (v->requested_program == 0 || v->requested_program == 4);
  const int step = v->requested_bank > 0 && v->requested_program == 17;
  const int core = !v->requested_bank && (v->requested_program == 0x29 || v->requested_program == 0x87);
  if (!local && !step && !core)
    return 0;
  if (local || step) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x20c, &bank) || bank != v->info.bank)
      return 0;
  }
  if (v->variants != (local ? 1u : 0u) || v->info.program < v->requested_program ||
      v->info.program > v->requested_program + (local ? 1 : 0))
    return 0;
  static const struct {
    unsigned program;
    uint32_t words[16];
  } profiles[] = {
      {0u,
       {0x0u, 0x2280000u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x10000u, 0x10145u, 0x400u,
        0xffffu, 0x0u, 0xe030u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u,
       {0x10000u, 0x2280001u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x10000u, 0x10045u, 0x400u,
        0xffffu, 0x0u, 0xe850u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {4u,
       {0x40000u, 0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0x0u, 0x60000u, 0x10185u, 0x400u,
        0xffffu, 0x0u, 0xbbd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {5u,
       {0x50000u, 0x22a0004u, 0x250u, 0x200000u, 0x730073u, 0x5a0040u, 0x0u, 0x60000u, 0x10085u, 0x400u,
        0xffffu, 0x0u, 0xc660u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {17u,
       {0x110000u, 0x223000au, 0x23cu, 0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u, 0x50005u,
        0x300u, 0xffffu, 0x0u, 0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {41u,
       {0x290000u, 0x20b001eu, 0x46u, 0x100000u, 0x500050u, 0x5a0040u, 0x800080u, 0x10000u, 0x5u, 0x300u,
        0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {135u,
       {0x870000u, 0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
        0xffffu, 0x0u, 0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
  };
  int found = 0;
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); ++i) {
    const uint32_t *p = profiles[i].words;
    if (profiles[i].program != (unsigned)v->info.program)
      continue;
    if (w(v->descriptor) != (p[0] | (uint16_t)v->info.bank) || memcmp(v->descriptor + 4, p + 1, 44) ||
        (sample && memcmp(sample, p + 12, 16)))
      return 0;
    found = 1;
    break;
  }
  if (!found)
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return v->finite_source_known && v->finite_resource == e->resource.bytes &&
           v->finite_resource_bytes == 5085312u &&
           finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  if (!m->bound || !m->complete || !m->sequence_valid || m->b.model != model || model->motion_owner != m ||
      m->start_frame_bits || m->flags || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || !o ||
      o->model != model || o->resource != e->resource.bytes || o->resource_bytes != 5085312u ||
      o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound || o->source_flags ||
      o->variations || o->source_bank != (local ? 1 : 0) || o->bank != ((local || step) ? 1 : 0) ||
      o->source_program != (step ? 0xaa : v->requested_program) || o->program != v->requested_program)
    return 0;
  static const uint32_t records[][7] = {
      {0xc68, 51, 0, 0, 0x00040010, 0, 1}, {0xc68, 51, 0, 1, 0x00290010, 0, 0},
      {0xc70, 85, 3, 0, 0x0004000c, 0, 1}, {0xc70, 85, 3, 1, 0x00870012, 0, 0x8000},
      {0xc78, 51, 3, 0, 0x00000005, 0, 1}, {0xc78, 51, 3, 1, 0x00aa000e, 0, 0},
      {0xc78, 51, 3, 2, 0x00aa0016, 0, 0}, {0xc78, 51, 3, 3, 0x00aa0020, 0, 0},
      {0xc78, 51, 3, 4, 0x00aa0026, 0, 0},
  };
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); ++i) {
    const uint32_t *r = records[i];
    if (m->motion.frames == r[1] && m->blend_frames == r[2] && o->record_index == r[3] &&
        gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, r[0]))
      return literal_pending_sound_row_at(m, 0x20, r[0] == 0xc78 ? 5 : 2, r[3], r + 4);
  }
  return 0;
}
static int r301_em0c_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
 if(r301_em0c_hold_voice(v,o,sample))return 1;
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 ||
      (e->request.entry_number != 5 && e->request.entry_number != 6) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->info.bank != v->requested_bank)
    return 0;
  const int local = v->requested_bank > 0 && v->requested_program == 6;
  const int walk = v->requested_bank > 0 && v->requested_program == 17;
  const int core = !v->requested_bank && v->requested_program == 0x8d;
  if (!local && !walk && !core)
    return 0;
  if (local || walk) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x20c, &bank) || bank != v->info.bank || v->variants ||
        v->info.program < v->requested_program || v->info.program > v->requested_program)
      return 0;
  } else if (v->variants || v->info.program != v->requested_program)
    return 0;
  static const struct {
    unsigned program;
    uint32_t words[16];
  } profiles[] = {
      {6,
       {0x0u, 0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x60000u, 0x10085u, 0x400u,
        0xffffu, 0x0u, 0xd040u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {17,
       {0x0u, 0x223000au, 0x23cu, 0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u, 0x50005u, 0x300u,
        0xffffu, 0x0u, 0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {141,
       {0x0u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u,
        0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
  };
  unsigned found = 0;
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
    if (profiles[i].program != (unsigned)v->info.program)
      continue;
    if (w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
        memcmp(v->descriptor + 4, profiles[i].words + 1, 44) ||
        (sample && memcmp(sample, profiles[i].words + 12, 16)))
      return 0;
    found = 1;
    break;
  }
  if (!found)
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return e->request.object_kind == 0x270 && e->request.dependency_kind == 0x20c &&
           !e->request.dependency_flags && e->initialize.model.occurrence == 2 && m->native_identity == m &&
           m == &e->initialize.model.model && v->finite_source_known &&
           v->finite_resource == e->resource.bytes && v->finite_resource_bytes == 5085312u &&
           finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  const gh_actor_motion *t = m->motion_owner;
  if (!gh_r301_em0c_grab_bound(t) || !o || o->model != m || o->resource != e->resource.bytes ||
      o->resource_bytes != 5085312u || v->request_key != &t->pending_sound ||
      o->sequence_offset != t->sequence_offset || o->source_bank != (local ? 1 : 0) ||
      o->source_program != (walk ? 0xaa : v->requested_program) || o->bank != ((local || walk) ? 1 : 0) ||
      o->program != v->requested_program || o->source_flags || o->variations)
    return 0;
  static const uint32_t records[][7] = {
      {0xc5cu, 0x4u, 0x7u, 0x0u, 0x60014u, 0x0u, 0x1u},  {0xc5cu, 0x4u, 0x7u, 0x1u, 0x8d0020u, 0x0u, 0x0u},
      {0xc5cu, 0x4u, 0x7u, 0x2u, 0xaa0017u, 0x0u, 0x0u}, {0xc5cu, 0x4u, 0x7u, 0x3u, 0xaa0028u, 0x0u, 0x0u},
      {0xc5cu, 0x4u, 0x7u, 0x4u, 0xaa0032u, 0x0u, 0x0u}, {0xc5cu, 0x4u, 0x7u, 0x5u, 0xaa004bu, 0x0u, 0x0u},
      {0xc5cu, 0x4u, 0x7u, 0x6u, 0xaa0058u, 0x0u, 0x0u}, {0xc5cu, 0x8u, 0x7u, 0x0u, 0x60014u, 0x0u, 0x1u},
      {0xc5cu, 0x8u, 0x7u, 0x1u, 0x8d0020u, 0x0u, 0x0u}, {0xc5cu, 0x8u, 0x7u, 0x2u, 0xaa0017u, 0x0u, 0x0u},
      {0xc5cu, 0x8u, 0x7u, 0x3u, 0xaa0028u, 0x0u, 0x0u}, {0xc5cu, 0x8u, 0x7u, 0x4u, 0xaa0032u, 0x0u, 0x0u},
      {0xc5cu, 0x8u, 0x7u, 0x5u, 0xaa004bu, 0x0u, 0x0u}, {0xc5cu, 0x8u, 0x7u, 0x6u, 0xaa0058u, 0x0u, 0x0u},
  };
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); i++) {
    const uint32_t *r = records[i];
    if (o->record_index == r[3] && t->motion.offset == w(t->b.resource + r[0]) &&
        t->sequence_offset == w(t->b.resource + r[0] + r[1]))
      return literal_pending_sound_row_at(t, r[1] == 8 ? 0x28 : 0x20, r[2], r[3], r + 4);
  }
  return 0;
}
