/* 271410 indexes 4461D0 by the live dependency. All three EM0B rows
 * skip spring allocation. 2714E8 still checks +1860 after 290770. */
static int r300_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !p || !m || s->runtime.entry != e || m != &a->motion.motion ||
      s->runtime.timers != &a->timers || e->object.view.bytes != p ||
      m->b.model != &e->initialize.model.model || m->b.model->motion_owner != m || m->b.work != e->b.work ||
      !gh_enemy_entry_model_has_r300_death_tail_resource(m->b.model) || s->stage != 8 ||
      s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != 11 || s->substate67_stage != 17 || (word(p + 0x16d4) & 0x101002u) != 2 ||
      p[0x531] != 0xff || !(half(p + 0x62c) & 4u) || a->hitareas.created[0] || word(p + 0x698) ||
      a->solids.unit || a->tail.springs_ready || a->tail.spring_records.pointer || word(p + 0x1860) ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known || m->original_call.complete ||
      !m->bound || !m->complete || !m->sequence_valid || !m->motion.frames || m->start_frame_bits ||
      m->blend_frames != 5 || m->flags != 2u * p[0x17c3] || half(p + 0x434) != m->flags || !p[0x436] ||
      m->motion.bytes != e->resource.bytes || m->motion.size != e->resource.file_extent ||
      number(word(p + 0x430)) != (float)(m->motion.frames - 1))
    return 0;
  const uint8_t *leaf = elf_span(s->elf, s->elf_bytes, 0x4461d0 + 4 * (word(p + 0x564) - 0x214), 4);
  if (!leaf || word(leaf) != 0x2714a0)
    return 0;
  const unsigned id = e->request.entry_number;
  const unsigned rows[][2] = {{0x338, 0x340}, {0xacc, 0xad4}, {0x1338, 0x1340}};
  const unsigned frames[][2] = {{41, 39}, {56, 61}, {55, 36}};
  for (unsigned n = 0; n < 2; n++) {
    const uint8_t *r = e->resource.bytes + rows[id][n];
    if (m->motion.frames == frames[id][n] && m->motion.offset == word(r) &&
        m->sequence_offset == word(r + 4))
      return 1;
  }
  return 0;
}
