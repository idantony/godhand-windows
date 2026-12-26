/* 217D90 selects a six-unit forward leap, with original player-side
 * jitter and the optional authored/player-relative destination. */
static gh_actor_motion_status devil_forward_leap_00217d90(gh_enemy202_move *s,
    const uint8_t *p,const float origin[3],const float target[3],float sine,float cosine,
    gh_game_mt *random,float destination[3],uint16_t *tracking)
{
    uint32_t pc=0,draw;
    const float distance=number(word(p+0x618));
    if(!s->player->bytes||s->player->size<0x108||!isfinite(distance)||distance<0)
        return stop(s,0x217d90,GH_ACTOR_MOTION_UNSUPPORTED);
    float angle;
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,target,origin,
        number(word(s->player->bytes+0x104)),number(0x40490fdb),&angle,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_game_mt_next_0030f348(random,&draw))
        return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
    const volatile float number31=(float)(draw>>1);
    const float fraction=mul(number31,0x1p-31f);
    const float side=distance<100.0f?add(mul(fraction,0.5f),1.0f):add(fraction,1.5f);
    const float x=angle<0?-side:side;
    destination[0]=add(origin[0],add(mul(cosine,x),mul(sine,6.0f)));
    destination[1]=origin[1];
    destination[2]=add(origin[2],add(mul(-sine,x),mul(cosine,6.0f)));
    if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
    *tracking=0;
    if(distance>=49.0f){
        if(gh_game_mt_next_0030f348(random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(draw&1u))return GH_ACTOR_MOTION_OK;
    }
    memcpy(destination,p+0x16a0,12);
    if(gh_game_mt_next_0030f348(random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!(draw&3u)){
        const float local[3]={0,0,-2};
        float matrix[16],world[4];
        memcpy(matrix,s->player->bytes+0x80,sizeof(matrix));
        if(gh_scene_at_apply_world_001508d8(matrix,local,world))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(destination,world,12);
        *tracking=1;
    }
    return GH_ACTOR_MOTION_OK;
}

/* EM20 selector 12 plans the original approach or the retreat through
 * three clearance rays, then binds and samples the take-off sequence. */
static gh_actor_motion_status advance_devil_retreat_00217980(gh_enemy202_move *s,uint8_t *p)
{
    enum { PLAN=210, BIND, ANNOUNCE, LEAP_SOUND, LEAP_INIT, LEAP_MOVE,
        LAND_BIND, HOLD_BIND, HOLD_TIMER, TURN, SAMPLE, LEAP_TIMER, LAND_END,
        ROTATE, TRANSLATE, HOLD_END, CHOOSE_ATTACK, CHOOSE_RETREAT, CHOOSE_IDLE,
        LAND_GRAB_ROTATE, LAND_GRAB_TRANSLATE, LAND_JUMP, LAND_CHECK, HOLD_JUMP, HOLD_CLOCK };
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    const gh_boot_work *work=entry->b.work;
    const gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=runtime->motion;
    uint32_t pc=0;
    const int street=entry->request.dependency_kind==0x221;
    const int child_variant = street || entry->request.dependency_kind == 0x222;
    /* All220/221/222 use217980; only221 suppresses the landing MT draw. */
    if (((child_variant || entry->transform_owner || work->room != 0x100) &&
         !registered_devil_resource(s)) ||
        (child_variant ? (!gh_enemy_entry_em20_variant_matches(entry, p) || p[0x17c3] > 1)
                       : word(p + 0x564) != 0x220) ||
        half(p + 0x640) != 0xff || !runtime->bindings->canonical_rate)
      return stop(s, 0x217980, GH_ACTOR_MOTION_UNSUPPORTED);
    if(entry->transform_owner&&!s->wait_resource.owner)s->wait_resource=entry->resource.source;
    if(!s->substate67_stage){
        if(p[0x2f6]>7)return stop(s,0x217980,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!p[0x2f6]&&p[0x2f7]>1)
            return stop(s,0x217aa4,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x08000400u);
        if(p[0x2f6]==6)s->substate67_stage=HOLD_BIND;
        else if(p[0x2f6]==4){
            unsigned variant=p[0x2f7];
            unsigned previous_mirror=p[0x17c3]?2u:0u;
            /* 218588 and 2185E8 skip the draw for 221. Only the forward
             * landing replaces its side, using +16D0 bit 28. The other
             * variant clears S2 in the JAL delay slot before drawing. */
            if(street&&variant<2){
                if(!variant)p[0x17c3]=(uint8_t)((word(p+0x16d0)>>28)&1u);
            }else if(variant<2){
                previous_mirror=0;
                uint32_t random;
                if(gh_game_mt_next_0030f348(&entry->b.init->random,&random))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                p[0x17c3]=(uint8_t)((random&1u)==0);
            }else if(variant>3)return stop(s,0x218548,GH_ACTOR_MOTION_UNSUPPORTED);
            s->reaction_resource_offset=gh_actor_motion_transform_retreat_row(variant,p[0x17c3],4);
            s->substate67_phase=(uint8_t)(previous_mirror|(p[0x17c3]?2u:0u));
            s->substate67_stage=LAND_BIND;
        }else if(p[0x2f6]==2){
            put(p+0x24c,0);
            put(p+0x250,word(p+0x250)|0x10u);
            s->substate67_stage=LEAP_SOUND;
        }else s->substate67_stage=p[0x2f6]==3?LEAP_MOVE:p[0x2f6]?TURN:PLAN;
    }
    if(s->substate67_stage==PLAN){
        float origin[3],player[3],target[3],yaw,turn,sine,cosine;
        if(!position(actor,origin)||!position(s->player,player))
            return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2179e4,GH_ACTOR_MOTION_CALLEE);
        const float height=ordered_abs(sub(player[1],origin[1]));
        if(fesetenv(&env)||!isfinite(height))return stop(s,0x2180b0,GH_ACTOR_MOTION_UNSUPPORTED);
        const int guided=height<1.0f&&(word(p+0x16d0)&0x200000u);
        const int approaching=p[0x2f7]==0;
        gh_game_mt random=entry->b.init->random;
        float destination[3];
        uint16_t tracking=0;
        if(!guided){
            /* 2179C4 uses the original route's current target without searching rays. */
            memcpy(target,p+0x16a0,sizeof(target));
            memcpy(destination,target,sizeof(destination));
        }else{
            memcpy(target,p+0x1690,sizeof(target));
            yaw=number(word(p+0x104));
            if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,yaw,
                number(0x40490fdb),&turn,&pc))
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x217a88,GH_ACTOR_MOTION_CALLEE);
            yaw=add(yaw,turn);
            if(fesetenv(&env)||gh_id_angle_reference_001f7d48(yaw,&yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,
                GH_STATIC_BINARY32_REFERENCE,&pc))
                return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);

            if(approaching){
                gh_actor_motion_status status=devil_forward_leap_00217d90(s,p,origin,target,
                    sine,cosine,&random,destination,&tracking);
                if(status)return status;
            }else{
                static const float rays[3][2]={{0,-4},{-4,-2},{4,-2}};
                unsigned index=0;
                for(;index<3;++index){
                    const float x=rays[index][0],z=rays[index][1];
                    if(!set_round(&env,FE_TOWARDZERO))
                        return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
                    const float y=add(origin[1],0.5f);
                    const gh_scene_ray_request ray={.mask=7,.segmented=1,
                        .from={origin[0],y,origin[2],1},
                        .to={add(origin[0],add(mul(cosine,x),mul(sine,z))),y,
                            add(origin[2],add(mul(-sine,x),mul(cosine,z))),1}};
                    if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
                    int hit;
                    if(gh_scene_ray_query_00131e10(runtime->bindings->actors,&ray,&hit,&pc))
                        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(!hit)break;
                }

                float x=0,z=index==3?7.0f:-7.0f;
                if(index==0){
                    uint32_t draw;
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    x=number(gh_frame_jitter_bits_0031d020_word(draw))*2.0f;
                }else if(index<3)x=index==1?-5.0f:5.0f;
                if(!set_round(&env,FE_TOWARDZERO))
                    return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
                const float delta[3]={add(mul(cosine,x),mul(sine,z)),0,
                    add(mul(-sine,x),mul(cosine,z))};
                destination[0]=add(origin[0],delta[0]);
                destination[1]=origin[1];
                destination[2]=add(origin[2],delta[2]);
                if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
            }
        }
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
        const float difference[3]={sub(destination[0],origin[0]),sub(destination[1],origin[1]),
            sub(destination[2],origin[2])};
        const float player_x=sub(player[0],origin[0]),player_z=sub(player[2],origin[2]);
        if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
        float heading,heading_player;
        if(gh_game_angle_001f8180(difference[0],difference[2],&heading,
            GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc)||
           gh_game_angle_001f8180(player_x,player_z,&heading_player,
            GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2da1f8,GH_ACTOR_MOTION_CALLEE);
        turn=sub(heading,heading_player);
        if(turn>number(0x40490fdb))turn=sub(turn,number(0x40c90fdb));
        if(turn<-number(0x40490fdb))turn=add(turn,number(0x40c90fdb));
        if(fesetenv(&env))return stop(s,0x2da1f8,GH_ACTOR_MOTION_CALLEE);
        const float angle=ordered_abs(turn);
        p[0x2f7]=angle<0.7853982f?0:angle>2.3561945f?1:turn<0?2:3;
        memcpy(p+0x5d0,destination,12);
        memcpy(p+0x5e0,target,12);
        memcpy(p+0x5c0,difference,12);
        const int retreat=guided&&!approaching;
        if(retreat)put(p+0x54c,0x41200000);
        put_half(p+0x568,tracking);
        s->substate67_phase=retreat?2:0;
        put(p+0x250,word(p+0x250)&~0x10u);
        put(p+0x24c,0x3f800000);
        entry->b.init->random=random;
        s->substate67_stage=BIND;
    }
    if(s->substate67_stage==BIND||s->substate67_stage==LAND_BIND||s->substate67_stage==HOLD_BIND){
        const int landing=s->substate67_stage==LAND_BIND;
        const int holding=s->substate67_stage==HOLD_BIND;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&entry->resource;
            const unsigned variant=p[0x2f7];
            const size_t row=landing?s->reaction_resource_offset:
                gh_actor_motion_transform_retreat_row(variant,p[0x17c3],holding?6:0);
            if(row==SIZE_MAX||!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2181b4,GH_ACTOR_MOTION_BOUNDS);
            /* 21821C, 21867C and 2188D8 all supply t1=0. Only the
             * launch seeks, but all three release their previous SEQ. */
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                !landing&&!holding&&s->substate67_phase?0x40000000u:0u,holding?10u:2u,
                landing?s->substate67_phase:p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(landing){
            p[0x2f6]=5;
            s->substate67_stage=TURN;
        }else s->substate67_stage=holding?HOLD_TIMER:ANNOUNCE;
    }
    if(s->substate67_stage==HOLD_TIMER){
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        static const uint8_t idle_wait[]={0,45,35,10,10,5};
        static const uint8_t close_wait[]={0,15,10,5,5,0};
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const float distance=number(word(p+0x618));
        put_half(p+0x568,distance<4.0f?close_wait[heat]:(draw&1u)?30u:idle_wait[heat]);
        put_half(p+0x56a,0);
        p[0x2f6]=7;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==ANNOUNCE||s->substate67_stage==LEAP_SOUND){
        const int takeoff=s->substate67_stage==LEAP_SOUND;
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,.bank=1,
            .program=(int16_t)(half(p+0x424)+(takeoff?0x21u:10u))};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        if(takeoff)s->substate67_stage=LEAP_INIT;
        else{
            p[0x2f6]=1;
            s->substate67_stage=TURN;
        }
    }
    if(s->substate67_stage==LEAP_INIT){
        float origin[3];
        if(!position(actor,origin))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x1f7e28,GH_ACTOR_MOTION_CALLEE);
        const float x=sub(number(word(p+0x5d0)),origin[0]);
        const float z=sub(number(word(p+0x5d8)),origin[2]);
        const float length=sqrtf(add(mul(x,x),mul(z,z)));
        const float distance=half(p+0x568)?fmaxf(sub(length,1.0f),0.0f):fminf(length,10.0f);
        volatile float reciprocal=length>0?1.0f/length:0.0f;
        const float one_third=number(0x3eaaaaabu);
        const float delta_x=mul(mul(mul(x,reciprocal),distance),one_third);
        const float delta_z=mul(mul(mul(z,reciprocal),distance),one_third);
        const float delta_w=mul(mul(length>0?number(word(p+0x5cc)):1.0f,distance),one_third);
        if(fesetenv(&env)||!isfinite(length)||!isfinite(delta_x)||!isfinite(delta_z)||!isfinite(delta_w))
            return stop(s,0x1f7e28,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5c0,bits(delta_x));
        put(p+0x5c4,0);
        put(p+0x5c8,bits(delta_z));
        put(p+0x5cc,bits(delta_w));
        put(p+0x600,0x40400000u);
        p[0x2f6]=3;
        s->substate67_stage=LEAP_MOVE;
    }
    if(s->substate67_stage==LEAP_MOVE){
        float origin[3],next[4];
        const float rate=number(word(p+0x5a8));
        if(!position(actor,origin)||!isfinite(rate))
            return stop(s,0x2184a8,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2184a8,GH_ACTOR_MOTION_CALLEE);
        for(unsigned i=0;i<4;++i)
            next[i]=add(number(word(actor->alias_f0+4*i)),mul(number(word(p+0x5c0+4*i)),rate));
        if(fesetenv(&env))return stop(s,0x2184a8,GH_ACTOR_MOTION_CALLEE);
        for(unsigned i=0;i<4;++i)
            if(!isfinite(next[i]))return stop(s,0x2184a8,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(actor->alias_f0,next,sizeof(next));
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float origin[3],player[3],turn;
        const float yaw=number(word(p+0x104));
        const float rate=number(word(p+0x5a8)),work_rate=number(word((const uint8_t *)work+0x55c));
        fenv_t env;
        if(!position(actor,origin)||!position(s->player,player)||!isfinite(yaw)||
           !isfinite(rate)||!isfinite(work_rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=p[0x2f6]==3?number(0x40490fdb):mul(rate,p[0x2f6]==7?0.19634955f:0.3926991f);
        if((p[0x2f6]==5||p[0x2f6]==7)&&(!(word(p+0x16d0)&0x200000u)||
           ordered_abs(sub(player[1],origin[1]))>=1.0f))
            memcpy(player,p+0x16a0,12);
        const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,player,yaw,mul(cap,work_rate),&turn,&pc);
        const float next=status?yaw:add(yaw,turn);
        const float alpha=p[0x2f6]==5?add(number(word(p+0x24c)),mul(rate,0.2f)):0.0f;
        if(fesetenv(&env)||status||!isfinite(alpha))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        float adjusted;
        if(gh_id_angle_reference_001f7d48(next,&adjusted))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(adjusted));
        if(p[0x2f6]==5){
            put(p+0x24c,bits(fminf(alpha,1.0f)));
            const uint32_t flags=word(p+0x250);
            put(p+0x250,alpha>1.0f?flags&~0x10u:flags|0x10u);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(p[0x2f6]==3)s->substate67_stage=LEAP_TIMER;
        else if(p[0x2f6]==5&&ended)s->substate67_stage=LAND_END;
        else{
            if(ended&&p[0x2f6]==1)p[0x2f6]=2;
            s->substate67_stage=ROTATE;
        }
    }
    if(s->substate67_stage==LAND_END){
        int selected;
        const gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        if(selected)s->substate67_stage=5;
        else s->substate67_stage=LAND_JUMP;
    }
    if(s->substate67_stage==LAND_JUMP){
        const gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=p[0x2f5]==0x74?5:LAND_CHECK;
    }
    if(s->substate67_stage==LAND_CHECK){
        /* The original callee retains its R100 exclusion. */
        float origin[3],player[3];
        if(!position(actor,origin)||!position(s->player,player))
            return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2187e0,GH_ACTOR_MOTION_CALLEE);
        const float height=ordered_abs(sub(player[1],origin[1]));
        if(fesetenv(&env)||!isfinite(height))
            return stop(s,0x2187e0,GH_ACTOR_MOTION_UNSUPPORTED);
        float angle=0;
        /* 270D00's EM20 branch tests the same height using the live positions.
         * The following angle is measured from the player's facing. */
        if(number(word(p+0x618))<6.25f&&height<0.1f&&
           gh_player_target_angle_002da038(s->elf,s->elf_bytes,player,origin,
                number(word(s->player->bytes+0x104)),number(0x40490fdb),&angle,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(ordered_abs(angle)>2.3561945f){
            enemy_decision(p,0,0x4b,0);
            s->substate67_stage=LAND_GRAB_ROTATE;
        }else{
            p[0x2f6]=6;
            s->substate67_stage=ROTATE;
        }
    }
    if(s->substate67_stage==LAND_GRAB_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=LAND_GRAB_TRANSLATE;
    }
    if(s->substate67_stage==LAND_GRAB_TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    if(s->substate67_stage==LEAP_TIMER){
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x21851c,GH_ACTOR_MOTION_CALLEE);
        const float remaining=sub(number(word(p+0x600)),number(word(p+0x5a8)));
        if(fesetenv(&env)||!isfinite(remaining))
            return stop(s,0x21851c,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x600,bits(remaining));
        if(remaining<=0)p[0x2f6]=4;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_scaled_0014f928(actor,work,p[0x2f6]==7?1.0f:0.75f,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]==7?HOLD_END:5;
    }
    if(s->substate67_stage==HOLD_END){
        int selected;
        const gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        s->substate67_stage=selected?5:HOLD_JUMP;
    }
    if(s->substate67_stage==HOLD_JUMP){
        const gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=p[0x2f5]==0x74?5:HOLD_CLOCK;
    }
    if(s->substate67_stage==HOLD_CLOCK){
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x218a7c,GH_ACTOR_MOTION_CALLEE);
        const float alpha=add(number(word(p+0x24c)),mul(number(word(p+0x5a8)),0.2f));
        if(fesetenv(&env)||!isfinite(alpha))
            return stop(s,0x218a7c,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x24c,bits(fminf(alpha,1.0f)));
        const uint32_t flags=word(p+0x250);
        put(p+0x250,alpha>1.0f?flags&~0x10u:flags|0x10u);
        const uint16_t remaining=(uint16_t)(half(p+0x568)-1);
        put_half(p+0x568,remaining);
        s->substate67_stage=(int16_t)remaining<=0?CHOOSE_ATTACK:5;
    }
    if(s->substate67_stage==CHOOSE_ATTACK){
        /* The scheduled 272588 weapon probe returns zero for dependency 0220. */
        int chosen;
        const gh_actor_motion_status status=devil_near_choice_00262aa8(s,p,0,&chosen);
        if(status)return status;
        s->substate67_stage=chosen?5:CHOOSE_RETREAT;
    }
    if(s->substate67_stage==CHOOSE_RETREAT){
        const float distance=number(word(p+0x618));
        const float rate=number(word(p+0x5a8));
        if(distance<25.0f&&half(p+0x56a)){
            put_half(p+0x56a,half(p+0x56a)-1);
            s->substate67_stage=5;
        }else{
            gh_game_mt random=entry->b.init->random;
            uint32_t draw;
            unsigned selector=0;
            if(!isfinite(rate)||!isfinite(distance))
                return stop(s,0x218b18,GH_ACTOR_MOTION_UNSUPPORTED);
            if(p[0x2f7]==1){
                if(distance<100.0f){
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if((draw&1u)&&!entry->b.init->heat[0x10]&&rate>=1.0f)selector=0x12;
                }
                if(!selector&&distance>49.0f){
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(draw&1u)selector=0x6b;
                }
            }
            entry->b.init->random=random;
            if(selector){
                enemy_decision(p,0,selector,selector==0x12);
                s->substate67_stage=5;
            }else s->substate67_stage=CHOOSE_IDLE;
        }
    }
    if(s->substate67_stage==CHOOSE_IDLE){
        const gh_actor_motion_status status=choose_devil_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
