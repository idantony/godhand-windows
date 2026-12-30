/* 2161E8 and 2164AC use the old position for both ray endpoints,
 * except for the end height. Keep the velocity and position unchanged
 * until the ray succeeds so retrying cannot integrate the jump twice. */
static gh_actor_motion_status escort_vertical_002161e8(gh_enemy202_move *s,uint8_t *p,unsigned clip)
{
    gh_title_player_view *actor=&s->runtime.entry->object.view;
    float hit_point[4],xyz[3];
    const float dt=number(word(p+0x5a8)),speed=number(word(p+0x5c4));
    fenv_t env;
    if(!position(actor,xyz)||!isfinite(dt)||!isfinite(speed)||!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x2161e8,GH_ACTOR_MOTION_UNSUPPORTED);
    float y=add(xyz[1],mul(speed,dt)),next=sub(speed,mul(dt,number(0x3be56042)));
    const int down=next<=0;
    gh_scene_ray_request ray={.hit_position=hit_point,.segmented=1,.mask=down?2u:7u};
    memcpy(ray.from,xyz,12);memcpy(ray.to,xyz,12);
    ray.from[3]=ray.to[3]=1;
    if(down)ray.from[1]=add(xyz[1],0.5f);
    ray.to[1]=add(y,down?-10.0f:10.0f);
    if(fesetenv(&env)||!isfinite(y)||!isfinite(next))return stop(s,0x2161e8,GH_ACTOR_MOTION_UNSUPPORTED);
    int hit;uint32_t pc=0;
    if(!s->enemy->b.actors||gh_scene_ray_query_00131e10(s->enemy->b.actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    unsigned phase=down&&clip==3?6:clip;
    if(hit){
        if(!isfinite(hit_point[1])||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(down){
            if(y<=add(hit_point[1],number(0x3c23d70a))){y=hit_point[1];phase=4;}
        }else{
            const float ceiling=sub(hit_point[1],1.5f);
            if(ceiling<y){y=ceiling;next=0;}
        }
        if(fesetenv(&env))return stop(s,0x131e10,GH_ACTOR_MOTION_CALLEE);
    }
    put(actor->alias_f0+4,bits(y));put(p+0x5c4,bits(next));
    p[0x2f6]=(uint8_t)phase;
    return GH_ACTOR_MOTION_OK;
}

/* 436530 selects four unarmed MD2 clips. Phase 3 switches to 6
 * at the apex unless it already grounded. Phase 7 only integrates
 * during authored 0x10 intervals, and aims at the stored target. */
static gh_actor_motion_status advance_escort_00216078(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=220, VERTICAL, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, MARKS };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    const gh_title_player_view *actor=&runtime->entry->object.view;
    const gh_boot_work *work=runtime->entry->b.work;
    uint32_t pc=0;
    const int native_0c = gh_r700_em24_0c_owner(&motion->b) &&
                          runtime->entry == motion->b.model->enemy_entry &&
                          runtime->entry->object.view.bytes == p;
    const uint16_t call_flags = native_0c ? (uint16_t)(2u * p[0x17c3]) : 0;
    if ((!r202_escort_owner(s, p) && !native_0c) || !s->player || !runtime->bindings->canonical_rate)
      return stop(s, 0x216078, GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        const unsigned phase=p[0x2f6];
        if(half(p+0x2f4)!=0xc00||phase>7||p[0x2f7])return stop(s,0x216078,GH_ACTOR_MOTION_UNSUPPORTED);
        if(phase){
            const int prev=phase<=2?bound_recovery_row(s,0x161c):phase==3||phase==6?bound_recovery_row(s,0x1624):
                phase==4?(bound_recovery_row(s,0x1624)||bound_recovery_row(s,0x1634)):
                bound_recovery_row(s,phase==5?0x162c:0x1634);
            if(!prev||!completed_registered_motion_call(s,0,3,call_flags))
                return stop(s,0x216078,GH_ACTOR_MOTION_UNSUPPORTED);
        }else{
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&runtime->entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x17d0,draw%5u);
        }
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_phase=(uint8_t)(phase|1u);
        s->substate67_stage=phase&1u?VERTICAL:BIND;
    }
    const unsigned clip=s->substate67_phase;
    if(s->substate67_stage==BIND){
        const gh_object_view *r=&runtime->entry->resource;
        const size_t row=0x161cu+4u*(clip-1u);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(!r->bytes||r->file_extent<row+8||r->file_extent>r->size||motion->b.resource!=r->bytes)
                return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            if(clip==7){put(p+0x5f8,1);put(p+0x5fc,1);}
            gh_actor_motion_status rc=gh_actor_motion_call_open_parameters_002a8578(call,motion,&motion->b,
                word(r->bytes+row),word(r->bytes+row+4),0,3,call_flags,1);
            if(rc)return stop(s,call->frontier?call->frontier:0x2a8578,rc);
        }
        gh_actor_motion_status rc=gh_actor_motion_call_step_002a8578(call);
        if(rc)return stop(s,call->frontier?call->frontier:0x2a8578,rc);
        if(clip==1){put(p+0x5f8,0);put(p+0x5fc,0);}
        if(clip==3){put(p+0x5c0,0);put(p+0x5c4,0x3de56042);put(p+0x5c8,0);}
        p[0x2f6]=(uint8_t)clip;
        s->substate67_stage=VERTICAL;
    }
    if(s->substate67_stage==VERTICAL){
        if(clip==3||(clip==7&&(half(p+0x3ac)&0x10))){
            gh_actor_motion_status rc=escort_vertical_002161e8(s,p,clip);
            if(rc)return rc;
        }
        if(clip==3||clip==7)put(p+0x16d0,word(p+0x16d0)|0x10000u);
        s->substate67_stage=clip==5?SAMPLE:TURN;
    }
    if(s->substate67_stage==TURN){
        float from[3],to[3];
        if(!position(actor,from))return stop(s,0x2a7498,GH_ACTOR_MOTION_BOUNDS);
        if(clip==7)memcpy(to,p+0x16a0,12);
        else if(!position(s->player,to))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        const gh_actor_motion_status rc=turn_limited_002a7498(s,p,from,to,clip==1?0x3dc90fdbu:0x3e490fdbu);
        if(rc)return rc;
        if(clip!=1)put_half(p+0x434,half(p+0x434)|8u);
        s->substate67_stage=SAMPLE;
    }
    if (clip == 5) {
      /* 216410 ->216420 follows only the settled162C/1630 clip.
         * Other clips still integrate vertical motion and fire daggers. */
      if ((s->substate67_stage == SAMPLE || s->substate67_stage == CHOOSE) &&
          (word(p + 0x2f4) != 0x50c00 || !completed_registered_motion_call(s, 0, 3, call_flags) ||
           !bound_recovery_row(s, 0x162c)))
        return stop(s, 0x216078, GH_ACTOR_MOTION_UNSUPPORTED);
      const gh_actor_motion_status rc = step_then_choose_002705d8(
          s, p, runtime->bindings->canonical_rate, SAMPLE, CHOOSE, ROTATE, ROTATE, RETURN_ENDED);
      if (rc)
        return rc;
    } else {
      if (s->substate67_stage == CHOOSE)
        return stop(s, 0x216420, GH_ACTOR_MOTION_UNSUPPORTED);
      if (s->substate67_stage == SAMPLE) {
        int ended;
        const gh_actor_motion_status rc = gh_actor_motion_step_00157c18(
            motion, *runtime->bindings->canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
        if (rc)
          return stop(s, pc ? pc : 0x157c18, rc);
        if (clip == 1 && ended)
          p[0x2f6] = 2;
        s->substate67_stage = ROTATE;
      }
    }
    if (gh_player_root_step(actor, work, &s->substate67_stage, ROTATE, TRANSLATE, MARKS, &pc))
      return stop(s, pc, GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->substate67_stage==MARKS){
        for(unsigned i=0;i<2;i++){
            uint8_t *latch=p+0x5f8+4*i;
            if(!(half(p+0x3ac)&(1u<<i))){put(latch,1);continue;}
            if(!s->projectile_factory&&word(latch))return stop(s,0x26aa30,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_om_r202_dagger_call *shot=&s->dagger[i];
            if(word(latch)){
                put(latch,0);
                *shot=(gh_om_r202_dagger_call){.part=i?16u:10u};
            }else if(!shot->part||shot->complete)continue;
            if(!s->projectile_factory)return stop(s,0x26aa30,GH_ACTOR_MOTION_UNSUPPORTED);
            if(runtime->entry->reaction_move)return stop(s,0x26b240,GH_ACTOR_MOTION_BUSY);
            runtime->entry->reaction_move=s;
            gh_actor_motion_status rc=gh_om_r202_escort_dagger_0026aa30(shot,s->projectile_factory,
                runtime->entry,s->player,i?16:10,motion->b.sound,motion->b.sound_context,&pc);
            runtime->entry->reaction_move=NULL;
            if(rc)return stop(s,pc?pc:0x26aa30,rc);
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
