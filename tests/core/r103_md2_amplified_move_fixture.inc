#include "game_enemy_md2_take.h"
typedef struct { gh_enemy_entry *entry;unsigned calls; } amp_front_probe;
static gh_actor_motion_status amp_front_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 amp_front_probe *probe=context;
 if(cue->sequence_owner){*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;}
 CHECK(cue->actor==&probe->entry->object.view&&cue->model==&probe->entry->initialize.model.model&&
       cue->bank==1&&cue->program==(int16_t)word(cue->actor->bytes+0x424));
 if(!probe->calls++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* Start with the issued ADC and then interrupt each newly selected front
 * clip with another Give07. Only the final hit runs the full stun delay. */
static int check_md2_stunned_square(gh_enemy_actor *enemy,gh_game_title_player *player,amp_front_probe *probe,
 const gh_object_opacity_environment *opacity)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *p=entry->object.view.bytes;
 const gh_object_view r=entry->resource;
 const void *elf=entry->b.boot_elf;const size_t size=entry->b.boot_elf_bytes;
 memcpy(player->view.alias_f0,(float[]){0,0,2},12);
 memcpy(p+0x16d0,&(uint32_t){0x04200082},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memcpy(p+0x2f4,&(uint32_t){0xf01},4);memcpy(p+0x54a,&(uint16_t){68},2);
 memcpy(p+0x17cc,&(float){150},4);memset(p+0x54c,0,4);memset(p+0x17ca,0,2);
 memset(p+0x5b4,0,4);memset(p+0x568,0,2);
 uint32_t pc=0;
 for(unsigned i=0;i<20;i++){
  gh_enemy202_move stun={.stage=3,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&stun,opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&stun,enemy,&player->view,elf,size);
  CHECK(!status&&stun.original_returned&&stun.pending_ai_pc==0x2580b8);
 }
 CHECK(m->motion.offset==0x38cf00&&m->sequence_offset==0x38fc40&&word(p+0x430)==0x41a00000);
 gh_game_mt expected;uint32_t draw=0,delay=0;unsigned remaining=0;
 for(unsigned hit=0;hit<3;hit++){
  memset(p+0x54c,0,4);probe->calls=0;
  gh_enemy202_hit_call take={0};expected=init->random;
  const unsigned before=68-hit*3;
  CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player->view,2,&pc)&&take.phase==5&&take.reacted&&
     word(p+0x2f4)==0x101&&word(p+0x17ac)==before&&(word(p+0x548)>>16)==before-3&&word(p+0x17b4)==3&&
     !gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned bad=0;bad<8;bad++){
   const gh_actor_motion prior=*m;
   const uint32_t timer=word(p+0x17cc);
   gh_enemy202_move denied={.stage=8,.player_aux_698_known=1};
   if(!bad)m->original_call.release_previous=0;
   if(bad==1)m->original_call.blend_frames++;
   if(bad==2)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+0x9b4);
   if(bad==3)entry->resource.source.generation++;
   if(bad==4)memset(p+0x17cc,0,4);
   if(bad==5)p[0x17b4]++;
   if(bad==6)p[0x16d0]^=0x80;
   if(bad==7)enemy->hitareas.units[0].bytes[0x44]++;
   CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,size)&&denied.frontier==0x24c0f0&&
      !denied.state1_phase&&!probe->calls&&!memcmp(&expected,&init->random,sizeof(expected)));
   *m=prior;entry->resource=r;memcpy(p+0x17cc,&timer,4);
   if(bad==5)p[0x17b4]--;
   if(bad==6)p[0x16d0]^=0x80;
   if(bad==7)enemy->hitareas.units[0].bytes[0x44]--;
  }
  for(unsigned seed=0;seed<100;seed++){
   gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if((draw&1u)==(hit&1u))break;
  }
  gh_enemy202_move square={.stage=3,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&square,opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&square,enemy,&player->view,elf,size);
  const size_t row=(hit&1u)?0x9d0:0x9d8;
  CHECK(status==GH_ACTOR_MOTION_CALLEE&&square.frontier==0x2cba48&&probe->calls==1&&
    square.reaction_resource_offset==row&&m->motion.offset==word(r.bytes+row)&&m->sequence_offset==word(r.bytes+row+4)&&
    m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==2&&!m->flags&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_game_mt_next_0030f348(&expected,&delay)&&!gh_game_mt_next_0030f348(&expected,&draw));
  remaining=delay%45+44; /* The first sample already decrements the wait. */
  CHECK(!gh_enemy202_move_00208be0(&square,enemy,&player->view,elf,size)&&square.original_returned&&probe->calls==2&&
    !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x2f4)==0x10101&&
    !(word(p+0x568)&0xffffu)&&word(p+0x5f4)==remaining&&word(p+0x600)==0x41600000);
 }
 for(unsigned i=1;i<=15;i++){
  gh_enemy202_move next={.stage=3,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&next,opacity));
  CHECK(!gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,size)&&next.original_returned&&
     word(p+0x2f4)==(i<14?0x10101u:i==14?0xf01u:0x10f01u)&&
     word(p+0x5f4)==remaining-(i==15?14:i)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 CHECK(m->motion.offset==word(r.bytes+0xadc)&&m->sequence_offset==word(r.bytes+0xae0)&&
     m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==3&&!m->flags);
 puts("PASS MD2 ADC and both front clips interrupted, 3 draws per hit, 15 ticks to ADC, 24 refusals");
 return 0;
}

static int check_r103_md2_amplified_move(gh_enemy_actor *enemy,gh_game_title_player *player)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes,*score=entry->b.save.bytes+0x1c;
 const uint32_t old_score=word(score);
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 memcpy(score,&(uint16_t){1000},2);
 memcpy(player->view.alias_f0,(float[]){0,0,2},12);memset(entry->object.view.alias_f0,0,12);
 memset(p+0x104,0,4);memcpy(p+0x5a8,&(float){1},4);
 amp_front_probe probe={.entry=entry};m->b.sound=amp_front_sound;m->b.sound_context=&probe;
 const void *elf=entry->b.boot_elf;const size_t size=entry->b.boot_elf_bytes;
 const gh_object_view r=entry->resource;const gh_actor_motion active=*m;
 const gh_actor_model model=*m->b.model;
 uint8_t *saved=malloc(entry->object.view.size),*parts=malloc(model.part_count*0x220u);
 CHECK(saved&&parts&&word(p+0x16d4)==0x08000400u);
 memcpy(saved,p,entry->object.view.size);
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 /* Retain the issued 8E4 and 8FC samples as well as the amplified
  * 930. All three can enter the same 24E75C rear leaf. */
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];
 memcpy(packet,body->bytes,sizeof(packet));
 for(int trial=13;trial>=-10;--trial){
  const int reject=trial>1,rear=trial<0,triangle=trial<=-3,short_delay=trial==-2||trial==-4||trial==-6||trial==-8;
  const int kick=trial<=-9;
  const unsigned hp=kick?112:trial==-8?76:trial==-7?124:triangle?(trial==-6?88:136):118;
  if(rear)memcpy(player->view.alias_f0,(float[]){0,0,-2},12);
  memcpy(p,saved,entry->object.view.size);*m=active;entry->resource=r;probe.calls=0;
  *m->b.model=model;
  for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
  if(triangle){
   const int timed=trial>=-4||kick,repeat=trial<=-7&&!kick;
   const size_t input=kick?0x930:repeat?0x9f0:timed?0x8e4:0x8fc;
   const unsigned sample=kick?(trial==-9?16:31):repeat?3:trial==-3?48:trial==-4?68:trial==-5?1:5;
   const unsigned seq=trial==-4?0x10:(trial==-6||trial==-10)?0x800:0;
   memcpy(p+0x2f4,&(uint32_t){repeat?0x20101:timed?0x1500:0x4400},4);
   if(timed||repeat){
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+input),
     word(r.bytes+input+4),0,repeat?2:10,repeat?0x40:0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=repeat?3:1;
   }else{
    /* 231AC0 branches to 232090 with t1 clear. Sample the real
     * blend-three call up to the camera, before the rear hit. */
    gh_enemy202_move reverse={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x231ac0};
    gh_actor_motion_status opened=gh_enemy202_move_00208be0(&reverse,enemy,&player->view,elf,size);
    if(reverse.frontier!=0x26ef60)fprintf(stderr,"reverse status%u pc%08X stage%u state%X\n",opened,
        reverse.frontier,reverse.substate67_stage,word(p+0x2f4));
    CHECK(opened==GH_ACTOR_MOTION_UNSUPPORTED&&reverse.frontier==0x26ef60&&
     !word(p+0x1870)&&word(p+0x1874)==20&&word(p+0x1878)==0x3e&&
     reverse.reaction_resource_offset==input&&word(p+0x2f4)==0x14400&&word(p+0x430)==0x3f800000&&
     m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==3&&!m->flags);
   }
   memcpy(p+0x430,&(float){sample},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   int ended;uint32_t pc=0;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    (word(p+0x3ac)&65535)==seq&&m->sequence_time==sample&&
    m->motion.offset==(kick?word(r.bytes+0x930):repeat?0x36b680:timed?0x342840:0x346600)&&
    m->sequence_offset==(kick?word(r.bytes+0x934):repeat?0x36cd00:timed?0x344a40:0x348140));
   memcpy(player->view.bytes+0x5e8,&(uint32_t){29},4);
   memcpy(body->bytes+0x44,&(uint16_t){10},2);memcpy(body->bytes+0x46,&(uint16_t){0x12},2);
   memcpy(body->bytes+0x4c,&(uint32_t){12},4);
   memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
   memcpy(p+0x548,&(uint32_t){(hp<<16)|148},4);memcpy(p+0x2f4,&(uint32_t){0x101},4);
   memcpy(p+0x17ac,&(uint32_t){hp+12},4);memcpy(p+0x17b4,&(uint32_t){12},4);
   memcpy(p+0x17a4,&(uint32_t){12},4);memcpy(p+0x17a8,&(uint32_t){12},4);
   const gh_actor_motion issued=*m;
   for(unsigned bad=0;bad<16;bad++){
    if(!bad)m->original_call.release_previous=0;
    if(bad==1)m->sequence_time++;
    if(bad==2){m->sequence_time=kick?32:repeat?m->motion.frames:timed?27:15;memcpy(p+0x41c,&m->sequence_time,4);}
    if(bad==3)m->original_call.blend_frames=m->blend_frames=timed?3:10;
    if(bad==4)m->motion.offset=m->original_call.motion_offset=word(r.bytes+(timed?0x8fc:0x8e4));
    if(bad==5)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+(timed?0x8ec:0x904));
    if(bad==6)m->b.borrowed_resource_handle=1;
    if(bad==7)entry->resource.source.generation++;
    if(bad==8)p[0x17b4]++;
    if(bad==9)p[0x17ac]++;
    if(bad==10)p[0x17c3]=1;
    if(bad==11)p[0x436]=1;
    if(bad==12)body->bytes[0x4c]++;
    if(bad==13)body->bytes[0x60]=1;
    if(bad==14)m->flags=m->original_call.flags=repeat?0:0x40;
    const int accepted=gh_enemy_r103_md2_triangle_rear_move(enemy,&player->view);
    if(accepted!=(bad==15))fprintf(stderr,"rear auth trial%d bad%u offset%zx candidate%zx flags%X time%g\n",
     trial,bad,m->motion.offset,m->sequence_offset,m->flags,(double)m->sequence_time);
    CHECK(accepted==(bad==15));
    *m=issued;entry->resource=r;memcpy(p+0x41c,&m->sequence_time,4);
    if(bad==8)p[0x17b4]--;
    if(bad==9)p[0x17ac]--;
    if(bad==10)p[0x17c3]=0;
    if(bad==11)p[0x436]=0;
    if(bad==12)body->bytes[0x4c]--;
    if(bad==13)body->bytes[0x60]=3;
   }
  }
  /* Negative probes begin at SELECT_AI. Positive paths run the real timer
   * sweep and original pre-dispatch stages from TIMERS. */
  if(reject&&trial!=2)memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  if(trial==3)entry->resource.source.generation++;
  if(trial==4)m->original_call.release_previous=0;
  if(trial==5)m->original_call.candidate_offset++;
  if(trial==6)m->b.borrowed_resource_snapshot_known=1;
  if(trial==7)m->sequence_time++;
  if(trial==8)memcpy(p+0x3ac,&(uint16_t){0x901},2);
  if(trial==9)p[0x17ac]++;
  if(trial==10)p[0x17b4]++;
  if(trial==11)enemy->hitareas.units[0].bytes[0x4c]++;
  if(trial==12)p[0x16d2]^=0x80;
  if(trial==13)p[0x17c3]=1;
  gh_game_mt expected;uint32_t draw=0,delay=0,short_wait=0;
  for(unsigned seed=0;seed<100;seed++){
   gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   if(rear){
    gh_game_mt check=expected;
    CHECK(!gh_game_mt_next_0030f348(&check,&delay)&&!gh_game_mt_next_0030f348(&check,&short_wait));
    if((short_wait%6u==0)==short_delay)break;
    continue;
   }
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if(reject||(draw&1u)==(unsigned)trial)break;
  }
  gh_enemy202_move move={.stage=reject?8:3,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  gh_game_mt before=init->random;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,size);
  if(reject){
   if(trial==11)enemy->hitareas.units[0].bytes[0x4c]--;
   CHECK(status&&move.frontier==0x24c0f0&&!move.state1_phase&&!probe.calls&&
         !memcmp(&before,&init->random,sizeof(before))&&word(p+0x2f4)==0x101);
   continue;
  }
  if(triangle&&move.frontier!=0x2cba48)fprintf(stderr,"rear input %d status%u pc%08X phase%u state%X flags%X\n",trial,status,
   move.frontier,move.state1_phase,word(p+0x2f4),word(p+0x16d0));
  const size_t row=rear?0x9f0:trial?0x9d0:0x9d8;
  CHECK(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48&&probe.calls==1&&move.wait_resource.owner&&
    move.state1_phase==(rear?31:8)&&move.pending_ai_pc==0x24da80&&move.reaction_resource_offset==row&&
    word(p+0x16d4)==0x08000000u&&word(p+0x2f4)==(rear?0x20101:0x101)&&(word(p+0x548)>>16)==hp&&
    m->motion.offset==word(r.bytes+row)&&m->sequence_offset==word(r.bytes+row+4)&&
    m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==2&&m->flags==(rear?0x40:0)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned bad=0;bad<7;bad++){
   const gh_enemy202_move paused=move;
   const gh_actor_motion bound=*m;
   if(!bad)move.wait_resource.generation++;
   if(bad==1)move.reaction_resource_offset^=8;
   if(bad==2)m->original_call.release_previous=0;
   if(bad==3)m->original_call.candidate_offset++;
   if(bad==4)m->b.borrowed_resource_snapshot_known=1;
   if(bad==5)move.pending_ai_pc=0x253de8;
   if(bad==6)p[0x2f6]=1;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,size)&&move.frontier==0x24c0f0&&
      probe.calls==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   move=paused;*m=bound;p[0x2f6]=rear?2:0;
  }
  CHECK(!gh_game_mt_next_0030f348(&expected,&delay)&&!gh_game_mt_next_0030f348(&expected,&short_wait));
  if(rear){
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,size);
   CHECK(!status&&move.original_returned&&probe.calls==2&&!memcmp(&expected,&init->random,sizeof(expected))&&
     word(p+0x2f4)==0x30101&&word(p+0x5f4)+1==(short_wait%6u?delay%45+45:15));
   for(unsigned bad=0;bad<5;bad++){
    const gh_actor_motion bound=*m;
    gh_enemy202_move denied={.stage=8,.player_aux_698_known=1};
    CHECK(!gh_enemy202_move_bind_opacity(&denied,&opacity));
    if(!bad)m->flags=m->original_call.flags=0;
    if(bad==1)m->original_call.release_previous=0;
    if(bad==2)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+0x9d4);
    if(bad==3)p[0x17ac]++;
    if(bad==4)p[0x2f6]=2;
    CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,size)&&denied.frontier==0x24da80&&
        probe.calls==2&&!memcmp(&expected,&init->random,sizeof(expected)));
    *m=bound;p[0x2f6]=3;
    if(bad==3)p[0x17ac]--;
   }
   /* Count continuation calls after the first sample. The short delay
    * and the longer path both reach the 24EC64 draw exactly once. */
   CHECK((short_wait%6u==0)==short_delay);
   const unsigned last=short_delay?15:21;
   for(unsigned i=1;i<=last;i++){
    gh_enemy202_move next={.stage=3,.player_aux_698_known=1};
    CHECK(!gh_enemy202_move_bind_opacity(&next,&opacity));
    status=gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,size);
    if(i==last)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    CHECK(!status&&next.original_returned&&probe.calls==2&&
       word(p+0x2f4)==(i==last?0x1300u:0x30101u)&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   continue;
  }
  CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,size)&&move.original_returned&&probe.calls==2&&
    !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x2f4)==0x10101&&word(p+0x5f0)==9&&
    (word(p+0x568)&0xffffu)==(short_wait%3u==0)&&word(p+0x5f4)+1==(short_wait%3u?delay%45+45:20));
 }
 memcpy(body->bytes,packet,sizeof(packet));memset(player->view.bytes+0x5e8,0,4);
 /* Continue from an actual 2580B8 ADC sample into Square while stunned. */
 memcpy(p,saved,entry->object.view.size);*m=active;entry->resource=r;probe.calls=0;
 *m->b.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 CHECK(!check_md2_stunned_square(enemy,player,&probe,&opacity));
 init->active_camera=old_camera;init->camera=identity;memcpy(score,&old_score,4);
 free(parts);free(saved);
 puts("PASS R103 MD2 8E4, 8FC, 930 and interrupted 9F0 rear Give12, eight cases, 15 refusals each");
 puts("PASS R103 MD2 930 amplified Move, 9D0/9D8 and 9F0 C1, 3 draws, 12 entry, 7 retry and 5 rear refusals");
 return 0;
}
