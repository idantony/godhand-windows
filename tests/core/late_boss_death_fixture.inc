#include "game_enemy_late_death.h"
static unsigned late_death_cues,late_death_pause;
static gh_actor_motion_status late_death_observe(void*ctx,const gh_motion_sound_request*q,uint32_t*h,uint32_t*pc)
{
 if(q->sequence_owner)return quiet_seq(ctx,q,h,pc);
 C(gh_enemy_late_death_sound_request(q->model,q));
 gh_motion_sound_request copy=*q;C(!gh_enemy_late_death_sound_request(q->model,&copy));
 gh_motion_sound_request*pending=(gh_motion_sound_request*)q;const gh_motion_sound_request saved=*q;
 pending->argument7=1;C(!gh_enemy_late_death_sound_request(q->model,q));*pending=saved;
 pending->bank=0;C(!gh_enemy_late_death_sound_request(q->model,q));*pending=saved;
 gh_enemy_entry*e=(gh_enemy_entry*)q->model->enemy_entry;uint64_t gen=e->resource.source.generation;
 e->resource.source.generation++;C(!gh_enemy_late_death_sound_request(q->model,q));e->resource.source.generation=gen;
 C(gh_enemy_late_death_sound_request(q->model,q));*h=0;*pc=0;
 if(!late_death_pause){late_death_pause=1;*pc=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;}
 late_death_cues++;return GH_ACTOR_MOTION_OK;
}
static void check_late_death_prefix(gh_enemy_actor*a,gh_game_title_player*player)
{
 uint8_t*p=a->entry.object.view.bytes;gh_actor_motion*m=&a->motion.motion;
 gh_enemy202_move death={0};gh_game_init_state*init=a->entry.b.init;
 gh_game_pl_camera camera={0};gh_game_camera*previous=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 memcpy(camera.fields+0x200,p+0xf0,12);memcpy(camera.fields+0x210,player->view.alias_f0,12);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};gh_scene_nearcheck nav={0};C(!gh_scene_nearcheck_bind_0031c1d0(&nav,NULL));
 C(!gh_enemy202_move_bind_navigation(&death,&nav)&&!gh_enemy202_move_bind_opacity(&death,&opacity));
 if(a->b.spawn_effect){gh_camera_envelope ref={0};uint32_t pc=0;C(!gh_game_camera_envelope_from_elf(&ref,a->entry.b.boot_elf,a->entry.b.boot_elf_bytes,&pc));gh_effect_create_bindings fx=*a->b.spawn_effect;fx.atan_coeff=ref.atan_coeff;C(!gh_enemy202_move_bind_impact(&death,&fx));}
 const gh_game_mt before=a->entry.b.init->random;gh_game_mt expected=before;
 uint32_t draw=0;if(late_word(p+0x564)!=0x264)C(!gh_game_mt_next_0030f348(&expected,&draw));
 const unsigned row=late_word(p+0x564)==0x250?((draw&1)?0xacc:0xad4):late_word(p+0x564)==0x260?0x31a4:
  ((late_word(p+0x16d4)&0x10000000u)?0x33a8:0x33b0);
 m->b.sound=late_death_observe;late_death_cues=late_death_pause=0;
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&death,a,&player->view,a->entry.b.boot_elf,a->entry.b.boot_elf_bytes);
 fprintf(stderr,"DEATH dep%X status%d pc%X stage%u dp%u ph%u row%X expected%X cues%u\n",late_word(p+0x564),status,death.frontier,death.stage,death.death_phase,p[0x2f6],death.reaction_resource_offset,row,late_death_cues);
 C(status&&death.frontier==0x2cbf78&&late_death_pause&&!late_death_cues&&death.reaction_resource_offset==row&&!a->entry.reaction_move&&!memcmp(&expected,&a->entry.b.init->random,sizeof(expected)));
 const gh_motion_sound_request pending=death.reaction_sound;
 status=gh_enemy202_move_00208be0(&death,a,&player->view,a->entry.b.boot_elf,a->entry.b.boot_elf_bytes);
 fprintf(stderr,"DEATH continued status%d pc%X stage%u dp%u ph%u row%X call%X/%u sample%g cues%u\n",status,death.frontier,death.stage,death.death_phase,p[0x2f6],death.reaction_resource_offset,m->original_call.start_frame_bits,m->original_call.blend_frames,m->sequence_time,late_death_cues);
 C(late_death_cues==(late_word(p+0x564)==0x250?2u:1u)&&!a->entry.reaction_move&&pending.model==m->b.model);
 C(death.reaction_resource_offset==row&&m->motion.offset==late_word(a->entry.resource.bytes+row)&&m->sequence_offset==late_word(a->entry.resource.bytes+row+4)&&m->original_call.blend_frames==5&&m->original_call.release_previous);
 for(unsigned frame=0;frame<400;frame++){
  if(status){fprintf(stderr,"DEATH boundary dep%X pc%X stage%u dp%u state%X sample%g\n",late_word(p+0x564),death.frontier,death.stage,death.death_phase,late_word(p+0x2f4),m->sequence_time);fprintf(stderr,"queue%X:%X:%X count%u bound%d profile%d call%d\n",late_word(p+0x3b0),late_word(p+0x3b4),late_word(p+0x3b8),gh_late_take_half(p+0x3ae),gh_late_bound_death(m),!!gh_late_take_profile(m->b.model),gh_actor_motion_matches_enemy_call(&a->entry,m,0,1,0));break;}
  death=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_navigation(&death,&nav)&&!gh_enemy202_move_bind_opacity(&death,&opacity));
  if(a->b.spawn_effect){gh_camera_envelope ref={0};uint32_t pc=0;C(!gh_game_camera_envelope_from_elf(&ref,a->entry.b.boot_elf,a->entry.b.boot_elf_bytes,&pc));gh_effect_create_bindings fx=*a->b.spawn_effect;fx.atan_coeff=ref.atan_coeff;C(!gh_enemy202_move_bind_impact(&death,&fx));}
  status=gh_enemy202_move_00208be0(&death,a,&player->view,a->entry.b.boot_elf,a->entry.b.boot_elf_bytes);
 }
 init->active_camera=previous;

}
