/* R402 EMS0 uses real EM0A MD0 and normalized EM40 SES. The six
 * 21A654 C1s, grab and paired hold publish local4 or local6. */
static int r402_md0_strike_voice(const struct voice *v, const gh_sequence_sound_proof *o,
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
  if (w(p + 0x564) != 0x240 || h(p + 0x640) != e->request.entry_number || p[0x1650] ||
      p[0x1651] != e->request.entry_number ||
      w(p + 0x1644) != (bridge ? 0x44000000u : 0u) ||
      w(p + 0x1648) != 0x240 || w(p + 0x164c) || !e->b.banks ||
      gh_enemy_se_normalize_002cb3a8(e->b.banks, 0x240, &key) || key != 0x240)
    return 0;
  const int kick = v->requested_program == 6;
  if (kick ? (v->variants || v->info.program != 6)
           : (v->requested_program != 4 || v->variants != 1 || v->info.program < 4 || v->info.program > 5))
    return 0;
  if (o) {
    const gh_actor_motion *m = model->motion_owner;
    const gh_object_view *r = &e->resource;
    const int hold = w(p + 0x2f4) == 0x14d00u;
    if (!m || !m->bound || !m->complete || !m->sequence_valid || m->b.model != model ||
        m->b.resource != r->bytes || m->b.resource_bytes != r->file_extent || m->motion.bytes != r->bytes ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != (hold ? 0 : 10) || m->flags ||
        p[0x17c3] || (!hold && w(p+0x2f4)!=0x11500u&&w(p+0x2f4)!=0x14b00u) || v->request_key != &m->pending_sound || o->model != model ||
        o->resource != r->bytes || o->resource_bytes != r->file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_bank != 1 ||
        o->source_program != v->requested_program || o->source_flags || o->variations)
      return 0;
    static const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x50c};
    static const uint8_t frames[] = {14, 5, 7, 7, 14, 22, 6}, indices[] = {2, 2, 1, 3, 1, 2, 0};
    unsigned found = 0;
    if (hold) {
      const uint8_t *record = m->pending_sound.sequence_record;
      if (m->motion.offset != w(r->bytes + 0x518) || m->sequence_offset != w(r->bytes + 0x51c) ||
          o->record_index != (kick ? 2u : 1u) || h(record) != (kick ? 25u : 2u) ||
          h(record + 2) != (kick ? 6u : 4u) || w(record + 4) || w(record + 8) != 1u)
        return 0;
      found = 1;
    }
    for (unsigned i = 0; !hold && i < sizeof(rows) / sizeof(rows[0]); i++) {
      if((i==6)!=(p[0x2f5]==0x4b))continue;
      const uint8_t *row = r->bytes + rows[i];
      const int hot = m->sequence_offset == w(row + 8);
      if (m->motion.offset != w(row) || (m->sequence_offset != w(row + 4) && !hot) ||
          kick != (i == 1 || i == 3 || i == 4 || i==6) || o->record_index != indices[i])
        continue;
      const uint8_t *record = m->pending_sound.sequence_record;
      found = h(record) == frames[i] && h(record + 2) == (kick ? 6u : 4u) && !w(record + 4) &&
              w(record + 8) == (i == 0 && hot ? 0x8001u : 1u);
    }
    if (!found)
      return 0;
  } else if (!v->registered_finite_voice)
    return 0;
  const uint8_t *d = v->descriptor;
  const unsigned id = (unsigned)(v->info.program - 4);
  if (w(d) != (((4u + id) << 16) | (uint16_t)v->info.bank) || w(d + 4) != 0x022a0003u + id ||
      w(d + 8) != 0x250u || w(d + 12) != 0x200000u || w(d + 16) != (id == 1 ? 0x00690069u : 0x006e006eu) ||
      w(d + 20) != 0x005a0040u || w(d + 24) != 0x00c8ff38u || w(d + 28) != 0x60000u ||
      w(d + 32) != (id ? 0x10085u : 0x10185u) || w(d + 36) != 0x400u || w(d + 40) != 0xffffu || w(d + 44))
    return 0;
  static const uint32_t offsets[] = {0xb2d0, 0xbca0, 0xc720};
  return !sample || (w(sample) == offsets[id] && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                     !w(sample + 12));
}
