static gh_actor_motion_status twin_formation_sound(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *pc)
{
    gh_sequence_sound_proof proof;
    CHECK(request->model==context);
    CHECK(gh_actor_motion_sequence_sound_proof(request,&proof));
    if(proof.resource_bytes>=0x1af0&&proof.sequence_offset==word(proof.resource+0x1aec)){
        CHECK(!request->bank&&request->program==0xae&&proof.record_index==1&&
            word(request->sequence_record)==0x00ae000cu);
        *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
    }
    CHECK(proof.resource_bytes>=0x1c0&&proof.sequence_offset==word(proof.resource+0x1bc));
    CHECK(!request->bank&&
        ((request->program==0x85&&word(request->sequence_record)==0x00850019u&&proof.record_index==2)||
         (request->program==0xae&&word(request->sequence_record)==0x00ae001fu&&proof.record_index==3)));
    *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* Rebuild the recorded MT positions from the startup seed. The
 * observed index and block word are checked before the counter draw. */
static int check_r103_twin_fall_clip(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,unsigned clip,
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
    const int amplified=clip==15||clip==16;
    const int last_flank=clip==17,flank=clip==6||clip==7||clip==11||last_flank,formation=clip==8||amplified;
    const int exit_air=clip==18,interrupt=formation||flank||exit_air;
    const int rise_finish=clip==20||clip==21;
    const int rise=clip==9||clip==10||rise_finish,heated=clip==12,radial=clip==19;
    const int finisher=clip==13||clip==14;
    const int getup=clip==1||clip==5||rise||radial,landed=clip==2||clip==3||heated||finisher,ended_fall=clip==3,ground=landed||getup;
    const unsigned mirror=(radial&&stamp)||heated||clip==14||clip==21||ended_fall||clip==4||clip==5||clip==10||clip==11;
    const unsigned expected_flags=radial?8:exit_air?0x20:amplified?(clip==15?0x921:0x920):formation?0x820:clip==7?0x21:flank?0x31:landed?0x218:getup?0x208:4;
    const size_t fall=mirror?0x5e8:0x5e0,row=radial?0x360:exit_air?0x1ae8:formation?0x1b8:flank?0x1ad8:rise?0x368:getup?0x358:fall;
    const float sample=rise_finish?3:radial?(stamp?34:29):exit_air?(stamp?0:12):amplified?(clip==15?(stamp?30:25):(stamp?31:22)):rise?(mirror?1:5):formation?(stamp?10:14):clip==7?4:last_flank?10:flank?(stamp?8:9):ended_fall?47:(heated||finisher)?44:landed?40:clip==1?5:2;
    memcpy(p+0x2f4,&(uint32_t){exit_air?0x103c00:formation?0x4200:flank?0xc3c00:getup?0xd01:0x701},4);p[0x17c3]=(uint8_t)mirror;
    gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
    CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
    memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(raw+0x15f4,&(uint32_t){0x520},4);
    if(flank){
        /* Bind 1AD8 through the actual phase-12 handler, stopping at
         * Step before it can issue an unrelated collision callback. */
        memcpy(player.alias_f0,(float[]){0,0,2},12);memset(actor->view.alias_f0,0,12);
        gh_enemy202_move start={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x22cbc8};
        const gh_enemy_actor_bindings bindings=enemy->b;enemy->b.canonical_rate=NULL;
        gh_actor_motion_status status=gh_enemy202_move_00208be0(&start,enemy,&player,elf,elf_size);
        enemy->b=bindings;
        if(start.frontier!=0x157c18)fprintf(stderr,"pincer bind status%u pc%X state%X\n",status,start.frontier,word(p+0x2f4));
        CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&start.frontier==0x157c18&&word(p+0x2f4)==0xd3c00&&
            m->original_call.complete&&m->original_call.release_previous&&!m->blend_frames&&!m->flags);
    }else{
        gh_actor_motion_call bind={0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),
            word(resource.bytes+row+4),0,exit_air?3:getup?10:5,mirror?2:0,!exit_air)&&
            !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
        p[0x2f6]=exit_air?17:1;
    }
    memcpy(p+0x430,&sample,4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    if(amplified||exit_air){m->b.sound=twin_formation_sound;m->b.sound_context=live.model;}
    const float next_sample=ended_fall||last_flank?sample:sample+1;
    int ended;
    const gh_actor_motion_status step=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
    if(step||(word(p+0x3ac)&0xffffu)!=expected_flags||m->sequence_time!=sample)
        fprintf(stderr,"sampled twin%u clip%u status%u pc%X time%g cursor%X flags%X expected%X\n",
            stamp,clip,step,pc,m->sequence_time,word(p+0x430),word(p+0x3ac),expected_flags);
    CHECK(!step&&ended==(ended_fall||last_flank)&&
        !memcmp(p+0x430,&next_sample,4)&&
        (word(p+0x3ac)&0xffffu)==expected_flags&&m->sequence_time==sample&&p[0x436]==(ended_fall||last_flank));
    if(rise_finish)CHECK(m->motion.offset==word(resource.bytes+0x368)&&
        m->sequence_offset==word(resource.bytes+0x36c)&&m->flags==2u*mirror&&
        m->original_call.flags==2u*mirror&&m->original_call.blend_frames==10&&
        m->original_call.release_previous&&m->sequence_time==3&&
        word(p+0x2f4)==0x10d01u&&(word(p+0x3ac)&0xffffu)==0x208);
    if(last_flank)++p[0x2f6]; /* 22D6B0 precedes the Give test. */
    if(clip==5&&!stamp)CHECK(m->motion.offset==0x22a3c0&&m->sequence_offset==0x22c280&&
        m->flags==2&&m->original_call.flags==2&&m->original_call.release_previous);
    if(ended_fall)memcpy(p+0x2f4,&(uint32_t){0xd01},4); /* 274FE8 selected before 257948 */
    memcpy(p+0x16d4,&(uint32_t){0x08001000},4);memset(p+0x54c,0,4);
    memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x770,0,4);memset(p+0x5b4,0,8);
    memset(p+0x17a4,0,8);memcpy(p+0x17ca,&(uint16_t){7},2);
    if(exit_air){
        p[0x16d4]|=4;
        CHECK(!m->original_call.release_previous&&gh_twin_flank_exit_air(m,p));
    }
    if(flank){
        CHECK(m->motion.offset==0x4e6600&&m->sequence_offset==0x4e7380&&m->original_call.release_previous);
        p[0x16d4]|=4;p[0x1864]=0;
        for(unsigned off=0x1870;off<=0x1884;off+=0x14)
            memcpy(p+off,(uint32_t[]){0,40,0x3e,UINT32_MAX,0},20);
    }
    if(formation){
        CHECK(m->motion.offset==0x1e7580&&m->sequence_offset==0x1e92c0&&m->original_call.release_previous);
        p[0x186a]=2;p[0x1864]=0;
        memcpy(p+0x5f0,(uint32_t[]){amplified?0:21-(unsigned)sample,1,amplified?0:14-(unsigned)sample,1},16);
        if(amplified)memset(p+0x17ca,0,2);
        memset(p+0x17a0,0,4);
    }
    memcpy(bound,p,n);const gh_actor_motion issued=*m;
    static const struct {unsigned clip,stamp,rank,hp,timer,behavior,blocks,index,first,next,recover;} cases[]={
        {0,0,1,520,0,         0x04201002,37,376,2444049418u,1786223899u,0},
        {0,0,1,438,0xbd209300,0x04201002,42,175,4006864138u,3393621522u,1},
        {0,0,1,400,0xbefdb680,0x04201082,42, 99,4006864138u,2123081516u,0},
        {0,1,1,417,0xbe514600,0x04201082,47,376,1548374283u,1581213368u,0},
        {1,0,1,388,0xbefdb680,0x04200082,42,368,4006864138u,1845157677u,0},
        /* Independent positive recovery case using the other twin's MT position. */
        {1,1,1,417,0xbe514600,0x04200082,47,376,1548374283u,1581213368u,1},
        /* turn05 tick 5543 and dodge06 tick 6477 on opposite sides of 274FE8. */
        {2,1,1,407,0xbda61300,0x04201082,45,148,1883600583u,1624267610u,0},
        {3,0,1,244,0xbf1999a0,0x04201082,52,471,1850257890u,1271011927u,0},
        /* 20B668 adds a second chance on the ground. At the same MT
         * position the first roll fails and the next one wins. An
         * airborne contact still consumes only the selector-one draw. */
        {3,0,3,244,0xbf1999a0,0x04201082,52,471,1850257890u,1271011927u,1},
        {2,1,5,407,0xbda61300,0x04201082,45,148,1883600583u,1624267610u,0},
        /* 5E0 at sample 44 in the arena. Repeat both outcomes on the
         * other mirror, including the exact twelve-HP boundary. */
        /* 368 at sample three with 4 HP. Exercise both recovery draws. */
        {20,0,5,4,0,0x04200002,45,148,1883600583u,1624267610u,0},
        {20,0,3,4,0,0x04200002,52,471,1850257890u,1271011927u,1},
        /* 368, sample 3, with 147 ticks left on the stun effect.
         * Both twins can receive this lethal hit on either mirror. */
        {20,0,1,11,0x43130000,0x04200082,45,148,1883600583u,1624267610u,0},
        {20,0,1,11,0x43130000,0x04200082,47,376,1548374283u,1581213368u,0},
        {20,1,1,11,0x43130000,0x04200082,45,148,1883600583u,1624267610u,0},
        {20,1,1,11,0x43130000,0x04200082,47,376,1548374283u,1581213368u,0},
        {21,0,1,11,0x43130000,0x04200082,45,148,1883600583u,1624267610u,0},
        {21,0,1,11,0x43130000,0x04200082,47,376,1548374283u,1581213368u,0},
        {21,1,1,11,0x43130000,0x04200082,45,148,1883600583u,1624267610u,0},
        {21,1,1,11,0x43130000,0x04200082,47,376,1548374283u,1581213368u,0},
        {13,0,5,3,0,0x04201002,45,148,1883600583u,1624267610u,0},
        {13,0,3,3,0,0x04201002,52,471,1850257890u,1271011927u,1},
        {14,1,5,12,0,0x04201002,45,148,1883600583u,1624267610u,0},
        {14,1,3,12,0,0x04201002,52,471,1850257890u,1271011927u,1},
        /* 5E8 sample 44. Power 12 takes 18 HP while Heat is active. */
        {12,1,5,457,0xbda61300,0x04201002,45,148,1883600583u,1624267610u,0},
        {0,1,5,547,0xbda61300,0x04201082,45,230,1883600583u,3139483663u,0},
        /* press03 tick 5556. The two ranks share the original 1-in-6 roll. */
        {0,1,2,395,0xbda61300,0x04201082,45,230,1883600583u,3139483663u,0},
        /* The 5E8 follow-ups in wake, dodge and press. Replay each
         * captured MT cursor, then exercise the other outcome too. */
        {4,0,1,414,0xbd209300,0x04201002,47,172,1548374283u,1947908468u,0},
        {4,0,2,232,0xbf1999a0,0x04201082,52,493,1850257890u,2345407995u,0},
        {4,1,2,359,0xbda61300,0x04201002,46,537, 306218677u,3190310735u,0},
        {4,0,1,438,0xbd209300,0x04201002,42,175,4006864138u,3393621522u,1},
        {4,1,2,438,0xbd209300,0x04201002,42,175,4006864138u,3393621522u,1},
        /* duck47/right tick 5828, then the positive recovery on EM15.
         * The stagger values exercise both sides of zero after binding. */
        {5,0,1,316,0x41200000,0x04200082,47, 16,1548374283u,1649642470u,0},
        {5,1,1,417,0xbe514600,0x04200082,47,376,1548374283u,1581213368u,1},
        /* trade50/right at 6615. Grounded rank 2 takes the same 1-in-8
         * roll. Cover a successful roll and both landed boundaries too. */
        {5,0,2,100,0xbeb91480,0x04200082,54,202,4210877401u,2228633569u,0},
        {1,1,2,417,0xbe514600,0x04200082,47,376,1548374283u,1581213368u,1},
        {2,1,2,407,0xbda61300,0x04201082,45,148,1883600583u,1624267610u,0},
        {3,0,2,244,0xbf1999a0,0x04201082,52,471,1850257890u,1271011927u,0},
        /* 22D8A4, first and last SEQ20 samples. Exercise both
         * outcomes of the original 20DA18 recovery draw. */
        {18,0,5,388,0,0x04200002,38,361,674548117u,2272080683u,0},
        {18,1,2,307,0,0x04200002,42,175,4006864138u,3393621522u,1},
        /* full52/open and isolate hit the two flank actors in 3C00p13. */
        {6,0,1,597,0,0x04300002,36,503,4286278813u,2058033374u,0},
        {6,1,1,597,0,0x04300002,38,361, 674548117u,2272080683u,0},
        {6,1,2,597,0,0x04300002,42,175,4006864138u,3393621522u,1},
        /* The phase-12 C1 stays unmirrored. 253EB8 uses the actor's
         * independent mirror for 5E8 after the interrupted flank. */
        {11,0,3,487,0,0x04300002,36,503,4286278813u,2058033374u,0},
        {11,1,3,487,0,0x04300002,38,361,674548117u,2272080683u,0},
        /* After 26ECD0 the same SEQ31 flank can still take a kick.
         * A live timer does not draw a second recovery roll. */
        {6,1,5,532,0,0x04300002,38,361,674548117u,2272080683u,0},
        {17,0,2,472,0,0x04300002,36,503,4286278813u,2058033374u,0},
        {17,1,2,371,0,0x04300002,38,361,674548117u,2272080683u,0},
        /* Before the movement interval, 20B968 still sees bit 20. */
        {7,0,2,597,0,0x04300002,36,503,4286278813u,2058033374u,0},
        /* full52/side and double interrupt 230F20 after the peer marker. */
        {8,1,2,585,0xbe76e000,0x04200002,37,69,2444049418u,3947723765u,0},
        {8,0,2,453,0,         0x04200002,39,555,314917690u,3624701862u,1},
        /* At 22..31 SEQ100 doubles a normal kick. 20DA18 skips the
         * recovery lottery even when the outgoing Give is still live. */
        {15,0,3,251,0,0x04300002,39,555,314917690u,0,0},
        {15,1,3,251,0,0x04300002,39,555,314917690u,0,0},
        {16,0,3,251,0,0x04200002,39,555,314917690u,0,0},
        {16,1,3,251,0,0x04200002,39,555,314917690u,0,0},
        /* A radial knockdown leaves 360 on the ground with SEQ8.
         * Cover both outcomes of the second draw at rank five. */
        {19,0,5,496,0,0x04200002,52,471,1850257890u,1271011927u,1},
        {19,0,5,496,0,0x04200002,45,148,1883600583u,1624267610u,0},
        {19,1,5,419,0,0x04200002,52,471,1850257890u,1271011927u,1},
        {19,1,5,419,0,0x04200002,45,148,1883600583u,1624267610u,0},
        /* The 46-frame rise at 7714, 7849 and 7498, plus a positive roll. */
        {9,1,2,69,0xbf45cfc0,0x04200002,63,622,2997170856u,334687569u,0},
        {9,1,2,69,0xbd92e780,0x04200002,65,72,2355201254u,633485306u,0},
        {10,1,2,141,0xbf45cfc0,0x04200082,62,98,3842864249u,3609412517u,0},
        {10,0,2,417,0xbe514600,0x04200082,47,376,1548374283u,1581213368u,1}
    };
    for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){
        if(cases[i].stamp!=stamp||cases[i].clip!=clip)continue;
        const unsigned hp=cases[i].hp,recover=cases[i].recover,rank=cases[i].rank;
        const unsigned power=amplified?24:12,loss=(finisher||rise_finish)?hp:heated?18:power;
        gh_game_mt expected;gh_game_mt_seed_0030f2b0(&expected,0xd8a9523du);uint32_t draw;
        for(unsigned j=0;j<cases[i].blocks*624+cases[i].index;j++)
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        CHECK(expected.index==cases[i].index&&expected.words[0]==cases[i].first);
        for(int trial=interrupt?27:radial?25:getup?23:landed?21:clip==0&&i&&!stamp?0:19;trial>=0;--trial){
            memcpy(p,bound,n);*m=issued;entry->resource=resource;live.model->motion_owner=m;
            init->random=expected;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=(uint8_t)heated;
            if(heated)p[0x622]=1;
            uint8_t initial_heat[sizeof(heat)];memcpy(initial_heat,init->heat,sizeof(heat));
            memcpy(p+0x548,&(uint32_t){hp<<16|621},4);memcpy(p+0x17cc,&cases[i].timer,4);
            memcpy(p+0x16d0,&cases[i].behavior,4);
            if(getup||finisher){
                const unsigned prior=radial?90:12;
                memcpy(p+0x17ac,&(uint32_t){hp+prior},4);
                memcpy(p+0x17b4,&prior,4);
            }
            memcpy(body->bytes,packet,sizeof(packet));memset(body->bytes+0x40,0,4);
            memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
            memcpy(body->bytes+0x60,&(uint32_t){3},4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
            init->hitarea_native->last_hit_actors[body->index]=&player;
            if(getup&&!radial&&!rise_finish&&!trial){
                /* Give2A interrupts 358 and 368 without replacing the C1.
                 * Heat suppresses recovery after both grounded draws. */
                memcpy(pre,p,n);
                memcpy(raw+0x2f4,&(uint32_t){0x10800},4);raw[0x1684]=1;
                memcpy(raw+0x15f4,&(uint32_t){0x10},4);init->heat[0x10]=1;
                memcpy(body->bytes+0x46,&(uint16_t){0x2a},2);
                memcpy(body->bytes+0x4c,&(uint32_t){5},4);
                for(unsigned level=1;level<=5;++level){
                    memcpy(p,pre,n);init->random=expected;
                    memcpy(p+0x548,&(uint32_t){91u<<16|621},4);
                    p[0x1700]=level==5?255:(uint8_t)level;
                    const unsigned parity=p[0x1700];
                    gh_game_mt after=expected;
                    for(unsigned j=0;j<(level<3?1u:2u);++j)CHECK(!gh_game_mt_next_0030f348(&after,&draw));
                    gh_enemy202_hit_call pulse={0};
                    CHECK(!gh_enemy202_hit_0020a178(&pulse,enemy,&player,level,&pc)&&!pc&&
                        pulse.phase==5&&pulse.effect==0x2a&&pulse.reacted&&word(p+0x2f4)==0x10d01u&&
                        word(p+0x17ac)==91&&word(p+0x17b4)==5&&(word(p+0x548)>>16)==86&&
                        word(p+0x17a4)==5&&word(p+0x17a8)==5&&p[0x1700]==(uint8_t)(parity+1)&&
                        word(p+0x16fc)==(parity&1u?0x3e860a92u:0xbe860a92u)&&
                        !memcmp(&after,&init->random,sizeof(after))&&m->sequence_time==sample);
                    CHECK(!gh_enemy202_hit_0020a178(&pulse,enemy,&player,level,&pc)&&
                        word(p+0x17a4)==5&&p[0x1700]==(uint8_t)(parity+1)&&!memcmp(&after,&init->random,sizeof(after)));
                    pulse.phase=9;
                    uint8_t *fields[]={p+0x17ac,p+0x41c,p+0x3ac,p+0x17c3,&m->original_call.release_previous};
                    for(unsigned bad=0;bad<sizeof(fields)/sizeof(*fields);bad++){
                        *fields[bad]^=1;
                        CHECK(gh_enemy202_impact_00271810(&pulse,enemy,&player,&pc)&&pc==0x271810&&
                            pulse.phase==9&&!memcmp(&after,&init->random,sizeof(after)));
                        *fields[bad]^=1;
                    }
                    for(unsigned j=0;j<3;++j)CHECK(!gh_game_mt_next_0030f348(&after,&draw));
                    CHECK(!gh_enemy202_impact_00271810(&pulse,enemy,&player,&pc)&&!pc&&pulse.phase==10&&
                        !pulse.impact.bank&&pulse.impact.index==0x40&&pulse.impact.scale==1&&
                        !memcmp(&after,&init->random,sizeof(after)));
                }
                memcpy(p,pre,n);init->random=expected;
                memcpy(init->heat,initial_heat,sizeof(initial_heat));
                memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);raw[0x1684]=0;
                memcpy(raw+0x15f4,&(uint32_t){0x520},4);
                memcpy(body->bytes+0x46,&(uint16_t){0x12},2);
                memcpy(body->bytes+0x4c,&(uint32_t){12},4);
            }
            if(!trial&&(clip==5||clip==4||(flank&&rank==5))){
                p[0x16d1]|=8;
                for(unsigned bad=0;bad<3;bad++){
                    memcpy(p+0x16ec,&(uint32_t){bad==0?0:bad==1?301:252},4);
                    memcpy(p+0x16e8,&(uint32_t){bad==2},4);
                    gh_enemy202_hit_call rejected={0};memcpy(pre,p,n);
                    CHECK(gh_enemy202_hit_0020a178(&rejected,enemy,&player,rank,&pc)&&
                        pc==0x20a7e0&&!rejected.phase&&!memcmp(pre,p,n)&&
                        !memcmp(&expected,&init->random,sizeof(expected)));
                }
                memset(p+0x16e8,0,4);
                if(rank==2){
                    /* The turn flag can survive a get-up or airborne
                     * interruption. Bit one remains outside that path. */
                    p[0x16d4]|=3;
                    gh_enemy202_hit_call rejected={0};memcpy(pre,p,n);
                    CHECK(gh_enemy202_hit_0020a178(&rejected,enemy,&player,rank,&pc)&&
                        pc==0x20a7e0&&!rejected.phase&&!memcmp(pre,p,n)&&
                        !memcmp(&expected,&init->random,sizeof(expected)));
                    p[0x16d4]^=2;
                }
            }
            if(trial==1)body->bytes[0x44]++;
            if(trial==2)body->bytes[0x4c]++;
            if(trial==3)body->bytes[0x60]=1;
            if(trial==4)m->original_call.release_previous=(uint8_t)exit_air;
            if(trial==5)m->original_call.blend_frames=m->blend_frames=exit_air?5:3;
            if(trial==6)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x5f4);
            if(trial==7)++entry->resource.source.generation;
            if(trial==8)m->b.borrowed_resource_handle=1;
            if(trial==9)m->sequence_time++;
            if(trial==10){m->sequence_time=formation?9:rise?26:getup?44:13;memcpy(p+0x41c,&m->sequence_time,4);}
            if(trial==11)p[0x17b8]=2;
            if(trial==12)p[0x2f7]=1;
            if(trial==13)p[0x17c3]^=flank||exit_air?2:1;
            if(trial==14)memcpy(p+0x54a,&(uint16_t){hp==12?11:12},2);
            if(trial==15)memcpy(p+0x17cc,&(uint32_t){0x7fc00000},4);
            if(trial==16)p[0x16d5]^=4;
            if(trial==17)live.model->motion_owner=NULL;
            if(trial==19)p[0x640]^=1;
            if(trial==20)p[0x436]^=1;
            if(trial==21&&getup)m->original_call.blend_frames=5;
            if(trial==21&&landed){m->sequence_time=33;memcpy(p+0x41c,&m->sequence_time,4);}
            if(trial==21&&flank)p[0x1874]++;
            if(trial==21&&formation)p[0x5f4]=0;
            if(trial==21&&exit_air)m->original_call.candidate_offset++;
            if(trial==22)p[exit_air?0x430:formation?0x5fc:flank?0x188c:0x17ac]++;
            if(trial==24&&radial)p[0x430]^=1;
            else if(trial==24)p[exit_air?0x3ad:0x1864]=1;
            if(trial==27&&exit_air){m->sequence_time=13;memcpy(p+0x41c,&m->sequence_time,4);memcpy(p+0x430,&(float){14},4);}
            if(trial==25)p[0x16d4]^=4;
            if(trial==26)p[0x16d2]^=0x10;
            if(trial==27&&formation)p[0x5f8]++;
            if(trial==27&&flank){m->sequence_time=clip==7?5:4;memcpy(p+0x41c,&m->sequence_time,4);}
            if(trial==23){m->flags^=2;m->original_call.flags=m->flags;}
            memcpy(pre,p,n);gh_enemy202_hit_call call={0};
            /* The 5E0/5E8 hit crosses the pressure threshold before the
             * recovery draw. Suspend both original sound requests. */
            if(!trial&&rank>=3&&(!clip||clip==2||heated||finisher||rise_finish)){
                arena_front_probe probe={.entry=entry};
                m->b.sound=arena_pressure_sound;m->b.sound_context=&probe;
                memcpy(p+0x16e8,&(uint32_t){185},4);memset(p+0x16ec,0,4);
                for(unsigned cue=0;cue<2;cue++){
                    const gh_actor_motion_status sound=gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc);
                    if(sound!=GH_ACTOR_MOTION_CALLEE||pc!=0x2cba48||probe.calls!=cue*2+1)
                        fprintf(stderr,"ground sound clip%u cue%u status%d pc%X phase%u calls%u hp%u points%u\n",
                            clip,cue,sound,pc,call.phase,probe.calls,word(p+0x548)>>16,word(p+0x16e8));
                    CHECK(sound==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&probe.calls==cue*2+1&&word(p+0x16e8)==205&&!word(p+0x16ec)&&
                        (word(p+0x548)>>16)==hp-loss&&!memcmp(&expected,&init->random,sizeof(expected)));
                    const gh_enemy202_hit_call pending=call;
                    for(unsigned bad=0;bad<4;bad++){
                        if(!bad)call.pressure_sound.program++;
                        if(bad==1)m->original_call.release_previous=0;
                        if(bad==2)++p[0x17b4];
                        CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player,bad==3?2:rank,&pc)&&
                            probe.calls==cue*2+1&&word(p+0x16e8)==205&&!word(p+0x16ec)&&
                            (word(p+0x548)>>16)==hp-loss&&!memcmp(&expected,&init->random,sizeof(expected)));
                        call=pending;m->original_call.release_previous=1;p[0x17b4]=12;
                    }
                }
                init->random.index=626;
                CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&pc==0x31cfe0&&
                    call.phase==3&&probe.calls==4&&word(p+0x16ec)==300&&!word(p+0x16e8));
                m->b=issued.b;
            }
            if(!trial&&!amplified)init->random.index=626; /* Pause after damage, before either recovery draw. */
            gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player,trial==18?6:rank,&pc);
            if(trial){
                if(!status||call.phase)fprintf(stderr,"EM14 air trial%d pc%X phase%u\n",trial,pc,call.phase);
                CHECK(status&&!call.phase&&!memcmp(pre,p,n)&&!memcmp(initial_heat,init->heat,sizeof(heat))&&
                    !memcmp(&expected,&init->random,sizeof(expected)));
                continue;
            }
            uint8_t gained[sizeof(heat)];memcpy(gained,init->heat,sizeof(gained));
            if(amplified){
                CHECK(!status&&!pc&&call.phase==5&&word(p+0x17ac)==hp&&word(p+0x17b4)==power&&
                    !memcmp(&expected,&init->random,sizeof(expected)));
            }else{
                if(pc!=0x31cfe0)fprintf(stderr,"EM14 air pc%X phase%u selectors%X/%X\n",
                    pc,call.phase,word(p+0x17b8),word(p+0x17bc));
                CHECK(status&&pc==0x31cfe0&&call.phase==3&&word(p+0x17ac)==hp&&
                    word(p+0x17b4)==12&&(word(p+0x548)>>16)==hp-loss);
                init->random=expected;++p[0x17b4];
                CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&pc==0x20a7e0&&call.phase==3&&
                    !memcmp(&expected,&init->random,sizeof(expected)));--p[0x17b4];
                CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&draw==cases[i].next);
                unsigned success=ground?(draw&7u)==0:draw%6==0;
                if(ground&&rank>=3){
                    CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
                    success|=draw%3u==0;
                }
                /* 20B630 consumes the roll even when 26F120's stun
                 * timer prevents restoring the previous HP. */
                float cooldown;memcpy(&cooldown,&cases[i].timer,4);
                CHECK((success&&(!ground||cooldown<=0))==recover);
            }
            CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&call.phase==5&&call.reacted==!recover&&
                word(p+0x2f4)==(ground?(recover?0x1401u:0x701u):(recover?0x901u:interrupt?0x701u:0x10701u))&&(word(p+0x548)>>16)==(recover?hp:hp-loss)&&
                word(p+0x54c)==(recover?(ground?0x40a00000u:0x40000000u):0x40400000u)&&word(p+0x17a4)==power&&word(p+0x17a8)==power&&
                !memcmp(&issued,m,sizeof(issued))&&!memcmp(gained,init->heat,sizeof(gained)));
            if(recover)CHECK(word(p+0x17c4)==UINT32_MAX&&!(word(p+0x17c8)&0xffffu)&&!p[ground?0x1866:0x1867]);
            memcpy(pre,p,n);
            CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&!memcmp(pre,p,n)&&
                !memcmp(&expected,&init->random,sizeof(expected)));
            if(!recover){
                /* 208E84 draws even while +17CC prevents further buildup. */
                float stagger;memcpy(&stagger,&cases[i].timer,4);
                CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
                    word(p+0x5b4)==(stagger>0?0u:(amplified?45u:15u)<<(draw&1))&&!memcmp(&expected,&init->random,sizeof(expected)));
                for(unsigned j=0;j<3;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
                call.phase=9;
                CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&call.phase==10&&
                    call.impact.bank==(heated?0u:0x58u)&&call.impact.index==(heated?0x40u:amplified?0x12u:0x10u)&&!call.impact.heat_after_critical&&
                    !gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
            }else if(!ground)CHECK(!check_twin_air(enemy,&player,elf,elf_size,effects,disc,
                !stamp&&(!clip||formation)?owner:NULL,formation,owner));
            printf("PASS EM%02X %zX SEQ%X HP%u to%u state%X next%u rank%u, damage and MT verified\n",
                0x14+stamp,row,expected_flags,hp,word(p+0x548)>>16,word(p+0x2f4),cases[i].next,rank);
            if(radial&&recover){
                /* A successful 20B630 refunds twelve and selects 620
                 * without waiting for the end of the old 360. */
                for(unsigned bad=0;bad<4;bad++){
                    uint8_t *field[]={p+0x430,p+0x3ac,p+0x17ac,p+0x17b4};
                    gh_enemy202_move rejected={.stage=8,.player_aux_698_known=1};
                    *field[bad]^=1;
                    CHECK(gh_enemy202_move_00208be0(&rejected,enemy,&player,elf,elf_size)&&
                        rejected.frontier==0x24c0f0&&!rejected.state1_phase&&
                        !memcmp(&expected,&init->random,sizeof(expected)));
                    *field[bad]^=1;
                }
                gh_enemy202_move flip={.stage=8,.player_aux_698_known=1};
                const gh_enemy_actor_bindings bindings=enemy->b;
                enemy->b.canonical_rate=NULL;
                CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
                for(unsigned retry=0;retry<2;retry++){
                    CHECK(gh_enemy202_move_00208be0(&flip,enemy,&player,elf,elf_size)&&
                        flip.frontier==0x157c18&&flip.pending_ai_pc==0x259a88&&
                        m->motion.offset==word(resource.bytes+0x620)&&m->sequence_offset==word(resource.bytes+0x624)&&
                        m->flags==2*(draw&1u)&&m->blend_frames==3&&p[0x17c3]==(draw&1u)&&
                        !memcmp(&expected,&init->random,sizeof(expected)));
                }
                enemy->b=bindings;
            }
            if((ground||interrupt)&&!recover){
                /* The next Move must rebind the fall. Pause at the missing
                 * effect owner after C1 and check the new call on retry. */
                memcpy(player.alias_f0,(float[]){0,0,2},12);
                memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);
                for(unsigned bad=0;bad<7;bad++){
                    gh_enemy202_move probe={.stage=8,.player_aux_698_known=1};
                    if(!bad)m->original_call.release_previous=(uint8_t)exit_air;
                    if(bad==1)m->original_call.blend_frames=m->blend_frames=getup?5:10;
                    if(bad==2)m->sequence_time=heated||finisher?43:44;
                    if(bad==3)++entry->resource.source.generation;
                    if(bad==4)++body->bytes[0x44];
                    if(bad==5)++p[0x3ac];
                    if(bad==6)p[0x17c3]^=flank||exit_air?2:1;
                    CHECK(gh_enemy202_move_00208be0(&probe,enemy,&player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
                        probe.frontier==0x24c0f0&&!probe.state1_phase&&!probe.substate67_motion.active&&
                        !memcmp(&expected,&init->random,sizeof(expected)));
                    *m=issued;entry->resource=resource;
                    if(bad==4)--body->bytes[0x44];
                    if(bad==5)--p[0x3ac];
                    if(bad==6)p[0x17c3]^=flank||exit_air?2:1;
                }
                /* Start at TIMERS for the landed cases. 20905C clears
                 * the preceding fall's 1000 before the 24C0F0 dispatch. */
                gh_enemy202_move move={.stage=landed||interrupt?3:8,.player_aux_698_known=1};
                for(unsigned retry=0;retry<2;retry++){
                    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
                        move.frontier==0x2a8608&&move.state1_phase==8&&move.pending_ai_pc==0x253de8&&
                        (!landed||(word(p+0x1754)==0x41200000u&&word(p+0x16d0)==(heated||finisher?0x04201002u:0x04201082u)))&&
                        move.substate67_motion.complete&&move.reaction_resource_offset==fall&&
                        m->motion.offset==word(resource.bytes+fall)&&m->sequence_offset==word(resource.bytes+fall+4)&&
                        m->blend_frames==5&&m->flags==2*mirror&&p[0x17c3]==mirror&&m->original_call.release_previous&&
                        !memcmp(&expected,&init->random,sizeof(expected)));
                }
                printf("PASS EM%02X %zX interrupted -> 0701p0, rebound %zX, effect retry and seven refusals\n",
                    0x14+stamp,row,fall);
            }
        }
    }
    if(last_flank){
        /* Bind the successor, then reproduce the wall branch after
         * the two frame-zero effects have been queued. */
        memcpy(p,bound,n);*m=issued;live.model->motion_owner=m;
        gh_actor_motion_call next={0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&next,m,&m->b,word(resource.bytes+0x1ae0),
            word(resource.bytes+0x1ae4),0,0,0,0)&&!gh_actor_motion_call_step_002a8578(&next)&&next.complete);
        p[0x2f6]=15;
        CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
              (word(p+0x3ac)>>16)==2&&p[0x3b1]==0x34&&p[0x3bd]==0x4f);
        p[0x2f6]=16;
        CHECK(gh_twin_blocked_lunge(m,p));
        for(unsigned i=0;i<2;i++){
            gh_enemy202_move move={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x22cbc8,
              .enemy=enemy,.runtime={.entry=entry,.motion=m},.death_effect_cursor=i,.impact_bindings=*effects};
            move.impact_bindings.work=NULL;
            uint8_t *bad[]={p+0x3b1+12*i,p+0x3b8+12*i,p+0x3c5,p+0x436,&m->original_call.release_previous};
            for(unsigned j=0;j<sizeof(bad)/sizeof(*bad);j++){
                *bad[j]^=1;
                const gh_actor_motion_status result=gh_enemy_sequence_effects_0014fb48(&move);
                if(result!=GH_ACTOR_MOTION_UNSUPPORTED||move.frontier!=0x14fb48||
                   move.death_effect_create.active||move.death_effect_cursor!=i)
                    fprintf(stderr,"lunge negative index %u field %u status %u pc %X active %u cursor %u\n",
                        i,j,result,move.frontier,move.death_effect_create.active,move.death_effect_cursor);
                CHECK(result==GH_ACTOR_MOTION_UNSUPPORTED&&
                      move.frontier==0x14fb48&&!move.death_effect_create.active&&move.death_effect_cursor==i);
                *bad[j]^=1;
            }
            CHECK(gh_enemy_sequence_effects_0014fb48(&move)&&move.frontier==0x306528&&
                  move.death_effect_create.active&&move.death_effect_cursor==i&&
                  move.death_effect_create.request.index==(i?0x4f:0x34));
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
    for(unsigned stamp=0;stamp<2;stamp++)for(unsigned getup=0;getup<2;getup++)
        CHECK(!check_r103_twin_fall_clip(owner,init,stamp,getup,elf,elf_size,effects,disc));
    CHECK(!check_r103_twin_fall_clip(owner,init,1,2,elf,elf_size,effects,disc));
    CHECK(!check_r103_twin_fall_clip(owner,init,1,12,elf,elf_size,effects,disc));
    for(unsigned stamp=0;stamp<2;stamp++)
        CHECK(!check_r103_twin_fall_clip(owner,init,stamp,13+stamp,elf,elf_size,effects,disc));
    CHECK(!check_r103_twin_fall_clip(owner,init,0,3,elf,elf_size,effects,disc));
    for(unsigned stamp=0;stamp<2;stamp++)for(unsigned mirror=0;mirror<2;mirror++)
        CHECK(!check_r103_twin_fall_clip(owner,init,stamp,20+mirror,elf,elf_size,effects,disc));
    for(unsigned stamp=0;stamp<2;stamp++)for(unsigned clip=15;clip<=19;clip++)
        CHECK(!check_r103_twin_fall_clip(owner,init,stamp,clip,elf,elf_size,effects,disc));
    for(unsigned stamp=0;stamp<2;stamp++)for(unsigned clip=4;clip<=11;clip++){
        if(clip==9&&!stamp)continue;
        if(clip==7&&stamp)continue;
        CHECK(!check_r103_twin_fall_clip(owner,init,stamp,clip,elf,elf_size,effects,disc));
    }
    return 0;
}
