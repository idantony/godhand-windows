#include "r103_md2_flip_death_fixture.inc"

/* sq19: interrupted 259A88. Sample the authored SEQ interval and a real
 * footstep through the silent recorder before publishing PL00's Take. */
static int check_r103_md2_flip_lethal(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,
 const gh_effect_create_bindings *effects)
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
  entry->initialize.model.occurrence==2&&r.file_extent>=0xb3c&&
  !gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0xb00},4);
 memcpy(raw+0x5e8,&(uint32_t){10},4);
 const int mirror=stamp==5;const size_t row=mirror?0xb34:0xb2c;
 unsigned cues=0;
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 m->b.sound=r103_multiclock_sound;m->b.sound_context=&cues;
 memcpy(p+0x2f4,&(uint32_t){0x1401},4);p[0x17c3]=mirror;
 memcpy(p+0x3ac,&(uint16_t){mirror?8:0x208},2);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+4),0,3,mirror?2:0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;memcpy(p+0x430,&(float){mirror?66:56},4);
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 int ended=0;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  (word(p+0x3ac)&0xffffu)==0x10&&cues==1);
 memcpy(p+0x548,&(uint32_t){0x00040094},4);memset(p+0x54c,0,4);memset(p+0x17cc,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
 memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x6ec,0,4);
 p[0x17b9]=p[0x17ba]=p[0x17bc]=0;p[0x17bb]=p[0x17bd]=1;
 memcpy(bound,p,actor->view.size);const gh_actor_motion active=*m;
 for(int trial=22;trial>=0;--trial){
  memcpy(p,bound,actor->view.size);*m=active;entry->resource=r;entry->published=1;
  live.model->motion_owner=m;memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(body->bytes,packet,sizeof(packet));memset(body->bytes+0x40,0,4);
  memcpy(body->bytes+0x44,&(uint16_t){100},2);memcpy(body->bytes+0x46,&(uint16_t){7},2);
  memcpy(body->bytes+0x4c,&(uint32_t){4},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
  *source=&player.view;init->random=random;
  if(trial==1)entry->published=0;
  if(trial==2)entry->resource.source.generation++;
  if(trial==3)m->original_call.release_previous=0;
  if(trial==4)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+(mirror?0xb30:0xb38));
  if(trial==5)m->b.borrowed_resource_handle=1;
  if(trial==6)m->blend_frames=m->original_call.blend_frames=5;
  if(trial==7)p[0x17c3]^=1;
  if(trial==8)live.model->motion_owner=NULL;
  if(trial==9)body->bytes[0x44]++;
  if(trial==10)body->bytes[0x60]=1;
  if(trial==11)p[0x2f6]=2;
  if(trial==12)p[0x3ac]=8;
  if(trial==13)m->sequence_pending=1;
  if(trial==14){m->sequence_time=30;memcpy(p+0x41c,&m->sequence_time,4);}
  if(trial==15)p[0x17ba]=1;
  if(trial==16)body->bytes[0x4c]=6;
  if(trial==18)m->motion.count--;
  if(trial==19)p[0x41c]^=1;
  gh_enemy202_hit_call call={0};
  if(trial>=20){
   /* A resumed reaction must retain positive saved HP, the original
    * power and the queued bank1 cue. Do not issue damage again. */
   call.phase=3;memset(p+0x54a,0,2);
   memcpy(p+0x17ac,&(uint32_t){trial==20?0:4},4);
   memcpy(p+0x17b4,&(uint32_t){trial==21?3:4},4);
   memcpy(p+0x17c4,&(uint32_t){1},4);memcpy(p+0x17c8,&(uint16_t){trial==22?0:0x2a},2);
   CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player.view,2,&pc)&&pc==0x20a7e0&&
    call.phase==3&&!call.reacted&&word(p+0x2f4)==0x00011401u);
   memcpy(p+0x17ac,&(uint32_t){4},4);memcpy(p+0x17b4,&(uint32_t){4},4);
   memcpy(p+0x17c8,&(uint16_t){0x2a},2);
   CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,2,&pc)&&call.phase==5&&call.reacted&&
    word(p+0x2f4)==2&&word(p+0x17a4)==word(bound+0x17a4)&&
    !memcmp(&init->random,&random,sizeof(random))&&cues==1);
   continue;
  }
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,trial==17?3:2,&pc);
  CHECK(cues==1&&!memcmp(&init->random,&random,sizeof(random)));
  if(trial){
   CHECK(status&&pc&&!call.phase&&!call.reacted&&(word(p+0x548)>>16)==4);
   continue;
  }
  CHECK(!status&&!pc&&call.reacted&&call.phase==5&&!call.effect&&word(p+0x2f4)==2&&
   !(word(p+0x548)>>16)&&word(p+0x17ac)==4&&word(p+0x17b4)==4&&
   word(p+0x17c4)==1&&(word(p+0x17c8)&0xffffu)==0x2a&&
   word(p+0x16e8)==word(bound+0x16e8)&&!memcmp(m,&active,sizeof(active)));
  memcpy(bound,p,actor->view.size);
  gh_enemy202_hit_call again={0};
  CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,2,&pc)&&
   !gh_enemy202_hit_0020a178(&again,enemy,&player.view,2,&pc)&&!again.reacted&&!again.phase&&
   !memcmp(p,bound,actor->view.size)&&!memcmp(&random,&init->random,sizeof(random))&&cues==1);
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!memcmp(&random,&init->random,sizeof(random)));
  gh_game_mt expected=random;uint32_t draw;
  for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  call.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&call.phase==10&&
   !gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&
   !memcmp(&expected,&init->random,sizeof(expected))&&cues==1);
  const gh_actor_motion lethal=*m;const gh_actor_model dying=*live.model;
  memcpy(bound,p,actor->view.size);
  for(unsigned choice=0;choice<2;choice++){
   CHECK(!check_flip_standing_death(enemy,&player,choice,effects));
   memcpy(p,bound,actor->view.size);*m=lethal;*live.model=dying;
  }
 }
 *source=previous;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 entry->resource=r;entry->published=1;memcpy(p,saved,actor->view.size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 init->random=random;free(parts);free(bound);free(saved);
 printf("PASS R103 MD2 %zX flip SEQ10 rank2 Give07 HP4 to 0, state02, pending cue, retry, impact and 22 refusals\n",row);
 return 0;
}
