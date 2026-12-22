/* Original23549C/2354E4 EM2C grab C1: canonical SE2C6 and4/5. */
static int r803_em2c_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x803 || e->b.work != model->work ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->root.bytes != e->object.view.bytes || model->part_count != 30 ||
      e->request.object_kind != 0x244 || e->request.dependency_kind != 0x21a ||
      e->request.entry_number != 1 || e->request.appearance != 35 || e->request.flags != 0x64080000u ||
      e->request.dependency_flags != 1 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5387008u || e->resource.file_extent > e->resource.size ||
      v->direct_request || !v->source_owner || v->part_index != -1 ||
      (v->requested_program != 4 && v->requested_program != 6) ||
      v->variants != (v->requested_program == 4 ? 1u : 0u) || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank ||
      (v->requested_program == 4 ? (v->info.program != 4 && v->info.program != 5) : v->info.program != 6))
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  if (h(p + 0x2fe) != 0x244 || w(p + 0x564) != 0x22c || h(p + 0x640) != 1 || p[0x1650] != 35 ||
      p[0x1651] != 1 || w(p + 0x1648) != 0x21a || w(p + 0x164c) != 1 || w(p + 0x1644) != e->request.flags)
    return 0;
  const unsigned which = v->info.program == 6 ? 2u : (unsigned)v->info.program - 4;
  static const uint32_t parameters[3][11] = {{0x22a0003u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u,
                                              0xc8ff38u, 0x60000u, 0x10185u, 0x400u, 0xffffu, 0x0u},
                                             {0x22a0004u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u,
                                              0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu, 0x0u},
                                             {0x2a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u,
                                              0x60000u, 0x10085u, 0x400u, 0xffffu, 0x0u}};
  static const uint32_t samples[3][4] = {{0x2150u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                         {0x2800u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                         {0x2fa0u, 0x2b11u, 0x5fcb80ffu, 0x0u}};
  if (w(d) != ((unsigned)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(d + 4, parameters[which], 44) || (sample && memcmp(sample, samples[which], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  if (!o || !m || v->request_key != &m->pending_sound || h(p + 0x2f4) != 0x4b00 || p[0x2f6] != 1 ||
      p[0x2f7] > 1 || p[0x17c3] != 1 || h(p + 0x424) ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->flags != 2u * p[0x17c3] ||
      m->blend_frames != 10 || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->bank != 1 || o->source_program != v->requested_program ||
      o->program != v->requested_program || o->source_flags || o->variations)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (h(record + 2) != (unsigned)v->requested_program || w(record + 4) || w(record + 8) != 1)
    return 0;
  const unsigned row = p[0x2f7] ? 0x1494 : 0x1460;
  for (unsigned hot = 0; hot < 2; hot++)
    if (m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4 + 4 * hot)) {
      if (v->requested_program == 6)
        return !o->record_index && h(record) == (p[0x2f7] ? 21 : 1);
      return o->record_index == (p[0x2f7] ? 1u : 2u) && h(record) == (p[0x2f7] ? 2 : 25);
    }
  return 0;
}
