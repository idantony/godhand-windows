#include "r103_md2_amplified_move_fixture.inc"
#include "r103_md2_forward45_square_fixture.inc"
#include "r103_md2_jump_voice_fixture.inc"
#include "r103_md2_jump_square_fixture.inc"
#include "r103_md2_early93c_standing_death_fixture.inc"
#include "r103_md2_stamp5_ordinary_receipts_fixture.inc"

/* C5C grab and 930 kick, both before the first trigger. Run the
 * original C1 and Step, then retain that sample across the Take. */
static int check_r103_md2_amplified(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,
 gh_disc *disc,const void *elf,size_t elf_size,unsigned rank)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_object_view r=entry->resource;const gh_game_mt random=init->random;
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*bound=malloc(actor->view.size);
 uint8_t *parts=malloc(model.part_count*0x220u),raw[GH_TITLE_PLAYER_BYTES]={0};
 uint8_t packet[0x64],heat[sizeof(init->heat)];
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 CHECK(saved&&bound&&parts&&gh_enemy_entry_model_has_registered_resource(live.model)&&
  entry->initialize.model.occurrence==2&&r.file_extent>=0xc64&&
  !gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
 if(stamp==4&&rank==1)CHECK(!check_r103_md2_jump_square(enemy,&player,disc,elf,elf_size));
 if(stamp==4&&rank==1)CHECK(!check_r103_md2_early93c_and_standing_death(enemy,&player));
 if(stamp==5)CHECK(!check_r103_md2_stamp5_ordinary_receipts(enemy,&player));
 const int grab=stamp==4;
 const size_t row=grab?0xc5c:0x930;
 const unsigned hp=rank==3?88:grab?64:124,power=grab?12:3;
 const float sample=grab?27:36;
 memcpy(raw+0x5e8,&(uint32_t){grab?29:0},4);
 if(stamp==4&&rank==1)CHECK(!check_r103_md2_forward45_square(enemy,&player));
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 memcpy(p+0x2f4,&(uint32_t){grab?0x4b00:0x1500},4);p[0x17c3]=0;
 memcpy(p+0x618,&(float){6},4);memset(p+0x760,0,4);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;memcpy(p+0x430,&sample,4);
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 int ended=0;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  (word(p+0x3ac)&0xffffu)==0x900&&m->sequence_time==sample&&word(p+0x430)==(grab?0x41e00000:0x42140000));
 memcpy(p+0x548,&(uint32_t){(hp<<16)|148},4);memset(p+0x54c,0,4);memset(p+0x17cc,0,4);
 memcpy(p+0x16d0,&(uint32_t){grab?0x04a00002:0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
 memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x6ec,0,4);memset(p+0x17ca,0,2);
 memset(p+0x5b4,0,8);p[0x17b9]=p[0x17ba]=p[0x17bc]=0;p[0x17bb]=p[0x17bd]=1;
 if(rank==3){
  /* The preceding kick spent 12 HP. The new impact must save 88,
   * clear the C5C brace and retain the full doubled power. */
  memcpy(p+0x17ac,&(uint32_t){100},4);memcpy(p+0x17b4,&(uint32_t){12},4);
  memcpy(p+0x173c,&(uint32_t){0xbf773f40u},4);
 }
 memcpy(bound,p,actor->view.size);const gh_actor_motion active=*m;
 for(int trial=18;trial>=0;--trial){
  memcpy(p,bound,actor->view.size);*m=active;entry->resource=r;entry->published=1;
  live.model->motion_owner=m;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(body->bytes,packet,sizeof(packet));memset(body->bytes+0x40,0,4);
  memcpy(body->bytes+0x44,&(uint16_t){grab?10:100},2);memcpy(body->bytes+0x46,&(uint16_t){grab?0x12:7},2);
  memcpy(body->bytes+0x4c,&power,4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
  *source=&player.view;init->random=random;
  if(trial==1)entry->published=0;
  if(trial==2)entry->resource.source.generation++;
  if(trial==3)m->original_call.release_previous=0;
  if(trial==4)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+(grab?0x934:0xc60));
  if(trial==5)m->b.borrowed_resource_handle=1;
  if(trial==6)m->original_call.blend_frames=m->blend_frames=3;
  if(trial==7)m->motion.offset=m->original_call.motion_offset=word(r.bytes+(grab?0x930:0xc5c));
  if(trial==8)m->sequence_time++;
  if(trial==9){m->sequence_time=grab?31:37;memcpy(p+0x41c,&m->sequence_time,4);}
  if(trial==10)memcpy(p+0x3ac,&(uint16_t){0x901},2);
  if(trial==11)m->sequence_pending=1;
  if(trial==12)p[0x16d2]^=0x80;
  if(trial==13)body->bytes[0x44]++;
  if(trial==14)body->bytes[0x4c]++;
  if(trial==15)body->bytes[0x60]=1;
  if(trial==16)p[0x17b9]=1;
  if(trial==17)p[0x17c3]=1;
  gh_enemy202_hit_call call={0};gh_game_mt expected=random;uint32_t draw=0;
  gh_game_scene_tables *actors=enemy->b.actors;
  uint8_t expected_heat[sizeof(heat)];
  if(!trial){
   memset(init->heat,0,sizeof(heat));memcpy(init->heat,&(float){100},4);
   CHECK(!gh_game_heat_gain_002a9978(init,entry->b.work,entry->b.save,grab?2.0f:0.8f,&pc)&&
    !gh_game_heat_gain_002a9978(init,entry->b.work,entry->b.save,4.0f,&pc));
   memcpy(expected_heat,init->heat,sizeof(heat));memset(init->heat,0,sizeof(heat));memcpy(init->heat,&(float){100},4);
   enemy->b.actors=NULL; /* Stop at the wall probe after the damage commit. */
  }
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,trial==18?(grab?4:3):rank,&pc);
  if(trial){
   if(!status||call.phase)fprintf(stderr,"amplification %zX trial%d pc%08X phase%u\n",row,trial,pc,call.phase);
   CHECK(status&&!call.phase&&!call.reacted&&!memcmp(&random,&init->random,sizeof(random))&&
    (word(p+0x548)>>16)==hp&&!(word(p+0x17ca)&0xffffu)&&!memcmp(heat,init->heat,sizeof(heat)));
   continue;
  }
  enemy->b.actors=actors;
  CHECK(status&&pc==0x131e10&&call.phase==4&&!call.reacted&&(word(p+0x548)>>16)==hp-2*power&&
   !memcmp(expected_heat,init->heat,sizeof(heat)));
  m->original_call.release_previous=0;
  CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc)&&pc==0x20a4e8&&call.phase==4);
  *m=active;
  status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc);
  CHECK(!status&&!memcmp(expected_heat,init->heat,sizeof(heat))&&call.phase==5&&call.reacted&&call.effect==(grab?0x12:0)&&
   word(p+0x2f4)==(grab?0x701u:0x101u)&&(word(p+0x548)>>16)==hp-2*power&&
   word(p+0x17ac)==hp&&word(p+0x17b4)==2*power&&word(p+0x16d0)==0x04200002&&
   word(p+0x17c4)==1&&(word(p+0x17c8)&0xffffu)==0x2a&&
   !memcmp(&random,&init->random,sizeof(random))&&!memcmp(&active,m,sizeof(active)));
  uint8_t after[sizeof(heat)];memcpy(after,init->heat,sizeof(after));memcpy(bound,p,actor->view.size);
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,rank,&pc)&&
   !memcmp(bound,p,actor->view.size)&&!memcmp(after,init->heat,sizeof(after)));
  if(grab)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==(grab?45u<<(draw&1):30u)&&
   word(p+0x5b8)==0x42b40000&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  call.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&call.phase==10&&
   call.impact.bank==0x58&&call.impact.index==0x12&&call.impact.heat_after_critical&&
   !gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!arena_critical_voice(enemy,disc,elf,elf_size));
  if(!grab)CHECK(!check_r103_md2_amplified_move(enemy,&player));
  if(grab&&rank==3){
   /* Timed 8E4 interrupted at sample 11. The retained attack power
    * is 24 while the active Heat multiplier debits 48 HP. */
   memcpy(p+0x2f4,&(uint32_t){0x1500},4);
   memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
   gh_actor_motion_call timed={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&timed,m,&m->b,word(r.bytes+0x8e4),
    word(r.bytes+0x8e8),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&timed)&&timed.complete);
   p[0x2f6]=1;memcpy(p+0x430,&(float){11},4);
   memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    (word(p+0x3ac)&0xffffu)==0x8900&&m->sequence_time==11);
   init->heat[0x10]=1;memcpy(raw+0x15f4,&(uint32_t){16},4);
   memcpy(p+0x2f4,&(uint32_t){0x701},4);memcpy(p+0x548,&(uint32_t){0x00640094},4);
   memcpy(p+0x17ac,&(uint32_t){148},4);memcpy(p+0x17b4,&(uint32_t){24},4);
   CHECK(gh_enemy_md2_heat_reaction(enemy,&player.view)&&gh_enemy_md2_heat_critical_post(live.model));
   m->original_call.release_previous=0;CHECK(!gh_enemy_md2_heat_critical_post(live.model));
   m->original_call.release_previous=1;init->heat[0x10]=0;CHECK(!gh_enemy_md2_heat_critical_post(live.model));
   init->heat[0x10]=1;p[0x54a]=124;CHECK(!gh_enemy_md2_heat_critical_post(live.model));
   p[0x54a]=100;
   gh_enemy202_hit_call hot={.phase=9,.effect=0x12,.reacted=1};
   CHECK(!gh_enemy202_impact_00271810(&hot,enemy,&player.view,&pc)&&hot.phase==10&&
    hot.impact.bank==0x58&&hot.impact.index==0x12&&hot.impact.heat_after_critical);
   CHECK(!arena_critical_voice(enemy,disc,elf,elf_size));
  }
 }
 *source=previous;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 entry->resource=r;entry->published=1;memcpy(p,saved,actor->view.size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 init->random=random;free(parts);free(bound);free(saved);
 printf("PASS R103 MD2 %zX SEQ900 rank%u Take%u HP%u to%u, stun, critical impact retry and 18 refusals\n",row,rank,power,hp,hp-2*power);
 return 0;
}



/* Rank 3 EM04/MD2 reverse 8FC, Triangle12, no boost/Heat.
 * Issue the original 231AC0 C1, sample frames 13..18, retain
 * it through Take/stun/impact/audio, then enter the existing 253DE8 fall. */
static int check_r103_md2_reverse_critical(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_disc *disc,const void *elf,size_t elf_size,const uint8_t *core,size_t core_size,const gh_bundle *room)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,5,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t *p=actor->view.bytes;
 const size_t size=actor->view.size,parts_size=(size_t)live.model->part_count*0x220;
 uint8_t *saved=malloc(size),*bound=malloc(size),*before=malloc(size),*parts=malloc(parts_size);
 CHECK(saved&&bound&&before&&parts);memcpy(saved,p,size);
 for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;const uint32_t old_score=word(e->b.save.bytes+0x1c),manager=word(init->enemies+0x514);
 const int continues=init->continue_count;uint8_t heat[sizeof(init->heat)],packet[0x64],raw[GH_TITLE_PLAYER_BYTES]={0};
 memcpy(heat,init->heat,sizeof(heat));memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);
 memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(raw+0x548,&(uint32_t){0x00010064},4);
 memcpy(player.view.alias_f0,(float[]){0,0,2},12);
 const gh_game_camera camera_before=init->camera;gh_game_camera *active_camera=init->active_camera;
 gh_game_pl_camera camera={0};CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 const gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 const unsigned samples[]={13,14,17,18};
 for(unsigned sample_index=0;sample_index<sizeof(samples)/sizeof(*samples);sample_index++){
  const unsigned sample=samples[sample_index],flags=sample==18?0x901u:0x900u;
  memcpy(p,saved,size);*m=old;*live.model=model;e->resource=resource;e->published=1;live.model->motion_owner=m;
  for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+i*0x220,0x220);
  init->random=random;init->continue_count=0;memset(init->enemies+0x514,0,4);
  memcpy(e->b.save.bytes+0x1c,&(uint32_t){0x01000be8},4);
  memcpy(p+0x548,&(uint32_t){0x007c0094},4);memcpy(p+0x2f4,&(uint32_t){0x4400},4);
  memcpy(p+0x16c4,&(uint32_t){2},4);memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
  memcpy(p+0x16d4,&(uint32_t){0x08000000},4);p[0x17c3]=p[0x622]=0;
  memset(p+0x54c,0,4);memset(p+0x1734,0,4);memset(p+0x173c,0,8);memset(p+0x17cc,0,4);
  memset(p+0x17ca,0,2);memset(p+0x16e8,0,8);memset(p+0x17a4,0,20);memset(p+0x5b4,0,8);
  memcpy(p+0x17ac,&(uint32_t){124},4);memcpy(p+0x17b4,&(uint32_t){12},4);
  p[0x17b9]=p[0x17ba]=p[0x17bc]=0;p[0x17bb]=p[0x17bd]=1;
  memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);memcpy(p+0x5a8,&(float){1},4);
  m->b.effect=r103_md2_release;m->b.context=e->b.effects;
  unsigned sequence_cues=0;m->b.sound=r103_multiclock_sound;m->b.sound_context=&sequence_cues;
  gh_enemy202_move issue={.stage=10,.dispatch_pc=0x20f3c0,.pending_ai_pc=0x231ac0};
  CHECK(gh_enemy202_move_00208be0(&issue,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    issue.frontier==0x26ef60&&issue.reaction_resource_offset==0x8fc&&word(p+0x2f4)==0x14400&&
    !word(p+0x1870)&&word(p+0x1874)==20&&word(p+0x1878)==0x3e&&
    m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==3&&!m->flags&&
    m->motion.offset==word(resource.bytes+0x8fc)&&m->sequence_offset==word(resource.bytes+0x900));
  memcpy(p+0x430,&(float){(float)sample},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
  int ended=0;CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    m->motion.frames==61&&m->sequence_time==(float)sample&&(word(p+0x3ac)&0xffffu)==flags&&
    word(p+0x430)==(sample==13?0x41600000u:sample==14?0x41700000u:sample==17?0x41900000u:0x41980000u));
  /* Keep the exact interrupted C1; the producer may have left12 in17B4. */
  memcpy(bound,p,size);const gh_actor_motion active=*m;const gh_actor_model sampled_model=*live.model;
  uint8_t clean_heat[sizeof(heat)],expected_heat[sizeof(heat)];
  memset(init->heat,0,sizeof(heat));memcpy(init->heat,&(float){100},4);memcpy(clean_heat,init->heat,sizeof(heat));
  CHECK(!gh_game_heat_gain_002a9978(init,e->b.work,e->b.save,2,&pc)&&
    !gh_game_heat_gain_002a9978(init,e->b.work,e->b.save,4,&pc));memcpy(expected_heat,init->heat,sizeof(heat));
  for(int bad=sample==14?27:0;bad>=0;--bad){
   memcpy(p,bound,size);*m=active;*live.model=sampled_model;live.model->motion_owner=m;
   e->resource=resource;e->published=1;memcpy(init->heat,clean_heat,sizeof(heat));init->random=random;
   memcpy(body->bytes,packet,sizeof(packet));memset(body->bytes+0x40,0,4);
   memcpy(body->bytes+0x44,&(uint32_t){0x0012000a},4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
   memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;gh_title_player_view clone=player.view;
   if(bad==1)m->original_call.release_previous=0;if(bad==2)m->original_call.blend_frames=m->blend_frames=10;
   if(bad==3)m->original_call.candidate_offset+=4;if(bad==4)e->resource.source.generation++;if(bad==5)e->published=0;
   if(bad==6)m->flags=m->original_call.flags=2;if(bad==7)m->b.borrowed_resource_handle=1;
   if(bad==8)m->sequence_time++;if(bad==9)m->sequence_pending=1;if(bad==10)p[0x3ac]^=1;
   if(bad==11)body->bytes[0x44]++;if(bad==12)body->bytes[0x4c]++;if(bad==13)body->bytes[0x60]=1;
   if(bad==14)*source=&clone;if(bad==16)p[0x16d5]^=4;if(bad==17)p[0x16d2]^=0x80;
   if(bad==18)memcpy(p+0x54a,&(uint16_t){24},2);if(bad==19)memcpy(p+0x17cc,&(float){1},4);
   if(bad==20)raw[0x5fc]=1;if(bad==21)p[0x2f6]=2;
   if(bad==22||bad==23){m->sequence_time=bad==22?12:19;memcpy(p+0x41c,&m->sequence_time,4);}
   if(bad==24)m->motion.offset=m->original_call.motion_offset=word(resource.bytes+0x8f0);
   if(bad==25)p[0x17bc]=1;
   if(bad==26)m->sequence_window=2;if(bad==27)m->step_dt=2;
   memcpy(before,p,size);gh_enemy202_hit_call take={0};gh_game_scene_tables *actors=enemy->b.actors;
   if(!bad)enemy->b.actors=NULL;
   gh_actor_motion_status status=gh_enemy202_hit_0020a178(&take,enemy,&player.view,bad==15?2:3,&pc);
   raw[0x5fc]=0;
   if(bad){CHECK(status&&!take.phase&&!take.reacted&&!memcmp(before,p,size)&&
      !memcmp(clean_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));continue;}
   enemy->b.actors=actors;
   CHECK(status&&pc==0x131e10&&take.phase==4&&!take.reacted&&(word(p+0x548)>>16)==100&&
     word(p+0x17ac)==124&&word(p+0x17b4)==24&&
     word(p+0x16e8)==20&&!memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
   memcpy(before,p,size);m->original_call.candidate_offset++;
   CHECK(gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&pc==0x20a4e8&&take.phase==4&&
     !memcmp(before,p,size)&&!memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
   m->original_call.candidate_offset--;
   CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&take.phase==5&&take.reacted&&take.effect==0x12&&
     word(p+0x2f4)==0x701&&word(p+0x17ac)==124&&word(p+0x17b4)==24&&(word(p+0x548)>>16)==100&&
     word(p+0x17a4)==24&&word(p+0x17a8)==24&&word(p+0x17c4)==1&&(word(p+0x17c8)&0xffffu)==0x2a&&
     !memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
   memcpy(before,p,size);CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&!memcmp(before,p,size));
   gh_game_mt expected=random;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==(45u<<(draw&1))&&
     word(p+0x5b8)==0x42b40000&&!memcmp(&expected,&init->random,sizeof(expected)));
   for(unsigned n=0;n<3;n++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));take.phase=9;
   CHECK(!gh_enemy202_impact_00271810(&take,enemy,&player.view,&pc)&&take.phase==10&&
     take.impact.bank==0x58&&take.impact.index==0x12&&take.impact.heat_after_critical&&
     !gh_enemy202_impact_00271810(&take,enemy,&player.view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_actor_motion_arena_critical(m)&&!arena_critical_voice(enemy,disc,elf,elf_size)&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   /* Enter from TIMERS with 24 HP lost. The original 253DE8
    * releases 8FC and issues ABC/C1. */
   amp_front_probe probe={.entry=e};m->b.sound=amp_front_sound;m->b.sound_context=&probe;
   uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
   gh_game_effects *effects=calloc(1,sizeof(*effects));
   CHECK(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,room));
   m->b.effect=r103_md2_release;m->b.context=effects;
   gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},
     .work=e->b.work,.random=&init->random,.model=live.model,.atan_coeff=enemy->b.atan_coeff};
   gh_enemy202_move fall={.stage=3,.player_aux_698_known=1,.impact_bindings=fx};CHECK(!gh_enemy202_move_bind_opacity(&fall,&opacity));
   status=gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size);
   if(status!=GH_ACTOR_MOTION_CALLEE||fall.frontier!=0x2cba48||fall.state1_phase!=9||probe.calls!=1)
    fprintf(stderr,"MD2 case ABC status%u frontier%x stage%u pending%x state%x phase%u calls%u row%zx flags%x\n",
     status,fall.frontier,fall.stage,fall.pending_ai_pc,word(p+0x2f4),fall.state1_phase,probe.calls,(size_t)fall.reaction_resource_offset,m->flags);
   CHECK(status==GH_ACTOR_MOTION_CALLEE&&fall.frontier==0x2cba48&&fall.pending_ai_pc==0x253de8&&
     fall.reaction_resource_offset==0xabc&&fall.state1_phase==9&&probe.calls==1&&
     m->motion.offset==word(resource.bytes+0xabc)&&m->sequence_offset==word(resource.bytes+0xac0)&&
     m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==5&&!m->flags&&
     (word(p+0x548)>>16)==100&&word(p+0x17ac)==124&&word(p+0x17b4)==24);
   CHECK(!gh_enemy202_move_00208be0(&fall,enemy,&player.view,elf,elf_size)&&fall.original_returned&&probe.calls==2&&
     word(p+0x2f4)==0x10701&&(word(p+0x548)>>16)==100&&word(p+0x17b4)==24);
   m->b.context=e->b.effects;
   gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);
  }
 }
 *source=previous;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));init->random=random;
 init->continue_count=continues;memcpy(e->b.save.bytes+0x1c,&old_score,4);memcpy(init->enemies+0x514,&manager,4);
 init->camera=camera_before;init->active_camera=active_camera;e->resource=resource;e->published=1;
 memcpy(p,saved,size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+i*0x220,0x220);
 free(parts);free(before);free(bound);free(saved);
 puts("PASS R103 MD2 reverse8FC frames13/14/17/18,rank3 Give12 HP124->100,27 immutable refusals,critical pair resource retry and ABC fall");
 return 0;
}

/* EMS stamp 5 owns rank 3 95C/964. This C0 loops;
 * release_previous must remain zero across Take, stun and critical impact. */
static int check_r103_md2_charge_critical(gh_enemy_ems *owner,gh_game_init_state *init,
 gh_disc *disc,const void *elf,size_t elf_size)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,5,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t *p=actor->view.bytes;
 const size_t size=actor->view.size,parts_size=(size_t)live.model->part_count*0x220;
 uint8_t *saved=malloc(size),*bound=malloc(size),*parts=malloc(parts_size);CHECK(saved&&bound&&parts);
 memcpy(saved,p,size);for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;const uint32_t old_score=word(e->b.save.bytes+0x1c),manager=word(init->enemies+0x514);
 const int continues=init->continue_count;uint8_t heat[sizeof(init->heat)],packet[0x64],raw[GH_TITLE_PLAYER_BYTES]={0};
 memcpy(heat,init->heat,sizeof(heat));memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x10b00},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 init->continue_count=0;memset(init->enemies+0x514,0,4);memcpy(e->b.save.bytes+0x1c,&(uint32_t){0x01000be8},4);
 memcpy(p+0x548,&(uint32_t){0x00940094},4);memcpy(p+0x2f4,&(uint32_t){0x21a00},4);
 memcpy(p+0x16d0,&(uint32_t){0x04301002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);p[0x17c3]=p[0x622]=0;
 memcpy(p+0x5a8,&(float){1},4);m->b.effect=r103_md2_release;m->b.context=e->b.effects;
 gh_actor_motion_call issue={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issue,m,&m->b,
  word(resource.bytes+0x95c),word(resource.bytes+0x964),0,3,0,0)&&!gh_actor_motion_call_step_002a8578(&issue)&&issue.complete);
 memcpy(p+0x2f4,&(uint32_t){0x31a00},4);
 /* The first sequence sample still uses the old playback rate.
  * Let Step publish the new speed and wrap the charge four times. */
 int ended=0;unsigned cues=0;
 m->b.sound=r103_multiclock_sound;m->b.sound_context=&cues;
 for(unsigned tick=0;tick<50;++tick){
  const gh_actor_motion_status step=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(step)fprintf(stderr,"charge step %u pc %x status %u cues %u\n",tick,pc,step,cues);
  CHECK(!step);
 }
 /* Frames 5 and 13 request sound in each loop, then frame 5 once more. */
 CHECK(cues==9&&!ended&&word(p+0x41c)==0x4117ff94u&&word(p+0x430)==0x412fff92u&&
    (word(p+0x3ac)&0xffffu)==0x9c1&&p[0x436]==4&&word(p+0x3a8)==0x3fbfffedu&&
    m->sequence_window==1.499997735f&&m->step_dt==1.499997735f&&!m->original_call.release_previous);
 memset(p+0x54c,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x17cc,0,4);memset(p+0x17ca,0,2);
 memset(p+0x16e8,0,8);memset(p+0x17a4,0,20);memset(p+0x17b4,0,4);memset(p+0x5b4,0,8);
 p[0x17b8]=p[0x17bb]=p[0x17bd]=1;p[0x17b9]=p[0x17ba]=p[0x17bc]=0;
 memcpy(bound,p,size);const gh_actor_motion active=*m;const gh_actor_model active_model=*live.model;uint8_t clean_heat[sizeof(heat)],expected_heat[sizeof(heat)];
 memset(init->heat,0,sizeof(heat));memcpy(init->heat,&(float){100},4);memcpy(clean_heat,init->heat,sizeof(heat));
 CHECK(!gh_game_heat_gain_002a9978(init,e->b.work,e->b.save,2,&pc)&&!gh_game_heat_gain_002a9978(init,e->b.work,e->b.save,4,&pc));
 memcpy(expected_heat,init->heat,sizeof(heat));
 for(int bad=19;bad>=0;bad--){
  memcpy(p,bound,size);*m=active;e->resource=resource;e->published=1;*live.model=active_model;live.model->motion_owner=m;
  memcpy(init->heat,clean_heat,sizeof(heat));init->random=random;memcpy(body->bytes,packet,sizeof(packet));
  memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint32_t){0x0012000a},4);
  memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
  gh_title_player_view copied=player.view;
  if(bad==1)m->original_call.release_previous=1;if(bad==2)m->original_call.candidate_offset+=4;
  if(bad==3)e->resource.source.generation++;if(bad==4)e->published=0;
  if(bad==5)p[0x16d5]^=4;if(bad==6)p[0x16d1]^=0x10;if(bad==7)p[0x3ac]^=1;
  if(bad==8)m->sequence_time++;if(bad==9)m->b.borrowed_resource_handle=1;if(bad==10)p[0x17c3]=1;
  if(bad==11)body->bytes[0x44]++;if(bad==12)body->bytes[0x4c]++;if(bad==13)body->bytes[0x60]=1;
  if(bad==15)memcpy(p+0x16e8,&(uint32_t){181},4);if(bad==16)m->sequence_window=1;
  if(bad==17)*source=&copied;if(bad==18)memcpy(p+0x54a,&(uint16_t){24},2);if(bad==19)p[0x17ca]=1;
  uint8_t *before=malloc(size);CHECK(before);memcpy(before,p,size);gh_enemy202_hit_call take={0};
  gh_game_scene_tables *actors=enemy->b.actors;if(!bad)enemy->b.actors=NULL;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&take,enemy,&player.view,bad==14?2:3,&pc);
  if(bad){CHECK(status&&!take.phase&&!memcmp(before,p,size)&&!memcmp(clean_heat,init->heat,sizeof(heat))&&
    !memcmp(&random,&init->random,sizeof(random)));free(before);continue;}
  enemy->b.actors=actors;
  CHECK(status&&pc==0x131e10&&take.phase==4&&!take.reacted&&(word(p+0x548)>>16)==124&&
    word(p+0x17ac)==148&&word(p+0x17b4)==24&&word(p+0x16e8)==20&&
    !memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
  memcpy(before,p,size);m->original_call.candidate_offset++;
  CHECK(gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&pc==0x20a4e8&&take.phase==4&&
    !memcmp(before,p,size)&&!memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
  m->original_call.candidate_offset--;
  CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&take.phase==5&&take.reacted&&
    word(p+0x2f4)==0x701&&(word(p+0x548)>>16)==124&&word(p+0x17a4)==24&&word(p+0x17a8)==24&&
    word(p+0x16d0)==0x04301002u&&!memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
  memcpy(before,p,size);CHECK(!gh_enemy202_hit_0020a178(&take,enemy,&player.view,3,&pc)&&!memcmp(before,p,size)&&
    !memcmp(expected_heat,init->heat,sizeof(heat))&&!memcmp(&random,&init->random,sizeof(random)));
  gh_game_mt expected=random;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==(45u<<(draw&1))&&
    word(p+0x5b8)==0x42b40000u&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned n=0;n<3;n++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));take.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&take,enemy,&player.view,&pc)&&take.phase==10&&
    take.impact.bank==0x58&&take.impact.index==0x12&&take.impact.heat_after_critical&&
    !gh_enemy202_impact_00271810(&take,enemy,&player.view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!arena_critical_voice(enemy,disc,elf,elf_size)&&!memcmp(&expected,&init->random,sizeof(expected)));
  free(before);
 }
 *source=previous;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));init->random=random;init->continue_count=continues;
 memcpy(e->b.save.bytes+0x1c,&old_score,4);memcpy(init->enemies+0x514,&manager,4);
 e->resource=resource;e->published=1;memcpy(p,saved,size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+i*0x220,0x220);
 free(parts);free(bound);free(saved);
 puts("PASS actual R103 MD2 stamp5 C0 charge95C/964 loop4 sample9.499897/9C1:148->124/701,one Heat prefix,wall retry,stun45/90,critical impact4MT and19 immutable refusals");return 0;
}
