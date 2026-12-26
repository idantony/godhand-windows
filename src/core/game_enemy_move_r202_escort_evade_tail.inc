/* 436324->215460. A pending273960 retains its already consumed draw;
 * retry the player-relative rays without advancing the random stream. */
    if(r202_escort&&!em08_evade&&s->substate67_stage==CHOOSE){
        const float distance=number(word(p+0x618));uint32_t draw;
        if(!isfinite(distance)||distance<0)return stop(s,0x215460,GH_ACTOR_MOTION_BOUNDS);
        if(distance<9.0f){
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->substate67_stage=(draw&1u)?248:249;
        }else s->substate67_stage=249;
    }
    if (r202_escort && !em08_evade && s->substate67_stage == 248) {
      /* 21549C passes6.0;273960 adds0.5 for each real player-relative
         * ray. A chosen escape returns215D20 without another chooser. */
      int chosen;
      gh_actor_motion_status status = evade_player_clear_00273960(s, p, &chosen);
      if (status)
        return status;
      if (chosen) {
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
      s->substate67_stage = 249;
    }
    if(r202_escort&&!em08_evade&&s->substate67_stage==249){
        if(number(word(p+0x618))>12.25f&&!enemy->entry.b.init->enemies[0x541]){
            uint32_t draw;enemy->entry.b.init->enemies[0x541]=90;
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            enemy_decision(p,0,(draw&1u)?0x11:0xc,0);
        }
        s->substate67_stage=250;
    }
    if(r202_escort&&!em08_evade&&s->substate67_stage==250){
        uint32_t draw;
        if(number(word(p+0x618))<6.25f){
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(draw&1u){enemy_decision(p,0,0x16,0);s->substate67_stage=RESET;}
            else s->substate67_stage=251;
        }else s->substate67_stage=251;
    }
    if(r202_escort&&!em08_evade&&s->substate67_stage==251){
        uint32_t draw;if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw&1u){put(p+0x16dc,0);put(p+0x16e0,0);s->substate67_stage=252;}
        else{enemy_decision(p,0,0xa,1);s->substate67_stage=RESET;}
    }
    if(r202_escort&&!em08_evade&&s->substate67_stage==252){
        int chosen;gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);if(status)return status;
        s->substate67_stage=chosen?RESET:253;
    }
    if(r202_escort&&!em08_evade&&s->substate67_stage==253){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);if(status)return status;
        s->substate67_stage=RESET;
    }
