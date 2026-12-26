/* R704 original state30 SEQ375C record4/frame34, SES2B ->AFD2/AFS1. */
static int r704_adx_birth(const struct voice *v, const gh_sequence_sound_proof *o)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /*21E3A0's normal37DC emits the same authored EM65 ADX2B at64.
   *Retain the exact lender resource/SEQ, sample and finite epoch. */
  if (o && m && gh_enemy_r704_model(model) && v->source_owner && !v->direct_request &&
      v->part_index == -1 && v->requested_bank == 1 && v->requested_program == 0x2b &&
      v->request_key == &m->pending_sound && o->model == model && o->source_bank == 1 && o->bank == 1 &&
      o->source_program == 0x2b && o->program == 0x2b && !o->source_flags && !o->variations &&
      o->record_index == 12) {
    const gh_enemy_entry *e = model->enemy_entry;
    const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
    const uint8_t literal[12] = {64, 0, 43, 0, 0, 0, 0, 0, 1, 0, 0, 0};
    if (w(p + 0x2f4) == 0x11500u && !p[0x2f7] && !p[0x17c3] && !m->start_frame_bits && !m->flags &&
        m->blend_frames == 10 && m->motion.offset == w(r + 0x37dc) &&
        (m->sequence_offset == w(r + 0x37e0) || m->sequence_offset == w(r + 0x37e4)) && o->resource == r &&
        o->resource_bytes == e->resource.file_extent && o->sequence_offset == m->sequence_offset &&
        gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
        !memcmp(m->pending_sound.sequence_record, literal, 12))
      return 1;
  }
  /*230B90 normal380C SEQ record5/frame28 shares real EM65.SES2B
   * and the existing AFD2/AFS1 clip. The alternate3908 has no2B row. */
  if (o && m && gh_enemy_r704_model(model) && v->source_owner && !v->direct_request &&
      v->part_index == -1 && v->requested_bank == 1 && v->requested_program == 0x2b &&
      v->request_key == &m->pending_sound && o->model == model && o->source_bank == 1 && o->bank == 1 &&
      o->source_program == 0x2b && o->program == 0x2b && !o->source_flags && !o->variations &&
      (o->record_index == 5 || o->record_index == 3)) {
    const gh_enemy_entry *e = model->enemy_entry;
    const uint8_t *r = e->resource.bytes, *p = model->root.bytes;
    static const uint8_t record[12] = {28, 0, 43, 0, 0, 0, 0, 0, 1, 0, 0, 0};
    static const uint8_t braced_record[12] = {20, 0, 43, 0, 0, 0, 0, 0, 1, 0, 0, 0};
    const int paired = w(p + 0x2f4) == 0x11700u && o->record_index == 5 && !(w(p + 0x16d4) & 0x20000000u) &&
                       m->motion.offset == w(r + 0x380c) &&
                       (m->sequence_offset == w(r + 0x3810) || m->sequence_offset == w(r + 0x3814)) &&
                       m->blend_frames == 3;
    const int braced = w(p + 0x2f4) == 0x11500u && o->record_index == 3 && (w(p + 0x16d0) & 0x800000u) &&
                       m->motion.offset == w(r + 0x38f0) &&
                       (m->sequence_offset == w(r + 0x38f4) || m->sequence_offset == w(r + 0x38f8)) &&
                       !m->start_frame_bits && m->blend_frames == 10;
    if (o->resource == r && o->resource_bytes == e->resource.file_extent &&
        o->sequence_offset == m->sequence_offset && (paired || braced) && !p[0x17c3] && !m->flags &&
        gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
        !memcmp(m->pending_sound.sequence_record, braced ? braced_record : record, 12))
      return 1;
  }

  if (o && m && gh_enemy_r704_model(model) && v->source_owner && !v->direct_request &&
      v->part_index == -1 && !v->requested_bank && v->requested_program == 7 &&
      v->request_key == &m->pending_sound && o->model == model && !o->source_bank && !o->bank &&
      o->source_program == 7 && o->program == 7 && !o->source_flags && !o->variations && !o->record_index) {
    const gh_enemy_entry *e = model->enemy_entry;
    const uint8_t *r = e->resource.bytes;
    static const uint8_t record[12] = {1, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (o->resource == r && o->resource_bytes == e->resource.file_extent &&
        o->sequence_offset == m->sequence_offset && w(model->root.bytes + 0x2f4) == 0x53000 &&
        m->motion.offset == w(r + 0x37b8) && m->sequence_offset == w(r + 0x37bc) && m->blend_frames == 3 &&
        !m->flags && gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
        !memcmp(m->pending_sound.sequence_record, record, 12))
      return 3;
  }
  if (o && m && gh_enemy_r704_model(model) && v->source_owner && !v->direct_request &&
      v->part_index == -1 && !v->requested_bank && v->requested_program == 5 &&
      v->request_key == &m->pending_sound && o->model == model && !o->source_bank && !o->bank &&
      o->source_program == 5 && o->program == 5 && !o->source_flags && !o->variations &&
      o->record_index == 3) {
    const gh_enemy_entry *e = model->enemy_entry;
    const uint8_t *r = e->resource.bytes;
    static const uint8_t record[12] = {89, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (o->resource == r && o->resource_bytes == e->resource.file_extent &&
        o->sequence_offset == m->sequence_offset && w(model->root.bytes + 0x2f4) == 0x19a00 &&
        m->motion.offset == w(r + 0x38b0) && m->sequence_offset == w(r + 0x38b4) && !m->blend_frames &&
        !m->flags && gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
        !memcmp(m->pending_sound.sequence_record, record, 12))
      return 2;
  }
  if (!o || !m || !gh_enemy_r704_model(model) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank != 1 || v->requested_program != 0x2b ||
      v->request_key != &m->pending_sound || o->model != model || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != 0x2b || o->program != 0x2b || o->source_flags || o->variations ||
      o->record_index != 4)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *r = e->resource.bytes;
  static const uint8_t record[12] = {34, 0, 43, 0, 0, 0, 0, 0, 1, 0, 0, 0};
  return o->resource == r && o->resource_bytes == e->resource.file_extent &&
         o->sequence_offset == m->sequence_offset && w(model->root.bytes + 0x2f4) == 0x13000 &&
         m->motion.offset == w(r + 0x3758) && m->sequence_offset == w(r + 0x375c) && m->blend_frames == 3 &&
         !m->flags && gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
         !memcmp(m->pending_sound.sequence_record, record, 12);
}
static const sequence_clip*r704_adx_clip(const gh_se_voice_engine*s,const struct voice*v)
{
  if (v->registered_r704_adx == 3) {
    const char *path = NULL;
    const uint8_t *d = v->descriptor;
    if (v->direct_request || v->part_index != -1 || v->requested_bank || v->info.bank ||
        v->requested_program != 7 || v->info.program != 7 || v->variants ||
        !gh_enemy_r704_model(v->model) ||
        !finite_voice_owner(s, v, v->finite_resource, v->finite_resource_bytes) ||
        gh_audio_external_path(s->registry, 0, &path) || strcmp(path, "se/core.afs") ||
        w(d) != 0x00070000u || w(d + 4) != 0x01310000u || w(d + 8) != 0x270 || w(d + 12) != 0x220000 ||
        w(d + 16) != 0x7f007f || w(d + 20) != 0x5a0040 || w(d + 24) || w(d + 28) || w(d + 32) != 0x60004 ||
        w(d + 36) || w(d + 40) != 20 || w(d + 44))
      return NULL;
    return find_sequence_clip(path, 0, 7);
  }
  if (v->registered_r704_adx == 2) {
    const char *path = NULL;
    const uint8_t *d = v->descriptor;
    if (v->direct_request || v->part_index != -1 || v->requested_bank || v->info.bank ||
        v->requested_program != 5 || v->info.program != 5 || v->variants ||
        !gh_enemy_r704_model(v->model) ||
        !finite_voice_owner(s, v, v->finite_resource, v->finite_resource_bytes) ||
        gh_audio_external_path(s->registry, 0, &path) || strcmp(path, "se/core.afs") ||
        w(d) != 0x00050000u || w(d + 4) != 0x00310000u || w(d + 8) != 0x272 || w(d + 12) != 0x220000 ||
        w(d + 16) != 0x7f007f || w(d + 20) != 0x5a0040 || w(d + 24) || w(d + 28) || w(d + 32) != 4 ||
        w(d + 36) || w(d + 40) || w(d + 44))
      return NULL;
    return find_sequence_clip(path, 0, 5);
  }
  if (v->registered_r704_adx != 1 || v->direct_request || v->part_index != -1 || v->requested_bank != 1 ||
      v->info.bank != 1 || v->requested_program != 0x2b || v->info.program != 0x2b || v->variants ||
      !gh_enemy_r704_model(v->model) ||
      !finite_voice_owner(s, v, v->finite_resource, v->finite_resource_bytes))
    return NULL;
  const char *path = NULL;
  const uint8_t *d = v->descriptor;
  if (gh_audio_external_path(s->registry, 1, &path) || strcmp(path, "se/em65.afs") || w(d) != 0x002b0001u ||
      w(d + 4) != 0x00300000u || w(d + 8) != 0x264 || w(d + 12) != 0x220000 || w(d + 16) != 0x7f007f ||
      w(d + 20) != 0x5a0040 || w(d + 24) || w(d + 28) || w(d + 32) != 5 || w(d + 36) || w(d + 40) != 2 ||
      w(d + 44))
    return NULL;
  return find_sequence_clip(path, 1, 0x2b);
}
