/* EM48 program zero and its single alternate share a pitch range. */
static int r400_square_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                             const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (origin || !e || !m->work || m->work->room != 0x400 || e->request.object_kind != 0x210 ||
      e->request.entry_number || e->request.dependency_kind != 0x248 ||
      e->initialize.model.occurrence != 1 || m != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(m) || !v->direct_request || !v->source_owner ||
      v->part_index != -1 || v->variants != 1 || v->requested_program || v->requested_bank <= 0 ||
      v->requested_bank != v->info.bank ||
      (!v->registered_finite_voice &&
       !gh_enemy_r400_square_sound_request(m, (const gh_motion_sound_request *)v->request_key)))
    return 0;
  const unsigned selected = (uint16_t)v->info.program;
  const uint8_t *p = v->descriptor;
  static const uint32_t offsets[] = {0x4590, 0x4f40};
  if (selected >= 2 || w(p) != ((selected << 16) | (uint16_t)v->info.bank) ||
      w(p + 4) != 0x02280000u + selected || w(p + 8) != 0x255 || w(p + 12) != 0x00200000u ||
      w(p + 16) != 0x007f007fu || w(p + 20) != 0x005a0040u || w(p + 24) != 0x00c8ff38u ||
      w(p + 28) != 0x10000 || w(p + 32) != (selected ? 0x10045u : 0x10145u) || w(p + 36) != 0x400u ||
      w(p + 40) != 0xffffu || w(p + 44))
    return 0;
  return !sample || (w(sample) == offsets[selected] && w(sample + 4) == 11025u &&
                     w(sample + 8) == 0x5fcb80ffu && !w(sample + 12));
}

/* EM48 strikes and both grab distances share local 4. The near grab
 * places another cue between local 6 and local 4, the far grab does not. */
static int r400_strike_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                             const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x400 || m != &e->initialize.model.model ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x400) || e->request.object_kind != 0x210 ||
      e->initialize.model.occurrence != 1 || !gh_enemy_entry_model_has_registered_resource(m) ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x186c || v->direct_request ||
      !v->source_owner || v->part_index != -1 || v->requested_bank <= 0 ||
      v->requested_bank != v->info.bank)
    return 0;
  const int grab = v->requested_program == 6;
  if (grab ? (v->variants || v->info.program != 6)
           : (v->requested_program != 4 || v->variants != 1 || v->info.program < 4 || v->info.program > 5))
    return 0;
  const uint8_t *p = m->root.bytes;
  int32_t key = 0;
  unsigned model;
  if (!gh_enemy_r400_em10_model(&e->request, w(p + 0x564), &model) ||
      model != e->initialize.model.occurrence || !e->b.banks ||
      gh_enemy_se_normalize_002cb3a8(e->b.banks, (int32_t)w(p + 0x564), &key) || key != 0x248 ||
      h(p + 0x640) != e->request.entry_number || p[0x1650] || p[0x1651] != e->request.entry_number ||
      w(p + 0x1644) != e->request.flags || w(p + 0x1648) != e->request.dependency_kind ||
      w(p + 0x164c) != e->request.dependency_flags)
    return 0;
  if (origin) {
    const gh_actor_motion *c = m->motion_owner;
    const gh_object_view *r = &e->resource;
    if (!c || !c->bound || !c->complete || !c->sequence_valid || c->b.model != m ||
        c->b.resource != r->bytes || c->b.resource_bytes != r->file_extent || r->file_extent < 0x1170 ||
        c->motion.bytes != r->bytes || p[0x17c3] > 1 ||
        c->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, c, 2, 1, 0) ||
        v->request_key != &c->pending_sound || origin->model != m || origin->resource != r->bytes ||
        origin->sequence_offset != c->sequence_offset || origin->source_bank != 1 ||
        origin->source_program != v->requested_program || origin->source_flags || origin->variations ||
        origin->record_index > 2)
      return 0;
    const unsigned rows[] = {0x1134, 0x114c, 0x1158, 0x1164, 0x1460, 0x1494};
    const uint8_t frames[] = {10, 12, 6, 14, 25, 2};
    unsigned frame = 0;
    for (unsigned i = 0; i < 6; i++) {
      size_t row = rows[i];
      /* 2326A0 reuses just 1134 and 1158 from the normal melee set. */
      const int wide = w(p + 0x2f4) == 0x14500u && (row == 0x1134 || row == 0x1158);
      if (r->file_extent < row + 12 || (!wide && w(p + 0x2f4) != (i < 4    ? 0x11500u
                                                                  : i == 4 ? 0x14b00u
                                                                           : 0x1014b00u)))
        continue;
      if (c->motion.offset != w(r->bytes + row) ||
          (c->sequence_offset != w(r->bytes + row + 4) && c->sequence_offset != w(r->bytes + row + 8)))
        continue;
      if (grab)
        frame = i >= 4 && !origin->record_index ? (i == 4 ? 1 : 21) : 0;
      else if (i >= 4)
        frame = origin->record_index == (i == 4 ? 2u : 1u) ? frames[i] : 0;
      else
        frame = !origin->record_index ? frames[i] : i == 3 && origin->record_index == 1 ? 30 : 0;
    }
    if (!frame || memcmp(c->pending_sound.sequence_record,
                         (const uint8_t[]){(uint8_t)frame, 0, (uint8_t)v->requested_program, 0, 0, 0, 0, 0,
                                           1, 0, 0, 0},
                         12))
      return 0;
  } else if (!v->registered_finite_voice)
    return 0;
  const uint8_t *desc = v->descriptor;
  const unsigned id = v->info.program - 4;
  static const uint32_t offsets[] = {0x2560, 0x3070, 0x38c0};
  if (w(desc) != (((4u + id) << 16) | (uint16_t)v->info.bank) || w(desc + 4) != 0x022a0003u + id ||
      w(desc + 8) != 0x250 || w(desc + 12) != 0x00200000u || w(desc + 16) != 0x007f007fu ||
      w(desc + 20) != 0x005a0040u || w(desc + 24) != 0x00c8ff38u || w(desc + 28) != 0x60000u ||
      w(desc + 32) != (id ? 0x10085u : 0x10185u) || w(desc + 36) != 0x400u || w(desc + 40) != 0xffffu ||
      w(desc + 44))
    return 0;
  return !sample || (w(sample) == offsets[id] && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                     !w(sample + 12));
}
