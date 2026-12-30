/* 273D30 has already selected the reward. At the platform boundary,
 * recheck that the same live EMS move owns this exact pending creation. */
static int registered_item_death_drop(const gh_game_services *s, const gh_enemy_actor *enemy,
                                      const gh_om_box_item_drop *drop, uint16_t kind)
{
  if (!enemy)
    return 0;
  const gh_enemy_entry *entry = &enemy->entry;
  if (entry->b.work != s->b.work || entry->b.init != s->b.init || entry->b.pools != &s->pools ||
      (s->om_factory.bound && s->om_factory.bindings.pools != entry->b.pools) || !entry->object.view.bytes)
    return 0; /* A foreign work/init/pool cannot borrow an item callback. */
  gh_enemy_ems_live live = {0};
  const gh_scene_placement_status lookup = gh_enemy_ems_live_at(s->enemies, entry->handle, &live);
  if (lookup || live.enemy202 != enemy || live.actor != &entry->object || !live.move202 ||
      live.move202->enemy != enemy || &live.move202->death_drop != drop ||
      live.move202->death_item != kind || !gh_enemy_entry_model_is_registered(live.model))
    return 0;
  if (!live.move202->death_drop_entry ||
      (!gh_enemy202_move_has_selected_currency_drop(live.move202, enemy, kind) &&
       !gh_enemy202_move_has_selected_fallback_drop(live.move202, enemy, kind)) ||
      drop->stage > 6 ||
      (drop->create.bound && (drop->create.factory != &s->om_factory || drop->create.kind != kind ||
                              drop->create.resource_id != UINT16_MAX)) ||
      (drop->stage && !drop->create.bound))
    return 0;
  if (kind != 0x3d9 && kind != 0x3e3)
    return 1;

  /* Only script-owned keys need an additional room condition. */
  if (entry->object.view.size < 0x1652 || u32(entry->object.view.bytes + 0x560) != kind)
    return 0;
  /* R300 REL0EC8 assigns the global 3D9 to stamp0 before its native
  * 204/1 ->22B actor is released. Only its real authored-drop cursor
  * may create the key; a lookalike corpse must not borrow another room. */
  if (s->b.work->room == 0x300 && kind == 0x3d9) {
    const uint8_t *p = entry->object.view.bytes;
    const gh_actor_model *m = live.model;
    return gh_enemy_stage3_is_cem00_entry(&entry->request, 0x300) && entry->request.object_kind == 0x20b &&
                   !entry->request.entry_number && entry->request.dependency_kind == 0x204 &&
                   entry->request.dependency_flags == 1 && entry->request.flags == 0x10000000u &&
                   !entry->request.appearance && m == &entry->initialize.model.model &&
                   gh_enemy_entry_model_has_registered_resource(m) &&
                   entry->initialize.model.occurrence == 4 && m->part_count == 30 &&
                   entry->resource.kind == 0x20b && entry->resource.file_extent == 5366464u &&
                   entry->object.view.size >= 0x1978 && u32(p + 0x564) == 0x22b &&
                   u32(p + 0x1648) == 0x204 && u32(p + 0x164c) == 1 && !p[0x1650] && !p[0x1651] &&
                   (u32(p + 0x640) & 0xffffu) == 0 && u32(p + 0x560) == kind && u32(p + 0x2f4) == 0x202u &&
                   !(u32(p + 0x548) >> 16) && (u32(p + 0x16d4) & 0x101002u) == 2u &&
                   live.move202->stage == 8 && live.move202->dispatch_pc == 0x25e600 &&
                   live.move202->pending_ai_pc == 0x25f1f0 && live.move202->death_fade_phase == 16 &&
                   (!drop->selected_kind || drop->selected_kind == kind);
  }
  /* REL0280 authors this key on the real EM78. The death controller
  * authenticates its original phase5 transaction, including retries. */
  if (s->b.work->room == 0x303 && kind == 0x3d9)
    return s->module.bound && s->module.room == 0x303 && s->r303_init_stage == 4 && s->room_state.active &&
                   s->room_state.size >= 8 && (u32(s->room_state.active + 4) & 0x80000000u) &&
                   (s->r303_work.pointer || s->r303_message_area.bytes) &&
                   gh_enemy_r303_em78_key_drop(live.move202, enemy, kind);
  if (s->b.work->room == 0x205 && kind == 0x3d9 && entry->request.entry_number <= 1)
    return gh_enemy_r205_carrier_key_drop(live.move202, enemy, kind);
  if (s->b.work->room == 0x201 && kind == 0x3d9 && entry->request.entry_number == 6 &&
      entry->request.dependency_kind == 0x206)
    return gh_enemy_r201_operator206_key_drop(live.move202, enemy, kind);
  if (kind == 0x3e3 && s->b.work->room == 0x701)
    return gh_enemy_r702_take19_selected_drop(live.move202, enemy, kind);
  const uint8_t *actor = entry->object.view.bytes;
  const int key_card =
      kind == 0x3e3 && s->b.work->room == 0x101 &&
      ((actor[0x640] == 9 && actor[0x641] == 0 && u32(actor + 0x564) == 0x227 && actor[0x1650] == 4) ||
       (actor[0x640] == 7 && actor[0x641] == 0 && u32(actor + 0x564) == 0x20a && actor[0x1650] == 1));
  const int road_key =
      kind == 0x3d9 && !actor[0x1650] &&
      gh_enemy201_is_r200_key_carrier(&enemy->entry.request, s->b.work->room, u32(actor + 0x640) & 0xffffu);
  const int pair_key =
      kind == 0x3d9 &&
      gh_enemy201_is_pair_carrier(&enemy->entry.request, s->b.work->room, u32(actor + 0x640) & 0xffffu,
                                  actor[0x1650], u32(actor + 0x564)) &&
      s->r201_work.pointer && (u32((const uint8_t *)s->b.work + 0x5ec) & 0x80000000u);
  return key_card || road_key || pair_key;
}

static gh_actor_motion_status enemy_drop_item_002923e8(void *context, gh_om_box_item_drop *drop,
                                                       const gh_enemy_actor *enemy, uint16_t kind,
                                                       uint32_t *frontier)
{
  gh_game_services *s = context;
  if (!s || !drop || !s->b.work || !s->b.init || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (!registered_item_death_drop(s, enemy, drop, kind)) {
    *frontier = 0x30fa98;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  if (!s->om_factory.bound && bind_scene_om_factory(s)) {
    *frontier = s->frontier;
    return GH_ACTOR_MOTION_CALLEE;
  }
  const gh_title_player_view *source = &enemy->entry.object.view;
  if (!source->alias_f0) {
    *frontier = 0x2929a8;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  const uint32_t original_item = u32(source->bytes + 0x560);
  /* Authored rewards do not reset pity. The FFFF currency branch does;
   * a retained lottery selection has already handled its own pity state. */
  const int reset_pity = !drop->selected_kind && gh_enemy_drop_item_00292048(original_item) == 0xffffu;
  if (kind >= 0x3da && kind <= 0x3dc)
    drop->configured = 1;
  const gh_object_step_status status = om_spawn_positioned_item_002923e8(
      s, drop, (const float *)source->alias_f0, kind, original_item, reset_pity, frontier);
  return !status                            ? GH_ACTOR_MOTION_OK
         : status == GH_OBJSTEP_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED
                                            : GH_ACTOR_MOTION_CALLEE;
}
