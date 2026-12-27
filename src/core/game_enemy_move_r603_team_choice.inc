/* Original265C90, typed native manager574 five. The shared geometry
 * calls remain explicit frontiers; their real return-zero branches and
 * following individual selectors execute without invented success. */
static gh_actor_motion_status r603_team_five(gh_enemy202_move *s, const gh_title_player_view *team[5])
{
  gh_game_init_state *init = s->enemy->entry.b.init;
  uint32_t checked = 0;
  if (gh_enemy_manager_count_dependency_002919c0(init, UINT32_MAX, &checked))
    return stop(s, 0x2919c0, GH_ACTOR_MOTION_UNSUPPORTED);
  for (unsigned i = 0; i < 5; i++)
    team[i] = NULL;
  for (unsigned i = 0; i < 64; i++) {
    if (init->enemies[i * 20 + 16] != 1 || !init->enemy_actors[i])
      continue;
    const gh_game_title_player *object = init->enemy_actors[i];
    const gh_title_player_view *v = &object->view;
    if (!v->bytes || v->size < 0x568)
      return stop(s, 0x293cb8, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned dep = word(v->bytes + 0x564);
    if (dep < 0x270 || dep > 0x274)
      continue;
    /*293760 /44A7B0:274 ->574;270..273 ->578..584. */
    const unsigned index = dep == 0x274 ? 0u : dep - 0x270 + 1u;
    if (v->size < 0x1978 || team[index])
      return stop(s, 0x293cb8, GH_ACTOR_MOTION_UNSUPPORTED);
    /* EntryEm's canonical manager stores this exact embedded object. */
    const gh_enemy_entry *e =
        (const gh_enemy_entry *)((const uint8_t *)object - offsetof(gh_enemy_entry, object));
    if (e->b.init != init || e->b.work != s->enemy->entry.b.work || !e->published ||
        !gh_enemy_mixed_matches_runtime(&e->request, e->b.work->room, dep) ||
        !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
        e->initialize.model.model.root.bytes != v->bytes)
      return stop(s, 0x293cb8, GH_ACTOR_MOTION_UNSUPPORTED);
    team[index] = v;
  }
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status r603_team_ready_call(gh_enemy202_move *s, const gh_title_player_view *team[5],
                                                   int alternate)
{
  const gh_game_init_state *init = s->enemy->entry.b.init;
  /*293100 and original byte5CB010 are the canonical grab/Heat owners. */
  if (init->enemies[0x53c] || init->heat[0x10])
    return GH_ACTOR_MOTION_OK;
  unsigned count = 0;
  for (unsigned i = 0; i < 5; i++) {
    const uint8_t *p = team[i] ? team[i]->bytes : NULL;
    if (!p || (int16_t)half(p + 0x54a) <= 0)
      continue;
    if ((word(p + 0x16d4) & 4u) || p[0x2f4] || (half(p + 0x3ac) & 0x90cu) || number(word(p + 0x54c)) > 0)
      return GH_ACTOR_MOTION_OK;
    ++count;
    if (number(word(p + 0x1724)) > 0)
      return GH_ACTOR_MOTION_OK;
  }
  if (count < 2)
    return GH_ACTOR_MOTION_OK;
  /* Every original early-return was evaluated. The next code uses
  * the real player matrix, rays and coordinated peer state writes. */
  return stop(s, alternate ? 0x294584 : 0x293d54, GH_ACTOR_MOTION_UNSUPPORTED);
}
static gh_actor_motion_status
r603_team_follow_call(gh_enemy202_move *s, const gh_title_player_view *team[5], const uint8_t *actor)
{
  const gh_game_init_state *init = s->enemy->entry.b.init;
  if (init->enemies[0x53c] || number(word(actor + 0x1724)) > 0 || init->heat[0x10] ||
      (word(actor + 0x16d4) & 4u))
    return GH_ACTOR_MOTION_OK;
  for (unsigned i = 0; i < 5; i++) {
    const uint8_t *p = team[i] ? team[i]->bytes : NULL;
    if (!p || (int16_t)half(p + 0x54a) <= 0 || p == actor || number(word(p + 0x1720)) > 0 ||
        half(p + 0x640) <= half(actor + 0x640) || number(word(p + 0x54c)) > 0 || p[0x2f4] ||
        (half(p + 0x3ac) & 0x90cu))
      continue;
    return stop(s, 0x2938c0, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status r603_original_team_choice_00265c90(gh_enemy202_move *s, uint8_t *p,
                                                                 float distance, unsigned heat,
                                                                 gh_game_mt random, int *chosen)
{
  const gh_title_player_view *team[5];
  uint32_t draw;
  gh_actor_motion_status status = r603_team_five(s, team);
  if (status)
    return status;
  if (gh_game_mt_next_0030f348(&random, &draw))
    return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
  if ((draw & 1u) || p[0x186b] == 3) {
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    status = r603_team_ready_call(s, team, (draw & 1u) != 0);
  } else
    status = r603_team_ready_call(s, team, 0); /*293C40(a1=1) has same readiness prefix. */
  if (status)
    return status;
  status = r603_team_follow_call(s, team, p);
  if (status)
    return status;
  gh_game_init_state *init = s->enemy->entry.b.init;
  if (distance < 16) {
    if (!heat || heat > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    if (word(p + 0x16d8) < heat && distance > 9) {
      init->random = random;
      enemy_decision(p, 0, 0x37, 0);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
    if (distance < 6.25f) {
      if (gh_game_mt_next_0030f348(&random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
      init->random = random;
      enemy_decision(p, 0, (draw & 3u) ? 0x15 : 0x0a, (draw & 3u) ? 0 : 1);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
  }
  /*2663A4 ->444BD0[270..274] ->2671E0. */
  if (!word(p + 0x16e0) && distance > 36 && distance < 225 && heat >= 2 && number(word(p + 0x16e4)) <= 0) {
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!(draw & 3u) || (word(p + 0x16d4) & 0x800u)) {
      put(p + 0x16d4, word(p + 0x16d4) & ~0x800u);
      put(p + 0x16e4, 0x43960000u);
      init->random = random;
      enemy_decision(p, 0, 0x38, 0);
      *chosen = 1;
      return GH_ACTOR_MOTION_OK;
    }
    put(p + 0x16e4, 0x41f00000u);
  }
  init->random = random;
  return GH_ACTOR_MOTION_OK;
}
