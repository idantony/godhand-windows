/* R001 REL F48..10BC: the original VIP slot-hall check. The player accepts
 * the action prompt from the original AT3 jump unit. */
static void room_r001_fault(gh_game_services *, uint32_t);
static gh_game_title_player *room_r001_vip_guard(gh_game_services *s, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  uint32_t handle = 0;
  gh_enemy_ems_live live;
  if (gh_enemy_manager_get_00290868(s->b.init, 12, &actor) || !actor ||
      gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
      gh_enemy_ems_live_at(s->enemies, handle, &live) || live.actor != actor || !live.enemy202 ||
      &live.enemy202->entry.object != actor || !live.model ||
      !gh_enemy_entry_model_has_registered_resource(live.model) || !actor->view.bytes ||
      actor->view.size < 0x16d8) {
    *pc = 0x2761f8;
    return NULL;
  }
  const gh_enemy_request *r = &live.enemy202->entry.request;
  if (r->entry_number != 12 || r->object_kind != 0x218 || r->dependency_kind != 0x218 || r->appearance ||
      r->flags != 0x44008000u || r->dependency_flags) {
    *pc = 0x2761f8;
    return NULL;
  }
  return actor;
}
static void room_r001_vip_00000f48(void *context, int32_t argument)
{
  (void)argument;
  gh_game_services *s = context;
  uint32_t pc = 0;
  gh_game_title_player *guard = room_r001_vip_guard(s, &pc);
  if (!guard) {
    room_r001_fault(s, pc);
    return;
  }
  /* Native2761F8 precedes the two task sleeps on both branches. */
  w32(guard->view.bytes + 0x16d4, u32(guard->view.bytes + 0x16d4) | 0x80000000u);
  if (gh_task_threads_sleep(s->scenario_threads, 2) != GH_THREAD_OK) {
    room_r001_fault(s, 0x2d5aa0);
    return;
  }
  if (gh_core_save_get_gold_001fa710(s->b.save, s->b.work) > 99999) {
    gh_bundle room;
    gh_bundle_entry jump;
    if (gh_game_room_pack_bundle(&s->room_pack, &room) || gh_bundle_find(&room, "JMP", 0, &jump) ||
        jump.size < 64 || u32(jump.bytes) != 3 || jump.bytes[52] != 6 || jump.bytes[53]) {
      room_r001_fault(s, 0x2004c8);
      return;
    }
    /* REL10A0: index2, kind1, flags2, force0. Preserve original JMP bytes;
   * no wallet deduction, unlock flag, backup restoration or invented pose. */
    if (!s->b.begin_indexed_jump || s->b.begin_indexed_jump(s->b.event_room_context, &jump, 2, 1, 2, &pc)) {
      room_r001_fault(s, pc ? pc : 0x2004c8);
      return;
    }
    return;
  }
  gh_soft_event_start outer = {0};
  if (room_r100_start_soft(s, &outer, 0, &pc)) {
    room_r001_fault(s, pc ? pc : 0x2c39b0);
    return;
  }
  gh_r100_om_view found;
  gh_om_object *box = NULL;
  if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, "om01", &found, &pc)) {
    room_r001_fault(s, pc ? pc : 0x14fd98);
    return;
  }
  if (found.bytes) {
    box = room_registered_om(s, &found);
    if (!box || !box->initialization || !gh_om3ea_registered_owner(&box->initialization->model, NULL)) {
      room_r001_fault(s, 0x14fd98);
      return;
    }
    w32(box->view.bytes + 0x250, u32(box->view.bytes + 0x250) | 2u);
  }
  if (gh_enemy_ems_set_stamp_suspend_00295bc0(s->enemies, s->b.init, 12, 0, &pc)) {
    room_r001_fault(s, pc ? pc : 0x295bc0);
    return;
  }
  gh_room_camera_start camera = {0};
  if (room_r100_set_camera(s, &camera, "A00", &pc) ||
      room_exec_up_cut_sync_002c40c8(s, 0x1004, NULL, &pc)) {
    room_r001_fault(s, pc ? pc : 0x2c40c8);
    return;
  }
  if (box) {
    if (!box->initialization || !gh_om3ea_registered_owner(&box->initialization->model, NULL)) {
      room_r001_fault(s, 0x1080);
      return;
    }
    w32(box->view.bytes + 0x250, u32(box->view.bytes + 0x250) & ~2u);
  }
  gh_game_title_player *same = room_r001_vip_guard(s, &pc);
  if (same != guard) {
    room_r001_fault(s, pc ? pc : 0x276210);
    return;
  }
  /* Native276210 clears the neck-disable bit; it does not toggle it. */
  w32(guard->view.bytes + 0x16d4, u32(guard->view.bytes + 0x16d4) & 0x7fffffffu);
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, &pc))
    room_r001_fault(s, pc ? pc : 0x2c3c10);
}
