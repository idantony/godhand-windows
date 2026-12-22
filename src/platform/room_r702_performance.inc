#include "../core/game_effect_r702.h"
static void room_r702_performance(void *, int32_t);
static int room_r702_effect(gh_game_services *s, unsigned index, const gh_actor_model *model, uint32_t *pc)
{
  gh_effect_create_call call = {0};
  gh_effect_status status;
  if (model)
    status = gh_effect_create_r702_wave_begin_00306838(&call, model);
  else {
    const gh_effect_create_request request = {.bank = 1, .index = index, .mode = -1, .selector = -1};
    status = gh_effect_create_begin(&call, &request);
  }
  const gh_effect_create_bindings b = {.storage = player_effect_storage(s),
                                       .work = s->b.work,
                                       .random = &s->b.init->random,
                                       .model = model,
                                       .atan_coeff =
                                           s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
  if (!status)
    status = gh_game_effect_create_00306528(&call, &b);
  if (status || !call.complete) {
    *pc = call.frontier ? call.frontier : 0x306528;
    return 1;
  }
  return 0;
}
static int room_r702_wave_span(gh_game_services *s, unsigned *first, unsigned *count, uint32_t *pc)
{
  if (!s->room_state.active || s->room_state.size < 0x1614) {
    *pc = 0x2bf108;
    return 1;
  }
  const uint32_t wave = u32(s->room_state.active + 0x1610);
  *first = wave == 0 ? 0 : wave == 1 ? 3 : 6;
  *count = wave == 2 ? 5 : wave < 2 ? 3 : 0;
  return 0;
}
static int room_r702_prepare_wave(gh_game_services *s, uint32_t *pc)
{
  unsigned first, count;
  if (room_r702_wave_span(s, &first, &count, pc))
    return 1;
  /* Original7E0 skips the wave when the persistent counter is at least3. */
  if (!count)
    return 0;
  if (room_r100_program_se(s, 0x104, pc))
    return 1;
  for (unsigned i = first; i < first + count; i++) {
    if (room_script_spawn_stamp(s, (uint8_t)i, pc) ||
        gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, (uint8_t)i, 0, pc) ||
        gh_enemy_ems_set_stamp_alpha_00296230(s->enemies, s->b.init, (uint8_t)i, 0, pc))
      return 1;
    gh_game_title_player *actor = NULL;
    if (gh_enemy_manager_get_00290868(s->b.init, (uint8_t)i, &actor)) {
      *pc = 0x290868;
      return 1;
    }
    if (actor) {
      uint32_t handle = 0;
      gh_enemy_ems_live live = {0};
      if (gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
          gh_enemy_ems_live_at(s->enemies, handle, &live) || !live.model) {
        *pc = 0x290868;
        return 1;
      }
      if (room_r702_effect(s, 0xb, live.model, pc))
        return 1;
    }
  }
  return 0;
}
static int room_r702_start_wave(gh_game_services *s, uint32_t *pc)
{
  unsigned first, count;
  if (room_r702_wave_span(s, &first, &count, pc))
    return 1;
  for (unsigned i = first; i < first + count; i++)
    if (gh_enemy_ems_start_stamp_action_00295ce8(s->enemies, s->b.init, (uint8_t)i, pc))
      return 1;
  return 0;
}
static int room_r702_dead(gh_game_services *s, uint8_t stamp, int *dead, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor)) {
    *pc = 0x290868;
    return 1;
  }
  *dead = 1;
  if (actor && gh_r100_enemy_dead_0028fb38(&s->room_state, actor, dead)) {
    *pc = 0x28fb38;
    return 1;
  }
  return 0;
}
static int room_r702_wave_dead(gh_game_services *s, int *dead, uint32_t *pc)
{
  unsigned first, count;
  if (room_r702_wave_span(s, &first, &count, pc))
    return 1;
  *dead = 1;
  for (unsigned i = first; i < first + count; i++) {
    int one;
    if (room_r702_dead(s, (uint8_t)i, &one, pc))
      return 1;
    if (!one)
      *dead = 0;
  }
  return 0;
}
/* REL430..7B0, after the retained original opening states0/1. C locals
 * live on the task's native stack across the original one-tick sleeps. */
static void room_r702_performance_tail(gh_game_services *s, uint32_t *pc)
{
  const uint8_t *work = (const uint8_t *)s->b.work;
  const gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin,
                                       u32(work + 0x564), u32(work + 0x5e0)};
  if (room_r702_effect(s, 1, NULL, pc) ||
      gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 8, 0, 0xff000000u, 0, 10)) {
    if (!*pc)
      *pc = 0x307208;
    return;
  }
  if (room_script_sleep(s, 1, pc))
    return;
  while (gh_screen_fade_status_00307718(s->b.fade)) {
    if (room_script_sleep(s, 1, pc))
      return;
  }
  if (room_script_sleep(s, 1, pc) || room_r702_prepare_wave(s, pc) || room_script_wait_camera(s, pc))
    return;
  if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000u, 10)) {
    *pc = 0x307208;
    return;
  }
  if (room_script_sleep(s, 10, pc))
    return;
  const gh_effect_release_bindings storage = player_effect_storage(s);
  unsigned cursor = 0;
  if (gh_effect_r702_kill_00306168(&storage, &cursor, pc) ||
      room_soft_end_player(s, &s->title_player.view, pc) || room_script_sleep(s, 1, pc))
    return;
  while (!(gh_screen_fade_status_00307718(s->b.fade) & 4)) {
    if (room_script_sleep(s, 1, pc))
      return;
  }
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc) || room_script_sleep(s, 1, pc))
    return;
  if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 8, 0, 0xff000000u, 0, 10)) {
    *pc = 0x307208;
    return;
  }
  if (room_r702_start_wave(s, pc) || room_script_sleep(s, 1, pc))
    return;
  for (;;) {
    int dead;
    if (room_r702_wave_dead(s, &dead, pc))
      return;
    if (dead)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  uint8_t *counter = s->room_state.active + 0x1610;
  if (u32(counter) < 2) {
    w32(counter, u32(counter) + 1);
    if (room_script_sleep(s, 30, pc) || room_script_sleep(s, 1, pc))
      return;
    room_r702_performance(s, -1);
    return;
  }
  uint32_t voice = 0;
  if (room_program_se_handle(s, 0xbe, &voice, pc))
    return;
  /* All genuine handles were allocated here: absence after update is EOS. */
  if (voice) {
    gh_se_voice_info info;
    while (!gh_se_voice_query(s->b.voices, voice, &info))
      if (room_script_sleep(s, 1, pc))
        return;
  }
  if (room_script_sleep(s, 15, pc) || room_script_sleep(s, 1, pc))
    return;
  gh_soft_event_start start = {0};
  if (room_wait_event_start_ok_002c3e88(s, pc) || room_r100_start_soft(s, &start, 0, pc) ||
      room_r100_program_se(s, 0xc0, pc) || room_r100_program_se(s, 0xc1, pc) ||
      room_script_spawn_stamp(s, 11, pc) ||
      gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 11, 0, pc))
    return;
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A02", pc) || room_script_wait_camera(s, pc))
    return;
  end = (gh_soft_event_end){0};
  if (room_r100_end_live_soft(s, &end, pc) || room_script_sleep(s, 1, pc))
    return;
  for (;;) {
    int dead;
    if (room_r702_dead(s, 11, &dead, pc))
      return;
    if (dead)
      break;
    if (room_script_sleep(s, 1, pc))
      return;
  }
  start = (gh_soft_event_start){0};
  camera = (gh_room_camera_start){0};
  if (room_wait_event_start_ok_002c3e88(s, pc) || room_r100_start_soft(s, &start, 0, pc) ||
      room_r100_set_camera(s, &camera, "A01", pc) || room_r100_program_se(s, 0x106, pc) ||
      room_r702_effect(s, 2, NULL, pc) || room_script_wait_camera(s, pc))
    return;
  end = (gh_soft_event_end){0};
  if (room_r100_end_live_soft(s, &end, pc) || room_set_area_enabled(s, 3, 1, pc))
    return;
  const float origin[4] = {0, 0, 0, 1};
  voice = 0;
  if (!s->b.sound_scene || gh_se_voice_request_ts_002cb968(s->b.voices, 2, 0x100, origin,
                                                           &s->b.sound_scene->ts_environment, &voice)) {
    *pc = gh_se_voice_frontier(s->b.voices);
    if (!*pc)
      *pc = 0x2cb968;
    return;
  }
  *pc = 0;
}
