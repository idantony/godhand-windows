/* Exchange keeps EM04 MD0. Exercise Give07 on a front recoil and on
 * the next guard, and Give12 on both the guard and the high attack. */
static int balcony_contact_case(gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor,
    unsigned mirror,unsigned row,unsigned variant,unsigned square,unsigned low_rank,int surviving_leap)
{
    gh_enemy_ems_live live={0};uint32_t handle,pc=0;
    CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;
    gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;
    gh_hitarea_object *body=&enemy->hitareas.units[0];
    gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old=*source;
    const unsigned guard=row==0x39c,recoil=row==0x2e0,grab=row==0x50c,swing=row==0x6b8;
    const int leap=row==0x1b8,finish=row==0x2e8,partner=row==0x1c0,short_hit=row==0x150;
    const int restore=leap&&entry->request.entry_number==8;
    const int rear=row==0x144;
    const int idle=row==0x98,step=row==0xd4,turn=row==0xdc;
    const int stunned=row==0x5f0,rising=row==0x358;
    const int stagger=stunned||rising;
    const int lethal_rise=rising&&!low_rank,lethal_stun=stunned&&!low_rank;
    const unsigned hp=rear?94:lethal_stun?5:short_hit?10:surviving_leap?322:lethal_rise?10:stagger?310:low_rank&&!guard?322:grab&&variant?48:swing||leap?5:finish?12:22;
    const unsigned power=square?(recoil?3:4):12,rank=partner?3:low_rank?2:square||swing||lethal_rise||lethal_stun||surviving_leap?3:5;
    const gh_actor_motion previous=*m;
    const gh_actor_model model=*live.model;
    const gh_game_mt random=init->random;
    uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*parts=malloc(0x220*model.part_count);
    uint8_t packet[0x64],heat[sizeof(init->heat)],raw[GH_TITLE_PLAYER_BYTES]={0};
    gh_title_player_view player={0};
    CHECK(saved&&parts&&body->size>=sizeof(packet)&&m->b.model==live.model&&
        !gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
    memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
    for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){square?0xb00:0x00010b00},4);
    if(!square)memcpy(raw+0x5e8,&(uint32_t){29},4);
    arena_front_probe probe={.entry=entry};
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    m->b.sound=arena_front_sound;m->b.sound_context=&probe;
    const uint8_t *r=m->b.resource;
    p[0x17c3]=(uint8_t)mirror;
    memcpy(p+0x2f4,&(uint32_t){stunned?0xf01:rising?0xd01:idle?0:step?0x01000900:turn?0x01000800:
        recoil||finish?0x101:guard?0x01006900:
        partner?0x6500:leap?0x4200:grab?0x4b00:swing||short_hit||rear?0x1500:0x1600},4);
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),
        word(r+row+4+4*variant),0,recoil||finish?2:leap||turn?5:guard||stunned?3:10,2*mirror,1)&&
        !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;
    memcpy(p+0x430,&(float){lethal_stun?29.0f:stagger?3.0f:guard&&low_rank?2.0f:idle&&low_rank<3?0.0f:idle||step||turn?2.0f:grab&&low_rank?42.0f:
        rear?21.24999f:short_hit?13.5f:partner?15.0f:swing&&low_rank?60.0f:low_rank==4?18.0f:low_rank&&!finish?76.0f:recoil?44.0f:guard?(square?14.0f:2.0f):
        finish?2.0f:surviving_leap?20.0f:leap?12.0f:grab?21.0f:swing?91.0f:32.4f},4);
    memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
        (word(p+0x3ac)&0xffff)==(rear?0x940:rising?0x208:guard?0xc0:swing&&low_rank?0xcc0:low_rank==4?0x9c1:low_rank||stunned?0:recoil?0x10:finish?0:leap?0x820:short_hit?0x880:grab?0x900:swing?0xdc2:0x9c1));
    memcpy(p+0x548,&(uint32_t){(hp<<16)|322u},4);
    memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
    memcpy(p+0x16d0,&(uint32_t){guard?0x04202402:stagger?0x04200082:idle||step?0x04200402:(low_rank&&low_rank!=4)||recoil||grab||leap||finish||short_hit||rear?0x04200002:0x04300002},4);
    memcpy(p+0x16d4,&(uint32_t){turn?0x08000001:(grab||swing||short_hit||rear)&&!low_rank?0x08000400:0x08000000},4);
    p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;
    p[0x17bb]=1;p[0x17bf]=3;p[0x17c1]=0;
    memcpy(p+0x760,&(uint32_t){1026756608},4);memcpy(p+0x104,&(uint32_t){3222190866u},4);
    memcpy(actor->view.alias_f0,(uint32_t[]){1101486545,1023546272,3266915923u},12);
    memcpy(player.alias_f0,(uint32_t[]){1100972353,1023546272,3267006854u},12);
    memcpy(p+0x173c,&(float){8},4);
    memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){square?100:10},2);
    memcpy(body->bytes+0x46,&(uint16_t){square?7:0x12},2);memcpy(body->bytes+0x4c,&power,4);
    memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player;
    init->heat[0x10]=0;
    if(leap||finish||low_rank||stagger||rear){
        p[0x17b8]=2;
        memset(p+0x17ca,0,2);memset(p+0x16e8,0,4);memset(p+0x16ec,0,4);
    }
    gh_game_mt expected=init->random;
    gh_enemy202_hit_call hit={0};
    uint32_t delay=0,roll=0;
    if(recoil){
        /* Select the facing retry at 20D30C. The timer precedes the 7C cue. */
        uint32_t first,threshold,retry;
        for(unsigned seed=1;;seed++){
            CHECK(seed<1024);
            gh_game_mt_seed_0030f2b0(&init->random,seed);
            expected=init->random;
            CHECK(!gh_game_mt_next_0030f348(&expected,&first)&&
                !gh_game_mt_next_0030f348(&expected,&threshold)&&
                !gh_game_mt_next_0030f348(&expected,&retry));
            if((first&15)!=3&&(threshold&3)==1&&!(retry&3))break;
        }
        CHECK(!gh_enemy_counter_delay_00274238(GH_COUNTER_TIMER_EM27,rank,&expected,&delay,&pc));
    }
    if(leap){
        /* 20DB14 uses selector two with either a live or clamped HP value.
         * Only a zero low pair restores the saved HP and selects 0901. */
        for(unsigned seed=1;;seed++){
            CHECK(seed<256);
            gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            if((!(roll&3u))==restore)break;
        }
    }
    if(idle&&low_rank<3)memcpy(p+0x2f4,&(uint32_t){low_rank==1?0x1500:0x1600},4);
    if(finish&&low_rank==3){
        p[0x16d1]|=8;memcpy(p+0x16ec,&(uint32_t){147},4);
    }
    if(stagger){
        memcpy(p+0x17cc,&(float){30},4);
        memcpy(p+0x17ac,&(uint32_t){hp+12},4);memcpy(p+0x17b4,&(uint32_t){12},4);
        /* 20B630 draws twice at rank three. Stun still blocks recovery. */
        if(rising)CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
        if(lethal_rise)CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
    }else if(low_rank&&!guard&&low_rank!=4){
        p[0x17bf]=0; /* isolate the two probes below the 20D140 threshold */
        memcpy(p+0x5a8,&(float){1},4);
        /* 20D398 -> refund, 20CEC4 -> dodge, or both decline and
         * 20D140 increments 17BF before the standing recoil. */
        for(unsigned seed=1;;seed++){
            CHECK(seed<1024);
            gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            if(!(roll&3u)){if(low_rank==1)break;continue;}
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            if((roll&15u)==3){if(low_rank==2)break;continue;}
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            if(low_rank==3)break;
        }
    }
    gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
    if(stagger){
        if(status||pc||word(p+0x2f4)!=0x701||memcmp(&expected,&init->random,sizeof(expected)))
            fprintf(stderr,"stagger row%X pc%X phase%u state%X rng%u expected%u\n",
                row,pc,hit.phase,word(p+0x2f4),init->random.index,expected.index);
        const unsigned remaining=lethal_rise||lethal_stun?0:hp-12;
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&
            word(p+0x17ac)==hp&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==remaining);
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&(word(p+0x548)>>16)==remaining);
        if(rising||lethal_stun){
            CHECK(gh_enemy_r105_kick_fall(enemy));
            m->original_call.candidate_offset++;
            CHECK(!gh_enemy_r105_kick_fall(enemy));
            m->original_call.candidate_offset--;
            p[0x3ac]^=1;
            CHECK(!gh_enemy_r105_kick_fall(enemy));
        }
    }else if(low_rank==4){
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x101&&
            word(p+0x17ac)==322&&word(p+0x17b4)==24&&(word(p+0x548)>>16)==298&&
            word(p+0x16e8)==20);
    }else if(low_rank&&!guard){
        const uint32_t action=low_rank==1?0x7000u:low_rank==2?0xa00u:0x101u;
        if(status||word(p+0x2f4)!=action||memcmp(&expected,&init->random,sizeof(expected)))
            fprintf(stderr,"rank2 %X trial%u pc%X phase%u action%X rng%u expected%u\n",
                row,low_rank,pc,hit.phase,word(p+0x2f4),init->random.index,expected.index);
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted==(low_rank==3)&&word(p+0x2f4)==action&&
            word(p+0x17ac)==hp&&word(p+0x17b4)==12&&(word(p+0x548)>>16)==(low_rank==3?310:322)&&
            word(p+0x16e8)==(finish&&low_rank==3?0u:20u)&&!memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&word(p+0x2f4)==action);
        if(swing||partner){
            CHECK(gh_enemy_em27_counter_sample(enemy,p));
            m->original_call.release_previous=0;
            CHECK(!gh_enemy_em27_counter_sample(enemy,p));m->original_call.release_previous=1;
            p[0x3ad]^=4;
            CHECK(!gh_enemy_em27_counter_sample(enemy,p));p[0x3ad]^=4;
            m->original_call.candidate_offset+=4;
            CHECK(!gh_enemy_em27_counter_sample(enemy,p));m->original_call.candidate_offset-=4;
            CHECK(gh_enemy_em27_counter_sample(enemy,p));
        }
    }else if(guard||recoil){
        uint32_t reset;
        if(guard&&low_rank)delay=0x41000000u;
        else if(!recoil){
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            delay=gh_frame_unit_bits_0030f518_word(roll)<=0x3f000000u?0:0x41000000u;
        }
        if(pc!=0x2cba48)fprintf(stderr,"contact row%X power%u pc%X phase%u state%X rng%u vs %u\n",
            row,power,pc,hit.phase,word(p+0x2f4),init->random.index,expected.index);
        CHECK(status&&pc==0x2cba48&&probe.calls==1&&word(p+0x17ac)==22&&word(p+0x17b4)==power&&
            (word(p+0x548)>>16)==22&&word(p+0x2f4)==0x01006900&&
            word(p+0x173c)==delay&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        const gh_enemy202_hit_call paused=hit;
        if(!recoil){
            m->original_call.release_previous=0;
            CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x274238&&probe.calls==1);
            m->original_call.release_previous=1;hit=paused;
        }
        CHECK(!gh_game_mt_next_0030f348(&expected,&reset)&&
            !gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&hit.phase==5&&!pc&&
            probe.calls==2&&p[0x17bf]==reset%3&&(word(p+0x548)>>16)==22);
    }else if(leap||finish||short_hit){
        const unsigned remaining=restore?hp:surviving_leap?hp-12:0;
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted==!restore&&
            word(p+0x2f4)==(restore?0x901:0x701)&&word(p+0x17ac)==hp&&
            word(p+0x17b4)==12&&(word(p+0x548)>>16)==remaining);
        CHECK(gh_enemy_em27_fall_recovery_post(enemy,&player)==restore&&
            gh_enemy_r105_kick_fall(enemy)==!restore);
        if(restore&&surviving_leap){
            /* 2740D8 chooses the mirror after Take. 255894 and 255CE0
             * must both retain the MD0 and reject swapped candidates. */
            for(unsigned side=0;side<2;side++)for(unsigned landing=0;landing<2;landing++){
                const unsigned at=landing?0x5d8:0x5d0,mix=landing?0:3;
                const unsigned mot=word(r+at),seq=word(r+at+4);
                p[0x2f6]=(uint8_t)(2*landing);p[0x17c3]=(uint8_t)side;
                CHECK(gh_actor_motion_parameters_supported(&m->b,mot,seq,0,mix,2*side)&&
                    !gh_actor_motion_parameters_supported(&m->b,mot,seq+4,0,mix,2*side)&&
                    !gh_actor_motion_parameters_supported(&m->b,mot,seq,0,mix+1,2*side)&&
                    !gh_actor_motion_parameters_supported(&m->b,mot,seq,0,mix,2*(1-side)));
            }
            p[0x2f6]=p[0x17c3]=0;
        }
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&
            word(p+0x17ac)==hp&&(word(p+0x548)>>16)==remaining);
        m->original_call.candidate_offset++;
        CHECK(!gh_enemy_em27_fall_recovery_post(enemy,&player)&&!gh_enemy_r105_kick_fall(enemy));
        m->original_call.candidate_offset--;
        p[0x3ac]^=1;
        CHECK(!gh_enemy_em27_fall_recovery_post(enemy,&player)&&!gh_enemy_r105_kick_fall(enemy));
    }else if(rear){
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x101&&
            word(p+0x17ac)==94&&word(p+0x17b4)==24&&(word(p+0x548)>>16)==70&&
            gh_enemy_em27_critical_post(live.model)&&!memcmp(&expected,&init->random,sizeof(expected)));
        /* 24E980 binds the same 540 C1 on the following ordinary kick. */
        const unsigned flags=0x40u|2u*mirror;
        for(unsigned i=0;i<2;i++){
            p[0x2f6]=2;
            CHECK(gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,flags));
            CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,flags^2u));
            CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,3,flags));
            CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x53c),0,2,flags));
            p[0x17ac]--;
            CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,flags));
            p[0x17ac]++;
            gh_actor_motion_call start={0};
            CHECK(!gh_actor_motion_call_open_parameters_002a8578(&start,m,&m->b,word(r+0x540),word(r+0x544),0,2,flags,1)&&
                !gh_actor_motion_call_step_002a8578(&start)&&start.complete);
            if(!i){
                memcpy(p+0x430,&(float){3},4);
                CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&!(word(p+0x3ac)&0xffff));
                memcpy(p+0x17ac,&(uint32_t){70},4);memcpy(p+0x17b4,&(uint32_t){12},4);
                memcpy(p+0x54a,&(uint16_t){58},2);
            }
        }
        /* Component inputs for the later 257D34 get-up after 5E0/5E8. */
        memcpy(p+0x2f4,&(uint32_t){0xd01},4);memcpy(p+0x3ac,&(uint16_t){0x218},2);
        memcpy(p+0x17cc,&(float){45},4);p[0x16d0]|=0x80;
        CHECK(gh_actor_motion_parameters_supported(&m->b,word(r+0x358),word(r+0x35c),0,10,2*mirror));
        CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x368),word(r+0x36c),0,10,2*mirror));
        CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x358),word(r+0x35c),0,10,2*(1-mirror)));
        p[0x17ac]--;
        CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x358),word(r+0x35c),0,10,2*mirror));
    }else if(grab&&hp>24){
        /* Selector two bypasses CB18. SEQ100 precludes both later rolls. */
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x101&&
            word(p+0x17ac)==hp&&word(p+0x17b4)==24&&(word(p+0x548)>>16)==hp-24&&
            gh_enemy_em27_critical_post(live.model));
        m->original_call.candidate_offset++;
        CHECK(!gh_enemy_em27_critical_post(live.model));
        m->original_call.candidate_offset--;
        p[0x3ac]^=1;
        CHECK(!gh_enemy_em27_critical_post(live.model));
    }else{
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&
            word(p+0x17ac)==hp&&word(p+0x17b4)==24&&!(word(p+0x548)>>16)&&
            word(body->bytes+0x4c)==12&&!probe.calls);
        /* Move sets 17B0 after Take. Only 271CF8 sees both full timers. */
        p[0x17b0]=15;
        CHECK(gh_enemy_r105_kick_fall(enemy)&&gh_enemy_em27_critical_post(live.model));
        --p[0x17b0];--p[0x17ca];
        CHECK(gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
        ++p[0x17b0];++p[0x17ca];
        p[0x17ac]=25;
        CHECK(!gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
        p[0x17ac]=(uint8_t)hp;p[0x3ac]^=1;
        CHECK(!gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
        p[0x3ac]^=1;m->sequence_time=33.6f;
        CHECK(!gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
    }
    CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
    *source=old;init->random=random;*m=previous;*live.model=model;
    memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
    for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
    free(parts);free(saved);
    return 0;
}

static int balcony_contact(gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor,
    unsigned mirror,unsigned row,unsigned variant,unsigned square)
{
    if(row==0x1b8)CHECK(!balcony_contact_case(owner,init,actor,mirror,row,variant,square,0,1));
    if(row==0x6b8){
        CHECK(!balcony_contact_case(owner,init,actor,mirror,0x5f0,0,0,0,0));
        for(unsigned track=0;track<2;++track)
            CHECK(!balcony_contact_case(owner,init,actor,mirror,0x150,track,0,0,0));
        CHECK(!balcony_contact_case(owner,init,actor,mirror,row,variant,square,1,0));
        CHECK(!balcony_contact_case(owner,init,actor,mirror,0x1c0,0,0,1,0));
    }
    if(!mirror&&!variant&&row==0x138){
        CHECK(!balcony_contact_case(owner,init,actor,0,0x98,0,0,1,0));
        CHECK(!balcony_contact_case(owner,init,actor,0,0x98,0,0,2,0));
        CHECK(!balcony_contact_case(owner,init,actor,0,0x358,0,0,0,0));
        const unsigned rows[]={0x98,0xd4,0xdc,0x50c,0x39c,0x5f0,0x358};
        for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);i++)
            CHECK(!balcony_contact_case(owner,init,actor,0,rows[i],0,0,3,0));
    }
    if((row==0x138&&!variant)||row==0x2e8)
        for(unsigned trial=1;trial<=(row==0x138?4u:3u);trial++)
            CHECK(!balcony_contact_case(owner,init,actor,mirror,row,variant,square,trial,0));
    return balcony_contact_case(owner,init,actor,mirror,row,variant,square,0,0);
}
