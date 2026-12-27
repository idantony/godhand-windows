/* Original R500 REL07F8..0954. The task stack owns sequence order. */
static int room_script_release_stamp(gh_game_services *, uint8_t, uint32_t *);
static void room_r500_rescue(void *context, int32_t arg)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r500_frontier;
  if (arg != -1 || !s->r500_work.pointer || !s->b.work || s->b.work->room != 0x500) {
    *pc = 0x7f8;
    return;
  }
  if (room_r500_event(s, 0x5e, pc))
    return;
  if (room_script_release_stamp(s, 0xa, pc))
    return;
  gh_om_object *reward = NULL;
  if (gh_om_factory_create_0030fa98(&s->om_factory, &s->r500_reward, 0x3da, 0xffff, &reward)) {
    *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x30fa98;
    return;
  }
  /* getCenterPos(AT4) precedes the original NULL-object test. */
  gh_at_native_unit at;
  float center[4] = {0, 0, 0, 1};
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 4, &at) || gh_scene_at_center_002c0e78(at, center)) {
    *pc = 0x2c0e78;
    return;
  }
  if (reward) {
    if (gh_om_factory_initialize_runtime_ticket_001c0128(&s->om_factory, reward)) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x1c0128;
      return;
    }
    if (gh_om_r101_item_position_001c2630(reward->initialization, (const uint8_t *)center)) {
      *pc = reward->initialization->frontier ? reward->initialization->frontier : 0x1c2630;
      return;
    }
    w32(reward->view.bytes + 0x560, 0x911); /* Authored reward, not a generic currency item. */
  }
  const uint32_t position[3] = {0xc11a8f5c, 0xbe051eb8, 0xc218d70a};
  const uint32_t rotation[3] = {0, 0x3fbde44e, 0};
  if (room_r100_successor_player(s, position, rotation, pc))
    return;
  memcpy(s->title_player.view.bytes + 0x30, position, sizeof(position));
  if (room_soft_end_clear(s, &s->title_player.view, pc)) {
    if (!*pc)
      *pc = 0x12c418;
    return;
  }
  /* clearMotionCam(0,1): same native13B9B8 reset then138D40 switch. */
  if (room_soft_end_camera_both(s, pc)) {
    if (!*pc)
      *pc = 0x124f60;
    return;
  }
  *pc = 0;
}
