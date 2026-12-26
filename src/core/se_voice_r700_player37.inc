/*1162C0 PL00's own trap37 direct cues, not a borrowed enemy SEQ. */
static int r700_player37_resource(const struct voice *v, const uint8_t *data, size_t bytes)
{
  const gh_actor_model *m = v ? v->model : NULL;
  if (!m || !v->source_owner || !m->work || m->work->room != 0x700 || m->native_identity != m ||
      !m->ready || !m->bound || !m->parts_ready || m->enemy_entry || !m->root.bytes ||
      m->root.size < GH_TITLE_PLAYER_BYTES || m->root.original_vtable214 != 0x41d220 ||
      w(m->root.bytes + 0x214) != 0x41d220 || (w(m->root.bytes + 0x2fc) >> 16) != 0x100 || !data ||
      bytes != 1990496u)
    return 0;
  gh_bundle bundle;
  gh_bundle_entry md;
  return !gh_bundle_open(data, bytes, &bundle) && !gh_bundle_find(&bundle, "MD", 0, &md) &&
         md.bytes == m->script.bytes && md.size == m->script.size;
}
static int r700_player37_voice(const struct voice *v, const uint8_t *sample)
{
  if (!v || !v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank != 2 ||
      v->info.bank != 2 || v->requested_program != v->info.program || v->variants)
    return 0;
  const unsigned program = (uint16_t)v->info.program;
  static const struct {
    unsigned program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0xf5, UINT64_C(0xa3998022de8dabea), {0x11870, 0x3e80, 0x5fc080ff, 0}},
                  {0xf6, UINT64_C(0x17de24852e46c4f6), {0x15120, 0x3e80, 0x5fc080ff, 0}},
                  {0xf7, UINT64_C(0x39dd589ba7565189), {0x1ddd0, 0x3e80, 0x5fc080ff, 0}}};
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].program == program)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned k = 4; k < 48; k++)
    hash = (hash ^ v->descriptor[k]) * UINT64_C(0x100000001b3);
  if (w(v->descriptor) != (program << 16 | 2u) || hash != profiles[i].hash ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_r700_player37 && v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !m->b.resource || m->b.resource_bytes < 1990496u ||
      !r700_player37_resource(v, m->b.resource, 1990496u) || m->b.model != model ||
      m->b.work != model->work || m->b.borrowed_resource_owner || m->b.borrowed_resource_entry ||
      m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames || m->flags)
    return 0;
  const uint8_t *p = model->root.bytes;
  const gh_actor_motion_invocation *c = &m->original_call;
  if ((w(p + 0x2f4) & 65535u) != 0x3700u || p[0x2f7] || !c->complete || !c->release_previous ||
      c->model != model || c->work != model->work || c->resource != m->b.resource ||
      c->resource_bytes != m->b.resource_bytes || c->motion_offset != m->motion.offset ||
      c->candidate_offset != m->sequence_offset || c->start_frame_bits || c->blend_frames || c->flags)
    return 0;
  const unsigned phase = program == 0xf5   ? 0
                         : program == 0xf6 ? 3
                                           : 4,
                 row = program == 0xf5   ? 0x8e0
                       : program == 0xf6 ? 0x8e8
                                         : 0x8f8;
  if (p[0x2f6] != phase || m->motion.offset != w(m->b.resource + row) ||
      m->sequence_offset != w(m->b.resource + row + 4) || (program == 0xf6 && h(p + 0x568) != 10))
    return 0;
  const gh_motion_sound_request *r = (const gh_motion_sound_request *)v->request_key;
  return r && r->model == model && r->actor && r->actor->bytes == p && !r->other_actor && !r->part &&
         r->bank == 2 && r->program == (int16_t)program && !r->argument7 && !r->argument8 &&
         !r->sequence_owner;
}
/* Same native PL00 owns all four original trap37 SEQs. Preserve the
 * normal CORE-to-PL00 bank3 mapping and CORE46's descriptor variation. */
static int r700_player37_sequence_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                        const uint8_t *sample)
{
  if (!v || v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned bank = (base == 202 || base == 207 || base == 214) ? 3u : 0u,
                 actual = bank ? base - 200 : base;
  if ((base != 202 && base != 207 && base != 214 && base != 41 && base != 70 && base != 74) ||
      v->info.bank != (int)bank || v->variants != (base == 70 ? 1u : 0u) || selected < actual ||
      selected > actual + v->variants)
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{3, 2, UINT64_C(0x3beec5c16dfad4ef), {0x2ec0, 0x2b11, 0x5fcb80ff, 0}},
                  {3, 7, UINT64_C(0x88e68d37f4994edf), {0xd370, 0x2b11, 0x5fcb80ff, 0}},
                  {3, 14, UINT64_C(0x99b2a9d19fb6dfe1), {0x8d80, 0x2b11, 0x5fcb80ff, 0}},
                  {0, 41, UINT64_C(0x65176afab8f87389), {0x95340, 0x3e80, 0x5fc080ff, 0}},
                  {0, 70, UINT64_C(0xdc6414793993851d), {0x89480, 0x36b0, 0x5fc080ff, 0}},
                  {0, 71, UINT64_C(0x85f039da3bde9d51), {0x89af0, 0x36b0, 0x5fc080ff, 0}},
                  {0, 74, UINT64_C(0xee89192a00811466), {0x9a790, 0x36b0, 0x5fc080ff, 0}}};
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == selected)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned k = 4; k < 48; k++)
    hash = (hash ^ v->descriptor[k]) * UINT64_C(0x100000001b3);
  if (w(v->descriptor) != (selected << 16 | bank) || hash != profiles[i].hash ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_r700_player37 == 2 && v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || m->b.resource_bytes < 1990496u || !r700_player37_resource(v, m->b.resource, 1990496u) ||
      !m->bound || !m->complete || !m->sequence_valid || m->b.model != model || m->b.work != model->work ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known || m->start_frame_bits ||
      m->blend_frames || m->flags || !o || v->request_key != &m->pending_sound)
    return 0;
  const uint8_t *p = model->root.bytes;
  const gh_actor_motion_invocation *c = &m->original_call;
  if ((w(p + 0x2f4) & 65535u) != 0x3700u || p[0x2f7] || !c->complete || !c->release_previous ||
      c->model != model || c->work != model->work || c->resource != m->b.resource ||
      c->resource_bytes != m->b.resource_bytes || c->motion_offset != m->motion.offset ||
      c->candidate_offset != m->sequence_offset || c->start_frame_bits || c->blend_frames || c->flags)
    return 0;
  const unsigned phase = p[0x2f6], row = phase == 1   ? 0x8e0
                                         : phase == 3 ? 0x8e8
                                         : phase == 5 ? 0x8f8
                                         : phase == 7 ? 0x8f0
                                                      : 0;
  const unsigned count = phase == 1 || phase == 5 ? 1 : phase == 3 ? 6 : 5;
  if (!row || m->motion.offset != w(m->b.resource + row) ||
      m->sequence_offset != w(m->b.resource + row + 4) || o->record_index >= count ||
      m->sequence_offset > 1990496u || 1990496u - m->sequence_offset < 0x20)
    return 0;
  gh_sequence_sound_proof proof;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &proof) || proof.model != o->model ||
      proof.resource != o->resource || proof.resource_bytes != o->resource_bytes ||
      proof.sequence_offset != o->sequence_offset || proof.record_index != o->record_index ||
      o->model != model || o->resource != m->b.resource || o->sequence_offset != m->sequence_offset ||
      o->source_bank || o->bank || o->source_flags || o->variations || o->source_program != base ||
      o->program != (int16_t)base)
    return 0;
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  const size_t off = h(seq + 12) + o->record_index * 12;
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1a] != 1 || h(seq + 14) != count ||
      off > 1990496u - m->sequence_offset || 1990496u - m->sequence_offset - off < 12)
    return 0;
  const uint8_t *record = seq + off;
  if (memcmp(record, m->pending_sound.sequence_record, 12) || h(record + 2) != base || w(record + 4) ||
      w(record + 8))
    return 0;
  static const uint8_t frames3[] = {7, 17, 23, 33, 40, 49}, frames7[] = {1, 5, 15, 21, 25},
                       programs7[] = {202, 41, 74, 70, 70};
  return phase == 1   ? (base == 207 && h(record) == 4)
         : phase == 3 ? (base == 70 && h(record) == frames3[o->record_index])
         : phase == 5 ? (base == 214 && h(record) == 2)
                      : (base == programs7[o->record_index] && h(record) == frames7[o->record_index]);
}
static int r700_player37_voice_live(const gh_se_voice_engine *s, const struct voice *v, const uint8_t *data,
                                    size_t bytes)
{
  const char *archive = NULL;
  return v->registered_r700_player37 && r700_player37_resource(v, data, bytes) &&
         !gh_audio_external_path(s->registry, 2, &archive) && archive && !strcmp(archive, "se/r700.afs");
}
