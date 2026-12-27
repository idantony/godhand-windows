/* 28626C: once the genuine R606 green offer has been collected,
 * EMA2 requests local5D before binding its MT-selected E0/E8/F0 recovery.
 * Its preceding108 C1 is retained only for the synchronous birth check. */
static int r606_ema2_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!v || !e || o || !v->source_owner || !v->direct_request || v->part_index != -1 || !m->work ||
      m->work->room != 0x606 || !gh_enemy_entry_model_is_registered_heavy(m) ||
      !gh_enemy2a2_is_later_entry(&e->request, 0x606) || e->request.object_kind != 0x2a2 ||
      e->request.dependency_kind != 0x2a2 || e->request.entry_number != 14 || e->request.appearance ||
      e->request.flags || e->request.dependency_flags || e->resource.kind != 0x2a2 ||
      !e->resource.file_extent_known || e->resource.file_extent != 778784u ||
      e->resource.file_extent > e->resource.size || v->requested_program != 0x5d ||
      v->info.program != 0x5d || v->requested_bank != v->info.bank || v->variants)
    return 0;
  int32_t bank = -1;
  if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x2a2, &bank) || bank <= 0 || v->info.bank != bank)
    return 0;
  if (v->registered_finite_voice) {
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 778784u ||
        !same_finite_source(&v->finite_source, &e->resource.source) ||
        gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, v->finite_resource,
                                        v->finite_resource_bytes))
      return 0;
  } else {
    const gh_actor_motion *t = m->motion_owner;
    const uint8_t *p = m->root.bytes;
    const gh_motion_sound_request *q = v->request_key;
    if (!p || m->root.size < 0x15c8 || w(p + 0x2f4) != 0x60000u || !(w(p + 0x15b0) & 4u) || w(p + 0x15c4) ||
        w(p + 0x560) != 0x3d0 || !t || t->b.model != m || t->b.work != m->work ||
        t->b.resource != e->resource.bytes || t->b.resource_bytes != 778784u ||
        t->b.borrowed_resource_owner || t->b.borrowed_resource_entry || t->b.borrowed_resource_pools ||
        t->b.borrowed_resource_handle || t->b.borrowed_resource_snapshot_known || !t->bound ||
        !t->complete || !t->sequence_valid || t->motion.offset != 0x9ece0u ||
        t->sequence_offset != 0xa0520u || t->motion.frames != 57u || t->start_frame_bits ||
        t->blend_frames != 10 || t->flags || !q || q->model != m || q->actor != &e->object.view ||
        q->other_actor || q->part || q->bank != 1 || q->program != 0x5d || q->argument7 || q->argument8 ||
        q->sequence_owner || q->sequence_record_index || q->sequence_surface)
      return 0;
    const gh_actor_motion_invocation *c = &t->original_call;
    if (!c->complete || !c->release_previous || c->model != m || c->work != m->work ||
        c->resource != e->resource.bytes || c->resource_bytes != 778784u ||
        c->motion_offset != t->motion.offset || c->candidate_offset != t->sequence_offset ||
        c->start_frame_bits || c->blend_frames != 10 || c->flags)
      return 0;
    for (unsigned i = 0; i < 12; i++)
      if (q->sequence_record[i])
        return 0;
  }
  const uint32_t exact[12] = {(uint32_t)bank | 0x005d0000u,
                              0x022d0003u,
                              0x250u,
                              0x200000u,
                              0x640064u,
                              0x5a0040u,
                              0,
                              0x30000u,
                              0x85u,
                              0x401u,
                              0xffffu,
                              0};
  return !memcmp(v->descriptor, exact, 48) &&
         (!sample || (w(sample) == 0x27a0u && w(sample + 4) == 11025u && w(sample + 8) == 0x5fcb80ffu &&
                      !w(sample + 12)));
}
