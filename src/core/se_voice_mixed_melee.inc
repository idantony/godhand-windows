/* Original21A538 R603 EM70 five fixed-model owners and R506 EM13 MD2.
 * C1 and literal local SEQ records authenticate birth; SES fingerprints
 * preserve authored duplicate windows, variants and each sample's rate. */
static int mixed_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || e->b.work != model->work ||
      !gh_enemy_entry_model_has_registered_resource(model) || model != &e->initialize.model.model ||
      model->root.bytes != e->object.view.bytes || !e->resource.file_extent_known ||
      e->resource.file_extent > e->resource.size || v->direct_request || v->part_index != -1 ||
      !v->source_owner || v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  const unsigned dep = w(p + 0x564), stamp = e->request.entry_number, room = model->work->room;
  unsigned family = 99;
  if (room == 0x603 && e->request.object_kind == 0x270 && stamp < 5 && model->part_count == 37 &&
      e->resource.file_extent == 5085312u) {
    static const unsigned exchange[] = {0, 0, 1, 2, 4};
    unsigned occurrence = 0;
    uint32_t expected = e->request.dependency_kind;
    gh_enemy_texture_exchange_selection_002082c0(expected, e->request.dependency_flags, &occurrence,
                                                 &expected);
    if (e->request.dependency_kind != (stamp ? 0x270u : 0x274u) ||
        e->request.dependency_flags != exchange[stamp] || expected != dep || dep < 0x270 || dep > 0x274 ||
        e->request.flags || e->request.appearance)
      return 0;
    family = dep == 0x274 ? 1 : 0;
  } else if (room == 0x506 && e->request.object_kind == 0x213 &&
             model->part_count == (dep == 0x217 ? 30u : 29u) && e->resource.file_extent == 4078464u) {
    const int placed = stamp == 0 ? (e->request.dependency_kind == 0x217 && !e->request.appearance)
                       : (stamp == 2 || stamp == 3) ? (e->request.dependency_kind == 0x213 &&
                                                       e->request.appearance == (stamp == 2 ? 31u : 0u))
                                                    : 0;
    if (!placed || e->request.flags != 0x440a0000u || e->request.dependency_flags ||
        dep != e->request.dependency_kind)
      return 0;
    family = dep == 0x217 ? 3 : 2;
  } else
    return 0;
  if (h(p + 0x2fe) != e->request.object_kind || h(p + 0x640) != stamp ||
      p[0x1650] != e->request.appearance || p[0x1651] != stamp ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      (w(p + 0x1644) != e->request.flags && w(p + 0x1644) != (e->request.flags & 0xefff7fffu)))
    return 0;
  const unsigned base = (unsigned)v->requested_program, program = (unsigned)v->info.program;
  const unsigned variants = base == 4 ? (family < 2 ? 2u : 1u) : 0u;
  if ((family >= 2 && base != 4) || (family < 2 && base != 4 && base != 6 && base != 36 && base != 37) ||
      v->variants != variants || program < base || program > base + variants)
    return 0;
  const unsigned index = program <= 6 ? program - 4 : program == 36 ? 3 : 4;
  static const uint64_t fingerprints[4][5] = {
      {UINT64_C(0x1E5D3101B592B028), UINT64_C(0x94A4610390CFFC77), UINT64_C(0x546343D658ED7A14),
       UINT64_C(0xF096E14D234B4770), UINT64_C(0x61410024B9064EC8)},
      {UINT64_C(0x1E5D3101B592B028), UINT64_C(0x94A4610390CFFC77), UINT64_C(0xD25D6F9C12C8C94C),
       UINT64_C(0x431AA640290F92C3), UINT64_C(0x8763A54095513806)},
      {UINT64_C(0xDC4E393298DF8A67), UINT64_C(0x1D21F731CFD191A1), UINT64_C(0xB58EDB14DABC3F02),
       UINT64_C(0xFC5CA9FD8FC7E6DB), UINT64_C(0x2AFD979A2FBB940D)},
      {UINT64_C(0xDC4E393298DF8A67), UINT64_C(0x1D21F731CFD191A1), UINT64_C(0xB58EDB14DABC3F02),
       UINT64_C(0xFC5CA9FD8FC7E6DB), UINT64_C(0x2B10B68E89103FF7)}};
  static const uint32_t samples[4][5][4] = {{{0xb770u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0xbb70u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0xc6d0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x30840u, 0x3e80u, 0x5fcb80ffu, 0x0u},
                                             {0x320e0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
                                            {{0x98d0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x9cc0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0xa130u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x1c080u, 0x3e80u, 0x5fcb80ffu, 0x0u},
                                             {0x1d920u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
                                            {{0x7130u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x78b0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x8150u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0xa2c0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x28be0u, 0x4650u, 0x5fcb80ffu, 0x0u}},
                                            {{0x14ea0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x15ec0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x169c0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x196d0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0xb760u, 0x4650u, 0x5fcb80ffu, 0x0u}}};
  uint64_t fingerprint = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    fingerprint = (fingerprint ^ d[j]) * UINT64_C(0x100000001b3);
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) || fingerprint != fingerprints[family][index] ||
      (sample && memcmp(sample, samples[family][index], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  if (!o || !m || w(p + 0x2f4) != 0x11500u || p[0x17c3] || h(p + 0x424) ||
      v->request_key != &m->pending_sound || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) ||
      m->blend_frames != 10 || m->flags || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->source_program != base || o->source_flags || o->variations ||
      o->bank != 1 || o->program != (int16_t)base)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (h(record + 2) != base || w(record + 4) || w(record + 8) != 1)
    return 0;
  const unsigned rows[2] = {family < 2 ? 0xdb0u : 0x2f60u, 0x2218};
  for (unsigned row_index = 0; row_index < (family < 2 ? 2u : 1u); row_index++)
    for (unsigned hot = 0; hot < 2; hot++) {
      const unsigned row = rows[row_index];
      if (m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4 + 4 * hot))
        continue;
      if (family >= 2)
        return base == 4 && !o->record_index && h(record) == 7;
      if (!row_index)
        return base == 6 && !o->record_index && h(record) == 5;
      if (base == 4)
        return !o->record_index && h(record) == 28;
      if (base == 36)
        return o->record_index == 2 && h(record) == 10;
      if (base == 37)
        return o->record_index == 3 && h(record) == (hot ? 28u : 29u);
    }
  return 0;
}
