/* 2289B8 uses two clips. The second is conditional on a miss, an
 * authored 10 marker, Heat >= 2 and the low bit of a single MT draw.
 * Both hits share the contact latch. Each has its own shape and blend. */
static gh_actor_motion_status advance_escort_002289b8(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=230, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, FOLLOW, GIVE };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    const gh_title_player_view *actor=&runtime->entry->object.view;
    const gh_boot_work *work=runtime->entry->b.work;
    uint32_t pc=0;
    if((!r202_escort_owner(s,p)&&!r203_em08_shared_owner(s,p))||!s->player||!runtime->hitareas||!runtime->bindings->canonical_rate)
        return stop(s,0x2289b8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        const unsigned phase=p[0x2f6];
        if(half(p+0x2f4)!=0x2b00||phase>3||p[0x2f7])
            return stop(s,0x2289b8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(phase&&!escort_combo_clip(s,p,phase==3))
            return stop(s,0x2289b8,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        gh_actor_motion_status rc=enemy_attack_record_contact_00262a10(s,p);
        if(rc)return rc;
        s->substate67_phase=(uint8_t)(phase|1u);
        s->substate67_stage=(phase&1u)?TURN:BIND;
    }
    const int second=s->substate67_phase==3;
    if(s->substate67_stage==BIND){
        const gh_object_view *r=&runtime->entry->resource;
        const size_t row=second?0x1604:0x15f8;
        const unsigned heat=heat_category(s);
        if(!heat||heat>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(!r->bytes||!r->file_extent_known||r->file_extent<row+12||r->file_extent>r->size||
               motion->b.resource!=r->bytes)return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            p[0x1864]=0;
            stamp19_attack_parameters(p,20,second?3:0,0x37);
            gh_actor_motion_status rc=gh_actor_motion_call_open_parameters_002a8578(call,motion,&motion->b,
                word(r->bytes+row),word(r->bytes+row+(heat==5?8:4)),0,second?1:3,0,1);
            if(rc)return stop(s,call->frontier?call->frontier:0x2a8578,rc);
        }
        gh_actor_motion_status rc=gh_actor_motion_call_step_002a8578(call);
        if(rc)return stop(s,call->frontier?call->frontier:0x2a8578,rc);
        /* 438730/438750: truncate 15 or 5 scaled by .75, .8, .9, .9, 1. */
        static const uint8_t turns[2][5]={{11,12,13,13,15},{3,4,4,4,5}};
        put(p+0x5f0,turns[second][heat-1]);
        if(!second)put(p+0x5fc,0);
        p[0x2f6]=s->substate67_phase;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const unsigned left=word(p+0x5f0);
        if(left){
            float from[3],to[3];
            if(!position(actor,from)||!position(s->player,to))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
            const gh_actor_motion_status rc=turn_pi16_002a7498(s,p,from,to);
            if(rc)return rc;
            put(p+0x5f0,left-1);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        const gh_actor_motion_status rc=gh_actor_motion_step_00157c18(motion,*runtime->bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(rc)return stop(s,pc?pc:0x157c18,rc);
        s->substate67_stage=ended?CHOOSE:ROTATE;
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
        s->substate67_stage=FOLLOW;
    }
    if(s->substate67_stage==FOLLOW){
        if(!second&&(half(p+0x3ac)&0x10u)&&!p[0x1864]){
            const unsigned heat=heat_category(s);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(heat>=2){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&runtime->entry->b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&1u)++p[0x2f6];
            }
        }
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        if(!p[0x1864]){
            const gh_actor_motion_status rc=gh_enemy_attack_area_00260b30(s);
            if(rc)return rc;
        }
        if(half(p+0x3ac)&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
