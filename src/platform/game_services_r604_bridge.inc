/* R604 REL DE0 bridge reveal. Original resource/scene owners stay in
 * Services; this native task retains its timers/calls across real sleeps. */
static int room_r604_bridge_arm(gh_game_services *s, uint32_t command, int *state, uint32_t *pc)
{
  gh_om_object *arm = NULL;
  if (room_r206_find(s, "arm", 0x42b, &arm, pc))
    return 1;
  /* REL15E0 returns1 for a missing arm; REL1420 otherwise does nothing. */
  if (!arm) {
    if (state)
      *state = 1;
    return 0;
  }
  if (state)
    return gh_ol2b_get_state_00180688(arm, state, pc) != GH_PLACE_OK;
  if (command == 8) {
    uint32_t changed;
    if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, "EX_WAL02", 1,
                                                 &changed)) {
      *pc = 0x1332d0;
      return 1;
    }
    return gh_ol2b_control(arm, 0x180360, pc) != GH_PLACE_OK; /* setInit */
  }
  if (command == 11)
    return gh_ol2b_control(arm, 0x180648, pc) != GH_PLACE_OK; /* clearFire */
  *pc = 0x1420;
  return 1;
}
static int room_r604_bridge_effect(gh_game_services *s, uint32_t *pc)
{
  gh_effect_create_call call = {0};
  const gh_effect_create_request request = {.bank = 1, .index = 2, .mode = -1, .selector = -1};
  const gh_effect_create_bindings bindings = {
      .storage = player_effect_storage(s),
      .work = s->b.work,
      .random = &s->b.init->random,
      .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
  gh_effect_status status = gh_effect_create_begin(&call, &request);
  if (!status)
    status = gh_game_effect_create_00306528(&call, &bindings);
  if (status || !call.complete) {
    *pc = call.frontier ? call.frontier : 0x306528;
    return 1;
  }
  return 0;
}
static int room_r604_bridge_alpha_next(float *alpha, uint32_t *pc)
{
  fenv_t saved;
  if (fegetenv(&saved)) {
    *pc = 0xf20;
    return 1;
  }
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&saved);
    *pc = 0xf20;
    return 1;
  }
  volatile float next = *alpha + 0.01f;
  const int finite = isfinite(next);
  const int restored = fesetenv(&saved);
  if (restored || !finite) {
    *pc = 0xf20;
    return 1;
  }
  *alpha = next;
  return 0;
}
static int room_r604_bridge_checkpoint(gh_game_services *s, uint32_t *pc)
{
  if (!s->b.stage) {
    *pc = 0x2c05b0;
    return 1;
  }
  const uint32_t position[] = {0x3eeb851fu, 0xc0f75c29u, 0xc2d6051fu};
  const uint32_t rotation[] = {0, 0x40470a3du, 0};
  const gh_checkpoint_bindings b = {s->b.work,
                                    s->b.save,
                                    &s->prepare,
                                    s->b.init,
                                    &s->title_player.view,
                                    s->b.stage->work_area,
                                    sizeof(s->b.stage->work_area)};
  /* REL100C passes full=false; do not add a full-checkpoint save counter. */
  if (gh_game_checkpoint_pose_002c05b0(&s->checkpoint, &b, position, rotation)) {
    *pc = s->checkpoint.frontier ? s->checkpoint.frontier : 0x2c05b0;
    return 1;
  }
  return 0;
}
static int room_r604_bridge_lock(gh_game_services *s, const char *name, uint32_t *pc)
{
  gh_om_object *lever = NULL;
  if (room_r206_find(s, name, 0x34f, &lever, pc))
    return 1;
  /* REL1D10 mode4 uses the -999.9 sentinel for both angles: lock only. */
  return lever && gh_om34f_set_lock_001a4f28(lever, 1, pc) != GH_PLACE_OK;
}
static void room_r604_bridge(void *context, int32_t arg)
{
  gh_game_services *s = context;
  if (!s)
    return;
  uint32_t *pc = &s->r604_frontier;
  *pc = 0;
  if (arg != -1 || !s->b.work || s->b.work->room != 0x604 || !s->r604_work.pointer || !s->b.init ||
      !s->room_state.active || s->room_state.size < 8) {
    *pc = 0xde0;
    return;
  }
  for (;;) {
    if (u32((const uint8_t *)s->b.work + 0x5ec) & 0x20000000u) {
      int state;
      if (room_r604_bridge_arm(s, 0, &state, pc))
        return;
      if (state == 2)
        break;
    }
    if (room_script_sleep(s, 1, pc))
      return;
  }
  if (room_wait_event_start_ok_002c3e88(s, pc))
    return;
  gh_soft_event_start start = {0};
  if (room_r100_start_soft(s, &start, 0, pc))
    return;
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A00", pc) || room_r604_bridge_arm(s, 8, NULL, pc) ||
      room_script_sleep(s, 20, pc) || room_r604_bridge_effect(s, pc) || room_r100_program_se(s, 0xe0, pc) ||
      room_script_sleep(s, 130, pc))
    return;
  if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 10, 1, pc) ||
      gh_r100_scroll_layer_alpha_002db318(&s->pools, &s->meshes, 10, 0, pc))
    return;
  float alpha = 0;
  do {
    if (room_r604_bridge_alpha_next(&alpha, pc) ||
        gh_r100_scroll_layer_alpha_002db318(&s->pools, &s->meshes, 10, alpha, pc) ||
        room_script_sleep(s, 1, pc))
      return;
  } while (alpha < 1.0f);
  if (gh_r100_scroll_layer_alpha_002db318(&s->pools, &s->meshes, 10, 1, pc) ||
      room_script_wait_camera(s, pc))
    return;
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc) || room_r604_bridge_arm(s, 11, NULL, pc))
    return;
  w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x80000000u);
  if (room_r604_bridge_checkpoint(s, pc) || room_script_sleep(s, 1, pc) ||
      room_r604_bridge_lock(s, "Lever01", pc) || room_r604_bridge_lock(s, "Lever02", pc))
    return;
  static const char *names[] = {"EX_FLR01", "EX_WAL01", "ST_WAL01"};
  for (unsigned i = 0; i < 3; i++) {
    uint32_t changed;
    if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, names[i], i < 2,
                                                 &changed)) {
      *pc = 0x1332d0;
      return;
    }
  }
  (void)room_schedule_minus_one(s, room_r604_boss, pc);
}
