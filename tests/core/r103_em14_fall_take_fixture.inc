/* Rebuild the run31/run33 MT positions from the startup seed. The
 * observed index and block word are checked before the counter draw. */
static int check_r103_twin_fall_clip(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,
    const uint8_t *elf,size_t elf_size,const gh_effect_create_bindings *effects,gh_disc *disc)
{
    gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion old=*m;
    const gh_actor_motion *old_owner=live.model->motion_owner;
    const gh_object_view resource=entry->resource;
    gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
    gh_title_player_view *last=init->hitarea_native->last_hit_actors[body->index];
    const size_t n=actor->view.size;uint8_t *p=actor->view.bytes,*saved=malloc(n),*bound=malloc(n),*pre=malloc(n);
    uint8_t *parts=malloc((size_t)live.model->part_count*0x220);CHECK(saved&&bound&&pre&&parts);
    memcpy(saved,p,n);const gh_game_mt random=init->random;
    for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
    uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    CHECK(p[0x17b8]==1&&entry->initialize.model.occurrence==3+stamp);
    memcpy(p+0x2f4,&(uint32_t){0x701},4);p[0x17c3]=0;
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+0x5e0),
        word(resource.bytes+0x5e4),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;memcpy(p+0x430,&(float){2},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
        word(p+0x430)==0x40400000u&&(word(p+0x3ac)&0xffffu)==4&&m->sequence_time==2);
    gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
    CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
    memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(raw+0x15f4,&(uint32_t){0x520},4);
    memcpy(p+0x16d4,&(uint32_t){0x08001000},4);memset(p+0x54c,0,4);
    memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x770,0,4);memset(p+0x5b4,0,8);
    memset(p+0x17a4,0,8);memcpy(p+0x17ca,&(uint16_t){7},2);
    memcpy(bound,p,n);const gh_actor_motion issued=*m;
    static const struct {unsigned stamp,hp,timer,behavior,blocks,index,first,next,recover;} cases[]={
        {0,520,0,         0x04201002,37,376,2444049418u,1786223899u,0},
        {0,438,0xbd209300,0x04201002,42,175,4006864138u,3393621522u,1},
        {0,400,0xbefdb680,0x04201082,42, 99,4006864138u,2123081516u,0},
        {1,417,0xbe514600,0x04201082,47,376,1548374283u,1581213368u,0}
    };
    for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){
        if(cases[i].stamp!=stamp)continue;
        const unsigned hp=cases[i].hp,recover=cases[i].recover;
        gh_game_mt expected;gh_game_mt_seed_0030f2b0(&expected,0xd8a9523du);uint32_t draw;
        for(unsigned j=0;j<cases[i].blocks*624+cases[i].index;j++)
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        CHECK(expected.index==cases[i].index&&expected.words[0]==cases[i].first);
        for(int trial=i&&!stamp?0:19;trial>=0;--trial){
            memcpy(p,bound,n);*m=issued;entry->resource=resource;live.model->motion_owner=m;
            init->random=expected;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
            memcpy(p+0x548,&(uint32_t){hp<<16|621},4);memcpy(p+0x17cc,&cases[i].timer,4);
            memcpy(p+0x16d0,&cases[i].behavior,4);
            memcpy(body->bytes,packet,sizeof(packet));memset(body->bytes+0x40,0,4);
            memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
            memcpy(body->bytes+0x60,&(uint32_t){3},4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
            init->hitarea_native->last_hit_actors[body->index]=&player;
            if(trial==1)body->bytes[0x44]++;
            if(trial==2)body->bytes[0x4c]++;
            if(trial==3)body->bytes[0x60]=1;
            if(trial==4)m->original_call.release_previous=0;
            if(trial==5)m->original_call.blend_frames=m->blend_frames=3;
            if(trial==6)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x5f4);
            if(trial==7)++entry->resource.source.generation;
            if(trial==8)m->b.borrowed_resource_handle=1;
            if(trial==9)m->sequence_time++;
            if(trial==10){m->sequence_time=13;memcpy(p+0x41c,&m->sequence_time,4);}
            if(trial==11)p[0x17b8]=2;
            if(trial==12)p[0x2f7]=1;
            if(trial==13)p[0x17c3]=1;
            if(trial==14)memcpy(p+0x54a,&(uint16_t){12},2);
            if(trial==15)memcpy(p+0x17cc,&(uint32_t){0x7fc00000},4);
            if(trial==16)p[0x16d5]^=4;
            if(trial==17)live.model->motion_owner=NULL;
            if(trial==19)p[0x640]^=1;
            memcpy(pre,p,n);gh_enemy202_hit_call call={0};
            if(!trial)init->random.index=626; /* Pause after damage, before 20DB40. */
            gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player,trial==18?3:1,&pc);
            if(trial){
                if(!status||call.phase)fprintf(stderr,"EM14 air trial%d pc%X phase%u\n",trial,pc,call.phase);
                CHECK(status&&!call.phase&&!memcmp(pre,p,n)&&!memcmp(heat,init->heat,sizeof(heat))&&
                    !memcmp(&expected,&init->random,sizeof(expected)));
                continue;
            }
            if(pc!=0x31cfe0)fprintf(stderr,"EM14 air pc%X phase%u selectors%X/%X\n",
                pc,call.phase,word(p+0x17b8),word(p+0x17bc));
            CHECK(status&&pc==0x31cfe0&&call.phase==3&&word(p+0x17ac)==hp&&
                word(p+0x17b4)==12&&(word(p+0x548)>>16)==hp-12);
            uint8_t gained[sizeof(heat)];memcpy(gained,init->heat,sizeof(gained));
            init->random=expected;++p[0x17b4];
            CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player,1,&pc)&&pc==0x20a7e0&&call.phase==3&&
                !memcmp(&expected,&init->random,sizeof(expected)));--p[0x17b4];
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==cases[i].next&&(draw%6==0)==recover);
            CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player,1,&pc)&&call.phase==5&&call.reacted==!recover&&
                word(p+0x2f4)==(recover?0x901u:0x10701u)&&(word(p+0x548)>>16)==(recover?hp:hp-12)&&
                word(p+0x54c)==(recover?0x40000000u:0x40400000u)&&word(p+0x17a4)==12&&word(p+0x17a8)==12&&
                !memcmp(&issued,m,sizeof(issued))&&!memcmp(gained,init->heat,sizeof(gained)));
            if(recover)CHECK(word(p+0x17c4)==UINT32_MAX&&!(word(p+0x17c8)&0xffffu)&&!p[0x1867]);
            memcpy(pre,p,n);
            CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player,1,&pc)&&!memcmp(pre,p,n)&&
                !memcmp(&expected,&init->random,sizeof(expected)));
            if(!recover){
                CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
                    word(p+0x5b4)==(15u<<(draw&1))&&!memcmp(&expected,&init->random,sizeof(expected)));
                for(unsigned j=0;j<3;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
                call.phase=9;
                CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&call.phase==10&&
                    call.impact.bank==0x58&&call.impact.index==0x10&&!call.impact.heat_after_critical&&
                    !gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
            }else CHECK(!check_twin_air(enemy,&player,elf,elf_size,effects,disc));
            printf("PASS EM%02X 5E0 SEQ4 HP%u to%u state%X draw%u, damage retry and MT verified\n",
                0x14+stamp,hp,word(p+0x548)>>16,word(p+0x2f4),cases[i].next);
        }
    }
    memcpy(p,saved,n);*m=old;live.model->motion_owner=old_owner;entry->resource=resource;
    memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=last;
    memcpy(init->heat,heat,sizeof(heat));init->random=random;
    for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+i*0x220,0x220);
    free(saved);free(parts);free(pre);free(bound);return 0;
}

static int check_r103_em14_fall_take(gh_enemy_ems *owner,gh_game_init_state *init,
    const uint8_t *elf,size_t elf_size,const gh_effect_create_bindings *effects,gh_disc *disc)
{
    for(unsigned stamp=0;stamp<2;stamp++)
        CHECK(!check_r103_twin_fall_clip(owner,init,stamp,elf,elf_size,effects,disc));
    return 0;
}
