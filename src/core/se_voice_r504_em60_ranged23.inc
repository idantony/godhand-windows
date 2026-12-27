#include "game_actor_motion_em60_ranged23.h"
/* Original EM60 row30C4/30C8: five SEQ records, release0. The
 * registration below captures this birth; finite age/detach never reread AI. */
static int r504_em60_ranged23_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x504 || !gh_em60_ranged23_resource(&m->b) ||
      model != &e->initialize.model.model || model->root.bytes != e->object.view.bytes ||
      !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank < 0 ||
      v->requested_bank != v->info.bank)
    return 0;
  const unsigned requested = (unsigned)v->requested_program, cue = (unsigned)v->info.program;
  if ((requested == 0x104) != (v->info.bank == 0))
    return 0;
  if (requested == 4) {
    if (v->variants != 2 || cue < 4 || cue > 6)
      return 0;
  } else if (v->variants || cue != requested)
    return 0;
  static const struct {
    unsigned cue;
    uint64_t hash;
    uint32_t offset, rate, flags;
  } sounds[] = {{4u, UINT64_C(0xb1a7bae7bbd61360), 0x4e050u, 16000u, 0x5fcb80ffu},
                {5u, UINT64_C(0x0724c69c74b5fa1f), 0x4f090u, 16000u, 0x5fcb80ffu},
                {6u, UINT64_C(0x6c1d90108bec94ec), 0x50340u, 16000u, 0x5fcb80ffu},
                {62u, UINT64_C(0xd0f9f480235e82a8), 0xdb50u, 20000u, 0x5fcb80ffu},
                {63u, UINT64_C(0xee4e6f604cbe2af7), 0x16ff0u, 20000u, 0x5fcb80ffu},
                {260u, UINT64_C(0xe19f9cec3f99fc8b), 0x32030u, 20000u, 0x5fc080ffu}};
  unsigned i = 0;
  for (; i < sizeof(sounds) / sizeof(*sounds); ++i)
    if (cue == sounds[i].cue)
      break;
  if (i == sizeof(sounds) / sizeof(*sounds) || w(v->descriptor) != ((cue << 16) | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 4; j < 48; ++j)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(1099511628211);
  if (hash != sounds[i].hash ||
      (sample && (w(sample) != sounds[i].offset || w(sample + 4) != sounds[i].rate ||
                  w(sample + 8) != sounds[i].flags || w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return v->registered_r504_ranged23 != 0;
  if (!o || !gh_em60_ranged23_bound(m) || !m->bound || !m->complete || !m->sequence_valid ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->program != (int)requested || o->record_index >= 5)
    return 0;
  static const uint32_t records[5][3] = {{0x00060025u, 0, 1},
                                         {0x003f002au, 0, 1},
                                         {0x00040010u, 0, 1},
                                         {0x003e0002u, 0, 1},
                                         {0x0104002au, 0, 0}};
  const uint32_t *record = records[o->record_index];
  if (!literal_pending_sound_row_at(m, 0x20, 5, o->record_index, record) ||
      o->source_program != (int)(record[0] >> 16) || o->source_bank != (int)record[2])
    return 0;
  return record[2] ? o->bank == 1 && requested == (record[0] >> 16) : !o->bank && requested == 0x104;
}
