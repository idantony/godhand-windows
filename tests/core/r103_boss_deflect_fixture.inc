/* Start at 23DC08 with the real 1B90 clip at its decision sample.
 * Force front-facing selector 1 so the 268068 probe cannot evade.
 * Earlier movement, impact and sound have separate recording coverage. */
static int check_boss_deflect_choice(gh_enemy_ems *owner,gh_game_init_state *init,
    const uint8_t *elf,size_t elf_size,unsigned stamp)
{
    gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
        !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion initial=*m;
    const gh_actor_model old=*live.model;const gh_game_mt random=init->random;
    const gh_object_view r=entry->resource;
    const size_t n=actor->view.size;
    uint8_t *p=actor->view.bytes,*saved=malloc(n),*bound=malloc(n),*parts=malloc(old.part_count*0x220u);
    uint8_t *score=entry->b.save.bytes+0x1c,raw[GH_TITLE_PLAYER_BYTES]={0};
    uint16_t prior_score;memcpy(&prior_score,score,2);
    CHECK(saved&&bound&&parts&&r.file_extent>=0x1b98&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
    memcpy(saved,p,n);
    for(unsigned i=0;i<old.part_count;i++)memcpy(parts+i*0x220,old.parts[i].bytes,0x220);
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memset(actor->view.alias_f0,0,12);
    memcpy(p+0x2f4,&(uint32_t){0x6f00},4);p[0x17c3]=(uint8_t)stamp;
    memcpy(p+0x548,&(uint32_t){617u<<16|621},4);memset(p+0x6ec,0,4);
    memcpy(p+0x16d0,&(uint32_t){0x04200402},4);memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
    memcpy(p+0x760,&(float){1},4);memcpy(p+0x618,&(float){1},4);p[0x17b9]=1;
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0x1b90),
        word(r.bytes+0x1b94),0,1,2*stamp,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;memcpy(p+0x430,&(float){10},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
        (word(p+0x3ac)&0xffffu)==0x10&&word(p+0x430)==0x41300000u);
    const gh_actor_motion issued=*m;memcpy(bound,p,n);
    memcpy(score,&(uint16_t){1000},2);
    for(unsigned bad=0;bad<9;bad++){
        memcpy(p,bound,n);*m=issued;entry->resource=r;
        if(bad==0)entry->resource.source.generation++;
        if(bad==1)m->original_call.release_previous=0;
        if(bad==2)m->original_call.blend_frames=3;
        if(bad==3)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+0x1b84);
        if(bad==4)p[0x3ac]=0;
        if(bad==5)p[0x2f6]=2;
        if(bad==6)p[0x6ec]=1;
        if(bad==7)p[0x17c3]^=1;
        if(bad==8)p[0x640]^=1;
        const gh_game_mt before=init->random;
        const uint32_t timer=word(p+0x17ca),status_bits=word(p+0x16dc);
        gh_enemy202_move denied={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
        CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player.view,elf,elf_size)&&
            !memcmp(&before,&init->random,sizeof(before))&&word(p+0x17ca)==timer&&word(p+0x16dc)==status_bits);
    }
    entry->resource=r;
    unsigned seen[4]={0};
    for(unsigned level=0;level<3;level++)for(unsigned seed=0;seed<128;seed++){
        memcpy(p,bound,n);*m=issued;
        memcpy(score,&(uint16_t){level==0?1000:level==1?3000:4000},2);
        const int low=seed<96;
        memcpy(player.view.alias_f0,(float[]){0,low?0.1f:0.101f,1},12);
        gh_game_mt_seed_0030f2b0(&init->random,seed);
        gh_game_mt expected=init->random;uint32_t rolls[5];
        for(unsigned i=0;i<5;i++)CHECK(!gh_game_mt_next_0030f348(&expected,rolls+i));
        unsigned count=0,action=0;
        if(rolls[1]%6u==0){action=0x01000a00;count=2;seen[0]++;}
        else if(level<2){
            action=low&&!(rolls[3]&7u)?0x4b00:(rolls[2]&3u)?0x1500:0x1600;
            count=4;
        }else if(low&&!(rolls[2]&7u)){action=0x4b00;count=3;}
        else if(rolls[3]%6u){action=0x1600;count=4;}
        else{action=low&&!(rolls[4]&7u)?0x4b00:0x1500;count=5;}
        if(action==0x1500)seen[1]++;
        if(action==0x1600)seen[2]++;
        if(action==0x4b00)seen[3]++;
        expected=init->random;uint32_t draw;
        for(unsigned i=0;i<count;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        gh_enemy202_move move={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x23d7d0,.substate67_stage=107};
        const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
        if(move.frontier!=0x26ef60||word(p+0x2f4)!=action)
            fprintf(stderr,"deflect stamp%u level%u seed%u pc%X got%X expect%X stage%u\n",
                stamp,level,seed,move.frontier,word(p+0x2f4),action,move.substate67_stage);
        CHECK(status&&move.frontier==0x26ef60&&move.substate67_stage==8&&word(p+0x2f4)==action&&
            (word(p+0x17ca)&0xffffu)==30&&!word(p+0x16dc)&&!memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x26ef60&&
            word(p+0x2f4)==action&&!memcmp(&expected,&init->random,sizeof(expected)));
    }
    CHECK(seen[0]&&seen[1]&&seen[2]&&seen[3]);
    memcpy(p,saved,n);*live.model=old;*m=initial;init->random=random;memcpy(score,&prior_score,2);
    for(unsigned i=0;i<old.part_count;i++)memcpy(old.parts[i].bytes,parts+i*0x220,0x220);
    free(parts);free(saved);free(bound);
    printf("PASS boss%u 1B90 23DC58 level 2/3/5 128 seeds each, choices A/15/16/4B %u/%u/%u/%u, camera retry\n",
        stamp,seen[0],seen[1],seen[2],seen[3]);
    return 0;
}
