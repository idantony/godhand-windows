/*247218: EM4F boss1F70, escorts1F78. Own ISO SES+PCM only.
 * CORE-AA remains in the existing surface normalizer; EM0C maps it to
 * local17. No replacement command/callback or artificial timing. */
static int r805_entry_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  /* EM0D and EM4F can share SES parameters but not the PCM address. */
  if (!v || !v->model || !v->model->work || v->model->work->room != 0x805 || !v->model->enemy_entry ||
      v->model->enemy_entry->request.object_kind != 0x24f ||
      !gh_enemy_stage8_is_cem00_entry(&v->model->enemy_entry->request, 0x805) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  static const struct {
    unsigned bank, program;
    uint32_t descriptor[11], sample[4];
  } sounds[] = {
      {1,
       17,
       {0x223000au, 0x23cu, 0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u, 0x50005u, 0x300u, 0xffffu,
        0x0u},
       {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0,
       131,
       {0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       141,
       {0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u, 0xffffu,
        0x0u},
       {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       0x29,
       {0x020b001eu, 0x46u, 0x100000u, 0x500050u, 0x5a0040u, 0x800080u, 0x10000u, 5u, 0x300u, 0xffffu, 0u},
       {0x95340u, 0x3e80u, 0x5fc080ffu, 0u}},
      {0,
       0x87,
       {0x020b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0u, 4u, 0x301u, 0xffffu, 0u},
       {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0u}},
      {1,
       0,
       {0x02280000u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0u, 0x10000u, 0x10145u, 0x400u, 0xffffu, 0u},
       {0xce80u, 0x2b11u, 0x5fcb80ffu, 0u}},
      {1,
       1,
       {0x02280001u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0u, 0x10000u, 0x10045u, 0x400u, 0xffffu, 0u},
       {0xdaa0u, 0x2b11u, 0x5fcb80ffu, 0u}}};
  const unsigned pr = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const unsigned variants = (pr==4||(pr==0&&v->requested_bank>0)) ? 1u : 0u;
  if (v->variants != variants || selected < pr || selected > pr + variants)
    return 0;
  const unsigned bank = v->requested_bank > 0;
  if (bank && selected >= 4 && selected <= 6) {
    const unsigned dep = v->model->enemy_entry->request.dependency_kind;
    if ((dep != 0x24f && dep != 0x20c) || !r805_combat_sample(v, sample, dep == 0x20c, selected))
      return 0;
  } else {
    unsigned ix;
    for (ix = 0; ix < sizeof(sounds) / sizeof(sounds[0]); ++ix)
      if (sounds[ix].bank == bank && sounds[ix].program == selected)
        break;
    if (ix == sizeof(sounds) / sizeof(sounds[0]) ||
        w(v->descriptor) != (selected << 16 | (uint16_t)v->requested_bank) ||
        memcmp(v->descriptor + 4, sounds[ix].descriptor, 44) ||
        (sample && memcmp(sample, sounds[ix].sample, 16)))
      return 0;
  }
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !model->work || model->work->room != 0x805 || e->b.work != model->work ||
      !gh_enemy_stage8_is_cem00_entry(&e->request, 0x805) || e->request.object_kind != 0x24f ||
      (e->request.appearance != 34 && e->request.appearance != 0) || e->request.dependency_flags ||
      (e->request.dependency_kind != 0x24f && e->request.dependency_kind != 0x20c) ||
      model != &e->initialize.model.model || model->root.bytes != e->object.view.bytes ||
      model->root.size < 0x1978 || !gh_enemy_entry_model_has_registered_resource(model) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5173952u ||
      e->resource.file_extent > e->resource.size || m->b.model != model || m->b.work != model->work ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_pools || m->b.borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  /*Own locomotion after247218. Keep the common registered actor,
   *literal SES/PCM and retained finite epoch; certify each issuing SEQ.
   *1EAC is silent.1EB4 is the idle turn,1EBC home walk,1EC4 chase,
   *and1ED0/1ED8 the two original435D60 side steps. */
  if ((w(p + 0x2f4) & 65535u) != 0x9400u) {
    const unsigned state = h(p + 0x2f4), phase = p[0x2f6], dep = e->request.dependency_kind;
    if (w(p + 0x564) != dep || h(p + 0x2fe) != 0x24f || w(p + 0x1648) != dep || w(p + 0x164c) ||
        h(p + 0x640) != e->request.entry_number || p[0x1650] != e->request.appearance ||
        p[0x1651] != e->request.entry_number || p[0x17c3] > 1 || m->start_frame_bits ||
        m->blend_frames != (state==0x4c00?(phase<2?0u:3u):state==0x800?5u:10u) || m->flags != 2u * p[0x17c3] ||
        !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || !o || v->request_key != &m->pending_sound ||
        o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
        o->program != v->requested_program)
      return 0;
    static const struct {
      unsigned row, state, phase, count;
      uint8_t frames[7];
    } clips[] = {{0x1eb4, 0, 3, 4, {9, 20, 33, 44}},
                 {0x1ebc, 0x500, 1, 4, {5, 17, 20, 10}},
                 {0x1ec4, 0x600, 1, 4, {7, 14, 21, 27}},
                 {0x1ed0, 0x900, 1, 4, {11, 17, 24, 28}},
                 {0x1ed8, 0x900, 1, 4, {11, 17, 23, 26}},
                 {0x1f98, 0x6b00, 1, 4, {14, 22, 32, 34}},
                 {0x1fa0, 0x6c00, 1, 3, {8, 30, 31}},
                 {0x85c, 0x800, 1, 3, {16, 26, 8}},
                 {0x864, 0x800, 1, 3, {15, 24, 6}},
                 {0x1eb4, 0x500, 1, 4, {9, 20, 33, 44}},
                 {0xc5c, 0x4b00, 1, 7, {20, 32, 23, 40, 50, 75, 88}},
                 {0x1ebc, 0x700, 1, 4, {5, 17, 20, 10}},
                 {0xc68, 0x4c00, 1, 2, {16, 16}},
                 {0xc70, 0x4c00, 3, 2, {12, 18}},
                 {0xc78, 0x4c00, 5, 5, {5, 14, 22, 32, 38}}};
    unsigned k;
    for (k = 0; k < sizeof(clips) / sizeof(clips[0]); k++)
      if ((state == clips[k].state || ((state == 0x6b00 || state == 0x6c00) &&
                                       (clips[k].state == 0x6b00 || clips[k].state == 0x6c00))) &&
          phase == clips[k].phase && m->motion.offset == w(r + clips[k].row) &&
          (m->sequence_offset == w(r + clips[k].row + 4) ||
           (clips[k].row == 0xc5c && m->sequence_offset == w(r + 0xc64))))
        break;
    if (k == sizeof(clips) / sizeof(clips[0]) || o->record_index >= clips[k].count)
      return 0;
    if (state == 0x900) {
      if (p[0x2f7] > 2)
        return 0;
      if (p[0x2f7] < 2 && clips[k].row != 0x1ed0u + 8u * (p[0x2f7] ^ p[0x17c3]))
        return 0;
    } else if(state==0x6b00||state==0x6c00||state==0x800||state==0x4b00||state==0x700) {
      if(p[0x2f7]>1)return 0;
    } else if (p[0x2f7])
      return 0;
    gh_sequence_sound_proof actual;
    const uint8_t *record = m->pending_sound.sequence_record;
    const int recovery = state == 0x6b00 || state == 0x6c00;
    const int grab = state == 0x4b00;
    const int hold = state == 0x4c00;
    const int local6 =
        (recovery && o->record_index == clips[k].count - 1) || ((grab || hold) && !o->record_index);
    const unsigned core = local6           ? (hold ? (phase == 5 ? 0u : 4u) : 6u)
                          : hold           ? (phase == 1   ? 0x29u
                                              : phase == 3 ? 0x87u
                                                           : 0xaau)
                          : grab           ? (o->record_index == 1 ? 0x8du : 0xaau)
                          : recovery       ? 0x8du
                          : state == 0x800 ? (o->record_index == 2 ? 0x8du : 0xaau)
                          : clips[k].row == 0x1ebc && o->record_index == 3 ? 0x8du
                                                                           : 0xaau;
    if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
        actual.record_index != o->record_index || h(record) != clips[k].frames[o->record_index] ||
        h(record + 2) != core || w(record + 4) ||
        w(record + 8) != (hold && phase == 3 && o->record_index == 1 ? 0x8000u : (unsigned)local6) ||
        o->source_bank != (int16_t)local6 || o->source_program != (int16_t)core)
      return 0;
    return local6 ? (bank&&o->bank==1&&pr==(hold?(phase==5?0u:4u):6u)) :
           (core==0x29||core==0x87) ? (!bank&&!o->bank&&pr==core) :
           core == 0x8d ? (!bank && !o->bank && pr == 0x8d)
                        : (dep == 0x20c && bank && o->bank == 1 && pr == 17 && !h(p + 0x424));
  }
  const unsigned dep = e->request.dependency_kind, row = dep == 0x24f ? 0x1f70 : 0x1f78;
  if (w(p + 0x564) != dep || h(p + 0x2fe) != 0x24f || w(p + 0x1648) != dep || w(p + 0x164c) ||
      h(p + 0x640) != e->request.entry_number || p[0x1650] != 34 || p[0x1651] != e->request.entry_number ||
      p[0x2f6] != 1 || p[0x17c3] || m->start_frame_bits || m->blend_frames != 10 || m->flags ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->motion.offset != w(r + row) ||
      m->sequence_offset != w(r + row + 4) || !o || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->program != v->requested_program)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
      actual.record_index != o->record_index || w(record + 4))
    return 0;
  if (dep == 0x20c)
    return (!o->record_index && h(record) == 179 && h(record + 2) == 0x8d && !o->source_bank && !o->bank &&
            !w(record + 8) && !bank && pr == 0x8d) ||
           (o->record_index == 1 && h(record) == 193 && h(record + 2) == 0xaa && !o->source_bank &&
            o->bank == 1 && !w(record + 8) && bank && pr == 17 && !h(p + 0x424));
  static const unsigned frames[] = {85, 100, 106, 116, 125, 134, 144, 151, 97, 114, 141};
  if (o->record_index >= 11 || h(record) != frames[o->record_index])
    return 0;
  const unsigned expected = o->record_index == 0   ? 0x8d
                            : o->record_index < 8  ? 0x83
                            : o->record_index < 10 ? 4
                                                   : 6;
  const unsigned local = o->record_index >= 8;
  return pr == expected && h(record + 2) == expected && bank == local && o->source_bank == local &&
         o->bank == (int16_t)local && w(record + 8) == local;
}
