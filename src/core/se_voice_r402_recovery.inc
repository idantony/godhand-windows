/* Original23B9EC/23C6A4 MD0 recovery SEQs, real normalized EM40 SES. */
static int r402_md0_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                   const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const int bridge = gh_r408_bridge_short_lender(model);
  if (!e || !model->work || model != &e->initialize.model.model ||
      (!bridge && (model->work->room != 0x402 || !gh_enemy_stage4_is_cem00_entry(&e->request, 0x402) ||
                   e->request.entry_number || e->request.flags)) ||
      e->request.object_kind != 0x20a || e->request.dependency_kind != 0x240 || e->request.appearance ||
      e->request.dependency_flags || e->initialize.model.occurrence ||
      !gh_enemy_entry_model_has_registered_resource(model) || !e->resource.file_extent_known ||
      e->resource.file_extent != 4351616u || e->resource.file_extent > e->resource.size ||
      model->root.bytes != e->object.view.bytes || model->root.size < 0x186c || v->direct_request ||
      !v->source_owner || v->part_index != -1 || v->requested_bank <= 0 ||
      v->requested_bank != v->info.bank)
    return 0;
  const uint8_t *p = model->root.bytes;
  int32_t key = 0;
  if(w(p+0x564)!=0x240||h(p+0x640)!=e->request.entry_number||p[0x1650]||
     p[0x1651]!=e->request.entry_number||w(p+0x1644)!=(bridge?0x44000000u:0u)||
      w(p + 0x1648) != 0x240 || w(p + 0x164c) || !e->b.banks ||
      gh_enemy_se_normalize_002cb3a8(e->b.banks, 0x240, &key) || key != 0x240)
    return 0;
  const unsigned program = (unsigned)v->requested_program;
  if (v->variants || v->info.program != v->requested_program ||
      (program != 10 && program != 11 && program != 16))
    return 0;
  if (o) {
    const gh_actor_motion *m = model->motion_owner;
    const gh_object_view *r = &e->resource;
    if (!m || !m->bound || !m->complete || !m->sequence_valid || m->b.model != model ||
        m->b.resource != r->bytes || m->b.resource_bytes != r->file_extent || m->motion.bytes != r->bytes ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 10 || m->flags ||
        p[0x17c3] || (w(p + 0x2f4) != 0x16c00u && w(p+0x2f4)!=0x16b00u) || v->request_key != &m->pending_sound || o->model != model ||
        o->resource != r->bytes || o->resource_bytes != r->file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->source_program != program ||
        o->source_flags || o->variations)
      return 0;
    static const unsigned rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
    static const uint8_t programs[] = {10, 11, 10, 11, 16, 10}, frames[] = {2, 9, 17, 6, 7, 4},
                         indices[] = {0, 0, 1, 0, 0, 0};
    unsigned found = 0;
    for (unsigned i = 0; i < 6; i++) {
      if(w(p+0x2f4)==0x16b00u && rows[i]==0x3e4) continue;
      const uint8_t *row = r->bytes + rows[i];
      if (m->motion.offset != w(row) || m->sequence_offset != w(row + 4) || program != programs[i] ||
          o->record_index != indices[i])
        continue;
      const uint8_t *record = m->pending_sound.sequence_record;
      found = h(record) == frames[i] && h(record + 2) == program && !w(record + 4) && w(record + 8) == 1;
    }
    if (!found)
      return 0;
  } else if (!v->registered_finite_voice)
    return 0;
  const unsigned id = program == 10 ? 0 : program == 11 ? 1 : 2;
  const uint8_t *d = v->descriptor;
  static const uint32_t samples[] = {8, 9, 11}, volume[] = {0x00780078, 0x007b007b, 0x007d007d},
                        offset[] = {0x187f0, 0x19c90, 0};
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) || w(d + 4) != (0x022b0000u | samples[id]) ||
      w(d + 8) != 0x255 || w(d + 12) != 0x200000 || w(d + 16) != volume[id] || w(d + 20) != 0x005a0040 ||
      w(d + 24) != 0x0064ff38 || w(d + 28) != 0x30000 || w(d + 32) != 0x10085 || w(d + 36) != 0x400 ||
      w(d + 40) != 0xffff || w(d + 44))
    return 0;
  return !sample || (w(sample) == offset[id] && w(sample + 4) == 11025 && w(sample + 8) == 0x5fcb80ff &&
                     !w(sample + 12));
}
