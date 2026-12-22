/* Original R604 REL6E0/B28; included immediately before room_r604_init.
 * All suspended state belongs to the native task stack. No shared spawn
 * cursor is reused between these concurrent actors/tasks. */
static void room_r604_first_wave(void *context, int32_t arg)
{
  gh_game_services *s = context;
  if (!s)
    return;
  uint32_t *pc = &s->r604_frontier;
  if (arg != -1 || !s->r604_work.pointer) {
    *pc = 0x6e0;
    return;
  }
  if (room_script_wait_area(s, 5, pc))
    return;
  /*754: original bank2/BE.778 waits this exact issued voice to end. */
  uint32_t voice = 0;
  if (room_program_se_handle(s, 0xbe, &voice, pc) != GH_R100_SCRIPT_OK)
    return;
  if (voice) {
    for (;;) {
      gh_se_voice_info info;
      const gh_voice_status status = gh_se_voice_query(s->b.voices, voice, &info);
      if (status == GH_VOICE_BOUNDS)
        break; /* genuine handle retired by sound update */
      if (status != GH_VOICE_OK) {
        *pc = 0x778;
        return;
      }
      if (room_script_sleep(s, 1, pc))
        return;
    }
  }
  if (room_wait_event_start_ok_002c3e88(s, pc) || room_script_spawn_stamp(s, 3, pc))
    return;
  /* cEmWrap::setDropItem re-queries stamp3 and skips a null actor. */
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, 3, &actor)) {
    *pc = 0x295e38;
    return;
  }
  if (actor) {
    uint32_t handle = 0;
    if (gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle || !actor->view.bytes ||
        actor->view.size < 0x564) {
      *pc = 0x295e38;
      return;
    }
    w32(actor->view.bytes + 0x560, 0x3c2);
  }
  /*7CC/7EC precede startSoftEvent; do not move the cues after the camera. */
  if (room_r100_program_se(s, 0xc0, pc) || room_r100_program_se(s, 0xc1, pc))
    return;
  gh_soft_event_start start = {0};
  if (room_r100_start_soft(s, &start, 0, pc) ||
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 3, 0, pc))
    return;
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A06", pc) || room_script_wait_camera(s, pc))
    return;
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc))
    return;
  for (;;) {
    int dead;
    if (room_enemy_stamp_dead(s, 3, &dead, pc))
      return;
    if (dead)
      return; /* original task exit after genuine death/null wrapper */
    if (room_script_sleep(s, 1, pc))
      return;
  }
}

static void room_r604_second_wave(void *context, int32_t arg)
{
  gh_game_services *s = context;
  if (!s)
    return;
  uint32_t *pc = &s->r604_frontier;
  if (arg != -1 || !s->r604_work.pointer) {
    *pc = 0xb28;
    return;
  }
  if (room_script_wait_area(s, 6, pc))
    return;
  /*BB8..BE8 checks once when AT6 is hit. A living member exits this
  * task; it does not wait, kill it or synthesize a wave-clear flag. */
  unsigned dead_count = 0;
  for (uint8_t stamp = 1; stamp <= 3; stamp++) {
    int dead;
    if (room_enemy_stamp_dead(s, stamp, &dead, pc))
      return;
    dead_count += !!dead;
  }
  if (dead_count < 3)
    return;
  static const uint32_t point_bits[3] = {0x41cb0a3du, 0xc17b3333u, 0xc2d15c29u};
  float point[3];
  memcpy(point, point_bits, sizeof(point));
  if (room_wait_event_start_ok_002c3e88(s, pc))
    return;
  gh_soft_event_start start = {0};
  if (room_r100_start_soft(s, &start, 0, pc) || room_r100_program_se(s, 0x32, pc))
    return;
  for (uint8_t stamp = 4; stamp <= 6; stamp++) {
    if (room_script_spawn_stamp(s, stamp, pc) ||
        gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, stamp, 0, pc) ||
        gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp, point, 2, 0, 0x497423feu,
                                                   pc))
      return;
  }
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A05", pc) || room_script_wait_camera(s, pc))
    return;
  gh_soft_event_end end = {0};
  (void)room_r100_end_live_soft(s, &end, pc);
}
