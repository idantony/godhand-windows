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
/* Native293C40: player-relative layout, real segmented mask7 probes.
 * formation0 assigns by dependency;1 chains living manager574 order.
 * 294488 uses a longer initial ray and five fixed depths, without MT. */
static gh_actor_motion_status r603_team_layout_00293c40(gh_enemy202_move *s,
                                                        const gh_title_player_view *team[5], unsigned count,
                                                        unsigned formation, gh_game_mt *random, int *chosen)
{
  if (!s->player || s->player->size < 0xc0 || !s->enemy->b.actors || formation > 2)
    return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
  float player[3], matrix[16], anchor[4], points[5][4];
  uint32_t pc = 0;
  int hit = 0;
  if (!position(s->player, player))
    return stop(s, 0x2db6b0, GH_ACTOR_MOTION_BOUNDS);
  memcpy(matrix, s->player->bytes + 0x80, sizeof(matrix));
  gh_scene_ray_request ray = {.mask = 7, .segmented = 1};
  if (gh_scene_at_apply_world_001508d8(matrix, (const float[3]){-2, 1, formation == 2 ? 23.0f : 15.0f},
                                       ray.to))
    return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
  fenv_t env;
  if (!set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x293dbc, GH_ACTOR_MOTION_CALLEE);
  const float raised = add(player[1], 1.0f);
  if (fesetenv(&env))
    return stop(s, 0x293dbc, GH_ACTOR_MOTION_CALLEE);
  memcpy(ray.from, (const float[4]){player[0], raised, player[2], 1}, 16);
  ray.to[3] = 1;
  if (gh_scene_ray_query_00131e10(s->enemy->b.actors, &ray, &hit, &pc))
    return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
  if (hit)
    return GH_ACTOR_MOTION_OK;
  if (formation == 2) {
    /* 44A830 maps 270..274 to stack +40,+50,+60,+70,+30. */
    static const float depths[5] = {14, 16, 18, 20, 12};
    for (unsigned i = 0; i < 5; i++)
      if (gh_scene_at_apply_world_001508d8(matrix, (const float[3]){-2, 1, depths[i]}, points[i]))
        return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
  } else {
    uint32_t draw;
    if (gh_game_mt_next_0030f348(random, &draw))
      return stop(s, 0x31d020, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x293e48, GH_ACTOR_MOTION_CALLEE);
    const float x = add(mul(number(gh_frame_jitter_bits_0031d020_word(draw)), 5.0f), -2.0f);
    if (fesetenv(&env))
      return stop(s, 0x293e48, GH_ACTOR_MOTION_CALLEE);
    if (gh_scene_at_apply_world_001508d8(matrix, (const float[3]){x, 1, 12}, anchor))
      return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x293e88, GH_ACTOR_MOTION_CALLEE);
    const float dx = sub(anchor[0], player[0]), dz = sub(anchor[2], player[2]);
    if (fesetenv(&env))
      return stop(s, 0x293e88, GH_ACTOR_MOTION_CALLEE);
    float heading;
    if (gh_game_angle_001f8180(dx, dz, &heading, GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x1f8180, GH_ACTOR_MOTION_UNSUPPORTED);
    for (unsigned side = 0; side < 2; side++) {
      float yaw, sine, cosine;
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x293ec8, GH_ACTOR_MOTION_CALLEE);
      const float angle = side ? add(heading, number(0x3fc90fdb)) : sub(heading, number(0x3fc90fdb));
      if (fesetenv(&env))
        return stop(s, 0x293ec8, GH_ACTOR_MOTION_CALLEE);
      if (gh_id_angle_reference_001f7d48(angle, &yaw))
        return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
      if (gh_sdk_rotation_sincos_reference_0030a5d0(yaw, &sine, &cosine, GH_STATIC_BINARY32_REFERENCE, &pc))
        return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
      if (!set_round(&env, FE_TOWARDZERO))
        return stop(s, 0x293f18, GH_ACTOR_MOTION_CALLEE);
      memcpy(ray.from, anchor, 16);
      ray.from[3] = 1;
      memcpy(ray.to,
             (const float[4]){add(anchor[0], mul(4.0f, sine)), anchor[1], add(anchor[2], mul(4.0f, cosine)),
                              1},
             16);
      points[side][0] = add(anchor[0], mul(3.0f, sine));
      points[side][1] = anchor[1];
      points[side][2] = add(anchor[2], mul(3.0f, cosine));
      points[side][3] = 1;
      if (fesetenv(&env))
        return stop(s, 0x293f18, GH_ACTOR_MOTION_CALLEE);
      if (gh_scene_ray_query_00131e10(s->enemy->b.actors, &ray, &hit, &pc))
        return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
      if (hit)
        return GH_ACTOR_MOTION_OK;
    }
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x294104, GH_ACTOR_MOTION_CALLEE);
    for (unsigned side = 0; side < 2; side++)
      for (unsigned axis = 0; axis < 3; axis++)
        points[side + 2][axis] = add(anchor[axis], mul(sub(points[side][axis], anchor[axis]), 0.5f));
    if (fesetenv(&env))
      return stop(s, 0x294104, GH_ACTOR_MOTION_CALLEE);
    memcpy(points[4], anchor, 16);
  }
  /* Resolve every actual generation before any original coordinated write. */
  gh_enemy_entry *members[5] = {0};
  gh_enemy_entry *self = &s->enemy->entry;
  for (unsigned i = 0; i < 5; i++) {
    if (!team[i] || (int16_t)half(team[i]->bytes + 0x54a) <= 0)
      continue;
    gh_enemy_entry *e = (gh_enemy_entry *)((uint8_t *)team[i] - offsetof(gh_enemy_entry, object) -
                                           offsetof(gh_game_title_player, view));
    void *same = NULL;
    if (e->b.pools != self->b.pools || e->b.work != self->b.work || !e->published ||
        !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
        gh_room_object_lookup(self->b.pools, e->handle, GH_ROOM_OBJECT_ENEMY, e, &same) ||
        same != &e->object)
      return stop(s, 0x29417c, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned dep = word(e->object.view.bytes + 0x564);
    if (dep < 0x270 || dep > 0x274)
      return stop(s, 0x294194, GH_ACTOR_MOTION_UNSUPPORTED);
    members[i] = e;
  }
  unsigned order = 0;
  gh_enemy_entry *previous = NULL;
  for (unsigned i = 0; i < 5; i++) {
    gh_enemy_entry *e = members[i];
    if (!e)
      continue;
    uint8_t *p = e->object.view.bytes;
    const unsigned index = formation == 1 ? (order ? order - 1u : 4u) : word(p + 0x564) - 0x270u;
    memcpy(p + 0x580, points[index], 12);
    put(p + 0x54c, 0x40400000u);
    put(p + 0x1720, 0x43960000u);
    enemy_decision(p, 0, (uint8_t)(0x3f + formation), formation == 1 ? (uint8_t)order : 0);
    if (formation == 1) {
      /* Original6B4 is a peer pointer. Keep the real registry handle and
    * the existing typed generation receipt instead of truncating a host pointer. */
      gh_enemy_actor *member = (gh_enemy_actor *)(void *)e;
      put(p + 0x6b4, previous ? previous->handle : 0);
      member->em70_team_partner.entry = previous;
      member->em70_team_partner.handle = previous ? previous->handle : 0;
      member->em70_team_partner.resource =
          previous ? previous->resource.source : (gh_object_source_witness){0};
      put_half(p + 0x568, order + 1u == count ? 1 : 0);
      previous = e;
    }
    ++order;
  }
  *chosen = 1;
  return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status r603_team_ready_call(gh_enemy202_move *s, const gh_title_player_view *team[5],
                                                   unsigned formation,gh_game_mt *random,int *chosen)
{
  *chosen=0;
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
  return r603_team_layout_00293c40(s,team,count,formation,random,chosen);
}
/* Original2937C0/2938C0. Two real mask7 segmented rays decide whether
 * the ordered native team can begin the paired3D/3E move. No MT is used. */
static gh_actor_motion_status
r603_team_follow_call(gh_enemy202_move *s, const gh_title_player_view *team[5], const uint8_t *actor,
                       int *paired)
{
  gh_game_init_state *init = s->enemy->entry.b.init;
  *paired=0;
  if (init->enemies[0x53c] || number(word(actor + 0x1724)) > 0 || init->heat[0x10] ||
      (word(actor + 0x16d4) & 4u))
    return GH_ACTOR_MOTION_OK;
  for (unsigned i = 0; i < 5; i++) {
    const uint8_t *p = team[i] ? team[i]->bytes : NULL;
    if (!p || (int16_t)half(p + 0x54a) <= 0 || p == actor || number(word(p + 0x1720)) > 0 ||
        half(p + 0x640) <= half(actor + 0x640) || number(word(p + 0x54c)) > 0 || p[0x2f4] ||
        (half(p + 0x3ac) & 0x90cu))
      continue;
    if (!s->player || s->player->size < 0xc0 || !s->enemy->b.actors)
      return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
    float player[3], matrix[16], anchor[4], partner_point[3], yaw;
    if (!position(s->player, player))
      return stop(s, 0x2db6b0, GH_ACTOR_MOTION_BOUNDS);
    memcpy(matrix, s->player->bytes + 0x80, sizeof(matrix));
    gh_scene_ray_request ray = {.mask = 7, .segmented = 1};
    uint32_t pc = 0;
    int hit = 0;
    if (gh_scene_at_apply_world_001508d8(matrix, (const float[3]){-2, 1, 15}, ray.to))
      return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x293914, GH_ACTOR_MOTION_CALLEE);
    const float raised = add(player[1], 1.0f);
    if (fesetenv(&env))
      return stop(s, 0x293914, GH_ACTOR_MOTION_CALLEE);
    memcpy(ray.from, (const float[4]){player[0], raised, player[2], 1}, sizeof(ray.from));
    ray.to[3] = 1;
    if (gh_scene_ray_query_00131e10(s->enemy->b.actors, &ray, &hit, &pc))
      return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
    if (hit)
      return GH_ACTOR_MOTION_OK;
    const unsigned dep = word(actor + 0x564);
    if (dep < 0x270 || dep > 0x274)
      return stop(s, 0x29398c, GH_ACTOR_MOTION_UNSUPPORTED);
    static const float shift[5] = {0, 1, 2, -1, -2};
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x293a08, GH_ACTOR_MOTION_CALLEE);
    const float local_x = add(-2.0f, shift[dep - 0x270]);
    if (fesetenv(&env))
      return stop(s, 0x293a08, GH_ACTOR_MOTION_CALLEE);
    if (gh_scene_at_apply_world_001508d8(matrix, (const float[3]){local_x, 1, 12}, anchor))
      return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x293a60, GH_ACTOR_MOTION_CALLEE);
    const float dx = sub(anchor[0], player[0]), dz = sub(anchor[2], player[2]);
    if (fesetenv(&env))
      return stop(s, 0x293a60, GH_ACTOR_MOTION_CALLEE);
    if (gh_game_angle_001f8180(dx, dz, &yaw, GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x1f8180, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x293a90, GH_ACTOR_MOTION_CALLEE);
    const float side_angle = sub(yaw, number(0x3fc90fdb));
    if (fesetenv(&env))
      return stop(s, 0x293a90, GH_ACTOR_MOTION_CALLEE);
    if (gh_id_angle_reference_001f7d48(side_angle, &yaw))
      return stop(s, 0x1f7d48, GH_ACTOR_MOTION_UNSUPPORTED);
    float sine, cosine;
    if (gh_sdk_rotation_sincos_reference_0030a5d0(yaw, &sine, &cosine, GH_STATIC_BINARY32_REFERENCE, &pc))
      return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!set_round(&env, FE_TOWARDZERO))
      return stop(s, 0x293ae4, GH_ACTOR_MOTION_CALLEE);
    memcpy(ray.from, (const float[4]){anchor[0], anchor[1], anchor[2], 1}, sizeof(ray.from));
    memcpy(
        ray.to,
        (const float[4]){add(anchor[0], mul(4.0f, sine)), anchor[1], add(anchor[2], mul(4.0f, cosine)), 1},
        sizeof(ray.to));
    partner_point[0] = add(anchor[0], mul(3.0f, sine));
    partner_point[1] = anchor[1];
    partner_point[2] = add(anchor[2], mul(3.0f, cosine));
    if (fesetenv(&env))
      return stop(s, 0x293ae4, GH_ACTOR_MOTION_CALLEE);
    if (gh_scene_ray_query_00131e10(s->enemy->b.actors, &ray, &hit, &pc))
      return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
    if (hit)
      return GH_ACTOR_MOTION_OK;
    /* r603_team_five already authenticated the exact embedded object,
     * manager slot and registered resource. Re-resolve both generations
     * immediately before original paired writes293B68..293C00. */
    gh_enemy_entry *peer = (gh_enemy_entry *)((uint8_t *)team[i] - offsetof(gh_enemy_entry, object) -
                                              offsetof(gh_game_title_player, view));
    gh_enemy_entry *self = &s->enemy->entry;
    void *same = NULL;
    if (peer->b.pools != self->b.pools || peer->b.work != self->b.work ||
        gh_room_object_lookup(self->b.pools, peer->handle, GH_ROOM_OBJECT_ENEMY, peer, &same) ||
        same != &peer->object)
      return stop(s, 0x293b68, GH_ACTOR_MOTION_UNSUPPORTED);
    same = NULL;
    if (gh_room_object_lookup(self->b.pools, self->handle, GH_ROOM_OBJECT_ENEMY, self, &same) ||
        same != &self->object)
      return stop(s, 0x293b68, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_enemy_actor *peer_actor = (gh_enemy_actor *)(void *)peer;
    put(self->object.view.bytes+0x6b4,peer->handle);
    put(peer->object.view.bytes+0x6b4,self->handle);
    s->enemy->em70_team_partner.entry = peer;
    s->enemy->em70_team_partner.handle = peer->handle;
    s->enemy->em70_team_partner.resource = peer->resource.source;
    peer_actor->em70_team_partner.entry = self;
    peer_actor->em70_team_partner.handle = self->handle;
    peer_actor->em70_team_partner.resource = self->resource.source;
    memcpy(self->object.view.bytes + 0x580, anchor, 12);
    memcpy(peer->object.view.bytes + 0x580, partner_point, 12);
    put(self->object.view.bytes + 0x1720, 0x43960000u);
    put(peer->object.view.bytes + 0x1720, 0x43960000u);
    put(self->object.view.bytes + 0x54c, 0x41f00000u);
    put(peer->object.view.bytes + 0x54c, 0x41f00000u);
    enemy_decision(self->object.view.bytes, 0, 0x3d, 0);
    enemy_decision(peer->object.view.bytes, 0, 0x3e, 0);
    *paired = 1;
    return GH_ACTOR_MOTION_OK;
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
  unsigned formation=1; /*265CDC sets a1=1;265CD8 sets a1=0. */
  if ((draw & 1u) || p[0x186b] == 3) {
    if (gh_game_mt_next_0030f348(&random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    formation = (draw & 1u) ? 2u : 0u;
  }
  status = r603_team_ready_call(s, team, formation, &random, chosen);
  if (status)
    return status;
  if (*chosen) {
    s->enemy->entry.b.init->random = random;
    return GH_ACTOR_MOTION_OK;
  }
  status = r603_team_follow_call(s, team, p, chosen);
  if (status)
    return status;
  gh_game_init_state *init = s->enemy->entry.b.init;
  if(*chosen){init->random=random;return GH_ACTOR_MOTION_OK;}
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
