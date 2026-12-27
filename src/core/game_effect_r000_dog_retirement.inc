/* Dog::Release1EE9A0 marks the real OM371 state2. Ordinary detached
 * CORE54 dust is still running when1B1B78 frees that actor. End only its
 * obsolete borrows, retaining original world motion/display until EOS. */
gh_effect_status gh_effect_create_detach_om371_run_dust(gh_game_effects *e, const gh_actor_model *model)
{
  if (!e || !model)
    return GH_EFFECT_ARGUMENT;
  const gh_om_object *o = gh_om371_registered_owner(model, NULL);
  if (!o || !model->work || model->work->room)
    return GH_EFFECT_ARGUMENT;
  const gh_title_player_view *actor = &o->view;
  if (actor->bytes[0x2f4] != 2 || (w(actor->bytes + 0x250) & 0xe0000002u) != 0xe0000002u)
    return GH_EFFECT_UNSUPPORTED;
  if (!e->native)
    return GH_EFFECT_OK;
  if (e->native->owner != e)
    return GH_EFFECT_ARGUMENT;
  unsigned list[1024], count = 0;
  for (unsigned i = 0; i < 1024; i++) {
    unsigned off = (i >> 5) * 4;
    uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    if (!(w(e->native->esp + 0x100000 + off) & bit))
      continue;
    esp_metadata *m = e->native->esps + i;
    if (!attaches_actor(m->actor, m->selector, actor))
      continue;
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(e, i, &v) || !v.initialized || v.type != 0x1a || m->object.model != model ||
        m->object.handle != o->handle || m->object_profile != 0x00540000u || !om371_particle_bound(e, &v) ||
        v.actor != actor || v.selector != actor || m->parent_emitter != -1 || m->parent_serial ||
        m->previous != -1 || m->next != -1 || !m->emitter_serial || m->emitter_slot >= 256 ||
        !m->target120_known_null || m->light_part || (m->heat_model && m->heat_model != model) ||
        w(v.payload + 4) || w(v.payload + 8) || w(v.payload + 0xc) || w(v.payload + 0x10) ||
        w(v.payload + 0x114) || w(v.payload + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    list[count++] = i;
  }
  float tint;
  memcpy(&tint, actor->bytes + 0x24c, 4);
  if (count && !isfinite(tint))
    return GH_EFFECT_UNSUPPORTED;
  for (unsigned j = 0; j < count; j++) {
    esp_metadata *m = e->native->esps + list[j];
    if (!retain_actor_display(m, actor->bytes))
      return GH_EFFECT_UNSUPPORTED;
    m->object = (object_effect_owner){0};
    m->source = (gh_object_source_witness){0};
    m->light_part = NULL;
    m->heat_model = NULL;
  }
  return GH_EFFECT_OK;
}
