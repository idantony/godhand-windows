/*EM1D MD0's original shared6B/6C rows use the resolved EM2A bank. */
static int r701_em03_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const uint8_t *d = v->descriptor;
  const unsigned program = (unsigned)v->requested_program;
  const unsigned runtime = model && model->root.bytes ? w(model->root.bytes + 0x564) : 0;
  const unsigned family = runtime == 0x22a   ? 0u
                          : runtime == 0x203 ? 1u
                          : runtime == 0x216 ? 2u
                          : runtime == 0x24b ? 3u
                          : runtime == 0x225 ? 4u
                          : runtime == 0x24d ? 5u
                          : runtime == 0x224 ? 6u
                          : runtime == 0x226 ? 7u
                                             : 8u;
  const unsigned slot = program == 10   ? (family >= 3 ? 8u : 9u)
                        : program == 11 ? (family >= 3 ? 9u : 10u)
                        : program == 16 ? ((family == 6 || family == 7) ? UINT32_MAX
                                           : family == 3                ? 11u
                                                                        : 12u)
                                        : UINT32_MAX;
  const unsigned gain = family == 2                                   ? (program == 10   ? 120u
                                                                         : program == 11 ? 95u
                                                                                         : 125u)
                        : family == 3                                 ? (program == 10 ? 115u : 120u)
                        : (family == 5 || family == 6 || family == 7) ? 120u
                                                                      : 125u;
  if (family == 8 || slot == UINT32_MAX || !v->source_owner || v->part_index != -1 ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank ||
      v->info.program != v->requested_program || v->variants ||
      w(d) != ((program << 16) | (uint16_t)v->info.bank) ||
      w(d + 4) != ((family == 1 ? 0x022d0000u : 0x022b0000u) | slot) || w(d + 8) != 0x255u ||
      w(d + 12) != 0x200000u || w(d + 16) != gain * 0x10001u || w(d + 20) != 0x5a0040u ||
      w(d + 24) != 0x64ff38u || w(d + 28) != 0x30000u || w(d + 32) != 0x10085u || w(d + 36) != 0x400u ||
      w(d + 40) != 0xffffu || w(d + 44))
    return 0;
  static const unsigned samples[8][3] = {{0xfe60, 0x11d00, 0x18b70}, {0xfc20, 0x10be0, 0x12d20},
                                         {0xddd0, 0xf410, 0x11200},  {0xb950, 0xe5a0, 0x160d0},
                                         {0xb0c0, 0xd320, 0x11f60},  {0xb3d0, 0xd1a0, 0xfba0},
                                         {0xca40, 0xfa50, 0},        {0x10f60, 0x11d00, 0}};
  const unsigned offset = samples[family][program == 10 ? 0u : program == 11 ? 1u : 2u];
  if (sample &&
      (w(sample) != offset || w(sample + 4) != 11025u || w(sample + 8) != 0x5fcb80ffu || w(sample + 12)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x701 || e->b.work != model->work ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) || e->request.object_kind != 0x21d ||
      (e->request.dependency_kind != 0x203 && e->request.dependency_kind != 0x216 &&
       e->request.dependency_kind != 0x225 && e->request.dependency_kind != 0x224 &&
       e->request.dependency_kind != 0x226) ||
      e->request.dependency_flags > 1 || model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(model) ||
      e->initialize.model.occurrence != (e->request.dependency_kind == 0x203   ? 0u
                                         : e->request.dependency_kind == 0x216 ? 4u
                                         : e->request.dependency_kind == 0x225 ? 1u
                                         : e->request.dependency_kind == 0x226 ? 2u
                                                                               : 3u) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      e->resource.file_extent > e->resource.size || m->b.model != model ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  unsigned txe = 0;
  uint32_t expected = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(expected, e->request.dependency_flags, &txe, &expected);
  if (!p || model->root.bytes != e->object.view.bytes || runtime != expected ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      h(p + 0x640) != e->request.entry_number || p[0x1650] != e->request.appearance ||
      p[0x1651] != e->request.entry_number || p[0x17c3] || p[0x2f7] || p[0x2f6] != 1 ||
      (h(p + 0x2f4) != 0x6b00 && h(p + 0x2f4) != 0x6c00) || m->blend_frames != 10 || m->flags ||
      m->start_frame_bits || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  static const struct {
    unsigned row, index, frame, program;
  } records[] = {{0x3c4, 0, 2, 10},
                 {0x3cc, 0, 9, 11},
                 {0x3d4, 1, 17, 10},
                 {0x3dc, 0, 6, 11},
                 {0x3e4, 0, 7, 16},
                 {0x3ec, 0, 4, 10},
                 /*225/24D13F0 has local16/frame9.13E8 has only CORE-AA;
   *22418DC/18E4 have no SE sounds. Zero-program rows only prove
   *the real C1 for23C5F4/23D3E4's direct10/11 tail request. */
                 {0x13f0, 0, 9, 16},
                 {0x13e8, 0, 0, 0},
                 {0x18dc, 0, 0, 0},
                 {0x18e4, 0, 0, 0},
                 /*EM26 MD2: original F94/F9C publish local11 at14/37. */
                 {0xf94, 0, 14, 11},
                 {0xf9c, 7, 37, 11}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++) {
    const unsigned row = records[i].row;
    if ((family < 4 && row >= 0x400) || ((family == 4 || family == 5) && row != 0x13e8 && row != 0x13f0) ||
        (family == 6 && row != 0x18dc && row != 0x18e4) || (family == 7 && row != 0xf94 && row != 0xf9c))
      continue;
    if (h(p + 0x2f4) == 0x6b00 && row == 0x3e4)
      continue;
    if (m->motion.offset != w(r + records[i].row) || m->sequence_offset != w(r + records[i].row + 4))
      continue;
    if (!o) {
      const gh_enemy202_move *c = e->reaction_move;
      return v->direct_request && (program == 10 || program == 11) && c && c->runtime.entry == e &&
             c->runtime.motion == m && c->substate67_stage == 109 && v->request_key == &c->reaction_sound &&
             c->reaction_sound.model == model && c->reaction_sound.bank == 1 &&
             c->reaction_sound.program == (int16_t)program;
    }
    return !v->direct_request && v->request_key == &m->pending_sound && o->model == model &&
           o->resource == r && o->resource_bytes == e->resource.file_extent &&
           o->sequence_offset == m->sequence_offset && o->source_bank == 1 && o->bank == 1 &&
           o->source_program == program && o->program == (int16_t)program && !o->source_flags &&
           !o->variations && o->record_index == records[i].index && program == records[i].program &&
           w(m->pending_sound.sequence_record) == ((program << 16) | records[i].frame) &&
           !w(m->pending_sound.sequence_record + 4) && w(m->pending_sound.sequence_record + 8) == 1;
  }
  return 0;
}
/*R701 EM03/EM16 original234E24 grab:7CC,SEQ7D0/7D4.
 *Both authored SEQs share local6 at6 and AA at27/32. */
static int r701_family_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!model || !model->root.bytes || !v->source_owner || v->part_index != -1 || v->direct_request ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned runtime = w(model->root.bytes + 0x564);
  const unsigned family = runtime == 0x22a   ? 0u
                          : runtime == 0x203 ? 1u
                          : runtime == 0x216 ? 2u
                          : runtime == 0x24b ? 3u
                                             : 4u;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  if (family == 4 || !((base == 6 && selected >= 6 && selected <= (family < 2 ? 7u : 6u) &&
                        v->variants == (family < 2 ? 1u : 0u)) ||
                       (base == 17 && selected == 17 && !v->variants)))
    return 0;
  static const struct {
    unsigned family, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0, 6, UINT64_C(0xddd0df905c1362b2), {0x3890u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 7, UINT64_C(0x5051a652b45dde92), {0x45c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 17, UINT64_C(0xfc5ca9fd8fc7e6db), {0x5a00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 6, UINT64_C(0xf6fca9e769c12182), {0x5b60u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 7, UINT64_C(0xb58edb14dabc3f02), {0x7700u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 17, UINT64_C(0xfc5ca9fd8fc7e6db), {0x8bf0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 6, UINT64_C(0xf9843ef0a0b814d1), {0x23c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 17, UINT64_C(0xfc5ca9fd8fc7e6db), {0x4530u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {3, 6, UINT64_C(0xf9843ef0a0b814d1), {0x2ff0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {3, 17, UINT64_C(0xfc5ca9fd8fc7e6db), {0x3ec0u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  unsigned i = 0;
  for (; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].family == family && profiles[i].program == selected)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles) || hash != profiles[i].hash ||
      w(v->descriptor) != ((selected << 16) | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes;
  if (!e || !m || !model->work || model->work->room != 0x701 || e->b.work != model->work ||
      e->request.object_kind != 0x21d || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) ||
      (e->request.dependency_kind != 0x203 && e->request.dependency_kind != 0x216) ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->initialize.model.occurrence != (e->request.dependency_kind == 0x203 ? 0u : 4u) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      e->resource.file_extent > e->resource.size || m->b.model != model ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || p != e->object.view.bytes || w(p + 0x2f4) != 0x14b00u || p[0x17c3] ||
      m->start_frame_bits || m->flags || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      m->motion.offset != w(e->resource.bytes + 0x7cc) ||
      (m->sequence_offset != w(e->resource.bytes + 0x7d0) &&
       m->sequence_offset != w(e->resource.bytes + 0x7d4)) ||
      !o || v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations)
    return 0;
  unsigned txe = 0;
  uint32_t expected = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(expected, e->request.dependency_flags, &txe, &expected);
  if (runtime != expected)
    return 0;
  const uint8_t *r = m->pending_sound.sequence_record;
  return !w(r + 4) &&
         ((base == 6 && o->source_bank == 1 && o->source_program == 6 && o->bank == 1 && o->program == 6 &&
           !o->record_index && w(r) == 0x00060006u && w(r + 8) == 1) ||
          (base == 17 && !o->source_bank && o->source_program == 0xaa && o->bank == 1 && o->program == 17 &&
           ((o->record_index == 2 && h(r) == 27) || (o->record_index == 3 && h(r) == 32)) &&
           h(r + 2) == 0xaa && !w(r + 8)));
}
/* Original EM1D SEQ420 record4/frame50 resolves EM2A local40.
 * The actual bank number is assigned by SeBank, not fixed to bank1. */
static int r701_arrival_local40(const struct voice *v, const gh_sequence_sound_proof *origin,
                                const uint8_t *sample)
{
  const uint8_t *d = v->descriptor;
  const gh_actor_model *model = v->model;
  if (!model || v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->requested_program != 40 || v->info.program != 40 ||
      v->variants || w(d) != ((40u << 16) | (uint16_t)v->info.bank) || w(d + 4) != 0x00280011u ||
      w(d + 8) != 0x250u || w(d + 12) != 0x200000u || w(d + 16) != 0x7f007fu || w(d + 20) != 0x5a0040u ||
      w(d + 24) != 0xc8ff38u || w(d + 28) != 0x30000u || w(d + 32) != 0x10085u || w(d + 36) != 0x401u ||
      w(d + 40) != 0xffffu || w(d + 44) ||
      (sample &&
       (w(sample) != 0x3890u || w(sample + 4) != 11025u || w(sample + 8) != 0x5fcb80ffu || w(sample + 12))))
    return 0;
  /* finite_voice_owner and its captured source epoch remain active on update. */
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  if (!e || !m || !model->work || model->work->room != 0x701 ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) || e->request.object_kind != 0x21d ||
      e->request.dependency_kind != 0x203 || e->request.appearance != 2 || e->request.entry_number != 1 ||
      !gh_enemy_entry_model_has_registered_resource(model) || w(model->root.bytes + 0x564) != 0x22a ||
      w(model->root.bytes + 0x2f4) != 0x17100u || model->root.bytes[0x17c3] ||
      v->request_key != &m->pending_sound || !origin || origin->model != model ||
      origin->source_bank != 1 || origin->bank != 1 || origin->source_program != 40 ||
      origin->program != 40 || origin->source_flags || origin->variations || origin->record_index != 4 ||
      origin->resource != e->resource.bytes || origin->resource_bytes != e->resource.file_extent ||
      origin->sequence_offset != m->sequence_offset || e->resource.file_extent < 0x424 ||
      m->motion.offset != w(e->resource.bytes + 0x41c) ||
      m->sequence_offset != w(e->resource.bytes + 0x420) || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags || !m->bound || !m->complete || !m->sequence_valid)
    return 0;
  const gh_actor_motion_invocation *call = &m->original_call;
  if (!call->complete || call->model != model || call->work != e->b.work ||
      call->resource != e->resource.bytes || call->resource_bytes != e->resource.file_extent ||
      call->motion_offset != m->motion.offset || call->candidate_offset != m->sequence_offset ||
      call->start_frame_bits || call->blend_frames != 10 || call->flags || !call->release_previous)
    return 0;
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) && actual.record_index == 4 &&
         h(m->pending_sound.sequence_record) == 50 && actual.source_bank == 1 &&
         actual.source_program == 40 && !actual.source_flags && !actual.variations && actual.bank == 1 &&
         actual.program == 40;
}
