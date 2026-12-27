/* Original EMA3.DAT130:39-frame fall, sole COREB4 atframe21.
 * Registered R408 EMA7 behavior borrows EMA3's actual MD0 resource. */
static int r408_ema3_death_sound_owner(const gh_actor_model *model)
{
  return model && model->work && model->work->room == 0x408 && model->enemy_entry &&
         gh_enemy_entry_model_is_registered_heavy(model) &&
         gh_enemy2a2_is_r408_entry(&model->enemy_entry->request, 0x408) &&
         h(model->root.bytes + 0x2fe) == 0x2a3 && w(model->root.bytes + 0x564) == 0x2a7 &&
         model->enemy_entry->resource.kind == 0x2a3 && model->enemy_entry->resource.file_extent_known &&
         model->enemy_entry->resource.file_extent == 544352u;
}
static int r408_ema3_death_b4_birth(const gh_actor_model *model, const gh_sequence_sound_proof *o,
                                    const gh_motion_sound_request *key)
{
  if (!r408_ema3_death_sound_owner(model) || !o || o->model != model || o->source_bank ||
      o->source_program != 0xb4 || o->source_flags || o->variations || o->record_index)
    return 0;
  const gh_actor_motion *m = model->motion_owner;
  const gh_object_view *r = &model->enemy_entry->resource;
  if (!m || key != &m->pending_sound || w(model->root.bytes + 0x2f4) != 0x10102u ||
      h(model->root.bytes + 0x54a) || m->b.model != model || m->b.work != model->work ||
      m->b.resource != r->bytes || m->b.resource_bytes != r->file_extent || !m->bound || !m->complete ||
      !m->sequence_valid || m->motion.bytes != r->bytes || m->motion.size != r->file_extent ||
      m->motion.frames != 39 || m->motion.offset != w(r->bytes + 0x130) ||
      m->sequence_offset != w(r->bytes + 0x134) || m->motion.offset != 0x6e520 ||
      m->sequence_offset != 0x6fc20 || m->flags || m->start_frame_bits || m->blend_frames != 5 ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known || o->resource != r->bytes ||
      o->resource_bytes != r->file_extent || o->sequence_offset != m->sequence_offset)
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  const uint32_t literal[3] = {0x00b40015u, 0, 0};
  return c->complete && c->release_previous && c->model == model && c->work == model->work &&
         c->resource == r->bytes && c->resource_bytes == r->file_extent &&
         c->motion_offset == m->motion.offset && c->candidate_offset == m->sequence_offset &&
         !c->start_frame_bits && c->blend_frames == 5 && !c->flags &&
         literal_pending_sound_row_at(m, 0x20, 1, 0, literal);
}
/* The signed request retains its real handle and resource epoch through
 * later death phases. Do not require the birth C1/phase again for PCM tail. */
static int r408_ema3_death_b4_finite(const struct voice *v)
{
  if (!v->registered_r408_ema3_death || !r408_ema3_death_sound_owner(v->model) || v->part_index != -1 ||
      v->direct_request || v->requested_bank || v->requested_program != 0xb4 ||
      v->model->enemy_entry->handle != v->r408_ema3_death_handle || !v->finite_source_known)
    return 0;
  const gh_object_view *r = &v->model->enemy_entry->resource;
  return v->sequence_resource == r->bytes && same_finite_source(&v->finite_source, &r->source) &&
         r->source.owner &&
         !gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent);
}
