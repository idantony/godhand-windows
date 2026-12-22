/* Original240548 jump75: live dependency selects104/110C/15BC,
 * and the real EM42 SEQ publishes its frame18 local6 or local4. */
static int r607_jump75_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x607 || model != &e->initialize.model.model ||
      !gh_enemy_stage6_is_cem00_entry(&e->request, 0x607) || e->request.object_kind != 0x242 ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->root.bytes != e->object.view.bytes ||
      model->root.size < 0x1978 || !e->resource.file_extent_known || e->resource.file_extent != 4803968u ||
      e->resource.file_extent > e->resource.size || v->direct_request || !v->source_owner ||
      v->part_index != -1 || v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  unsigned txe = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &txe, &dep);
  if (w(p + 0x564) != dep || h(p + 0x640) != e->request.entry_number ||
      p[0x1651] != e->request.entry_number || p[0x1650] != e->request.appearance ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      (w(p + 0x1644) != e->request.flags && w(p + 0x1644) != (e->request.flags & 0xefff7fffu)))
    return 0;
  const unsigned kind = (dep == 0x201 || dep == 0x228) ? 0
                        : dep == 0x21a                 ? 1
                        : dep == 0x22c                 ? 2
                        : dep == 0x242                 ? 3
                        : dep == 0x24d                 ? 4
                        : dep == 0x243                 ? 5
                        : dep == 0x206                 ? 6
                                                       : 99;
  if (kind == 99)
    return 0;
  const unsigned base = (kind == 0 || kind == 3 || kind == 5) ? 6 : 4,
                 variants = (kind == 3 || kind == 5) ? 0 : 1, program = (unsigned)v->info.program;
  if (v->requested_program != (int16_t)base || v->variants != variants || program < base ||
      program > base + variants)
    return 0;
  if (!v->registered_finite_voice) {
    const gh_actor_motion *m = model->motion_owner;
    const unsigned row = base == 6 ? 0x104 : kind == 6 ? 0x15bc : 0x110c;
    if (!o || !m || v->request_key != &m->pending_sound ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 3 || m->flags ||
        p[0x17c3] || h(p + 0x424) || w(p + 0x2f4) != 0x17500u || o->model != model || o->resource != r ||
        o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
        o->source_bank != 1 || o->source_program != base || o->source_flags || o->variations ||
        o->record_index || m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4))
      return 0;
    const uint8_t *record = m->pending_sound.sequence_record;
    if (h(record) != 18 || h(record + 2) != base || w(record + 4) || w(record + 8) != 1)
      return 0;
  }
  static const uint8_t volume[7][2] = {{125, 115}, {127, 127}, {120, 120}, {127, 0},
                                       {125, 127}, {125, 0},   {127, 127}};
  static const uint32_t offsets[7][2] = {{0x9db0, 0xaba0}, {0x2240, 0x2a10}, {0x2150, 0x2800}, {0x3710, 0},
                                         {0x2510, 0x30d0}, {0x3630, 0},      {0x4250, 0x49e0}};
  const unsigned alt = program - base, level = volume[kind][alt];
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) ||
      w(d + 4) != (0x022a0000u | ((program - 1u) & 0xffffu)) || w(d + 8) != 0x250 ||
      w(d + 12) != 0x200000 || w(d + 16) != (level | (level << 16)) || w(d + 20) != 0x5a0040 ||
      w(d + 24) != 0xc8ff38 || w(d + 28) != 0x60000 ||
      w(d + 32) != (variants && !alt ? 0x10185u : 0x10085u) || w(d + 36) != 0x400 || w(d + 40) != 0xffff ||
      w(d + 44))
    return 0;
  return !sample || (w(sample) == offsets[kind][alt] && w(sample + 4) == 11025 &&
                     w(sample + 8) == 0x5fcb80ff && !w(sample + 12));
}
