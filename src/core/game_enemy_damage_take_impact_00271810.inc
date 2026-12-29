static gh_actor_motion_status take_impact_00271810(gh_enemy202_hit_call *call, const gh_enemy_entry *entry,
                                                   const gh_hitarea_object *body, gh_enemy_actor *enemy,
                                                   const gh_title_player_view *player, uint32_t *frontier)
{
  if (!frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = 0;
  if (!call || !entry || !body || !player || !player->bytes || player->size < 0x600 || !entry->b.init ||
      !entry->object.view.bytes)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (call->phase == 10)
    return GH_ACTOR_MOTION_OK;
  if (call->phase != 9)
    return stop(frontier, 0x271810);
  const gh_title_player_view *actor = &entry->object.view;
  const uint8_t *p = actor->bytes;
  gh_game_init_state *init = entry->b.init;
  gh_core_save_view save = entry->b.save;
  if (actor->size < 0x1944 || !actor->alias_f0 || !body->bytes || body->size < 0x50)
    return stop(frontier, 0x271810);
  const uint32_t dependency = word(p + 0x564);
  const int manager_active = (int32_t)word(init->enemies + 0x514) > 0;
  const int heat_wave = activation_wave_impact(call, entry, body, enemy, player);
  const int transform_punch =
      !enemy && call->effect == 7 && registered_transform_punch(entry, body, player);
  const gh_title_player_view *exhausted_source = NULL;
  gh_title_player_view *exhausted_owner = NULL;
  const gh_actor_model *exhausted_model = enemy ? &enemy->entry.initialize.model.model : NULL;
  const gh_object_view *exhausted_resource = enemy ? &enemy->entry.resource : NULL;
  /* 271CF8 unamplified ->271DA8 reads actual Heat and12C748.
     * Active Heat uses CORE0:40 then the existing attachedCORE121 cursor;
     * exhaustion instead reads costume and uses ordinaryCORE58:10.
     * 20A5E4 retains the published Give2A power, independent of the
     * final HP delta computed inside 28FB88. */
  const int registered_heat =
      enemy && call->effect == 0x2a && body->size >= 0x64 && !manager_active &&
      !word(player->bytes + 0x5fc) &&
      (!(half(p + 0x3ac) & 0x100u) || wave4_attack_expiry(exhausted_model) ||
       r104_wake2a_short_contact(enemy, player, 0x2a, (int32_t)word(body->bytes + 0x4c))) &&
      (word(p + 0x2f4) == 0x0101u ||
       (word(p + 0x2f4) == 0x301u && north_fall_exhaustion(enemy, p, player)) ||
       gh_enemy_md0_exhaustion_reaction(enemy, player) ||
       (word(p + 0x2f4) == 0x301u && !half(p + 0x54a) &&
        (registered_md2_exhaustion(enemy, p, player) || street_md2_activation(enemy, player))) ||
       (call->reacted && word(p + 0x2f4) == 0x10d01u && registered_twin_heat_rise(enemy, body, player))) &&
      word(p + 0x17b4) == word(body->bytes + 0x4c) && half(body->bytes + 0x46) == 0x2a &&
      !word(body->bytes + 0x40) && half(body->bytes + 0x44) == 10 && word(body->bytes + 0x60) == 3 &&
      !gh_hitarea_object_actor(body, &exhausted_owner) && exhausted_owner == actor &&
      !gh_hitarea_object_last_hit_actor(body, &exhausted_source) && exhausted_source == player &&
      r103_give2a_contact(enemy, player, 0x2a, (int32_t)word(body->bytes + 0x4c)) &&
      gh_enemy_entry_model_is_registered(exhausted_model) &&
      enemy->motion.motion.b.model == exhausted_model && exhausted_resource->file_extent_known &&
      exhausted_resource->file_extent <= exhausted_resource->size &&
      enemy->motion.motion.b.resource == exhausted_resource->bytes &&
      enemy->motion.motion.b.resource_bytes == exhausted_resource->file_extent;
  const int street_kick = !enemy && dependency == 0x221 && call->effect == 0x12 &&
                          registered_transform_triangle(entry, body, player);
  const int active_heat = (registered_heat || transform_punch || street_kick) && init->heat[0x10];
  const int inactive_transform =
      !enemy && call->effect == 0x2a && !manager_active && word(p + 0x2f4) == 0x0101 && half(p + 0x54a) &&
      registered_transform_inactive_2a(entry, body, player) && word(p + 0x17b4) == word(body->bytes + 0x4c);
  const int own_wave =
      !enemy && call->effect == 0x27 && gh_enemy_transform_shockwave_take(entry, body, player);
  const int ground19 =
      !enemy && call->effect == 0x19 && registered_transform_ground19_contact(entry, body, player);
  const int breakup=!enemy&&call->effect==0x53&&gh_enemy_transform_breakup_paid(call,entry,body);
  const int devil = !enemy && (dependency == 0x220 || street_kick || ground19 || breakup) &&
                    half(p + 0x2fe) == 0x220 && half(p + 0x640) == 0xff &&
                    (breakup || own_wave || inactive_transform || street_kick || ground19 ||
                     registered_transform_triangle(entry, body, player) ||
                     (call->effect == 0x2e && registered_transform_scenery(entry, body, player)) ||
                     ((call->effect == 0x12 || call->effect == 0x2e || heat_wave) && entry->b.work &&
                      entry->b.work->room == 0x100));
  const int thrown_box = call->effect == 0x36 && thrown_prop_take(enemy, body);
  if (manager_active && !heat_wave && !own_wave && !breakup) {
    if (!enemy && !devil)
      return stop(frontier, 0x271810);
    const gh_title_player_view *source = NULL;
    if ((call->effect != 0x2e && !thrown_box) || gh_hitarea_object_last_hit_actor(body, &source) ||
        !source || !source->bytes || source->size < 0x300)
      return stop(frontier, 0x271810);
    const uint32_t power = word(body->bytes + 0x4c);
    const uint32_t vtable = scenery_hit_vtable(half(source->bytes + 0x2fe));
    const int scenery = vtable && source->original_vtable214 == vtable &&
                        word(source->bytes + 0x214) == vtable && !power &&
                        word(body->bytes + 0x40) == UINT32_MAX;
    /* 271CA8 branches on the enemy manager, including when a scene prop
         * supplied the already validated Take. */

    const int arena_counter =
        enemy && word(body->bytes + 0x40) == UINT32_MAX && r103_counter_collateral(enemy, source, power);
    const int devil_contact =
        enemy && word(body->bytes + 0x40) == UINT32_MAX && devil_projectile_contact(enemy, source, power);
    const int source_recoil = devil && r100_devils_stamp10_recoil(entry, body, source);
    if ((!enemy && !source_recoil) ||
        (!scenery && !thrown_box && !source_recoil &&
         !(enemy && r100_counter_collateral(enemy, p, source, power)) && !arena_counter && !devil_contact))
      return stop(frontier, 0x271810);
    /* The positive manager arm always creates CORE0:C. Only active
         * Heat or original 12C748 (player+5FC != 0) adds attached CORE121. */
    if (init->heat[0x10] || word(player->bytes + 0x5fc))
      return stop(frontier, 0x271df4);
  }
  const int amplified = (half(p + 0x3ac) & 0x100u) != 0;
  const int amplified_triangle =
      enemy && call->effect == 0x12 && r100_amplified_triangle_receiver(enemy, p);
  const int armored_devil = devil && amplified && !manager_active &&
                            (breakup || call->effect == 0x2e || transform_critical_kick(entry, call, body, player));
  const int native_wake2a =
      enemy && call->effect == 0x2a && call->reacted &&
      (r103_em03_wake_fatal(enemy,player,0x2a,(int32_t)word(body->bytes+0x4c)) ||
       gh_r702_wake2a_post(enemy, player) || em56_wake2a_post(enemy, player) ||
       r104_wake2a_short_contact(enemy, player, 0x2a, (int32_t)word(body->bytes + 0x4c)));
  if (amplified && !armored_devil && !transform_punch && !native_wake2a &&
      !(!call->effect && r200_amplified_square_impact(enemy, body, player, p)) &&
      !(!call->effect && r204_combo_critical(enemy, body, player, p)) &&
      (!enemy || manager_active ||
       (!amplified_triangle && !(registered_heat && wave4_attack_expiry(&entry->initialize.model.model)) &&
        !(half(body->bytes + 0x46) == 7 && !call->effect &&
          r105_combo_square(enemy, p, body, player, R105_DAMAGE)) &&
        !registered_em00_amplified_post(enemy, p, half(body->bytes + 0x46)) &&
        !r102_close_em00_punch(enemy, p, half(body->bytes + 0x46)))))
    return stop(frontier, 0x271cf8);
  const int skip_critical = amplified && ((word((const uint8_t *)entry->b.work + 0x590) & 0x800u) ||
                                          (word(p + 0x16d4) & 0x8000u));
  if (skip_critical && !armored_devil && !transform_punch)
    return stop(frontier, 0x271d7c);
  if ((!native_wake2a && !heat_wave && !registered_heat && !transform_punch && !devil &&
       (!enemy ||
        (!thrown_box && (call->effect == 0x2e
                             ? !scenery_reaction_enemy(enemy, p)
                             : dependency != 0x20a && !r100_stamp19(enemy, p) && !r100_stamp20(enemy, p) &&
                                   !triangle_take_supported(enemy, p, call->effect) &&
                                   !room_unarmed_punch(enemy, p, half(body->bytes + 0x46)))))) ||
      ((init->heat[0x10] || word(player->bytes + 0x5fc)) && !heat_wave && !active_heat) ||
      (!manager_active && !active_heat && (!save.bytes || save.size < 0xaf)))
    return stop(frontier, 0x271810);
  const unsigned costume = manager_active || active_heat ? 0 : gh_core_save_costume(save);
  /* 446380 dispatches odd costumes 1..7 to 271E48 (CORE40).
     * Amplified attacks branch earlier at 271D00. */
  const int costume_flash = !amplified && costume < 8 && (costume & 1u);
  const uintptr_t base = (uintptr_t)p, origin = (uintptr_t)actor->alias_f0;
  if (origin < base || origin - base > actor->size - 16)
    return stop(frontier, 0x271518);

  const float x = number(actor->alias_f0), z = number(actor->alias_f0 + 8);
  const float hit_x = number(body->bytes + 0x20), hit_y = number(body->bytes + 0x24);
  const float hit_z = number(body->bytes + 0x28);
  if (!isfinite(x) || !isfinite(z) || !isfinite(hit_x) || !isfinite(hit_y) || !isfinite(hit_z))
    return stop(frontier, 0x271518);
  fenv_t saved;
  if (feholdexcept(&saved))
    return stop(frontier, 0x271518);
  if (fesetround(FE_TOWARDZERO)) {
    (void)fesetenv(&saved);
    return stop(frontier, 0x271518);
  }
  volatile float dx = hit_x - x, dz = hit_z - z;
  float angle, angles[3] = {0}, rotation[16];
  if (gh_game_angle_001f8180(dx, dz, &angle, GH_CAMERA_NATIVE_BINARY32_REFERENCE, frontier)) {
    (void)fesetenv(&saved);
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  angles[1] = angle;
  if (gh_actor_matrix_rotation_00147728(angles, 0, rotation, GH_STATIC_BINARY32_REFERENCE, frontier)) {
    (void)fesetenv(&saved);
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  uint32_t noise[3];
  for (unsigned i = 0; i < 3; ++i) {
    if (gh_game_mt_next_0030f348(&init->random, &noise[i])) {
      (void)fesetenv(&saved);
      return stop(frontier, 0x31d020);
    }
    noise[i] = gh_frame_jitter_bits_0031d020_word(noise[i]);
  }
  volatile float local_x = number((const uint8_t *)noise) * 0.2f;
  volatile float local_y = number((const uint8_t *)(noise + 1)) * 0.2f;
  volatile float jitter_z = number((const uint8_t *)(noise + 2)) * 0.1f;
  volatile float local_z = 0.4f + jitter_z;
  float world[3];
  for (unsigned i = 0; i < 3; ++i) {
    volatile float a = rotation[i] * local_x;
    volatile float b = rotation[4 + i] * local_y;
    volatile float c = rotation[8 + i] * local_z;
    volatile float ab = a + b;
    world[i] = ab + c;
  }
  volatile float out_x = x + world[0], out_z = z + world[2];
  if (fesetenv(&saved) || !isfinite(out_x) || !isfinite(out_z))
    return stop(frontier, 0x30a2b0);
  call->impact = (gh_enemy202_impact_request){
      .position = {out_x, hit_y, out_z, 1.0f},
      .bank =
          (manager_active || costume_flash || heat_wave || (active_heat && !(transform_punch && amplified)))
              ? 0
              : 0x58,
      .index = manager_active                                                                     ? 0xc
               : (costume_flash || heat_wave || (active_heat && !(transform_punch && amplified))) ? 0x40
               : amplified                                                                        ? 0x12
                                                                                                  : 0x10,
      .scale = 1.0f,
      .mode = -1,
  };
  /* 271CA4 retains the manager in a0 through the call to 292F08. */
  if (amplified && !manager_active && init->enemies[0x538])
    call->impact.index = 0;
  if (armored_devil || (transform_punch && amplified)) {
    /* 271D7C follows CORE01 and the critical effect, or is entered
         * directly when Work590/actor16D4 suppress that pair. */
    if (skip_critical) {
      call->impact.bank = 0;
      call->impact.index = 0x40;
    } else
      call->impact.heat_after_critical = 1;
  }
  call->phase = 10;
  return GH_ACTOR_MOTION_OK;
}
