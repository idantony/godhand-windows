/* R702 original first wave EMS2, appearance24 ->20FBB8. */
static int r702_arrival_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x702 || e->b.work != model->work ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->root.bytes != e->object.view.bytes || model->part_count != 32 ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x702) || e->request.object_kind != 0x21e ||
      e->request.dependency_kind != 0x20d || e->request.entry_number != 2 || e->request.appearance != 24 ||
      e->request.flags != 0x54000000u || e->request.dependency_flags || !e->resource.file_extent_known ||
      e->resource.file_extent != 5711488u || e->resource.file_extent > e->resource.size ||
      v->direct_request || !v->source_owner || v->part_index != -1 || v->requested_program != 17 ||
      v->info.program != 17 || v->variants || v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  if (h(p + 0x2fe) != 0x21e || w(p + 0x564) != 0x20d || h(p + 0x640) != 2 || p[0x1650] != 24 ||
      p[0x1651] != 2 || w(p + 0x1648) != 0x20d || w(p + 0x164c) ||
      (w(p + 0x1644) != e->request.flags && w(p + 0x1644) != (e->request.flags & 0xefff7fffu)))
    return 0;
  static const uint32_t parameters[11] = {0x21f000cu, 0x23cu,   0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u,
                                          0x70000u,   0x50005u, 0x300u,    0xffffu,   0};
  static const uint32_t pcm[4] = {0x5be0u, 16000, 0x5fcb80ffu, 0};
  if (w(d) != (17u << 16 | (uint16_t)v->info.bank) || memcmp(d + 4, parameters, 44) ||
      (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  if (!o || !m || v->request_key != &m->pending_sound || w(p + 0x2f4) != 0x10100u || p[0x17c3] ||
      h(p + 0x424) || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0x40a00000u) || m->flags ||
      m->blend_frames || m->motion.offset != w(r + 0xbcc) || m->sequence_offset != w(r + 0xbd0) ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank || o->bank != 1 ||
      o->source_program != 0xaa || o->program != 17 || o->source_flags || o->variations ||
      o->record_index > 1)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  return h(record) == (o->record_index ? 38 : 13) && h(record + 2) == 0xaa && !w(record + 4) &&
         !w(record + 8);
}
