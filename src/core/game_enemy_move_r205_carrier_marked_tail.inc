/*446220/446224->2714A0 did not allocate1860. The same Move reaches
 *2714E8 after the real mark/unlink and physical collider cleanup. */
static int r205_carrier_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  const uint8_t *leaf = s&&p ? elf_span(s->elf, s->elf_bytes, word(p+0x564)==0x229?0x446224:0x446220, 4) : NULL;
  if (!e || !m || !p || !leaf || word(leaf) != 0x2714a0 || s->runtime.entry != e ||
      m != &a->motion.motion || s->runtime.timers != &a->timers || e->object.view.bytes != p ||
      m->b.model != &e->initialize.model.model || e->initialize.model.model.motion_owner != m ||
      m->b.work != e->b.work || (!gh_enemy_entry_model_has_r205_carrier_death_tail_resource(m->b.model)&&
       !gh_enemy_entry_model_has_r301_guard_death_tail_resource(m->b.model)) ||
      !same_wait_resource(s, e) || s->stage != 8 || s->dispatch_pc != 0x25e600 ||
      s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 || s->death_fade_phase != 11 ||
      s->substate67_stage != 17 || !(word(p + 0x250) & 0x80000000u) ||
      (word(p + 0x16d4) & 0x101002u) != 2u || p[0x531] != 0xff || !(half(p + 0x62c) & 4u) ||
      a->hitareas.created[0] || word(p + 0x698) || a->solids.unit || a->tail.springs_ready ||
      a->tail.spring_records.pointer || word(p + 0x1860) || a->timers.held ||
      (e->request.object_kind==0x270 ? !gh_enemy_timers_loose_chain_is_registered(&a->timers)
                                     : a->timers.loose!=NULL) ||
      a->timers.room_weapon_handle || a->timers.room_weapon_factory || a->timers.room_weapon_stage ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known || m->original_call.complete ||
      !m->bound || !m->complete || !m->sequence_valid || !m->motion.frames || m->start_frame_bits ||
      m->blend_frames != 5 || m->flags != 2u * p[0x17c3] || half(p + 0x434) != m->flags || !p[0x436] ||
      (m->motion.flags & 1u) || m->motion.bytes != e->resource.bytes ||
      m->motion.size != e->resource.file_extent || number(word(p + 0x430)) != (float)(m->motion.frames - 1))
    return 0;
  const uint8_t *r = e->resource.bytes;
  return (m->motion.frames == 41 && m->motion.offset == word(r + 0x338) &&
          m->sequence_offset == word(r + 0x33c) && half(p + 0x3ac) == 8) ||
         (m->motion.frames == 39 && m->motion.offset == word(r + 0x340) &&
          m->sequence_offset == word(r + 0x344) && half(p + 0x3ac) == 0x208);
}
