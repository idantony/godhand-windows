/* Original R021 REL0794..084C: closed SaveMap's CasinoPos selection.
 * Casino return data and the reserved next-stage introduction stay untouched. */
static gh_scene_status room_results_casino_entry(gh_game_services *s, uint32_t *frontier)
{
  const uint8_t *manager = NULL;
  size_t bytes = 0;
  *frontier = 0x0794;
  s->frontier_module_code = 1;
  if (s->results_state != 11 || s->results_save_target || !s->b.children ||
      gh_game_children_manager_view(*s->b.children, &manager, &bytes) || bytes < 0x868 ||
      u32(manager + 0x48) != UINT32_MAX || manager[0x864] || manager[0x865])
    return GH_SCENE_ARGUMENT;
  const unsigned index = (unsigned)manager[0x866] | (unsigned)manager[0x867] << 8;
  float position[3], yaw;
  const gh_door_status pose = gh_game_door_casino_entry_pose(&s->door, index, position, &yaw);
  if (pose != GH_DOOR_OK)
    return pose == GH_DOOR_UNSUPPORTED ? GH_SCENE_UNSUPPORTED : GH_SCENE_ARGUMENT;
  if (!s->b.begin_event_room_jump || !s->b.work)
    return GH_SCENE_ARGUMENT;
  *frontier = 0x2c4548;
  s->frontier_module_code = 0;
  if (s->b.begin_event_room_jump(s->b.event_room_context, 0, position, yaw, 0, 0, 1, frontier))
    return GH_SCENE_CALLEE;
  uint8_t *work = (uint8_t *)s->b.work;
  w32(work + 0x5e4, u32(work + 0x5e4) & ~0x40000u);
  *frontier = 0;
  return GH_SCENE_OK;
}
