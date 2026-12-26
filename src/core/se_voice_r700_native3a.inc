/*22C1A8 has no direct cue: both normal/rank5 SEQs author local22@28. */
static int r700_native3a_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                               const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x700 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank != 1 || v->info.bank <= 0 || v->requested_program != 0x22 ||
      v->info.program != 0x22 || v->variants || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->resource.kind != 0x276 || e->resource.file_extent != 5777856u || e->initialize.model.occurrence ||
      model->part_count != 33 || m->b.model != model || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  const gh_late_boss *profile = gh_late_boss_placement(&e->request, 0x700);
  if (!profile || profile->dependency != 0x276 ||
      w(v->descriptor) != (0x00220000u | (uint16_t)v->info.bank))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  static const uint32_t pcm[] = {0x186a0, 0x4e20, 0x5fcb80ff, 0};
  if (hash != UINT64_C(0x6f62b9ceb4ac428c) || (sample && memcmp(sample, pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || v->request_key != &m->pending_sound || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames != 3 || model->root.bytes[0x17c3] > 1 ||
      m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0) ||
      m->motion.offset != w(e->resource.bytes + 0x22e0) ||
      (m->sequence_offset != w(e->resource.bytes + 0x22e4) &&
       m->sequence_offset != w(e->resource.bytes + 0x22e8)) ||
      o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->record_index || o->source_bank != 1 || o->bank != 1 || o->source_program != 0x22 ||
      o->program != 0x22 || o->source_flags || o->variations)
    return 0;
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) &&
         actual.resource == o->resource && actual.resource_bytes == o->resource_bytes &&
         actual.sequence_offset == o->sequence_offset && !actual.record_index &&
         !memcmp(m->pending_sound.sequence_record,
                 (const uint8_t[]){28, 0, 0x22, 0, 0, 0, 0, 0, 1, 0, 0, 0}, 12);
}
