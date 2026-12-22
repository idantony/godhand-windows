/*260890 uses the ordinary entered actor owner, outside authored EMS rows. */
gh_actor_motion_status gh_enemy_ems_spawn_em1f_clone_00260890(gh_enemy_ems *owner,
                                                              gh_enemy_em1f_clone_call *call,
                                                              const gh_enemy_actor *parent, unsigned index,
                                                              gh_game_title_player **original,
                                                              uint32_t *frontier)
{
  if (!owner || !call || !parent || !original || !frontier || index >= 5)
    return GH_ACTOR_MOTION_ARGUMENT;
  *original = NULL;
  *frontier = 0x260890;
  if (owner->running || owner->closing || owner->page != owner->room->active || !valid_page(owner->room) ||
      owner->prefix->stage != 9)
    return GH_ACTOR_MOTION_BUSY;
  if (call->stage > 2 ||
      (call->stage && (call->identity != call || call->owner != owner || call->page != owner->page ||
                       call->index != index || call->parent.entry != &parent->entry)))
    return GH_ACTOR_MOTION_BUSY;
  /* Resolve the typed owner before touching the supplied actor. */
  ems_entry *primary = NULL;
  for (unsigned i = 0; i < EMS_ROWS; i++)
    if (owner->entries[i].enemy202 == parent) {
      primary = &owner->entries[i];
      break;
    }
  if (!primary || !primary->entered || primary->actor != &parent->entry.object ||
      !actor_registered(owner, primary) || parent->stage != 13 ||
      !gh_enemy_entry_is_em1f_primary(&parent->entry) ||
      parent->entry.b.work != owner->bindings->actor.entry.work ||
      parent->entry.b.init != owner->bindings->actor.entry.init ||
      parent->entry.b.pools != owner->bindings->actor.entry.pools)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const gh_enemy_entry *p = &parent->entry;
  if (call->stage) {
    gh_enemy_entry proof = {0};
    proof.b = owner->bindings->actor.entry;
    proof.request = call->request;
    proof.argument = call->parent.handle;
    proof.em1f_parent = call->parent;
    if (gh_enemy_em1f_clone_parent(&proof) != &p->object.view)
      return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  if (call->stage == 2) {
    if (call->row == UINT8_MAX) {
      *frontier = 0;
      return GH_ACTOR_MOTION_OK;
    }
    if (call->row >= EMS_ROWS)
      return GH_ACTOR_MOTION_ARGUMENT;
    ems_entry *entry = &owner->entries[call->row];
    if (!entry->entered || !entry->enemy202 || entry->handle != call->child_handle ||
        !actor_registered(owner, entry) ||
        !gh_enemy_entry_model_is_em1f_clone(&entry->enemy202->entry.initialize.model.model))
      return GH_ACTOR_MOTION_BUSY;
    *original = entry->actor;
    *frontier = 0;
    return GH_ACTOR_MOTION_OK;
  }
  if (!call->stage) {
    if (!p->object.view.alias_f0)
      return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy_request request = {.object_kind = 0x21f,
                                .dependency_kind = 0x21f,
                                .flags = 0x040c0000u,
                                .appearance = (uint8_t)(18 + index),
                                .entry_number = 0xff};
    memcpy(request.position_xyz, p->object.view.alias_f0, 12);
    memcpy(&request.yaw_bits, p->object.view.bytes + 0x104, 4);
    for (unsigned i = 0; i < 3; i++) {
      float value;
      memcpy(&value, request.position_xyz + i, 4);
      if (!isfinite(value))
        return GH_ACTOR_MOTION_ARGUMENT;
    }
    float yaw;
    memcpy(&yaw, &request.yaw_bits, 4);
    if (!isfinite(yaw))
      return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy_em1f_parent witness = {.pools = p->b.pools,
                                    .entry = p,
                                    .object = &p->object,
                                    .view = &p->object.view,
                                    .init = p->b.init,
                                    .work = p->b.work,
                                    .source = p->resource.source,
                                    .handle = p->handle};
    int free_slot = -1;
    if (gh_enemy_manager_find_free_00290958(p->b.init, &free_slot))
      return GH_ACTOR_MOTION_ARGUMENT;
    unsigned row = owner->page[8];
    if (free_slot >= 0) {
      for (; row < EMS_ROWS; row++) {
        const ems_entry *e = &owner->entries[row];
        if (!e->entered && !e->actor && !e->enemy202 && !e->enemy2a2 && !e->enemy2ad && !e->enemy3031 &&
            !e->retiring_weapon.held && !e->retiring_weapon.loose)
          break;
      }
      if (row == EMS_ROWS)
        return GH_ACTOR_MOTION_CALLEE;
    }
    /* Allocate host storage before committing the invocation identity. */
    gh_enemy_actor *child_actor = free_slot < 0 ? NULL : calloc(1, sizeof(*child_actor));
    if (free_slot >= 0 && !child_actor)
      return GH_ACTOR_MOTION_CALLEE;
    call->identity = call;
    call->owner = owner;
    call->page = owner->page;
    call->index = (uint8_t)index;
    call->parent = witness;
    call->request = request;
    call->row = free_slot < 0 ? UINT8_MAX : (uint8_t)row;
    if (free_slot < 0) {
      call->stage = 2;
      *frontier = 0;
      return GH_ACTOR_MOTION_OK;
    }
    ems_entry *entry = &owner->entries[row];
    entry->enemy202 = child_actor;
    gh_enemy_entry *child = &child_actor->entry;
    child->b = owner->bindings->actor.entry;
    child->request = request;
    child->argument = witness.handle;
    child->em1f_parent = witness;
    child->initialize.entry_parent = witness.view;
    call->stage = 1;
  }
  if (call->row >= EMS_ROWS)
    return GH_ACTOR_MOTION_ARGUMENT;
  ems_entry *entry = &owner->entries[call->row];
  if (!entry->enemy202 || entry->entered)
    return GH_ACTOR_MOTION_BUSY;
  gh_enemy_entry *child = &entry->enemy202->entry;
  if (gh_enemy_em1f_clone_parent(child) != call->parent.view)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  *frontier = 0x2905d0;
  const gh_actor_motion_status status = gh_enemy_actor_enter_002905d0(
      entry->enemy202, &owner->bindings->actor, &call->request, 0, call->parent.handle, &entry->actor);
  if (status) {
    *frontier = entry->enemy202->frontier ? entry->enemy202->frontier : 0x2905d0;
    return status;
  }
  if (entry->actor) {
    entry->handle = child->handle;
    entry->registry_owner = child;
    if (entry->actor != &child->object || !actor_registered(owner, entry) ||
        !gh_enemy_entry_model_is_em1f_clone(&child->initialize.model.model))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    entry->entered = 1;
    call->child_handle = entry->handle;
  } else {
    const gh_actor_motion_status cleanup = gh_enemy_actor_shutdown_native(entry->enemy202);
    if (cleanup) {
      *frontier = entry->enemy202->frontier;
      return cleanup;
    }
    free(entry->enemy202);
    entry->enemy202 = NULL;
    entry->registry_owner = NULL;
    entry->handle = 0;
    call->row = UINT8_MAX;
  }
  call->stage = 2;
  *original = entry->actor;
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}
