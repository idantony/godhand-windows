#include "game_enemy_grab.h"
typedef struct {gh_enemy_actor *enemy;unsigned offers,sounds;} em27_grab_probe;
static gh_actor_motion_status em27_grab_sound(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 em27_grab_probe *f=opaque;CHECK(r->model==&f->enemy->entry.initialize.model.model&&r->actor&&r->actor->bytes==f->enemy->entry.object.view.bytes);
 ++f->sounds;*handle=f->sounds;*pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status em27_grab_offer(void *opaque,const gh_enemy_actor *enemy,unsigned kind,uint32_t *pc)
{
 em27_grab_probe *f=opaque;CHECK(enemy==f->enemy&&kind==2&&word(enemy->entry.object.view.bytes+0x2f4)==0x4d00);
 CHECK(word(enemy->entry.object.view.bytes+0x54c)==0x41f00000);
 CHECK(gh_enemy_grab_active_offer(enemy, kind) && !gh_enemy_grab_active_offer(enemy, 3));
 const gh_actor_motion_invocation issued = f->enemy->motion.motion.original_call;
 f->enemy->motion.motion.original_call.candidate_offset++;
 CHECK(!gh_enemy_grab_active_offer(enemy, kind));
 f->enemy->motion.motion.original_call = issued;
 ++f->offers;*pc=0x129718;return GH_ACTOR_MOTION_CALLEE; /* Observe, never fabricate PL00 acceptance. */
}
static int check_registered_em27_grab(gh_enemy_actor *enemy,gh_game_title_player *player,
 const uint8_t *elf,size_t elf_size,unsigned rank_raw,unsigned mirror,
 const gh_object_opacity_environment *opacity,const gh_scene_nearcheck *navigation,const gh_effect_create_bindings *fx)
{
 uint8_t *e=enemy->entry.object.view.bytes,*p=player->view.bytes;const size_t bytes=enemy->entry.object.view.size;
 uint8_t *base=malloc(bytes),*before=malloc(bytes);CHECK(base&&before);memcpy(base,e,bytes);
 uint8_t saved_player[GH_TITLE_PLAYER_BYTES];memcpy(saved_player,p,sizeof(saved_player));
 gh_actor_motion_bindings original=enemy->motion.motion.b;const gh_object_view resource=enemy->entry.resource;
 const gh_enemy_request request=enemy->entry.request;const gh_game_mt rng=enemy->entry.b.init->random;
 /* The caller loaded actual R102 EMS stamp4, picked up the real OM363,
  * and completed 26B1E8. Preserve its original mode8 through the grab. */
 CHECK(word(e+0x16c4)==8&&gh_enemy_em27_unarmed_exchange(enemy));
 em27_grab_probe probe={.enemy=enemy};enemy->motion.motion.b.sound=em27_grab_sound;enemy->motion.motion.b.sound_context=&probe;
 for(unsigned near=0;near<2;near++){
  memcpy(e,base,bytes);memcpy(e+0x2f4,&(uint32_t){0x4b00},4);
  memcpy(e+0x104,&(uint32_t){0},4);memcpy(e+0x5a8,&(float){1},4);e[0x17c3]=(uint8_t)mirror;
  memset(e+0x3ac,0,2);memset(e+0x54c,0,4);memset(e+0x5fc,0,4);memset(e+0x1734,0,4);memset(e+0x17cc,0,4);
  memcpy(e+0x618,&(float){near?1:100},4);memset(p+0x54c,0,4);memcpy(p+0x15f4,&(uint32_t){0},4);
  memcpy(p+0x54a,&(uint16_t){21},2);memcpy(p+0x2f4,&(uint32_t){0x10000},4);
  float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=near?1:10;
  memcpy(player->view.alias_f0,target,12);memcpy(p+0xb0,target,12);
  if(!near)for(unsigned bad=0;bad<7;bad++){
   if(bad==0)enemy->entry.published=0;
   if(bad==1)enemy->entry.resource.source.generation++;
   if(bad==2)enemy->entry.request.dependency_flags=0;
   if(bad==3)memcpy(e+0x16c4,&(uint32_t){6},4);
   if(bad==4)enemy->timers.room_weapon_handle=1;
   if(bad==5)enemy->motion.motion.b.resource_bytes--;
   if(bad==6)enemy->timers.room_weapon_drop_stage=1;
   memcpy(before,e,bytes);const gh_game_mt prior=enemy->entry.b.init->random;
   gh_enemy202_move badmove={.stage=10,.pending_ai_pc=0x234d30};
   CHECK(gh_enemy202_move_00208be0(&badmove,enemy,&player->view,elf,elf_size)&&
    !badmove.substate67_motion.active&&!memcmp(&prior,&enemy->entry.b.init->random,sizeof(prior)));
   enemy->entry.published=1;enemy->entry.resource=resource;enemy->entry.request=request;
   memcpy(e+0x16c4,base+0x16c4,4);enemy->timers.room_weapon_handle=0;enemy->timers.room_weapon_drop_stage=0;
   enemy->motion.motion.b.resource_bytes=original.resource_bytes;
  }
  unsigned ticks=0;const unsigned offers=probe.offers;
  for(;ticks<250;ticks++){
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x234d30,.player_grab=em27_grab_offer,.player_grab_context=&probe,
    .opacity=opacity,.navigation=navigation,.impact_bindings=*fx};
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   if(status&&move.frontier==0x129718){
    CHECK(near&&probe.offers==offers+1&&word(e+0x2f4)==0x4d00);
    CHECK(!gh_enemy_grab_active_offer(enemy,2));
    const gh_game_mt paused=enemy->entry.b.init->random;const uint32_t frame=word(e+0x430);
    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x129718&&
     probe.offers==offers+2&&word(e+0x430)==frame&&!memcmp(&paused,&enemy->entry.b.init->random,sizeof(paused)));
    break;
   }
   if(status)fprintf(stderr,"EM27 grab rank%u mirror%u near%u tick%u pc%08X stage%u frame%u state%08X\n",rank_raw,mirror,near,ticks,move.frontier,move.substate67_stage,word(e+0x430),word(e+0x2f4));
   CHECK(!status&&move.original_returned);
   const gh_actor_motion *m=&enemy->motion.motion;
   if(ticks==0)CHECK(m->motion.offset==word(resource.bytes+0x50c)&&
    m->sequence_offset==word(resource.bytes+(rank_raw?0x514:0x510))&&m->blend_frames==10&&m->flags==(mirror?2:0)&&
    m->original_call.complete&&m->original_call.release_previous);
   if(death_half(e+0x2f4)!=0x4b00){CHECK(!near&&probe.offers==offers);break;}
  }
  CHECK(ticks<250);
 }
 /* The subsequent hold is an explicit component input; the rejected
  * player callback above is never acknowledged by this test. */
 memcpy(e+0x2f4,&(uint32_t){0x4d00},4);memset(p+0x550,0,12);
 memcpy(p+0x2f4,&(uint32_t){0x0b01},4);memset((uint8_t*)enemy->entry.b.work+8,0,4);
 gh_game_action_buttons buttons={0};gh_game_action_buttons_reset_001f72c0(&buttons);
 unsigned hold_ticks=0;
 for(;hold_ticks<250;hold_ticks++){
  gh_enemy202_move hold={.stage=10,.pending_ai_pc=0x236190,.opacity=opacity,.navigation=navigation,
   .impact_bindings=*fx,.grab_buttons=&buttons};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&hold,enemy,&player->view,elf,elf_size);
  if(status)fprintf(stderr,"EM27 hold rank%u mirror%u tick%u pc%08X stage%u state%08X\n",rank_raw,mirror,hold_ticks,hold.frontier,hold.substate67_stage,word(e+0x2f4));
  CHECK(!status&&hold.original_returned);
  const gh_actor_motion *m=&enemy->motion.motion;
  if(!hold_ticks)CHECK(m->motion.offset==word(resource.bytes+0x518)&&m->sequence_offset==word(resource.bytes+0x51c)&&
   !m->start_frame_bits&&!m->blend_frames&&!m->flags&&m->original_call.complete&&m->original_call.release_previous);
  if(death_half(e+0x2f4)!=0x4d00)break;
 }
 CHECK(hold_ticks<250);
 enemy->motion.motion.b=original;enemy->entry.resource=resource;enemy->entry.request=request;
 memcpy(e,base,bytes);memcpy(p,saved_player,sizeof(saved_player));enemy->entry.b.init->random=rng;
 free(base);free(before);puts("PASS real R102 released EM27 mode8 grab50C rank/mirror: far complete, near original4D/arg2 pending retry, true518 short hold through return,7 owner exclusions");return 0;
}
