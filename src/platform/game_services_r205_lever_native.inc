/* R205 REL0A18/0EA8/1000. Native scenario stacks retain each original
 * local across Sleep; RoomSave/Work are changed only by the authored calls. */
static int room_script_sleep(gh_game_services *, unsigned, uint32_t *);
static int room_script_spawn_stamp(gh_game_services *, uint8_t, uint32_t *);
static int room_script_wait_camera(gh_game_services *, uint32_t *);
static int room_enemy_stamp_dead(gh_game_services *, uint8_t, int *, uint32_t *);
static int room_r205_actor(gh_game_services *s, gh_game_title_player **actor, uint32_t *pc)
{
  if (gh_enemy_manager_get_00290868(s->b.init, 10, actor)) {
    *pc = 0x295978;
    return 1;
  }
  return 0;
}
static gh_scene_at_status room_r205_message_root(void *context, uint32_t handle, float matrix[16])
{
  gh_game_services *s = context;
  gh_game_title_player *actor = NULL;
  uint32_t current = 0, pc = 0;
  if (!s || !handle || s->b.work->room != 0x205 || room_r205_actor(s, &actor, &pc) || !actor ||
      !gh_enemy_ems_ema3_retirement_owner(s->enemies, handle) ||
      gh_enemy_ems_handle_for_actor(s->enemies, actor, &current) || current != handle ||
      !actor->view.bytes || actor->view.size < 0x642 || (u32(actor->view.bytes + 0x2fc) >> 16) != 0x2a3 ||
      u32(actor->view.bytes + 0x564) != 0x2a7 || (u32(actor->view.bytes + 0x640) & 0xffffu) != 10)
    return GH_AT_UNSUPPORTED;
  memcpy(matrix, actor->view.bytes + 0x80, 64);
  return GH_AT_OK;
}
static int room_r205_release_door(gh_game_services *s, gh_om_object *door, uint32_t *pc)
{
  if (!door)
    return 0;
  if (!door->view.bytes || door->view.size < 0x5a4 || door->runtime_created || door->source.type != 0x40f ||
      !door->initialization || gh_om_registered_model_owner(&door->initialization->model, NULL) != door) {
    *pc = 0x312708;
    return 1;
  }
  w32(door->view.bytes + 0x5a0, u32(door->view.bytes + 0x5a0) | 1u);
  return gh_om_retire_mark_00312708(&s->om_factory, door->handle, s->b.voices, pc) != 0;
}
/* 10E8 first queries5 wrappers, then the SAME native active manager list.
 * A missing wrapper is handled by isDead, not manufactured by this watcher. */
static int room_r205_escape_blocked(gh_game_services *s, int *blocked, uint32_t *pc)
{
  static const uint8_t stamps[] = {4, 5, 8, 9, 11};
  *blocked = 1;
  for (unsigned i = 0; i < 5; i++) {
    int dead;
    if (room_enemy_stamp_dead(s, stamps[i], &dead, pc))
      return 1;
    if (!dead)
      return 0;
  }
  uint32_t unused;
  if (gh_enemy_manager_count_dependency_002919c0(s->b.init, UINT32_MAX, &unused)) {
    *pc = 0x290868;
    return 1;
  }
  const gh_game_init_state *init = s->b.init;
  const void *cursor = init->enemy_top;
  while (cursor) {
    unsigned index = 0;
    while (index < 64 && cursor != init->enemies + 20 * index)
      index++;
    if (index == 64) {
      *pc = 0x290868;
      return 1;
    }
    const gh_game_title_player *a = init->enemy_actors[index];
    if (a) {
      if (!a->view.bytes || a->view.size < 0x615) {
        *pc = 0x11b8;
        return 1;
      }
      if (a->view.bytes[0x614] == 1)
        return 0;
    }
    const unsigned next = init->enemy_next[index];
    cursor = next == UINT8_MAX ? NULL : init->enemies + 20 * next;
  }
  *blocked = 0;
  return 0;
}
static void room_r205_escape_watch_00001000(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r205_task_frontier;
  if (argument || s->b.work->room != 0x205 || !s->r205_message.bytes) {
    *pc = 0x1000;
    return;
  }
  int changed;
  if (gh_scene_at_set_enabled(&s->scene_at, s->r205_message, 0, &changed)) {
    *pc = 0x2c0e60;
    return;
  }
  for (;;) {
    int dead;
    if (room_enemy_stamp_dead(s, 10, &dead, pc))
      return;
    if (dead)
      return;
    int blocked;
    if (room_r205_escape_blocked(s, &blocked, pc))
      return;
    if (!blocked)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  gh_game_title_player *actor = NULL;
  if (room_r205_actor(s, &actor, pc))
    return;
  if (actor) {
    uint32_t handle = 0;
    if (gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
        !gh_enemy_ems_ema3_retirement_owner(s->enemies, handle)) {
      *pc = 0x296180;
      return;
    }
    w32(actor->view.bytes + 0x560, 0x919);
    if (gh_enemy2a2_start_escape_00289028(actor)) {
      *pc = 0x289028;
      return;
    }
  }
  if (gh_scene_at_set_enabled(&s->scene_at, s->r205_message, 1, &changed)) {
    *pc = 0x2c0e48;
    return;
  }
  for (;;) {
    actor = NULL;
    if (room_r205_actor(s, &actor, pc))
      return;
    int16_t hp = 0;
    if (actor) {
      if (!actor->view.bytes || actor->view.size < 0x54c) {
        *pc = 0x295978;
        return;
      }
      memcpy(&hp, actor->view.bytes + 0x54a, 2);
    }
    if (!hp)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  if (gh_scene_at_set_enabled(&s->scene_at, s->r205_message, 0, &changed))
    *pc = 0x2c0e60;
}
/* Save/restore FEnv around each scalar operation, never across Sleep. */
static int room_r205_add(float a, float b, float *out)
{
  fenv_t prior;
  if (feholdexcept(&prior))
    return 1;
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&prior);
    return 1;
  }
  volatile float sum = a + b;
  const float result = sum;
  const int finite = isfinite(result);
  if (fesetenv(&prior) || !finite)
    return 1;
  *out = result;
  return 0;
}
static void room_r205_door_motion_00000ea8(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r205_task_frontier;
  if (argument || s->b.work->room != 0x205) {
    *pc = 0xea8;
    return;
  }
  gh_om_object *door = NULL;
  if (room_r206_find(s, "dr_01", 0x40f, &door, pc) || room_r100_program_se(s, 0xe, pc))
    return;
  if (!door)
    return; /* Original exits without publishing08000000 on this path. */
  if (!door->view.alias_f0 || door->view.size < 0x548) {
    *pc = 0x1b7680;
    return;
  }
  uint64_t key;
  memcpy(&key, door->view.bytes + 0x540, 8);
  uint32_t changed;
  if (gh_collision_scroll_set_key_enabled_001331b8(&s->scene_tables, &s->r100.collision, key, 0,
                                                   &changed)) {
    *pc = 0x1331b8;
    return;
  }
  float travelled = 0.1f;
  for (;;) {
    float z, next;
    memcpy(&z, door->view.alias_f0 + 8, 4);
    if (room_r205_add(z, 0.1f, &next)) {
      *pc = 0xf78;
      return;
    }
    memcpy(door->view.alias_f0 + 8, &next, 4);
    if (room_script_sleep(s, 1, pc))
      return;
    if (!(travelled < 10.0f))
      break;
    if (room_r205_add(travelled, 0.1f, &travelled)) {
      *pc = 0xfac;
      return;
    }
  }
  uint8_t *flags = (uint8_t *)s->b.work + 0x5ec;
  w32(flags, u32(flags) | 0x08000000u);
  (void)room_r205_release_door(s, door, pc);
}
static void room_r205_lever_00000a18(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r205_task_frontier;
  if (argument || !s->b.work || s->b.work->room != 0x205 || !s->r205_work.pointer ||
      !s->room_state.active || s->room_state.size < 8) {
    *pc = 0xa18;
    return;
  }
  gh_om_object *lever = NULL, *door = NULL;
  if (room_r206_find(s, "lv_01", 0x34f, &lever, pc) || room_r206_find(s, "dr_01", 0x40f, &door, pc))
    return;
  uint32_t changed;
  if (gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 2, 1,
                                                     &changed) ||
      gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 1, 0,
                                                     &changed)) {
    *pc = 0x133330;
    return;
  }
  uint8_t *saved = s->room_state.active + 4, *system = (uint8_t *)s->b.work + 0x5ec;
  if (!lever)
    w32(saved, u32(saved) | 0x40000000u);
  if (!(u32(saved) & 0x40000000u)) {
    for (;;) {
      int opened;
      if (gh_om34f_is_open_001a4f10(lever, &opened, pc))
        return;
      if (opened)
        break;
      if (room_script_sleep(s, 1, pc))
        return;
    }
    if (gh_om34f_set_lock_001a4f28(lever, 1, pc))
      return;
    static const uint8_t stamps[] = {8, 9, 11, 10};
    for (unsigned i = 0; i < 4; i++)
      if (room_script_spawn_stamp(s, stamps[i], pc))
        return;
    gh_game_title_player *actor = NULL;
    uint32_t handle = 0;
    if (room_r205_actor(s, &actor, pc))
      return;
    if (actor && (gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
                  !gh_enemy_ems_ema3_retirement_owner(s->enemies, handle))) {
      *pc = 0x2c2f90;
      return;
    }
    if (gh_scene_at_add_r205_escape_message_002c2f90(&s->scene_at, s->r205_work,
                                                     actor ? &actor->view : NULL, handle, s,
                                                     room_r205_message_root, &s->r205_message)) {
      *pc = s->scene_at.frontier ? s->scene_at.frontier : 0x2c2f90;
      return;
    }
    room_bind_messages(s, &s->r205_task_frontier, room_escape_message, NULL, 0, 0);
    if (room_r206_schedule(s, room_r205_escape_watch_00001000, 0, pc))
      return;
    gh_soft_event_start start = {0};
    gh_soft_event_end end = {0};
    gh_room_camera_start camera = {0};
    if (room_r100_start_soft(s, &start, 0, pc))
      return;
    for (unsigned i = 0; i < 4; i++) {
      if (gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, stamps[i], 0, pc) ||
          (i < 3 && gh_enemy_ems_set_stamp_alpha_00296230(s->enemies, s->b.init, stamps[i], 0, pc)))
        return;
    }
    if (room_r100_set_camera(s, &camera, "A00", pc) ||
        room_r206_schedule(s, room_r205_door_motion_00000ea8, 0, pc) || room_script_sleep(s, 75, pc))
      return;
    camera = (gh_room_camera_start){0};
    if (room_r100_set_camera(s, &camera, "A01", pc) || room_script_wait_camera(s, pc) ||
        room_r100_end_live_soft(s, &end, pc))
      return;
  } else {
    w32(system, u32(system) | 0x08000000u);
    if (room_r205_release_door(s, door, pc))
      return;
    if (lever && (gh_om34f_open_fix_001a4e00(lever, pc) || gh_om34f_set_lock_001a4f28(lever, 1, pc)))
      return;
  }
  while (!(u32(system) & 0x08000000u))
    if (room_script_sleep(s, 1, pc))
      return;
  w32(saved, u32(saved) | 0x40000000u);
  if (gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 2, 0,
                                                     &changed) ||
      gh_collision_scroll_set_layer_enabled_00133330(&s->scene_tables, &s->r100.collision, 1, 1, &changed))
    *pc = 0x133330;
}
