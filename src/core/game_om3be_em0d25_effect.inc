/* 1B955C/1BA3CC: one registered subtype13, two original collision routes. */
int gh_om3be_em0d25_impact_request(const gh_actor_model *m, const uint32_t xyz[3], uint32_t yaw)
{
  const gh_om_factory *factory = NULL;
  const gh_om_object *o = gh_om3be_em0d25_registered_owner(m, &factory);
  if (!o || !xyz || yaw)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_om_frame_state *f = s->projectile_effect_frame;
  return s->stage == 9 && f && f->bound && f->runtime_bound && !f->complete && f->factory == factory &&
         f->object == o && f->handle == o->handle && f->entry == 0x1b92f0 && f->phase == 1 &&
         f->special_phase == 5 && f->runtime.init == s->common.bindings->init && !o->view.bytes[0x2f4] &&
         !memcmp(xyz, f->projectile_impact, 12);
}
int gh_om3be_em0d25_effect_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_om_object *o = gh_om3be_em0d25_registered_owner(m, NULL);
  if (!o || !c || c->identity != c || !c->active || c->complete || c->request.bank != 0x58 ||
      c->request.selector != -1 || c->configuration_model || c->attachment_selector ||
      c->configuration_nested_group || c->configuration_nested_scale || c->configuration_nested_flags ||
      c->configuration_scale_explicit)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  if (c->request.index == 0x40)
    return s->stage == 7 && c == &s->launch_effect && c->request.actor == &o->view && !c->request.mode &&
           !c->configuration_positioned;
  return c->request.index == 0x41 && !c->request.actor && c->request.mode == -1 &&
         c->configuration_positioned == 1 && !c->configuration_positioned_yaw &&
         gh_om3be_em0d25_impact_request(m, c->configuration_positioned_position, 0);
}
