/* 2426A0 preserves the script-controlled 7D phase, including the original
 * standby clip and the bit29-triggered alternate clip. */
static gh_actor_motion_status advance_r103_boss_idle_002426a0(gh_enemy202_move *s,uint8_t *p)
{
    enum {BIND_CLIP=40,STEP_CLIP,ROOT_ROTATION,ROOT_TRANSLATION,FINISH};
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=&enemy->entry;
    if(!gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room)||entry->request.entry_number>=2)
        return stop(s,0x2426a0,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    if(!s->substate67_stage){
        if(gh_collision_solid_set_enabled_001351d8(enemy->b.solids,&entry->object.view,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x31000u);
        s->substate67_phase=p[0x2f6];
        switch(s->substate67_phase){
        case 0: case 2: s->substate67_stage=BIND_CLIP;break;
        case 1: case 3: s->substate67_stage=STEP_CLIP;break;
        default: s->substate67_stage=5;break;
        }
    }
    if(s->substate67_stage==BIND_CLIP){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const int alternate=s->substate67_phase==2;
            const size_t directory=alternate?0x1b58:0x3f4;
            const gh_object_view *resource=&entry->resource;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
               resource->file_extent<directory+8||motion->b.resource!=resource->bytes)
                return stop(s,alternate?0x242814:0x242740,GH_ACTOR_MOTION_BOUNDS);
            const uint32_t start=!alternate&&entry->request.dependency_kind==0x215?0x41c80000:0;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+directory),word(resource->bytes+directory+4),
                start,alternate?3:10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!s->substate67_phase)put(p+0x16d0,word(p+0x16d0)&~0x20000000u);
        ++p[0x2f6];
        s->substate67_stage=STEP_CLIP;
    }
    if(s->substate67_stage==STEP_CLIP){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(s->substate67_phase>=2&&ended)p[0x2f6]=0;
        s->substate67_stage=ROOT_ROTATION;
    }
    if(s->substate67_stage==ROOT_ROTATION){
        if(gh_player_root_rotation_0014f9f0(&entry->object.view,entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ROOT_TRANSLATION;
    }
    if(s->substate67_stage==ROOT_TRANSLATION){
        if(gh_player_root_translation_0014f928(&entry->object.view,entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH){
        if(s->substate67_phase<2){
            if(number(word(p+0x16c0))>0){
                const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
                if(status)return status;
            }
            if(word(p+0x16d0)&0x20000000u)p[0x2f6]=2;
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 22D618 and 22D784 apply the flank's saved steering and displacement. */
static gh_actor_motion_status pincer_flank_step(gh_enemy202_move *s,uint8_t *p,
    gh_title_player_view *actor)
{
    float origin[3],next[3];
    const float turn=number(word(p+0x600)),rate=number(word(p+0x5a8));
    const float yaw=number(word(p+0x104));
    fenv_t env;
    if(!position(actor,origin)||!isfinite(turn)||!isfinite(rate)||!isfinite(yaw)||
       !set_round(&env,FE_TOWARDZERO))
        return stop(s,0x22d628,GH_ACTOR_MOTION_UNSUPPORTED);
    const float step=mul(mul(turn,number(0x3e99999au)),rate);
    const float remaining=sub(turn,step),next_yaw=add(yaw,step);
    for(unsigned i=0;i<3;++i)next[i]=add(origin[i],mul(number(word(p+0x590+4*i)),rate));
    if(fesetenv(&env)||!isfinite(remaining)||!isfinite(next_yaw)||
       !isfinite(next[0])||!isfinite(next[1])||!isfinite(next[2]))
        return stop(s,0x22d654,GH_ACTOR_MOTION_CALLEE);
    put(p+0x600,bits(remaining));put(p+0x104,bits(next_yaw));
    memcpy(actor->alias_f0,next,sizeof(next));
    return GH_ACTOR_MOTION_OK;
}

/* 22C3F8 and 22CBC8 share the approach and wait phases of the paired attack. */
static gh_actor_motion_status advance_boss_pincer(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=190, CUE, TURN, SAMPLE, ROTATE, TRANSLATE, HOLD_TIMERS, CANCEL, CHOOSE, COLLISION,
           ATTACK_BIND, ATTACK_OFFSET_START, ATTACK_OFFSET_STEP, ATTACK_SAMPLE,
           ATTACK_CHOOSE, ATTACK_ROTATE, ATTACK_TRANSLATE, ATTACK_SIGNAL,
           IMPACT_ALIGN, IMPACT_GIVE, IMPACT_PEER, CHARGE_RATE, CHARGE_UPDATE, CHARGE_EFFECT,
           RECOVERY_HEADING, RECOVERY_TARGET, RECOVERY_STEP, FLANK_ADVANCE, FLANK_WALL };
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=&enemy->entry;
    const int flank=s->pending_ai_pc==0x22cbc8;
    if(!r103_arena_boss(entry))
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_game_init_state *init=entry->b.init;
    const unsigned stamp=entry->request.entry_number;
    const gh_game_title_player *peer_owner=init->enemy_r103_boss[stamp^1u];
    const gh_title_player_view *peer=peer_owner?&peer_owner->view:NULL;
    gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    if(!s->substate67_stage){
        put(p+0x16d4,word(p+0x16d4)|4u);
        if(flank){
            /* 262A10 checks whether any of the four Give objects hit Gene. */
            for(unsigned i=1;i<5;++i){
                const gh_hitarea_object *give=&enemy->hitareas.units[i];
                const gh_title_player_view *hit=NULL;
                if(!enemy->hitareas.created[i]||
                   (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                    return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
                if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                    p[0x1864]=1;
                    break;
                }
            }
        }
        if(p[0x2f6]==11&&init->enemies[0x5a2])++p[0x2f6];
        const unsigned phase=p[0x2f6];
        if(phase>(unsigned)(flank?17:13))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_phase=phase;
        if(phase==12)s->substate67_stage=RECOVERY_HEADING;
        else if(phase==13)s->substate67_stage=flank?RECOVERY_STEP:ATTACK_SAMPLE;
        else if(phase==14||phase==16)s->substate67_stage=ATTACK_BIND;
        else if(phase==15||phase==17)s->substate67_stage=ATTACK_SAMPLE;
        else if(phase==6||phase==8||phase==10){
            if(phase==6&&!flank)init->enemies[0x5a4]|=(uint8_t)(1u<<stamp);
            s->substate67_stage=ATTACK_BIND;
        }else if(phase==11){
            s->substate67_stage=CHARGE_RATE;
        }else if(phase==7||phase==9){
            s->substate67_stage=phase==7&&flank?ATTACK_OFFSET_STEP:ATTACK_SAMPLE;
        }else if(phase==0||phase==2){
            if(!phase)p[0x1864]=0;
            s->substate67_stage=BIND;
        }else{
            if(phase==4){
                const unsigned rank=heat_category(s);
                if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x600,rank==5?0x41800000u:0x42340000u);
                ++p[0x2f6];
            }
            s->substate67_stage=TURN;
        }
    }
    const int impact=s->substate67_phase>=8;
    const int recovery=s->substate67_phase>=12;
    const int charging=s->substate67_phase>=10&&!recovery;
    const int ending=s->substate67_phase>=16;
    const int flank_advance=s->substate67_phase>=14&&!ending;
    if(s->substate67_stage==RECOVERY_HEADING){
        const float shared_yaw=number(word(init->enemies+0x59c));
        float yaw=shared_yaw;
        if(!isfinite(yaw))return stop(s,flank?0x22d4b0:0x22cab4,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!flank){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22cab4,GH_ACTOR_MOTION_CALLEE);
            const float reversed=add(shared_yaw,number(0x40490fdbu));
            if(fesetenv(&env)||gh_id_angle_reference_001f7d48(reversed,&yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        put(p+0x104,bits(yaw));
        s->substate67_stage=ATTACK_BIND;
    }
    if(s->substate67_stage==ATTACK_BIND){
        const size_t row=ending?0x1ae8:flank_advance?0x1ae0:
            (recovery?0x1ad0:charging?0x1ac0:impact?0x1ab0:0x1aa0)+(flank?8:0);
        const gh_object_view *resource=&entry->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(flank_advance)p[0x1864]=0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                /* 22D4E4 clears raw t1 for the phase-12 flank recovery. */
                0,ending||!impact?3:0,0,flank&&s->substate67_phase==12);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(ending||flank_advance){
            if(flank_advance)put(p+0x604,0x41c80000u);
            ++p[0x2f6];
            s->substate67_stage=ATTACK_SAMPLE;
        }else if(charging){
            put(p+0x604,0x3f800000u);
            if(flank)put(p+0x608,0x41f00000u);
            ++p[0x2f6];
            s->substate67_stage=CHARGE_RATE;
        }else if(flank)s->substate67_stage=recovery?RECOVERY_TARGET:impact?IMPACT_ALIGN:ATTACK_OFFSET_START;
        else{
            ++p[0x2f6];
            s->substate67_stage=ATTACK_SAMPLE;
        }
    }
    if(s->substate67_stage==RECOVERY_TARGET){
        /* 22D4EC steers the flank follow-up toward Gene, up to pi/4. */
        float origin[3],target[3],turn,heading,sine,cosine;
        const float yaw=number(word(p+0x104));
        if(!position(actor,origin)||!position(s->player,target)||
           gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,yaw,
                number(0x3f490fdbu),&turn,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22d51c,GH_ACTOR_MOTION_CALLEE);
        const float total=add(yaw,turn);
        if(fesetenv(&env)||gh_id_angle_reference_001f7d48(total,&heading)||
           gh_sdk_rotation_sincos_reference_0030a5d0(heading,&sine,&cosine,
                GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned rank=heat_category(s);
        if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
        const float distance=rank==5?2.0f:1.0f;
        const float x=mul(distance,sine),z=mul(distance,cosine);
        if(fesetenv(&env)||!isfinite(x)||!isfinite(z))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
        put(p+0x600,bits(turn));
        put(p+0x590,bits(x));put(p+0x594,0);put(p+0x598,bits(z));
        ++p[0x2f6];
        s->substate67_stage=RECOVERY_STEP;
    }
    if(s->substate67_stage==RECOVERY_STEP){
        if(half(p+0x3ac)&0x10u){
            const gh_actor_motion_status status=pincer_flank_step(s,p,actor);
            if(status)return status;
        }
        s->substate67_stage=ATTACK_SAMPLE;
    }
    if(s->substate67_stage==CHARGE_RATE){
        if(!peer||peer->size<0x5ac)
            return stop(s,0x158288,GH_ACTOR_MOTION_UNSUPPORTED);
        const float own_rate=number(word(p+0x5a8)),peer_rate=number(word(peer->bytes+0x5a8));
        const float current=number(word(p+0x604));
        fenv_t env;
        if(!isfinite(own_rate)||!isfinite(peer_rate)||!isfinite(current)||
           !set_round(&env,FE_TOWARDZERO))return stop(s,0x158288,GH_ACTOR_MOTION_UNSUPPORTED);
        const float next=add(current,mul(own_rate,number(0x3ca3d70au)));
        const float factor=next>2.0f?2.0f:next;
        const float speed=mul(peer_rate,factor);
        if(fesetenv(&env)||!isfinite(speed))return stop(s,0x158288,GH_ACTOR_MOTION_CALLEE);
        put(p+0x604,bits(factor));
        put(p+0x444,bits((half(p+0x434)&4u)?-speed:speed));
        s->substate67_stage=ATTACK_SAMPLE;
    }
    if(s->substate67_stage==IMPACT_ALIGN){
        /* The flank's 22D21C bind uses the peer's origin and a zero offset. */
        if(peer){
            float origin[3],previous[3],yaw;
            if(!position(peer,origin)||!position(actor,previous)||
               gh_id_angle_reference_001f7d48(number(word(p+0x104)),&yaw))
                return stop(s,0x22d24c,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(actor->alias_f0,origin,sizeof(origin));
            put(p+0x104,bits(yaw));
        }
        ++p[0x2f6];
        s->substate67_stage=ATTACK_SAMPLE;
    }
    if(s->substate67_stage==ATTACK_OFFSET_START){
        /* 22CFA4 stores the horizontal displacement to an authored slot
         * in the front actor's space. 22D0DC consumes a fraction per tick. */
        float displacement[3]={0};
        if(peer){
            float from[3],to[3],sine,cosine,yaw;
            if(!position(actor,from)||!position(peer,to)||peer->size<0x108)
                return stop(s,0x22cfe4,GH_ACTOR_MOTION_BOUNDS);
            if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(peer->bytes+0x104)),
                &sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
                return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(number(word(p+0x104)),&yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22d020,GH_ACTOR_MOTION_CALLEE);
            const float x=mul(number(word(p+0x110)),number(0x3db8bac7u));
            const float z=mul(number(word(p+0x118)),number(0x3fe9ff2eu));
            displacement[0]=sub(add(to[0],add(mul(x,cosine),mul(z,sine))),from[0]);
            displacement[2]=sub(add(to[2],sub(mul(z,cosine),mul(x,sine))),from[2]);
            if(fesetenv(&env)||!isfinite(displacement[0])||!isfinite(displacement[2]))
                return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(yaw));
        }
        memcpy(p+0x590,displacement,sizeof(displacement));
        ++p[0x2f6];
        s->substate67_stage=ATTACK_OFFSET_STEP;
    }
    if(s->substate67_stage==ATTACK_OFFSET_STEP){
        float from[3],displacement[3],next[3];
        const float rate=number(word(p+0x5a8));
        fenv_t env;
        if(!position(actor,from)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x22d0dc,GH_ACTOR_MOTION_UNSUPPORTED);
        int valid=1;
        for(unsigned i=0;i<3;++i){
            const float remaining=number(word(p+0x590+4*i));
            const float step=mul(mul(remaining,number(0x3dcccccdu)),rate);
            next[i]=add(from[i],step);
            displacement[i]=sub(remaining,step);
            valid=valid&&isfinite(next[i])&&isfinite(displacement[i]);
        }
        if(fesetenv(&env)||!valid)return stop(s,0x22d0dc,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(actor->alias_f0,next,sizeof(next));
        memcpy(p+0x590,displacement,sizeof(displacement));
        s->substate67_stage=ATTACK_SAMPLE;
    }
    if(s->substate67_stage==ATTACK_SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended&&impact&&!charging&&(!recovery||(flank&&!flank_advance&&!ending)))++p[0x2f6];
        s->substate67_stage=ended&&(!impact||(recovery&&!flank)||ending)?ATTACK_CHOOSE:ATTACK_ROTATE;
    }
    if(s->substate67_stage==ATTACK_CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ATTACK_ROTATE;
    }
    if(s->substate67_stage==ATTACK_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ATTACK_TRANSLATE;
    }
    if(s->substate67_stage==ATTACK_TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ending?COLLISION:flank_advance?FLANK_ADVANCE:
            charging?CHARGE_UPDATE:impact?IMPACT_GIVE:ATTACK_SIGNAL;
    }
    if(s->substate67_stage==FLANK_ADVANCE){
        const float timer=number(word(p+0x604)),rate=number(word(p+0x5a8));
        fenv_t env;
        if(!isfinite(timer)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x22d7f8,GH_ACTOR_MOTION_UNSUPPORTED);
        const float remaining=sub(timer,rate);
        if(fesetenv(&env)||!isfinite(remaining))return stop(s,0x22d804,GH_ACTOR_MOTION_CALLEE);
        const gh_actor_motion_status status=pincer_flank_step(s,p,actor);
        if(status)return status;
        put(p+0x604,bits(remaining));
        if(remaining<=0||p[0x1864])p[0x2f6]=16;
        s->substate67_stage=IMPACT_GIVE;
    }
    if(s->substate67_stage==CHARGE_UPDATE){
        if(flank){
            const float budget=number(word(p+0x608));
            const float rate=number(word(p+0x5a8));
            if(!isfinite(budget)||!isfinite(rate))return stop(s,0x22d424,GH_ACTOR_MOTION_UNSUPPORTED);
            if(budget>0){
                fenv_t env;
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22d424,GH_ACTOR_MOTION_CALLEE);
                const float remaining=sub(budget,rate);
                if(fesetenv(&env)||!isfinite(remaining))return stop(s,0x22d424,GH_ACTOR_MOTION_CALLEE);
                put(p+0x608,bits(remaining));
                s->substate67_stage=remaining<=0?CHARGE_EFFECT:IMPACT_GIVE;
            }else s->substate67_stage=IMPACT_GIVE;
        }else{
            if(number(word(p+0x604))>=2.0f){
                float self[3],player[3],reverse,angle;
                const float yaw=number(word(p+0x104));
                fenv_t env;
                if(!position(actor,self)||!position(s->player,player)||!isfinite(yaw)||
                   !set_round(&env,FE_TOWARDZERO))return stop(s,0x22c9c0,GH_ACTOR_MOTION_UNSUPPORTED);
                reverse=add(yaw,number(0x40490fdbu));
                if(fesetenv(&env)||gh_id_angle_reference_001f7d48(reverse,&reverse))
                    return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
                if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,self,player,reverse,
                    number(0x40490fdbu),&angle,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if((draw&1u)&&angle>number(0xbf490fdbu)&&angle<number(0xbe860a92u)){
                    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22ca54,GH_ACTOR_MOTION_CALLEE);
                    const float turn=add(reverse,angle);
                    if(fesetenv(&env)||gh_id_angle_reference_001f7d48(turn,&reverse))
                        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
                    init->enemies[0x5a5]|=1u;
                    put(init->enemies+0x59c,bits(reverse));
                }
            }
            s->substate67_stage=IMPACT_GIVE;
        }
    }
    if(s->substate67_stage==CHARGE_EFFECT){
        gh_effect_create_call *call=&s->death_effect_create;
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=&entry->initialize.model.model;
        if(!call->active||call->complete){
            const gh_effect_create_request request={.bank=0x58,.index=0x28,.actor=actor,.mode=0,.selector=-1};
            const int scaled=(half(p+0x434)&2u)!=0;
            put_half(p+0x570,0);
            put(p+0x574,0);
            gh_effect_status status=gh_effect_create_actor_sequence_0014fb48(call,&request,
                scaled?word(p+0x114):0x3f800000u);
            if(status)return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
        if(status||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
            status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
        s->substate67_stage=IMPACT_GIVE;
    }
    if(s->substate67_stage==IMPACT_GIVE){
        if(half(p+0x3ac)&1u){
            /* 22D338 uses power30 for the opening flank. 22D464 uses 40
             * once the charge begins, as do the original recovery rows. */
            const unsigned power=flank&&!charging&&!recovery?30:40;
            stamp19_attack_parameters(p,power,0,flank?0x3e:0x3f);
            const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
            if(flank&&recovery&&p[0x1864])p[0x2f6]=16;
        }else if(flank&&recovery&&!flank_advance)p[0x1864]=0;
        s->substate67_stage=flank_advance?FLANK_WALL:recovery?COLLISION:IMPACT_PEER;
    }
    if(s->substate67_stage==FLANK_WALL){
        int blocked;
        gh_actor_motion_status checked=enemy_wall_00275888(s,p,2.5f,&blocked);
        if(checked)return checked;
        if(blocked)p[0x2f6]=16;
        s->substate67_stage=COLLISION;
    }
    if(s->substate67_stage==IMPACT_PEER){
        if(flank)p[0x617]=1;
        const unsigned peer_state=flank?0x3b00:0x3c00;
        const int matched=peer&&peer->size>=0x2f6&&half(peer->bytes+0x2f4)==peer_state;
        if(!matched)enemy_decision(p,1,flank?3:0x11,flank?1:0);
        s->substate67_stage=matched||flank?COLLISION:5;
    }
    if(s->substate67_stage==ATTACK_SIGNAL){
        if(init->enemies[0x5a1]){
            if(flank)p[0x617]=1;
            ++p[0x2f6];
        }else if(flank&&(half(p+0x3ac)&1u))init->enemies[0x5a4]|=(uint8_t)(1u<<stamp);
        s->substate67_stage=COLLISION;
    }
    if(s->substate67_stage==BIND){
        const int approach=p[0x2f6]==0;
        const size_t row=approach?0x10c0:0x1a98;
        /* The flank wait passes the motion itself as the optional SEQ candidate. */
        const size_t sequence=approach?0x10c8:row+4;
        const gh_object_view *resource=&entry->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint32_t offset=word(resource->bytes+row);
            const uint32_t seq=!approach&&flank?offset:word(resource->bytes+sequence);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,offset,seq,0,10,0,0);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(approach)s->substate67_stage=CUE;
        else{
            /* 293718 ORs actor identity, independent of the front/flank role. */
            init->enemies[0x5a3]|=(uint8_t)(1u<<stamp);
            put(p+0x600,0x42b40000u);
            ++p[0x2f6];
            s->substate67_stage=TURN;
        }
    }
    if(s->substate67_stage==CUE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint16_t program=(uint16_t)(word(p+0x424)+10u);
        gh_motion_sound_request request={.model=motion->b.model,.actor=actor,.bank=1};
        memcpy(&request.program,&program,sizeof(program));
        uint32_t handle=0;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        put(p+0x600,0x43160000u);
        ++p[0x2f6];
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const int approach=p[0x2f6]==1;
        if(approach||peer){
            float from[3],to[3];
            if(!position(actor,from)||(!approach&&!position(peer,to)))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_BOUNDS);
            if(approach)memcpy(to,p+0x580,sizeof(to));
            const gh_actor_motion_status status=turn_pi16_002a7498(s,p,from,to);
            if(status)return status;
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=HOLD_TIMERS;
    }
    if(s->substate67_stage==HOLD_TIMERS){
        const unsigned phase=p[0x2f6];
        if(!peer&&phase==5)s->substate67_stage=CANCEL;
        else{
            const float remaining=number(word(p+0x600)),rate=number(word(p+0x5a8));
            float self[3];
            fenv_t env;
            if(!position(actor,self)||!isfinite(remaining)||!isfinite(rate)||
               !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float dx=sub(number(word(p+0x580)),self[0]),dz=sub(number(word(p+0x588)),self[2]);
            const float distance=add(mul(dx,dx),mul(dz,dz)),next=sub(remaining,rate);
            if(fesetenv(&env)||!isfinite(next)||(phase==1&&!isfinite(distance)))
                return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x600,bits(next));
            if(phase==1&&distance<1.0f)++p[0x2f6];
            if(!peer||(phase!=5&&next<=0.0f))s->substate67_stage=CANCEL;
            else{
                if((phase==3&&init->enemies[0x5a0])||(phase==5&&next<=0.0f))++p[0x2f6];
                s->substate67_stage=COLLISION;
            }
        }
    }
    if(s->substate67_stage==CANCEL){
        init->enemies[0x5a0]=0;
        init->enemies[0x5a3]=0;
        s->substate67_stage=CHOOSE;
    }
    if(s->substate67_stage==CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=COLLISION;
    }
    if(s->substate67_stage==COLLISION){
        if((half(p+0x3ac)&0x20u)&&
           gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
