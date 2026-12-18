/* First and second Square can be published before the attacker enters
 * a sidestep. Replay the retained contact against the two actual C1s.
 * 16EC is already counting down. 173C controls the frontal recovery. */
static gh_actor_motion_status grab_sequence_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 gh_sequence_sound_proof proof;
 CHECK(cue->model==context&&gh_actor_motion_sequence_sound_proof(cue,&proof)&&
  proof.resource_bytes>=0x1b58&&proof.record_index==2&&!cue->bank&&cue->program==0xaa&&
  word(cue->sequence_record)==0x00aa0013u&&proof.sequence_offset==word(proof.resource+0x1b54));
 *handle=0;*pc=0;
 return GH_ACTOR_MOTION_OK;
}

/* A retained Give07 can hit a swinging twin and the other twin in
 * 257948 on consecutive frames. Check each actor's own damage and draws. */
static const struct twin_square_case {
 unsigned row,action,skill,power,points,flags,player;
 float sample;
} twin_squares[]={
 /* A normal-speed thrust interrupted at the first active sample.
  * The second Give07 arrives during the resulting front recoil. */
 {0x1b40,0x01011700,0,3,20,0x901,0x10b00,23},
 {0x1b40,0x11700,0,3,20,0x901,0xb00,24},
 {0x10cc,0x10800,4,4,20,0,0x10b00,0},
 {0x10d4,0x10800,4,4,20,0,0x10b00,0},
 {0x1248,0x10101,4,4,25,0,0x10b00,13},
 /* Opening punches and the two already published sidesteps. */
 {0x18c,0x11500,0,3, 0,0x800,0x10b00,9.6f},
 {0x18c,0x11500,0,3, 0,0x800,0x02010600,8.4f},
 {0x12c,0x11500,4,4, 5,0x800,0x10b00,2.5f},
 {0x150,0x11500,10,4,10,0x880,0xb00,9},
 {0x150,0x11500,10,4,10,0x880,0x02010600,9},
 {0x150,0x11500,10,4,10,0x880,0x03010600,9},
 {0x1b24,0x11600,4,4,5,0x800,0x10b00,2},
 /* The first two get-up hits take the recovery and decline branches. */
 {0x368,0x10d01,29,4,20,0x208,0x10b00,15},
 {0x368,0x10d01,10,4,20,0x208,0xb00,15},
 {0x368,0x10d01,10,4,20,0x208,0x03000600,15},
 {0x368,0x10d01,13,6,25,0,0x10b00,34},
 /* Front recoil and the following evade or guard. */
 {0x1250,0x10101,0,3,55,0,0xb00,30},
 {0xec,0x01010a00,4,4,60,0,0x10b00,1.3f},
 {0x1b80,0x01016900,4,4,60,0,0x10b00,13},
};

static int check_twin_swing_square(gh_enemy_actor *enemy,gh_title_player_view *player,
 unsigned stamp,const struct twin_square_case *c,int restore)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_object_view r=entry->resource;
 uint8_t *p=entry->object.view.bytes,*packet=enemy->hitareas.units[0].bytes;
 const unsigned row=c->row,action=c->action,power=c->power,skill=c->skill,points=c->points,flags=c->flags;
 const int rise=flags==0x208,late=power==6,guard=row==0x1b80;
 const int thrust=row==0x1b40,front=row==0x1248;
 const int turn=row==0x10cc||row==0x10d4;
 const unsigned rank=thrust||front||turn?3:5;
 const unsigned blend=turn?5:row==0x1250||front?2:(row==0xec||guard||thrust)?3:10;
 const float sample=row==0x18c&&stamp?8.4f:c->sample;
 gh_actor_motion_call bind={0};
 memcpy(p+0x2f4,&(uint32_t){action&~0x10000u},4);p[0x17c3]=0;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+((flags&0x800)&&!thrust?8:4)),0,blend,row==0xec?0x40:0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x430,&sample,4);
 uint32_t pc=0;int ended=0;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&word(p+0x2f4)==action&&(word(p+0x3ac)&0xffffu)==flags);
 memcpy(p+0x548,&(uint32_t){594u<<16|621},4);
 memcpy(p+0x5a8,&(float){1},4);memset(p+0x17cc,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x16d0,&(uint32_t){thrust?0x04300002:guard?0x04202402:0x04200002},4);
 memcpy(p+0x16d4,&(uint32_t){turn?0x08001001:(flags&0x800)&&!thrust?0x08001400:0x08001000},4);
 if(thrust||front){
    memcpy(p+0x5fc,&(uint32_t){thrust?1:0},4);
    memcpy(p+0x17ac,&(uint32_t){thrust?606:600},4);
    memcpy(p+0x17b4,&(uint32_t){thrust?12:6},4);
    memset(p+0x17ca,0,2);
    memcpy(init->heat,(float[]){120,22,22,120},16);
 }
 memcpy(p+0x16e8,&points,4);memset(p+0x16ec,0,4);
 memcpy(p+0x17b8,&(uint32_t){0x01020101},4);p[0x17bf]=0;p[0x17c1]=0;
 memcpy(player->bytes+0x2f4,&c->player,4);
 memcpy(player->bytes+0x5e8,&skill,4);
 memcpy(packet+0x44,&(uint32_t){late?0x7000a:0x70064},4);memcpy(packet+0x4c,&power,4);
 /* 20CEE8 selects 0A00 on a low-five-bit 3. Grounded Give07 takes
  * the two earlier 20B630 rolls and skips that standing probe. */
 unsigned seed;
 gh_game_mt expected;
 for(seed=1;seed<4096;seed++){
    uint32_t a,b;
    gh_game_mt_seed_0030f2b0(&expected,seed);
    CHECK(!gh_game_mt_next_0030f348(&expected,&a));
    if(!rise){if((a&31u)==3)break;}
    else{
      CHECK(!gh_game_mt_next_0030f348(&expected,&b));
      if((!(a&7u)||b%3u==0)==restore)break;
    }
 }
 CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&init->random,seed);
 /* With no guard timer, 20B140 restores HP and selects 6F00 before CD00. */
 /* An active SEQ100 skips the standing counter draws entirely. */
 if(guard||thrust)expected=init->random;
 const gh_game_mt before=init->random;
 const gh_actor_motion issued=*m;
 const int step=(c->player>>24)>=2;
 for(unsigned fault=0;fault<(step||thrust||turn?8u:5u);fault++){
    gh_enemy202_hit_call bad={0};
    if(fault==0)m->original_call.release_previous=0;
    if(fault==1)entry->resource.source.generation++;
    if(fault==2)m->sequence_time+=1;
    if(fault==3)packet[0x44]++;
    if(fault==4)p[0x17c3]^=1;
    if(fault==5)player->bytes[0x2f6]=2;
    if(fault==6)player->bytes[0x2f7]=1;
    if(fault==7)player->bytes[0x5e8]=skill?0:10;
    CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,rank,&pc)&&!bad.phase&&
       (word(p+0x548)>>16)==594&&word(p+0x16e8)==points&&
       !memcmp(&init->random,&before,sizeof(before)));
    memcpy(player->bytes+0x2f4,&c->player,4);
    memcpy(player->bytes+0x5e8,&skill,4);
    *m=issued;entry->resource=r;packet[0x44]=late?10:100;p[0x17c3]=0;
 }
 gh_enemy202_hit_call hit={0};
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&!pc&&hit.phase==5);
 const unsigned next=thrust?0x101u:guard?0x6f00u:rise?(restore?0x1401u:action):0xa00u;
 if(word(p+0x2f4)!=next||memcmp(&expected,&init->random,sizeof(expected)))
    fprintf(stderr,"twin Square stamp%u row%x state%x want%x hp%u points%u rng%u want%u\n",
       stamp,row,word(p+0x2f4),next,word(p+0x548)>>16,word(p+0x16e8),init->random.index,expected.index);
 const unsigned remaining=thrust?588u:restore?594u:590u;
 CHECK(word(p+0x2f4)==next&&
    (word(p+0x548)>>16)==remaining&&word(p+0x17ac)==594&&
    word(p+0x17b4)==(thrust?2*power:power)&&word(p+0x16e8)==points+5&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 if(!restore){
    CHECK(gh_twin_rise_damage(p,4)&&!gh_twin_rise_damage(p,5)&&gh_twin_getup_damage(p));
    p[0x17ac]^=1;CHECK(!gh_twin_getup_damage(p));p[0x17ac]^=1;
 }
 const uint32_t retained_heat=word(init->heat+4);
 if(thrust||front){
    const int easy=!(word(entry->b.save.bytes+0x14)&0x4000000u)&&!entry->b.save.bytes[0x1f];
    const float gauge=thrust?(easy?28.0f:26.8f):(easy?23.0f:22.8f);
    CHECK(!memcmp(init->heat+4,&gauge,4)&&!memcmp(init->heat+8,&gauge,4));
 }
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&
    (word(p+0x548)>>16)==remaining&&word(init->heat+4)==retained_heat&&
    word(p+0x16e8)==points+5&&!memcmp(&expected,&init->random,sizeof(expected)));
 return 0;
}

/* The same thrust can be interrupted by either Roulette attack. */
enum twin_roulette_pose { TWIN_THRUST, TWIN_THRUST_END, TWIN_FAST_THRUST, TWIN_STRIDE, TWIN_TURN, TWIN_STRIDE_MISS, TWIN_IDLE };

static int check_twin_roulette(gh_enemy_actor *enemy,gh_title_player_view *player,
 unsigned mirror,int radial,enum twin_roulette_pose pose)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 const uint8_t *r=entry->resource.bytes;
 uint8_t *p=entry->object.view.bytes,*packet=enemy->hitareas.units[0].bytes,*a=player->bytes;
 const int idle=pose==TWIN_IDLE,miss=pose==TWIN_STRIDE_MISS,fast=pose==TWIN_FAST_THRUST;
 const int stride=pose==TWIN_STRIDE||miss,turn=pose==TWIN_TURN,moving=stride||turn||idle;
 const int recovery=pose!=TWIN_THRUST&&!fast;
 const size_t motion=idle?0x10a8:turn?0x10b0:stride?0x10c0:0x1b40;
 const size_t sequence=moving?motion+4:recovery||fast?0x1b48:0x1b44;
 const unsigned rank=recovery||fast?5:3,hp=idle||fast?586:miss?509:recovery?521:621;
 const uint32_t action=idle?0x10000u:turn?0x30000u:stride?0x10600u:recovery?0x01011700u:0x11700u;
 memcpy(p+0x2f4,&(uint32_t){action&~0x10000u},4);p[0x17c3]=(uint8_t)mirror;
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+motion),
   word(r+sequence),0,moving?10:3,mirror*2,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=turn?3:1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 const float sample=idle?0x1.7ffff2p+2f:miss?0x1.f7ae3ep+4f:fast?0x1.02d0e6p+4f:
     turn?0.3f:stride?22.48f:recovery?35.5679855f:17.880016f;
 memcpy(p+0x430,&sample,4);
 uint32_t pc=0,draw;int ended=0;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    (word(p+0x3ac)&0xffff)==(recovery?0:0x800));
 memcpy(p+0x548,&(uint32_t){hp<<16|621},4);
 memcpy(p+0x16d0,&(uint32_t){moving?0x04200402:0x04200002},4);
 memcpy(p+0x16d4,&(uint32_t){recovery?0x08001000:0x08001400},4);
 const unsigned points=miss?120:idle||fast?60:recovery?80:0;
 memcpy(p+0x16e8,&points,4);memset(p+0x16ec,0,4);memset(p+0x17ca,0,2);
 memcpy(p+0x5fc,&(uint32_t){recovery&&!miss},4);
 memcpy(p+0x5a8,&(float){1},4);memset(p+0x17cc,0,4);
 const uint32_t power=radial?90:50,effect=radial?0x1c:0x22;
 const uint16_t program=radial?0x123:10;
 memcpy(a+0x2f4,&(uint32_t){radial?0x11900:0x12000},4);memcpy(a+0x5e8,&(uint32_t){29},4);a[0x1684]=1;
 for(unsigned i=0;i<2;i++){
    memcpy(a+0x1660+4*i,&(uint32_t){radial?0xe:0x16},4);memcpy(a+0x1668+4*i,&power,4);
    memcpy(a+0x1670+4*i,&effect,4);memset(a+0x1678+4*i,0,4);
    memcpy(a+0x1680+2*i,&program,2);
 }
 memcpy(packet+0x44,&(uint32_t){effect<<16|program},4);memcpy(packet+0x4c,&power,4);
 memcpy(init->heat,&(float[]){120,20,20},12);
 gh_game_mt expected=init->random;
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 const unsigned offsets[]={0x3ad,0x17ba,0x17bc,0x17c3,0x5fc,0x41c,0x16d5};
 for(unsigned i=0;i<14;i++){
    gh_enemy202_hit_call bad={0};
    uint8_t *changed=i<7?p+offsets[i]:i==7?a+0x166c:i==8?packet+0x4c:i==12?packet+0x44:i==13?a+0x1660:NULL;
    const unsigned delta=stride&&i==4?2:1;
    if(changed)*changed^=delta;
    if(i==9)p[0x16e8]=181;
    if(i==10)m->original_call.candidate_offset++;
    CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,i==11?1:rank,&pc)&&!bad.phase&&
        word(p+0x2f4)==action&&(word(p+0x548)>>16)==hp&&!p[0x17ca]&&
        !memcmp(heat,init->heat,sizeof(heat))&&!memcmp(&expected,&init->random,sizeof(expected)));
    if(changed)*changed^=delta;
    if(i==9)p[0x16e8]=(uint8_t)points;
    if(i==10)m->original_call.candidate_offset--;
 }
 const int easy=!(word(entry->b.save.bytes+0x14)&0x4000000u)&&!entry->b.save.bytes[0x1f];
 const float gauge=radial?(easy?23.75f:23.0f):20.0f;
 gh_enemy202_hit_call hit={0};
 for(unsigned i=0;i<2;i++)CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&hit.reacted&&
    hit.phase==5&&hit.effect==effect&&word(p+0x2f4)==(radial?0x02000801u:1u)&&(word(p+0x548)>>16)==hp-power&&
    word(p+0x17ac)==hp&&word(p+0x17b4)==power&&word(p+0x16e8)==points+20&&
    word(p+0x54c)==(radial?0x41700000u:0x40400000u)&&
    !memcmp(init->heat+4,&gauge,4)&&!memcmp(init->heat+8,&gauge,4)&&
    (radial||!memcmp(heat,init->heat,sizeof(heat)))&&!memcmp(&expected,&init->random,sizeof(expected)));
 /* The previous sample remains attached during stun and impact. */
 p[0x5fc]^=stride?2:1;
 CHECK(gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&pc==0x208f34&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 p[0x5fc]^=stride?2:1;
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 const unsigned stun=word(p+0x5b4)+(15u<<(draw&1));
 CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==stun&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 const unsigned manager=word(init->enemies+0x514);
 memcpy(init->enemies+0x514,&(uint32_t){2},4);hit.phase=9;
 ++m->original_call.candidate_offset;
 CHECK(gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==9&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 --m->original_call.candidate_offset;
 for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 for(unsigned i=0;i<2;i++)CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&
    hit.phase==10&&!hit.impact.bank&&hit.impact.index==0xc&&!memcmp(&expected,&init->random,sizeof(expected)));
 memcpy(init->enemies+0x514,&manager,4);
 if(radial){
    CHECK(gh_enemy_twin_radial_post(enemy,player));
    if(!recovery){
        memcpy(p+0x16d4,&(uint32_t){word(p+0x16d4)&0xffb1dbbbu},4);
        CHECK(gh_enemy_twin_radial_post(enemy,player));
        p[0x5fc]=1;CHECK(!gh_enemy_twin_radial_post(enemy,player));p[0x5fc]=0;
    }
    if(moving){
        /* The 2090C4 Move mask drops the movement bit before 24C0F0. */
        memcpy(p+0x16d0,&(uint32_t){word(p+0x16d0)&0x77288b82u},4);
        CHECK(gh_enemy_twin_radial_post(enemy,player));
        m->sequence_offset=m->original_call.candidate_offset=word(r+0x10c8);
        CHECK(!gh_enemy_twin_radial_post(enemy,player));
        m->sequence_offset=m->original_call.candidate_offset=word(r+sequence);
    }
    p[0x17b4]^=1;CHECK(!gh_enemy_twin_radial_post(enemy,player));p[0x17b4]^=1;
    /* Both branches take their last airborne sample after changing phase. */
    for(unsigned phase=1;phase<=5;phase+=2){
        const size_t row=phase==1?0x5b8:phase==3?0x5c0:0x5c8;
        p[0x2f6]=(uint8_t)(phase-1);bind=(gh_actor_motion_call){0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
            word(r+row),word(r+row+4),0,3,mirror*2,1)&&
            !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
        p[0x2f6]=(uint8_t)phase;
        CHECK(gh_actor_motion_bound_twin_radial(m));
        p[0x17b4]^=1;CHECK(!gh_actor_motion_bound_twin_radial(m));p[0x17b4]^=1;
        ++m->original_call.candidate_offset;CHECK(!gh_actor_motion_bound_twin_radial(m));
        --m->original_call.candidate_offset;
        p[0x17c3]^=1;CHECK(!gh_actor_motion_bound_twin_radial(m));p[0x17c3]^=1;
        p[0x2f6]=phase==1?3:1;CHECK(!gh_actor_motion_bound_twin_radial(m));
        if(phase==1){
            p[0x2f6]=4;CHECK(gh_actor_motion_bound_twin_radial(m));
            p[0x2f6]=2;CHECK(gh_actor_motion_bound_twin_radial(m));
            p[0x434]|=8;
            CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
        }
    }
 }
 return 0;
}

static int check_pressured_twin_square(gh_enemy_actor *enemy,gh_title_player_view *player,
 unsigned rank,unsigned mirror,int guard,int timed)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes,*packet=enemy->hitareas.units[0].bytes;
 const gh_object_view r=entry->resource;
 const unsigned row=guard?0x1b80:0x1b4c,step=guard||rank<5?4:8,power=guard?4:3;
 const uint32_t action=guard?0x01016900u:0x14b00u;
 uint32_t pc=0;
 memcpy(p+0x2f4,&(uint32_t){action&~0x10000u},4);p[0x17c3]=(uint8_t)mirror;
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+step),0,guard?3:10,mirror?2:0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 memcpy(p+0x430,&(float){guard?12.0f:rank==5?19.5f:20.0f},4);
 int ended=0;
 m->b.sound=grab_sequence_sound;m->b.sound_context=m->b.model;
 const gh_actor_motion_status step_status=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
 if(step_status||ended||word(p+0x2f4)!=action||(word(p+0x3ac)&0xffffu))
  fprintf(stderr,"square setup rank%u row%x state%x step%d pc%08X flags%x\n",rank,row,word(p+0x2f4),step_status,pc,word(p+0x3ac));
 CHECK(!step_status&&!ended&&!(word(p+0x3ac)&0xffffu)&&word(p+0x2f4)==action);
 memcpy(p+0x548,&(uint32_t){523u<<16|621},4);
 memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x5a8,&(float){1},4);memcpy(p+0x600,&(float){guard?6:0},4);
 memcpy(p+0x16d0,&(uint32_t){guard?0x04202c02u:0x04200802u},4);
 memcpy(p+0x16d4,&(uint32_t){guard?0x08001000u:0x08001400u},4);
 memcpy(p+0x16ec,&(uint32_t){guard?92:105},4);memset(p+0x16e8,0,4);
 memcpy(p+0x173c,&(float){timed?8:0},4);
 memcpy(p+0x17b8,&(uint32_t){0x01020101},4);p[0x17bf]=3;p[0x17c1]=0;
 memcpy(player->bytes+0x2f4,&(uint32_t){guard?(mirror?0x03010600:0x10b00):0xb00},4);
 memcpy(player->bytes+0x5e8,&(uint32_t){guard?4:0},4);
 memcpy(packet+0x44,&(uint32_t){0x70064},4);memcpy(packet+0x4c,&power,4);
 arena_front_probe cue={entry,0};
 m->b.sound=arena_front_sound;m->b.sound_context=&cue;
 gh_game_mt expected;
 uint32_t draw=0;
 if(guard){
  expected=init->random;
  if(timed)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 }else{
  /* Decline 20CEE8, reach threshold at 20D140 and select 274238.
   * 274310 only consumes a jitter word below rank five. */
  unsigned seed;
  for(seed=1;seed<4096;seed++){
   uint32_t first,threshold;
   gh_game_mt_seed_0030f2b0(&expected,seed);
   CHECK(!gh_game_mt_next_0030f348(&expected,&first)&&!gh_game_mt_next_0030f348(&expected,&threshold)&&
    !gh_game_mt_next_0030f348(&expected,&draw));
   if((first&31u)!=3&&(threshold&3u)==0&&!(draw&3u))break;
  }
  CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&init->random,seed);
  if(rank<5)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 }
 const gh_game_mt before=init->random;
 const gh_actor_motion issued=*m;
 for(unsigned fault=0;fault<9;fault++){
  gh_enemy202_hit_call bad={0};
  if(!fault)m->original_call.release_previous=0;
  if(fault==1)entry->resource.source.generation++;
  if(fault==2)p[0x17c3]^=1;
  if(fault==3)player->bytes[0x5e8]^=1;
  if(fault==4)p[0x16e8]=1;
  if(fault==5)m->sequence_time+=1;
  if(fault==6)m->b.borrowed_resource_handle=1;
  if(fault==7)packet[0x44]++;
  if(fault==8)p[0x640]^=1;
  CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,rank,&pc)&&!bad.phase&&!cue.calls&&
   word(p+0x2f4)==action&&(word(p+0x548)>>16)==523&&!word(p+0x17a4)&&
   !memcmp(&init->random,&before,sizeof(before)));
  *m=issued;entry->resource=r;
  if(fault==2)p[0x17c3]^=1;
  if(fault==3)player->bytes[0x5e8]^=1;
  if(fault==4)p[0x16e8]=0;
  if(fault==7)packet[0x44]--;
  if(fault==8)p[0x640]^=1;
 }
 gh_enemy202_hit_call hit={0};
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
 if(!guard||timed){
  CHECK(status==GH_ACTOR_MOTION_CALLEE&&pc==0x2cba48&&cue.calls==1&&word(p+0x2f4)==0x01006900u&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  if(guard)CHECK(word(p+0x173c)==(gh_frame_unit_bits_0030f518_word(draw)<=0x3f000000u?0:0x41000000u));
  gh_enemy202_hit_call bad=hit;bad.pressure_sound.program++;
  CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,rank,&pc)&&pc==0x2cba48&&cue.calls==1&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&cue.calls==2&&p[0x17bf]==draw%3u);
 }else CHECK(!cue.calls&&hit.reacted&&word(p+0x2f4)==0x6f00&&word(p+0x600)==0x40c00000);
 CHECK(!status&&!pc&&hit.phase==5&&(word(p+0x548)>>16)==523&&word(p+0x17ac)==523&&
  word(p+0x17a4)==power&&word(p+0x17a8)==power&&word(p+0x17b4)==power&&
  !word(p+0x16e8)&&word(p+0x16ec)==(guard?92u:105u)&&!memcmp(&init->random,&expected,sizeof(expected)));
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&word(p+0x17a4)==power&&
  !memcmp(&init->random,&expected,sizeof(expected)));
 return 0;
}
