/* Two issued EM04 MD2 owners, interrupted during 259A88 and 23C620.
 * Exercise the shared controller, including real release and a paused cue. */
static int check_r103_md2_front(gh_enemy_ems *owner,gh_game_init_state *init,
    const uint8_t *elf,size_t elf_size,unsigned stamp)
{
    gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle=0;
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
        !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;gh_actor_model *model=live.model;
    const gh_object_view resource=entry->resource;
    const gh_actor_model old_model=*model;const gh_game_mt saved_random=init->random;
    gh_actor_motion *old=malloc(sizeof(*old)),*prior=malloc(sizeof(*prior));
    uint8_t *p=actor->view.bytes,*before=malloc(actor->view.size),*bound=malloc(actor->view.size);
    uint8_t *parts=malloc((size_t)model->part_count*0x220),raw[GH_TITLE_PLAYER_BYTES]={0};
    CHECK(old&&prior&&before&&bound&&parts&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
    memcpy(before,p,actor->view.size);*old=*m;
    for(unsigned i=0;i<model->part_count;i++)memcpy(parts+0x220*i,model->parts[i].bytes,0x220);
    const unsigned flip=stamp==4;
    size_t row=flip?0xb2c:0xb84;
    if(!flip)while(row<=0xbac&&word(resource.bytes+row)!=3951488)row+=8;
    CHECK(row<=0xbac&&word(resource.bytes+row)==(flip?3803968u:3951488u)&&
        word(resource.bytes+row+4)==(flip?3812416u:3962176u));
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    memcpy(p+0x2f4,&(uint32_t){flip?0x1401:0x6c00},4);
    gh_actor_motion_call base={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&base,m,&m->b,
        word(resource.bytes+row),word(resource.bytes+row+4),0,flip?3:10,0,flip)&&
        !gh_actor_motion_call_step_002a8578(&base)&&base.complete);
    *prior=*m;memcpy(bound,p,actor->view.size);
    for(unsigned k=0;k<15;k++){
        memcpy(p,bound,actor->view.size);*m=*prior;entry->resource=resource;entry->published=1;
        entry->initialize.model.occurrence=2;model->motion_owner=m;
        const unsigned hp=flip?73:145;
        memcpy(p+0x2f4,&(uint32_t){1},4);memcpy(p+0x54a,&(uint16_t){hp},2);
        memcpy(p+0x17ac,&(uint32_t){hp+3},4);memcpy(p+0x17b4,&(uint32_t){3},4);
        memset(p+0x17cc,0,4);memset(p+0x6ec,0,4);memset(p+0x3ac,0,2);
        linked_sequence_capture cue={0};m->b.sound=pause_linked_sequence;m->b.sound_context=&cue;
        if(k==3)entry->published=0;
        if(k==4)entry->resource.source.generation++;
        if(k==5)entry->initialize.model.occurrence=1;
        if(k==6)m->b.resource_bytes--;
        if(k==7)m->b.borrowed_resource_handle=1;
        if(k==8)m->original_call.candidate_offset++;
        if(k==9)m->original_call.complete=0;
        if(k==10)model->motion_owner=NULL;
        if(k==11)p[0x2f7]=1;
        if(k==12)memset(p+0x54a,0,2);
        if(k==13)p[0x640]=3;
        if(k==14)m->motion.offset++;
        gh_game_mt expected;uint32_t draw=0,seed;
        for(seed=1;seed<4096;seed++){
            gh_game_mt_seed_0030f2b0(&expected,seed);CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
            if(draw%3==k%3)break;
        }
        CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&init->random,seed);
        const gh_game_mt start=init->random;
        gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
        gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
        if(k>=3){
            CHECK(status&&!cue.request&&!move.substate67_motion.active&&!memcmp(&start,&init->random,sizeof(start)));
            continue;
        }
        if(move.frontier!=0x2cba48)fprintf(stderr,"MD2 front stamp%u k%u pc%08X stage%u phase%u\n",
            stamp,k,move.frontier,move.stage,move.state1_phase);
        const size_t selected=0x9b0+8*k;
        CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&cue.request&&move.state1_phase==8&&
            move.pending_ai_pc==0x24c3c8&&move.reaction_resource_offset==selected&&
            m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==2&&
            !m->start_frame_bits&&!m->flags&&m->motion.offset==word(resource.bytes+selected)&&
            m->sequence_offset==word(resource.bytes+selected+4)&&!memcmp(&expected,&init->random,sizeof(expected)));
        cue.request=NULL;
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&
            move.frontier==0x2cba48&&cue.request&&!memcmp(&expected,&init->random,sizeof(expected)));
        cue.request=NULL;m->sequence_offset++;
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&
            !cue.request&&!memcmp(&expected,&init->random,sizeof(expected)));
        /* Resume the issued front row before the original 24CCD4 flag store. Pause fade after the
         * 24CD88 countdown so an unrelated camera cannot hide the result. */
        m->sequence_offset--;
        memcpy(p+0x2f4,&(uint32_t){0x00010001},4);
        memcpy(p+0x17cc,&(float){150},4);memcpy(p+0x600,&(float){3},4);
        memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x604,&(float){2},4);
        memcpy(p+0x5f4,&(uint32_t){2},4);memcpy(p+0x1704,&(uint32_t){0x7fc00000},4);
        memset(p+0x5f0,0,4);
        move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x24c3c8,.state1_phase=11};
        m->original_call.release_previous=0;
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&
            move.frontier==0x24c3c8&&word(p+0x600)==0x40400000&&word(p+0x5f4)==2);
        m->original_call.release_previous=1;
        /* A mismatched SEQ, stale C1, or phase zero must not admit flag 8
         * even at the lower-level Step entry, before any time is consumed. */
        const uint8_t flags=p[0x434];p[0x434]|=8;
        const gh_actor_motion_invocation call=m->original_call;
        for(unsigned bad=0;bad<5;bad++){
            if(bad==0)m->original_call.release_previous=0;
            if(bad==1)m->original_call.candidate_offset=++m->sequence_offset;
            if(bad==2)p[0x2f6]=0;
            if(bad==3)m->original_call.blend_frames=3;
            if(bad==4)entry->resource.source.generation++;
            uint32_t pc=0;int ended=0;
            CHECK(gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)==
                GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x157c18&&!m->step_stage&&!word(p+0x430)&&!cue.request);
            m->original_call=call;m->sequence_offset=call.candidate_offset;p[0x2f6]=1;entry->resource=resource;
        }
        p[0x434]=flags;
        status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
        if(move.frontier!=0x26ea50)fprintf(stderr,"MD2 sample stamp%u row%zX pc%08X phase%u flags%X frame%08X\n",
            stamp,selected,move.frontier,move.state1_phase,p[0x434],word(p+0x430));
        CHECK(status&&(p[0x434]&8)&&word(p+0x430)==0x3f800000&&
            move.frontier==0x26ea50&&move.state1_phase==18&&word(p+0x600)==0x40000000&&
            word(p+0x5f4)==1&&!memcmp(&expected,&init->random,sizeof(expected)));
    }
    *model=old_model;*m=*old;entry->resource=resource;entry->published=1;entry->initialize.model.occurrence=2;
    memcpy(p,before,actor->view.size);init->random=saved_random;
    for(unsigned i=0;i<model->part_count;i++)memcpy(model->parts[i].bytes,parts+0x220*i,0x220);
    free(parts);free(bound);free(before);free(prior);free(old);
    printf("PASS R103 EM04 MD2 stamp%u front 9B0/9B8/9C0: one MT draw, C1 release, paused cue retry and identity exclusions\n",stamp);
    return 0;
}
