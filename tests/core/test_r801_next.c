#include "game_enemy_actor.h"
#include "game_enemy_request.h"
#include "game_enemy_move.h"
#include "game_enemy_late_choice.h"
#include "game_cloth_runtime.h"
#include "game_enemy_row2.h"
#include "game_effect_em6a.h"
#include "game_camera_envelope.h"
#include "game_effects_frame.h"
#include "display_state.h"
#include "game_room_death_dispatch.h"
#include "se_voice.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"R801 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t late_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static void late_put(void *p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static unsigned r801_test_half(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
#include "r801_wait_audio_fixture.inc"
static gh_actor_motion_status r801_full_sound(void*ctx,const gh_motion_sound_request*q,uint32_t*h,uint32_t*pc){(void)ctx;return gh_actor_attached_sound_motion(&r801_audio.adapter,q,h,pc);}
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned room_id,unsigned kind,unsigned seed,unsigned mirror,int pressure)
{
 char path[40];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);size_t rn,en,ln;uint8_t *rd=load(disc,path,&rn);
 snprintf(path,sizeof(path),"em/em%02x.dat",kind-0x200);uint8_t *em=load(disc,path,&en),*language=load(disc,"etc/core_usa.bin",&ln);
 gh_bundle bundle,lang;gh_bundle_entry ems,idd;C(!gh_bundle_open(rd,rn,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t cold_pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&cold_pc));uint8_t save_data[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=0,stop=0,state=0;float rate=1;
 gh_core_save_view save={save_data,sizeof(save_data)};gh_boot_work work={.room=(uint16_t)room_id,.phase569=2,.canonical_rate574=1};
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));late_put((uint8_t*)&work+0x5e4,0x20000000);work.canonical_rate574=1;
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,(uint16_t)room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,(uint16_t)room_id,0,&room)&&
  !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_enemy_request request={0};int spawn=0;int16_t hp=0;uint32_t pc=0;
 C(!gh_enemy_request_from_room_00294ca0(&room,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,kind,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,kind,em,en));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *id_runtime=NULL;gh_game_cockpit *cockpit=NULL;
 C(ids&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 uint32_t fog=0;gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes};
 size_t cn;uint8_t *core=load(disc,"etc/core.dat",&cn);gh_game_effects *effects=calloc(1,sizeof(*effects));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));b.effects=effects;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_effect_create_bindings fx={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.random=&init->random};
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};
 C(!gh_scene_actors_0012e670(&actors,&bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_collision_scroll_mutation scroll={0};
 gh_enemy_actor_bindings bindings={.entry=b,.cockpit=cockpit,.ik=&ik,.canonical_rate=&work.canonical_rate574,.spawn_effect=&fx,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.weapon_scroll=&scroll};


 gh_game_world_light light={0};C(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&bundle,heap));bindings.world_light=&light;
 gh_enemy_actor native_enemy={0};gh_game_title_player *actor=NULL;
 gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(&native_enemy,&bindings,&request,0,0,&actor);
 if(entered)fprintf(stderr,"Entry R%X e%d pc%X stage%u\n",room_id,entered,native_enemy.frontier,native_enemy.stage);
 C(!entered&&actor&&native_enemy.stage==13);uint8_t*p=actor->view.bytes;native_enemy.motion.motion.b.sound=r801_full_sound;
 r801_audio_open(disc,heap,init,&work,&native_enemy.entry,elf,elf_bytes,&bundle);work.phase569=2;work.canonical_rate574=1;p[0x17c3]=(uint8_t)mirror;gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt expected=init->random;uint32_t draw=0;C(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned row=0x3d54+8u*(draw&1u),end=row==0x3d54?81u:61u;
 gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,&pools,&work,&present)&&present);
 float target[4];memcpy(target,actor->view.alias_f0,16);float yaw;memcpy(&yaw,p+0x104,4);
 target[0]+=6.4f*sinf(yaw);target[2]+=6.4f*cosf(yaw);memcpy(player.view.alias_f0,target,16);memcpy(player.view.bytes+0x630,target,12);
 late_put(player.view.bytes+0x548,0x00330064);late_put(player.view.bytes+0x574,2);late_put(player.view.bytes+0x15f4,32);
 gh_scene_nearcheck nav={0};gh_scene_at_manager at={0};gh_bundle_entry pfd;
 int pf=gh_bundle_find(&bundle,"PFD",0,&pfd);int nb=gh_scene_nearcheck_bind_0031c1d0(&nav,pf?NULL:&pfd);int ab=gh_scene_at_initialize_units_002c0f90(&at,&bundle,heap,(uint16_t)room_id,1);fprintf(stderr,"Room deps PFD%d nav%d AT%d pc%X\n",pf,nb,ab,at.frontier);C(!nb&&!ab);
 gh_game_pl_camera pl={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&pl,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=pl.identity;
 memcpy(pl.fields+0x200,actor->view.alias_f0,12);memcpy(pl.fields+0x210,target,12);gh_object_opacity_environment opacity={init,&pl,&player.view,1};
 gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 C(!gh_cloth_templates_from_elf(&templates,elf,elf_bytes)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&!gh_cloth_runtime_from_elf(&globals,elf,elf_bytes)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&!gh_player_shared_vector_from_elf(&pivot,elf,elf_bytes));
 const gh_cloth_step_bindings cloth={.templates=&templates,.globals=&globals,.random=&init->random,.actors=&actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 unsigned returned=0,boundary=0,cue_accounted=0;
 for(unsigned frame=0;frame<200;frame++){
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&at,&bundle)&&!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_room_state(&move,&room)&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL));
  late_put((uint8_t*)&work+0x210,frame+1);
  if(pressure&&frame+1==end)late_put(p+0x16d0,late_word(p+0x16d0)|0x01000000u);
  if(!frame){native_enemy.hitareas.created[0]=0;late_put(p+0x16f8,2);}
  gh_actor_motion_status moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);
  if(!frame){
   C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x1fd610&&move.substate67_stage==7&&late_word(p+0x16f8)==2);
   const gh_game_mt paused=init->random;const uint32_t cursor=late_word(p+0x430);native_enemy.hitareas.created[0]=1;init->active_camera=NULL;
   for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&move.substate67_stage==8&&late_word(p+0x16f8)==1&&late_word(p+0x430)==cursor&&!memcmp(&paused,&init->random,sizeof(paused)));
   init->active_camera=pl.identity;moved=gh_enemy202_move_00208be0(&move,&native_enemy,&player.view,elf,elf_bytes);C(!moved&&late_word(p+0x16f8)==1&&late_word(p+0x430)==cursor&&!memcmp(&paused,&init->random,sizeof(paused)));
  }

  if(moved||!frame||p[0x2f5]!=0x6b)fprintf(stderr,"R801 trueMove f%u e%u pc%X stage%u tail%u ai%X raw%X sample%g\n",frame,moved,move.frontier,move.stage,move.substate67_stage,move.pending_ai_pc,late_word(p+0x2f4),native_enemy.motion.motion.sequence_time);
  if(row==0x3d5c&&frame==2&&!cue_accounted){C(!gh_game_mt_next_0030f348(&expected,&draw));cue_accounted=1;}
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  if(moved){boundary=move.frontier;break;}
  C(move.original_returned);returned++;
  C(!gh_se_voice_update(r801_audio.voices));
 }
 fprintf(stderr,"R801 trueMove row%X seed%u mirror%u pressure%u returned%u boundary%X\n",row,seed,mirror,pressure,returned,boundary);
 if(!pressure)C(returned==end&&boundary==0x249960&&late_word(p+0x2f4)==0xa100u&&r801_record_count==1);
 else C(late_word(p+0x2f4)==0xa500u&&boundary==0x209fe4&&returned+1==end);

 r801_audio_close();native_enemy.entry.b.banks=NULL;
 init->active_camera=prior;C(!gh_scene_at_units_release(&at));gh_scene_nearcheck_release(&nav);
 /* Whole native host cancellation uses the production shutdown barrier.
  * InitialC2 ESP14 model-provider/drain is an independent effects frontier,
  * not claimed as an original successful FX teardown by this Move test. */
 C(!gh_effect_create_begin_native_shutdown(effects));

 C(!gh_enemy_actor_shutdown_native(&native_enemy)&&!gh_game_title_player_release(&player));
 C(!gh_scene_actors_reset_0012e800(&actors)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs)&&!gh_game_cockpit_destroy(cockpit));
 gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 fprintf(stderr,"PASS R%X nativeEntry-to-EM6A chooser returned%u boundary%X heap0\n",room_id,returned,boundary);
}
int main(int argc,char **argv){(void)r801_audio_sound;(void)r801_audio_finish;C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t bytes=(size_t)gh_disc_boot_elf_size(d);uint8_t *elf=malloc(bytes);C(elf&&!gh_disc_read_boot_elf(d,0,elf,bytes));for(unsigned seed=0;seed<2;seed++)for(unsigned mirror=0;mirror<2;mirror++)check(d,elf,bytes,0x801,0x26a,seed,mirror,0);check(d,elf,bytes,0x801,0x26a,0,0,1);free(elf);gh_disc_close(d);return 0;}
