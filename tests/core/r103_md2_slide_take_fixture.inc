#include "game_actor_sequence.h"
/* third-roll147: real EM04 MD2 slide tail SEQ publishes8 at frame13..38. */
static int check_r103_md2_slide_take(gh_enemy_ems *owner,const gh_enemy_actor_bindings *bindings)
{
 gh_game_init_state *init=bindings->entry.init;gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,4,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 CHECK(entry->request.object_kind==0x204&&entry->request.dependency_kind==0x20a&&entry->initialize.model.occurrence==2&&gh_enemy_entry_model_has_registered_resource(live.model));
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*bound=malloc(actor->view.size);gh_actor_motion *old=malloc(sizeof(*old));CHECK(saved&&bound&&old);
 memcpy(saved,p,actor->view.size);*old=*m;const gh_actor_motion *old_owner=live.model->motion_owner;
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];gh_game_mt random=init->random;
 gh_object_view resource=entry->resource;gh_enemy_request request=entry->request;
 uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
 memcpy(p+0x2f4,&(uint32_t){0x00071900},4);m->sequence_valid=0;
 gh_actor_motion_call bind={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,
  word(resource.bytes+0x9a8),word(resource.bytes+0x9ac),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 CHECK(m->motion.offset==0x35e4c0&&m->sequence_offset==0x35f740);
 memcpy(p+0x430,&(float){14},4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 CHECK(!gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc)&&(word(p+0x3ac)&0xffffu)==8);
 memcpy(bound,p,actor->view.size);gh_actor_motion canonical=*m;
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
 for(unsigned trial=0;trial<16;trial++){
  memcpy(p,bound,actor->view.size);*m=canonical;entry->resource=resource;entry->request=request;entry->published=1;
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;live.model->motion_owner=m;
  memcpy(p+0x548,&(uint32_t){0x00940094},4);memset(p+0x54c,0,4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
  p[0x17b9]=p[0x17ba]=p[0x17bc]=0;p[0x17bb]=p[0x17bd]=1;
  memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);memset(p+0x6ec,0,4);
  memcpy(body->bytes,packet,sizeof(packet));memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
  memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x4c,&(uint32_t){12},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);
  init->hitarea_native->last_hit_actors[body->index]=&player.view;
  if(trial==3)entry->published=0;
  if(trial==4)++entry->resource.source.generation;
  if(trial==5)m->sequence_offset++;
  if(trial==6)m->original_call.release_previous=0;
  if(trial==7)m->blend_frames=3;
  if(trial==8)m->flags=2;
  if(trial==9)memcpy(body->bytes+0x4c,&(uint32_t){11},4);
  if(trial==10)memcpy(body->bytes+0x44,&(uint16_t){11},2);
  if(trial==11)memcpy(body->bytes+0x60,&(uint32_t){1},4);
  if(trial==12)memcpy(p+0x2f4,&(uint32_t){0x00051900},4);
  if(trial==13)m->b.resource++;
  if(trial==14)entry->initialize.model.occurrence=1;
  gh_game_mt_seed_0030f2b0(&init->random,trial==1||trial==2||trial==15?2:1);gh_game_mt expected=init->random;uint32_t draw;
  if(trial==2)memcpy(p+0x17cc,&(float){1},4);
  if(trial==15)memcpy(p+0x17cc,&(uint32_t){0x7fc00000},4);
  gh_enemy202_hit_call call={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,1,&pc);
  if(trial==15){
   CHECK(status&&pc==0x26f1d8&&init->random.index==624&&call.phase==3&&(word(p+0x548)>>16)==136);
   memset(p+0x17cc,0,4);status=gh_enemy202_hit_0020a178(&call,enemy,&player.view,1,&pc);
  }
  if(trial>=3&&trial!=15){CHECK(status);entry->initialize.model.occurrence=2;continue;}
  CHECK(!status&&call.phase==5&&!gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
  const int recovered=trial==1||trial==15;
  CHECK(word(p+0x2f4)==(recovered?0x1401u:0x0701u)&&(word(p+0x548)>>16)==(recovered?148u:136u)&&call.reacted==!recovered);
  if(recovered)CHECK(word(p+0x54c)==0x40a00000&&word(p+0x17c4)==UINT32_MAX&&!(word(p+0x17c8)&0xffffu)&&!p[0x1866]);
  gh_game_mt done=init->random;CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player.view,1,&pc)&&!memcmp(&done,&init->random,sizeof(done)));
  if(!recovered){
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
   call.phase=9;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&call.phase==10&&!memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
 }
 memcpy(p,saved,actor->view.size);*m=*old;live.model->motion_owner=old_owner;entry->resource=resource;entry->request=request;entry->published=1;entry->initialize.model.occurrence=2;
 memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=old_source;init->random=random;memcpy(init->heat,heat,sizeof(heat));
 free(old);free(bound);free(saved);
 puts("PASS registered R103 MD2 real9A8/9AC start0 blend2 SEQ8: Give12 148to136, original grounded1MT recovery/fall/stun refusal, exact retry and12 ownership/C1/packet refusals");return 0;
}
