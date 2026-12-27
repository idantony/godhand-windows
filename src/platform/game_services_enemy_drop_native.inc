static int r100_west_death_item_enemy(const gh_game_services *s, const gh_enemy_actor *enemy, uint16_t kind)
{
  if (s->b.work->room != 0x100 || !enemy)
    return 0;
  const gh_title_player_view *view = &enemy->entry.object.view;
  const uint8_t *p = view->bytes;
  if (!p || view->size < 0x16c8 || view->original_vtable214 != 0x4479c8)
    return 0;
  const uint32_t dependency = u32(p + 0x564), home = u32(p + 0x16c4);
  const unsigned stamp = u32(p + 0x640) & 0xffffu, appearance = p[0x1650];
  if (!appearance && ((stamp == 19 && dependency == 0x203) || (stamp == 20 && dependency == 0x200)))
    return kind == 0x3e0 || kind == 0x3e1 || kind == 0x3c4;
  if (kind != 0x3c4)
    return 0;
  if (appearance == 2 && home == 6)
    return (stamp == 3 && dependency == 0x200) || (stamp == 4 && dependency == 0x202) ||
           (stamp == 5 && dependency == 0x203);
  if (appearance)
    return 0;
  return (stamp == 29 && dependency == 0x202) || (stamp == 30 && dependency == 0x203) ||
         (stamp == 31 && dependency == 0x200) || (stamp == 32 && dependency == 0x202);
}

/* The death routine has already selected the item. Resolve its own
 * pending create through the live EMS row, including on initializer retries.
 * A negative result is a refused declared native domain, never a legacy fallback. */
static int registered_item_death_drop(const gh_game_services *s, const gh_enemy_actor *enemy,
                                      const gh_om_box_item_drop *drop, uint16_t kind)
{
  if (!enemy)
    return 0;
  const gh_enemy_entry *entry = &enemy->entry;
  const int selected_default =
      drop->selected_kind && gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model);
  if (entry->b.work != s->b.work || entry->b.init != s->b.init || entry->b.pools != &s->pools ||
      (s->om_factory.bound && s->om_factory.bindings.pools != entry->b.pools) || !entry->object.view.bytes)
    return selected_default ? -1 : 0;
  gh_enemy_ems_live live = {0};
  const gh_scene_placement_status lookup = gh_enemy_ems_live_at(s->enemies, entry->handle, &live);
  const int declared = selected_default || (!lookup && live.move202 && live.move202->death_drop_registered);
  if (lookup || live.enemy202 != enemy || live.actor != &entry->object || !live.move202 ||
      live.move202->enemy != enemy || &live.move202->death_drop != drop ||
      live.move202->death_item != kind || !gh_enemy_entry_model_is_registered(live.model))
    return declared ? -1 : 0;
  /* The two AT6 actors have no authored reward. 2928F4 can
   * select the same coin as the crew's script via its own lottery. */
  if (s->b.work->room == 0x301 && entry->request.object_kind == 0x270 &&
      entry->request.dependency_kind == 0x20c && entry->request.appearance == 6 &&
      (entry->request.entry_number == 5 || entry->request.entry_number == 6) &&
      (kind == 0x3c1 || kind == 0x3c3) && declared)
    return gh_enemy202_move_has_selected_fallback_drop(live.move202, enemy, kind) &&
                   gh_enemy_entry_model_has_registered_resource(live.model)
               ? 1
               : -1;
  if (s->b.work->room == 0x301 && entry->request.object_kind == 0x270 && (kind == 0x3d0 || kind == 0x3c1 || kind == 0x3c3))
    return gh_enemy202_move_has_selected_currency_drop(live.move202, enemy, kind) ? 1 : -1;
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
                   (!drop->selected_kind || drop->selected_kind == kind)
               ? 1
               : -1;
  }
  /* R300 ordinary guards keep the real25F1F0 currency/pity cursor.
  * This does not authorize the EC8 stamp0 authored3D9 room ticket. */
  if (s->b.work->room == 0x300 && entry->request.object_kind == 0x20b &&
      (entry->request.entry_number == 1 || entry->request.entry_number == 2)) {
    if (!live.move202->runtime.motion ||
        !gh_r300_md2_square_death_resource(&live.move202->runtime.motion->b))
      return -1;
    return gh_enemy202_move_has_selected_currency_drop(live.move202, enemy, kind) ||
                   gh_enemy202_move_has_selected_fallback_drop(live.move202, enemy, kind)
               ? 1
               : -1;
  }
  /* REL0280 authors this key on the real EM78. The death controller
  * authenticates its original phase5 transaction, including retries. */
  if (s->b.work->room == 0x303 && kind == 0x3d9)
    return s->module.bound && s->module.room == 0x303 && s->r303_init_stage == 4 && s->room_state.active &&
                   s->room_state.size >= 8 && (u32(s->room_state.active + 4) & 0x80000000u) &&
                   (s->r303_work.pointer || s->r303_message_area.bytes) &&
                   gh_enemy_r303_em78_key_drop(live.move202, enemy, kind)
               ? 1
               : -1;
  if (s->b.work->room == 0x205 && kind == 0x3d9 && entry->request.entry_number <= 1)
    return gh_enemy_r205_carrier_key_drop(live.move202, enemy, kind) ? 1 : -1;
  if (s->b.work->room == 0x201 && kind == 0x3d9 && entry->request.entry_number == 6 &&
      entry->request.dependency_kind == 0x206)
    return gh_enemy_r201_operator206_key_drop(live.move202, enemy, kind) ? 1 : -1;
  if ((s->b.work->room == 0x700 && kind == 0x3dc) ||
      (s->b.work->room == 0x401 && entry->request.object_kind==0x275))
    return gh_enemy_r700_native19_selected_drop(live.move202, enemy, kind) ? 1 : -1;
  if ((s->b.work->room == 0x600 && entry->request.object_kind == 0x20d &&
       gh_enemy_stage6_is_cem00_entry(&entry->request, 0x600)) ||
      (s->b.work->room == 0x702 && entry->request.object_kind == 0x21e) ||
      (s->b.work->room == 0x701 && entry->request.object_kind == 0x21d))
    return gh_enemy_r702_take19_selected_drop(live.move202, enemy, kind) ? 1 : -1;
  /* 2925EC..292610 chooses currency independently of room/dependency.
  * Only this exact live death cursor may extend the native item domain. */
  if ((s->b.work->room == 0x506 && (kind == 0x3c8 || kind == 0x3d7 || kind == 0x3d8)) ||
      (kind == 0x3d2 && s->b.work->room == 0x605) || (kind == 0x3c2 && s->b.work->room == 0x203) ||
      (kind == 0x3c4 && (live.move202->death_fade_phase == 7 || s->b.work->room == 0x203)) ||
      (kind == 0x3c3 && !live.move202->death_drop_registered &&
       (s->b.work->room == 0x102 || s->b.work->room == 0x105 || s->b.work->room == 0x203 ||
        s->b.work->room == 0x802 || s->b.work->room == 0x803 ||
        gh_enemy_entry_model_is_r103_balcony(live.model))))
    return gh_enemy202_move_has_selected_currency_drop(live.move202, enemy, kind) ? 1 : -1;
  /* The suspended move owns this exact selected item and its pending
  * factory call; the OM factory authenticates the requested resource. */
  if (declared)
    return drop->selected_kind && drop->selected_kind == kind &&
                   (gh_enemy_entry_model_is_default_counter(live.model) ||
                    gh_enemy202_move_has_selected_fallback_drop(live.move202, enemy, kind)) &&
                   gh_enemy_entry_model_has_registered_resource(live.model)
               ? 1
               : -1;
  const unsigned dependency = entry->request.dependency_kind;
  const int arena_orb = kind == 0x3e0 && gh_enemy204_is_r103_entry(&entry->request, s->b.work->room);
  if (!arena_orb) {
    if (s->b.work->room != 0x102 || (kind != 0x3c4 && kind != 0x3c1) || entry->request.object_kind != 0x202)
      return 0;
    const int registered17 = dependency == 0x202 && entry->request.entry_number == 0x17 &&
                             !entry->request.appearance && !entry->request.flags &&
                             !entry->request.dependency_flags && entry->object.view.size >= 0x17b8 &&
                             u32(entry->object.view.bytes + 0x16c4) == 2;
    if (kind == 0x3c1 && !registered17)
      return 0;
    if (dependency != 0x200 && !registered17 &&
        !(dependency == 0x203 && entry->request.entry_number == 8 && !entry->request.appearance &&
          !entry->request.flags && !entry->request.dependency_flags))
      return 0;
  }
  return u32(live.model->root.bytes + 0x564) == dependency;
}

static gh_actor_motion_status enemy_drop_item_002923e8(void *context, gh_om_box_item_drop *drop,
                                                       const gh_enemy_actor *enemy, uint16_t kind,
                                                       uint32_t *frontier)
{
  gh_game_services *s = context;
  if (!s || !drop || !s->b.work || !s->b.init || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  const int registered = registered_item_death_drop(s, enemy, drop, kind);
  const int r700_native19 = registered > 0 && kind == 0x3dc && s->b.work->room == 0x700;
  if (registered < 0) {
    *frontier = 0x30fa98;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  /* A runtime drop can be the first OM in a room with no placed objects.
  * Validate the live EMS owner against the scene before binding its factory. */
  if (registered && !s->om_factory.bound && bind_scene_om_factory(s)) {
    *frontier = s->frontier;
    return GH_ACTOR_MOTION_CALLEE;
  }
  const int arena = enemy && (r103_grab_attacker(s, enemy, 0x200) || r103_grab_attacker(s, enemy, 0x203) ||
                              r103_grab_attacker(s, enemy, 0x20a));
  const int east = (kind == 0x3c4 || kind == 0x3df) && r102_east_grab_attacker(s, enemy);
  const int boss_drop = (kind == 0x3d1 && r103_grab_attacker(s, enemy, 0x214)) ||
                        (kind == 0x3d7 && r103_grab_attacker(s, enemy, 0x215));
  const uint8_t *actor = enemy ? enemy->entry.object.view.bytes : NULL;
  const int key_card =
      kind == 0x3e3 && s->b.work->room == 0x101 && actor && enemy->entry.object.view.size >= 0x1651 &&
      ((actor[0x640] == 9 && actor[0x641] == 0 && u32(actor + 0x564) == 0x227 && actor[0x1650] == 4) ||
       (actor[0x640] == 7 && actor[0x641] == 0 && u32(actor + 0x564) == 0x20a && actor[0x1650] == 1));
  const int road_key =
      kind == 0x3d9 && actor && enemy->entry.object.view.size >= 0x1651 && !actor[0x1650] &&
      u32(actor + 0x560) == kind &&
      gh_enemy201_is_r200_key_carrier(&enemy->entry.request, s->b.work->room, u32(actor + 0x640) & 0xffffu);
  const int pair_key =
      kind == 0x3d9 && actor && enemy->entry.object.view.size >= 0x1652 && u32(actor + 0x560) == kind &&
      gh_enemy201_is_pair_carrier(&enemy->entry.request, s->b.work->room, u32(actor + 0x640) & 0xffffu,
                                  actor[0x1650], u32(actor + 0x564)) &&
      s->r201_work.pointer && (u32((const uint8_t *)s->b.work + 0x5ec) & 0x80000000u);
  const int key_drop =
      key_card || road_key || pair_key ||
      (registered > 0 && kind == 0x3d9 &&
       (s->b.work->room == 0x205 || s->b.work->room == 0x300 || s->b.work->room == 0x303)) ||
      (registered > 0 && kind == 0x3d9 && s->b.work->room == 0x201 &&
       enemy->entry.request.entry_number == 6 && enemy->entry.request.dependency_kind == 0x206) ||
      (registered && kind == 0x3e3 && s->b.work->room == 0x701);
  const int side_currency = kind == 0x3c4 && s->b.work->room == 0x101 && actor &&
                            enemy->entry.object.view.size >= 0x1651 && actor[0x1650] == 6 &&
                            actor[0x641] == 0 &&
                            ((actor[0x640] == 0x16 && u32(actor + 0x564) == 0x200) ||
                             (actor[0x640] == 0x20 && u32(actor + 0x564) == 0x203));
  const int wave4_loot = (kind == 0x3c1 || kind == 0x3c3 || kind == 0x3df) && s->b.work->room == 0x101 &&
                         actor && enemy->entry.object.view.size >= 0x1651 && actor[0x1650] == 6 &&
                         (u32(actor + 0x2fc) >> 16) == 0x202 && u32(actor + 0x564) == 0x227 &&
                         ((u32(actor + 0x640) & 0xffffu) == 30 || (u32(actor + 0x640) & 0xffffu) == 38);
  if (!boss_drop && !key_drop && !east && !side_currency && !wave4_loot && !registered &&
      !r100_west_death_item_enemy(s, enemy, kind) &&
      !((kind == 0x3c4 && (arena || r102_em00_grab_attacker(s, enemy))) || (kind == 0x3d0 && arena) ||
        ((kind == 0x3c1 || kind == 0x3c8) && r103_grab_attacker(s, enemy, 0x20a)))) {
    *frontier = 0x30fa98;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  const gh_title_player_view *source = &enemy->entry.object.view;
  /* Native25B158 keeps1901 while292650 publishes its selected item.
   * registered_item_death_drop already authenticates the actual Move,
   * stable death_drop address, selected kind and registered source. The
   * original2929A8 virtual Init has no0202 requirement, including3E2. */
  const int r401_currency = registered > 0 && s->b.work->room == 0x401 &&
                            enemy->entry.request.object_kind == 0x275 &&
                            (kind == 0x3c4 || drop->selected_kind == kind);
  if (!source->alias_f0 || (!r700_native19 && !r401_currency && (source->bytes[0x2f4] != 2 || source->bytes[0x2f5] != 2))) {
    *frontier = 0x2929a8;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  if (r700_native19)
    drop->configured = 1; /* Original authored9C2; no lottery/pity mutation. */
  const gh_object_step_status status = om_spawn_dropped_item_002923e8(
      s, drop, source, kind,
      !drop->selected_kind && !r700_native19 && !boss_drop && !key_drop && !wave4_loot &&
          !(registered && s->b.work->room == 0x301 && enemy->entry.request.object_kind == 0x270) &&
          !(registered && (kind == 0x3c2 || kind == 0x3c3 || (kind == 0x3c4 && s->b.work->room == 0x203))),
      frontier);
  return !status                            ? GH_ACTOR_MOTION_OK
         : status == GH_OBJSTEP_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED
                                            : GH_ACTOR_MOTION_CALLEE;
}
