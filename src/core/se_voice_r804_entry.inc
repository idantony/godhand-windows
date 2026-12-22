/* EM79 entrance247708: SE78 is the original278/279 shared bank. */
#include "game_actor_motion_r804_entry.h"
static int r804_entry_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r804_entry_binding(&m->b) || model != m->b.model || model->part_count != 30 ||
      e->resource.file_extent != 2034944u || !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank ||
      v->info.program != v->requested_program || v->variants ||
      (v->requested_program != 6 && v->requested_program != 17))
    return 0;
  const unsigned step = v->requested_program == 17;
  const uint8_t *d = v->descriptor;
  static const uint32_t parameters[2][11] = {{0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u,
                                              0x80ff80u, 0x60000u, 0x10085u, 0x400u, 0xffffu, 0},
                                             {0x21e000du, 0x23cu, 0x200000u, 0x500050u, 0x5a0040u,
                                              0x80ff80u, 0x70000u, 0x10005u, 0x400u, 0xffffu, 0}};
  static const uint32_t samples[2][4] = {{0xb380u, 11025, 0x5fcb80ffu, 0},
                                         {0x5be0u, 16000, 0x5fcb80ffu, 0}};
  if (w(d) != ((unsigned)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(d + 4, parameters[step], 44) || (sample && memcmp(sample, samples[step], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  if (!o || !gh_actor_motion_bound_r804_entry(m) || p[0x2f6] != 1 || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->bank != 1 ||
      o->program != v->requested_program || h(p + 0x424))
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (w(record + 4))
    return 0;
  if (!step)
    return o->source_bank == 1 && o->source_program == 6 && o->record_index == 8 && h(record) == 187 &&
           h(record + 2) == 6 && w(record + 8) == 1;
  if (o->source_bank || w(record + 8) || !((o->source_program == 0xaa) || (o->source_program == 0xae)))
    return 0;
  static const unsigned indices[] = {2, 3, 5, 6, 10, 11}, frames[] = {142, 153, 163, 175, 248, 260};
  for (unsigned i = 0; i < 6; i++)
    if (o->record_index == indices[i] && h(record) == frames[i] && h(record + 2) == (i ? 0xaa : 0xae) &&
        o->source_program == (i ? 0xaa : 0xae))
      return 1;
  return 0;
}
