/* 436550 selects four MD2 motions for 216760. The opening MT draw
 * precedes C1. Preserve it and the issued row across a paused bind. */
static gh_actor_motion_status advance_escort_00216760(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=210, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, CLOSE, GIVE };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    const gh_title_player_view *actor=&runtime->entry->object.view;
    const gh_boot_work *work=runtime->entry->b.work;
    uint32_t pc=0;
    const int native_0d = gh_r700_em24_0c_owner(&motion->b) && s->enemy &&
                          runtime->entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
                          runtime->entry == motion->b.model->enemy_entry &&
                          runtime->entry->object.view.bytes == p;
    const uint16_t call_flags = native_0d ? (uint16_t)(2u * p[0x17c3]) : 0;
    if ((!em05_locomotion_owner(s, p) && !native_0d) || !s->player || !s->player->bytes ||
        s->player->size < 0x108 || !runtime->bindings->canonical_rate || actor->size < 0x1898)
      return stop(s, 0x216760, GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        const unsigned phase=p[0x2f6];
        if(half(p+0x2f4)!=0xd00||p[0x2f7]||phase>7)
            return stop(s,0x216760,GH_ACTOR_MOTION_UNSUPPORTED);
        if(phase){
            const size_t row=phase<=2?0x1644:phase<=4?0x164c:phase<=6?0x1658:0x15c4;
            const int previous=bound_recovery_row(s,row)||
                (row==0x164c&&bound_attack_pair(s,(const uint16_t[]){0x164c},1))||
                (phase==6&&bound_attack_pair(s,(const uint16_t[]){0x164c},1));
            if(!completed_registered_motion_call(s,0,3,call_flags)||!previous)
                return stop(s,0x216760,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_phase=(uint8_t)(phase|1u);
        if(!(phase&1u)){
            if(!phase){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&runtime->entry->b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x17d0,draw%5u);
            }
            s->substate67_stage=BIND;
        }else s->substate67_stage=phase<4?TURN:SAMPLE;
    }
    const unsigned clip=s->substate67_phase;
    if(s->substate67_stage==BIND){
        const gh_object_view *r=&runtime->entry->resource;
        const size_t row=clip==1?0x1644:clip==3?0x164c:clip==5?0x1658:0x15c4;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const unsigned heat=clip==3?heat_category(s):1;
            const size_t seq=row+(heat==5?8:4);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!r->bytes||!r->file_extent_known||r->file_extent>r->size||r->file_extent<seq+4||
               motion->b.resource!=r->bytes)return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            if(clip==5){
                stamp19_attack_parameters(p,5,0,0x3d);
                for(unsigned off=0x187c;off<=0x1890;off+=0x14){
                    put(p+off,0);put_half(p+off+4,0xf0);
                }
            }
            gh_actor_motion_status rc=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(r->bytes+row),word(r->bytes+seq),0,3,call_flags,1);
            if(rc)return stop(s,call->frontier?call->frontier:0x2a8578,rc);
        }
        gh_actor_motion_status rc=gh_actor_motion_call_step_002a8578(call);
        if(rc)return stop(s,call->frontier?call->frontier:0x2a8578,rc);
        if(clip==3)put(p+0x600,bits(3.0f));
        p[0x2f6]=(uint8_t)clip;
        s->substate67_stage=clip<4?TURN:SAMPLE;
    }
    if(s->substate67_stage==TURN){
        const float left=number(word(p+0x600));
        if(clip==1||left>0){
            float from[3],to[3],delta,yaw=number(word(p+0x104));
            const float speed=number(word(p+0x5a8)),rate=number(word((const uint8_t *)work+0x55c));
            fenv_t env;
            if(!position(actor,from)||!position(s->player,to)||!isfinite(speed)||!isfinite(rate)||
               !set_round(&env,FE_TOWARDZERO))return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(speed,number(0x3ec90fdb)),rate);
            const float next=clip==3?sub(left,speed):0.0f;
            const gh_player_target_status rc=gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,to,yaw,cap,&delta,&pc);
            if(!rc)yaw=add(yaw,delta);
            if(fesetenv(&env)||rc||gh_id_angle_reference_001f7d48(yaw,&yaw))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(yaw));
            if(clip==3)put(p+0x600,bits(next));
        }
        if(clip==3)put_half(p+0x434,half(p+0x434)|8u);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        const gh_actor_motion_status rc=gh_actor_motion_step_00157c18(motion,*runtime->bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(rc)return stop(s,pc?pc:0x157c18,rc);
        if(clip==1&&ended)p[0x2f6]=2;
        if((clip==3&&ended)||(clip==5&&(ended||(half(p+0x3ac)&0x10u))))p[0x2f6]=6;
        s->substate67_stage=clip==7&&ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        const gh_actor_motion_status rc=choose_after_substate_002705d8(s,p);
        if(rc)return rc;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=clip==3&&(half(p+0x3ac)&0x10u)?CLOSE:GIVE;
    }
    if(s->substate67_stage==CLOSE){
        /* 216998 uses the player's facing, then compares squared XZ distance. */
        float from[3],to[3],angle;
        if(!position(s->player,from)||!position(actor,to)||
           gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,to,number(word(s->player->bytes+0x104)),
               number(0x40490fdb),&angle,&pc))return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(ordered_abs(angle)<number(0x3f060a92)){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
            const float d2=distance_xz(from,to);
            if(fesetenv(&env)||!isfinite(d2))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
            if(d2<1.0f)p[0x2f6]=4;
        }
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        const gh_actor_motion_status rc=gh_enemy_attack_area_00260b30(s);
        if(rc)return rc;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
