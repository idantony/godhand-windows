/* Original R501 REL474..76C and CannonTask1178's idle/tail paths. */
static void room_r501_scroll_1178(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  gh_om_object *lever = NULL;
  if (argument != -1 || !s->r501_work.pointer) {
    pc = 0x1178;
    goto stopped;
  }
  uint8_t *work = s->r501_work.pointer;
  if (room_r206_find(s, "Lever", 0x34f, &lever, &pc))
    goto stopped;
  if (!lever) {
    work[0x38c] = 1;
    return;
  }
  if (gh_om34f_set_angles_001a4fe0(lever, 0x1.657184p-3f, -0x1.921fb6p+0f, &pc))
    goto stopped;
  if (u32(s->room_state.active + 4) & 0x40000000u) {
    if (gh_om34f_open_fix_001a4e00(lever, &pc) || gh_om34f_set_lock_001a4f28(lever, 1, &pc))
      goto stopped;
    work[0x38c] = 1;
    return;
  }
  for (;;) {
    int opened = 0;
    if (gh_om34f_is_open_001a4f10(lever, &opened, &pc))
      goto stopped;
    if (opened)
      break;
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
  if (gh_om34f_set_lock_001a4f28(lever, 1, &pc))
    goto stopped;
  if (work[0x38c])
    return;
  if (room_r501_cannon_12a0(s, &pc))
    goto stopped;
  return;
stopped:
  if (pc && !s->r501_frontier)
    s->r501_frontier = pc;
}
static int room_r501_scroll(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc || !s->r501_work.pointer) {
    if (pc)
      *pc = 0x474;
    return 1;
  }
  uint8_t *work = s->r501_work.pointer;
  for (unsigned group = 0; group < 10; group++) {
    unsigned used = 0;
    for (size_t index = 0; index < s->meshes.constructed_count && used < 16; index++) {
      const gh_scene_mesh_object *o;
      if (gh_scene_meshes_object_at(&s->meshes, index, &o)) {
        *pc = 0x2c5420;
        return 1;
      }
      uint8_t *p = o->allocation.pointer;
      if (!p || !o->factory_ready) {
        *pc = 0x474;
        return 1;
      }
      if (p[0x2fd] != group + 1)
        continue;
      const uint16_t priority = 0xdac;
      memcpy(p + 0x2ae, &priority, 2);
      p[0x2b0] = 250;
      w32(work + group * 0x40 + used * 4, o->handle);
      used++;
      const gh_scene_mesh_descriptor *d = &o->descriptor;
      const size_t at = d->mesh.data_offset;
      if (at > d->script.size || d->script.size - at < 0x34) {
        *pc = 0x4ec;
        return 1;
      }
      memcpy(work + 0x2b8 + group * 4, d->script.bytes + at + 0x30, 4);
    }
  }
  static const struct {
    unsigned layer, offset, limit;
  } lists[] = {{15, 0x280, 10}, {65, 0x2a8, 4}};
  for (unsigned list = 0; list < 2; list++) {
    unsigned used = 0;
    for (size_t index = 0; index < s->meshes.constructed_count && used < lists[list].limit; index++) {
      const gh_scene_mesh_object *o;
      if (gh_scene_meshes_object_at(&s->meshes, index, &o)) {
        *pc = 0x2c5420;
        return 1;
      }
      if (o->allocation.pointer && ((uint8_t *)o->allocation.pointer)[0x2fd] == lists[list].layer) {
        w32(work + lists[list].offset + used * 4, o->handle);
        used++;
      }
    }
  }
  if (gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 65, 0, pc) ||
      gh_r100_scroll_layer_002db2b0(&s->pools, &s->meshes, 20, 0, pc))
    return 1;
  uint32_t changed;
  if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, "High_WAL", 0,
                                               &changed)) {
    *pc = 0x1332d0;
    return 1;
  }
  if (room_schedule_minus_one(s, room_r501_scroll_1178, pc))
    return 1;
  if (gh_collision_scroll_set_enabled_001332d0(&s->scene_tables, &s->r100.collision, "EmShWAL2", 0,
                                               &changed)) {
    *pc = 0x1332d0;
    return 1;
  }
  uint8_t *cannon = NULL, *dai = NULL;
  if (room_scroll_by_name(s, "Cannon", &cannon, pc) || room_scroll_by_name(s, "dai", &dai, pc))
    return 1;
  if (!cannon || !dai) {
    *pc = 0x2c5420;
    return 1;
  }
  uint32_t cannon_handle = 0, dai_handle = 0;
  for (size_t index = 0; index < s->meshes.constructed_count; index++) {
    const gh_scene_mesh_object *o;
    if (gh_scene_meshes_object_at(&s->meshes, index, &o)) {
      *pc = 0x2c5420;
      return 1;
    }
    if (o->allocation.pointer == cannon)
      cannon_handle = o->handle;
    if (o->allocation.pointer == dai)
      dai_handle = o->handle;
  }
  if (!cannon_handle || !dai_handle) {
    *pc = 0x2c5420;
    return 1;
  }
  cannon[0x140] = 4;
  w32(dai + 0x104, 0);
  w32(cannon + 0x104, 0);
  w32(cannon + 0x100, 0xbd567750u);
  if (gh_scene_meshes_root_refresh_00149eb8(&s->meshes, dai_handle, pc) ||
      gh_scene_meshes_root_refresh_00149eb8(&s->meshes, cannon_handle, pc))
    return 1;
  *pc = 0;
  return 0;
}
