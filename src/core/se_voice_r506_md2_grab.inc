#include "game_actor_motion_r506_grab.h"
/* R506 actual EM13/20E capture, own C5C/C68/C70/C78.
 *Each original SEQ row is consumed by its real pending request only. */
static int r506_md2_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !v->source_owner || v->direct_request || v->part_index != -1 ||
      !gh_r506_native_resource(&m->b) || e->request.entry_number != 1 ||
      e->request.dependency_kind != 0x20e)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int local = v->requested_bank > 0;
  if (v->requested_bank != v->info.bank ||
      (local ? ((base != 0 && base != 4 && base != 6 && base != 17) ||
                v->variants != ((base == 0 || base == 4) ? 2u : 0u) || selected < base ||
                selected > base + ((base == 0 || base == 4) ? 2u : 0u))
             : ((base != 0x8d && base != 0x29 && base != 0x87) || selected != base || v->variants)))
    return 0;
  static const struct {
    unsigned local, program;
    uint64_t hash;
    uint32_t pcm[4];
  } rows[] = {{1, 0, UINT64_C(0x84c2dc4eed9f5f26), {0x1aee0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {1, 4, UINT64_C(0x287493cab1039f8e), {0x16d70u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {1, 5, UINT64_C(0x0a8edbba50c8886d), {0x17ad0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {1, 6, UINT64_C(0x9ad8fd60f662a16a), {0x18a50u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {1, 17, UINT64_C(0xbf68376a240d6a4e), {0xbca0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
              {0, 141, UINT64_C(0x9145ef4a3542c459), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0, 41, UINT64_C(0x65176afab8f87389), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {0, 135, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
              {1, 1, UINT64_C(0xedab82fc835d4e75), {0x1b7b0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {1, 2, UINT64_C(0xcbd4c58ceff6a49a), {0x1c1f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(1099511628211);
  unsigned j = 0;
  for (; j < sizeof(rows) / sizeof(*rows); j++)
    if (rows[j].local == (unsigned)local && rows[j].program == selected)
      break;
  if (j == sizeof(rows) / sizeof(*rows) || w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      hash != rows[j].hash || (sample && memcmp(sample, rows[j].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || !gh_r506_md2_grab_resource(&m->b) || v->request_key != &m->pending_sound || !m->bound ||
      !m->complete || !m->sequence_valid || m->b.model != model || model->motion_owner != m ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->start_frame_bits || m->flags ||
      o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->source_bank != (local && base != 17 ? 1u : 0u) ||
      o->bank != (local ? 1 : 0) || o->source_program != (base == 17 ? 0xaau : base) ||
      o->program != (int)base)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned state = h(p + 0x2f4), phase = p[0x2f6];
  unsigned row = 0;
  if (state == 0x4b00 && phase == 1 && m->blend_frames == 10)
    row = 0xc5c;
  else if (state == 0x4c00 && !p[0x2f7] && (phase == 1 || phase == 3 || phase == 5) &&
           m->blend_frames == (phase == 1 ? 0u : 3u))
    row = 0xc68 + 8u * (phase / 2u);
  if (!row || m->motion.offset != w(r + row) ||
      (m->sequence_offset != w(r + row + 4) && (row != 0xc5c || m->sequence_offset != w(r + row + 8))))
    return 0;
  static const struct {
    unsigned row, index;
    uint32_t literal[3];
  } records[] = {
      {0xc5c, 0, {0x60014, 0, 1}},  {0xc5c, 1, {0x8d0020, 0, 0}},      {0xc5c, 2, {0xaa0017, 0, 0}},
      {0xc5c, 3, {0xaa0028, 0, 0}}, {0xc5c, 4, {0xaa0032, 0, 0}},      {0xc5c, 5, {0xaa004b, 0, 0}},
      {0xc5c, 6, {0xaa0058, 0, 0}}, {0xc68, 0, {0x40010, 0, 1}},       {0xc68, 1, {0x290010, 0, 0}},
      {0xc70, 0, {0x4000c, 0, 1}},  {0xc70, 1, {0x870012, 0, 0x8000}}, {0xc78, 0, {0x000005, 0, 1}},
      {0xc78, 1, {0xaa000e, 0, 0}}, {0xc78, 2, {0xaa0016, 0, 0}},      {0xc78, 3, {0xaa0020, 0, 0}},
      {0xc78, 4, {0xaa0026, 0, 0}}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (records[i].row == row && records[i].index == o->record_index &&
        h((const uint8_t *)records[i].literal + 2) == o->source_program &&
        literal_pending_sound_row_at(m, 0x20,
                                     row == 0xc5c   ? 7u
                                     : row == 0xc78 ? 5u
                                                    : 2u,
                                     o->record_index, records[i].literal))
      return 1;
  return 0;
}
