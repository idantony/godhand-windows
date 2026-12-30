/* R001 tasks share the room allocation. The ten AT records are borrowed
 * slices and no PS2 address is written into the host-side links. */
static void room_r001_fault(gh_game_services *s, uint32_t at)
{
  if (!s->r001_task_frontier)
    s->r001_task_frontier = at;
}

static void room_r001_task_c70(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint8_t *flags = (uint8_t *)s->b.work + 0x5ec;
  (void)argument;
  w32(flags, u32(flags) & 0x7fffffffu);
  while (!s->r001_task_frontier) {
    for (unsigned stamp = 0; stamp < 15; ++stamp) {
      gh_game_title_player *actor = NULL;
      if (gh_enemy_manager_get_00290868(s->b.init, (uint8_t)stamp, &actor)) {
        room_r001_fault(s, 0x295978);
        return;
      }
      /* GetVital and GetVitalMax both return zero for absent slots. */
      if (!actor)
        continue;
      if (!actor->view.bytes || actor->view.size < 0x54c) {
        room_r001_fault(s, 0x295dc8);
        return;
      }
      if (memcmp(actor->view.bytes + 0x548, actor->view.bytes + 0x54a, 2)) {
        w32(flags, u32(flags) | 0x80000000u);
        break;
      }
    }
    if (u32(flags) & 0x80000000u) {
      /* REL DB4 starts the separate Kurohuku battle sequence. */
      room_r001_fault(s, 0xdb4);
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1)) {
      room_r001_fault(s, 0x2d5aa0);
      return;
    }
  }
}

static int room_r001_message_area(gh_game_services *s, unsigned index, gh_at_native_unit *out)
{
  static const uint8_t stamps[] = {14, 3, 2, 9, 11, 0, 7, 8, 10, 12};
  gh_game_title_player *actor = NULL;
  uint32_t pc = 0;
  int dead = 1;
  if (index >= 10 || gh_enemy_manager_get_00290868(s->b.init, stamps[index], &actor))
    return 0x295978;
  if (index) {
    if (actor && gh_r100_enemy_dead_0028fb38(&s->room_state, actor, &dead))
      return 0x28fb38;
    if (!actor || dead)
      return 0;
  }
  if (index != 1 && index != 5 && index != 9 &&
      gh_collision_solid_set_priority_00135210(&s->collision_solids, actor ? &actor->view : NULL, 0, &pc))
    return pc ? (int)pc : 0x135210;
  float position[3] = {0};
  if (actor) {
    if (!actor->view.alias_f0)
      return 0x295ca8;
    memcpy(position, actor->view.alias_f0, sizeof(position));
  }
  if (gh_scene_at_add_r001_message_002c2f90(&s->scene_at, s->r001_work, index, position,
                                            room_r000_clear_count(s) != 0, out))
    return s->scene_at.frontier ? (int)s->scene_at.frontier : 0x2c2f90;
  room_bind_messages(s, &s->r001_task_frontier, room_r001_talk_unit, NULL, 0, 0);
  return 0;
}

/* REL 11D0..139C selects the dealer hint every frame, including after
 * purchasing a skill or reel without leaving the room. */
static uint16_t room_r001_dealer_hint(const gh_game_services *s)
{
  const uint8_t *work = (const uint8_t *)s->b.work;
  const uint8_t *save = s->b.save.bytes;
  const uint32_t cheats = u32(work + 0x59c);
  const int cleared = room_r000_clear_count(s) != 0;
  const int stage3 = room_r000_clear_stage(s, 3);
  const int flag = (u32(work + 0x588) & 0x04000000u) != 0;
  if (!cleared && !(cheats & 0x800000u)) {
    if (save[0xb0 + 0x42] & 0x80u)
      return 0x1005;
    if (stage3 && (save[0xb0 + 0x2c] & 0x80u))
      return 0x100a;
  }
  if ((cleared || stage3) && !flag)
    return 0x1008;
  const uint32_t reels = (cheats & 2) ? UINT32_MAX : u32(save + 0x130);
  const uint32_t required = (1u << 0) | (1u << 9) | (1u << 30);
  if (!cleared && stage3 && (reels & required) != required)
    return 0x1009;
  return (cleared ? flag : (reels & (1u << 30)) != 0) ? 0x1007 : 0x1006;
}

static void room_r001_task_10d8(void *context, int32_t argument)
{
  gh_game_services *s = context;
  gh_at_native_unit dealer = {0};
  (void)argument;
  int pc = room_r001_message_area(s, 0, &dealer);
  if (pc) {
    room_r001_fault(s, (uint32_t)pc);
    return;
  }
  while (!s->r001_task_frontier) {
    const uint16_t message = room_r001_dealer_hint(s);
    memcpy(dealer.bytes + 0x5e, &message, 2);
    if (gh_task_threads_sleep(s->scenario_threads, 1)) {
      room_r001_fault(s, 0x2d5aa0);
      return;
    }
  }
}

static void room_r001_task_13b8(void *context, int32_t argument)
{
  gh_game_services *s = context;
  (void)argument;
  for (unsigned index = 1; index < 10 && !s->r001_task_frontier; ++index) {
    gh_at_native_unit area = {0};
    int pc = room_r001_message_area(s, index, &area);
    if (pc)
      room_r001_fault(s, (uint32_t)pc);
  }
}
