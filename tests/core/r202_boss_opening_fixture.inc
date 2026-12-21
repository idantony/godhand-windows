#include "game_actor_motion_r202_entry.h"
#include "game_player_factory.h"
#ifdef GH_TEST_R202_MELEE_FX
static gh_game_title_player *r202_continuous_player;static unsigned r202_continuous_mode;
#endif
#ifdef GH_TEST_R202_OPENING_PCM
static gh_game_title_player *r202_opening_live_player;
#endif
static unsigned r202_opening_half(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
/* Optional real sound provider: the default component preserves CORE8D's
 * genuine missing-consumer frontier. A provider can exercise all four cues. */
static gh_motion_sound_consumer r202_opening_real_sound;
static void *r202_opening_real_context;
static void (*r202_opening_voice_open)(gh_disc *,const gh_enemy_actor_bindings *,const gh_bundle *,const void *,size_t);
static void (*r202_opening_voice_flush)(void);
static void (*r202_opening_voice_close)(void);
static void (*r202_opening_continue)(gh_enemy_actor*,const gh_title_player_view*,const gh_object_opacity_environment*,const gh_cloth_step_bindings*,gh_player_shared_vector*,const gh_player_target_bindings*,const gh_enemy_actor_bindings*,const void*,size_t);
static void (*r202_live_before)(gh_enemy_actor*,const gh_title_player_view*,const gh_object_opacity_environment*,const gh_cloth_step_bindings*,gh_player_shared_vector*,const gh_player_target_bindings*,const gh_enemy_actor_bindings*,const void*,size_t);
static gh_player_target_status r202_opening_resolve(void *opaque,uint32_t handle,gh_title_player_view *view,uint32_t *pc)
{
 const gh_room_pools *pools=opaque;
 for(size_t i=0;i<pools->object_slots;++i){const gh_room_object_binding *binding=pools->objects+i;
  if(binding->handle!=handle)continue;
  if(binding->kind!=GH_ROOM_OBJECT_ENEMY&&binding->kind!=GH_ROOM_OBJECT_PLAYER){*pc=0x291518;return GH_PLAYER_TARGET_UNSUPPORTED;}
  void *object=NULL;if(gh_room_object_lookup(pools,handle,binding->kind,binding->owner,&object)||object!=binding->object){*pc=0x291518;return GH_PLAYER_TARGET_ARGUMENT;}
  *view=((const gh_game_title_player*)object)->view;*pc=0;return GH_PLAYER_TARGET_OK;
 }
 *pc=0x291518;return GH_PLAYER_TARGET_ARGUMENT;
}
#include "r202_ai_fixture.inc"
#ifdef GH_TEST_R202_DEATH
static const gh_room_state *r202_death_room;
static void verify_r202_death(gh_enemy_actor *,gh_game_title_player *,const gh_bundle *,const void *,size_t,
 const gh_object_opacity_environment *,const gh_cloth_step_bindings *,gh_player_shared_vector *,const gh_player_target_bindings *);
#endif
static void verify_r202_boss_opening(gh_disc *disc,gh_enemy_ems *owner,const gh_enemy_actor_bindings *b,
 const gh_bundle *room,const void *elf,size_t elf_size)
{
 gh_game_init_state *init=b->entry.init;gh_boot_work *work=b->entry.work;gh_room_pools *pools=b->entry.pools;uint32_t pc=0;
#if defined(GH_TEST_R202_OPENING_PCM)||defined(GH_TEST_R202_MELEE_FX)
 static gh_game_title_player player;player=(gh_game_title_player){0};
#else
 gh_game_title_player player={0};
#endif
 int present=0;C(!gh_game_player_construct_00312f00(&player,pools,work,&present)&&present);
 put(player.view.bytes+0x548,0x00330064);const float player_xyz[]={0,0,-8};memcpy(player.view.alias_f0,player_xyz,12);memcpy(player.view.bytes+0x630,player_xyz,12);
 /* Actual R202 has no PFD and an empty SCA. No fabricated nav/area units. */
 gh_game_pl_camera camera={0};gh_game_camera *prior=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 memcpy(camera.fields+0x200,player_xyz,12);const float eye[]={0,2,-12};memcpy(camera.fields+0x210,eye,12);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 C(!gh_cloth_templates_from_elf(&templates,elf,elf_size)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&
  !gh_cloth_runtime_from_elf(&globals,elf,elf_size)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&
  !gh_player_shared_vector_from_elf(&pivot,elf,elf_size));
 const gh_cloth_step_bindings cloth={.templates=&templates,.globals=&globals,.random=&init->random,.actors=b->actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 const gh_player_target_bindings targets={.pools=pools,.actors=b->actors,.player=&player.view,.resolve=r202_opening_resolve,.context=pools,.elf=elf,.elf_bytes=elf_size,.init=init};
 gh_game_title_player *actor=NULL;uint32_t handle=0;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(init,0,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle&&
  !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&word(actor->view.bytes+0x2f4)==0x7700u);
 gh_enemy_actor *enemy=live.enemy202;gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=actor->view.bytes;
 gh_motion_sound_consumer old_sound=motion->b.sound;void *old_context=motion->b.sound_context;
 const uint32_t flags=word((uint8_t*)work+0x5e4);put((uint8_t*)work+0x5e4,flags&~0x20000000u); /* Enable actual root motion. */
 if(r202_opening_voice_open)r202_opening_voice_open(disc,b,room,elf,elf_size);
 motion->b.sound=r202_opening_real_sound;motion->b.sound_context=r202_opening_real_context;
 unsigned frames=0,phases=0;
#ifdef GH_TEST_R202_DEATH
 verify_r202_death(enemy,&player,room,elf,elf_size,&opacity,&cloth,&pivot,&targets);goto r202_ai_done;
#endif
 if(r202_live_before){r202_live_before(enemy,&player.view,&opacity,&cloth,&pivot,&targets,b,elf,elf_size);goto r202_ai_done;}
 if(r202_ai_case>=0){verify_r202_ai(enemy,&player,room,elf,elf_size,&opacity,&cloth,&pivot,&targets);goto r202_ai_done;}
 gh_enemy202_move move={0};
 for(;frames<240;++frames){
  if(frames)move=(gh_enemy202_move){0};
  C(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot)&&!gh_enemy202_move_bind_targets(&move,&targets));
  phases|=1u<<raw[0x2f6];gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
  if(!r202_opening_real_sound){
   if(!status){C(move.original_returned&&frames<3);continue;}
   if(status)fprintf(stderr,"R202 opening first boundary frame%u status%u pc%X stage%u sub%u state%X sample%X\n",frames,status,move.frontier,move.stage,move.substate67_stage,word(raw+0x2f4),word(raw+0x440));
   C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&gh_actor_motion_bound_r202_entry(motion)&&
     motion->pending_sound.bank==0&&motion->pending_sound.program==0x8d&&motion->pending_sound.sequence_owner==motion&&
     !motion->pending_sound.sequence_record_index&&word(raw+0x2f4)==0x17700u);
   const gh_game_mt saved_rng=init->random;uint8_t *snapshot=malloc(actor->view.size);C(snapshot);memcpy(snapshot,raw,actor->view.size);
   for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)==status&&move.frontier==0x2cba48&&
    !memcmp(&saved_rng,&init->random,sizeof(saved_rng))&&!memcmp(snapshot,raw,actor->view.size));free(snapshot);break;
  }
  if(status)fprintf(stderr,"R202 opening frame%u status%u pc%X stage%u sub%u state%X sample%X\n",frames,status,move.frontier,move.stage,move.substate67_stage,word(raw+0x2f4),word(raw+0x440));
  C(!status&&move.original_returned);if(r202_opening_voice_flush)r202_opening_voice_flush();
  if(raw[0x2f5]!=0x77)break;
  if(raw[0x2f6]==3&&frames>140){C(r202_opening_half(raw+0x568)==10);C(!gh_enemy_ems_start_stamp_action_00295ce8(owner,init,0,&pc));}
 }
 if(r202_opening_real_sound)C(frames<240&&word(raw+0x2f4)==0x7500u&&(phases&0xf)==0xf);
 if(r202_opening_continue)r202_opening_continue(enemy,&player.view,&opacity,&cloth,&pivot,&targets,b,elf,elf_size);
r202_ai_done:
 if(r202_opening_voice_close)r202_opening_voice_close();motion->b.sound=old_sound;motion->b.sound_context=old_context;
 put((uint8_t*)work+0x5e4,flags);init->active_camera=prior;
#ifdef GH_TEST_R202_OPENING_PCM
 r202_opening_live_player=&player;
#else
#ifdef GH_TEST_R202_MELEE_FX
 if(r202_continuous_mode)r202_continuous_player=&player;else C(!gh_game_title_player_release(&player));
#else
 C(!gh_game_title_player_release(&player));
#endif
#endif
#ifndef GH_TEST_R202_DEATH
 if(!r202_live_before)printf("PASS R202 real77 initial C1/root physical step%s; phases%X frames%u\n",r202_opening_real_sound?"/all4 real sounds/wait/StartAction-to75":"/authentic CORE8D missing-consumer and same-cursor retry",phases,frames);
#endif
}
