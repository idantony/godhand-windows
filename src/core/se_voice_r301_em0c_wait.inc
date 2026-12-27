#include "game_actor_motion_r301_em0c_jump.h"
/*Original6C sound tracks are at+20, not the attack template's+28.*/
static unsigned r301_em0c_wait_row(const gh_actor_motion *m)
{
  if (!m || !gh_r301_em0c_jump_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->start_frame_bits || m->blend_frames != 10 ||
      m->b.model->root.bytes[0x17c3] > 1 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  for (unsigned row = 0x1f98; row <= 0x1fa0; row += 8)
    if (m->motion.frames == (row == 0x1f98 ? 71u : 79u) &&
        m->motion.offset == gh_r702_word(m->b.resource + row) &&
        m->sequence_offset == gh_r702_word(m->b.resource + row + 4))
      return row;
  return 0;
}
static int r301_em0c_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 ||
      (e->request.entry_number != 5 && e->request.entry_number != 6) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->info.bank != v->requested_bank)
    return 0;
  const int local = v->requested_bank > 0 && v->requested_program == 6;
  const int walk = 0;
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
  if (!r301_em0c_wait_row(t) || !o || o->model != m || o->resource != e->resource.bytes ||
      o->resource_bytes != 5085312u || v->request_key != &t->pending_sound ||
      o->sequence_offset != t->sequence_offset || o->source_bank != (local ? 1 : 0) ||
      o->source_program != (walk ? 0xaa : v->requested_program) || o->bank != ((local || walk) ? 1 : 0) ||
      o->program != v->requested_program || o->source_flags || o->variations)
    return 0;
  static const uint32_t records[][7] = {
      {0x1f98u, 0x20u, 0x4u, 0x0u, 0x8d000eu, 0x0u, 0x0u},
      {0x1f98u, 0x20u, 0x4u, 0x1u, 0x8d0016u, 0x0u, 0x0u},
      {0x1f98u, 0x20u, 0x4u, 0x2u, 0x8d0020u, 0x0u, 0x0u},
      {0x1f98u, 0x20u, 0x4u, 0x3u, 0x60022u, 0x0u, 0x1u},
      {0x1fa0u, 0x20u, 0x3u, 0x0u, 0x8d0008u, 0x0u, 0x0u},
      {0x1fa0u, 0x20u, 0x3u, 0x1u, 0x8d001eu, 0x0u, 0x0u},
      {0x1fa0u, 0x20u, 0x3u, 0x2u, 0x6001fu, 0x0u, 0x1u},
  };
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); i++) {
    const uint32_t *r = records[i];
    if (o->record_index == r[3] && t->motion.offset == w(t->b.resource + r[0]) &&
        t->sequence_offset == w(t->b.resource + r[0] + 4))
      return literal_pending_sound_row_at(t, r[1], r[2], r[3], r + 4);
  }
  return 0;
}
