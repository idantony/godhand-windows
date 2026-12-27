/* Both original placed-enemy variant1 exits release the existing C1.
 * The Move cursor is frame-local; the actor keeps the actual producer
 * snapshot. No replacement death clip or defeat/drop ledger is invented. */
static int r600_exit_released_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!a || !e || !m || !p || s->runtime.entry != e || m != &a->motion.motion ||
      s->runtime.timers != &a->timers || e->object.view.bytes != p || half(p + 0x2f4) != 0x202 ||
      p[0x2f7] != 1 || p[0x2f6] < 1 || p[0x2f6] > 4 || half(p + 0x54a) ||
      (!gh_r600_reinforcement_resource_state(&m->b, !!(word(p + 0x250) & 0x80000000u)) &&
       !gh_r600_initial_resource_state(&m->b, !!(word(p + 0x250) & 0x80000000u))) || !m->bound ||
      !m->complete || !m->sequence_valid || m->original_call.complete ||
      m->motion.bytes != e->resource.bytes || m->motion.size != e->resource.file_extent ||
      /*208BE0 recomputes617 from old16D4 bit21 every Move. The source
     * snapshot and release fields persist;617 is restored by this frame's
     *25F1F0 and belongs only to its actual retirement/marked checks. */
      p[0x531] != 0xff || !(half(p + 0x62c) & 4u) || (word(p + 0x16d4) & 0x101000u))
    return 0;
  if (gh_enemy_r600_void_death(m->b.model) && m->motion.offset == a->r600_void_death.motion &&
      m->sequence_offset == a->r600_void_death.sequence &&
      m->start_frame_bits == a->r600_void_death.start && m->blend_frames == a->r600_void_death.blend &&
      m->flags == a->r600_void_death.flags)
    return 1;
  return gh_enemy_r600_wall_timeout_death(m->b.model) &&
         m->motion.offset == a->r600_wall_timeout_death.motion &&
         m->sequence_offset == a->r600_wall_timeout_death.sequence &&
         m->start_frame_bits == a->r600_wall_timeout_death.start &&
         m->blend_frames == a->r600_wall_timeout_death.blend &&
         m->flags == a->r600_wall_timeout_death.flags;
}
static int r600_exit_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if (!s || !a || s->enemy != a || s->stage != 8 || s->dispatch_pc != 0x25e600 ||
      s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 || s->death_fade_phase != 10)
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return r600_exit_released_motion(s, p) && p[0x617] == 1 && word(p + 0x2f4) == 0x1030202u &&
         !(word(p + 0x16d4) & 0x101002u) && (word(p + 0x16d0) & 0x30000u) == 0x30000u &&
         isfinite(number(word(p + 0x600))) && number(word(p + 0x600)) <= 0 &&
         isfinite(number(word(p + 0x24c))) && number(word(p + 0x24c)) == 0;
}
static int r600_exit_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  if (!a || !p || s->stage != 8 || s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 ||
      s->death_phase != 1 || s->death_fade_phase != 11 || s->substate67_stage != 17 ||
      word(p + 0x2f4) != 0x1040202u || !(word(p + 0x250) & 0x80000000u) ||
      !r600_exit_released_motion(s, p) || p[0x617] != 1 || (word(p + 0x16d4) & 0x101002u) ||
      a->hitareas.created[0] || word(p + 0x698) || a->solids.unit || a->tail.springs_ready ||
      a->tail.spring_records.pointer || word(p + 0x1860))
    return 0;
  return isfinite(number(word(p + 0x600))) && number(word(p + 0x600)) <= 0 &&
         isfinite(number(word(p + 0x24c))) && number(word(p + 0x24c)) == 0;
}
