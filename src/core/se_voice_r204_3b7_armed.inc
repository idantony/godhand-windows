/* Authored EM05 MD0/MD4 right-hand3B7 attack sounds. Birthday pins
 * the entire original C1 and literal record; finite tails pin its epoch. */
static int r204_3b7_armed_live(const struct voice *v)
{
  const gh_enemy_entry *e = v->model ? v->model->enemy_entry : NULL;
  gh_object_source_witness now;
  return v->registered_r204_3b7_armed && e && e->b.work && e->b.work->room == 0x204 &&
         e->request.object_kind == 0x205 &&
         (e->request.dependency_kind == 0x200 || e->request.dependency_kind == 0x202) &&
         e->initialize.model.occurrence == (e->request.dependency_kind == 0x202 ? 4u : 0u) &&
         gh_enemy205_is_r204_entry(&e->request, 0x204) && e->resource.kind == 0x205 &&
         e->resource.file_extent == 5064320u && v->finite_source_known &&
         finite_resource_source(v->model, v->finite_resource, v->finite_resource_bytes, &now) &&
         same_finite_source(&v->finite_source, &now);
}
static int r204_3b7_armed_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !v->source_owner || v->direct_request || v->part_index != -1)
    return 0;
  if (!v->registered_r204_3b7_armed) {
    if (!o || (!gh_r204_3b7_armed_bound(m) && !gh_r204_3b7_wait_bound(m)) ||
        v->request_key != &m->pending_sound || o->model != model || o->resource != m->b.resource ||
        o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
        o->source_flags || o->variations || o->program != v->requested_program)
      return 0;
    if (o->bank == 1) {
      int32_t actual = -1;
      if (!model->enemy_entry->b.banks ||
          gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks,
                                       model->enemy_entry->request.dependency_kind, &actual) ||
          actual != v->requested_bank)
        return 0;
    } else if (o->bank != v->requested_bank)
      return 0;
    unsigned row = 0;
    static const unsigned rows[] = {0x4c0, 0x4cc, 0x4e0, 0x474, 0x4a4, 0x3e4};
    for (unsigned i = 0; i < 6; i++)
      if (m->motion.offset == w(m->b.resource + rows[i]))
        row = rows[i];
    static const uint16_t records[][6] = {
        {0x3e4, 0, 7, 16, 1, 0},     {0x4c0, 0, 7, 4, 1, 0},        {0x4cc, 0, 1, 0x113, 0, 0},
        {0x4cc, 1, 21, 0x113, 0, 0}, {0x4cc, 2, 1, 4, 1, 0},        {0x4cc, 3, 21, 4, 1, 0},
        {0x4e0, 0, 12, 4, 1, 0},     {0x4e0, 1, 12, 0x113, 0, 0},   {0x4e0, 2, 50, 0xaa, 0, 0},
        {0x4e0, 3, 17, 0x111, 0, 0}, {0x474, 0, 25, 0xaa, 0, 0},    {0x474, 1, 43, 0xaa, 0, 0},
        {0x474, 2, 57, 0xaa, 0, 0},  {0x474, 3, 65, 0xaa, 0, 0},    {0x474, 4, 74, 0xaa, 0, 0},
        {0x474, 5, 87, 0xaa, 0, 0},  {0x474, 6, 105, 0xaa, 0, 0},   {0x474, 7, 10, 0xaa, 0, 0},
        {0x474, 8, 18, 0xaa, 0, 0},  {0x474, 9, 31, 0x113, 0, 128}, {0x474, 10, 28, 4, 1, 0},
        {0x4a4, 0, 15, 0x113, 0, 0}, {0x4a4, 1, 10, 4, 1, 0}};
    int found = 0;
    for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); i++) {
      const uint16_t *r = records[i];
      if (r[0] != row || r[1] != o->record_index || r[3] != o->source_program || r[4] != o->source_bank)
        continue;
      const uint8_t literal[12] = {(uint8_t)r[2],
                                   0,
                                   (uint8_t)r[3],
                                   (uint8_t)(r[3] >> 8),
                                   0,
                                   0,
                                   0,
                                   0,
                                   (uint8_t)r[4],
                                   (uint8_t)r[5],
                                   0,
                                   0};
      if (!memcmp(m->pending_sound.sequence_record, literal, 12))
        found = 1;
    }
    if (!found)
      return 0;
    if (o->source_bank == 0 && o->source_program == 0x113) {
      if (o->bank != 2 || o->program != 0x23)
        return 0;
    } else if (o->source_bank == 0 && o->source_program == 0x111) {
      if (o->bank || o->program != 0x11d)
        return 0;
    }
  } else if (!r204_3b7_armed_live(v))
    return 0;
  const int selected = (int)v->info.program - v->requested_program;
  if (v->info.bank != v->requested_bank || selected < 0 || selected > (int)v->variants)
    return 0;
  /*The armed6B/6C row3E4 has local16 atframe7 in the same logical
  *enemy archive. Keep its complete original descriptor and PCM separate. */
  if (v->requested_program == 16) {
    const unsigned dep = model->enemy_entry->request.dependency_kind;
    if ((dep != 0x200 && dep != 0x202) || v->info.program != 16 || v->info.bank <= 0)
      return 0;
    static const uint32_t wait_pcm[2][16] = {
        {0x100001u, 0x22d000cu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
         0x400u, 0xffffu, 0x0u, 0x131a0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
        {0x100001u, 0x22d000bu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
         0x400u, 0xffffu, 0x0u, 0x11010u, 0x2b11u, 0x5fcb80ffu, 0x0u}};
    const uint32_t *r = wait_pcm[dep == 0x202];
    return w(v->descriptor) == ((16u << 16) | (uint16_t)v->info.bank) &&
           !memcmp(v->descriptor + 4, r + 1, 44) && (!sample || !memcmp(sample, r + 12, 16));
  }
  static const uint32_t profiles[][16] = {
      {0x40001u, 0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x22e0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x50001u, 0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x2c90u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x110001u, 0x0u, 0x0u, 0x80000000u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xffffu, 0x0u, 0x5530u,
       0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x40001u, 0x22a0003u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x2c00u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x50001u, 0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x32a0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x110001u, 0x0u, 0x0u, 0x80000000u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xffffu, 0x0u, 0x5220u,
       0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x1110000u, 0x4060084u, 0x50u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x0u, 0x60000u, 0x30005u, 0x1u,
       0xffffu, 0x0u, 0x4e6a0u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x1130000u, 0x20b0086u, 0x246u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x80ff80u, 0x60000u, 0x5u, 0x300u,
       0xffffu, 0x0u, 0x51310u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0xaa0000u, 0x21c0063u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xab0000u, 0x21c0064u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x89af0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xac0000u, 0x21c0065u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xad0000u, 0x21c0066u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb00000u, 0x21c0069u, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb10000u, 0x21c006au, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb60000u, 0x21c006du, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x9d3f0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb70000u, 0x21c006eu, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x9d9a0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb90000u, 0x21c0070u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u, 0x30105u,
       0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xba0000u, 0x21c0071u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u, 0x30005u,
       0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0x230002u, 0x20b0007u, 0x246u, 0x200000u, 0x780078u, 0x5a0040u, 0x2000000u, 0x10000u, 0x4u, 0x300u,
       0xffffu, 0x0u, 0x1c420u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x11d0000u, 0x406008fu, 0x50u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x100ff00u, 0x60000u, 0x30005u, 0x1u,
       0xffffu, 0x0u, 0xcbcc0u, 0x4e20u, 0x5fc080ffu, 0x0u},
      {0xb40000u, 0x420006cu, 0x25au, 0x200000u, 0x640064u, 0x5a0040u, 0x80ff80u, 0x10000u, 0x60005u,
       0x301u, 0xffffu, 0x0u, 0xe6d0u, 0x3e80u, 0x5fc080ffu, 0x0u}};
  /* 002CB418 resolves the logical dependency, not the shared EM05 model:
  * native200 loads EM00.SES; native202 loads EM02.SES. */
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
    if (i < 6) {
      if (model->enemy_entry->request.dependency_kind != (i < 3 ? 0x200 : 0x202) || v->info.bank <= 0 ||
          w(v->descriptor) != ((profiles[i][0] & 0xffff0000u) | (uint16_t)v->info.bank))
        continue;
      if (!memcmp(v->descriptor + 4, profiles[i] + 1, 44) &&
          (!sample || !memcmp(sample, profiles[i] + 12, 16)))
        return 1;
    } else if (!memcmp(v->descriptor, profiles[i], 48) &&
               (!sample || !memcmp(sample, profiles[i] + 12, 16)))
      return 1;
  }
  return 0;
}
