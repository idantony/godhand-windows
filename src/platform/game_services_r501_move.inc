/* R501 REL1740/2930. Mutable scroll ratio borrows original754C48 owner. */
static gh_game_pl_camera *enemy_scene_camera(gh_game_services *);
static int room_r501_set_wave(gh_game_services *, float, uint32_t *);
static gh_door_status room_release_enemies_002908c0(gh_game_services *, int, uint32_t *);
static float r501_rf(const uint8_t *p)
{
  uint32_t n = u32(p);
  float f;
  memcpy(&f, &n, 4);
  return f;
}
static float r501_bits(uint32_t n)
{
  float f;
  memcpy(&f, &n, 4);
  return f;
}
static void r501_wf(uint8_t *p, float f)
{
  uint32_t n;
  memcpy(&n, &f, 4);
  w32(p, n);
}
static float r501_mul(float a, float b)
{
  volatile float f = a * b;
  return f;
}
static float r501_add(float a, float b)
{
  volatile float f = a + b;
  return f;
}
static float r501_sub(float a, float b)
{
  volatile float f = a - b;
  return f;
}
static float r501_div(float a, float b)
{
  volatile float f = a / b;
  return f;
}
/* Original EE CVT.W.S truncates; arithmetic keeps its explicit binary32 policy. */
static float r501_near(float f)
{
  return truncf(f);
}
static int r501_scroll_view(gh_game_services *s, uint32_t h, gh_title_player_view *v, uint32_t *pc)
{
  const gh_scene_mesh_object *o = NULL;
  if (gh_scene_meshes_registered_root(&s->meshes, h, &o, v) || !v->alias_f0) {
    *pc = 0x2c5420;
    return 1;
  }
  return 0;
}
static int room_r501_scroll_frame(gh_game_services *s, uint32_t *pc)
{
  uint8_t *w = s->r501_work.pointer;
  gh_title_player_view v;
  if (!s->title_player.view.alias_f0) {
    *pc = 0x2930;
    return 1;
  }
  gh_game_pl_camera *c = enemy_scene_camera(s);
  if (!c || !c->constructed || c->identity != s->b.init->active_camera) {
    *pc = 0x2a68;
    return 1;
  }
  /* Resolve every actual handle before changing any transform. */
  for (unsigned g = 0; g < 10; g++)
    for (unsigned i = 0; i < 16; i++) {
      uint32_t h = u32(w + g * 0x40 + i * 4);
      if (!h)
        break;
      if (r501_scroll_view(s, h, &v, pc))
        return 1;
    }
  for (unsigned i = 0; i < 10; i++) {
    uint32_t h = u32(w + 0x280 + i * 4);
    if (!h)
      break;
    if (r501_scroll_view(s, h, &v, pc))
      return 1;
  }
  float t = r501_rf(w + 0x2e4),
        a = r501_sub(r501_mul(r501_sub(t, r501_near(t)), r501_bits(0x40c90fdb)), r501_bits(0x40490fdb));
  float t3 = r501_mul(t, 3.0f),
        a3 = r501_sub(r501_mul(r501_sub(t3, r501_near(t3)), r501_bits(0x40c90fdb)), r501_bits(0x40490fdb));
  float sn, cs, sn3;
  if (gh_sdk_rotation_sincos_reference_0030a5d0(a, &sn, &cs, GH_STATIC_BINARY32_REFERENCE, pc) ||
      gh_sdk_rotation_sincos_reference_0030a5d0(a3, &sn3, &cs, GH_STATIC_BINARY32_REFERENCE, pc))
    return 1;
  float wave = r501_add(r501_mul(sn, r501_bits(0x3f666666)), r501_mul(sn3, r501_bits(0x3e99999a)));
  if (u32(w + 0x380) && room_r501_set_wave(s, wave, pc))
    return 1;
  float yaw = r501_rf(c->fields + 0x224), theta, low = -275.0f, high = 275.0f;
  if (gh_id_angle_reference_001f7d48(r501_sub(yaw, r501_bits(0x40490fdb)), &theta)) {
    *pc = 0x1f7d48;
    return 1;
  }
  if (fabsf(theta) < r501_bits(0x3fc90fdb)) {
    low = -150.0f;
    high = 400.0f;
  }
  if (gh_id_angle_reference_001f7d48(yaw, &theta)) {
    *pc = 0x1f7d48;
    return 1;
  }
  if (fabsf(theta) < r501_bits(0x3fc90fdb)) {
    low = r501_sub(low, 125.0f);
    high = r501_sub(high, 125.0f);
  }
  float ratio = r501_div(r501_rf(w + 0x394), 550.0f),
        offset = r501_mul(r501_sub(ratio, r501_near(ratio)), 550.0f);
  for (unsigned i = 0; i < 10; i++) {
    uint32_t h = u32(w + 0x280 + i * 4);
    if (!h)
      break;
    if (r501_scroll_view(s, h, &v, pc))
      return 1;
    memcpy(v.alias_f0, s->title_player.view.alias_f0, 4);
    memcpy(v.alias_f0 + 8, s->title_player.view.alias_f0 + 8, 4);
  }
  for (unsigned g = 0; g < 10; g++) {
    float z = r501_add(r501_rf(w + 0x2b8 + g * 4), offset);
    if (z < low)
      z = r501_add(z, 550.0f);
    else if (high < z)
      z = r501_sub(z, 550.0f);
    for (unsigned i = 0; i < 16; i++) {
      uint32_t h = u32(w + g * 0x40 + i * 4);
      if (!h)
        break;
      if (r501_scroll_view(s, h, &v, pc))
        return 1;
      r501_wf(v.alias_f0 + 8, z);
      r501_wf(v.alias_f0 + 4, (u32((const uint8_t *)s->b.work + 0x5ec) & 0x40000000u) ? wave : 0.0f);
    }
  }
  return 0;
}
static void room_r501_battle(void *, int32_t);
static int room_r501_spawn_four(gh_game_services *s, uint32_t *pc)
{
  while (s->r501_spawn_stage < 4) {
    unsigned i = s->r501_spawn_stage;
    gh_game_title_player *actor = NULL;
    if (gh_enemy_ems_set_002952d0(s->enemies, &s->r501_spawn_call[i], (uint8_t)i, &actor, pc))
      return 1;
    s->r501_spawn_stage++;
  }
  const float destination[3] = {0, 1.5f, 0};
  while (s->r501_spawn_stage < 8) {
    unsigned i = s->r501_spawn_stage - 4;
    if (gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, (uint8_t)i, destination, 2, 0,
                                                   0x497423fe, pc))
      return 1;
    s->r501_spawn_stage++;
  }
  if (s->r501_spawn_stage == 8) {
    if (!s->title_player.view.bytes) {
      *pc = 0x1c14;
      return 1;
    }
    if (room_soft_end_camera_both(s, pc))
      return 1;
    s->r501_spawn_stage = 9;
  }
  if (s->r501_spawn_stage == 9) {
    if (room_r100_collision(s, "EmShWAL2", 0, pc))
      return 1;
    s->r501_spawn_stage = 10;
  }
  if (s->r501_spawn_stage == 10) {
    if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 0x50, 0, pc))
      return 1;
    s->r501_spawn_stage = 11;
  }
  return 0;
}
static int room_r501_retire_before_clear(gh_game_services *s, uint32_t *pc)
{
  if (!s->enemies)
    return 0;
  const gh_room_vector *objects = NULL;
  if (gh_room_registry_view(&s->pools, 0x754c30, &objects)) {
    *pc = 0x290770;
    return 1;
  }
  /* Authenticate all old actor borrows before releasing ANY old backing. */
  for (unsigned i = 0; i < objects->count; i++) {
    uint32_t handle = u32((const uint8_t *)objects->allocation.pointer + i * 4);
    gh_enemy_ems_live live = {0};
    if (gh_enemy_ems_live_at(s->enemies, handle, &live)) {
      *pc = 0x290770;
      return 1;
    }
    if (!live.actor)
      continue;
    const gh_actor_model *model = live.model;
    const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
    if (!model || !entry || entry->b.work != s->b.work || entry->b.work->room != 0x501 ||
        &entry->object != live.actor || entry->handle != handle || entry->published ||
        !entry->resource.bytes || !entry->resource.file_extent_known) {
      *pc = 0x290770;
      return 1;
    }
    int actor_borrowed = 0, source_borrowed = 0;
    if (model->external_borrowers || model->external_owner) {
      *pc = 0x1496c0;
      return 1;
    }
    if (gh_effect_create_actor_has_live_refs(&s->effects, &live.actor->view, &actor_borrowed) ||
        gh_effect_create_source_has_live_refs(&s->effects, entry->resource.bytes,
                                              entry->resource.file_extent, &source_borrowed) ||
        actor_borrowed || source_borrowed) {
      *pc = 0x305b90;
      return 1;
    }
  }
  uint32_t frontier = 0;
  gh_actor_motion_status status = gh_enemy_ems_release_native(&s->enemies, &frontier);
  if (status) {
    *pc = frontier ? frontier : 0x290770;
    return 1;
  }
  return 0;
}
static int room_r501_reset(gh_game_services *s, uint32_t *pc)
{
  if (!s->r501_revisit_stage) {
    if (room_release_enemies_002908c0(s, 1, pc))
      return 1;
    s->r501_revisit_stage = 1;
  }
  if (s->r501_revisit_stage == 1) {
    if (room_r501_retire_before_clear(s, pc))
      return 1;
    gh_object_sound_binding sound = {s->b.sound_control, s->b.voices};
    if (gh_game_objects_release_nonpinned_001fef30(s->room_objects, gh_sound_object_slot_release_002cb340,
                                                   &sound, pc))
      return 1;
    s->r501_revisit_stage = 2;
  }
  if (s->r501_revisit_stage == 2) {
    gh_bundle room;
    gh_bundle_entry ems = {0};
    if (gh_game_room_pack_bundle(&s->room_pack, &room) || gh_bundle_find(&room, "EMS", 1, &ems)) {
      *pc = 0x31ccf0;
      return 1;
    }
    if (!s->room_state.active || s->room_state.size < 12) {
      *pc = 0x294b60;
      return 1;
    }
    w32(s->room_state.active, u32(s->room_state.active) & ~0x80000000u);
    int original = 0;
    if (gh_em_scene_load_native_00294b98(&s->em_placements, &s->room_state, &ems, s->b.work,
                                         s->scenario_scalar[0x14], GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                         &original)) {
      *pc = s->em_placements.frontier ? s->em_placements.frontier : 0x294b98;
      return 1;
    }
    s->r501_revisit_stage = 3;
  }
  if (s->r501_revisit_stage == 3) {
    /* The completed placement prefix lends its SAME bindings/page to a fresh
   * empty native owner. Deferred EMS[1] rows still enter only via SetEm. */
    if (gh_enemy_ems_bind_r501_rewrite_native(&s->enemies, &s->em_resources, &s->room_state,
                                              &s->enemy_bindings, pc))
      return 1;
    s->r501_revisit_stage = 4;
  }
  return 0;
}
/* REL770: return nonzero only after the real reset/spawn and -1 taskExec. */
static int r501_revisit(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc || !s->r501_work.pointer) {
    if (pc)
      *pc = 0x1a88;
    return 0;
  }
  if (room_r501_reset(s, pc) || room_r501_spawn_four(s, pc))
    goto stopped;
  if (s->r501_revisit_stage == 4) {
    if (room_schedule_minus_one(s, room_r501_battle, pc))
      goto stopped;
    s->r501_revisit_stage = 5;
  }
  ((uint8_t *)s->r501_work.pointer)[0x399] = 0;
  *pc = 0;
  s->r501_frontier = 0;
  return 1;
stopped:
  s->r501_frontier = *pc;
  return 0;
}
/* EventEnv getObjPtr(kind217,code1) reads the actual ActorWork rows.
 * The native handles belong to the SAME creation owner used by ExtraInitialize. */
static int room_r501_event_follow(gh_game_services *s, uint32_t *pc)
{
  const gh_event_actor_create *creation =
      s->event_actor_extra ? s->event_actor_extra->bindings.creation : NULL;
  if (!creation || creation->stage != 3 || !creation->bindings.data || !creation->work.pointer) {
    *pc = 0x297c50;
    return 1;
  }
  const gh_event_data_prefix *data = creation->bindings.data;
  if (!data->components || data->components->event_no != s->b.event->fields.data_number ||
      !data->actor_cuts_bound) {
    *pc = 0x297c50;
    return 1;
  }
  uint32_t handle = 0;
  for (unsigned i = 0; i < data->actor_count; i++) {
    const uint8_t *row;
    size_t offset;
    if (gh_event_actor_create_work_at(creation, i, &row, &offset)) {
      *pc = 0x297c50;
      return 1;
    }
    if (u32(row + 4) == 0x217 && row[8] == 1) {
      handle = creation->actor_handles[i];
      break;
    }
  }
  if (!handle)
    return 0;
  gh_title_player_view actor = {0};
  if (gh_game_services_actor_view(s, handle, &actor) || !actor.alias_f0) {
    *pc = 0x297c50;
    return 1;
  }
  uint8_t *w = s->r501_work.pointer;
  gh_title_player_view scroll;
  for (unsigned i = 0; i < 4; i++) {
    uint32_t h = u32(w + 0x2a8 + i * 4);
    if (!h)
      break;
    if (r501_scroll_view(s, h, &scroll, pc))
      return 1;
  }
  for (unsigned i = 0; i < 4; i++) {
    uint32_t h = u32(w + 0x2a8 + i * 4);
    if (!h)
      break;
    if (r501_scroll_view(s, h, &scroll, pc))
      return 1;
    memcpy(scroll.alias_f0 + 8, actor.alias_f0 + 8, 4);
  }
  memcpy(w + 0x394, actor.alias_f0 + 8, 4);
  int old = fegetround();
  if (old < 0 || fesetround(FE_TONEAREST)) {
    *pc = 0x2930;
    return 1;
  }
  int error = room_r501_scroll_frame(s, pc);
  if (fesetround(old)) {
    *pc = 0x2930;
    return 1;
  }
  return error;
}
/* Original2440, through the real battle, 45-frame wait and Event5B.
 * Event actor following borrows the canonical EventEnv ActorWork owner. */
static void room_r501_battle(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r501_battle_frontier;
  *pc = 0;
  if (arg != -1 || !s->r501_work.pointer || s->b.work->room != 0x501) {
    *pc = 0x2440;
    return;
  }
  if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 0x14, 1, pc) ||
      room_r100_collision(s, "High_WAL", 1, pc))
    return;
  if (!s->b.sound_control) {
    *pc = 0x2498;
    return;
  }
  s->b.sound_control->bgm_state_13c = 1;
  for (;;) {
    uint32_t alive = 0;
    if (room_live_enemy_count(s, &alive)) {
      *pc = 0x28fb38;
      return;
    }
    if (!alive)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  if (room_script_sleep(s, 45, pc))
    return;
  gh_soft_event_start start = {0};
  if (room_r100_start_soft(s, &start, 4, pc))
    return;
  const gh_event_play_start_bindings play = {.event = s->b.event,
                                             .config = s->b.event_config,
                                             .work = s->b.work,
                                             .player = &s->title_player.view,
                                             .fade = s->b.fade,
                                             .display = s->b.display,
                                             .elf = s->b.boot_elf,
                                             .elf_bytes = s->b.boot_elf_bytes};
  if (gh_game_event_play_start_00296458(&play, 0x5b, pc))
    return;
  uint8_t *w = (uint8_t *)s->b.work;
  w32(w + 0x5ec, u32(w + 0x5ec) & 0x3fffffffu);
  if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 0x14, 0, pc) ||
      room_r100_collision(s, "High_WAL", 0, pc))
    return;
  while (s->b.event->fields.flags & 1u) {
    if ((u32(w + 0x5e4) & 0x20000000u) && s->b.event->fields.state == 3 && room_r501_event_follow(s, pc))
      return;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc))
    return;
  const float position[3] = {r501_bits(0xc1a2b852), r501_bits(0x3faf5c29), r501_bits(0xc2aae666)};
  if (room_event_begin_jump(s, 0x503, position, r501_bits(0xbf7eadae), 0, 0, 0, pc) && !*pc)
    *pc = 0x2c4548;
}
static void room_r501_after_reset(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r501_battle_frontier;
  *pc = 0;
  if (arg != -1 || !s->r501_work.pointer) {
    *pc = 0x18f0;
    return;
  }
  uint8_t *w = (uint8_t *)s->b.work;
  if (!(u32(w + 0x590) & 0x200000u)) {
    gh_soft_event_start start = {0};
    if (room_r100_start_soft(s, &start, 4, pc))
      return;
    w32(w + 0x5ec, u32(w + 0x5ec) & 0x3fffffffu);
    const gh_event_play_start_bindings play = {.event = s->b.event,
                                               .config = s->b.event_config,
                                               .work = s->b.work,
                                               .player = &s->title_player.view,
                                               .fade = s->b.fade,
                                               .display = s->b.display,
                                               .elf = s->b.boot_elf,
                                               .elf_bytes = s->b.boot_elf_bytes};
    if (gh_game_event_play_start_00296458(&play, 0x5a, pc))
      return;
    while (s->b.event->fields.flags & 1u) {
      if ((u32(w + 0x5e4) & 0x20000000u) && s->b.event->fields.state == 3 && room_r501_event_follow(s, pc))
        return;
      if (room_script_sleep(s, 1, pc))
        return;
    }
    w32(w + 0x5ec, u32(w + 0x5ec) | 0xc0000000u);
    gh_soft_event_end end = {0};
    if (room_r100_end_live_soft(s, &end, pc))
      return;
  }
  (void)room_schedule_minus_one(s, room_r501_battle, pc);
}
static gh_scene_status room_r501_move(void *context, uint32_t *pc)
{
  gh_game_services *s = context;
  if (pc)
    *pc = 0;
  if (!s || !pc || !s->b.work)
    return GH_SCENE_ARGUMENT;
  if (!s->r501_work.pointer)
    return GH_SCENE_OK;
  if (s->r501_battle_frontier) {
    *pc = s->r501_frontier = s->r501_battle_frontier;
    return GH_SCENE_UNSUPPORTED;
  }
  if (s->b.work->room != 0x501 || s->r501_stage != 5) {
    *pc = 0x1740;
    return GH_SCENE_UNSUPPORTED;
  }
  uint8_t *w = s->r501_work.pointer;
  int old = fegetround();
  if (old < 0 || fesetround(FE_TONEAREST)) {
    *pc = 0x1740;
    return GH_SCENE_UNSUPPORTED;
  }
  gh_scene_status status = GH_SCENE_OK;
  if (!s->r501_move_stage) {
    if (u32((const uint8_t *)s->b.work + 0x5ec) & 0x80000000u) {
      if (!s->b.object_step || !s->b.object_step->constructed || s->b.object_step->init != s->b.init) {
        *pc = 0x17a0;
        status = GH_SCENE_UNSUPPORTED;
        goto out;
      }
      float rate =
          r501_mul(r501_rf((const uint8_t *)s->b.work + 0x574), r501_bits(s->b.object_step->ratio10_bits));
      float t = r501_add(r501_rf(w + 0x2e4), r501_mul(rate, r501_bits(0x3b03126f)));
      r501_wf(w + 0x2e4, r501_sub(t, r501_near(t)));
      float offset = r501_sub(r501_rf(w + 0x394), r501_mul(rate, r501_bits(0x3de147ae))),
            ratio = r501_div(offset, 550.0f);
      r501_wf(w + 0x394, r501_mul(r501_sub(ratio, r501_near(ratio)), 550.0f));
      s->r501_move_stage = 1;
    } else
      s->r501_move_stage = 2;
  }
  if (s->r501_move_stage == 1) {
    if (room_r501_scroll_frame(s, pc)) {
      status = GH_SCENE_UNSUPPORTED;
      goto out;
    }
    s->r501_move_stage = 2;
  }
  if (u32(w + 0x340) == 1) {
    if (s->r501_move_stage == 2) {
      s->r501_revisit_stage = 0;
      s->r501_spawn_stage = 0;
      memset(s->r501_spawn_call, 0, sizeof(s->r501_spawn_call));
      s->r501_move_stage = 4;
    }
    if (s->r501_move_stage == 4) {
      if (w[0x399] == 1) {
        gh_soft_event_end end = {0};
        if (room_r100_end_live_soft(s, &end, pc)) {
          status = GH_SCENE_UNSUPPORTED;
          goto out;
        }
      }
      s->r501_move_stage = 5;
    }
    if (room_r501_reset(s, pc)) {
      status = GH_SCENE_UNSUPPORTED;
      goto out;
    }
    /* REL 1818..183C uses the same static 7900/7910 pose as the checkpoint. */
    const float restart[] = {r501_bits(0xc005c28fu), r501_bits(0x3fbeb852u), r501_bits(0x401ae148u)};
    if (room_event_begin_jump(s, 0x501, restart, r501_bits(0x3e20d97cu), 0, w[0x399] ? 0 : 0x80000002u, 1,
                              pc)) {
      status = GH_SCENE_UNSUPPORTED;
      goto out;
    }
    w32(w + 0x390, 0);
    w32(w + 0x340, 2);
    s->r501_move_stage = 0;
    goto out;
  }
  if (u32(w + 0x340) == 2) {
    if (s->r501_move_stage == 2) {
      uint32_t n = u32(w + 0x390) + 1;
      w32(w + 0x390, n);
      if ((n & 0x80000000u) || n < 20) {
        s->r501_move_stage = 0;
        goto out;
      }
      s->r501_move_stage = 3;
    }
    if (room_r501_spawn_four(s, pc) || room_schedule_minus_one(s, room_r501_after_reset, pc)) {
      status = GH_SCENE_UNSUPPORTED;
      goto out;
    }
    w32(w + 0x340, 3);
    s->r501_move_stage = 0;
    goto out;
  }
  s->r501_move_stage = 0;
out:
  if (fesetround(old)) {
    *pc = 0x1740;
    status = GH_SCENE_UNSUPPORTED;
  }
  s->r501_frontier = *pc;
  return status;
}
