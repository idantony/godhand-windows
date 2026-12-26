#include "game_actor_motion_r801_a8.h"
#include "game_actor_motion_r801_a45.h"
/* A4 and A5 use the same registered EM6A finite PCM owner as A8.
 * The source literal/C1 is checked at birth; later samples retain that
 * exact actor handle and resource epoch, including marked retirement. */
static int r801_a45_sound_birth(const gh_actor_model *model, int32_t part, int16_t program, const void *key,
                                const gh_sequence_sound_proof *o)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const unsigned row = gh_r801_a45_row(m);
  if (!m || !o || (row != 0x3d70 && row != 0x3d84) || part != 16 || key != &m->pending_sound ||
      o->model != model || o->resource != m->b.resource || o->resource_bytes != m->b.resource_bytes ||
      o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != (uint16_t)program || o->program != program || o->source_flags || o->variations ||
      o->record_index >= 2 || w(model->root.bytes + 0x2f4) != (row == 0x3d70 ? 0x1a400u : 0x3a500u))
    return 0;
  const uint8_t rows[2][12] = {{2, 0, (uint8_t)(row == 0x3d70 ? 10 : 5), 0, 0, 0, 0, 0, 1, 0, 0, 0},
                               {(uint8_t)(row == 0x3d70 ? 37 : 22), 0, 40, 0, 0, 0, 0, 0, 1, 0, 0, 0}};
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (at > n || n - at < 32 || memcmp(m->b.resource + at, "SEQ", 4) || m->b.resource[at + 0x1b] != 1)
    return 0;
  const unsigned off = h(m->b.resource + at + 12), count = h(m->b.resource + at + 14);
  return count == 2 && off >= 32 && off <= n - at && count <= (n - at - off) / 12 &&
         !memcmp(rows[o->record_index], m->pending_sound.sequence_record, 12) &&
         !memcmp(rows[o->record_index], m->b.resource + at + off + 12 * o->record_index, 12);
}

/* The eight literal records are the real A8 own SEQ. Bank2 is R801's
 * room SES (11C/123), not CORE's numerically identical program numbers. */
static int r801_a8_sound_birth(const gh_actor_model *model, int32_t part, int16_t program, const void *key,
                               const gh_sequence_sound_proof *o)
{
  if(r801_a45_sound_birth(model,part,program,key,o))return 1;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_r801_a8_row(m) || !o || part != 16 || key != &m->pending_sound || o->model != model ||
      w(model->root.bytes + 0x2f4) != 0x1a800u || o->source_program != (uint16_t)program ||
      o->program != program || o->source_flags || o->variations || o->resource != m->b.resource ||
      o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
      o->record_index >= 8)
    return 0;
  static const uint8_t rows[8][12] = {
      {18, 0, 28, 1, 0, 0, 0, 0, 2, 0, 0, 0}, {18, 0, 35, 1, 0, 0, 0, 0, 2, 0, 0, 0},
      {27, 0, 28, 1, 0, 0, 0, 0, 2, 0, 0, 0}, {27, 0, 35, 1, 0, 0, 0, 0, 2, 0, 0, 0},
      {2, 0, 33, 0, 0, 0, 0, 0, 1, 0, 0, 0},  {61, 0, 38, 0, 0, 0, 0, 0, 1, 0, 0, 0},
      {61, 0, 36, 0, 0, 0, 0, 0, 1, 0, 0, 0}, {2, 0, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0}};
  const uint8_t *r = rows[o->record_index];
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (at > n || n - at < 32 || memcmp(m->b.resource + at, "SEQ", 4) || m->b.resource[at + 0x1b] != 1)
    return 0;
  const unsigned off = h(m->b.resource + at + 0xc), count = h(m->b.resource + at + 0xe);
  return count == 8 && off >= 32 && off <= n - at && count <= (n - at - off) / 12 &&
         o->source_bank == r[8] && o->bank == r[8] && !memcmp(r, m->pending_sound.sequence_record, 12) &&
         !memcmp(r, m->b.resource + at + off + 12 * o->record_index, 12);
}
/* Once issued, PCM keeps this source epoch even after A8 or live HP changes.
 * Retirement retains the same canonical registered/marked actor; it never
 * obtains a fresh birthday from the actor's replacement clip. */
static int r801_a8_voice_live(const struct voice *v, const uint8_t *data, size_t bytes)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!v->registered_r801_a8 || !e || !v->source_owner || v->direct_request || v->part_index != 16 ||
      !v->r801_a8_handle || e->handle != v->r801_a8_handle || m != &e->initialize.model.model || !m->work ||
      m->work->room != 0x801 || !gh_late_boss_placement(&e->request, 0x801) ||
      e->request.object_kind != 0x26a || m->root.bytes != e->object.view.bytes ||
      (!gh_enemy_entry_model_has_registered_resource(m) && !gh_enemy_entry_model_has_marked_resource(m)) ||
      data != e->resource.bytes || bytes != 1492672u || !e->resource.file_extent_known ||
      e->resource.file_extent != bytes || !v->finite_source_known ||
      !same_finite_source(&v->finite_source, &e->resource.source) || !v->finite_source.owner ||
      gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, data, bytes))
    return 0;
  return 1;
}
static int r801_a8_voice_parameters(const gh_se_voice_engine *s, const struct voice *v,
                                    const uint8_t *sample)
{
  if (!v->registered_r801_a8 || v->direct_request || v->part_index != 16 ||
      v->requested_bank != v->info.bank ||
      (v->requested_program == 40 ? (v->variants != 1 || v->info.program < 40 || v->info.program > 41)
                                  : (v->variants || v->requested_program != v->info.program)))
    return 0;
  const unsigned p = (uint16_t)v->info.program;
  unsigned row;
  if (v->requested_bank == 2) {
    if (p != 0x11c && p != 0x123)
      return 0;
    row = p == 0x11c ? 4 : 5;
  } else {
    if (p != 10 && p != 33 && p != 36 && p != 38 && p != 5 && p != 40 && p != 41)
      return 0;
    const gh_enemy_entry *e = v->model ? v->model->enemy_entry : NULL;
    int32_t bank = -1;
    if (!e || !gh_enemy_se_banks_uses_registry(e->b.banks, s->registry) ||
        gh_enemy_se_resolve_002cb418(e->b.banks, 0x26a, &bank) || bank != v->info.bank)
      return 0;
    row = p == 10 ? 0 : p == 33 ? 1 : p == 36 ? 2 : p == 38 ? 3 : p == 5 ? 6 : p == 40 ? 7 : 8;
  }
  static const uint64_t hashes[] = {UINT64_C(0x81EA7ED1DA2A73D3), UINT64_C(0x7AD3479AAE744803),
                                    UINT64_C(0x2AED09B086784A0F), UINT64_C(0x218BAE178FB6C0DE),
                                    UINT64_C(0x3D05E65CC0F23190), UINT64_C(0x02C28208F036F1D2),
                                    UINT64_C(0x5FD6A2853ED7C118), UINT64_C(0xC1E773F7A3566E55),
                                    UINT64_C(0x0F1F69C888E039DB)};
  static const uint32_t pcm[][4] = {{0x1da00, 16000, 0x5fcb80ff, 0}, {0x36450, 20000, 0x5fcb80ff, 0},
                                    {0x4db00, 20000, 0x5fcb80ff, 0}, {0xf450, 16000, 0x5fcb80ff, 0},
                                    {0xf750, 16000, 0x5fc080ff, 0},  {0, 18000, 0x5fc080ff, 0},
                                    {0x8ea0,16000,0x5fcb80ff,0},{0x527b0,20000,0x5fcb80ff,0},
                                    {0x55e10,20000,0x5fcb80ff,0}};
  const uint8_t *d = v->descriptor;
  if (h(d) != (uint16_t)v->info.bank || h(d + 2) != p)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(1099511628211);
  if (hash != hashes[row])
    return 0;
  if (sample)
    for (unsigned i = 0; i < 4; i++)
      if (w(sample + 4 * i) != pcm[row][i])
        return 0;
  return 1;
}
