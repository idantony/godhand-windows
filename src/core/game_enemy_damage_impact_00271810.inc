gh_actor_motion_status gh_enemy202_impact_00271810(
    gh_enemy202_hit_call *call, gh_enemy_actor *enemy, const gh_title_player_view *player,
    uint32_t *frontier) {
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0;
    if (!call || !enemy || !player || !player->bytes || player->size < 0x600 ||
        !enemy->entry.b.init || !enemy->entry.object.view.bytes)
        return GH_ACTOR_MOTION_ARGUMENT;
    if (call->phase == 10) return GH_ACTOR_MOTION_OK;
    if (call->phase != 9) return stop(frontier, 0x271810);
    if (call->paid_contact.debited) {
      if (!gh_enemy_hit_paid_contact(call, &enemy->entry))
        return stop(frontier, 0x271810);
      return take_impact_00271810(call, &enemy->entry, &enemy->hitareas.units[0], enemy, player, frontier);
    }
    gh_title_player_view *actor = &enemy->entry.object.view;
    const gh_hitarea_object *body = &enemy->hitareas.units[0];
    const uint8_t *p = actor->bytes;
    gh_game_init_state *init = enemy->entry.b.init;
    gh_core_save_view save = enemy->entry.b.save;
    if (actor->size < 0x1944 || !actor->alias_f0 || !body->bytes || body->size < 0x50)
        return stop(frontier, 0x271810);
    if(call->effect==0x32){
        const gh_title_player_view *source=NULL;
        if(!enemy->entry.b.work||body->size<0x64||body->fallback||body->group!=2||
           body->state!=init||half(body->bytes+0x46)!=0x32||word(body->bytes+0x4c)||
           word(body->bytes+0x40)!=UINT32_MAX||half(body->bytes+0x44)||
           word(body->bytes+0x60)!=3||gh_hitarea_object_last_hit_actor(body,&source)||
           source==player||!gh_enemy_r102_om338_take(enemy,source)||
           word(p+0x2f4)!=0x00000101u)
            return stop(frontier,0x271810);
        /* The positive-manager CORE0:C arm has a different sound tail.
         * Keep that unverified caller continuation at its original branch. */
        if((int32_t)word(init->enemies+0x514)>0)return stop(frontier,0x271ca8);
    }
    /* 271CF8 reads the interrupted SEQ after activation has landed. */
    const int activation_critical=call->effect==0x2a&&call->reacted&&(half(p+0x3ac)&0x100u)&&
        (int32_t)word(init->enemies+0x514)<=0&&
        (gh_enemy_em27_activation_take(enemy,p,player)||registered_twin_activation_combo(enemy,body,player)||
         (gh_enemy_r103_twin_activation_critical(&enemy->entry.initialize.model.model)&&
          registered_player_take_mode(enemy,body,player,0x204,1)&&half(body->bytes+0x44)==10&&
          half(body->bytes+0x46)==0x2a&&word(body->bytes+0x4c)==5&&
          r103_heat_activation_contact(enemy,player,0x2a,5))||street_md2_activation(enemy,player));
    if((call->effect==0x32||activation_critical)&&(half(p+0x3ac)&0x100u)){
        gh_actor_motion_status status=gh_enemy202_impact_position_00271518(
            enemy,call->impact.position,frontier);
        if(status)return status;
        const int critical=!(word((const uint8_t *)enemy->entry.b.work+0x590)&0x800u)&&
            !(word(p+0x16d4)&0x8000u);
        /* 271CA4 retains the manager as a0 through 271D28 ->292F08.
         * Its byte538 suppresses only CORE58:12, not CORE01 or CORE0:40. */
        call->impact.bank=critical?0x58:0;
        call->impact.index=critical?(init->enemies[0x538]?0:0x12):0x40;
        call->impact.scale=1;
        call->impact.mode=-1;
        call->impact.heat_after_critical=(uint8_t)critical;
        call->phase=10;
        return GH_ACTOR_MOTION_OK;
    }
    if(call->effect==0x2a)
        return take_impact_00271810(call,&enemy->entry,body,enemy,player,frontier);
    /* The old narrow guard covered only Give12. Forward45 now has
     * the same certified paid6/zeroHP Square source consumed below. */
    const int forward45_square_impact =
        call->reacted && !call->effect && gh_enemy_r103_md2_forward45_square_critical(enemy, player);
    if((!half(p+0x54a)||word(p+0x17ac)<=24u)&&(half(p+0x3ac)&0x100u)&&r103_arena_em0a(enemy,p)&&
       !forward45_square_impact&&
       (call->effect!=0x12||!registered_md2_amplified_post(enemy,body,player,0)))
        return stop(frontier,0x271810);
    const gh_title_player_view *triangle_source=NULL;
    const int registered_triangle=call->effect==0x12&&(int32_t)word(init->enemies+0x514)<=0&&
        (registered_default_triangle_post(enemy,p,half(body->bytes+0x46))||
         (gh_enemy_r103_leap_critical_post(&enemy->entry.initialize.model.model)&&balcony_leap_critical_take(enemy,player))||
         (word(p+0x564)==0x20f&&(half(p+0x3ac)&0x100u)&&gh_enemy_r101_em0f_kick_post(enemy,player)))&&
        !gh_hitarea_object_last_hit_actor(body,&triangle_source)&&triangle_source==player;
    const gh_title_player_view *square_source=NULL;
    const int registered_square=!call->effect&&(int32_t)word(init->enemies+0x514)<=0&&
        (registered_default_amplified_post(enemy,p,half(body->bytes+0x46))||
         exchanged_363_square(enemy,p,player,1)||gh_enemy_r103_grab_square_post(enemy,player))&&
        !gh_hitarea_object_last_hit_actor(body,&square_source)&&square_source==player;
    /*20E448 has already published0101/phase0. Its interrupted C1
     *and paid Take remain authoritative; the pre-hit action whitelist
     *must not be rerun against that newly selected reaction. */
    const int native276_critical =
        call->reacted && call->effect == 0x19 && (half(p + 0x3ac) & 0x100u) && word(p + 0x564) == 0x276 &&
        registered_player_take(enemy, body, player, 0x276) && word(body->bytes + 0x44) == 0x19000au &&
        word(body->bytes + 0x4c) == 10 && word(p + 0x17b4) == 20 &&
        gh_late_square_post(&enemy->motion.motion);
    const int em56_critical = call->reacted && half(body->bytes + 0x46) == 7 && word(p + 0x564) == 0x256 &&
                              registered_player_take(enemy, body, player, 0x256) &&
                              word(body->bytes + 0x44) == 0x70064u && word(body->bytes + 0x4c) == 3 &&
                              word(p + 0x17b4) == 6 && (half(p + 0x3ac) & 0x100u) &&
                              gh_late_square_post(&enemy->motion.motion);
    if (native276_critical || em56_critical || registered_triangle || registered_square ||
        (registered_md2_amplified_post(enemy, body, player, 0) &&
         (call->effect == 0x12 || (!call->effect && half(body->bytes + 0x46) == 7)))) {
      gh_actor_motion_status status =
          gh_enemy202_impact_position_00271518(enemy, call->impact.position, frontier);
      if (status)
        return status;
      /* 271CA8 precedes the SEQ100 and critical checks. The registered
         * MD2 ledger proves Heat and PL00+5FC are both clear, so 271CC8
         * emits CORE0:C once and 271CE8 returns without either extra cue. */
      if ((int32_t)word(init->enemies + 0x514) > 0) {
        call->impact.bank = 0;
        call->impact.index = 0xc;
        call->impact.scale = 1;
        call->impact.mode = -1;
        call->impact.heat_after_critical = 0;
        call->phase = 10;
        return GH_ACTOR_MOTION_OK;
      }
      const int critical =
          !(word((const uint8_t *)enemy->entry.b.work + 0x590) & 0x800u) && !(word(p + 0x16d4) & 0x8000u);
      call->impact.bank = critical ? 0x58 : 0;
      call->impact.index = critical ? (init->enemies[0x538] ? 0 : 0x12) : 0x40;
      call->impact.scale = 1;
      call->impact.mode = -1;
      call->impact.heat_after_critical = (uint8_t)critical;
      call->phase = 10;
      return GH_ACTOR_MOTION_OK;
    }
    const uint32_t dependency = word(p + 0x564);
    const int manager_active = (int32_t)word(init->enemies + 0x514) > 0;
    const uint32_t boost_timer=word(player->bytes+0x5fc);
    const int boosted_scenery=call->effect==0x2e&&dependency==0x227&&half(p+0x640)==4&&
        half(p+0x2f4)==0x1101;
    const uint16_t take_effect=half(body->bytes+0x46);
    const int boosted_at0b=take_effect==7&&word(p+0x16c4)==2&&half(p+0x2f4)==1&&
        !p[0x2f6]&&!p[0x2f7]&&((dependency==0x200&&half(p+0x640)==7)||
        r102_at0b_em02_punch(enemy,p,take_effect));
    const int boosted_impact=!manager_active&&!init->heat[0x10]&&boost_timer&&boost_timer<=600&&
        !p[0x1650]&&enemy->entry.b.work&&enemy->entry.b.work->room==0x102&&
        (boosted_scenery||boosted_at0b||
         (call->effect==0x12&&take_effect==0x12&&word(p+0x2f4)==0x101&&
          boosted_md1_kick(enemy,p,player)&&registered_triangle_take(enemy,p)));
    const gh_title_player_view *heat_source=NULL;
    const int32_t take_power=(int32_t)word(body->bytes+0x4c);
    const uint16_t reaction=half(p+0x2f4);
    const int triangle=take_effect==0x12&&call->effect==0x12&&take_power==12&&reaction==0x0101;
    const int em15_square=take_effect==7&&!call->effect&&take_power==3&&
        dependency==0x215&&reaction==0x0001;
    const gh_title_player_view *take_source=NULL;
    const int r104_braced_kick=r104_em03_damage_receiver(enemy,p)&&reaction==0x4b00&&
        p[0x2f6]==1&&!p[0x2f7]&&(word(p+0x16d0)&0x800000u);
    const int back_circle=call->effect==0x0f&&
        (reaction==0x0301||reaction==0x0401||r104_braced_kick)&&take_power==25&&
        back_circle_contact(enemy,player,take_effect)&&
        !gh_hitarea_object_last_hit_actor(body,&take_source)&&take_source==player;
    const int active_boss_strike=(triangle||em15_square||back_circle)&&r103_boss_player_strike_target(enemy,p)&&
        !p[0x2f6]&&!p[0x2f7]&&init->heat[0x10]&&player->size>=0x15f8&&
        (word(player->bytes+0x15f4)&0x10u);
    const int exhausted_impact=call->effect==0x2a&&(reaction==0x0101||
        (word(p+0x2f4)==0x301u&&half(p+0x54a)&&north_fall_exhaustion(enemy,p,player))||
        ((word(p+0x2f4)==0x301u||word(p+0x2f4)==0x1301u)&&!half(p+0x54a)&&
         (registered_md2_exhaustion(enemy,p,player)||gh_enemy_md0_exhaustion_reaction(enemy,player))))&&
        r103_heat_exhaustion_contact(enemy,player,take_effect,take_power)&&
        !gh_hitarea_object_last_hit_actor(body,&heat_source)&&heat_source==player;
    const int active_side_square=!call->effect&&take_power==3&&
        (reaction==0x0001||(reaction==0x0002&&!half(p+0x54a)))&&
        (r101_side_arena_punch(enemy,p,take_effect)||
         (take_effect==7&&r101_wave4_em27(enemy,p)))&&!p[0x2f6]&&!p[0x2f7]&&
        init->heat[0x10]&&player->size>=0x15f8&&(word(player->bytes+0x15f4)&0x10u);
    /* 271CF8 tests the interrupted SEQ, then 271D7C/271DF4 follow
     * even if PL00 has already taken a lethal hit on this same tick. */
    const int heat_fall=call->effect==0x12&&call->reacted&&reaction==0x0701&&init->heat[0x10]&&
        (registered_em00_heat_triangle(enemy,p)||registered_md4_heat_kick(enemy,p)||
         gh_enemy_em14_triangle_contact(enemy,player)||gh_enemy_em27_triangle_take(enemy,p));
    const int heat_retake=call->effect==0x12&&call->reacted&&word(p+0x2f4)==0x0101u&&
        init->heat[0x10]&&(registered_em00_heat_triangle(enemy,p)||registered_md4_heat_kick(enemy,p)||
         gh_enemy_em27_triangle_take(enemy,p));
    const int md2_heat=(call->effect==0x12||(!call->effect&&take_effect==7))&&call->reacted&&
        init->heat[0x10]&&gh_enemy_md2_heat_reaction(enemy,player);
    /* 20BB9C has already selected 02/00. 271DA8 still dispatches
     * the same unmanaged Heat impact on this lethal short recoil. */
    const int heat_finish=!call->effect&&call->reacted&&take_effect==7&&reaction==2&&
        init->heat[0x10]&&em00_heat_contact(enemy,p,7);
    const int hot_combo=!call->effect&&take_effect==7&&init->heat[0x10]&&
        r105_combo_square(enemy,p,body,player,R105_DAMAGE);
    const int heat_impact=(heat_retake||heat_fall||heat_finish||md2_heat||hot_combo||active_boss_strike||active_side_square||(call->effect==0x2a&&
        r103_heat_activation_contact(enemy,player,take_effect,take_power)))&&
        !gh_hitarea_object_last_hit_actor(body,&heat_source)&&heat_source==player;
    const gh_title_player_view *scenery_source=NULL;
    const int west_scenery_impact=(init->heat[0x10]||boost_timer)&&!manager_active&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&
        ((dependency==0x203&&half(p+0x640)==11)||
         (dependency==0x200&&enemy->entry.request.dependency_kind==0x200&&
          half(p+0x640)==10&&boost_timer&&!init->heat[0x10]&&
          !(half(p+0x3ac)&0x100u)))&&
        p[0x1650]==5&&word(p+0x16c4)==6&&reaction==0x1101&&
        !p[0x2f6]&&!p[0x2f7]&&call->effect==0x2e&&take_effect==0x2e&&!take_power&&
        word(body->bytes+0x40)==UINT32_MAX&&
        !gh_hitarea_object_last_hit_actor(body,&scenery_source)&&scenery_source&&
        scenery_source->bytes&&scenery_source->size>=0x300&&
        (!boost_timer||half(scenery_source->bytes+0x2fe)==0x303)&&
        scenery_source->original_vtable214==scenery_hit_vtable(half(scenery_source->bytes+0x2fe))&&
        scenery_source->original_vtable214&&
        word(scenery_source->bytes+0x214)==scenery_source->original_vtable214;
    /* Actual9312 is scenery Give2E/0 during active Heat, distinct from2A. */
    const gh_title_player_view *stamp10_heat_source=NULL;
    const int stamp10_heat_scenery=init->heat[0x10]==1&&!boost_timer&&!manager_active&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&dependency==0x200&&
        enemy->entry.request.dependency_kind==0x200&&half(p+0x640)==10&&p[0x1650]==5&&
        word(p+0x16c4)==6&&word(p+0x2f4)==0x1101&&half(p+0x54a)==74&&!word(p+0x17b4)&&
        actor->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x202&&
        !(half(p+0x3ac)&0x100u)&&call->effect==0x2e&&take_effect==0x2e&&!take_power&&
        body->size>=0x64&&word(body->bytes+0x40)==UINT32_MAX&&!half(body->bytes+0x44)&&
        word(body->bytes+0x60)==3&&
        !gh_hitarea_object_last_hit_actor(body,&stamp10_heat_source)&&stamp10_heat_source&&
        stamp10_heat_source->bytes&&stamp10_heat_source->size>=0x300&&
        half(stamp10_heat_source->bytes+0x2fe)==0x303&&
        stamp10_heat_source->original_vtable214==0x423230&&
        word(stamp10_heat_source->bytes+0x214)==0x423230;
    const gh_title_player_view *west_triangle_source=NULL;
    const int west_triangle_reaction=triangle||(take_effect==0x12&&call->effect==0x12&&
        take_power==12&&reaction==0x0701&&(!half(p+0x54a)||dependency==0x20f));
    const int west_triangle_phase=!p[0x2f6]||(reaction==0x0701&&!half(p+0x54a)&&p[0x2f6]==1);
    const int west_boosted_triangle=boost_timer&&!init->heat[0x10]&&!manager_active&&west_triangle_reaction&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x100&&dependency==0x202&&
        enemy->entry.request.dependency_kind==0x202&&half(p+0x640)==32&&!p[0x1650]&&
        !word(p+0x16c4)&&west_triangle_phase&&!p[0x2f7]&&!(half(p+0x3ac)&0x100u)&&
        actor->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x202&&
        !word(body->bytes+0x40)&&
        !gh_hitarea_object_last_hit_actor(body,&west_triangle_source)&&west_triangle_source==player;
    const int heat_scenery=call->effect==0x2e&&call->reacted&&init->heat[0x10]==1&&
        !manager_active&&!boost_timer&&registered_heat_scenery_post(enemy,player);
    if(heat_impact||heat_scenery||west_scenery_impact||stamp10_heat_scenery||west_boosted_triangle||
       (!call->effect&&registered_heat_square_post(enemy,player))){
        /* 271CA8 keeps the manager path distinct. The unmanaged original
         * 271DA8 Heat/12C748 arm uses CORE0:40 at the 271518 point and
         * CORE121. Actual R100 tick7714 has OM303 Give2E/0 and boost591;
         * 12C748 tests player+5FC != 0 without another random draw. */
        if(manager_active)return stop(frontier,0x271ca8);
        gh_actor_motion_status status=gh_enemy202_impact_position_00271518(
            enemy,call->impact.position,frontier);
        if(status)return status;
        const int critical=(half(p+0x3ac)&0x100u)&&
            !(word((const uint8_t *)enemy->entry.b.work+0x590)&0x800u)&&
            !(word(p+0x16d4)&0x8000u);
        call->impact.bank=critical?0x58:0;
        call->impact.index=critical?(init->enemies[0x538]?0:0x12):0x40;
        call->impact.scale=1;
        call->impact.mode=-1;
        call->impact.heat_after_critical=(uint8_t)critical;
        call->phase=10;
        return GH_ACTOR_MOTION_OK;
    }
    const int attached19 =
        call->effect == 0x19 && (registered_em03_attached19(enemy, player, ATTACHED19_HIT) ||
                                 gh_late_boss_19_post(enemy, player) || gh_r702_19_post(enemy, player) ||
                                 gh_enemy_md0_combo19_recoil(enemy,player) ||
                                 gh_r104_skill37_critical_post(enemy, player));
    const int standing=attached19||(call->effect==0x2a&&(gh_r702_wake2a_post(enemy,player)||em56_wake2a_post(enemy,player)))||
        (call->effect==0x18?twin_evade_strike_post(enemy,player):
        (call->effect==0x19||call->effect==0x1c||call->effect==0x22)&&r103_standing_post(enemy,player,call->effect));
    const int roulette=standing&&(call->effect==0x22||call->effect==0x1c);
    const int shockwave=call->effect==0x27&&(gh_enemy_registered_roulette_shockwave_take(enemy)||dependency==0x214||dependency==0x215||
        r104_em03_damage_receiver(enemy,p)||r200_shockwave_receiver(enemy,p)||r100_stamp10_roulette_receiver(enemy,p));
    const gh_title_player_view *grenade_source=NULL;
    const int grenade=call->effect==0x30&&take_effect==0x30&&
        !gh_hitarea_object_last_hit_actor(body,&grenade_source)&&
        grenade_contact(enemy,grenade_source,take_effect,(uint32_t)take_power);
    const int thrown_box=call->effect==0x36&&thrown_prop_take(enemy,body);
    const gh_title_player_view *recoil_source=NULL;
    const int recoil =
        call->effect == 0x2e && word(body->bytes + 0x40) == UINT32_MAX &&
        !gh_hitarea_object_last_hit_actor(body, &recoil_source) &&
        ((recoil_source != player &&
          (registered_recoil_take(enemy, 1) || r206_jump_body_take(enemy, body, recoil_source))) ||
         r103_heavy_recoil_collateral(enemy, recoil_source, word(body->bytes + 0x4c)) ||
         r200_heavy_recoil_collateral(call, enemy, recoil_source, word(body->bytes + 0x4c)) ||
         r702_em24_falling_body_take(enemy, body, recoil_source) ||
         (call->reacted&&r802_falling_body_take(enemy,body,recoil_source))||
         /*The authenticated R701 Take2E has already debited HP and
          *selected1101; retain its actual Give and source receipt for271810. */
         r701_em25_body_take(enemy, body, recoil_source) ||
         (call->reacted&&gh_enemy_r700_wave_body_retained(enemy)&&
          r700_wave_falling_body_take(enemy,body,recoil_source)) ||
         r803_em44_body_take(enemy, body, recoil_source) ||
         r702_armed6c_body_take(enemy, body, recoil_source) ||
         /* Same original Give2E receipt already accepted by20A178.
          * Preserve271810's real position, CORE58 and costume branches. */
         (call->reacted && r803_shield_collateral_post(enemy,body,recoil_source)));
    const gh_title_player_view *catapult_source=NULL;
    const int catapult=call->effect==0x52&&reaction==0x0801&&!p[0x2f6]&&p[0x2f7]==2&&
        !gh_hitarea_object_last_hit_actor(body,&catapult_source)&&
        r200_catapult_contact(enemy,body,catapult_source);
    const int breakup=call->effect==0x53&&registered_breakup_result(enemy);
    if(call->effect==0x53&&!breakup)return stop(frontier,0x271810);
    if (manager_active) {
        const gh_title_player_view *source = NULL;
        /* 271CAC branches before the amplified test. An ordinary arena
         * kick still uses CORE 0:C while the manager counter is positive. */
        const int twin_kick=call->reacted&&r103_boss_player_strike_target(enemy,p)&&
            half(p+0x640)==dependency-0x214u&&
            enemy->entry.initialize.model.occurrence==dependency-0x214u+3u;
        const int arena_kick=triangle&&(r103_arena_punch_target(enemy,dependency)||twin_kick)&&
            gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model)&&
            registered_player_take(enemy,body,player,0x204)&&owned_reaction_invocation(enemy)&&
            half(body->bytes+0x44)==10&&word(p+0x2f4)==0x101&&
            word(p+0x17b4)==12&&half(p+0x54a)&&word(p+0x17ac)==half(p+0x54a)+12u&&
            word(p+0x17ac)<=half(p+0x548);
        /* 271CAC checks manager +514 before the SEQ100 impact. A
         * simultaneous grab takes CORE 0:C even after the doubled kick
         * changed the grabber's action from 4C to 0701. */
        const int interrupted_grab = call->reacted && call->effect == 0x12 && take_effect == 0x12 &&
                                     take_power == 12 && word(player->bytes + 0x2f4) == 0x10901u &&
                                     word(player->bytes + 0x5e8) == 29 && word(p + 0x2f4) == 0x701 &&
                                     half(p + 0x3ac) == 0x901 && r104_amplified_triangle_fall(enemy, p) &&
                                     half(p + 0x54a) && word(p + 0x17ac) == half(p + 0x54a) + 24u &&
                                     word(p + 0x17ac) <= half(p + 0x548) &&
                                     registered_player_take(enemy, body, player, 0x203) &&
                                     gh_actor_motion_r104_wall_call(&enemy->motion.motion, 10) &&
                                     r104_square_track(&enemy->motion.motion, p, R104_GRAB);
        const int approved =
            interrupted_grab || thrown_box || grenade || shockwave || catapult || breakup || roulette ||
            arena_kick ||
            (call->effect == 0x19 && call->reacted &&
             (gh_enemy_md0_combo19_recoil(enemy, player) ||
              gh_r104_skill37_critical_post(enemy, player)));
        if ((call->effect != 0x2e && !approved) ||
            gh_hitarea_object_last_hit_actor(body,&source) || !source || !source->bytes || source->size < 0x300)
            return stop(frontier, 0x271810);
        const uint32_t power = word(body->bytes + 0x4c);
        const uint32_t vtable = scenery_hit_vtable(half(source->bytes + 0x2fe));
        const int scenery = vtable && source->original_vtable214 == vtable &&
            word(source->bytes + 0x214) == vtable && !power && word(body->bytes + 0x40) == UINT32_MAX;
        /* 271CA8 branches on the enemy manager, including when a scene prop
         * supplied the already validated Take. */

        const int arena_counter = word(body->bytes + 0x40) == UINT32_MAX &&
            r103_counter_collateral(enemy,source,power);
        if (!scenery && !approved && !r100_counter_collateral(enemy,p,source,power) && !arena_counter && !recoil &&
            !(word(body->bytes + 0x40) == UINT32_MAX && devil_projectile_contact(enemy,source,power)))
            return stop(frontier, 0x271810);
        /* The positive manager arm always creates CORE0:C. Only active
         * Heat or original 12C748 (player+5FC != 0) adds attached CORE121. */
        if (init->heat[0x10] || word(player->bytes+0x5fc))
            return stop(frontier, 0x271df4);
    }
    const int amplified = (half(p + 0x3ac) & 0x100u) != 0;
    const int amplified_triangle = call->effect == 0x12 &&
        (r200_em02_triangle_recoil(enemy,p)||r100_amplified_triangle_receiver(enemy,p) || r104_amplified_triangle_fall(enemy,p) ||
         r103_first_wave_em00(enemy) ||
         r103_arena_em0a(enemy,p) || r103_boss_player_strike_target(enemy,p));
    /* 271CF8 reads SEQ100 for the impact. A falling enemy's Give5
     * still debits its actual power once, even on a lethal contact. */
    const int falling_em25 =
        recoil && call->reacted && take_effect == 0x2e && take_power == 10 && word(p + 0x2f4) == 2 &&
        !half(p + 0x54a) && word(p + 0x17b4) == 10 && gh_r702_em25_binding(&enemy->motion.motion.b) &&
        gh_enemy_r702_body_retained(enemy) && r702_em24_falling_body_take(enemy, body, recoil_source);
    const int amplified_scenery =
        amplified && call->effect == 0x2e && !manager_active && !init->heat[0x10] && !boost_timer &&
        (falling_em25 || (reaction == 0x1101 && !p[0x2f6] && !p[0x2f7] &&
                          (registered_zero_power_scenery(enemy, body, player) ||
                           (word(p + 0x17b4) == 20 && gh_enemy_devil_projectile_take(enemy)))));
    const int street_post=take_effect==7&&!call->effect&&r300_street_square_contact(enemy,player,2);
    const int boss_square=take_effect==7&&r103_boss_player_strike_target(enemy,p);
    /*271810 retains the actual saturated3-point source after02 was
     * selected; reuse its original impact/costume/manager algorithm. */
    const int r202_punch =
        (take_effect == 7 && !call->effect && call->reacted && word(p + 0x2f4) == 2u &&
         (r703_primary_square_fatal(enemy, player) || r804_turn_weak_fatal(enemy, body, player))) ||
        (take_effect == 0x19 && (!call->effect || call->effect == 0x19) && take_power == 10 &&
         word(p + 0x564) == 0x276 && word(p + 0x17b4) == ((half(p + 0x3ac) & 0x100u) ? 20u : 10u) &&
         gh_late_square_post(&enemy->motion.motion)) ||
        (take_effect == 7 && !call->effect &&
         ((take_power == 3 && (gh_r202_square_result(&enemy->motion.motion, p) ||
                               gh_late_square_post(&enemy->motion.motion))) ||
          (take_power > 0 && (uint32_t)take_power == word(p + 0x17b4) &&
           (((word(p + 0x564) == 0x26a || (word(p + 0x564) == 0x256 && word(p + 0x17b4) == 4)) &&
             gh_late_square_post(&enemy->motion.motion)) ||
            gh_r501_square_result(&enemy->motion.motion)))));
    const int r104_punch = take_effect == 7 && !call->effect && r104_punch_result(enemy, p, take_power);
    const int r200_punch = take_effect == 7 && !call->effect &&
                           (r205_carrier_square_take(enemy, player, 1) || r200_em1a_square_take(enemy, p) ||
                            r200_em28_last_square(enemy, p));
    const int stamp8_square=!call->effect&&r100_stamp8_square_post(enemy,p,body);
    const int r105_square=take_effect==7&&!call->effect&&(r105_combo_square(enemy,p,body,player,R105_DAMAGE)||
        r105_expired_counter_take(enemy,p,body,player,1));
    /* Original271CAC reaches271CF8 only when manager+514 <=0.
     * The authenticated positive-manager contacts above use CORE0:C,
     * independently of amplified/critical fields and292F08 byte538. */
    const int partner=take_effect==7&&!call->effect&&(r201_wave_square_take(enemy,player,1)||
    ((dependency==0x205||dependency==0x206)?escort_square_take(enemy,player,1):
     dependency==0x278?r303_em78_attack_square(enemy,player,2):
      dependency==0x252?em52_wait_square(enemy,player,1):
     (r400_wait_square_take(enemy,player,1)||
     ((dependency==0x208||dependency==0x21c)&&(partner_square_take(enemy,player,1)||r203_partner_air_square(enemy,player,1))))));
    /*271CF8 tests the retained SEQ100 even though Give2A deliberately
     *keeps power10. Authenticate its committed native source/ledger;
     *preserve the original CORE12/byte538 critical selection below. */
    const int native_wake2a = call->effect == 0x2a && call->reacted && (gh_r702_wake2a_post(enemy, player)||em56_wake2a_post(enemy,player));
    const int skill_impact = call->reacted && call->effect == take_effect &&
                             opening_skill_take(enemy, player, take_effect, OPENING_REACTION);
    if (amplified && !manager_active && !partner && !native_wake2a &&
        !unarmed_amplified_hit(skill_impact, p, take_effect) &&
        !(!call->effect&&r200_amplified_square_impact(enemy,body,player,p)) &&
        !(!call->effect&&r204_combo_critical(enemy,body,player,p)) &&
        (!(take_effect == 0x2a && gh_enemy_heat_exhaustion_post(enemy, p, player) &&
           wave4_attack_expiry(&enemy->entry.initialize.model.model)) &&
         !r105_square && !attached19 && !registered_em00_amplified_post(enemy, p, take_effect) &&
         !amplified_scenery && !amplified_triangle && !boss_square && !r104_punch && !street_post && !back_circle &&
         !r101_key_carrier_punch(enemy, p, take_effect) &&
         !(enemy->entry.b.work->room == 0x101 && original_em27_punch(enemy, p, take_effect)) &&
         !r101_side_arena_punch(enemy, p, take_effect) &&
         !r102_close_em00_punch(enemy, p, half(body->bytes + 0x46)) &&
         !r102_stamp2_punch(enemy, p, half(body->bytes + 0x46)))) {
#ifdef GH_NATIVE_STARTUP_QA
        trace_impact_stop("QA_IMPACT_STOP",0x271cf8,call,enemy,player);
#endif
        return stop(frontier, 0x271cf8);
    }
    if (amplified && !manager_active && ((word((const uint8_t *)enemy->entry.b.work + 0x590) & 0x800u) ||
                      (word(p + 0x16d4) & 0x8000u)))
        return stop(frontier, 0x271d7c);
    const int carrier_scenery=call->effect==0x2e&&call->reacted&&!manager_active&&!amplified&&
        !word(p+0x17b4)&&word(p+0x17ac)==half(p+0x54a)&&
        r101_carrier_brace_scenery(enemy,p,body,player);
    const int slide_body=call->effect==0x2e&&call->reacted&&!manager_active&&!amplified&&
        enemy->entry.b.work&&enemy->entry.b.work->room==0x101&&word(p+0x2f4)==0x1101&&
        word(p+0x17b4)==10&&registered_em0a_body_take(enemy,0x2e);
    const int charge_body=call->effect==0x2f&&!manager_active&&!amplified&&
        reaction==(dependency==0x20a?0x1101:0x0301)&&!p[0x2f6]&&!p[0x2f7]&&registered_em0a_body_take(enemy,0x2f);
    const int balcony_square=take_effect==7&&!call->effect&&reaction==1&&
        gh_enemy_balcony_strike_post(enemy,player);
    const int em0b=take_effect==7&&!call->effect&&dependency==0x20b&&em0b_melee_take(enemy,player,1);
    /* 271810 consumes the same published packet and C1 after 20CA9C
     * has cleared the attack phase. The reaction clip starts in Move. */
    const int em71_impact = take_effect == 7 && take_power == 3 && !call->effect && call->reacted &&
                            !amplified && !manager_active && word(p + 0x2f4) == 0x04000801u &&
                            half(p + 0x17ca) == 10 && registered_player_take(enemy, body, player, 0x270) &&
                            half(body->bytes + 0x44) == 100 &&
                            gh_r301_em71_square4_predecessor(&enemy->motion.motion);
    if ((!skill_impact && !em71_impact && !street_post && !partner && !em0b && !r105_square && !balcony_square &&
         !charge_body && !amplified_scenery && !thrown_box && !grenade && !shockwave && !catapult &&
         !exhausted_impact && !r202_punch && !r104_punch && !r200_punch &&
         !(take_effect == 7 && !call->effect &&
           (r204_armed_last_square(enemy, p) || r204_rest_last_square(enemy, p))) &&
         !stamp8_square &&
         (call->effect == 0x2e
              ? !recoil && !slide_body && !carrier_scenery && !scenery_reaction_enemy(enemy, p)
              : dependency != 0x20a && !r100_stamp19(enemy, p) && !r100_stamp20(enemy, p) &&
                    !(dependency == 0x20f
                          ? west_triangle_reaction && gh_enemy_r101_em0f_kick_post(enemy, player)
                          : triangle_take_supported(enemy, p, call->effect)) &&
                    !back_circle && !standing && !r200_square_take(enemy, player, 1) &&
                    !room_unarmed_punch(enemy, p, half(body->bytes + 0x46)) &&
                    !em03_punch(enemy, p, half(body->bytes + 0x46)) &&
                    !original_em27_punch(enemy, p, half(body->bytes + 0x46)) &&
                    !r102_at0b_em02_punch(enemy, p, take_effect))) ||
        init->heat[0x10] || (boost_timer && !boosted_impact) ||
        (!manager_active && !boosted_impact && (!save.bytes || save.size < 0xaf))) {
#ifdef GH_NATIVE_STARTUP_QA
        if(enemy->entry.b.work&&(enemy->entry.b.work->room==0x100||enemy->entry.b.work->room==0x102)){
            trace_impact_stop(enemy->entry.b.work->room==0x100?"QA_R100_IMPACT_STOP":"QA_R102_IMPACT_STOP",0x271810,call,enemy,player);
            if(dependency==0x227)fprintf(stderr,"QA_EXCHANGED_IMPACT_GUARD {\"call_effect\":%u,\"phase\":%u,\"reacted\":%u,\"owner\":%d,\"post\":%d,\"previous_hp\":%u,\"committed_power\":%u,\"actor622\":%u,\"selectors\":[%u,%u,%u,%u,%u],\"player_flags\":%u,\"source_vtable\":%u,\"take_program\":%u,\"take_flags\":%u,\"room_stage\":%u,\"room_handle\":%u}\n",
                call->effect,call->phase,call->reacted,registered_em27_contact_owner(enemy,p),registered_heat_square_post(enemy,player),word(p+0x17ac),word(p+0x17b4),p[0x622],p[0x17b9],p[0x17ba],p[0x17bb],p[0x17bc],p[0x17bd],player->size>=0x15f8?word(player->bytes+0x15f4):0,player->original_vtable214,half(body->bytes+0x44),body->size>=0x64?word(body->bytes+0x60):0,enemy->timers.room_weapon_stage,enemy->timers.room_weapon_handle);
        }
#endif
        return stop(frontier, 0x271810);
    }
    const unsigned costume = manager_active||boosted_impact ? 0 : gh_core_save_costume(save);
    /* 446380 dispatches odd costumes 1..7 to 271E48 (CORE40).
     * Amplified attacks branch earlier at 271D00. */
    const int costume_flash=!amplified&&costume<8&&(costume&1u);
    gh_actor_motion_status position_status=gh_enemy202_impact_position_00271518(enemy,call->impact.position,frontier);
    if(position_status)return position_status;
    call->impact.bank=manager_active||boosted_impact||costume_flash ? 0 : 0x58;
    call->impact.index=manager_active ? 0xc : (boosted_impact||costume_flash) ? 0x40 : amplified ? 0x12 : 0x10;
    call->impact.scale=1;
    call->impact.mode=-1;
    /* 292F08 tests the original actor byte before the unbound effect. */
    if (amplified && !manager_active && init->enemies[0x538]) call->impact.index = 0;
    call->phase = 10;
    return GH_ACTOR_MOTION_OK;
}
