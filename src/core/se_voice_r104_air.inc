/* Original2559C4/26ECD0: EM50 local4, COREF6, COREF7, local14.
 * Only an own A84/A88 start0 blend3 release1 birth is admitted.
 * The finite voice receipt retains generation/sample identity after Move. */
/*2559C4's COREF6 is distinct from23D7D0's6F deflect cue.
 *Share the exact registered0901/A84 birth with request classification. */
static int r104_air_birth(const gh_actor_model *model)
{
  const gh_actor_motion *motion = model ? model->motion_owner : NULL;
  if (!motion || !gh_actor_motion_r104_wall_resource(&motion->b) || motion->b.model != model ||
      model->root.size < 0x17c4)
    return 0;
  const uint8_t *p = model->root.bytes;
  return w(p + 0x2f4) == 0x901u && h(p + 0x54a) && h(p + 0x54a) < 0x8000 && w(p + 0x16d0) == 0x24201002u &&
         w(p + 0x16d4) == 0x08001000u && gh_actor_motion_r104_wall_call(motion, 3) &&
         motion->motion.frames == 20 && gh_actor_motion_r104_wall_row(motion, 0xa84);
}
static int r104_air_voice(const struct voice *v, const gh_sequence_sound_proof *origin,
                          const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!v || origin || !e || !v->source_owner || !v->direct_request || v->part_index != -1 ||
      !r104_em03_voice_actor(v) || !model->motion_owner ||
      !gh_actor_motion_r104_wall_resource(&model->motion_owner->b))
    return 0;
  const int local = v->requested_program == 4 || v->requested_program == 0x14;
  int32_t bank = -1;
  if (local) {
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x250, &bank))
      return 0;
  } else
    bank = 0;
  if (v->requested_bank != bank || v->info.bank != bank)
    return 0;
  if (v->registered_r104_air) {
    if (!v->finite_source_known || !same_finite_source(&e->resource.source, &v->finite_source))
      return 0;
  } else {
    if (!r104_air_birth(model))
      return 0;
  }
  const int pr = v->info.program, request = v->requested_program;
  if (!((request == 4 && pr >= 4 && pr <= 6) || (request == 0x14 && pr >= 0x14 && pr <= 0x15) ||
        ((request == 0xf6 || request == 0xf7) && pr == request)))
    return 0;
  static const struct {
    int program;
    uint32_t row[11], sample[4];
  } cues[] = {
      {246,
       {0x4060078u, 0x50u, 0x210000u, 0x7f0078u, 0x5a0040u, 0x0u, 0xff0000u, 0x45u, 0x300u, 0xffffu, 0x0u},
       {0x76710u, 0x4650u, 0x5fc080ffu, 0x0u}},
      {247,
       {0x4060079u, 0x250u, 0x200000u, 0x5a005au, 0x5a0040u, 0x0u, 0x0u, 0x30005u, 0x0u, 0xffffu, 0x0u},
       {0x49c0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {4,
       {0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10285u, 0x400u, 0xffffu,
        0x0u},
       {0x13b40u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {5,
       {0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x143e0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {6,
       {0x22a0006u, 0x250u, 0x200000u, 0x7a007au, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x14e40u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {20,
       {0x22d0012u, 0x264u, 0x210000u, 0x7d007du, 0x5a0040u, 0x64ff9cu, 0xff0000u, 0x10445u, 0x400u,
        0xffffu, 0x0u},
       {0xb970u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {21,
       {0x22d0013u, 0x264u, 0x210000u, 0x7d007du, 0x5a0040u, 0x64ff9cu, 0xff0000u, 0x10045u, 0x400u,
        0xffffu, 0x0u},
       {0xca70u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
  };
  for (unsigned i = 0; i < sizeof(cues) / sizeof(*cues); ++i)
    if (pr == cues[i].program)
      return h(v->descriptor) == (unsigned)bank && h(v->descriptor + 2) == (unsigned)pr &&
             !memcmp(v->descriptor + 4, cues[i].row, 44) &&
             (!sample || !memcmp(sample, cues[i].sample, 16));
  return 0;
}
/* Original A8C landing SEQ has COREAA at frames1 and15. The
 * existing COREAA normalization produces EM50 local17; retain its cue. */
static int r104_air_landing_origin(const gh_actor_model *model, const gh_sequence_sound_proof *o,
                                   const void *key)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !o || !gh_actor_motion_r104_wall_call(m, 0) || m->motion.frames != 24 ||
      !gh_actor_motion_r104_wall_row(m, 0xa8c) || h(model->root.bytes + 0x2f4) != 0x901 ||
      model->root.bytes[0x2f6] < 2 || model->root.bytes[0x2f6] > 3 || model->root.bytes[0x2f7] ||
      key != &m->pending_sound || o->model != model || o->resource != m->b.resource ||
      o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
      o->source_bank || o->source_program != 0xaa || o->source_flags || o->variations || o->bank != 1 ||
      o->program != 17 || o->record_index >= 2)
    return 0;
  static const uint32_t records[2][3] = {{0x00aa0001, 0, 0}, {0x00aa000f, 0, 0}};
  const size_t s = o->sequence_offset, n = o->resource_bytes;
  return s <= n && n - s >= 0x38 && !memcmp(o->resource + s, "SEQ\0", 4) &&
         h(o->resource + s + 0xc) == 0x20 && h(o->resource + s + 0xe) == 2 &&
         !memcmp(o->resource + s + 0x20, records, sizeof(records)) &&
         !memcmp(m->pending_sound.sequence_record, records[o->record_index], 12);
}
