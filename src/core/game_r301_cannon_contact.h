#ifndef GH_GAME_R301_CANNON_CONTACT_H
#define GH_GAME_R301_CANNON_CONTACT_H
#include "game_om_factory.h"
#include "game_actor_motion.h"
#include "game_effect_create.h"
#include <string.h>
const gh_om_object *gh_om_r301_ball_sound_owner(const gh_actor_model *, const gh_om_factory **);
/* Synchronous native call receipt; never a room/program permission alone. */
typedef struct gh_r301_cannon_contact {
  const gh_actor_model *player;
  const gh_title_player_view *view;
  const gh_om_factory *factory;
  const gh_om_object *ball;
  const uint32_t *mode, *flags;
  const unsigned *phase, *cursor, *pool, *round_ball, *stage;
  const gh_effect_create_call *effect;
  const gh_motion_sound_request *sound;
  uint16_t hp;
} gh_r301_cannon_contact;
static inline int gh_r301_cannon_contact_source(const gh_actor_model *m)
{
  const gh_r301_cannon_contact *r = m ? m->r301_cannon_contact : NULL;
  if (!r || r->player != m || !r->view || r->view->bytes != m->root.bytes ||
      r->view->alias_f0 != m->root.alias_f0 || !m->work || m->work->room != 0x301 ||
      m->native_identity != m || !m->ready || !m->parts_ready || !m->root.bytes || m->root.size < 0x54c ||
      !r->hp || !r->mode || *r->mode != 2 || !r->phase || *r->phase != 15 || !r->cursor ||
      *r->cursor >= 5 || !r->pool || *r->pool >= 5 || !r->round_ball ||
      r->round_ball[*r->cursor] != *r->pool || !r->flags || !(*r->flags & 4) || !r->stage || !r->ball ||
      !r->factory)
    return 0;
  uint16_t hp;
  memcpy(&hp, m->root.bytes + 0x54a, 2);
  if (hp != r->hp || (int16_t)hp <= 0)
    return 0;
  gh_actor_model *bm = NULL;
  const gh_om_factory *f = NULL;
  return !gh_om_factory_model_at((gh_om_factory *)r->factory, r->ball->handle, &bm) && bm &&
         gh_om_r301_ball_sound_owner(bm, &f) == r->ball && f == r->factory;
}
static inline int gh_r301_cannon_damage_sound(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!gh_r301_cannon_contact_source(m))
    return 0;
  const gh_r301_cannon_contact *r = m->r301_cannon_contact;
  return *r->stage == 1 && q == r->sound && q->model == m && q->actor == r->view && !q->other_actor &&
         !q->part && q->bank == 0 && q->program == 0x123 && !q->argument7 && !q->argument8 &&
         !q->sequence_owner;
}
static inline int gh_r301_cannon_damage_effect(const gh_actor_model *m, const gh_effect_create_call *c)
{
  if (!gh_r301_cannon_contact_source(m))
    return 0;
  const gh_r301_cannon_contact *r = m->r301_cannon_contact;
  const gh_actor_part *part = NULL;
  return *r->stage == 0 && c == r->effect && !gh_actor_model_part_at(m, 4, &part) && part->alias_f0 &&
         !c->request.bank && c->request.index == 3 && !c->request.actor && c->request.mode == -1 &&
         c->request.selector == -1 && !c->attachment_selector && c->configuration_model == m &&
         c->configuration_positioned && !c->configuration_positioned_yaw &&
         c->configuration_scale_explicit && c->configuration_nested_scale == 0x3f800000u &&
         !memcmp(c->configuration_positioned_position, part->alias_f0, 12);
}
#endif
