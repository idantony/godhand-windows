/* R803 original EM44 MD0 21B8B0: exact365C/366C/3684 literal local calls. */
static int r803_em44_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x803 || e->b.work != model->work ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->root.bytes != e->object.view.bytes || e->initialize.model.occurrence ||
      e->request.object_kind != 0x244 || e->request.dependency_kind != 0x244 || e->request.entry_number ||
      e->request.appearance != 35 || e->request.flags != 0x44008000u || e->request.dependency_flags ||
      !e->resource.file_extent_known || e->resource.file_extent != 5387008u ||
      e->resource.file_extent > e->resource.size || v->direct_request || !v->source_owner ||
      v->part_index != -1 || (v->requested_program != 4 && v->requested_program != 6) ||
      v->variants != (v->requested_program == 4 ? 1u : 0u) || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank ||
      (v->requested_program == 4 ? (v->info.program != 4 && v->info.program != 5) : v->info.program != 6))
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  if (h(p + 0x2fe) != 0x244 || w(p + 0x564) != 0x244 || h(p + 0x640) || p[0x1650] != 35 || p[0x1651] ||
      w(p + 0x1648) != 0x244 || w(p + 0x164c) ||
      (w(p + 0x1644) != e->request.flags && w(p + 0x1644) != (e->request.flags & 0xefff7fffu)))
    return 0;
  const unsigned which = (unsigned)v->info.program - 4;
  static const uint32_t parameters[3][11] = {{0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u,
                                              0xc8ff38u, 0x60000u, 0x10185u, 0x400u, 0xffffu, 0},
                                             {0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u,
                                              0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu, 0},
                                             {0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u,
                                              0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu, 0}};
  static const uint32_t samples[3][4] = {
      {0x2640u, 11025, 0x5fcb80ffu, 0}, {0x2ea0u, 11025, 0x5fcb80ffu, 0}, {0x3780u, 11025, 0x5fcb80ffu, 0}};
  if (w(d) != ((unsigned)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(d + 4, parameters[which], 44) || (sample && memcmp(sample, samples[which], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  if (!o || !m || v->request_key != &m->pending_sound || w(p + 0x2f4) != 0x11500u || p[0x17c3] ||
      h(p + 0x424) || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->flags ||
      m->blend_frames != 10 || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->bank != 1 || o->source_program != v->requested_program ||
      o->program != v->requested_program || o->source_flags || o->variations)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (h(record + 2) != (unsigned)v->requested_program || w(record + 4) || w(record + 8) != 1)
    return 0;
  for (unsigned hot = 0; hot < 2; hot++)
    if (m->motion.offset == w(r + 0x366c) && m->sequence_offset == w(r + 0x3670 + 4 * hot))
      return v->requested_program == 6 && o->record_index == 11 && h(record) == 28;
  static const unsigned rows[] = {0x365c, 0x3684},
                        frames[2][5] = {{16, 29, 41, 57, 76}, {9, 25, 38, 52, 0}};
  for (unsigned i = 0; i < 2; i++)
    for (unsigned hot = 0; hot < 2; hot++)
      if (m->motion.offset == w(r + rows[i]) && m->sequence_offset == w(r + rows[i] + 4 + 4 * hot)) {
        const unsigned end = i ? 3u : 4u;
        return v->requested_program == 6
                   ? (o->record_index == end && h(record) == frames[i][end])
                   : (o->record_index < end && h(record) == frames[i][o->record_index]);
      }
  return 0;
}
