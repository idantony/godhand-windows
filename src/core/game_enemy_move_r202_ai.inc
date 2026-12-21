/* R202's original EM51 uses the shared EM50 idle/approach/turn tables.
 * Authenticate the registered MD1 owner independently of mutable AI state. */
static int r202_ai_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return s&&s->enemy&&s->runtime.entry==&s->enemy->entry&&
        s->runtime.motion==&s->enemy->motion.motion&&s->runtime.entry->object.view.bytes==p&&
        gh_actor_motion_r202_entry_owner(&s->runtime.motion->b)&&registered_motion(&s->runtime)&&
        p[0x17c3]<=1&&!word(p+0x6ec)&&!word(p+0x6f0)&&
        !s->enemy->timers.held&&!s->enemy->timers.room_weapon_factory&&
        !s->enemy->timers.room_weapon_handle&&!s->enemy->timers.room_weapon_stage;
}
static int r202_ai_choice_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!r202_ai_owner(s,p))return 0;
    const gh_actor_motion *m=s->runtime.motion;
    if(s->pending_ai_pc==0x235db8&&s->substate67_stage==239)
        return word(p+0x2f4)==0x54c00&&gh_actor_motion_bound_r202_hold(m,5);
    if(m->flags!=2u*p[0x17c3]||m->start_frame_bits)return 0;
    /* 24DA80 can ask for an attack while a standing hit is still active. */
    if(s->pending_ai_pc==0x24c3c8&&word(p+0x2f4)==0x10001&&m->blend_frames==2&&
       word(p+0x17b4)==3&&positive_hp(p)&&word(p+0x17ac)==half(p+0x54a)+3u&&
       completed_registered_motion_call(s,0,2,m->flags))
        return bound_recovery_row(s,0x9b0)||bound_recovery_row(s,0x9b8)||bound_recovery_row(s,0x9c0);
    if(s->pending_ai_pc==0x234d30&&(s->substate67_stage==174||s->substate67_stage==180))
        return gh_actor_motion_bound_r202_grab(m);
    if((s->pending_ai_pc==0x226450||s->pending_ai_pc==0x2266f0)&&
       (s->substate67_stage==233||s->substate67_stage==237))
        return gh_r202_em50_row(m,s->pending_ai_pc==0x226450?0x19b4:0x19ac);
    if(s->pending_ai_pc==0x2269f0&&s->substate67_stage==203)
        return half(p+0x2f4)==0x2300&&p[0x2f6]==1&&gh_actor_motion_bound_r202_ranged(m,p[0x2f7]);
    /* 214058 selects the same unarmed chase for both EM50 partners.
     * 214184 can change the decision before the next distance check. */
    if(s->pending_ai_pc==0x213ea8)
        return (s->substate67_stage==203||s->substate67_stage==207||s->substate67_stage==209)&&
            completed_registered_motion_call(s,0,10,m->flags)&&bound_recovery_row(s,0x1900);
    /* 435E9C -> 214A5C. Variant 2 draws a direction at entry. */
    if(s->pending_ai_pc==0x2147d0&&p[0x2f7]<=2&&completed_registered_motion_call(s,0,10,m->flags)){
        if(p[0x2f7]==2||(s->substate67_stage==109&&half(p+0x2f4)!=0x900))
            return bound_recovery_row(s,0x1914)||bound_recovery_row(s,0x191c);
        return bound_recovery_row(s,gh_enemy_sidestep_row(0x251,p[0x2f7]^p[0x17c3],0));
    }
    if(m->blend_frames==10&&completed_registered_motion_call(s,0,10,m->flags))
        return bound_recovery_row(s,0x18f0)||bound_recovery_row(s,0x18f8)||bound_recovery_row(s,0x1908)||
            bound_recovery_row(s,0x1934)||bound_recovery_row(s,0x193c)||bound_recovery_row(s,0x1944);
    /* 2146C4 passes t1=0, invoking the old SEQ release at 2A85B8. */
    return m->blend_frames==5&&gh_actor_motion_matches_enemy_call(s->runtime.entry,m,2,1,0)&&
        (bound_recovery_row(s,0x1924)||bound_recovery_row(s,0x192c));
}

/* Only the original locomotion callers may use2705D8. A second call
 * at215FD0 can see idle written by215F88 while193C remains bound. */
static int r202_ai_return(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!r202_ai_choice_owner(s,p))return 0;
    const unsigned mode=half(p+0x2f4);
    if(s->pending_ai_pc==0x235db8&&s->substate67_stage==239)return word(p+0x2f4)==0x54c00;
    if(s->pending_ai_pc==0x234d30&&s->substate67_stage==174&&s->state71_exit)
        return word(p+0x2f4)==0x14b00;
    if(s->pending_ai_pc==0x2269f0&&s->substate67_stage==203)return 1;
    if(s->pending_ai_pc==0x2266f0&&s->substate67_stage==233)return word(p+0x2f4)==0x12200;
    if(s->pending_ai_pc==0x226450&&s->substate67_stage==233)
        return word(p+0x2f4)==0x12100;
    if(s->pending_ai_pc==0x214298&&s->substate67_stage==60&&mode==0x800)
        return bound_recovery_row(s,0x1924)||bound_recovery_row(s,0x192c);
    if(s->pending_ai_pc==0x2147d0&&s->substate67_stage==106&&mode==0x900)
        return p[0x2f6]==1&&p[0x2f7]<2;
    if(s->pending_ai_pc==0x213ea8)
        return (s->substate67_stage==203&&mode==0x700&&p[0x2f6]==1&&p[0x2f7]<=1)||
            (s->substate67_stage==207&&!p[0x2f7]);
    if(s->pending_ai_pc==0x2130c8&&s->substate67_stage==190&&word(p+0x2f4)==0x10500)
        return bound_recovery_row(s,0x18f8);
    if(s->pending_ai_pc==0x213710&&s->substate67_stage==78&&mode==0x600)
        return bound_recovery_row(s,0x1908);
    return s->pending_ai_pc==0x215d40&&
        ((s->substate67_stage==174&&mode==0xb00&&p[0x2f6]==5&&bound_recovery_row(s,0x1944))||
         ((s->substate67_stage==178||s->substate67_stage==179)&&
          ((mode==0xb00&&p[0x2f6]==3)||(!word(p+0x2f4)&&s->substate67_stage==179))&&
          bound_recovery_row(s,0x193c)));
}

/* 444770/444BD0 select264834/26649C for both250/251. Only251
 * draws the extra22/23 variants at2648A4,2665E8,266728,266774. */
static gh_actor_motion_status r202_boss_attack(gh_enemy202_move *s,uint8_t *p,
 float distance,float player_turn,float height,unsigned heat,gh_game_mt random,int *chosen)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    uint32_t draw;
    if(distance<9.0f){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%3u==0&&!word(p+0x16e0)){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(draw&1u){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&3u){ /* 2648A4 -> 267F30 does not call26EE40 or reset16E0. */
                    init->random=random;enemy_decision(p,0,0x22,0);*chosen=1;
                    return GH_ACTOR_MOTION_OK;
                }
                return commit_attack_0026ee40(s,p,random,heat,0x21,100,300,chosen);
            }
        }
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint16_t player_state=half(s->player->bytes+0x2f4);
        int try_throw=!(draw&7u)||player_state==0x0501||player_state==0x0601;
        if(!try_throw&&player_state==0x0700){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            try_throw=(draw&1u)!=0;
        }
        if(try_throw&&height<=number(0x3dcccccdu))
            return commit_attack_0026ee40(s,p,random,heat,0x4b,100,0,chosen);
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        return commit_attack_0026ee40(s,p,random,heat,draw%3u==1?0x16:0x15,100,0,chosen);
    }
    const uint32_t route=word(p+0x16d4);
    unsigned next=0,variant=0;
    if(word(p+0x16e0)){
        init->random=random;
        return GH_ACTOR_MOTION_OK;
    }
    if(heat>1&&heat<6&&distance>12.25f&&distance<225.0f){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%3u==0||(route&0x800u)){ /* 26650C DIVU */
            if(distance<20.25f){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw%3u==0)next=0x1e; /* 266580 DIVU */
            }
            if(!next&&distance<=49.0f){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(draw&1u))next=0x20;
            }
            if(!next){
                next=0x23;
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                variant=(draw&3u)!=0; /* 2665E8 */
            }
        }else put(p+0x16e0,30);
    }
    if(!next&&ordered_abs(player_turn)<0.5235988f&&distance>36.0f&&distance<225.0f){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%3u==0||(route&0x800u)){ /* 266680 DIVU */
            if(heat!=5){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&3u)next=0x1a;
            }
            if(!next){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                next=(draw&1u)?0x23:0x19;
                if(next==0x23){
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    variant=(draw&3u)!=0; /* 266728 / 266774 */
                }
            }
        }else put(p+0x16e0,30);
    }
    init->random=random;
    if(next){
        put(p+0x16d4,route&~0x800u);
        put(p+0x16e0,300);
        enemy_decision(p,0,next,variant);
        *chosen=1;
    }
    return GH_ACTOR_MOTION_OK;
}
