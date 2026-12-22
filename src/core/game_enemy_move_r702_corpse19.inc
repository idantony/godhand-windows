#include "game_actor_motion_r702_corpse19.h"
static int r702_corpse19_landed(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      s->runtime.hitareas != &s->enemy->hitareas || invalid_registered_motion_witness(s) ||
      !gh_enemy_r702_corpse19_retained(s->enemy, s->player) || s->enemy->r702_corpse19.stage != 2 ||
      half(p + 0x2f4) != 0x1301 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (!p[0x2f6] && s->state1_phase <= 6)
    return half(p + 0x3ac) == 8 && m->blend_frames == 5 && !m->start_frame_bits &&
           m->flags == 2u * p[0x17c3] && completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0x17b0) || bound_recovery_row(s, 0x17b8));
  if (s->state1_phase == 7) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    const size_t row = s->reaction_resource_offset;
    return (row == 0x1798 || row == 0x17a0) &&
           (!c->active || (recovery_call_has_row(s, row) && c->next.model == m->b.model &&
                           c->next.work == s->runtime.entry->b.work &&
                           c->next.resource_bytes == m->b.resource_bytes && !c->start_frame_bits &&
                           c->blend_frames == 3 && c->flags == 2u * p[0x17c3] && c->release_previous));
  }
  return gh_r702_corpse19_bound(m);
}
