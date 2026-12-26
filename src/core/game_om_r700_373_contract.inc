int gh_om_r700_373_effect_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_om_object *o = gh_om_r700_373_registered_owner(m, NULL);
  if (!o || !c || !c->active || c->identity != c)
    return 0;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  const uint8_t *p = o->view.bytes;
  if (p[0x2f4] || p[0x2f5] != 0x12 || p[0x2f7] || c->request.bank != 0xcd || c->configuration_model ||
      c->attachment_selector || c->configuration_nested_group || c->configuration_nested_scale ||
      c->configuration_nested_flags || c->configuration_scale_explicit)
    return 0;
  if (c == &s->dagger_effect[0])
    return !p[0x2f6] && !s->dagger_setup && c->request.index == 0x1a && c->request.actor == &o->view &&
           c->request.mode == 8 && c->request.selector == -1 && !c->configuration_positioned;
  return c == &s->landing_effect && p[0x2f6] == 2 && s->dagger_impact_stage == 1 &&
         c->request.index == 0x13 && !c->request.actor && c->request.mode == -1 &&
         c->request.selector == -1 && c->configuration_positioned && !c->configuration_positioned_yaw &&
         !memcmp(c->configuration_positioned_position, o->view.alias_f0, 12);
}
int gh_om_r700_373_sound_request(const gh_actor_model *m, const gh_motion_sound_request *r)
{
  const gh_om_object *o = gh_om_r700_373_registered_owner(m, NULL);
  if (!o || !r)
    return 0;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  const uint8_t *p = o->view.bytes;
  return r == &s->landing_sound && s->dagger_impact_stage == 2 && s->landing_effect.complete && !p[0x2f4] &&
         p[0x2f5] == 0x12 && p[0x2f6] == 2 && !p[0x2f7] && r->model == m && r->actor == &o->view &&
         !r->bank && r->program == 2 && !r->part && !r->other_actor && !r->argument7 && !r->argument8 &&
         !r->sequence_owner && !r->sequence_record_index && !r->sequence_surface &&
         !memcmp(r->sequence_record, (uint8_t[12]){0}, 12);
}
