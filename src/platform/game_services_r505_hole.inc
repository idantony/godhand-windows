/* R505 supplied RELF58..140C, HoleTask. The task has an original
 * persistent stack; sleeps preserve reset/fade/camera and spawn cursors. */
static int room_r606_drop(gh_game_services *, uint8_t, uint32_t, uint32_t *);
static int room_r505_hole_hit(gh_game_services *s, const gh_om_object *o, int *hit, uint32_t *pc)
{
  gh_at_native_unit area = {0};
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 5, &area)) {
    *pc = 0x2c3118;
    return 1;
  }
  *hit = 0;
  if (!area.bytes)
    return 0;
  if (area.size < 0x54 || !o->view.alias_f0) {
    *pc = 0x2c2f08;
    return 1;
  }
  /*2C2F08 calls2C1D68 to transform a parented shape. Preserve the
  * real missing parent transform, rather than test untransformed data. */
  if (u32(area.bytes + 0x48)) {
    *pc = 0x2c1d68;
    return 1;
  }
  float point[3];
  memcpy(point, o->view.alias_f0, 12);
  if (gh_scene_at_region_contains_001f83e8(area.bytes + 4, point, hit)) {
    *pc = 0x1f83e8;
    return 1;
  }
  return 0;
}
static int room_r505_event_ready(gh_game_services *s, int *ready, uint32_t *pc)
{
  *ready = 0;
  if (u32((const uint8_t *)s->b.work + 0x5e4) & 0x40000000u)
    return 0;
  const gh_title_player_view *v = &s->title_player.view;
  if (!v->bytes || v->size < 0x15f8) {
    *pc = 0x12baf0;
    return 1;
  }
  *ready = !!(u32(v->bytes + 0x15f4) & 0x400u) || (!v->bytes[0x2f4] && v->bytes[0x2f5] < 4);
  return 0;
}
static int room_r505_hole_layers(gh_om_object *o, uint32_t *pc)
{
  gh_actor_model *model = &o->initialization->model;
  const uint8_t layer[2] = {0, 0x40};
  for (unsigned pass = 0; pass < 2; pass++)
    for (unsigned i = 0; i < model->script.mesh_count; i++) {
      const gh_actor_node_packets *node = NULL;
      if (gh_actor_model_packet_at(model, i, &node)) {
        *pc = 0x14b6f8;
        return 1;
      }
      if (node->node[0x40c] != layer[pass])
        continue;
      const uint32_t old = u32(node->node + 0x380);
      w32(node->node + 0x380, pass ? (old & ~1u) : (old | 1u));
    }
  return 0;
}
static void room_r505_hole(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  if (!s || arg != -1 || !s->b.work || s->b.work->room != 0x505 || !s->r505_work.pointer) {
    if (s)
      s->r505_frontier = 0xf58;
    return;
  }
  /*OriginalF8C exits the task if Work->oms000 is null. */
  if (!u32(s->r505_work.pointer))
    return;
  gh_om_object *o = NULL;
  for (;;) {
    if (room_r505_object(s, &o, &pc))
      goto stopped;
    int hit = 0;
    if (room_r505_hole_hit(s, o, &hit, &pc))
      goto stopped;
    if (hit == 1)
      break;
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
  if (!s->b.display || !s->b.fade) {
    pc = 0x307208;
    goto stopped;
  }
  const uint8_t *work = (const uint8_t *)s->b.work;
  const gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin,
                                       u32(work + 0x564), u32(work + 0x5e0)};
  if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000u, 15)) {
    pc = 0x307208;
    goto stopped;
  }
  ((uint8_t *)s->r505_work.pointer)[0x45] = 1;
  if (gh_scenario_stop_input_0031afa0(s->b.work)) {
    pc = 0x31afa0;
    goto stopped;
  }
  int reset = 0;
  for (;;) {
    int ready = 0;
    if (room_r505_event_ready(s, &ready, &pc))
      goto stopped;
    if (ready)
      break;
    if (!reset && (gh_screen_fade_status_00307718(s->b.fade) & 4u)) {
      if (room_soft_end_clear(s, &s->title_player.view, &pc))
        goto stopped;
      reset = 1;
    }
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
  if (!reset && room_soft_end_clear(s, &s->title_player.view, &pc))
    goto stopped;
  w32((uint8_t *)s->b.work + 0x5d8, u32(work + 0x5d8) & ~0x02000000u);
  gh_soft_event_start soft = {0};
  if (room_r100_start_soft(s, &soft, 0, &pc))
    goto stopped;
  while (!(gh_screen_fade_status_00307718(s->b.fade) & 4u))
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 8, 0, 0xff000000u, 0, 15)) {
    pc = 0x307208;
    goto stopped;
  }
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A01", &pc))
    goto stopped;
  if (room_r505_object(s, &o, &pc))
    goto stopped;
  const uint32_t xyz[3] = {0x431a0000u, 0x414428f6u, 0x4321b333u};
  memcpy(o->view.alias_f0, xyz, 12);
  memcpy(o->view.bytes + 0x490, xyz, 12);
  const gh_actor_part *part = NULL;
  if (!o->view.bytes[0x2b4] || gh_actor_model_part_at(&o->initialization->model, 0, &part) ||
      !part->bytes) {
    pc = 0x1f7da0;
    goto stopped;
  }
  fenv_t env;
  if (feholdexcept(&env)) {
    pc = 0x1f7da0;
    goto stopped;
  }
  if (fesetround(FE_TOWARDZERO)) {
    (void)fesetenv(&env);
    pc = 0x1f7da0;
    goto stopped;
  }
  const uint32_t angle_bits[3] = {0x431c2666u, 0x3e19999au, 0x3fe00000u};
  float bound, bias, radius, x;
  memcpy(&bound, angle_bits, 4);
  memcpy(&bias, angle_bits + 1, 4);
  memcpy(&radius, angle_bits + 2, 4);
  memcpy(&x, xyz, 4);
  volatile float a = room_r505_sub(room_r505_sub(bound, x), bias) / radius;
  float angles[4] = {0, 0, a, 1}, adjusted[4];
  if (fesetenv(&env)) {
    pc = 0x1f7da0;
    goto stopped;
  }
  if (gh_actor_euler_adjust_001f7da0(angles, adjusted, GH_STATIC_BINARY32_REFERENCE, &pc))
    goto stopped;
  memcpy(part->bytes + 0x100, adjusted, 12);
  const uint32_t velocity[3] = {0x3dcccccdu, 0, 0};
  memcpy(o->view.bytes + 0x610, velocity, 12);
  const uint32_t threshold_bits = 0x412851ecu;
  float threshold;
  memcpy(&threshold, &threshold_bits, 4);
  for (;;) {
    int ended = 0;
    if (room_r100_camera_ended(s, &ended, &pc))
      goto stopped;
    if (ended)
      break;
    if (room_r505_object(s, &o, &pc))
      goto stopped;
    float y;
    memcpy(&y, o->view.alias_f0 + 4, 4);
    if (!isfinite(y)) {
      pc = 0x12a8;
      goto stopped;
    }
    if (y <= threshold)
      break;
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
  if (room_r100_program_se(s, 0x70, &pc))
    goto stopped;
  if (room_r505_object(s, &o, &pc))
    goto stopped;
  memset(o->view.bytes + 0x610, 0, 12);
  if (room_script_sleep(s, 15, &pc))
    goto stopped;
  if (room_r505_object(s, &o, &pc) || room_r505_hole_layers(o, &pc))
    goto stopped;
  o->view.bytes[0x2f5] = 1;
  gh_enemy_ems_set_call spawn = {0};
  gh_game_title_player *enemy = NULL;
  if (gh_enemy_ems_set_002952d0(s->enemies, &spawn, 0, &enemy, &pc))
    goto stopped;
  if (room_r606_drop(s, 0, 0x9c1, &pc) || room_script_sleep(s, 90, &pc))
    goto stopped;
  for (;;) {
    int ended = 0;
    if (room_r100_camera_ended(s, &ended, &pc))
      goto stopped;
    if (ended)
      break;
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, &pc))
    goto stopped;
  if (room_r100_collision(s, "EX_FLR01", 1, &pc) || room_r100_collision(s, "EX_WAL02", 0, &pc))
    goto stopped;
  if (room_r505_object(s, &o, &pc))
    goto stopped;
  if (gh_om3b0_release_collision_001b3628(o, &pc)) {
    if (!pc)
      pc = 0x1b3628;
    goto stopped;
  }
stopped:
  if (pc && !s->r505_frontier)
    s->r505_frontier = pc;
}
