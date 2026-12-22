#include "game_actor_motion_r702_armed_body_death.h"
/*443AC0[228-205] ->25E8A0: normal338/340 standing death, exactly
 * one choice draw. Keep the real OM361 drop in25E630, before this leaf. */
static int r702_armed_body_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_enemy_r702_armed_body_retained(s->enemy) ||
      invalid_registered_motion_witness(s) || p[0x17c3] || p[0x2f7] ||
      (half(p + 0x2f4) != 2 && half(p + 0x2f4) != 0x202))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (half(p + 0x2f4) == 2 && !p[0x2f6] && s->death_phase <= 2 && bound_recovery_row(s, 0x3e4) &&
      completed_registered_motion_call(s, 0, 10, 0))
    return 1;
  if (gh_r702_armed_body_bound_death(m))
    return 1;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (s->death_phase == 2 && c->active && !c->complete &&
      (s->reaction_resource_offset == 0x338 || s->reaction_resource_offset == 0x340) &&
      gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m,
                                                 (unsigned)s->reaction_resource_offset,
                                                 (unsigned)s->reaction_resource_offset + 4, 0, 5, 0, 1))
    return 1;
  /*25F1F0 releases C1 after the real final sample. Retain its own source. */
  /*Services resets the frame-local Move after a returned25F1F0 frame.
   *The persistent Give2E receipt above validates the current resource owner,
   *identity and generation; wait_resource cannot survive that frame boundary.
   *Keep the exact released nonloop terminal338/340 C1 as the corpse witness. */
  return half(p + 0x2f4) == 0x202 && m->motion.bytes == s->runtime.entry->resource.bytes &&
         m->motion.size == s->runtime.entry->resource.file_extent && m->bound && m->complete &&
         m->sequence_valid && !m->original_call.complete && (word(p + 0x16d4) & 0x101002u) == 2u &&
         p[0x531] == 0xff && (half(p + 0x62c) & 4u) && p[0x436] && m->motion.frames &&
         !(m->motion.flags & 1u) && number(word(p + 0x430)) == (float)(m->motion.frames - 1) &&
         gh_r702_armed_body_death_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                             m->start_frame_bits, m->blend_frames, m->flags);
}
