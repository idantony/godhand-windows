#include "game_actor_motion_r301_cannon_attack.h"
#include "game_actor_motion_r301_armed16.h"
/* Native233738 armed47: EM70's498/49C/4A0, both original Heat SEQs.
 * Profiles are cross-checked by inspect-actor-sound, never inferred from AFD. */
/* The same equipped368 keeps literal C1 sound provenance for16.
 * Captured voices retain only the registered EM70 source epoch. */
static int r301_armed16_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || !gh_r301_cannon_wait_resource(&m->b) || e->request.entry_number != 8 ||
      !v->source_owner || v->direct_request || v->part_index != -1 || v->info.bank != v->requested_bank)
    return 0;
  const int local = v->requested_bank > 0 && v->requested_program == 4 && v->variants == 1 &&
                    (v->info.program == 4 || v->info.program == 5);
  const int walk = !v->requested_bank && v->variants == 1 &&
                   core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
  const int core = !v->requested_bank && !v->variants && v->info.program == v->requested_program &&
                   (v->requested_program == 0x111 || v->requested_program == 0x113);
  if (!local && !walk && !core)
    return 0;
  if (local) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x229, &bank) || bank != v->info.bank)
      return 0;
  }
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5085312u ||
        !finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&now, &v->finite_source))
      return 0;
  } else {
    const unsigned row = gh_r301_armed16_row(m);
    if (!row || !o || o->model != model || o->resource != e->resource.bytes ||
        o->resource_bytes != 5085312u || o->sequence_offset != m->sequence_offset ||
        v->request_key != &m->pending_sound || o->source_flags || o->variations ||
        o->source_bank != (local ? 1 : 0) || o->bank != (local ? 1 : 0) ||
        o->program != v->requested_program || o->source_program != (walk ? 0xaa : v->requested_program))
      return 0;
    static const uint32_t records[3][4][3] = {
        {{0x00040007, 0, 1}},
        {{0x01130001, 0, 0}, {0x01130015, 0, 0}, {0x00040001, 0, 1}, {0x00040015, 0, 1}},
        {{0x0004000c, 0, 1}, {0x0113000c, 0, 0}, {0x00aa0032, 0, 0}, {0x01110011, 0, 0}}};
    const unsigned n = row == 0x4c0 ? 0 : row == 0x4cc ? 1 : 2, count = n ? 4 : 1;
    if (o->record_index >= count || (records[n][o->record_index][0] >> 16) != o->source_program ||
        (records[n][o->record_index][2] & 15u) != o->source_bank ||
        !literal_pending_sound_row_at(m, !n && m->sequence_offset == w(m->b.resource + 0x4c8) ? 0x28 : 0x20,
                                      count, o->record_index, records[n][o->record_index]))
      return 0;
  }
  if (walk)
    return 1;
  uint32_t d[12], pcm[4];
  if (local) {
    const unsigned alt = v->info.program == 5;
    const uint32_t raw[12] = {((uint32_t)(uint16_t)v->info.program << 16) | (uint16_t)v->info.bank,
                              0x022a0003u + alt,
                              0x250u,
                              0x200000u,
                              alt ? 0x7d007du : 0x780078u,
                              0x5a0040u,
                              0xc8ff38u,
                              0x60000u,
                              alt ? 0x10085u : 0x10185u,
                              0x400u,
                              0xffffu,
                              0};
    memcpy(d, raw, 48);
    pcm[0] = alt ? 0x32a0u : 0x2c00u;
    pcm[1] = 11025;
    pcm[2] = 0x5fcb80ffu;
    pcm[3] = 0;
  } else {
    const int fall = v->requested_program == 0x111;
    const uint32_t raw[12] = {(uint32_t)(uint16_t)v->info.program << 16,
                              fall ? 0x04060084u : 0x020b0086u,
                              fall ? 0x50u : 0x246u,
                              0x200000u,
                              fall ? 0x6e006eu : 0x7f007fu,
                              0x5a0040u,
                              fall ? 0 : 0x80ff80u,
                              0x60000u,
                              fall ? 0x30005u : 5u,
                              fall ? 1u : 0x300u,
                              0xffffu,
                              0};
    memcpy(d, raw, 48);
    pcm[0] = fall ? 0x4e6a0u : 0x51310u;
    pcm[1] = 16000;
    pcm[2] = 0x5fc080ffu;
    pcm[3] = 0;
  }
  return !memcmp(v->descriptor, d, 48) && (!sample || !memcmp(sample, pcm, 16));
}
static int r301_armed47_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  if(r301_armed16_voice(v,o,sample))return 1;
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x301 || e->request.entry_number != 8 ||
      e->request.object_kind != 0x270 || e->request.dependency_kind != 0x202 ||
      e->request.dependency_flags != 1 || e->request.flags != 0x14000010u || e->request.appearance ||
      e->initialize.model.occurrence != 3 || model != &e->initialize.model.model ||
      model->native_identity != model || model->root.bytes != e->object.view.bytes ||
      model->root.size < 0x1978 || model->part_count != 30 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->info.bank != v->requested_bank)
    return 0;
  const int local = v->requested_bank > 0 && v->requested_program == 4 && v->variants == 1 &&
                    (v->info.program == 4 || v->info.program == 5);
  const int walk = !v->requested_bank && v->variants == 1 &&
                   core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
  const int core = !v->requested_bank && !v->variants && v->info.program == v->requested_program &&
                   (v->requested_program == 0x8d || v->requested_program == 0x113);
  if (!local && !walk && !core)
    return 0;
  if (local) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x229, &bank) || bank != v->info.bank)
      return 0;
  }
  if (!walk) {
    static const struct {
      unsigned program;
      uint32_t words[16];
    } profiles[] = {{4,
                     {0, 0x022a0003u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u,
                      0x10185u, 0x400u, 0xffffu, 0, 0x2c00u, 11025u, 0x5fcb80ffu, 0}},
                    {5,
                     {0, 0x022a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u,
                      0x10085u, 0x400u, 0xffffu, 0, 0x32a0u, 11025u, 0x5fcb80ffu, 0}},
                    {0x8d,
                     {0, 0x020b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u,
                      0x30005u, 0x300u, 0xffffu, 0, 0x95340u, 16000u, 0x5fc080ffu, 0}},
                    {0x113,
                     {0, 0x020b0086u, 0x246u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x80ff80u, 0x60000u, 5u,
                      0x300u, 0xffffu, 0, 0x51310u, 16000u, 0x5fc080ffu, 0}}};
    unsigned found = 0;
    for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
      if (profiles[i].program == (unsigned)v->info.program) {
        if (w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
            memcmp(v->descriptor + 4, profiles[i].words + 1, 44) ||
            (sample && memcmp(sample, profiles[i].words + 12, 16)))
          return 0;
        found = 1;
        break;
      }
    if (!found)
      return 0;
  }
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return v->finite_source_known && v->finite_resource == e->resource.bytes &&
           v->finite_resource_bytes == 5085312u &&
           finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  if (!gh_r301_cannon_armed_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model != model || m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      m->motion.frames != 71 || m->start_frame_bits || m->blend_frames != 3 ||
      m->flags != 2u * model->root.bytes[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      w(model->root.bytes + 0x2f4) != 0x14700u || m->motion.offset != w(m->b.resource + 0x498) ||
      (m->sequence_offset != w(m->b.resource + 0x49c) && m->sequence_offset != w(m->b.resource + 0x4a0)) ||
      !o || o->model != model || o->resource != e->resource.bytes || o->resource_bytes != 5085312u ||
      o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound ||
      o->source_bank != (local ? 1 : 0) || o->bank != (local ? 1 : 0) || o->source_flags || o->variations ||
      o->program != v->requested_program ||
      o->source_program != (walk ? 0xaa : v->requested_program==0x113 ? 0x114 : v->requested_program) ||
      o->record_index >= 5)
    return 0;
  static const uint32_t literal[5][3] = {{0x00040007u, 0, 1},
                                         {0x008d0006u, 0, 0},
                                         {0x01140010u, 0, 0},
                                         {0x00aa000du, 0, 0},
                                         {0x00aa0040u, 0, 0}};
  if ((local && o->record_index != 0) ||
      (core && o->record_index != (v->requested_program == 0x8d ? 1u : 2u)) ||
      (walk && o->record_index < 3))
    return 0;
  /* Heat inserts one interval before this same five-cue list. */
  const size_t offset = m->sequence_offset == w(m->b.resource + 0x4a0) ? 0x28 : 0x20;
  return literal_pending_sound_row_at(m, offset, 5, o->record_index, literal[o->record_index]) &&
         !memcmp(m->b.resource + m->sequence_offset + offset, literal, sizeof(literal));
}
