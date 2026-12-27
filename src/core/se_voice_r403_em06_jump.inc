#include "game_actor_motion_r403_em06.h"
/* EM06 owns the motions, while the live20B/208/21C identities select
 * EM0B/EM08/EM1C SES. Authenticate every authored jump/landing cue. */
static int r403_em06_jump_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !v->source_owner || v->direct_request || v->part_index != -1 ||
      !gh_r403_em06_resource(&m->b, 0) || v->info.bank != v->requested_bank)
    return 0;
  const unsigned dep = e->request.dependency_kind, program = (uint16_t)v->info.program;
  const int local = v->requested_bank > 0;
  if (local) {
    const unsigned base = (uint16_t)v->requested_program;
    const unsigned variants = dep == 0x20b ? (base == 0 ? 2u : base==4?1u:0u) : dep == 0x208 ? 3u : 2u;
    if ((dep == 0x20b ? (base != 0 && base != 4 && base != 6 && base != 0x11 && base != 0x1e) : base != 4) || v->variants != variants ||
        program < base || program > base + variants)
      return 0;
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, dep, &bank) || bank != v->info.bank)
      return 0;
  } else if (v->requested_bank || v->variants || v->requested_program != v->info.program)
    return 0;
  static const struct {
    unsigned dep, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {
      {0x20bu, 0x0u, UINT64_C(0x5c602e93122e7b39), {0xf080u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x20bu, 0x1u, UINT64_C(0xeb0e9c140f7500ea), {0xf8c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x20bu, 0x2u, UINT64_C(0xafdfcb1e345ef8e5), {0x10080u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x20bu,0x4u,UINT64_C(0x8f31434a292cad7f),{0xb640u,0x2b11u,0x5fcb80ffu,0}},
      {0x20bu,0x5u,UINT64_C(0x077e6a870c164e51),{0xc210u,0x2b11u,0x5fcb80ffu,0}},
      {0x20bu,0x1eu,UINT64_C(0x082b32db52d2701a),{0x20e70u,0x3e80u,0x5fcb80ffu,0}},
      {0x20bu, 0x6u, UINT64_C(0x466d6242747c90b6), {0xcdb0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x20bu, 0x11u, UINT64_C(0x5f35425d985df8ee), {0x0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0x208u, 0x4u, UINT64_C(0x6426ccd9a48faa73), {0x42b0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x208u, 0x5u, UINT64_C(0x0724c69c74b5fa1f), {0x4b60u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x208u, 0x6u, UINT64_C(0x6c1d90108bec94ec), {0x5140u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x208u, 0x7u, UINT64_C(0xe0eab66ce6d11b13), {0x5fd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x21cu, 0x4u, UINT64_C(0x1dbf017047d48456), {0x67a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x21cu, 0x5u, UINT64_C(0xf9843ef0a0b814d1), {0x7760u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x21cu, 0x6u, UINT64_C(0x5051a652b45dde92), {0x8280u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0x0u, 0xb4u, UINT64_C(0x660157c4c8f01ac2), {0xe6d0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0x0u, 0x8du, UINT64_C(0x9145ef4a3542c459), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0x0u, 0x8eu, UINT64_C(0x7cec6230372c7280), {0x57420u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0x0u, 0x87u, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0x0u, 0xaeu, UINT64_C(0xf3ace97749d8b408), {0x9a790u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {0x0u, 0xafu, UINT64_C(0x9a2c52240882a51f), {0x9ff70u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {0x0u, 0xb2u, UINT64_C(0x9df7c12dd1c7545c), {0x99ee0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {0x0u, 0xb8u, UINT64_C(0x0462b72c997cce10), {0x9e000u, 0x36b0u, 0x5fc080ffu, 0x0u}},
      {0x0u, 0xbbu, UINT64_C(0x3143a01ed35574b5), {0x9c240u, 0x36b0u, 0x5fc080ffu, 0x0u}},
  };
  unsigned n = 0;
  while (n < sizeof(profiles) / sizeof(*profiles) &&
         (profiles[n].dep != (local ? dep : 0) || profiles[n].program != program))
    ++n;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  if (n == sizeof(profiles) / sizeof(*profiles) || hash != profiles[n].hash ||
      w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[n].pcm, 16)))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return v->finite_source_known && v->finite_resource == e->resource.bytes &&
           v->finite_resource_bytes == 3746112u &&
           finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  /*225E30's first far pair has COREAA at81. EM0B resolves the authored
   *CORE cue to local11; normal/Heat SEQs retain the same literal record. */
  if (dep == 0x20b && local && v->requested_program == 0x11 && program == 0x11 &&
      w(model->root.bytes + 0x2f4) == 0x11f00u && m->bound && m->complete && m->sequence_valid &&
      !m->start_frame_bits && m->blend_frames == 10 && m->motion.frames == 101 &&
      m->flags == 2u * model->root.bytes[0x17c3] && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
      m->motion.offset == w(e->resource.bytes + 0x1de4) &&
      (m->sequence_offset == w(e->resource.bytes + 0x1de8) ||
       m->sequence_offset == w(e->resource.bytes + 0x1dec))) {
    const uint32_t literal[3] = {0x00aa0051u, 0, 0};
    if (!o || o->model != model || o->resource != e->resource.bytes || o->resource_bytes != 3746112u ||
        o->sequence_offset != m->sequence_offset || o->source_bank || o->bank != 1 ||
        o->source_program != 0xaa || o->program != 0x11 || o->source_flags || o->variations ||
        o->record_index != 4 || v->request_key != &m->pending_sound)
      return 0;
    return literal_pending_sound_row_at(
        m, m->sequence_offset == w(e->resource.bytes + 0x1dec) ? 0x28 : 0x20, 5, 4, literal);
  }
  /*The three native21A654 EM0B pairs retain their authored locals and
   *COREAA->local11 in both normal/Heat tracks. Full literal birth only. */
  if (dep == 0x20b && local && w(model->root.bytes + 0x2f4) == 0x11500u && m->bound && m->complete &&
      m->sequence_valid && !m->start_frame_bits && m->blend_frames == 10 &&
      m->flags == 2u * model->root.bytes[0x17c3] && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0)) {
    static const struct {
      unsigned row, frames, count, record, frame, program;
    } cues[] = {{0x1db4, 71, 3, 0, 5, 4},     {0x1db4, 71, 3, 2, 39, 0xaa}, {0x1dfc, 55, 3, 2, 6, 4},
                {0x1e08, 69, 7, 1, 11, 0xaa}, {0x1e08, 69, 7, 2, 20, 0xaa}, {0x1e08, 69, 7, 3, 49, 0xaa},
                {0x1e08, 69, 7, 4, 61, 0xaa}, {0x1e08, 69, 7, 5, 13, 4},    {0x1e08, 69, 7, 6, 23, 0x1e}};
    for (unsigned i = 0; i < sizeof(cues) / sizeof(*cues); i++) {
      const unsigned row = cues[i].row;
      const int core = cues[i].program == 0xaa;
      const int hot = m->sequence_offset == w(e->resource.bytes + row + 8);
      if (m->motion.offset != w(e->resource.bytes + row) || m->motion.frames != cues[i].frames ||
          (m->sequence_offset != w(e->resource.bytes + row + 4) && !hot) ||
          v->requested_program != (core ? 0x11 : (int)cues[i].program) || !o ||
          o->record_index != cues[i].record)
        continue;
      const uint32_t literal[3] = {cues[i].frame | (cues[i].program << 16), 0, core ? 0u : 1u};
      return o && o->model == model && o->resource == e->resource.bytes && o->resource_bytes == 3746112u &&
             o->sequence_offset == m->sequence_offset && o->source_bank == (core ? 0u : 1u) &&
             o->bank == 1 && o->source_program == cues[i].program && o->program == v->requested_program &&
             !o->source_flags && !o->variations && o->record_index == cues[i].record &&
             v->request_key == &m->pending_sound &&
             literal_pending_sound_row_at(m, hot ? 0x28 : 0x20, cues[i].count, cues[i].record, literal);
    }
  }
  /*21C9FC's MD1 uses15DC/15E0 directly (not a Heat+8 SEQ).
   *The same EM08 local4 family and original CORE87 own its two cues. */
  if (dep == 0x208 && w(model->root.bytes + 0x2f4) == 0x11500u && m->bound && m->complete &&
      m->sequence_valid && !m->start_frame_bits && m->blend_frames == 10 &&
      m->flags == 2u * model->root.bytes[0x17c3] && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
      m->motion.offset == w(e->resource.bytes + 0x15dc) &&
      m->sequence_offset == w(e->resource.bytes + 0x15e0)) {
    if (!o || o->model != model || o->resource != e->resource.bytes || o->resource_bytes != 3746112u ||
        o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound ||
        o->source_flags || o->variations || o->program != v->requested_program ||
        o->source_bank != (local ? 1 : 0) || o->bank != (local ? 1 : 0))
      return 0;
    const uint32_t literal[3] = {local ? 0x0004000au : 0x0087000eu, 0, local ? 1u : 0u};
    return o->source_program == (local ? 4u : 0x87u) && o->record_index == (local ? 0u : 1u) &&
           literal_pending_sound_row_at(m, 0x20, 2, o->record_index, literal);
  }
  if (!o || o->model != model || o->resource != e->resource.bytes || o->resource_bytes != 3746112u ||
      o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound || o->source_flags ||
      o->variations || o->program != (uint16_t)v->requested_program || !m->bound || !m->complete ||
      !m->sequence_valid || m->blend_frames != 3 || m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  const unsigned base = gh_r403_em06_jump_base(&m->b);
  const int airborne = gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, base);
  const int landed = gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, base + 8);
  if (!airborne && !landed)
    return 0;
  const unsigned frame_count = airborne       ? (dep == 0x20b   ? 51u
                                                 : dep == 0x208 ? 65u
                                                                : 66u)
                               : dep == 0x20b ? 75u
                               : dep == 0x208 ? 16u
                                              : 34u;
  if (m->motion.frames != frame_count)
    return 0;
  uint32_t literal[3] = {0, 0, 0};
  unsigned count = airborne ? 2u : dep == 0x20b ? 6u : 1u;
  if (o->record_index >= count)
    return 0;
  if (airborne) {
    if (!o->record_index) {
      literal[0] = (dep == 0x20b ? 6u : 4u) << 16 | (dep == 0x20b ? 6u : 18u);
      literal[2] = 1;
    } else
      literal[0] = 0x008e0000u | (dep == 0x20b ? 18u : 22u);
  } else if (dep == 0x20b) {
    static const uint32_t schedule[] = {0x00b40001u, 0x008d0025u, 0x00aa0038u,
                                        0x00aa0041u, 0x00aa0049u, 0x00000004u};
    literal[0] = schedule[o->record_index];
    if (o->record_index == 5)
      literal[2] = 0x8001u;
  } else
    literal[0] = 0x00ae0001u;
  const unsigned source_program = literal[0] >> 16, source_bank = literal[2] & 255u;
  if (o->source_program != source_program || o->source_bank != source_bank || o->bank != (local ? 1 : 0) ||
      (source_program == 0xaa   ? (dep != 0x20b || !local || v->requested_program != 0x11)
       : source_bank            ? (v->requested_program != (int16_t)source_program)
       : source_program == 0xae ? (local || (v->requested_program != 0xae && v->requested_program != 0xaf &&
                                             v->requested_program != 0xb2 && v->requested_program != 0xb8 &&
                                             v->requested_program != 0xbb))
                                : v->requested_program != (int16_t)source_program))
    return 0;
  return literal_pending_sound_row_at(m, 0x20, count, o->record_index, literal);
}
