/* Original246A5C retained C1: EM03/EM16 row504 local4@78,
 * EM0A rowC54 local4@63. Only first issuance needs this live C1. */
static int r500_1a_throw_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const uint8_t *p = model ? model->root.bytes : NULL;
  if (!e || !m || !p || !model->work || model->work->room != 0x500 || !v->source_owner ||
      v->direct_request || v->part_index != -1 || !gh_enemy_stage5_is_cem00_entry(&e->request, 0x500) ||
      e->request.appearance != 0x1a || h(p + 0x2fe) != 0x20e ||
      !gh_enemy_entry_model_has_registered_resource(model) || !e->resource.file_extent_known ||
      e->resource.file_extent > e->resource.size || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != 4921664u || v->requested_bank <= 0 || v->requested_bank != v->info.bank ||
      v->requested_program != 4 || v->variants != 1 || (v->info.program != 4 && v->info.program != 5))
    return 0;
  const uint32_t dep = w(p + 0x564);
  int32_t bank = -1;
  if ((dep != 0x203 && dep != 0x24b && dep != 0x20a) ||
      gh_enemy_se_resolve_002cb418(e->b.banks, dep, &bank) || bank != v->info.bank)
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 4921664u ||
        !finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&now, &v->finite_source))
      return 0;
  } else {
    const size_t row = dep == 0x20a ? 0xc54 : 0x504;
    const unsigned frames = dep == 0x20a ? 111 : 105;
    const uint32_t literal[3] = {dep == 0x20a ? 0x0004003fu : 0x0004004eu, 0, 1};
    if (h(p + 0x2f4) != 0x9000 || p[0x2f6] != 3 || p[0x2f7] || p[0x17c3] > 1 || !m->bound || !m->complete ||
        !m->sequence_valid || m->motion.frames != frames ||
        m->motion.offset != w(e->resource.bytes + row) ||
        m->sequence_offset != w(e->resource.bytes + row + 4) || m->start_frame_bits ||
        m->blend_frames != 10 || m->flags != 2u * p[0x17c3] ||
        !gh_actor_motion_matches_enemy_call(e, m, 2, 0, 0) || !o || o->model != model ||
        o->resource != e->resource.bytes || o->resource_bytes != 4921664u ||
        o->sequence_offset != m->sequence_offset || v->request_key != &m->pending_sound ||
        o->source_bank != 1 || o->bank != 1 || o->source_program != 4 || o->program != 4 ||
        o->source_flags || o->variations || o->record_index != 1 ||
        !literal_pending_sound_row_at(m, 0x20, 2, 1, literal))
      return 0;
  }
  static const uint32_t profiles[][18] = {
      {0x203u, 0x4u, 0x40000u, 0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u,
       0x10185u, 0x400u, 0xffffu, 0x0u, 0x4a20u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x203u, 0x5u, 0x50000u, 0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u,
       0x10085u, 0x400u, 0xffffu, 0x0u, 0x5280u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x24bu, 0x4u, 0x40000u, 0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u,
       0x10185u, 0x400u, 0xffffu, 0x0u, 0x15e0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x24bu, 0x5u, 0x50000u, 0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u,
       0x10085u, 0x400u, 0xffffu, 0x0u, 0x1bf0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x20au, 0x4u, 0x40000u, 0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0x0u, 0x60000u,
       0x10185u, 0x400u, 0xffffu, 0x0u, 0x9c80u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x20au, 0x5u, 0x50000u, 0x22a0004u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0x0u, 0x60000u,
       0x10085u, 0x400u, 0xffffu, 0x0u, 0xae40u, 0x2b11u, 0x5fcb80ffu, 0x0u},
  };
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
    const uint32_t *x = profiles[i];
    if (dep != x[0] || (unsigned)v->info.program != x[1])
      continue;
    uint32_t d[12];
    memcpy(d, x + 2, 48);
    d[0] = (d[0] & 0xffff0000u) | (uint16_t)v->info.bank;
    return !memcmp(v->descriptor, d, 48) && (!sample || !memcmp(sample, x + 14, 16));
  }
  return 0;
}
