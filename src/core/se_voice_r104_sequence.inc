/* R104 EM03 counter and sidestep. The live voice keeps its original
 * resource identity when the actor has already changed actions. */
static int r104_sequence_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!v || (!v->sequence_r104_attack20 && !v->sequence_r104_retreat) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || !e || !m->work || m != &e->initialize.model.model ||
      m->native_identity != m || !gh_enemy203_is_r104_entry(&e->request, m->work->room) ||
      e->handle != v->r104_sequence_handle || !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const gh_object_view *r = &e->resource, *b = &v->r104_sequence_resource;
  return r->kind == 0x203 && r->bytes == b->bytes && r->file_extent_known &&
         r->file_extent == b->file_extent && same_finite_source(&r->source, &b->source) &&
         r->source.owner &&
         !gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent);
}
/* 2147D0 sidestep 191C/1920 emits AA on frames 19, 42, 69 and 90.
 * AA is normalized to the existing EM50 local17 footstep. */
static int r104_retreat_origin(const gh_actor_model *model, const gh_sequence_sound_proof *o,
                               const void *key)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !o || !gh_actor_motion_r104_wall_call(m, 10) || m->b.resource_bytes < 0x1924 ||
      w(model->root.bytes + 0x2f4) != 0x01010900u || m->motion.frames != 97 ||
      m->motion.offset != w(m->b.resource + 0x191c) || m->sequence_offset != w(m->b.resource + 0x1920) ||
      key != &m->pending_sound || o->model != model || o->resource != m->b.resource ||
      o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
      o->source_bank || o->source_program != 0xaa || o->source_flags || o->variations || o->bank != 1 ||
      o->program != 17 || o->record_index >= 4)
    return 0;
  static const uint32_t records[4][3] = {
      {0x00aa0013, 0, 0}, {0x00aa002a, 0, 0}, {0x00aa0045, 0, 0}, {0x00aa005a, 0, 0}};
  const size_t n = o->resource_bytes, s = o->sequence_offset;
  return s <= n && n - s >= 0x50 && !memcmp(o->resource + s, "SEQ\0", 4) &&
         h(o->resource + s + 0xc) == 0x20 && h(o->resource + s + 0xe) == 4 &&
         !memcmp(o->resource + s + 0x20, records, sizeof(records)) &&
         !memcmp(m->pending_sound.sequence_record, records[o->record_index], 12);
}
static int r104_attack20_origin(const gh_actor_model *model, const gh_sequence_sound_proof *o,
                                const void *key)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !o || !gh_r104_attack20_bound(m) || key != &m->pending_sound || o->model != model ||
      o->resource != m->b.resource || o->resource_bytes != m->b.resource_bytes ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->record_index >= 6)
    return 0;
  uint32_t records[6][3] = {{0x0006000a, 0, 1}, {0x008d003d, 0, 0}, {0x00330027, 0, 1},
                            {0x0023000d, 0, 1}, {0x00230044, 0, 1}, {0x001f0027, 0, 1}};
  /* 22629C keeps MOT1990 but selects SEQ1998: its paired local
  * 33/1F cues are at38, whereas SEQ1994 and199C author39. Validate
  * the complete selected table, including cues not reached yet. */
  if (o->sequence_offset == w(o->resource + 0x1998)) {
    records[2][0] = 0x00330026u;
    records[5][0] = 0x001f0026u;
  }
  const unsigned i = o->record_index;
  const size_t n = o->resource_bytes, s = o->sequence_offset;
  if (s > n || n - s < 0x20 || memcmp(o->resource + s, "SEQ\0", 4) || h(o->resource + s + 0xe) != 6)
    return 0;
  const unsigned off = h(o->resource + s + 0xc);
  if (off > n - s || 72 > n - s - off || memcmp(o->resource + s + off, records, sizeof(records)) ||
      memcmp(m->pending_sound.sequence_record, records[i], 12))
    return 0;
  return o->source_program == (records[i][0] >> 16) && o->source_bank == records[i][2] &&
         o->program == o->source_program && o->bank == o->source_bank;
}
