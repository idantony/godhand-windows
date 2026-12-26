/* REL1378 second true tower: original seven-case scroll/camera task.
 * Coroutine locals remain on the native scenario task stack across sleep. */
static int room_r700_second_fade(gh_game_services *s, unsigned state, unsigned ticks, uint32_t *pc)
{
  if (!s->b.display || !s->b.fade || !s->b.work) {
    *pc = 0x307208;
    return 1;
  }
  const uint8_t *work = (const uint8_t *)s->b.work;
  const gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin,
                                       u32(work + 0x564), u32(work + 0x5e0)};
  if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, (uint8_t)state, 0, state == 8 ? 0xff000000u : 0,
                                    state == 8 ? 0 : 0xff000000u, ticks)) {
    *pc = 0x307208;
    return 1;
  }
  return 0;
}
static int room_r700_second_scrolls(gh_game_services *s, gh_title_player_view views[4],
                                    const float delta[3], const float *fixed, uint32_t *pc)
{
  static const char *const names[] = {"_p00", "_p01", "_p02", "_p03"};
  fenv_t env;
  if (feholdexcept(&env)) {
    *pc = 0x1678;
    return 1;
  }
  if (fesetround(FE_TOWARDZERO)) {
    (void)fesetenv(&env);
    *pc = 0x1678;
    return 1;
  }
  for (unsigned i = 0; i < 4; i++) {
    gh_title_player_view now;
    if (room_r700_scroll(s, names[i], &now, pc) || now.bytes != views[i].bytes ||
        (now.bytes && (!now.alias_f0 || now.alias_f0 != views[i].alias_f0))) {
      (void)fesetenv(&env);
      if (!*pc)
        *pc = 0x2c5420;
      return 1;
    }
    if (!now.bytes)
      continue;
    float pos[3];
    memcpy(pos, now.alias_f0, 12);
    for (unsigned j = 0; j < 3; j++) {
      volatile float value = fixed ? fixed[j] : pos[j] + delta[j];
      if (!isfinite(value)) {
        (void)fesetenv(&env);
        *pc = 0x1678;
        return 1;
      }
      pos[j] = value;
    }
    memcpy(now.alias_f0, pos, 12);
  }
  if (fesetenv(&env)) {
    *pc = 0x1678;
    return 1;
  }
  return 0;
}
static void room_r700_second_tower_body(gh_game_services *s, int32_t arg, uint32_t *pc)
{
  if (arg != -1 || !s->r700_work.pointer || !s->module.bound || s->module.room != 0x700 ||
      s->module.vector_constructors != 1 || !s->room_state.active || s->room_state.size < 0x1620) {
    *pc = 0x1378;
    return;
  }
  const unsigned selected = s->room_state.active[0x161c];
  if (selected >= 5) {
    *pc = 0x13e0;
    return;
  }
  gh_soft_event_start start = {0};
  if (room_wait_event_start_ok_002c3e88(s, pc) || room_r100_start_soft(s, &start, 0, pc) ||
      room_r700_second_fade(s, 10, 30, pc))
    return;
  unsigned state = 0;
  float contact[3] = {0, 0, 0}, delta[3] = {0, .25f, 0};
  gh_title_player_view scrolls[4] = {{0}};
  gh_room_camera_start camera0 = {0}, camera1 = {0};
  for (;;) {
    if (state == 0) {
      if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
        gh_om_object *tower = NULL;
        if (room_r206_find(s, r700_tower_names[selected], 0x40e, &tower, pc))
          return;
        if (tower && gh_om_retire_mark_00312708(&s->om_factory, tower->handle, s->b.voices, pc))
          return;
        uint8_t *flags = (uint8_t *)s->b.work + 0x5ec;
        w32(flags, u32(flags) | 0xc0000000u);
        static const char *const names[] = {"_p00", "_p01", "_p02", "_p03"};
        for (unsigned i = 0; i < 4; i++)
          if (room_r700_scroll(s, names[i], &scrolls[i], pc))
            return;
        state = 1;
      }
    } else if (state == 1) {
      if (room_r700_second_fade(s, 8, 15, pc) || room_r100_set_camera(s, &camera0, "A00", pc))
        return;
      uint32_t sound;
      if (room_program_se_handle(s, 0xff, &sound, pc) != GH_R100_SCRIPT_OK)
        return;
      state = 2;
    } else if (state == 2) {
      if (room_r700_second_scrolls(s, scrolls, delta, NULL, pc))
        return;
      contact[1] += .25f;
      int ended;
      if (room_r100_camera_ended(s, &ended, pc))
        return;
      if (ended)
        state = 3;
    } else if (state == 3) {
      if (room_r700_second_fade(s, 10, 15, pc))
        return;
      state = 4;
    } else if (state == 4) {
      if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
        for (unsigned i = 0; i < 4; i++)
          if (scrolls[i].bytes) {
            gh_title_player_view now;
            static const char *const names[] = {"_p00", "_p01", "_p02", "_p03"};
            if (room_r700_scroll(s, names[i], &now, pc) || now.bytes != scrolls[i].bytes || !now.alias_f0) {
              if (!*pc)
                *pc = 0x2c5420;
              return;
            }
            const float y = 45;
            memcpy(now.alias_f0 + 4, &y, 4);
          }
        delta[1] = 0;
        delta[2] = .5f;
        memset(contact, 0, sizeof(contact));
        if (room_r100_set_camera(s, &camera1, "A01", pc) || room_r700_second_fade(s, 8, 15, pc))
          return;
        state = 5;
      } else if (room_r700_second_scrolls(s, scrolls, delta, NULL, pc))
        return;
    } else if (state == 5) {
      if (room_r700_second_scrolls(s, scrolls, delta, NULL, pc))
        return;
      contact[2] += .5f;
      if (contact[2] >= 70) {
        memset(contact, 0, sizeof(contact));
        state = 6;
      }
    } else if (state == 6) {
      const float final[3] = {-7, 45, 49.35f};
      if (room_r700_second_scrolls(s, scrolls, delta, final, pc))
        return;
      /* REL1914: execute the real room1:2 SetEffect; unsupported EST/ESP
    * consumers keep their own precise frontier and are never bypassed. */
      gh_effect_create_call effect = {0};
      const gh_effect_create_request request = {.bank = 1, .index = 2, .mode = -1, .selector = -1};
      const gh_effect_create_bindings bindings = {
          .storage = player_effect_storage(s),
          .work = s->b.work,
          .random = &s->b.init->random,
          .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
      if (gh_effect_create_begin(&effect, &request) || gh_game_effect_create_00306528(&effect, &bindings) ||
          !effect.complete) {
        *pc = effect.frontier ? effect.frontier : 0x306528;
        return;
      }
      if (room_script_sleep(s, 90, pc))
        return;
      gh_soft_event_end end = {0};
      if (room_r100_end_live_soft(s, &end, pc))
        return;
      /* 124F60(0,1) unconditionally calls13B9B8 then138D40. */
      if (room_soft_end_camera_both(s, pc))
        return;
      const gh_effect_release_bindings storage = player_effect_storage(s);
      unsigned next_esp = 0;
      if (gh_effect_r700_second_kill_00306168(&storage, &next_esp, pc))
        return;
      gh_effect_create_call settle = {0};
      const gh_effect_create_request settle_request = {.bank = 1, .index = 1, .mode = -1, .selector = -1};
      if (gh_effect_create_begin(&settle, &settle_request) ||
          gh_game_effect_create_00306528(&settle, &bindings) || !settle.complete) {
        *pc = settle.frontier ? settle.frontier : 0x306528;
        return;
      }
      if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 100, 1, pc))
        return;
      if (!s->b.voices || !s->b.sound_scene) {
        *pc = 0x2cb968;
        return;
      }
      const float sound_position[4] = {-7, .5f, 49.35f, 1};
      uint32_t sound;
      if (gh_se_voice_request_ts_002cb968(s->b.voices, 2, 0x100, sound_position,
                                          &s->b.sound_scene->ts_environment, &sound)) {
        *pc = gh_se_voice_frontier(s->b.voices);
        if (!*pc)
          *pc = 0x2cb968;
        return;
      }
      if (room_set_area_enabled(s, 13, 1, pc) || room_set_area_enabled(s, 14, 0, pc))
        return;
      w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x20000000u);
      if (!s->title_player.view.alias_f0) {
        *pc = 0x1a40;
        return;
      }
      uint32_t saved[3], checkpoint[3];
      memcpy(saved, s->title_player.view.alias_f0, 12);
      memcpy(checkpoint, s->module.vectors.r700_3280[selected], 12);
      const gh_title_player_view *aux = s->player_tail.active_child && s->player_tail.child_original_return
                                            ? &s->player_child.object.view
                                            : NULL;
      if (gh_title_player_set_script_position_0012ce60(&s->title_player.view, aux, checkpoint)) {
        *pc = 0x12ce60;
        return;
      }
      if (room_r100_checkpoint(s, pc))
        return;
      if (gh_title_player_set_script_position_0012ce60(&s->title_player.view, aux, saved)) {
        *pc = 0x12ce60;
        return;
      }
      uint8_t *flags = (uint8_t *)s->b.work + 0x5ec;
      w32(flags, u32(flags) & 0x3fffffffu);
      if (room_schedule_minus_one(s, room_r700_reinforce, pc) ||
          room_schedule_minus_one(s, room_r700_towers, pc))
        return;
      return;
    } else {
      *pc = 0x1474;
      return;
    }
    if (room_script_sleep(s, 1, pc))
      return;
  }
}
static void room_r700_second_tower(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  room_r700_second_tower_body(s, arg, &pc);
  if (pc && !s->r700_frontier)
    s->r700_frontier = pc;
}
