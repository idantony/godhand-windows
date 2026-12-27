/* Both jump handlers sweep the translated root from the previous
 * position raised by half a unit. Only the landing phase differs. */
static gh_actor_motion_status jump_floor_contact(gh_enemy202_move *s, uint8_t *p, uint8_t phase)
{
  gh_enemy_actor *enemy = s->enemy;
  gh_title_player_view *actor = &enemy->entry.object.view;
  uint32_t pc = 0;
  if (!enemy->b.actors)
    return stop(s, 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
  float surface[4] = {0, 0, 0, 1};
  gh_scene_ray_request ray = {.mask = 2, .hit_position = surface, .segmented = 1};
  memcpy(ray.from, p + 0x490, 12);
  memcpy(ray.to, actor->alias_f0, 12);
  ray.from[3] = ray.to[3] = 1;
  ray.from[1] = add(ray.from[1], 0.5f);
  int hit = 0;
  if (gh_scene_ray_query_00131e10(enemy->b.actors, &ray, &hit, &pc))
    return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
  if (hit) {
    put(actor->alias_f0 + 4, bits(surface[1]));
    p[0x2f6] = phase;
  }
  return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status advance_jump_00240548_00240fa0(gh_enemy202_move *s,uint8_t *p)
{
    enum {BIND_FALL=60,GIVE,ADVECT,SAMPLE_FALL,ROTATE_FALL,TRANSLATE_FALL,GROUND,
          BIND_LAND,SAMPLE_LAND,DELAY,CHOOSE,ROTATE_LAND,TRANSLATE_LAND};
    gh_enemy_actor *enemy=s->enemy;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    const int arena_em0a=r103_arena_em0a(&enemy->entry);
    const int balcony=s->pending_ai_pc==0x240fa0;
    const int r301 = gh_r301_em0c_jump_resource(&motion->b) &&
        registered_stage6_owner(s,p) && half(p+0x2f4)==0x7500 &&
        p[0x2f6]<=3 && !p[0x2f7] && !p[0x17c3];
    const int r302=r302_reinforcement_jump_equipment(s,p)&&half(p+0x2f4)==0x7500&&
        p[0x2f6]<=3&&!p[0x2f7];
    if(balcony){
        const gh_enemy_entry *entry=&enemy->entry;
        if(!r103_balcony_actor(entry,p)||half(p+0x2f4)!=0x7600||p[0x2f7])
            return stop(s,0x240fa0,GH_ACTOR_MOTION_UNSUPPORTED);
    }else if(!r302&&!r301&&!r300_carrier_jump(s,p)&&!wall_jump75_owner(s,p)&&!r203_jump75_owner(s,p)&&!r202_jump75_owner(s,p)&&
        !r102_area11_obstacle(work,p)&&!r600_mount_passenger(enemy)&&!r102_mount_passenger(enemy)&&!r101_arena_airborne(enemy)&&
        !r103_arena_jumper(&enemy->entry)&&!arena_em0a&&!r103_arena_boss(&enemy->entry)&&!r604_jump75_owner(s,p))
        return stop(s,0x240548,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!actor->alias_f0||!enemy->b.canonical_rate)
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        static const unsigned phases[]={BIND_FALL,GIVE,BIND_LAND,SAMPLE_LAND};
        if(p[0x2f6]>3)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=phases[p[0x2f6]];
    }
    if(s->substate67_stage==BIND_FALL||s->substate67_stage==BIND_LAND){
        const int landed=s->substate67_stage==BIND_LAND;
        /* Original 240548 selects the EM0A obstacle-jump pair at 884/88C. */
        const unsigned dependency=word(p+0x564);
        /* 43C240 and 43C420 dispatch the two app12 entrants separately. */
        const unsigned em42=(work->room==0x607||gh_r600_reinforcement_binding(&motion->b))?em42_jump75_row(s,p):0;
        const unsigned deck=work->room==0x501?gh_r501_deck_jump_row(&motion->b):0;
        const size_t base = gh_r403_em06_resource(&motion->b, 0) ? gh_r403_em06_jump_base(&motion->b)
                            : r302 ? (enemy->entry.request.entry_number == 2 ? 0x110cu : 0x104u)
                            : r301 ? 0xd60u
                            : deck ? deck
                            : em42 ? em42
                            : work->room == 0x202 && dependency == 0x251 ? 0x1964u
                            : ((work->room == 0x203 && dependency == 0x208) || dependency == 0x205)
                                ? 0x15bcu
                            : (dependency == 0x21a || dependency == 0x21c || dependency == 0x24a) ? 0x110cu
                            : dependency == 0x20a                                                 ? 0x884u
                            : dependency == 0x20f                                                 ? 0xd60u
                                                                                                  : 0x104u;
        /* 241000 starts the authored drop directly. 241174 joins
         * the ordinary MD0 landing, without the 75 speed multiplier. */
        const size_t row=balcony&&!landed?0x434u:base+(landed?8u:0u);
        const gh_object_view *source=&enemy->entry.resource;
        if(!source->bytes||!source->file_extent_known||source->file_extent>source->size||source->file_extent<row+8)
            return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(landed)memmove(p+0x1660,actor->alias_f0,12);
            if(!balcony||landed){
                fenv_t env;
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_CALLEE);
                for(size_t i=0;i<3;++i)put(p+0x580+4*i,bits(sub(number(word(p+0x6d0+4*i)),
                    number(word(actor->alias_f0+4*i)))));
                if(fesetenv(&env))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_CALLEE);
                put(p+0x104,word(p+0x6e0));
            }
            const gh_actor_motion_status opened=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(source->bytes+row),word(source->bytes+row+4),0,3,p[0x17c3]?2:0,1);
            if(opened)return stop(s,call->frontier?call->frontier:0x2a8578,opened);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!balcony&&!landed)put(p+0x600,0x41f00000u);
        ++p[0x2f6];
        s->substate67_stage=landed?SAMPLE_LAND:GIVE;
    }
    if(s->substate67_stage==GIVE){
        put(p+0x16d0,word(p+0x16d0)|0x1000u);
        const gh_actor_motion_status status=body_give_00262750(s,p,2);
        if(status)return status;
        if(balcony)put(p+0x16d0,word(p+0x16d0)|0x30000u);
        s->substate67_stage=balcony?SAMPLE_FALL:ADVECT;
    }
    if(s->substate67_stage==ADVECT){
        const float rate=number(word(p+0x5a8));
        const float time=number(word(p+0x600));
        fenv_t env;
        if(!isfinite(rate)||!isfinite(time)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x240878,GH_ACTOR_MOTION_UNSUPPORTED);
        float position[3],remaining[3];
        for(size_t i=0;i<3;++i){
            const float residual=number(word(p+0x580+4*i));
            const float delta=mul(mul(residual,0.1f),rate);
            position[i]=add(number(word(actor->alias_f0+4*i)),delta);
            remaining[i]=sub(residual,delta);
        }
        const float next_time=sub(time,rate);
        if(fesetenv(&env)||!isfinite(position[0])||!isfinite(position[1])||!isfinite(position[2]))
            return stop(s,0x240878,GH_ACTOR_MOTION_UNSUPPORTED);
        if(time>0.0f){p[0x617]=1;put(p+0x600,bits(next_time));}
        put(p+0x16d0,word(p+0x16d0)|0x30000u);
        memcpy(actor->alias_f0,position,sizeof(position));
        memcpy(p+0x580,remaining,sizeof(remaining));
        s->substate67_stage=SAMPLE_FALL;
    }
    if(s->substate67_stage==SAMPLE_FALL||s->substate67_stage==SAMPLE_LAND){
        const int landed=s->substate67_stage==SAMPLE_LAND;
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(!landed&&ended)p[0x2f6]=2;
        s->substate67_stage=landed?(ended?DELAY:ROTATE_LAND):ROTATE_FALL;
    }
    if(s->substate67_stage==DELAY){
        fenv_t env;
        uint32_t draw;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x31d000,GH_ACTOR_MOTION_CALLEE);
        const gh_init_status result=gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw);
        float delay=0;
        if(!result){
            const volatile float number31=(float)(draw>>1);
            const float fraction=mul(number31,0x1p-31f);
            delay=add(mul(mul(fraction,5.0f),30.0f),150.0f);
        }
        if(fesetenv(&env)||result)return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16e4,bits(delay));
        s->substate67_stage=CHOOSE;
    }
    if(s->substate67_stage==CHOOSE){
        const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE_LAND;
    }
    if(s->substate67_stage==ROTATE_FALL||s->substate67_stage==ROTATE_LAND){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        ++s->substate67_stage;
    }
    if(s->substate67_stage==TRANSLATE_FALL||s->substate67_stage==TRANSLATE_LAND){
        const int landed=s->substate67_stage==TRANSLATE_LAND;
        if(gh_player_root_translation_scaled_0014f928(actor,work,landed&&!balcony?1.5f:1.0f,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=landed?5:GROUND;
    }
    if(s->substate67_stage==GROUND){
        if(half(p+0x3ac)&0x10u){
            gh_actor_motion_status status=jump_floor_contact(s,p,2);
            if(status)return status;
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}
