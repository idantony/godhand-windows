/* R607 REL B84..CBC and CE8/12A0. Original REL SHA256:
 *03daf01b4c90c94a5ad11712ada5b36a5895c136e0b741b5ba41e8aaa8e38fa7 */
static int room_exec_up_cut_sync_002c40c8(gh_game_services *, uint16_t, const char *, uint32_t *);
static const room_area_callback r607_fresh_rows[] = {
    {2, 0xce8, 0}, {3, 0xce8, 2}, {4, 0xce8, 1}, {5, 0x12a0, 0}};
static int room_r607_switch_scroll(gh_game_services *s, unsigned index, uint32_t *pc)
{
  static const char *names[3][3] = {
      {"Off_01", "On_01", "Blk_01"}, {"Off_02", "On_02", "Blk_02"}, {"Off_03", "On_03", "Blk_03"}};
  if (index >= 3) {
    *pc = 0x1398;
    return 1;
  }
  for (unsigned j = 0; j < 3; j++) {
    gh_title_player_view v;
    uint64_t key = 0;
    uint32_t handle = 0;
    const char *n = names[index][j];
    for (unsigned k = 0; k < 8 && n[k]; k++)
      key |= (uint64_t)(uint8_t)n[k] << (8 * k);
    if (gh_scene_search_scroll_002c5420(&s->pools, &s->meshes, key, &handle)) {
      *pc = 0x2c5420;
      return 1;
    }
    if (!handle)
      continue;
    const gh_scene_mesh_object *o = NULL;
    if (gh_scene_meshes_registered_root(&s->meshes, handle, &o, &v) || !v.bytes || v.size < 0x254 || !o ||
        !o->node) {
      *pc = 0x14b6f8;
      return 1;
    }
    w32(v.bytes + 0x250, j ? u32(v.bytes + 0x250) | 2u : u32(v.bytes + 0x250) & ~2u);
    if (gh_game_services_mask_actor_nodes(s, handle, ~1u, j ? 1 : 0, pc))
      return 1;
  }
  return 0;
}
static int room_r607_close_doors(gh_game_services *s, uint32_t *pc)
{
  gh_om_object *d[2] = {0};
  if (room_r206_find(s, "DoorL", 0x420, d, pc) || room_r206_find(s, "DoorR", 0x420, d + 1, pc))
    return 1;
  if (!d[0] || !d[1])
    return 0;
  for (unsigned i = 0; i < 2; i++) {
    if (d[i]->view.size != 0x6b0 || !d[i]->initialization ||
        gh_ol20_registered_owner(&d[i]->initialization->model, NULL) != d[i]) {
      *pc = 0x14fd98;
      return 1;
    }
    if (gh_om_door_set_close_001bd120(&d[i]->initialization->geometry_state) ||
        gh_om_door_set_lock_001bd178(&d[i]->initialization->geometry_state, 1)) {
      *pc = 0x1bd120;
      return 1;
    }
  }
  uint32_t changed;
  if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, "EX_DOOR", 1,
                                               &changed)) {
    *pc = 0x1332d0;
    return 1;
  }
  return 0;
}
/* REL1350 and getItemNumInRoom(2DDDF8) both traverse objbaseArray.
 * 1B8030 is the original item KIND predicate (3C0..3FF), not a dead bit. */
static int room_r607_supply_counts(gh_game_services *s, unsigned *zippos, unsigned *items,
                                   unsigned *enemies, uint32_t *pc)
{
  const gh_room_vector *v = NULL;
  *zippos = *items = *enemies = 0;
  if (gh_room_registry_view(&s->pools, 0x754c58, &v) || !v || v->count > v->capacity ||
      (v->count && !v->allocation.pointer)) {
    *pc = 0x1350;
    return 1;
  }
  for (uint32_t i = 0; i < v->count; i++) {
    gh_title_player_view actor;
    const uint32_t handle = u32((const uint8_t *)v->allocation.pointer + 4 * i);
    if (!handle || gh_game_services_actor_view(s, handle, &actor) || !actor.bytes || actor.size < 0x300) {
      *pc = 0x1350;
      return 1;
    }
    const unsigned kind = (unsigned)actor.bytes[0x2fe] | ((unsigned)actor.bytes[0x2ff] << 8);
    if (kind == 0x3b7)
      ++*zippos;
    if (kind >= 0x3c0 && kind < 0x400)
      ++*items;
  }
  /* The canonical native manager validates the SAME live list before the
  * REL19A8 additional object-kind test. No HP/active/stamp shortcut. */
  uint32_t validated;
  if (gh_enemy_manager_count_dependency_002919c0(s->b.init, 0x201, &validated)) {
    *pc = 0x19a8;
    return 1;
  }
  for (unsigned i = 0; i < 64; i++) {
    const gh_game_title_player *actor = s->b.init->enemy_actors[i];
    if (!actor || s->b.init->enemies[i * 20 + 16] != 1)
      continue;
    const gh_title_player_view *v = &actor->view;
    if (!v->bytes || v->size < 0x568) {
      *pc = 0x19a8;
      return 1;
    }
    unsigned kind = (unsigned)v->bytes[0x2fe] | ((unsigned)v->bytes[0x2ff] << 8);
    if (kind >= 0x200 && kind < 0x2a0 && u32(v->bytes + 0x564) == 0x201)
      ++*enemies;
  }
  return 0;
}
static int room_r607_inline_04a0(gh_game_services *, uint32_t *);
static int room_r607_supply_0408(gh_game_services *s, uint32_t *pc)
{
  float rate, timer;
  unsigned zippos, items, enemies;
  if (gh_enemy_manager_speed_rate_00292f50(s->b.init, s->b.work, &rate)) {
    *pc = 0x292f50;
    return 1;
  }
  if (room_r607_supply_counts(s, &zippos, &items, &enemies, pc))
    return 1;
  if (zippos > 1 || enemies >= 2 || items >= 20)
    return 0;
  uint8_t *work = s->r607_work.pointer;
  memcpy(&timer, work + 0x10, 4);
  fenv_t env;
  if (feholdexcept(&env)) {
    *pc = 0x408;
    return 1;
  }
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&env);
    *pc = 0x408;
    return 1;
  }
  volatile float next = timer - rate;
  timer = next;
  int finite = isfinite(timer);
  if (fesetenv(&env) || !finite) {
    *pc = 0x408;
    return 1;
  }
  memcpy(work + 0x10, &timer, 4);
  if (timer <= 0) {
    /* A new actual EntryEm invocation owns a fresh cursor; earlier canonical
   * actors and their real OM3B7 children remain registered and untouched. */
    if (s->r607_inline242.stage == 5) {
      memset(&s->r607_inline242, 0, sizeof(s->r607_inline242));
      s->r607_inline_enter = (gh_enemy_ems_set_call){0};
    }
    if (room_r607_inline_04a0(s, pc))
      return 1;
  }
  return 0;
}
static int room_r607_holds_zippo(gh_game_services *s, int *held, uint32_t *pc)
{
  *held = 0;
  const gh_title_player_view *p = &s->title_player.view;
  if (!p->bytes || p->size < 0x69c) {
    *pc = 0x1318;
    return 1;
  }
  const uint32_t handle = u32(p->bytes + 0x698);
  if (!handle)
    return 0;
  gh_title_player_view lighter;
  if (gh_game_services_actor_view(s, handle, &lighter) || !lighter.bytes || lighter.size < 0x300) {
    *pc = 0x1318;
    return 1;
  }
  *held = lighter.bytes[0x2fe] == 0xb7 && lighter.bytes[0x2ff] == 3;
  return 0;
}
/* Original610 is a persistent one-tick task, not a one-shot callback. */
static void room_r607_fresh_update(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r607_frontier;
  if (arg != -1 || !s->r607_work.pointer) {
    *pc = 0x610;
    return;
  }
  while (!(u32(s->room_state.active + 4) & 0x10000000u)) {
    for (unsigned i = 0; i < 3; i++) {
      int hit;
      if (room_script_area_hit(s, 9 + i, &hit, pc))
        return;
      if (!hit)
        continue;
      /* REL374..3C0 is a do/while(counter<=0): exactly ONE stamp 2*i. */
      uint8_t stamp = (uint8_t)(2 * i);
      int active;
      if (room_r802_active(s, stamp, &active, pc))
        return;
      if (!active) {
        if (gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, stamp, pc) ||
            gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp,
                                                       (const float *)s->title_player.view.alias_f0, 3, 0,
                                                       0x497423feu, pc))
          return;
      }
      if (room_set_area_enabled(s, (uint8_t)(9 + i), 0, pc))
        return;
    }
    if (room_r607_supply_0408(s, pc))
      return;
    for (unsigned i = 0; i < 3; i++) {
      gh_at_native_unit area;
      int held;
      if (gh_scene_at_find_id_002c3118(&s->scene_at, (uint16_t)(2 + i), &area) || !area.bytes ||
          area.size < 0x55) {
        *pc = 0x2c3118;
        return;
      }
      if (room_r607_holds_zippo(s, &held, pc))
        return;
      /* ActTypeSet(2C0DD8): +3A selected action, +54 unavailable action. */
      area.bytes[0x3a] = (uint8_t)(held ? 0x23 : 2);
      area.bytes[0x54] = 0x31;
      if (u32(s->room_state.active + 4) & (0x80000000u >> i)) {
        /* Actual next consumer is the ignition/camera event at754, not an
     * invented completion flag or silent skip of a burning source. */
        *pc = u32((const uint8_t *)s->r607_work.pointer + 0x1c + 4 * i) == 0x4528c000u ? 0x754 : 0x974;
        return;
      }
    }
    if (room_script_sleep(s, 1, pc))
      return;
  }
}
static int room_r607_fresh_setup(gh_game_services *s, uint32_t *pc)
{
  if (!s->r607_fresh_phase) {
    uint8_t cursor = (uint8_t)(s->r607_fresh_cursor + 1);
    gh_scene_status e = bind_room_area_callbacks(s, r607_fresh_rows, 4, &cursor, pc);
    s->r607_fresh_cursor = (uint8_t)(cursor - 1);
    if (e)
      return 1;
    s->r607_fresh_phase = 1;
  }
  if (s->r607_fresh_phase == 1) {
    uint8_t *work = s->r607_work.pointer;
    for (unsigned i = 0; i < 3; i++) {
      w32(work + 0x1c + 4 * i, 0);
      work[0x28 + i] = 1;
      w32(s->room_state.active + 4, u32(s->room_state.active + 4) & ~(0x80000000u >> i));
      if (room_r607_switch_scroll(s, i, pc))
        return 1;
    }
    s->r607_fresh_phase = 2;
  }
  if (s->r607_fresh_phase == 2) {
    static const unsigned layers[] = {10, 11, 21, 22, 23};
    for (unsigned i = 0; i < 5; i++)
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, layers[i], i < 2, pc))
        return 1;
    if (room_r607_close_doors(s, pc))
      return 1;
    s->r607_fresh_phase = 3;
  }
  if (s->r607_fresh_phase == 3) {
    if (room_schedule_minus_one(s, room_r607_fresh_update, pc))
      return 1;
    s->r607_fresh_phase = 4;
  }
  return 0;
}
static int room_r607_area_unit(gh_game_services *s, const void *identity, gh_at_native_unit *out,
                               unsigned *index)
{
  if (!s || !s->b.work || s->b.work->room != 0x607 || s->r607_stage != 8 || s->r607_fresh_phase != 4 ||
      !s->r607_work.pointer)
    return 1;
  for (unsigned i = 0; i < 4; i++) {
    if (gh_scene_at_find_id_002c3118(&s->scene_at, r607_fresh_rows[i].id, out))
      return 1;
    if (!out->bytes || out->bytes != identity)
      continue;
    const uint8_t *p = out->bytes;
    if (out->size != 0x9c || !(p[0x34] & 1) || p[0x36] != r607_fresh_rows[i].id || p[0x37] ||
        u32(p + 0x3c) != r607_fresh_rows[i].entry || u32(p + 0x40) != r607_fresh_rows[i].argument ||
        p[0x44] != 0xff)
      return 1;
    *index = i;
    return 0;
  }
  return 1;
}
static void room_r607_area_task(void *context, int32_t index)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r607_frontier;
  if (index < 0 || index >= 4 || !s->r607_work.pointer) {
    *pc = 0xce8;
    return;
  }
  uint32_t flags = u32(s->room_state.active + 4);
  if (index == 3) {
    if (!(flags & 0x10000000u))
      (void)room_exec_up_cut_sync_002c40c8(s, 0x1000, NULL, pc);
    return;
  }
  unsigned which = r607_fresh_rows[index].argument;
  if (flags & (0x80000000u >> which)) {
    (void)room_exec_up_cut_sync_002c40c8(s, 0x1004, NULL, pc);
    return;
  }
  const uint8_t *p = s->title_player.view.bytes;
  if (!p || s->title_player.view.size < 0x69c) {
    *pc = 0x1318;
    return;
  }
  const uint32_t handle = u32(p + 0x698);
  int lighter = 0;
  if (handle) {
    gh_title_player_view held;
    if (gh_game_services_actor_view(s, handle, &held) || !held.bytes || held.size < 0x300) {
      *pc = 0x1318;
      return;
    }
    lighter = held.bytes[0x2fe] == 0xb7 && held.bytes[0x2ff] == 3;
  }
  if (lighter) {
    /* Exact CE8 lazy table initialization and original PL00 setter12CD90. */
    static const uint32_t position[3][3] = {{0x42110a3du, 0xc21f5c29u, 0xc0666666u},
                                            {0x4243999au, 0xc21f5c29u, 0x41b91eb8u},
                                            {0x425ba3d7u, 0xc210147bu, 0x405b851fu}};
    static const uint32_t angle[] = {0xc000a3d7u, 0x3da3d70au, 0xc02f5c29u};
    gh_title_player_view *v = &s->title_player.view;
    if (!v->bytes || v->size < 0x674) {
      *pc = 0x12cd90;
      return;
    }
    memcpy(v->bytes + 0x660, position[which], 12);
    w32(v->bytes + 0x670, angle[which]);
    v->bytes[0x2f4] = 0;
    v->bytes[0x2f5] = 0x34;
    v->bytes[0x2f6] = 0;
    v->bytes[0x2f7] = 0;
    if (room_script_sleep(s, 25, pc))
      return;
    /* Next original call is positional SE2:21. Retain its real callsite
   * until that owner, looping2:22 and authored effects are restored. */
    *pc = 0xeb4;
    return;
  }
  uint8_t *work = s->r607_work.pointer;
  unsigned count = u32(work + 8);
  if (room_exec_up_cut_sync_002c40c8(s, count < 5 ? 0x1002 : 0x1001, NULL, pc))
    return;
  if (count < 5)
    w32(work + 8, u32(work + 8) + 1);
}
gh_scene_at_status gh_game_services_r607_action_offer(void *context, const gh_scene_at_task_request *r,
                                                      uint32_t *pc)
{
  gh_game_services *s = context;
  if (!s || !r || !pc)
    return GH_AT_ARGUMENT;
  if (r->entry_address != 0x2c2138)
    return gh_game_services_stage2_action_offer(context, r, pc);
  gh_at_native_unit u;
  unsigned i;
  *pc = 0x1f7858;
  if (r->argument_mode != 2 || r->raw_argument || room_r607_area_unit(s, r->unit.bytes, &u, &i) ||
      r->unit.handle != u.handle || r->unit.size != u.size || r->group != u.bytes[0x39] ||
      r->mode != u.bytes[0x3a])
    return GH_AT_UNSUPPORTED;
  gh_action_set_request action = {
      .priority = r->group, .life = r->mode, .callback_id = 0x2c2138, .argument = u.bytes, .kind = 2};
  int emitted;
  unsigned slot;
  if (gh_action_button_set_001f7858(&s->action_buttons, &action, &emitted, &slot, pc))
    return GH_AT_UNSUPPORTED;
  *pc = 0;
  return GH_AT_OK;
}
gh_action_step_status gh_game_services_r607_area_action(void *context, uint32_t entry, void *argument,
                                                        uint32_t *pc)
{
  gh_game_services *s = context;
  gh_at_native_unit u;
  unsigned i;
  if (!s || !pc)
    return GH_ACTION_STEP_ARGUMENT;
  *pc = 0x2c2138;
  if (entry != 0x2c2138 || room_r607_area_unit(s, argument, &u, &i))
    return GH_ACTION_STEP_UNSUPPORTED;
  if (gh_scenario_clear_pad_0031b410(s->b.work)) {
    *pc = 0x31b410;
    return GH_ACTION_STEP_CALLEE;
  }
  w32((uint8_t *)s->b.work + 8, 0);
  w32(u.bytes + 0x50, u32(u.bytes + 0x50) | 0x02000000u);
  gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
  int32_t slot;
  if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r607_area_task, s, (int32_t)i, &slot,
                                pc))
    return GH_ACTION_STEP_CALLEE;
  if (slot >= 0)
    w32(scene.bytes + 0x58 + (size_t)slot * 8, u.handle);
  *pc = 0;
  return GH_ACTION_STEP_OK;
}
