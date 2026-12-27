/* R704 ReleaseEmAll has marked the real265 before its derived202148
 * bank kill. Stop the already-issued BD19 borrowers through native306200
 * mode2, then the existing quiescence sweep relinquishes model/EST links.
 * Validate the entire actor-owned set before any pause/stop mutation. */
static gh_effect_status retire_r704_bd19_borrows(gh_game_effects *e, const gh_title_player_view *actor)
{
  struct gh_effect_native *n = e->native;
  if (!n || n->owner != e || !actor->bytes || actor->size < 0x1978 ||
      (w(actor->bytes + 0x2fc) >> 16) != 0x265 || (w(actor->bytes + 0x250) & 0xe0000002u) != 0xe0000002u)
    return GH_EFFECT_OK;
  unsigned found = 0;
  for (unsigned i = 0; i < 256; i++) {
    if (!(w(n->emitters + 0x26000 + (i >> 5) * 4) & (UINT32_C(0x80000000) >> (i & 31))))
      continue;
    const emitter_metadata *m = n->slots + i;
    if (!m->associated || m->quiesced || !attaches_actor(m->actor, m->selector, actor))
      continue;
    gh_effect_emitter_view v;
    if (gh_effect_create_emitter_at(e, i, &v) || !v.initialized || v.actor != actor ||
        v.selector != actor || w(v.payload + 0x18c) != 0x001900bdu || w(v.payload + 0x110) != 1 ||
        !r704_fx_emitter(e, &v) || v.first_esp_child != -1 || w(v.payload + 4) || w(v.payload + 8) ||
        w(v.payload + 0xc) || w(v.payload + 0x10))
      return GH_EFFECT_UNSUPPORTED;
    ++found;
  }
  for (unsigned i = 0; i < 1024; i++) {
    if (!(w(n->esp + 0x100000 + (i >> 5) * 4) & (UINT32_C(0x80000000) >> (i & 31))))
      continue;
    const esp_metadata *m = n->esps + i;
    if (!m->associated || m->quiesced || !attaches_actor(m->actor, m->selector, actor))
      continue;
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(e, i, &v) || !v.initialized || v.actor != actor || v.selector != actor ||
        w(v.payload + 0x23a) != 0x001900bdu || w(v.payload + 0x10c) != 1 ||
        (v.type != 0x12 && v.type != 0x1a) || !r704_fx_esp(e, &v) || v.parent_emitter != -1 ||
        v.parent_serial || m->previous != -1 || m->next != -1 || !m->target120_known_null ||
        w(v.payload + 4) || w(v.payload + 8) || w(v.payload + 0xc) || w(v.payload + 0x10) ||
        w(v.payload + 0x114) || w(v.payload + 0x120) || m->trail_pools || m->heat.pools)
      return GH_EFFECT_UNSUPPORTED;
    ++found;
  }
  if (!found)
    return GH_EFFECT_OK;
  const gh_effect_release_bindings b = {.effects = e,
                                        .esp = n->esp,
                                        .esp_bytes = e->esp_storage_bytes,
                                        .emitters = n->emitters,
                                        .emitter_bytes = e->emitter_storage_bytes,
                                        .actor_match = gh_effect_create_actor_match,
                                        .context = e};
  uint32_t pc = 0;
  unsigned slot = 0;
  gh_effect_status status = gh_game_effect_release_00306200(&b, actor, 1, 2, &pc, &slot);
  return status ? status : gh_effect_create_quiesce_actor_room_exit(e, actor);
}
