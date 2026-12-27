/* 2112F0 does not use the spawn point, home mode or appearance to
 * select its pair. Admit only registered own ordinary models here. */
static int registered_home_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy)return 0;
    const gh_enemy_timers *t=&s->enemy->timers;
    if(t->room_weapon_factory||t->room_weapon_stage||t->room_weapon_handle)return 0;
    if((word(p+0x16c4)==2||word(p+0x16c4)==6)&&gh_r500_em0e_resource(&s->runtime.motion->b)&&
        s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
        s->runtime.timers == t && s->runtime.entry->object.view.bytes == p && positive_hp(p) && !t->held &&
        !t->loose && !t->room_weapon_drop_stage && !word(p + 0x6ec) && !word(p + 0x6f0) &&
        !word(p + 0x738) && registered_own_motion_resource(s) && !invalid_registered_motion_witness(s))
      return 1;
    if ((word(p + 0x16c4) == 0 || word(p + 0x16c4) == 2 || word(p + 0x16c4) == 6) &&
        gh_r301_em70_home_resource(&s->runtime.motion->b) && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == t &&
        s->runtime.entry->object.view.bytes == p && positive_hp(p) && !t->held && !t->loose &&
        !t->room_weapon_drop_stage && !word(p + 0x6ec) && !word(p + 0x6f0) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s))
      return 1;
    if(word(p+0x16c4)==15&&r408_bridge_follower_owner(s,p)&&
       gh_r408_bridge_home_resource(&s->runtime.motion->b)&&s->runtime.timers==t&&
       !t->room_weapon_drop_stage)return 1;
    if(word(p+0x16c4)==6 && !t->loose && !word(p+0x6ec) &&
       s->runtime.timers==t && r300_street_owner(s,p) && r300_home_equipment(s))return 1;
    /* Dynamic EM1F clones are absent from authored EMS. Resolve the
     * live typed parent and own registered resource before their native
     * mode6 return/home; an orphan must keep failing this certificate. */
    if (s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
        s->runtime.timers == t && s->runtime.entry->object.view.bytes == p && word(p + 0x16c4) == 6 &&
        positive_hp(p) && !t->held && !t->loose && !word(p + 0x6ec) && !word(p + 0x6f0) &&
        !word(p + 0x708) && !p[0x17c3] && gh_enemy_entry_model_is_em1f_clone(s->runtime.motion->b.model) &&
        gh_enemy_entry_is_em1f_combatant(s->runtime.entry))
      return registered_stage6_owner(s, p) && registered_own_motion_resource(s);
    /* 4347C0/4349C0 select native EM56 home25AC/25DC after
     * 219EE0 completed the original mode6 walk25EC. */
    if (word(p + 0x16c4) == 6 && s->runtime.motion && s->enemy->entry.b.work->room == 0x406 &&
        gh_r406_ranged_binding(&s->runtime.motion->b) && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == t &&
        s->runtime.entry->object.view.bytes == p && registered_motion(&s->runtime) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && positive_hp(p) &&
        !t->held && !t->loose && !t->room_weapon_drop_stage && !word(p + 0x6ec) && !word(p + 0x6f0))
      return 1;
    if(word(p+0x16c4)==6&&r402_md0_default_grab_owner(s,p)&&
       s->runtime.timers==t&&!t->room_weapon_drop_stage)return 1;
    if(s->runtime.motion && (gh_r201_wave456_resource(&s->runtime.motion->b)||gh_r201_solo_resource(&s->runtime.motion->b)))
        return !t->held && !t->loose && !word(p+0x6ec) && !word(p+0x6f0) &&
               registered_stage6_owner(s,p);
    if(gh_enemy_stage6_is_cem00_entry(&s->enemy->entry.request,s->enemy->entry.b.work->room)||
       gh_enemy_stage7_is_cem00_entry(&s->enemy->entry.request,s->enemy->entry.b.work->room)||
       gh_enemy_stage8_is_cem00_entry(&s->enemy->entry.request,s->enemy->entry.b.work->room))
        return registered_stage6_owner(s,p);
    if(t->held){
        if(!registered_em02_equipped_owner(s,p))return 0;
    }else if(word(p+0x564)==0x200){
        if(!registered_unarmed_em00_choice_owner(s,p))return 0;
    }else if(word(p+0x564)==0x20a){
        /* 219EE0 ends the mode 6 walk at 2112F0. Both home
         * calls still use the returning MD2's own resource. */
        if(word(p+0x16c4)!=6||word(p+0x6ec)||!registered_em0a_locomotion_owner(s,p))return 0;
    }else if(word(p+0x564)==0x227){
        if(word(p+0x16c4)!=6||word(p+0x6ec)||s->runtime.entry!=&s->enemy->entry||
           s->runtime.motion!=&s->enemy->motion.motion||!registered_motion(&s->runtime)||
           (!gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)&&
            !registered_north_exchange(s,p)&&!registered_gate_unarmed(s,p)))return 0;
    }else if(!registered_canonical_em02_grab_owner(s,p))return 0;
    return registered_own_motion_resource(s);
}
static int registered_home_002112f0(const gh_enemy202_move *s,const uint8_t *p)
{
    if(half(p+0x2f4)!=0x300||p[0x2f6]>3||p[0x2f7]||!registered_home_owner(s,p))return 0;
    if(!(p[0x2f6]&1u))return 1;
    const gh_actor_motion *motion=s->runtime.motion;
    const unsigned flags=motion->original_call.flags;
    const int stage6=registered_stage6_owner(s,p);
    const int attached=s->enemy->timers.held!=NULL&&((!stage6&&!r300_street_owner(s,p))||gh_enemy_timers_weapon_kind(&s->enemy->timers)!=0x366);
    return !(flags&~2u)&&completed_registered_motion_call(s,0,10,flags)&&
        (bound_recovery_row(s,gh_enemy_home_row(word(p+0x564),p[0x2f6]==3,0,attached))||
         (stage6&&bound_recovery_row(s,gh_enemy_home_row(word(p+0x564),p[0x2f6]==3,1,attached))));
}

static gh_actor_motion_status advance_substate3_002112f0(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    const gh_title_player_view *view=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_boot_work *work=enemy->b.entry.work;
    const unsigned dependency=word(p+0x564);
    const int periodic=((word((const uint8_t *)work+0x210)^word(p+0x17d0))&7u)==0;
    const float distance=number(word(p+0x618));
    uint32_t pc=0;
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
    const int stage6=registered_stage6_owner(s,p);
    const int r101_armed=word(p+0x16c4)==6&&r101_em03_stamp13(work->room,p)&&
        held&&held->weapon&&held->weapon->kind==0x361;
    const int r101_home=word(p+0x16c4)==6&&
        (r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||r101_em02_stamp5(work->room,p)||r101_armed);
    const int east_em27_home=word(p+0x16c4)==6&&r102_east_em27(work,p);
    const gh_om_object *home_object=east_em27_home&&!held?gh_enemy_timers_room_weapon(&enemy->timers):NULL;
    const int returning_attached=home_object&&gh_registered_em27_home363(
        &enemy->entry.initialize.model.model,&home_object->view)==home_object;
    const unsigned home_stamp=half(p+0x640);
    const int r200_em1a=dependency==0x21a&&!home_stamp;
    const int r200_em02=gh_r200_square_resource(&s->runtime.motion->b);
    const int r200_em00=dependency==0x200&&gh_r200_creep05_resource(&s->runtime.motion->b)&&
        half(p+0x2f4)==0x0300&&p[0x2f6]<=3&&!p[0x2f7];
    const int r200_home=word(p+0x16c4)==6&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room)&&
        ((dependency==0x201&&home_stamp==0x0d)||(dependency==0x20c&&home_stamp==0x0c)||r200_em1a||r200_em02||r200_em00);
    const int west_em0a_home=work->room==0x100&&dependency==0x20a&&
        !half(p+0x640)&&p[0x1650]==3&&word(p+0x16c4)==6&&!p[0x2f7];
    if(!s->substate67_stage){
        /* 2112F0 uses the default EM00 98/9C idle row after the opening
         * actor completes the original mode 6 return. */
        const unsigned stamp=half(p+0x640);
        const int r100_opening_home=work->room==0x100&&!p[0x1650]&&
            ((dependency==0x200&&stamp==20)||(dependency==0x203&&stamp==19));
        const int return_home=word(p+0x16c4)==6&&(r100_opening_home||west_em0a_home||
            r102_gate_actor(work,p)||r102_at0b_em02(work,p)||east_em27_home||(dependency==0x203&&work->room==0x100&&p[0x1650]==5));
        if (!(word(p + 0x16c4) == 6 && gh_r301_em70_home_resource(&motion->b)) && !r101_home &&
            !return_home && !r200_home &&
            (p[0x1650] != 2 || (dependency != 0x200 && dependency != 0x202 && dependency != 0x203)) &&
            !registered_home_002112f0(s, p))
          return stop(s, 0x2112f0, GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        switch(p[0x2f6]){
        case 0:
        case 2:s->substate67_stage=79;break;
        case 1:s->substate67_stage=80;break;
        case 3:s->substate67_stage=85;break;
        default:s->substate67_stage=88;
        }
    }
    if(s->substate67_stage==79){
        const int turning=p[0x2f6]==2;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const int equipped=held&&(registered_em02_equipped_owner(s,p)||
                (stage6&&gh_enemy_timers_weapon_kind(&enemy->timers)!=0x366))&&equipped_resource_matches(s);
            if(word(p+0x6ec)||(east_em27_home&&enemy->timers.room_weapon_handle&&!returning_attached)||
               (!r200_home&&!r101_armed&&!returning_attached&&!equipped&&!stage6&&
                !(r300_street_owner(s,p)&&r300_home_equipment(s))&&gh_enemy_timers_weapon_kind(&enemy->timers)))
                return stop(s,turning?0x211978:0x21151c,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_object_view *resource=&enemy->entry.resource;
            int negative=0;
            if(turning){
                float actor[3],target[3],angle;
                if(!position(view,actor)||!position(s->player,target)||
                    gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                        number(word(p+0x104)),number(0x40490fdb),&angle,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                negative=angle<0;
            }
            if(dependency==0x265&&word(p+0x744))return stop(s,0x27ea50,GH_ACTOR_MOTION_UNSUPPORTED);
            const unsigned offset=gh_enemy_home_row(dependency,turning,negative,
                equipped||r101_armed||returning_attached);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+offset),word(resource->bytes+offset+4),
                0,10,p[0x17c3]?2:0,(r200_home&&dependency==0x202)||(!r101_home&&!r200_home&&!returning_attached));
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!turning)put(p+0x5f0,10);
        p[0x2f6]++;
        s->substate67_stage=turning?85:80;
    }
    if(s->substate67_stage==80){
        const uint32_t cooldown=word(p+0x5f0);
        if(cooldown){
            put(p+0x5f0,cooldown-1u);
            s->substate67_stage=81;
        }else{
            put(p+0x16d0,word(p+0x16d0)|0x8000u);
            s->substate67_stage=number(word(p+0x24c))>0?82:87;
        }
    }
    if(s->substate67_stage==85){
        float actor[3],target[3],turn;
        fenv_t env;
        const float yaw=number(word(p+0x104)),actor_rate=number(word(p+0x5a8));
        const float turn_rate=number(word((const uint8_t *)work+0x55c));
        if(!position(view,actor)||!position(s->player,target)||!isfinite(actor_rate)||actor_rate<0||
            !isfinite(turn_rate)||turn_rate<0||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(actor_rate,0.09817477f),turn_rate);
        const gh_player_target_status status=gh_player_target_angle_002da038(
            s->elf,s->elf_bytes,actor,target,yaw,cap,&turn,&pc);
        const float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        float wrapped;
        if(gh_id_angle_reference_001f7d48(next,&wrapped))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(wrapped));
        s->substate67_stage=distance>900&&!periodic?87:86;
    }
    if(s->substate67_stage==81||s->substate67_stage==82||s->substate67_stage==86){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=s->substate67_stage==82?83:87;
    }
    if(s->substate67_stage==83){
        if(gh_player_root_rotation_0014f9f0(view,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=84;
    }
    if(s->substate67_stage==84){
        if(gh_player_root_translation_0014f928(view,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=87;
    }
    if(s->substate67_stage==87){
        float actor[3],target[3],turn;
        if(!position(view,actor)||!position(s->player,target)||
            gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x2f6]==1&&fabsf(turn)>0.34906584f)p[0x2f6]=2;
        else if(p[0x2f6]==3&&fabsf(turn)<0.08726646f)p[0x2f6]=0;
        s->substate67_stage=88;
    }
    if(s->substate67_stage==88){
        if(periodic&&(distance<64||word(p+0x16ec))){
            if(!position(s->player,s->path_target))
                return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
            s->route=(gh_enemy_route_call){0};
            s->substate67_stage=89;
        }else s->substate67_stage=number(word(p+0x16c0))>0?91:5;
    }
    if(s->substate67_stage==89){
        float actor[3];
        if(!position(view,actor))return stop(s,0x2a74e0,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=route_clear_002a74e0(s,p,actor);
        if(status)return status;
        s->pending_ai_pc=0x2112f0;
        if(number(word(p+0x510))<8||word(p+0x16ec)){
            put(p+0x16d0,(word(p+0x16d0)&~0x8000u)|2u);
            s->substate67_stage=90;
        }else s->substate67_stage=number(word(p+0x16c0))>0?91:5;
    }
    if(s->substate67_stage==90){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if((draw&1u)&&number(word(p+0x16c0))<=0&&(int32_t)word(p+0x16ec)<1){
            p[0x2f4]=0;p[0x2f5]=0x6b;p[0x2f6]=p[0x2f7]=0;
            s->substate67_stage=5;
        }else s->substate67_stage=91;
    }
    if(s->substate67_stage==91){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
