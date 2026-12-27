static int room_script_release_stamp(gh_game_services *, uint8_t, uint32_t *);
static int room_script_spawn_stamp(gh_game_services *, uint8_t, uint32_t *);

/* REL0328..03FC: the stamp-2 spectator and the two battle placements
 * are distinct cEmWrap objects. Mark the spectator's own save row before
 * unlinking it, then let SetEm resolve the fight from the two EMS rows. */
static int room_r401_begin_fight(gh_game_services *s, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, 2, &actor)) {
    *pc = 0x295978;
    return 1;
  }
  if (actor) {
    if (!actor->view.bytes || actor->view.size < 0x642) {
      *pc = 0x28fb08;
      return 1;
    }
    uint16_t stamp;
    memcpy(&stamp, actor->view.bytes + 0x640, sizeof(stamp));
    if (stamp != 0xff && room_mark_stamp_dead_002befe8(s, stamp, pc))
      return 1;
  }
  return room_script_release_stamp(s, 2, pc) || room_script_spawn_stamp(s, 0, pc) ||
         room_script_spawn_stamp(s, 1, pc);
}

/* REL03FC..048C. On checkpoint resume the EMS manager has already
 * restored the placements. Only the lead actor controls the exit. */
static void room_r401_arena(gh_game_services *s, uint32_t *pc)
{
  if (gh_game_cockpit_show_middle_boss(s->cockpit)) {
    *pc = 0x3fc;
    return;
  }
  if (!s->b.sound_control) {
    *pc = 0x2d0ab8;
    return;
  }
  s->b.sound_control->bgm_state_13c = 1;
  for (;;) {
    int dead;
    if (room_enemy_stamp_dead(s, 0, &dead, pc))
      return;
    if (dead == 1)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x40000000u);
  if (room_play_event_wait(s, 0x37, pc))
    return;
  const float zero[3] = {0};
  if (room_event_begin_jump(s, 0x21, zero, 0, 0, 0, 1, pc) && !*pc)
    *pc = 0x2c4548;
}
