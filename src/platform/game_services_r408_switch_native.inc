/* Original R408 REL0388..077C and task 0AA8. The scenario can sleep
 * during SetEm, so look up each wrapper again when the script resumes. */
static int room_script_spawn_stamp(gh_game_services *, uint8_t, uint32_t *);
static int room_script_wait_camera(gh_game_services *, uint32_t *);

static int room_r408_center(gh_game_services *s, float position[3], uint32_t *pc)
{
  gh_at_native_unit area = {0};
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 3, &area) || !area.bytes ||
      gh_scene_at_center_002c0e78(area, position)) {
    *pc = 0x2c2a48;
    return 1;
  }
  return 0;
}

static int room_r408_inside(gh_game_services *s, const gh_game_title_player *target, int *hit, uint32_t *pc)
{
  *hit = 0;
  if (!target || !target->view.alias_f0) {
    *pc = 0x295ab8;
    return 1;
  }
  gh_at_native_unit area = {0};
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 2, &area)) {
    *pc = 0x2c3118;
    return 1;
  }
  if (!area.bytes)
    return 0;
  if (area.size < 0x50) {
    *pc = 0x2c2f08;
    return 1;
  }
  float point[4] = {0, 0, 0, 1};
  memcpy(point, target->view.alias_f0, 3 * sizeof(float));
  uint8_t world[0x30];
  const uint8_t *shape = area.bytes + 4;
  if (u32(area.bytes + 0x48)) {
    if (gh_scene_at_attached_shape_002c1d68(&s->scene_at, area, world)) {
      *pc = 0x2c1d68;
      return 1;
    }
    shape = world;
  }
  if (gh_scene_at_region_contains_001f83e8(shape, point, hit)) {
    *pc = 0x1f83e8;
    return 1;
  }
  return 0;
}

static int room_r408_goto(gh_game_services *s, uint8_t stamp, unsigned mode, uint32_t *pc)
{
  float destination[3];
  if (mode == 15) {
    gh_game_title_player *target = NULL;
    if (gh_enemy_manager_get_00290868(s->b.init, 0, &target)) {
      *pc = 0x290868;
      return 1;
    }
    if (!target || !target->view.alias_f0) {
      *pc = 0x295ab8;
      return 1;
    }
    memcpy(destination, target->view.alias_f0, sizeof(destination));
  } else if (mode == 4) {
    if (room_r408_center(s, destination, pc))
      return 1;
  } else {
    if (mode || !s->title_player.view.alias_f0) {
      *pc = 0x2db6b0;
      return 1;
    }
    memcpy(destination, s->title_player.view.alias_f0, sizeof(destination));
  }
  return gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp, destination, mode, 0,
                                                    0x497423feu, pc) != 0;
}

/* Original table at REL+F00 lists wrappers 1,2,3,4. The task first
 * watches the actor already spawned by the main camera sequence. */
static void room_r408_replacements(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  if (argument != -1 || !s->r408_work.pointer || !s->room_state.active || s->b.work->room != 0x408) {
    s->r408_task_frontier = 0xaa8;
    return;
  }
  uint8_t stamp = 1;
  for (;;) {
    int dead;
    if (room_enemy_stamp_dead(s, stamp, &dead, &pc))
      break;
    const int released = (u32(s->room_state.active + 4) & 0x40000000u) != 0;
    if (dead || released) {
      if (room_script_sleep(s, released ? 10 : 80, &pc))
        break;
      if (++stamp == 5) {
        gh_om_object *door = NULL;
        if (room_r206_find(s, "dor1", 0x35f, &door, &pc) ||
            (door && gh_om_door2_set_close_001bdc20(door, &pc)))
          break;
        return;
      }
      if (room_script_spawn_stamp(s, stamp, &pc) || room_enemy_stamp_dead(s, 0, &dead, &pc))
        break;
      unsigned mode = !dead ? 15 : (u32(s->room_state.active + 4) & 0x40000000u) ? 0 : 4;
      if (room_r408_goto(s, stamp, mode, &pc))
        break;
    }
    if (room_script_sleep(s, 1, &pc))
      break;
  }
  if (!s->r408_task_frontier)
    s->r408_task_frontier = pc ? pc : 0xaa8;
}

static int room_r408_live(gh_game_services *s, uint8_t stamp, gh_game_title_player **actor, uint32_t *pc)
{
  *actor = NULL;
  gh_game_title_player *v = NULL;
  int dead;
  if (gh_enemy_manager_get_00290868(s->b.init, stamp, &v)) {
    *pc = 0x290868;
    return 1;
  }
  if (!v)
    return 0;
  if (room_enemy_stamp_dead(s, stamp, &dead, pc))
    return 1;
  if (!v->view.bytes || v->view.size < 0x54c) {
    *pc = 0x295b38;
    return 1;
  }
  if (!dead && (int16_t)(u32(v->view.bytes + 0x548) >> 16) > 0)
    *actor = v;
  return 0;
}

static int room_r408_wait_switch(gh_game_services *s, int *substitute, uint32_t *pc)
{
  uint8_t *flags = (uint8_t *)s->b.work + 0x5ec;
  *substitute = -1;
  for (;;) {
    int dead, hit;
    gh_game_title_player *a = NULL;
    if (room_enemy_stamp_dead(s, 0, &dead, pc))
      return 1;
    if (dead) {
      if (!(u32(flags) & 0x80000000u)) {
        w32(flags, u32(flags) | 0x80000000u);
        for (uint8_t stamp = 1; stamp <= 4; stamp++) {
          if (room_r408_live(s, stamp, &a, pc) || (a && room_r408_goto(s, stamp, 4, pc)))
            return 1;
        }
      }
      for (uint8_t stamp = 1; stamp <= 4; stamp++) {
        if (room_r408_live(s, stamp, &a, pc))
          return 1;
        if (!a)
          continue;
        if (room_r408_inside(s, a, &hit, pc))
          return 1;
        if (hit) {
          if (room_stamp_muteki(s, stamp, 0x40a00000u, pc))
            return 1;
          *substitute = stamp;
          return 0;
        }
      }
    } else {
      if (gh_enemy_manager_get_00290868(s->b.init, 0, &a)) {
        *pc = 0x290868;
        return 1;
      }
      if (room_r408_inside(s, a, &hit, pc))
        return 1;
      if (hit)
        return 0;
    }
    if (room_script_sleep(s, 1, pc))
      return 1;
  }
}

#include "game_services_r408_bridge_native.inc"

static int room_r408_open(gh_game_services *s, uint32_t *pc)
{
  gh_om_object *door = NULL;
  if (room_r206_find(s, "dor1", 0x35f, &door, pc))
    return 1;
  if (!door) {
    *pc = 0x1bdda0;
    return 1;
  }
  if (gh_om_door2_set_open_type_001bdda0(door, 1, pc))
    return 1;
  float center[3];
  gh_soft_event_start start = {0};
  gh_room_camera_start camera = {0};
  if (room_r408_center(s, center, pc) || room_r100_start_soft(s, &start, 0, pc) ||
      room_r100_set_camera(s, &camera, "A00", pc) || room_script_spawn_stamp(s, 0, pc) ||
      gh_om_door2_set_open_001bdbf8(door, pc) || room_script_sleep(s, 15, pc))
    return 1;
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, 0, &actor)) {
    *pc = 0x290868;
    return 1;
  }
  if (actor && gh_enemy2a2_goto_switch_00289480(actor, center)) {
    *pc = 0x289480;
    return 1;
  }
  if (room_script_sleep(s, 40, pc) || room_script_spawn_stamp(s, 1, pc) || room_r408_goto(s, 1, 15, pc) ||
      room_script_sleep(s, 40, pc) || room_script_wait_camera(s, pc) || room_r100_end_soft(s, pc) ||
      room_schedule_minus_one(s, room_r408_replacements, pc))
    return 1;
  s->r408_task_stage = 5;
  int substitute, dead;
  if (room_r408_wait_switch(s, &substitute, pc) || room_enemy_stamp_dead(s, 0, &dead, pc))
    return 1;
  uint8_t *flags = s->room_state.active + 4;
  if (!dead)
    w32(flags, u32(flags) | 0x80000000u);
  uint32_t changed = 0;
  if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, "crenpas", 1,
                                               &changed) ||
      gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, "hg_la3", 0,
                                               &changed)) {
    *pc = 0x1332d0;
    return 1;
  }
  w32(flags, u32(flags) | 0x40000000u);
  gh_soft_event_start bridge = {0};
  gh_room_camera_start a01 = {0}, a02 = {0};
  if (room_r100_start_soft(s, &bridge, 0, pc) || room_enemy_stamp_dead(s, 0, &dead, pc))
    return 1;
  if (!dead && (gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 0, 0, pc) ||
                room_r100_set_camera(s, &a01, "A01", pc) || room_script_sleep(s, 75, pc)))
    return 1;
  if (substitute >= 0 &&
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, (uint8_t)substitute, 0, pc))
    return 1;
  if (room_r100_set_camera(s, &a02, "A02", pc) || room_r100_program_se(s, 0x32, pc))
    return 1;
  s->r408_task_stage = 6;
  return room_r408_bridge(s, substitute, pc);
}
