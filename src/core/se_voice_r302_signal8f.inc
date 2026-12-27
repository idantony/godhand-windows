#include "game_actor_motion_r302_signal8f.h"
/* The five literal2504 records contain four PCM requests and one real
 * EM52 AFD0 stereo sequence. Do not decode SES26's unused PCM slot. */
static int r302_signal8f_profile(const struct voice *v, const uint8_t *sample)
{
  if (!v || v->direct_request || v->part_index != -1 || v->variants ||
      v->requested_program != v->info.program)
    return 0;
  const unsigned program = (unsigned)v->info.program;
  const int core = program == 0x8d;
  if (core ? (v->requested_bank || v->info.bank)
           : (v->requested_bank < 1 || v->info.bank != v->requested_bank))
    return 0;
  static const struct {
    unsigned program;
    uint32_t words[16];
  } profiles[] = {
      {30u,
       {0x1e0000u, 0x31e0015u, 0x264u, 0x210000u, 0x750075u, 0x5a0040u, 0x0u, 0xff0000u, 0x5u, 0x400u,
        0xffffu, 0x0u, 0x1cdc0u, 0x4e20u, 0x5fcb80ffu, 0x0u}},
      {31u,
       {0x1f0000u, 0x31f0016u, 0x264u, 0x210000u, 0x750075u, 0x5a0040u, 0x0u, 0xff0000u, 0x5u, 0x400u,
        0xffffu, 0x0u, 0x9e00u, 0x4e20u, 0x5fcb80ffu, 0x0u}},
      {38u,
       {0x260000u, 0x300000u, 0x264u, 0x220000u, 0x7f007fu, 0x5a0040u, 0x0u, 0x0u, 0x5u, 0x0u, 0x0u, 0x0u}},
      {141u,
       {0x8d0000u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u,
        0x300u, 0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
  };
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++)
    if (program == profiles[i].program) {
      const uint32_t *x = profiles[i].words;
      return w(v->descriptor) == (x[0] | (uint16_t)v->info.bank) && !memcmp(v->descriptor + 4, x + 1, 44) &&
             (!sample || (program != 0x26 && !memcmp(sample, x + 12, 16)));
    }
  return 0;
}
static int r302_signal8f_birth(const struct voice *v, const gh_sequence_sound_proof *o)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || !o || !v->source_owner || !r302_signal8f_profile(v, NULL) ||
      gh_r302_signal8f_row(m) != 0x2504 || w(model->root.bytes + 0x2f4) != 0x18f00u ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != 3859904u || o->sequence_offset != m->sequence_offset || o->source_flags ||
      o->variations || o->record_index >= 5)
    return 0;
  static const uint32_t records[] = {0x001e0012, 0x008d0015, 0x008d002a, 0x00260034, 0x001f0030};
  const unsigned index = o->record_index, core = index == 1 || index == 2;
  if (o->source_bank != (core ? 0 : 1) || o->bank != (core ? 0 : 1) ||
      o->source_program != (records[index] >> 16) || o->program != v->requested_program ||
      o->source_program != v->requested_program)
    return 0;
  if (!core) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x252, &bank) || bank != v->info.bank)
      return 0;
  }
  const uint32_t literal[3] = {records[index], 0, core ? 0u : 1u};
  return literal_pending_sound_row_at(m, 0x20, 5, index, literal);
}
static int r302_signal8f_pcm(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  if (!v || v->info.program == 0x26 || !r302_signal8f_profile(v, sample))
    return 0;
  if (!v->registered_finite_voice)
    return r302_signal8f_birth(v, o);
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  gh_object_source_witness now;
  return e && model->motion_owner && gh_r302_signal8f_resource(&model->motion_owner->b) &&
         v->finite_source_known && v->finite_resource == e->resource.bytes &&
         v->finite_resource_bytes == 3859904u &&
         finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) &&
         same_finite_source(&now, &v->finite_source);
}
