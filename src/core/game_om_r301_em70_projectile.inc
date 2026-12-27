#include "game_om_r301_em70_projectile.h"
#include "game_enemy_r301_em70_shot.h"
const gh_om_object *gh_om3be_r301_em70_registered_owner(const gh_actor_model *m,
                                                        const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = registered_3be_model(m, &f);
  if (!o || !m->work || m->work->room != 0x301)
    return NULL;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_object_view *r = &s->em70_resource;
  if (s->stage < 7 || !gh_om3be_r301_em70_launch_index(s->em70_type) || !s->em70_shooter ||
      s->shooter != &s->em70_shooter->object.view || w(o->view.bytes + 0x610) != s->em70_type ||
      r->kind != 0x270 || !r->file_extent_known || r->file_extent != 5085312u || r->file_extent > r->size ||
      !r->source.owner ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return NULL;
  const gh_effect_create_call *c = &s->launch_effect;
  if (!c->active || c->request.actor != &o->view || c->request.bank != 0xc8 ||
      c->request.index != gh_om3be_r301_em70_launch_index(s->em70_type) || c->request.mode ||
      c->request.selector != -1 || (s->stage >= 8 && !c->complete))
    return NULL;
  if (factory)
    *factory = f;
  return o;
}
int gh_om3be_r301_em70_launch_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_om_object *o = gh_om3be_r301_em70_registered_owner(m, NULL);
  const gh_om3be_state *s = o ? (const gh_om3be_state *)o->initialization : NULL;
  return s && s->stage == 7 && c == &s->launch_effect && c->active && !c->complete;
}
gh_scene_placement_status gh_om3be_launch_r301_em70_001bb548(gh_om3be_state *s, const gh_enemy_entry *e,
                                                             const float origin[3], const float velocity[3],
                                                             unsigned heat,
                                                             const gh_effect_create_bindings *effects)
{
  if (!s || !e || !effects || s->stage < 6 || s->stage > 9 || !gh_enemy_r301_em70_shot_source(e) ||
      s->common.model.work != e->b.work || s->common.model.pools != e->b.pools ||
      registered_3be_model(&s->common.model, NULL) != s->common.object)
    return GH_PLACE_ARGUMENT;
  const unsigned type = w(e->object.view.bytes + 0x564) - 0x26au;
  if (!gh_om3be_r301_em70_launch_index(type))
    return GH_PLACE_ARGUMENT;
  if (!s->em70_type) {
    s->em70_shooter = e;
    s->em70_resource = e->resource;
    s->em70_type = (uint8_t)type;
  }
  if (s->em70_type != type || s->em70_shooter != e || s->em70_resource.bytes != e->resource.bytes ||
      s->em70_resource.source.generation != e->resource.source.generation)
    return GH_PLACE_ARGUMENT;
  return gh_om3be_launch_001bb548(s, &e->object.view, origin, velocity, heat, type, effects);
}
