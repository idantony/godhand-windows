/* The same Move reaches2714E8 after290770 consumed the mark and
 * unlinked the manager.4461FC selects2714A0:1860 is factory zero.
 * This is the ordinary Give07/3 receipt, distinct from the Take19 tail. */
static int r703_square_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  const uint8_t *selector = s ? elf_span(s->elf, s->elf_bytes, 0x4461fc, 4) : NULL;
  if (!e || !p || !m || s->runtime.entry != e || m != &a->motion.motion ||
      s->runtime.timers != &a->timers || e->object.view.bytes != p ||
      m->b.model != &e->initialize.model.model || m->b.model->motion_owner != m || m->b.work != e->b.work ||
      !gh_enemy_entry_model_has_r703_death_tail_resource(m->b.model) || s->stage != 8 ||
      s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != 11 || s->substate67_stage != 17 || !selector || word(selector) != 0x2714a0 ||
      word(p + 0x2f4) != 0x40202u || !(word(p + 0x250) & 0x80000000u) ||
      (word(p + 0x16d4) & 0x101002u) != 2u || half(p + 0x54a) || !word(p + 0x17ac) ||
      word(p + 0x17ac) > 3 || word(p + 0x17b4) != 3 || word(p + 0x17a4) < 3 || word(p + 0x17a8) < 3 ||
      p[0x17c3] || p[0x531] != 255 || !(half(p + 0x62c) & 4u) || a->hitareas.created[0] ||
      word(p + 0x698) || a->solids.unit || a->tail.springs_ready || a->tail.spring_records.pointer ||
      word(p + 0x1860) || e->object.view.initial_memory != GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known || m->original_call.complete ||
      !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 5 ||
      m->flags || half(p + 0x434) || !p[0x436] || m->step_stage || m->sequence_stage ||
      m->sequence_pending || m->motion.bytes != e->resource.bytes ||
      m->motion.size != e->resource.file_extent)
    return 0;
  for (unsigned row = 0x1760; row <= 0x1768; row += 8) {
    const unsigned frames = row == 0x1760 ? 42u : 40u;
    if (m->motion.frames == frames && m->motion.offset == word(e->resource.bytes + row) &&
        m->sequence_offset == word(e->resource.bytes + row + 4) &&
        number(word(p + 0x430)) == (float)(frames - 1u))
      return 1;
  }
  return 0;
}
