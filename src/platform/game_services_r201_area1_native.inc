/* R201 original REL0A88 and0750, native room owners only. */
static int room_r201_object(gh_game_services *s, unsigned offset, uint16_t kind, gh_om_object **out,
                            uint32_t *pc)
{
  *out = NULL;
  const uint32_t handle = u32((uint8_t *)s->r201_work.pointer + offset);
  if (!handle)
    return 0;
  void *same = NULL;
  gh_actor_model *model = NULL;
  if (gh_room_object_lookup(&s->pools, handle, GH_ROOM_OBJECT_OM, &s->om_factory, &same) || !same ||
      gh_om_factory_model_at(&s->om_factory, handle, &model)) {
    *pc = 0x14fd98;
    return 1;
  }
  gh_om_object *o = same;
  if (!o->registered || o->handle != handle || !o->view.bytes || !o->initialization || !model ||
      model->root.bytes != o->view.bytes || model->work != s->b.work ||
      (o->runtime_created ? o->runtime_kind : o->source.type) != kind) {
    *pc = 0x14fd98;
    return 1;
  }
  if ((kind == 0x359 && gh_om359_registered_owner(model, NULL) != o) ||
      (kind == 0x35c && gh_om35c_registered_owner(model, NULL) != o)) {
    *pc = 0x1ae630;
    return 1;
  }
  *out = o;
  return 0;
}
static int room_r201_door(gh_game_services *s, unsigned offset, int open, int direction, int immediate,
                          uint32_t *pc)
{
  gh_om_object *o = NULL;
  if (room_r201_object(s, offset, 0x354, &o, pc))
    return 1;
  if (!o)
    return 0;
  /* REL0B68..0C5C: unlock, open/close, lock again on the same door. */
  if (room_r100_door(s, o->view.bytes, 0, 0, 0, pc))
    return 1;
  if (open ? room_r100_door(s, o->view.bytes, 2, direction, immediate, pc)
           : room_r100_door(s, o->view.bytes, 4, 0, 0, pc))
    return 1;
  return room_r100_door(s, o->view.bytes, 0, 1, 0, pc) != 0;
}
/* Original cOm59 VT+A0=1AAC90. Preserve its two effect releases across retry. */
static int room_r201_shutdown_arm(gh_game_services *s, gh_om_object *o, unsigned index, uint32_t *pc)
{
  gh_om359_state *arm = (gh_om359_state *)o->initialization;
  uint8_t *p = o->view.bytes;
  uint8_t *stage = s->r201_arm_shutdown + index;
  if (!*stage) {
    if (arm->attack_created && gh_hitarea_object_set_active_001fd668(&arm->attack, 0, pc))
      return 1;
    if (arm->common.hitarea_created && gh_hitarea_object_set_active_001fd668(&arm->common.hitarea, 0, pc))
      return 1;
    for (unsigned i = 0; i < 3; i++)
      if (arm->boxes[i]) {
        gh_scene_dynamic_box_view box;
        if (gh_scene_dynamic_box_view_at(arm->common.bindings->dynamic, arm->boxes[i], &box)) {
          *pc = 0x1aaccc;
          return 1;
        }
        w32(box.bytes + 8, u32(box.bytes + 8) & ~1u);
      }
    if (gh_collision_solid_set_enabled_001351d8(&s->collision_solids, &o->view, 0, pc))
      return 1;
    w32(p + 0x9d0, u32(p + 0x9d0) | 0x80000000u);
    *stage = 1;
  }
  if (*stage == 1) {
    if (release_actor_motion_effect(s, &o->view, 3, 2, pc))
      return 1;
    *stage = 2;
  }
  if (*stage == 2) {
    if (release_actor_motion_effect(s, &o->view, 0xb, 2, pc))
      return 1;
    *stage = 3;
  }
  if (*stage == 3) {
    gh_actor_model *m = &arm->common.model;
    for (unsigned i = 0; i < m->script.mesh_count; i++) {
      const gh_actor_node_packets *node;
      if (gh_actor_model_packet_at(m, i, &node)) {
        *pc = 0x14b6f8;
        return 1;
      }
      if (node->node[0x40c] == 1 && gh_actor_model_node_mask_flags(m, i, 0x380, ~1u, 0)) {
        *pc = 0x1b7280;
        return 1;
      }
    }
    p[0x2f4] = p[0x2f5] = p[0x2f7] = 0;
    p[0x2f6] = 2;
    *stage = 4;
  }
  return 0;
}
static void room_r201_area1_00000a88(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r201_task_frontier;
  if ((argument != 0 && argument != 1) || s->b.work->room != 0x201 || !s->r201_work.pointer ||
      !s->room_state.active || s->room_state.size < 8) {
    *pc = 0xa88;
    return;
  }
  gh_at_native_unit area;
  float center[3];
  if (gh_scene_at_find_id_002c3118(&s->scene_at, 4, &area) || gh_scene_at_center_002c0e78(area, center)) {
    *pc = 0x2c0e78;
    return;
  }
  uint32_t flags = u32(s->room_state.active + 4);
  gh_om_object *o = NULL;
  if (room_r201_object(s, 16, 0x35a, &o, pc))
    return;
  if (o) {
    const int open = !(flags & 0x01000000u);
    if (room_set_area_enabled(s, 7, open, pc))
      return;
    gh_om35a_state *door = (gh_om35a_state *)o->initialization;
    gh_scene_placement_status status = gh_om35a_set_fix(door, open);
    if (status) {
      *pc = door->common.frontier ? door->common.frontier : open ? 0x1ad918 : 0x1ad9c8;
      return;
    }
    w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) & ~2u);
  }
  for (unsigned i = 0; i < 2; i++) {
    if (room_r201_door(s, 20 + 4 * i, (flags & 0x08000000u) != 0, (int)i, 1, pc))
      return;
    if (room_r201_object(s, 20 + 4 * i, 0x354, &o, pc))
      return;
    if (o)
      w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) & ~2u);
  }
  if (room_r201_object(s, 12, 0x35c, &o, pc))
    return;
  if (o) {
    w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) & ~2u);
    for (unsigned i = 0; i < 2; i++) {
      gh_om_object *arm = NULL;
      if (room_r201_object(s, 4 + 4 * i, 0x359, &arm, pc))
        return;
      if (!arm)
        continue;
      if (flags & 0x08000000u) {
        if (room_r201_shutdown_arm(s, arm, i, pc))
          return;
      } else if ((flags & 0x10000000u) && (u32(arm->view.bytes + 0x2f4) & 0xffffu) == 0x400u) {
        arm->view.bytes[0x2f4] = arm->view.bytes[0x2f7] = 0;
        arm->view.bytes[0x2f5] = 4;
        arm->view.bytes[0x2f6] = 2;
      }
    }
    if (!(flags & 0x08000000u) && (flags & 0x10000000u) && gh_game_cockpit_show_middle_boss(s->cockpit)) {
      *pc = 0x13f558;
      return;
    }
  }
  w32(s->r201_work.pointer, 1);
  if (room_release_enemies_002908c0(s, 1, pc))
    return;
  static const uint8_t stamps[] = {6, 4, 5};
  for (unsigned i = 0; i < sizeof(stamps); i++) {
    gh_enemy_ems_set_call call = {0};
    gh_game_title_player *actor = NULL;
    if (gh_enemy_ems_set_002952d0(s->enemies, &call, stamps[i], &actor, pc))
      return;
  }
  flags = u32(s->room_state.active + 4);
  if (!(flags & 0x10000000u)) {
    if (gh_enemy_set_data_position_00295380(&s->room_state, 6, center)) {
      *pc = 0x295380;
      return;
    }
    if (gh_enemy_set_data_rotation_00295400(&s->room_state, 6, 0xbfc90fdb)) {
      *pc = 0x295400;
      return;
    }
    if (gh_enemy_ems_set_stamp_alpha_00296230(s->enemies, s->b.init, 6, 0, pc))
      return;
  }
  static const uint8_t ids[] = {1, 3, 0, 2, 6, 10, 5, 11, 8};
  for (unsigned i = 0; i < sizeof(ids); i++) {
    const unsigned id = ids[i];
    const int enabled = id == 0 || id == 2 || ((id == 5 || id == 11) && !(flags & 0x08000000u));
    if (room_set_area_enabled(s, (uint8_t)id, enabled, pc))
      return;
  }
  gh_at_native_unit jump;
  int applied;
  if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 2, &jump) ||
      gh_scene_at_set_enabled(&s->scene_at, jump, 0, &applied)) {
    *pc = 0x2c29f8;
    return;
  }
  if (gh_scene_at_get_jump_002c2ae0(&s->scene_at, 1, &jump)) {
    *pc = 0x2c2ae0;
    return;
  }
  if ((flags & 0x40000000u) ? gh_scene_at_reset_unit_002c2808(&s->scene_at, jump)
                            : gh_scene_at_set_jump_info_002c2750(&s->scene_at, jump, 0xff, 0x2528, 0, 0)) {
    *pc = 0x2c2750;
    return;
  }
  /* Original2778 assigns the native exit key to stamp6, not a synthesized item. */
  gh_game_title_player *carrier = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, 6, &carrier)) {
    *pc = 0x295978;
    return;
  }
  if (carrier) {
    if (!carrier->view.bytes || carrier->view.size < 0x564) {
      *pc = 0x295978;
      return;
    }
    w32(carrier->view.bytes + 0x560, 0x3d9);
  }
  if (!argument && room_r100_checkpoint(s, pc))
    return;
}
static void room_r201_result_000022a0(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t *pc = &s->r201_task_frontier;
  if (argument || s->b.work->room != 0x201 || !s->r201_work.pointer) {
    *pc = 0x22a0;
    return;
  }
  if (room_wait_event_start_ok_002c3e88(s, pc))
    return;
  gh_soft_event_start start = {0};
  gh_room_camera_start camera = {0};
  if (room_r100_start_soft(s, &start, 0, pc) || room_r100_set_camera(s, &camera, "A04", pc) ||
      room_r100_program_se(s, 0xd, pc))
    return;
  for (unsigned i = 0; i < 2; i++)
    if (room_r201_door(s, 20 + 4 * i, 1, (int)i, 0, pc))
      return;
  for (;;) {
    int ended = 0;
    if (room_r100_camera_ended(s, &ended, pc))
      return;
    if (ended)
      break;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK) {
      *pc = 0x2d5aa0;
      return;
    }
  }
  gh_soft_event_end end = {0};
  if (room_r100_end_live_soft(s, &end, pc))
    return;
  const uint32_t position[] = {0xc1b40000, 0, 0x42140000}, angles[] = {0, 0x40490fdb, 0};
  (void)room_checkpoint_pose(s, position, angles, pc);
}
static gh_scene_status room_r201_native_move(gh_game_services *s, uint32_t *pc)
{
  *pc = 0;
  if (u32(s->r201_work.pointer) != 1 || (u32(s->room_state.active + 4) & 0x08000000u))
    return GH_SCENE_OK;
  unsigned dead = 0;
  for (unsigned i = 0; i < 2; i++) {
    gh_om_object *arm = NULL;
    if (room_r201_object(s, 4 + 4 * i, 0x359, &arm, pc))
      return GH_SCENE_CALLEE;
    if (!arm || (int32_t)u32(arm->view.bytes + 0x9d0) < 0)
      ++dead;
  }
  if (dead == 2) {
    const int32_t before = s->r201_clear_timer--;
    if (before < 0) {
      w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x08000000u);
      const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
      int32_t slot;
      if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, room_r201_result_000022a0, s, 0, &slot,
                                    pc))
        return GH_SCENE_CALLEE;
    }
  }
  return GH_SCENE_OK;
}
