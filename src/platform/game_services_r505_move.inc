/* Supplied R505 REL81e737f5: Move3F8..7C0, demo7C0..898.
 * The original 2-D line helpers operate on (world X, world Z, 0, 1).
 * V0101 crossed with the literal(1,0,0,1) normalizes to(0,0,1,1).
 * Keep the constructed endpoints and projection order, rather than replace
 * the player's line projection with an unrelated collision shape. */
static float room_r505_add(float a, float b)
{
  volatile float c = a + b;
  return c;
}
static float room_r505_sub(float a, float b)
{
  volatile float c = a - b;
  return c;
}
static float room_r505_mul(float a, float b)
{
  volatile float c = a * b;
  return c;
}
static int room_r505_line_side(const float a[3], const float b[3], const float p[3])
{
  const float dx = room_r505_sub(b[0], a[0]), dy = room_r505_sub(b[1], a[1]);
  const float px = room_r505_sub(p[0], a[0]), py = room_r505_sub(p[1], a[1]);
  const float cross = room_r505_sub(room_r505_mul(dx, py), room_r505_mul(dy, px));
  return cross > 0 ? 1 : cross < 0 ? -1 : 0;
}
static int room_r505_project(const float a[3], const float b[3], const float p[3], float out[3])
{
  const float dx = room_r505_sub(b[0], a[0]), dy = room_r505_sub(b[1], a[1]),
              dz = room_r505_sub(b[2], a[2]);
  const float px = room_r505_sub(p[0], a[0]), py = room_r505_sub(p[1], a[1]),
              pz = room_r505_sub(p[2], a[2]);
  const float dot =
      room_r505_add(room_r505_add(room_r505_mul(dx, px), room_r505_mul(dy, py)), room_r505_mul(dz, pz));
  const float length =
      room_r505_add(room_r505_add(room_r505_mul(dx, dx), room_r505_mul(dy, dy)), room_r505_mul(dz, dz));
  if (!isfinite(dot) || !isfinite(length) || length <= 0)
    return 1;
  volatile float ratio = dot / length;
  out[0] = room_r505_add(a[0], room_r505_mul(ratio, dx));
  out[1] = room_r505_add(a[1], room_r505_mul(ratio, dy));
  out[2] = room_r505_add(a[2], room_r505_mul(ratio, dz));
  return !isfinite(out[0]) || !isfinite(out[1]) || !isfinite(out[2]);
}
static int room_r505_object(gh_game_services *s, gh_om_object **out, uint32_t *pc)
{
  gh_r100_om_view placed = {0};
  if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, "oms000", &placed, pc))
    return 1;
  const gh_om_object *o = room_registered_om(s, &placed);
  if (!o || !o->initialization || o->source.type != 0x3b0 || !o->view.alias_f0 ||
      gh_om3b0_registered_owner(&o->initialization->model, NULL) != o) {
    *pc = 0x14fd98;
    return 1;
  }
  /* Work+0 is the original pointer slot, represented by the same native handle. */
  if (u32(s->r505_work.pointer) != o->handle) {
    *pc = 0x14fd98;
    return 1;
  }
  *out = (gh_om_object *)o;
  return 0;
}
static int room_r505_player(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc || !s->b.work || s->b.work->room != 0x505 || !s->r505_work.pointer) {
    if (pc)
      *pc = 0x3f8;
    return 1;
  }
  *pc = 0;
  gh_title_player_view *player = &s->title_player.view;
  /* REL434/440 returns when Getplayer or Work->oms000 is null. */
  if (!player->bytes || !u32(s->r505_work.pointer))
    return 0;
  if (!player->alias_f0) {
    *pc = 0x292f50;
    return 1;
  }
  gh_om_object *o = NULL;
  if (room_r505_object(s, &o, pc))
    return 1;
  float player_xyz[3], object_xyz[3];
  memcpy(player_xyz, player->alias_f0, 12);
  memcpy(object_xyz, o->view.alias_f0, 12);
  if (!isfinite(player_xyz[0]) || !isfinite(player_xyz[2]) || !isfinite(object_xyz[0]) ||
      !isfinite(object_xyz[2])) {
    *pc = 0x156918;
    return 1;
  }
  fenv_t env;
  if (feholdexcept(&env)) {
    *pc = 0x156918;
    return 1;
  }
  if (fesetround(FE_TOWARDZERO)) {
    (void)fesetenv(&env);
    *pc = 0x156918;
    return 1;
  }
  const float left = room_r505_sub(object_xyz[0], 2.25f);
  const float a[3] = {left, room_r505_add(object_xyz[2], 1.0f), 0};
  const float b[3] = {left, room_r505_sub(object_xyz[2], 1.0f), 0};
  const float p[3] = {player_xyz[0], player_xyz[2], 0};
  const int side = room_r505_line_side(a, b, p);
  if (fesetenv(&env)) {
    *pc = 0x156918;
    return 1;
  }
  /* REL668 queries AT0 even when the player is on the negative side. */
  int hit = 0;
  if (room_script_area_hit(s, 0, &hit, pc))
    return 1;
  if (hit && side >= 0) {
    float projected[3];
    if (feholdexcept(&env)) {
      *pc = 0x157178;
      return 1;
    }
    if (fesetround(FE_TOWARDZERO)) {
      (void)fesetenv(&env);
      *pc = 0x157178;
      return 1;
    }
    const int bad = room_r505_project(a, b, p, projected);
    if (fesetenv(&env) || bad) {
      *pc = 0x157178;
      return 1;
    }
    memcpy(player->alias_f0, &projected[0], 4);
    memcpy(player->alias_f0 + 8, &projected[1], 4);
  }
  /* REL6F8 constructs the second line through(85.8,161.7). Only
  * its signed-side test is used; original78C writes the object's X only. */
  if (feholdexcept(&env)) {
    *pc = 0x156918;
    return 1;
  }
  if (fesetround(FE_TOWARDZERO)) {
    (void)fesetenv(&env);
    *pc = 0x156918;
    return 1;
  }
  const uint32_t center_bits[2] = {0x42ab999au, 0x4321b333u};
  float center_x, center_z;
  memcpy(&center_x, center_bits, 4);
  memcpy(&center_z, center_bits + 1, 4);
  const float c[3] = {center_x, room_r505_add(center_z, 1.0f), 0};
  const float d[3] = {center_x, room_r505_sub(center_z, 1.0f), 0};
  const float om[3] = {object_xyz[0], object_xyz[2], 0};
  const int clamp = room_r505_line_side(c, d, om) < 0;
  if (fesetenv(&env)) {
    *pc = 0x156918;
    return 1;
  }
  if (clamp)
    memcpy(o->view.alias_f0, &center_x, 4);
  return 0;
}
static void room_r505_demo(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  if (!s || !s->b.work || s->b.work->room != 0x505 || !s->r505_work.pointer || arg != -1) {
    if (s)
      s->r505_frontier = 0x7c0;
    return;
  }
  for (;;) {
    int hit = 0;
    if (room_script_area_hit(s, 6, &hit, &pc))
      goto stopped;
    if (hit == 1)
      break;
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
  if (room_wait_event_start_ok_002c3e88(s, &pc))
    goto stopped;
  gh_soft_event_start soft = {0};
  if (room_r100_start_soft(s, &soft, 0, &pc))
    goto stopped;
  ((uint8_t *)s->r505_work.pointer)[0x44] = 1;
  w32((uint8_t *)s->r505_work.pointer + 0x1c, 0x41300000u);
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A00", &pc))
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
  ((uint8_t *)s->r505_work.pointer)[0x44] = 0;
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, &pc))
    goto stopped;
  gh_om_object *o = NULL;
  if (room_r505_object(s, &o, &pc))
    goto stopped;
  if (gh_om3b0_set_collision_001b35d0(o, &pc)) {
    if (!pc)
      pc = 0x1b35d0;
    goto stopped;
  }
/* Task return is the native task manager's original exit, not another event. */
stopped:
  if (pc && !s->r505_frontier)
    s->r505_frontier = pc;
}
