/* R803 real EMS2 lends MD3/EM1C in EM44, still with the native SE1C bank.
 * Its original1544 SEQ publishes local6 at9 and local37 at22. */
static int r803_em1c_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x803 || e->b.work != model->work ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->root.bytes != e->object.view.bytes || model->part_count != 41 ||
      e->request.object_kind != 0x244 || e->request.dependency_kind != 0x21c ||
      e->request.entry_number != 2 || e->request.appearance != 35 || e->request.flags != 0x44080008u ||
      e->request.dependency_flags || !e->resource.file_extent_known ||
      e->resource.file_extent != 5387008u || e->resource.file_extent > e->resource.size ||
      v->direct_request || !v->source_owner || v->part_index != -1 || v->variants ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank ||
      (v->requested_program != 6 && v->requested_program != 37) || v->info.program != v->requested_program)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  if (h(p + 0x2fe) != 0x244 || w(p + 0x564) != 0x21c || h(p + 0x640) != 2 || p[0x1650] != 35 ||
      p[0x1651] != 2 || w(p + 0x1648) != 0x21c || w(p + 0x164c) || w(p + 0x1644) != e->request.flags)
    return 0;
  const unsigned which = v->requested_program == 37;
  static const uint32_t parameters[2][11] = {{0x22a0006u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u,
                                              0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu, 0x0u},
                                             {0x4210013u, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u,
                                              0x100ff00u, 0x10000u, 0x10005u, 0x300u, 0xffffu, 0x0u}};
  static const uint32_t samples[2][4] = {{0x8280u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                         {0x1e610u, 0x3e80u, 0x5fcb80ffu, 0x0u}};
  if (w(d) != ((unsigned)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(d + 4, parameters[which], 44) || (sample && memcmp(sample, samples[which], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  if (!o || !m || v->request_key != &m->pending_sound || w(p + 0x2f4) != 0x14b00u || p[0x17c3] > 1 ||
      h(p + 0x424) || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->flags != 2u * p[0x17c3] ||
      m->blend_frames != 10 || m->motion.offset != w(r + 0x1544) || m->sequence_offset != w(r + 0x1548) ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != v->requested_program || o->program != v->requested_program || o->source_flags ||
      o->variations || o->record_index != which)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  return h(record) == (which ? 22u : 9u) && h(record + 2) == (unsigned)v->requested_program &&
         !w(record + 4) && w(record + 8) == 1;
}
