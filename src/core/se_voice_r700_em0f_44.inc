#include "game_actor_motion_r701_em26.h"
/*4398E0[20F-209] selects231BB0: own8FC, normal900 or Heat5 904.
 *The authored local2C exceeds the original EM0F.SES count22 and retains
 *the normal missing-program result; no descriptor or sample is invented. */
static int r700_em0f_44_sound_birth(const gh_actor_model *model, const gh_sequence_sound_proof *o,
                                    const void *key)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !o || !gh_r700_wave_resource(&m->b) || e->request.dependency_kind != 0x20f ||
      e->request.dependency_flags || m->b.model != model || !m->bound || !m->complete ||
      !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 || model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * model->root.bytes[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      w(model->root.bytes + 0x2f4) != 0x14400u || key != &m->pending_sound || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      m->motion.offset != w(e->resource.bytes + 0x8fc) ||
      (m->sequence_offset != w(e->resource.bytes + 0x900) &&
       m->sequence_offset != w(e->resource.bytes + 0x904)))
    return 0;
  const uint8_t *r = e->resource.bytes;
  const size_t se = m->sequence_offset, n = e->resource.file_extent;
  static const uint8_t literal[36] = {5, 0, 4, 0, 0, 0, 0,  0, 1,    0, 0, 0, 15, 0, 0x2c, 0, 0, 0,
                                      0, 0, 1, 0, 0, 0, 32, 0, 0xaa, 0, 0, 0, 0,  0, 0,    0, 0, 0};
  if (se > n || n - se < 32 || o->record_index > 2)
    return 0;
  const unsigned off = h(r + se + 12), ix = o->record_index;
  if (h(r + se + 14) != 3 || off < 32 || off > n - se || n - se - off < 36 ||
      memcmp(r + se + off, literal, 36) || memcmp(m->pending_sound.sequence_record, literal + 12 * ix, 12))
    return 0;
  if (ix == 0)
    return o->source_bank == 1 && o->source_program == 4 && o->bank == 1 && o->program == 4;
  return ix == 2 && !o->source_bank && o->source_program == 0xaa && !o->bank &&
         gh_actor_sequence_core_footstep_base(o) == o->program;
}
static int r700_em0f_44_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return v->registered_r700_em0f_44 && e && m->motion_owner && gh_r700_wave_owner(&m->motion_owner->b, 1) &&
         e->request.dependency_kind == 0x20f && !e->request.dependency_flags &&
         e->handle == v->r700_em0f_44_handle && v->source_owner && v->part_index == -1 &&
         !v->direct_request && v->finite_source_known && e->resource.bytes == v->sequence_resource &&
         same_finite_source(&e->resource.source, &v->finite_source);
}
static int r700_em0f_44_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  if (!v || v->direct_request || !v->source_owner || v->part_index != -1 ||
      v->requested_bank != v->info.bank)
    return 0;
  const unsigned bank = v->info.bank > 0, base = (uint16_t)v->requested_program,
                 program = (uint16_t)v->info.program;
  if (bank ? (base != 4 || v->variants != 1 || program < 4 || program > 5)
           : (v->variants || program != base))
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{1, 4, UINT64_C(0x431b4f8d5d16864b), {0x6850, 0x2b11, 0x5fcb80ff, 0}},
                  {1, 5, UINT64_C(0xebdf16e4efcd37ab), {0x6d10, 0x2b11, 0x5fcb80ff, 0}},
                  {0, 0xaa, UINT64_C(0xe0881026bb7b9ff7), {0x89480, 0x36b0, 0x5fc080ff, 0}},
                  {0, 0xac, UINT64_C(0x9e72ad0b004c51f9), {0x89df0, 0x36b0, 0x5fc080ff, 0}},
                  {0, 0xb0, UINT64_C(0x4b1253b5c74bada3), {0x9cf00, 0x36b0, 0x5fc080ff, 0}},
                  {0, 0xb6, UINT64_C(0x504a4bd6fda1c31d), {0x9d3f0, 0x36b0, 0x5fc080ff, 0}},
                  {0, 0xb9, UINT64_C(0xf084c5755ea7ffeb), {0x9b9b0, 0x36b0, 0x5fc080ff, 0}}};
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == program)
      break;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned at = 4; at < 48; at++)
    hash = (hash ^ v->descriptor[at]) * UINT64_C(1099511628211);
  if (i == sizeof(profiles) / sizeof(*profiles) || profiles[i].hash != hash ||
      w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_r700_em0f_44)
    return r700_em0f_44_voice_live(v);
  if (v->registered_finite_voice)
    return 0;
  return o && r700_em0f_44_sound_birth(v->model, o, v->request_key);
}
