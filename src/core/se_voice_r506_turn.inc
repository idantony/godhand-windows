/* R506 EM13's true MD0/EM0E turn C1 maps authored CORE AA to local17.
 * Both bank1 and later assigned bank7 are the same SeBank program. */
static int r506_turn_local17(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x506 || model != &e->initialize.model.model ||
      e->request.flags != 0x440a0000u || e->request.dependency_flags || e->request.object_kind != 0x213 ||
      e->request.dependency_kind != 0x20e || e->request.entry_number != 1 || e->request.appearance ||
      !gh_enemy_entry_model_has_registered_resource(model) || model->root.bytes != e->object.view.bytes ||
      model->part_count != 32 || !e->resource.file_extent_known || e->resource.file_extent != 4078464u ||
      e->resource.file_extent > e->resource.size || v->direct_request || v->part_index != -1 ||
      !v->source_owner || v->requested_program != 17 || v->info.program != 17 || v->variants ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  if (w(p + 0x564) != 0x20e || h(p + 0x640) != 1 || p[0x1650] || p[0x1651] != 1 ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      (w(p + 0x1644) != e->request.flags && w(p + 0x1644) != (e->request.flags & 0xefff7fffu)) ||
      w(d) != ((17u << 16) | (uint16_t)v->info.bank) || w(d + 4) != 0x0324000eu || w(d + 8) != 0x23cu ||
      w(d + 12) != 0x200000u || w(d + 16) != 0x5a005au || w(d + 20) != 0x5a0040u ||
      w(d + 24) != 0x80ff80u || w(d + 28) != 0x70000u || w(d + 32) != 5u || w(d + 36) != 0x300u ||
      w(d + 40) != 0xffffu || w(d + 44) ||
      (sample &&
       (w(sample) != 0xbca0u || w(sample + 4) != 16000u || w(sample + 8) != 0x5fcb80ffu || w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const unsigned state = h(p + 0x2f4), mirror = p[0x17c3];
  const unsigned max_variant = state == 0x900 ? 2u : (state == 0x700 || state == 0x800) ? 1u : 0u;
  if (!o || !m || v->request_key != &m->pending_sound || mirror > 1 || h(p + 0x424) || !p[0x2f6] ||
      p[0x2f6] > 3 || p[0x2f7] > max_variant || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      m->flags != 2u * mirror || m->blend_frames != (state == 0x800 ? 5u : 10u) || o->model != model ||
      o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank || o->source_program != 0xaa ||
      o->source_flags || o->variations || o->bank != 1 || o->program != 17)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (h(record + 2) != 0xaa || w(record + 4) || w(record + 8))
    return 0;
  static const struct {
    unsigned row, state;
    uint8_t count, frames[4];
  } clips[] = {{0x830, 0x300, 4, {12, 31, 51, 70}}, {0x830, 0x500, 4, {12, 31, 51, 70}},
               {0x838, 0x700, 4, {11, 28, 43, 59}}, {0x840, 0x600, 4, {8, 20, 31, 43}},
               {0x840, 0x1300, 4, {8, 20, 31, 43}}, {0x84c, 0x900, 4, {10, 21, 35, 46}},
               {0x854, 0x900, 4, {6, 18, 31, 45}},  {0x85c, 0x800, 2, {16, 26}},
               {0x864, 0x800, 2, {15, 24}}};
  for (unsigned i = 0; i < sizeof(clips) / sizeof(*clips); i++) {
    const unsigned row = clips[i].row;
    if (state == clips[i].state && o->record_index < clips[i].count && m->motion.offset == w(r + row) &&
        m->sequence_offset == w(r + row + 4))
      return h(record) == clips[i].frames[o->record_index];
  }
  return 0;
}
