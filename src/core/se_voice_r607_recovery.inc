/* R607 EM42 DAT carries genuine MD0/EM01 and MD1/EM1A recovery
 * rows as well as its own MD2 fixed36B8. Banks still follow live dep. */
static int r607_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  /* R802 uses EM3A MD1 with the same direct 23B968/23C620 call,
   * 36B8 motion pair and runtime EM42/43 sound banks. */
  const int r802 = e && model->work && model->work->room == 0x802 && !o && v->direct_request &&
                   e->request.dependency_kind == 0x242 && model->motion_owner &&
                   gh_r802_take19_binding(&model->motion_owner->b);
  const int r607 = e && model->work && model->work->room == 0x607 &&
                   gh_enemy_stage6_is_cem00_entry(&e->request, 0x607) && e->request.object_kind == 0x242 &&
                   e->resource.file_extent == 4803968u;
  /* R206 EM0C MD0 has the same six 3C4..3EC MOT/SEQ pairs as the
   * EM01 group below. The local bank follows the EMS dependency. */
  const int r206 = e && model->work && model->work->room == 0x206 &&
                   gh_enemy_stage2_is_cem00_entry(&e->request, 0x206) && e->request.object_kind == 0x20c &&
                   e->request.dependency_kind == 0x201 && !e->request.appearance &&
                   e->request.entry_number <= 5 && e->request.entry_number != 3 &&
                   !(e->request.flags & 8u) && e->resource.file_extent == 5574336u;
  if ((!r607 && !r802 && !r206) || model != &e->initialize.model.model ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->root.bytes != e->object.view.bytes ||
      model->root.size < 0x1978 || !e->resource.file_extent_known ||
      e->resource.file_extent > e->resource.size || !v->source_owner || v->part_index != -1 ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank || v->variants ||
      v->requested_program != v->info.program)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  const unsigned program = (unsigned)v->requested_program;
  if (program != 10 && program != 11 && program != 16)
    return 0;
  unsigned txe = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &txe, &dep);
  if (w(p + 0x564) != dep || h(p + 0x640) != e->request.entry_number ||
      p[0x1651] != e->request.entry_number || p[0x1650] != e->request.appearance ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      (w(p + 0x1644) != e->request.flags && w(p + 0x1644) != (e->request.flags & 0xefff7fffu)))
    return 0;
  const unsigned kind = (dep == 0x201 || dep == 0x228)   ? 0
                        : dep == 0x21a                   ? 1
                        : dep == 0x22c                   ? 2
                        : (dep == 0x242 || dep == 0x243) ? 3
                        : dep == 0x24d                   ? 4
                                                         : 99;
  if (kind == 99 || (r206 && kind != 0) || (kind == 3 && program == 16))
    return 0;
  if (!v->registered_finite_voice) {
    const gh_actor_motion *m = model->motion_owner;
    if (!m || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 10 || m->flags ||
        p[0x17c3] || h(p + 0x424))
      return 0;
    if (o) {
      if (v->direct_request || v->request_key != &m->pending_sound || o->model != model ||
          o->resource != r || o->resource_bytes != e->resource.file_extent ||
          o->sequence_offset != m->sequence_offset || o->source_bank != 1 || o->source_program != program ||
          o->source_flags || o->variations || (w(p + 0x2f4) != 0x16b00u && w(p + 0x2f4) != 0x16c00u))
        return 0;
      unsigned found = 0;
      const uint8_t *record = m->pending_sound.sequence_record;
      if (!kind) {
        static const unsigned rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3e4, 0x3ec};
        static const uint8_t programs[] = {10, 11, 10, 11, 16, 10}, frames[] = {2, 9, 17, 6, 7, 4},
                             indices[] = {0, 0, 1, 0, 0, 0};
        for (unsigned i = 0; i < 6; i++)
          if (!(i == 4 && h(p + 0x2f4) == 0x6b00) && m->motion.offset == w(r + rows[i]) &&
              m->sequence_offset == w(r + rows[i] + 4) && program == programs[i] &&
              o->record_index == indices[i] && h(record) == frames[i])
            found = 1;
      } else if (kind == 1 || kind == 2 || kind == 4)
        found = program == 16 && !o->record_index && h(record) == 9 && m->motion.offset == w(r + 0x13f0) &&
                m->sequence_offset == w(r + 0x13f4);
      if (!found || h(record + 2) != program || w(record + 4) || w(record + 8) != 1)
        return 0;
    } else {
      /* Original6B/6C cue is a typed controller call after root
    * motion. It has no SEQ sound record; keep that distinction. */
      const gh_enemy202_move *s = e->reaction_move;
      if (!v->direct_request || program == 16 || !s || s->runtime.entry != e || s->runtime.motion != m ||
          !s->enemy || &s->enemy->entry != e || v->request_key != &s->reaction_sound ||
          s->reaction_sound.model != model || s->reaction_sound.bank != 1 ||
          s->reaction_sound.program != (int16_t)program || s->substate67_stage != 109 ||
          ((s->pending_ai_pc != 0x23b968 || s->substate67_phase != 0x6b) &&
           (s->pending_ai_pc != 0x23c620 || s->substate67_phase != 0x6c)) ||
          !(h(p + 0x3ac) & 3u) || w(p + 0x5f0))
        return 0;
      unsigned pair = 0;
      if (!kind) {
        for (unsigned row = 0x3c4; row <= 0x3ec; row += 8)
          pair |= m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4);
      } else if (kind == 1 || kind == 2 || kind == 4) {
        for (unsigned row = 0x13e8; row <= 0x13f0; row += 8)
          pair |= m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4);
      } else
        pair = m->motion.offset == w(r + 0x36b8) && m->sequence_offset == w(r + 0x36bc);
      if (!pair)
        return 0;
    }
  }
  const unsigned id = program == 10 ? 0 : program == 11 ? 1 : 2;
  static const uint8_t slots[5][3] = {{9, 10, 12}, {8, 9, 12}, {8, 9, 12}, {9, 10, 0}, {8, 9, 12}};
  static const uint8_t levels[5][3] = {
      {127, 127, 120}, {120, 120, 125}, {120, 120, 125}, {120, 120, 0}, {120, 120, 120}};
  static const uint32_t offsets[5][3] = {{0x17660, 0x15470, 0x19690},
                                         {0x101a0, 0x12830, 0x151d0},
                                         {0xc3a0, 0xd900, 0x10c30},
                                         {0xd920, 0xe910, 0},
                                         {0xb3d0, 0xd1a0, 0xfba0}};
  const unsigned volume = levels[kind][id];
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) || w(d + 4) != (0x022b0000u | slots[kind][id]) ||
      w(d + 8) != 0x255 || w(d + 12) != 0x200000 || w(d + 16) != (volume | (volume << 16)) ||
      w(d + 20) != 0x5a0040 || w(d + 24) != 0x64ff38 || w(d + 28) != 0x30000 || w(d + 32) != 0x10085 ||
      w(d + 36) != 0x400 || w(d + 40) != 0xffff || w(d + 44))
    return 0;
  return !sample ||
         (w(sample) == (kind == 3 && dep == 0x243 ? (id ? 0xefa0u : 0xc700u) : offsets[kind][id]) &&
          w(sample + 4) == 11025 && w(sample + 8) == 0x5fcb80ff && !w(sample + 12));
}
