/* 1BAAC0, 1BB0D0 and 1BAB98 publish Give41 at 60, 60 and 120. Authenticate the
 * retained projectile, independently of the shooter and its current C1. */
static int player_em56_projectile_give(const gh_room_pools *p, const gh_boot_work *work,
                                       const gh_title_player_view *source)
{
  if (!p || !p->initialized || !work || !source || !p->objects || p->object_slots > p->object_capacity)
    return 0;
  for (size_t i = 0; i < p->object_slots; i++) {
    const gh_room_object_binding *slot = p->objects + i;
    if (slot->kind != GH_ROOM_OBJECT_OM || !slot->owner || !slot->object)
      continue;
    const gh_om_object *o = slot->object;
    if (source != &o->view)
      continue;
    const gh_om_factory *f = slot->owner, *issued = NULL;
    gh_actor_model *m = NULL;
    if (f->bindings.work != work || f->bindings.pools != p || o->handle != slot->handle ||
        gh_om_factory_model_at(f, slot->handle, &m) || gh_om3be_em56_registered_owner(m, &issued) != o ||
        issued != f)
      return 0;
    const gh_om3be_state *state = (const gh_om3be_state *)o->initialization;
    if (!state || state->stage != 9 || !state->attack_created || state->attack.fallback ||
        !state->attack.bytes || state->attack.size < 0x50)
      return 0;
    gh_title_player_view *actor = NULL;
    const uint8_t *hit = state->attack.bytes;
    uint16_t effect;
    uint32_t power,kind;
    memcpy(&kind,source->bytes+0x610,sizeof(kind));
    memcpy(&effect, hit + 0x46, sizeof(effect));
    memcpy(&power, hit + 0x4c, sizeof(power));
    return !gh_hitarea_object_actor(&state->attack, &actor) && actor == source && effect == 0x41 &&
           power == (kind==26?120u:60u);
  }
  return 0;
}
