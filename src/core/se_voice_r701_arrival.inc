/* Original EM1D SEQ420 record4/frame50 resolves EM2A local40.
 * The actual bank number is assigned by SeBank, not fixed to bank1. */
static int r701_arrival_local40(const struct voice *v, const gh_sequence_sound_proof *origin,
                                const uint8_t *sample)
{
  const uint8_t *d = v->descriptor;
  const gh_actor_model *model = v->model;
  if (!model || v->direct_request || v->part_index != -1 || v->requested_bank < 1 ||
      v->requested_bank != v->info.bank || v->requested_program != 40 || v->info.program != 40 ||
      v->variants || w(d) != ((40u << 16) | (uint16_t)v->info.bank) || w(d + 4) != 0x00280011u ||
      w(d + 8) != 0x250u || w(d + 12) != 0x200000u || w(d + 16) != 0x7f007fu || w(d + 20) != 0x5a0040u ||
      w(d + 24) != 0xc8ff38u || w(d + 28) != 0x30000u || w(d + 32) != 0x10085u || w(d + 36) != 0x401u ||
      w(d + 40) != 0xffffu || w(d + 44) ||
      (sample &&
       (w(sample) != 0x3890u || w(sample + 4) != 11025u || w(sample + 8) != 0x5fcb80ffu || w(sample + 12))))
    return 0;
  /* finite_voice_owner and its captured source epoch remain active on update. */
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_actor_motion *m = model->motion_owner;
  if (!e || !m || !model->work || model->work->room != 0x701 ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) || e->request.object_kind != 0x21d ||
      e->request.dependency_kind != 0x203 || e->request.appearance != 2 || e->request.entry_number != 1 ||
      !gh_enemy_entry_model_has_registered_resource(model) || w(model->root.bytes + 0x564) != 0x22a ||
      w(model->root.bytes + 0x2f4) != 0x17100u || model->root.bytes[0x17c3] ||
      v->request_key != &m->pending_sound || !origin || origin->model != model ||
      origin->source_bank != 1 || origin->bank != 1 || origin->source_program != 40 ||
      origin->program != 40 || origin->source_flags || origin->variations || origin->record_index != 4 ||
      origin->resource != e->resource.bytes || origin->resource_bytes != e->resource.file_extent ||
      origin->sequence_offset != m->sequence_offset || e->resource.file_extent < 0x424 ||
      m->motion.offset != w(e->resource.bytes + 0x41c) ||
      m->sequence_offset != w(e->resource.bytes + 0x420) || m->start_frame_bits || m->blend_frames != 10 ||
      m->flags || !m->bound || !m->complete || !m->sequence_valid)
    return 0;
  const gh_actor_motion_invocation *call = &m->original_call;
  if (!call->complete || call->model != model || call->work != e->b.work ||
      call->resource != e->resource.bytes || call->resource_bytes != e->resource.file_extent ||
      call->motion_offset != m->motion.offset || call->candidate_offset != m->sequence_offset ||
      call->start_frame_bits || call->blend_frames != 10 || call->flags || !call->release_previous)
    return 0;
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) && actual.record_index == 4 &&
         h(m->pending_sound.sequence_record) == 50 && actual.source_bank == 1 &&
         actual.source_program == 40 && !actual.source_flags && !actual.variations && actual.bank == 1 &&
         actual.program == 40;
}
