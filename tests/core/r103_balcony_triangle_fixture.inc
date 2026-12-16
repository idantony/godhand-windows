/* The exchanged EM04's live C1 selects the 39C guard or a vulnerable
 * interval of 138. Both paths receive the same unmodified Give12. */
static int balcony_triangle(gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor,
    unsigned mirror,unsigned row,unsigned variant)
{
    gh_enemy_ems_live live={0};uint32_t handle,pc=0;
    CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;
    gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;
    gh_hitarea_object *body=&enemy->hitareas.units[0];
    gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old=*source;
    const unsigned guard=row==0x39c;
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
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
    memcpy(raw+0x5e8,&(uint32_t){29},4);
    arena_front_probe probe={.entry=entry};
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    m->b.sound=arena_front_sound;m->b.sound_context=&probe;
    const uint8_t *r=m->b.resource;
    p[0x17c3]=(uint8_t)mirror;
    memcpy(p+0x2f4,&(uint32_t){guard?0x01006900:0x1600},4);
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),
        word(r+row+4+4*variant),0,guard?3:10,2*mirror,1)&&
        !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;
    memcpy(p+0x430,&(float){guard?2:32.4f},4);
    memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
        (word(p+0x3ac)&0xffff)==(guard?0xc0:0x9c1));
    memcpy(p+0x548,&(uint32_t){(22u<<16)|322u},4);
    memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
    memcpy(p+0x16d0,&(uint32_t){guard?0x04202402:0x04300002},4);
    memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
    p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;
    p[0x17bb]=1;p[0x17bf]=3;p[0x17c1]=0;
    memcpy(p+0x760,&(uint32_t){1026756608},4);memcpy(p+0x104,&(uint32_t){3222190866u},4);
    memcpy(actor->view.alias_f0,(uint32_t[]){1101486545,1023546272,3266915923u},12);
    memcpy(player.alias_f0,(uint32_t[]){1100972353,1023546272,3267006854u},12);
    memcpy(p+0x173c,&(float){8},4);
    memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){10},2);
    memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
    memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player;
    init->heat[0x10]=0;
    gh_game_mt expected=init->random;
    gh_enemy202_hit_call hit={0};
    gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
    if(guard){
        uint32_t roll,reset;
        CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
        CHECK(status&&pc==0x2cba48&&probe.calls==1&&word(p+0x17ac)==22&&word(p+0x17b4)==12&&
            (word(p+0x548)>>16)==22&&word(p+0x2f4)==0x01006900&&
            word(p+0x173c)==(gh_frame_unit_bits_0030f518_word(roll)<=0x3f000000u?0:0x41000000u)&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        const gh_enemy202_hit_call paused=hit;
        m->original_call.release_previous=0;
        CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&pc==0x274238&&probe.calls==1);
        m->original_call.release_previous=1;hit=paused;
        CHECK(!gh_game_mt_next_0030f348(&expected,&reset)&&
            !gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&hit.phase==5&&!pc&&
            probe.calls==2&&p[0x17bf]==reset%3&&(word(p+0x548)>>16)==22);
    }else{
        CHECK(!status&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x701&&
            word(p+0x17ac)==22&&word(p+0x17b4)==24&&!(word(p+0x548)>>16)&&
            word(body->bytes+0x4c)==12&&!probe.calls);
        /* Move sets 17B0 after Take. Only 271CF8 sees both full timers. */
        p[0x17b0]=15;
        CHECK(gh_enemy_r105_kick_fall(enemy)&&gh_enemy_em27_critical_post(live.model));
        --p[0x17b0];--p[0x17ca];
        CHECK(gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
        ++p[0x17b0];++p[0x17ca];
        p[0x17ac]=25;
        CHECK(!gh_enemy_r105_kick_fall(enemy)&&!gh_enemy_em27_critical_post(live.model));
        p[0x17ac]=22;p[0x3ac]^=1;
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
