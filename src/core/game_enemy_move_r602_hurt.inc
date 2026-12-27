#include "game_actor_motion_r602_em64_hurt.h"
#include "game_enemy_r602_em64_hurt.h"
/* Original 24C7BC: retain the paid incoming C1 until the one MT%3
 * choice is bound; later frames authenticate the actual own short hurt. */
static int r602_front_hurt(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!s || !s->enemy || !m || s->runtime.entry != &s->enemy->entry || m != &s->enemy->motion.motion ||
      !p || !m->b.model || m->b.model->root.bytes != p || !gh_r602_em64_hurt_paid(&m->b))
    return 0;
  if (p[0x2f6] || s->state1_phase >= 8)
    return gh_r602_em64_hurt_row(m) != 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (s->state1_phase == 7 && c->active && !c->complete) {
    const unsigned row = s->reaction_resource_offset;
    return row >= 0x3300 && row <= 0x3310 && !(row & 7u) &&
           gh_actor_motion_matches_pending_enemy_call(&s->enemy->entry, c, m, row, row + 4, 0, 2, 0, 1);
  }
  return gh_late_square_post(m);
}
int gh_enemy_r602_em64_hurt_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  static const uint8_t zero[12] = {0};
  return s && q && q == &s->reaction_sound && s->pending_ai_pc == 0x24c3c8 && s->state1_phase == 8 &&
         r602_front_hurt(s, m->root.bytes) && gh_r602_em64_hurt_row(m->motion_owner) && q->model == m &&
         q->actor == &e->object.view && !q->other_actor && !q->part && q->bank == 1 && q->program == 0 &&
         !q->argument7 && !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !memcmp(q->sequence_record, zero, 12) && !q->sequence_surface;
}
