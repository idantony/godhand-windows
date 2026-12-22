/* R702 native EM1E locomotion and shared6B/6C sound producers. */
static int r702_ordinary_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x702 || e->b.work != model->work ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->root.bytes != e->object.view.bytes || e->request.object_kind != 0x21e ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x702) || !e->resource.file_extent_known ||
      e->resource.file_extent != 5711488u || e->resource.file_extent > e->resource.size ||
      !v->source_owner || v->part_index != -1 || v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned dep = w(p + 0x564);
  const unsigned family = (dep == 0x201 || dep == 0x228) ? 0
                          : dep == 0x225                 ? 1
                          : dep == 0x24d                 ? 2
                          : dep == 0x20d                 ? 3
                                                         : 4;
  unsigned txe = 0;
  uint32_t expected = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(expected, e->request.dependency_flags, &txe, &expected);
  if (family == 4 || dep != expected || h(p + 0x2fe) != 0x21e || h(p + 0x640) != e->request.entry_number ||
      p[0x1650] != e->request.appearance || p[0x1651] != e->request.entry_number ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      (w(p + 0x1644) != e->request.flags && w(p + 0x1644) != (e->request.flags & 0xefff7fffu)))
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  if (family == 3 && (base == 4 || base == 42)) {
    if (v->variants != 1 || selected < base || selected > base + 1)
      return 0;
  } else if (v->variants || selected != base)
    return 0;
  static const struct {
    uint8_t family, program;
    uint64_t hash;
    uint32_t pcm[4];
  } descriptors[] = {{0, 10, UINT64_C(0xA1A0D6826CBC8794), {0x17660u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 11, UINT64_C(0x2B55E3D9A75121E7), {0x15470u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 16, UINT64_C(0xAF9636A537DA5889), {0x19690u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {1, 10, UINT64_C(0x6107586E27BFC0D), {0xb0c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {1, 11, UINT64_C(0xDE9BC749F0722D24), {0xd320u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {1, 16, UINT64_C(0x884A61642439E8C1), {0x11f60u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {2, 10, UINT64_C(0x42CBDF5914B6F3D5), {0xb3d0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {2, 11, UINT64_C(0x7D737F6483322B9C), {0xd1a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {2, 16, UINT64_C(0xAF9636A537DA5889), {0xfba0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {3, 4, UINT64_C(0x2A8638B1EE3D9F9D), {0x9ef0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {3, 5, UINT64_C(0x44EFC03FF4FFEC5), {0xa690u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {3, 6, UINT64_C(0x23E141C01D0DD356), {0xb620u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {3, 10, UINT64_C(0xB1CC5A78D9C8A854), {0x161c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {3, 11, UINT64_C(0x784ACE6C3544984D), {0x17880u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {3, 17, UINT64_C(0x16E54E9FC01549AD), {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
                     {3, 42, UINT64_C(0x64CA8CBB7BAD470A), {0x0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
                     {3, 43, UINT64_C(0x9F01F326298F134C), {0x2b80u, 0x3e80u, 0x5fcb80ffu, 0x0u}}};
  const uint8_t *d = v->descriptor;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(0x100000001b3);
  unsigned descriptor = 0;
  for (; descriptor < sizeof(descriptors) / sizeof(*descriptors); descriptor++)
    if (descriptors[descriptor].family == family && descriptors[descriptor].program == selected)
      break;
  if (descriptor == sizeof(descriptors) / sizeof(*descriptors) ||
      w(d) != (selected << 16 | (uint16_t)v->info.bank) || hash != descriptors[descriptor].hash ||
      (sample && memcmp(sample, descriptors[descriptor].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const unsigned state = h(p + 0x2f4);
  if (!m || p[0x17c3] > 1 || h(p + 0x424) || p[0x2f6] != 1 ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->flags != 2u * p[0x17c3] ||
      m->start_frame_bits)
    return 0;
  const int recovery = (state == 0x6b00 || state == 0x6c00) && !p[0x2f7] && m->blend_frames == 10;
  if (!o) {
    const gh_enemy202_move *c = e->reaction_move;
    if (!recovery || !v->direct_request || (base != 10 && base != 11) || !c || !c->enemy ||
        &c->enemy->entry != e || c->runtime.entry != e || c->runtime.motion != m ||
        c->substate67_stage != 109 || v->request_key != &c->reaction_sound ||
        c->reaction_sound.model != model || c->reaction_sound.bank != 1 ||
        c->reaction_sound.program != (int16_t)base || !(h(p + 0x3ac) & 3u) || w(p + 0x5f0) ||
        !((state == 0x6b00 && c->pending_ai_pc == 0x23b968 && c->substate67_phase == 0x6b) ||
          (state == 0x6c00 && c->pending_ai_pc == 0x23c620 && c->substate67_phase == 0x6c)))
      return 0;
    const unsigned first = family == 0 ? 0x3c4 : family == 3 ? 0xb84 : 0x13e8;
    const unsigned last = family == 0 ? 0x3ec : family == 3 ? (state == 0x6c00 ? 0xbac : 0xbc4) : 0x13f0;
    for (unsigned row = first; row <= last; row += 8)
      if (m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4))
        return 1;
    return 0;
  }
  if (v->direct_request || v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->bank != 1 || o->program != v->requested_program)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (w(record + 4))
    return 0;
  /*234D30's EM0D grab binds C5C/C60,blend10/release1.
   *ISO em1e SEQ3AB7C0 record0:frame20,local6,flags0,tail1.
   *Use the same authenticated EM0D descriptor/sample as its recovery6. */
  if (family == 3 && state == 0x4b00 && !p[0x2f7] && m->blend_frames == 10 && base == 6 &&
      o->source_bank == 1 && o->source_program == 6 && !o->record_index &&
      m->motion.offset == w(r + 0xc5c) && m->sequence_offset == w(r + 0xc60) && w(record) == 0x00060014u &&
      w(record + 8) == 1u)
    return 1;
  static const struct {
    uint16_t row, frame;
    uint8_t families, index, program, foot;
    uint32_t tail;
  } records[] = {{0x3c4, 2, 1, 0, 0xa, 0, 0x1u},
                 {0x3cc, 9, 1, 0, 0xb, 0, 0x1u},
                 {0x3d4, 17, 1, 1, 0xa, 0, 0x1u},
                 {0x3dc, 6, 1, 0, 0xb, 0, 0x1u},
                 {0x3e4, 7, 1, 0, 0x10, 0, 0x1u},
                 {0x3ec, 4, 1, 0, 0xa, 0, 0x1u},
                 {0x13f0, 9, 6, 0, 0x10, 0, 0x1u},
                 {0xb84, 20, 8, 0, 0xb, 0, 0x1u},
                 {0xb8c, 20, 8, 0, 0xa, 0, 0x1u},
                 {0xb94, 17, 8, 2, 0xa, 0, 0x1u},
                 {0xb9c, 41, 8, 0, 0x4, 0, 0x1u},
                 {0xb9c, 69, 8, 1, 0x4, 0, 0x1u},
                 {0xba4, 30, 8, 0, 0xb, 0, 0x1u},
                 {0xba4, 34, 8, 1, 0x2a, 0, 0x1u},
                 {0xba4, 97, 8, 2, 0x2a, 0, 0x1u},
                 {0xbac, 38, 8, 0, 0x6, 0, 0x1u},
                 {0x830, 12, 8, 0, 0xaa, 1, 0x0u},
                 {0x830, 31, 8, 1, 0xaa, 1, 0x0u},
                 {0x830, 51, 8, 2, 0xaa, 1, 0x0u},
                 {0x830, 70, 8, 3, 0xaa, 1, 0x0u},
                 {0x838, 11, 8, 0, 0xaa, 1, 0x0u},
                 {0x838, 28, 8, 1, 0xaa, 1, 0x0u},
                 {0x838, 43, 8, 2, 0xaa, 1, 0x0u},
                 {0x838, 59, 8, 3, 0xaa, 1, 0x0u},
                 {0x840, 8, 8, 0, 0xaa, 1, 0x0u},
                 {0x840, 20, 8, 1, 0xaa, 1, 0x0u},
                 {0x840, 31, 8, 2, 0xaa, 1, 0x0u},
                 {0x840, 43, 8, 3, 0xaa, 1, 0x0u},
                 {0x84c, 10, 8, 0, 0xaa, 1, 0x0u},
                 {0x84c, 21, 8, 1, 0xaa, 1, 0x0u},
                 {0x84c, 35, 8, 2, 0xaa, 1, 0x0u},
                 {0x84c, 46, 8, 3, 0xaa, 1, 0x0u},
                 {0x854, 6, 8, 0, 0xaa, 1, 0x0u},
                 {0x854, 18, 8, 1, 0xaa, 1, 0x0u},
                 {0x854, 31, 8, 2, 0xaa, 1, 0x0u},
                 {0x854, 45, 8, 3, 0xaa, 1, 0x0u},
                 {0x85c, 16, 8, 0, 0xaa, 1, 0x0u},
                 {0x85c, 26, 8, 1, 0xaa, 1, 0x0u},
                 {0x864, 15, 8, 0, 0xaa, 1, 0x0u},
                 {0x864, 24, 8, 1, 0xaa, 1, 0x0u},
                 /*Original C5C grab SEQ: AA uses the same EM0D local17 mapping. */
                 {0xc5c, 23, 8, 2, 0xaa, 1, 0},
                 {0xc5c, 40, 8, 3, 0xaa, 1, 0},
                 {0xc5c, 50, 8, 4, 0xaa, 1, 0},
                 {0xc5c, 75, 8, 5, 0xaa, 1, 0},
                 {0xc5c, 88, 8, 6, 0xaa, 1, 0}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++) {
    if (!(records[i].families & (1u << family)) || records[i].index != o->record_index ||
        records[i].frame != h(record) || records[i].program != h(record + 2) ||
        records[i].tail != w(record + 8) || m->motion.offset != w(r + records[i].row) ||
        m->sequence_offset != w(r + records[i].row + 4))
      continue;
    if (records[i].foot) {
      if (base != 17 || o->source_bank || o->source_program != 0xaa || p[0x2f7] > 2 ||
          m->blend_frames != (state == 0x800 ? 5u : 10u))
        return 0;
      const unsigned row = records[i].row;
      return (row == 0x830 && (state == 0x300 || state == 0x500)) || (row == 0x838 && state == 0x700) ||
             (row == 0x840 && (state == 0x600 || state == 0x1300)) ||
             ((row == 0x84c || row == 0x854) && state == 0x900) ||
             ((row == 0x85c || row == 0x864) && state == 0x800) ||
             (row == 0xc5c && state == 0x4b00 && !p[0x2f7]);
    }
    return recovery && o->source_bank == 1 && o->source_program == base && records[i].program == base &&
           !(family == 3 && state == 0x6c00 && records[i].row >= 0xbb4);
  }
  return 0;
}
