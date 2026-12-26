#include "game_actor_motion_em08_em60_melee.h"
/* Original437150[260] ->21DFB4: six normal attacks, both native SEQs.
 * Local4 keeps SES variations4/5/6; every other literal and CORE-AA local17
 * keeps its exact authored descriptor, PCM and immutable SEQ sound table. */
static int r504_em60_melee15_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                   const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_late_boss *placement =
      e && model->work ? gh_late_boss_placement(&e->request, model->work->room) : NULL;
  if (!e || !m || !placement || !model->work || model->work->room != 0x504 ||
      placement->dependency != 0x260 || placement->kind != 0x260 || model != &e->initialize.model.model ||
      model->part_count != 37 || e->initialize.model.occurrence ||
      model->root.bytes != e->object.view.bytes || !gh_enemy_entry_model_has_registered_resource(model) ||
      !e->resource.file_extent_known || e->resource.file_extent != 3340928u ||
      e->resource.file_extent > e->resource.size || e->resource.kind != 0x260 || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank < 0 ||
      v->requested_bank != v->info.bank)
    return 0;
  const unsigned requested = (unsigned)v->requested_program, cue = (unsigned)v->info.program;
  if ((cue >= 0x100) != (v->info.bank == 0))
    return 0;
  if (requested == 4) {
    if (v->variants != 2 || cue < 4 || cue > 6)
      return 0;
  } else if (v->variants || cue != requested)
    return 0;
  static const struct {
    uint16_t cue;
    uint64_t hash;
    uint32_t offset, rate, flags;
  } sounds[] = {
      {4u, UINT64_C(0xb1a7bae7bbd61360), 0x4e050u, 16000u, 0x5fcb80ffu},
      {5u, UINT64_C(0x0724c69c74b5fa1f), 0x4f090u, 16000u, 0x5fcb80ffu},
      {6u, UINT64_C(0x6c1d90108bec94ec), 0x50340u, 16000u, 0x5fcb80ffu},
      {17u, UINT64_C(0x8ed99dbdf7e478e7), 0x1c290u, 20000u, 0x5fcb80ffu},
      {30u, UINT64_C(0xf86ab746f2c9b6ff), 0x3cf40u, 16000u, 0x5fcb80ffu},
      {31u, UINT64_C(0x35399e7ba236464c), 0x3e240u, 16000u, 0x5fcb80ffu},
      {45u, UINT64_C(0x89f00f51942df075), 0x1da30u, 16000u, 0x5fcb80ffu},
      {51u, UINT64_C(0xf6b8a19c96b4e29a), 0x2ece0u, 16000u, 0x5fcb80ffu},
      {284u, UINT64_C(0xaf3d596ab918109f), 0xcde10u, 16000u, 0x5fc080ffu},
      {291u, UINT64_C(0x13255d625073ad71), 0x35460u, 18000u, 0x5fc080ffu},
  };
  unsigned sound = 0;
  for (; sound < sizeof(sounds) / sizeof(*sounds); sound++)
    if (cue == sounds[sound].cue)
      break;
  if (sound == sizeof(sounds) / sizeof(*sounds) ||
      w(v->descriptor) != ((cue << 16) | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(1099511628211);
  if (hash != sounds[sound].hash ||
      (sample && (w(sample) != sounds[sound].offset || w(sample + 4) != sounds[sound].rate ||
                  w(sample + 8) != sounds[sound].flags || w(sample + 12))))
    return 0;
  /* A birth-only receipt prevents an already accepted other action from
  * borrowing this state15 capability. Pending PCM does not reread live AI. */
  if (v->registered_finite_voice)
    return v->registered_r504_melee15 != 0;
  if (!o || !gh_late_take_profile(model) || gh_em08_em60_melee_family(&m->b) != 0x260 ||
      w(model->root.bytes + 0x2f4) != 0x11500u || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->program != (int)requested)
    return 0;
  const unsigned row = gh_em08_em60_melee_row(&m->b, m->motion.offset, m->sequence_offset);
  static const struct {
    uint16_t row, count;
    uint64_t sounds;
  } clips[] = {
      {0x3080u, 5u, UINT64_C(0x023d581904a3d560)},  {0x30ccu, 4u, UINT64_C(0xaac39d3f275cb5c2)},
      {0x308cu, 4u, UINT64_C(0x105af60450b68143)},  {0x30a4u, 3u, UINT64_C(0xa7f5f1130fe72c29)},
      {0x30b0u, 13u, UINT64_C(0xb7bf6c62e5151167)}, {0x30d8u, 6u, UINT64_C(0x855ebee596f960d3)},
  };
  unsigned clip = 0;
  for (; clip < sizeof(clips) / sizeof(*clips); clip++)
    if (row == clips[clip].row)
      break;
  if (clip == sizeof(clips) / sizeof(*clips) || m->sequence_offset > e->resource.file_extent ||
      e->resource.file_extent - m->sequence_offset < 32)
    return 0;
  const uint8_t *seq = e->resource.bytes + m->sequence_offset;
  const unsigned off = h(seq + 12), count = h(seq + 14);
  if (w(seq) != 0x514553u || count != clips[clip].count || o->record_index >= count ||
      off > e->resource.file_extent - m->sequence_offset ||
      12u * count > e->resource.file_extent - m->sequence_offset - off)
    return 0;
  hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 12u * count; i++)
    hash = (hash ^ seq[off + i]) * UINT64_C(1099511628211);
  const uint8_t *record = seq + off + 12u * o->record_index;
  if (hash != clips[clip].sounds || memcmp(record, m->pending_sound.sequence_record, 12) || w(record + 4) ||
      o->source_program != h(record + 2) || o->source_bank != w(record + 8))
    return 0;
  if (o->source_bank == 1)
    return o->bank == 1 && o->source_program == requested &&
           (requested == 4 || requested == 6 || requested == 30 || requested == 31 || requested == 45 ||
            requested == 51);
  if (!o->source_bank && (requested == 0x11c || requested == 0x123))
    return !o->bank && !v->info.bank && o->source_program == (int)requested;
  return !o->source_bank && o->source_program == 0xaa && o->bank == 1 && requested == 17 &&
         !h(model->root.bytes + 0x424);
}
