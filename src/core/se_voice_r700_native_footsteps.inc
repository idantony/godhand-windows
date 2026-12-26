/* Original14F sound normalization maps native276's literal AA/AE
 * to its EM75 local17. The issued own C1, not the newly selected action
 * byte or current rank, determines the genuine sequence source. */
static int r700_native_footstep_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                      const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_late_boss *profile = gh_late_take_profile(model);
  if (!m || !e || !profile || profile->dependency != 0x276 || m->b.model != model ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank != 1 || v->info.bank != 1 ||
      v->requested_program != 17 || v->info.program != 17 || v->variants)
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  const uint32_t pcm[4] = {0x380d0, 0x4650, 0x5fcb80ff, 0};
  if (hash != UINT64_C(0x235ab4ea801d3d35) || w(v->descriptor) != 0x00110001u ||
      (sample && memcmp(sample, pcm, 16)))
    return 0;
  /* The successfully captured source/sample receipt remains finite across
  * real C1 replacement; ordinary source epoch/age/detach guards still run. */
  if (v->registered_finite_voice)
    return 1;
  if (!o || !gh_r700_native_own_call_row(m) || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_bank || o->bank != 1 ||
      (o->source_program != 0xaa && o->source_program != 0xae) || o->program != 17 || o->source_flags ||
      o->variations)
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) || actual.resource != o->resource ||
      actual.resource_bytes != o->resource_bytes || actual.sequence_offset != o->sequence_offset ||
      actual.record_index != o->record_index)
    return 0;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32)
    return 0;
  const unsigned off = h(e->resource.bytes + seq + 12), count = h(e->resource.bytes + seq + 14);
  if (off < 32 || off > n - seq || count > (n - seq - off) / 12 || o->record_index >= count)
    return 0;
  const uint8_t *record = e->resource.bytes + seq + off + 12 * o->record_index;
  return h(record + 2) == o->source_program && !w(record + 4) && !w(record + 8) &&
         !memcmp(record, m->pending_sound.sequence_record, 12);
}
