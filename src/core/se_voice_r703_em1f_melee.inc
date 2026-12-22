/* Real EM1F SEQ bank1 locals4/6/37. R703.SES is bank2 and is unrelated. */
/* Once an entered R703 EM1F claims these locals, stale provenance must
 * not fall through to a descriptor-only legacy voice path. */
static int r703_em1f_voice_claimed(const struct voice *v)
{
  const gh_actor_model *m = v->model;
  return m && v->requested_bank >= 1 &&
         (v->requested_program == 4 || v->requested_program == 6 || v->requested_program == 37 ||
          v->requested_program==30 || v->requested_program==31) &&
         gh_enemy_entry_model_is_registered(m) && m->work && m->work->room == 0x703 && m->enemy_entry &&
         m->enemy_entry->request.object_kind == 0x21f;
}
static int r703_em1f_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const uint8_t *d = v->descriptor;
  const unsigned base = (unsigned)v->requested_program, program = (unsigned)v->info.program;
  if (!model || v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || (base != 4 && base != 6 && base != 37 && base != 30 && base != 31) ||
      v->variants != (base == 4 ? 2u : 0u) || program < base || program > base + v->variants)
    return 0;
  const unsigned index = program>=30&&program<=31?program-26u:program == 37 ? 3u : program - 4u;
  static const uint64_t fingerprints[] = {UINT64_C(0xBA73AE2E27B7DAFD), UINT64_C(0x617FCF9AC1D59282),
                                          UINT64_C(0xB0BA007AA4673201), UINT64_C(0x46E18F4F60799C3A),
 UINT64_C(0x9296669b42ec7e52),UINT64_C(0xb0aa9c57a2c14b79)};
  static const uint32_t samples[6][4] = {{0x5ce0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                         {0x6430u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                         {0x7220u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                         {0x3ae80u, 0x3e80u, 0x5fcb80ffu, 0x0u},
 {0x24960u,0x5622u,0x5fcb80ffu,0},{0x2af80u,0x5622u,0x5fcb80ffu,0}};
  uint64_t fingerprint = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    fingerprint = (fingerprint ^ d[j]) * UINT64_C(0x100000001b3);
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) || fingerprint != fingerprints[index] ||
      (sample && memcmp(sample, samples[index], 16)))
    return 0;
  /* finite_voice_owner retains the real source epoch for deferred playback.
  * Do not re-read the mutable attack C1 after a registered voice was born. */
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *a=model->root.bytes;
  const int split=e&&a&&(w(a+0x2f4)==0x18b00u||w(a+0x2f4)==0x58b00u)&&!a[0x17c3]&&a[0x615]&&
    e->b.init&&e->b.init->enemy_em1f_primary==&e->object;
  if (!e || !m || !o || model != &e->initialize.model.model || !model->work || model->work != e->b.work ||
      model->work->room != 0x703 || e->request.object_kind != 0x21f || model->part_count != 29 ||
      !gh_enemy_entry_is_em1f_combatant(e) || e->initialize.model.occurrence ||
      !gh_enemy_entry_model_has_registered_resource(model) || e->resource.file_extent != 1312256u ||
      model->root.bytes != e->object.view.bytes || w(model->root.bytes + 0x564) != 0x21f ||
      (!split && w(model->root.bytes + 0x2f4) != 0x11500u && w(model->root.bytes + 0x2f4) != 0x11600u) || model->root.bytes[0x17c3] > 1 ||
      !gh_actor_motion_matches_enemy_call(e, m, 2u * model->root.bytes[0x17c3], 1, 0) ||
      m->blend_frames != (split?3u:10u) || m->flags != 2u * model->root.bytes[0x17c3] || m->start_frame_bits ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_bank != 1 || o->source_program != base || o->source_flags || o->variations ||
      o->bank != 1 || o->program != (int16_t)base)
    return 0;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (!record || h(record + 2) != base || w(record + 4) || w(record + 8) != 1)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t program, index, frame;
  } calls[] = {{0x3544, 4, 1, 15},   {0x3544, 37, 2, 18},  {0x3538, 6, 0, 3},    {0x3538, 30, 1, 1},
               {0x3538, 31, 2, 1},   {0x3514, 4, 0, 9},    {0x3514, 37, 1, 13},  {0x3520, 4, 0, 9},
               {0x3520, 37, 1, 13},  {0x352c, 6, 0, 9},    {0x352c, 37, 1, 13},  {0x352c, 4, 2, 36},
               {0x352c, 37, 3, 36},  {0x3564, 4, 0, 8},    {0x3564, 6, 1, 25},   {0x3564, 37, 3, 27},
               {0x35ac, 4, 0, 11},   {0x35ac, 37, 1, 12},  {0x35ac, 4, 2, 25},   {0x35ac, 37, 3, 26},
               {0x3550, 4, 0, 14},   {0x3550, 4, 1, 27},   {0x3550, 4, 2, 34},   {0x3550, 4, 3, 44},
               {0x3550, 4, 4, 52},   {0x3550, 4, 5, 60},   {0x3550, 6, 6, 70},   {0x3550, 37, 7, 18},
               {0x3550, 37, 8, 28},  {0x3550, 37, 9, 36},  {0x3550, 37, 10, 44}, {0x3550, 37, 11, 53},
               {0x3550, 37, 12, 61}, {0x3550, 37, 13, 71}, {0x3570, 4, 0, 13},   {0x3570, 4, 1, 30},
               {0x3570, 4, 2, 46},   {0x3570, 4, 3, 65},   {0x3570, 6, 4, 83},   {0x3570, 37, 5, 14},
               {0x3570, 37, 6, 32},  {0x3570, 37, 7, 47},  {0x3570, 37, 8, 65},  {0x3570, 37, 9, 84}};
  for (unsigned i = 0; i < sizeof(calls) / sizeof(*calls); i++)
    if ((calls[i].row==0x3544)==(w(model->root.bytes+0x2f4)==0x58b00u) &&
        ((calls[i].row==0x3550||calls[i].row==0x3570)==(w(model->root.bytes+0x2f4)==0x11600u)) &&
        base == calls[i].program && o->record_index == calls[i].index && h(record) == calls[i].frame &&
        m->motion.offset == w(e->resource.bytes + calls[i].row) &&
        (m->sequence_offset == w(e->resource.bytes + calls[i].row + 4) ||
         m->sequence_offset == w(e->resource.bytes + calls[i].row + 8)))
      return 1;
  return 0;
}
