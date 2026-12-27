#include "game_services_slot2_exit_native.inc"
/* Actual1E48E0 ->1E4920 ->1E4970. This prefix performs the real
 * AT disable, scenario-thread start, soft event, BGM pause and fade. */
static void room_r005_start_stop(gh_game_services *s, uint32_t pc)
{
  s->r005_task_frontier = pc ? pc : 0x1e4970;
}
static void room_r005_slot_task(void *context, int32_t argument)
{
 gh_game_services *s=context;uint32_t pc=0;(void)argument;
 gh_slot2_native *slot=room_slot2_current_owner(s);
 if(!s||!slot||s->r005_task_owner!=slot||!s->b.fade||!s->b.display||!s->b.bgm_requests){
    if (s)
      room_r005_start_stop(s, 0x1e4970);
    return;
  }
  if (!s->r005_task_stage) {
    if (room_r100_start_soft(s, &s->r005_soft_start, 0, &pc)) {
      room_r005_start_stop(s, pc ? pc : 0x2c39b0);
      return;
    }
    s->r005_task_stage = 1;
  }
  if (s->r005_task_stage == 1) {
    uint8_t *p = (uint8_t *)s->b.work;
    w32(p + 0x5d8, u32(p + 0x5d8) & ~0x02000000u);
    if (gh_bgm_requests_battle_pause_002d1498(s->b.bgm_requests, 20.f)) {
      room_r005_start_stop(s, gh_bgm_requests_frontier(s->b.bgm_requests));
      return;
    }
    s->r005_task_stage = 2;
  }
  if (s->r005_task_stage == 2) {
    const uint8_t *p = (const uint8_t *)s->b.work;
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(p + 0x564),
                                   u32(p + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000u, 15)) {
      room_r005_start_stop(s, 0x307208);
      return;
    }
    s->r005_task_stage = 3;
  }
  while (s->r005_task_stage == 3) {
    if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
      s->r005_task_stage = 4;
      break;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK) {
      room_r005_start_stop(s, 0x2d5aa0);
      return;
    }
  }
  if (s->r005_task_stage == 4) {
    if (gh_bgm_event_start_002d1610(s->b.bgm_requests, 0x31, 0, 0)) {
      room_r005_start_stop(s, gh_bgm_requests_frontier(s->b.bgm_requests));
      return;
    }
    s->r005_task_stage = 5;
  }
  if (s->r005_task_stage == 5) {
    ((uint8_t *)s->b.work)[0x569] = 1;
  w32(slot->bytes+0x54,0);w32(slot->bytes+4,0);w32(slot->bytes+8,0);w32(slot->bytes+0xc,0);
  gh_slot_machine_half(slot->bytes+0x3d2,0);
    s->r005_start_cursor = 0;
    s->r005_task_stage = 6;
  }
  if (s->r005_task_stage == 6) {
    /* 1E6B70(0,0) disables layers10/11;1E6C80/1E6D48/1E6E10
   * (0,0) each disable layer10 and clear their own halfword clock. */
    static const uint8_t indices[] = {10, 11, 10, 10, 10};
    while (s->r005_start_cursor < 5) {
      unsigned i = s->r005_start_cursor;
   if(i==0)gh_slot_machine_half(slot->bytes+0x3e0,0);
   else if(i>=2)gh_slot_machine_half(slot->bytes+0x3e0+(i-1)*2,0);
   if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,slot->layer[indices[i]],0,&pc)){
        room_r005_start_stop(s, pc ? pc : 0x2db2b0);
        return;
      }
      s->r005_start_cursor++;
    }
    s->r005_task_stage = 7;
  }
  if (s->r005_task_stage == 7) {
    if (room_r005_ui_initialize(s, &pc)) {
      room_r005_start_stop(s, pc ? pc : 0x1e71b8);
      return;
    }
    s->r005_task_stage = 8;
    s->r005_ui.entry_layer_cursor = 0;
  }
  if (s->r005_task_stage == 8) {
  gh_custom_id_integer_002d6548(&slot->hud_work[0],(uint32_t)gh_core_save_get_gold_001fa710(s->b.save,s->b.work));
    /* Actual1E67A8(mode1): hide all12, then show0/2/3/4. */
    while (s->r005_ui.entry_layer_cursor < 16) {
      unsigned i = s->r005_ui.entry_layer_cursor;
      static const uint8_t show[] = {0, 2, 3, 4};
      unsigned index = i < 12 ? i : show[i - 12];
   if(gh_r100_scroll_layer_002db2b0(&s->pools,&s->meshes,slot->layer[index],i>=12,&pc)){room_r005_start_stop(s,pc?pc:0x2db2b0);return;}
      s->r005_ui.entry_layer_cursor++;
    }
    s->r005_task_stage = 9;
  }
  if (s->r005_task_stage == 9) {
    const float eye[3] = {1.5f, gh_slot_reel_float(0x42e32e14), gh_slot_reel_float(0x43fcdcc6)};
    const float target[3] = {1.5f, gh_slot_reel_float(0x42e32e14), gh_slot_reel_float(0x42bc02de)};
    if (gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera, s->b.init, eye, target, &pc)) {
      room_r005_start_stop(s, pc ? pc : 0x1e6870);
      return;
    }
    s->r005_task_stage = 10;
  }
  if (s->r005_task_stage == 10) {
    const uint8_t *p = (const uint8_t *)s->b.work;
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(p + 0x564),
                                   u32(p + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0xff000000u, 0, 15)) {
      room_r005_start_stop(s, 0x307208);
      return;
    }
    s->r005_task_stage = 11;
  }
  while (s->r005_task_stage == 11) {
    if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
      gh_screen_fade_kill_003076e0(s->b.fade);
      s->r005_task_stage = 12;
      break;
    }
    if (room_r005_ui_frame(s, &pc)) {
      room_r005_start_stop(s, pc ? pc : 0x1e73c0);
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK) {
      room_r005_start_stop(s, 0x2d5aa0);
      return;
    }
  }
  while (s->r005_task_stage == 12 && !(u32(slot->bytes + 0x54) & 1u)) {
    if (room_slot2_main_frame(s, slot, &pc)) {
      room_r005_start_stop(s, pc ? pc : 0x1e4d48);
      return;
    }
    if (room_r005_ui_frame(s, &pc)) {
      room_r005_start_stop(s, pc ? pc : 0x1e73c0);
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK) {
      room_r005_start_stop(s, 0x2d5aa0);
      return;
    }
  }
  if (room_slot2_exit_task(s,slot,&pc))
    room_r005_start_stop(s,pc?pc:0x1e4be8);
}
gh_scene_status gh_game_services_slot2_offer(gh_game_services *s, void *argument, uint32_t *pc)
{
  gh_slot2_native *slot = room_slot2_current_owner(s);
  if (!s || !pc || !slot || argument != slot->bytes)
    return GH_SCENE_ARGUMENT;
  if (!room_r001_area_hit(s, slot->area)) {
    *pc = 0x1e48e0;
    return GH_SCENE_UNSUPPORTED;
  }
  if (s->r005_task_frontier) {
    *pc = s->r005_task_frontier;
    return GH_SCENE_UNSUPPORTED;
  }
  if (s->r005_action_stage) {
    *pc = 0;
    return GH_SCENE_OK;
  }
  const gh_action_set_request request = {
      .priority = 4, .life = 0x15, .callback_id = 0x1e4920, .argument = slot->bytes, .kind = 0};
  int emitted;
  unsigned index;
  return gh_action_button_set_001f7858(&s->action_buttons, &request, &emitted, &index, pc) ? GH_SCENE_CALLEE
                                                                                           : GH_SCENE_OK;
}
gh_action_step_status gh_game_services_r005_slot_action(gh_game_services *s, uint32_t entry, void *argument,
                                                        uint32_t *pc)
{
  if (!s || !pc)
    return GH_ACTION_STEP_ARGUMENT;
  *pc = entry;
 gh_slot2_native *slot=room_slot2_current_owner(s);
 if(entry!=0x1e4920||!slot||argument!=slot->bytes)return GH_ACTION_STEP_UNSUPPORTED;
  if (!s->r005_action_stage) {
    /* Native Action already selected the published prompt; do not sample
   * isHit a second time after its AT traversal consumed this frame's bits. */
    if (!casino_action_published(&s->action_buttons, entry, argument, 0x15))
      return GH_ACTION_STEP_UNSUPPORTED;
  if(room_set_area_enabled(s,(uint8_t)slot->area,0,pc))return GH_ACTION_STEP_CALLEE;
  s->r005_task_owner=slot;
    s->r005_action_stage = 1;
  }
  if (s->r005_action_stage == 1) {
    gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
    int32_t slot;
    if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r005_slot_task, s, 0, &slot, pc))
      return GH_ACTION_STEP_CALLEE;
    s->r005_action_stage = 2;
  }
  *pc = 0;
  return GH_ACTION_STEP_OK;
}
