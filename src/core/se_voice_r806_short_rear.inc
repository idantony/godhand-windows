/* EM56 is not in normalize's local-footstep table. Keep the original
 * AA/AC/B9/B6/B0 CORE surfaces and their established full SES/PCM proof. */
static int r806_short_rear_walk_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                      const uint8_t *sample)
{
  if (!v || v->direct_request || v->part_index != -1 || v->requested_bank || v->info.bank ||
      !core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = v->model ? v->model->motion_owner : NULL;
  if (!m || !gh_em56_short_rear_call(m) || !o || o->model != v->model ||
      v->request_key != &m->pending_sound || o->resource != m->b.resource ||
      o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
      o->source_bank || o->bank || o->source_program != 0xaa || o->source_flags || o->variations ||
      o->program != v->requested_program ||
      gh_actor_sequence_core_footstep_base(o) != v->requested_program || o->record_index >= 5)
    return 0;
  static const uint32_t records[5][3] = {
      {0x00aa000b, 0, 0}, {0x00aa0015, 0, 0}, {0x00aa0017, 0, 0}, {0x00aa0023, 0, 0}, {0x00aa002c, 0, 0}};
  return literal_pending_sound_row_at(m, 40, 5, o->record_index, records[o->record_index]);
}
