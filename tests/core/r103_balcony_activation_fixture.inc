/* Same registered EM04s after the release. The first kick reaches
 * different C1s on the same update. The second interrupts recoil,
 * and the third sends the stunned target into 253DE8. */
static int balcony_heat_kick(gh_enemy_actor *enemy,gh_title_player_view *player,unsigned mirror,
 unsigned row,int finish)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=enemy->entry.object.view.bytes;
 const uint8_t *r=m->b.resource;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 static const struct kick_case {
    unsigned row,open,blend,hp,pressure,flags;
    float frame;
 } samples[]={
    {0x138,0x1600,10,29,85,0x8c0,7},
    {0x150,0x1500,10,168,85,0x90,31.499996f},
    {0x50c,0x4b00,10,29,5,0,29.999996f},
    {0x2e0,0x101,2,144,105,0x10,44},
    {0x2e8,0x101,2,144,105,0x10,44},
    {0x5f0,0xf01,3,120,125,0,30},
    {0x5e0,0x701,5,96,145,0x218,44},
    {0x5e8,0x701,5,72,165,0x218,44}
 };
 const struct kick_case *test=NULL;
 for(unsigned i=0;i<sizeof(samples)/sizeof(samples[0]);i++)if(samples[i].row==row)test=samples+i;
 CHECK(test);
 const int early=row==0x138,attack=row==0x150,grab=row==0x50c,stun=row==0x5f0,landed=test->open==0x701;
 const unsigned rank=early||(finish&&mirror)?3:5;
 const unsigned hp=finish?(mirror?24:row==0x2e8?22:17):test->hp,pressure=test->pressure,open=test->open;
 const unsigned wrong_hp=hp==24?23:24;
 const unsigned action=attack?0x1600:open|0x10000;
 uint32_t pc=0;
 const gh_game_mt random=init->random;
 memcpy(player->bytes+0x2f4,&(uint32_t){0x10b00},4);
 memcpy(player->bytes+0x5e8,&(uint32_t){29},4);
 memcpy(p+0x2f4,&open,4);memcpy(p+0x5a8,&(float){1},4);
 if(stun&&mirror){
    const gh_actor_motion_bindings *b=&m->b;
    CHECK(gh_actor_motion_parameters_supported(b,word(r+0x5f0),word(r+0x5f4),0,3,2));
    CHECK(!gh_actor_motion_parameters_supported(b,word(r+0x5f0),word(r+0x9c),0,3,2));
    CHECK(!gh_actor_motion_parameters_supported(b,word(r+0x5f0),word(r+0x5f4),0,10,2));
    p[0x2f6]=8;
    CHECK(gh_actor_motion_parameters_supported(b,word(r+0x98),word(r+0x9c),0,10,2));
    CHECK(!gh_actor_motion_parameters_supported(b,word(r+0x5f0),word(r+0x5f4),0,3,2));
    p[0x2f6]=0;
 }
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),
    word(r+row+4+(early||attack||(grab&&mirror)?4:0)),0,test->blend,2*mirror,1)&&
    !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 memcpy(p+0x430,&test->frame,4);
 CHECK(!gh_actor_motion_sequence_002c7fd0(m,attack||grab?1.5f:1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    (word(p+0x3ac)&0xffff)==test->flags);
 memcpy(p+0x2f4,&action,4);memcpy(p+0x548,&(uint32_t){(hp<<16)|322},4);
 memcpy(p+0x16e8,&pressure,4);
 memcpy(p+0x16d0,&(uint32_t){landed?0x04201082:stun?0x04200082:0x04200002},4);
 memcpy(p+0x16d4,&(uint32_t){attack||early?0x08000400:0x08000000},4);
 memcpy(p+0x17ac,&(uint32_t){hp+(attack||grab?5:24)},4);
 memcpy(p+0x17b4,&(uint32_t){attack||grab?5:12},4);
 if(stun||landed)memcpy(p+0x17cc,&(float){landed?60:105},4);
 memcpy(body->bytes+0x46,&(uint16_t){0x12},2);
 memcpy(body->bytes+0x4c,&(uint32_t){12},4);
 for(unsigned bad=0;bad<8;bad++){
    gh_enemy202_hit_call denied={0};
    if(bad==0)player->bytes[0x15f4]=0;
    if(bad==1)m->original_call.candidate_offset++;
    if(bad==2)p[0x3ad]^=1;
    if(bad==3)memcpy(p+0x2f4,&(uint32_t){0x10600},4);
    if(bad==4)memcpy(p+0x548,&(uint32_t){(wrong_hp<<16)|322},4);
    if(bad==5)m->b.borrowed_resource_handle=1;
    if(bad==6)memcpy(p+0x16e8,&(uint32_t){181},4);
    int status=gh_enemy202_hit_0020a178(&denied,enemy,player,bad==7?2:rank,&pc);
    if(!status||denied.phase)fprintf(stderr,"kick %X bad%u status%d phase%u pc%X\n",row,bad,status,denied.phase,pc);
    CHECK(status&&!denied.phase&&(word(p+0x548)>>16)==(bad==4?wrong_hp:hp)&&
        word(p+0x16e8)==(bad==6?181:pressure)&&!memcmp(&random,&init->random,sizeof(random)));
    if(bad==0)player->bytes[0x15f4]=0x10;
    if(bad==1)m->original_call.candidate_offset--;
    if(bad==2)p[0x3ad]^=1;
    if(bad==3)memcpy(p+0x2f4,&action,4);
    if(bad==4)memcpy(p+0x548,&(uint32_t){(hp<<16)|322},4);
    if(bad==5)m->b.borrowed_resource_handle=0;
    if(bad==6)memcpy(p+0x16e8,&pressure,4);
 }
 gh_enemy202_hit_call hit={0};
 int status=gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc);
 if(status)fprintf(stderr,"kick row%X pc%X phase%u\n",row,pc,hit.phase);
 CHECK(!status&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==(stun||landed||finish?0x701:0x101));
 gh_game_mt expected=random;uint32_t draw;
 /* 20B528 reaches 20B644/20B668 only with SEQ bit 8 on Give12.
  * Standing 17BC=2 skips CB18 and active Heat rejects both D398
  * and CD00 before their draws. A lethal standing Take skips the probes. */
 CHECK(init->heat[0x10] && p[0x17bc] == 2 && !(word(p + 0x16d4) & 0x04000000u));
 CHECK(landed == !!(test->flags & 8u));
 if (landed) {
   CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
   if (rank >= 3)
     CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
 }
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&word(p+0x17ac)==hp&&
    (word(p+0x548)>>16)==(finish?0:hp-24)&&word(p+0x17b4)==12&&word(p+0x16e8)==pressure+20&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    word(p+0x5b4)==(stun||landed?0:12u<<(draw&1))&&!memcmp(&expected,&init->random,sizeof(expected)));
 hit.phase=9;
 for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
 CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&
    !hit.impact.bank&&hit.impact.index==0x40&&!memcmp(&expected,&init->random,sizeof(expected)));
 CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
 if(finish){
    p[0x17b0]=14;p[0x17ca]=9;
    CHECK(gh_enemy_em27_triangle_take(enemy,p)&&gh_enemy_r105_kick_fall(enemy));
    p[0x17b0]=13;
    CHECK(!gh_enemy_em27_triangle_take(enemy,p)&&!gh_enemy_r105_kick_fall(enemy));
    p[0x17b0]=14;
    memcpy(p+0x17ac,&(uint32_t){25},4);
    CHECK(!gh_enemy_em27_triangle_take(enemy,p)&&!gh_enemy_r105_kick_fall(enemy));
    memcpy(p+0x17ac,&hp,4);
 }
 m->original_call.release_previous=0;
 CHECK(!gh_enemy_em27_triangle_take(enemy,p));
 return 0;
}

/* The centered PL00 release hits two exchanged MD0s on different
 * alternate attack tracks. 20A4CC awards Heat on the high kick. Neither
 * that branch nor active Heat doubles the five-point Give2A. */
enum release_track { RELEASE_SHORT, RELEASE_HIGH, RELEASE_GRAB, RELEASE_RECOVERY, RELEASE_FINISH };
static int balcony_activation(gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor,
 unsigned mirror,enum release_track track,unsigned kick_row)
{
 gh_enemy_ems_live live={0};uint32_t handle=0,pc=0;
 CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
    !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion prior=*m;
 const gh_actor_model model=*live.model;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*old=*source;
 const gh_game_mt random=init->random;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*parts=malloc(0x220*model.part_count);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},packet[0x64],heat[sizeof(init->heat)];
 gh_title_player_view player={0};
 CHECK(saved&&parts&&body->size>=sizeof(packet)&&m->b.model==live.model&&
    !gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10800},4);
 memcpy(raw+0x15f4,&(uint32_t){0x10},4);raw[0x1684]=1;
 for(unsigned i=0;i<2;i++){
    memcpy(raw+0x1660+4*i,&(uint32_t){0x17},4);
    memcpy(raw+0x1668+4*i,&(uint32_t){5},4);
    memcpy(raw+0x1670+4*i,&(uint32_t){0x2a},4);
    memcpy(raw+0x1680+2*i,&(uint16_t){10},2);
 }
 const uint8_t *r=m->b.resource;
 const int critical=track==RELEASE_HIGH,grab=track==RELEASE_GRAB,high=critical||track==RELEASE_RECOVERY;
 const unsigned rank=grab||track==RELEASE_RECOVERY?3:5;
 const unsigned row=grab?0x50c:high?0x138:0x150,hp=rank==3?130:high?173:34,pressure=critical?80:0;
 const unsigned open=grab?0x4b00:high?0x1600:0x1500;
 const unsigned flags=critical?0x9c0:rank==3?0:0x880;
 arena_front_probe voice={.entry=&enemy->entry};
 m->b.sound=arena_front_sound;m->b.sound_context=&voice;
 m->b.effect=r103_md2_release;m->b.context=enemy->entry.b.effects;
 p[0x17c3]=(uint8_t)mirror;
 memcpy(p+0x548,&(uint32_t){(hp<<16)|322},4);memset(p+0x54c,0,4);
 memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
 memset(p+0x16ec,0,4);memset(p+0x17ca,0,2);memset(p+0x5b4,0,4);
 memcpy(p+0x16e8,&pressure,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
 memcpy(p+0x16d4,&(uint32_t){high?0x08000000:0x08000400},4);
 p[0x17b8]=p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;p[0x17bb]=1;
 memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){10},2);
 memcpy(body->bytes+0x46,&(uint16_t){0x2a},2);memcpy(body->bytes+0x4c,&(uint32_t){5},4);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player;
 memcpy(init->heat,(float[]){120,120,120,120},16);init->heat[0x10]=1;
 if(kick_row){
    CHECK(!balcony_heat_kick(enemy,&player,mirror,kick_row,track==RELEASE_FINISH));
 }else{
    memcpy(p+0x2f4,&open,4);
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),
       word(r+row+(grab&&!mirror?4:8)),0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;
    memcpy(p+0x430,&(float){grab?6.0f:critical?45.600014f:high?65.0f:7.499998f},4);
    const int sampled=gh_actor_motion_sequence_002c7fd0(m,high?1.2f:1.5f,GH_STATIC_BINARY32_REFERENCE,&pc);
    if(sampled||(word(p+0x3ac)&0xffff)!=flags)
       fprintf(stderr,"sampled %d pc%X flags%X row%X mirror%u\n",sampled,pc,word(p+0x3ac)&0xffff,row,mirror);
    CHECK(!sampled&&(word(p+0x3ac)&0xffff)==flags);
    for(unsigned bad=0;bad<7;bad++){
       gh_enemy202_hit_call denied={0};
       if(bad==0)raw[0x166c]=10;
       if(bad==1)m->original_call.candidate_offset++;
       if(bad==2)p[0x3ad]^=1;
       if(bad==3)p[0x2f5]=high?0x15:0x16;
       if(bad==4)init->heat[0x10]=0;
       if(bad==5)m->b.borrowed_resource_handle=1;
       if(bad==6)memcpy(p+0x16e8,&(uint32_t){196},4);
       CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player,rank,&pc)&&!denied.phase&&
           (word(p+0x548)>>16)==hp&&word(p+0x16e8)==(bad==6?196:pressure)&&!memcmp(&random,&init->random,sizeof(random)));
       if(bad==0)raw[0x166c]=5;
       if(bad==1)m->original_call.candidate_offset--;
       if(bad==2)p[0x3ad]^=1;
       if(bad==3)p[0x2f5]=(uint8_t)(open>>8);
       if(bad==4)init->heat[0x10]=1;
       if(bad==5)m->b.borrowed_resource_handle=0;
       if(bad==6)memcpy(p+0x16e8,&pressure,4);
    }
    gh_enemy202_hit_call hit={0};
    gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
    if(status)fprintf(stderr,"release row%X pc%X phase%u\n",row,pc,hit.phase);
    CHECK(!status&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x101&&
       gh_enemy_em27_activation_take(enemy,p,&player)&&gh_enemy_em27_critical_post(live.model)==critical);
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&word(p+0x17ac)==hp&&
       (word(p+0x548)>>16)==hp-5&&word(p+0x17b4)==5&&word(p+0x16e8)==pressure+5&&
       !memcmp(&random,&init->random,sizeof(random)));
    if(rank==3){
       const unsigned rear=0x40u|2u*mirror;
       memcpy(p+0x2f4,&(uint32_t){0x20101},4);
       CHECK(gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,rear));
       CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,rear^2u));
       CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x514),0,2,rear));
       p[0x17ac]--;
       CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x540),word(r+0x544),0,2,rear));
       p[0x17ac]++;
       memcpy(p+0x2f4,&(uint32_t){0x101},4);
    }
    m->original_call.release_previous=0;
    CHECK(!gh_enemy_em27_activation_take(enemy,p,&player)&&!gh_enemy_em27_critical_post(live.model));
 }
 *source=old;init->random=random;*m=prior;*live.model=model;
 memcpy(p,saved,actor->view.size);memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 free(parts);free(saved);
 return 0;
}
