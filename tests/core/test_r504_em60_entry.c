#include "game_enemy_actor.h"
#include "game_enemy_request.h"
#include "game_enemy_row2.h"
#include "game_effect_em6a.h"
#include "game_camera_envelope.h"
#include "game_room_death_dispatch.h"
#include "se_voice.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"EM60 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t late_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static void late_put(void *p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static gh_actor_motion_status release_effect(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc){unsigned slot;return gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot)?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 const unsigned room_id=0x504,kind=0x260;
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
 C(!gh_enemy_request_from_room_00294ca0(&room,1,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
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

 size_t aux_n;uint8_t *aux=load(disc,"em/em20.dat",&aux_n);C(!gh_game_objects_add_pinned_001fece0(objects,0x220,aux,aux_n,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x220,aux,aux_n));
 size_t aux23_n;uint8_t *aux23=load(disc,"em/em23.dat",&aux23_n);C(!gh_game_objects_add_pinned_001fece0(objects,0x223,aux23,aux23_n,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x223,aux23,aux23_n));
 gh_frame_random frame_random={0};C(!gh_frame_seed_0031ceb8(&frame_random,&init->random,GH_FRAME_CHOP_REFERENCE));
 gh_enemy_ems_bindings eb={.actor=bindings};gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario,.frame_random=&frame_random,.save=save,.elf=elf,.elf_bytes=elf_bytes};
 gh_em_resource_prefix prefix={0};gh_enemy_ems *owner=NULL;int detail=0;C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete);
 gh_scene_placement_status placed=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);if(placed)fprintf(stderr,"EM50 first status%u pc%X detail%d\n",placed,pc,detail);C(!placed&&owner&&prefix.stage==9);
 gh_game_title_player *em50=NULL;C(!gh_enemy_manager_get_00290868(init,1,&em50)&&em50);uint32_t handle50;C(!gh_enemy_ems_handle_for_actor(owner,em50,&handle50));
 gh_audio_registry *audio;gh_audio_output *output;gh_se_voice_engine *voices;gh_se_mix mix;int32_t native;
 C(!gh_audio_registry_create(&audio)&&!gh_audio_startup_load(audio,disc)&&!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(audio,output,&mix,&voices));
 gh_enemy_manager_remove removal={0};int removed=0;C(!gh_enemy_ems_remove_00290770(owner,&removal,handle50,voices,&removed,&pc)&&removed&&!init->enemy_top);
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));gh_scene_meshes empty_meshes={.pools=&pools,.heap=heap};
 gh_effect_release_bindings storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects};gh_room_death_bindings retirement={.scroll_meshes=&empty_meshes,.hitarea=init,.pairs=&pairs,.dynamic=&dynamic,.effects=effects,.voices=voices,.enemies=owner,.enemy={.effects=effects,.dynamic=&dynamic,.release_effect=release_effect,.effect_context=&storage,.voices=voices}};
 gh_room_death_dispatch death={0};const gh_room_vector *primary;unsigned visits=0;
 for(;visits<8;visits++){gh_room_pool_status s=gh_room_death_dispatch_0030f8b0(&death,&retirement);if(s)fprintf(stderr,"EM50 retire%d pc%X\n",s,death.frontier);C(!s&&!gh_room_registry_view(&pools,0x754c30,&primary));if(!primary->count)break;}
 C(visits<8&&!gh_collision_pairs_sweep_002ba250(&pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(&pairs,&pc));
 gh_enemy_ems_set_call spawn0={0};gh_game_title_player *original=NULL;
 gh_scene_placement_status status=gh_enemy_ems_set_002952d0(owner,&spawn0,0,&original,&pc);if(status)fprintf(stderr,"EM60 set status%u pc%X\n",status,pc);C(!status&&original);
 uint32_t handle;C(!gh_enemy_ems_handle_for_actor(owner,original,&handle));gh_enemy_ems_live live;C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);gh_enemy_actor *actor=live.enemy202;
 gh_enemy_entry *entry=&actor->entry;gh_actor_model *model=&entry->initialize.model.model;const uint8_t *raw=entry->object.view.bytes;request=entry->request;
 fprintf(stderr,"EM60 actual SetEm flags%X HP%u parts%u stage%u\n",request.flags,actor->hp.hp,model->part_count,actor->stage);
 C(actor->stage==13&&request.dependency_kind==0x260&&request.flags==0x40080000&&!request.appearance&&!request.entry_number&&entry->initialize.model.occurrence==0&&late_word(raw+0x118)==0x3f800000&&late_word(raw+0x2f4)==0x100&&actor->motion.motion.motion.offset==late_word(em+0x3038)&&actor->motion.motion.sequence_offset==late_word(em+0x303c));
 C(actor->hp.hp==2634&&late_word(raw+0x548)==0x0a4a0a4a&&raw[0x622]==1&&raw[0x17c1]==1);
 C((late_word(raw+0x16d0)&0x20000000u)&&!(late_word(raw+0x16d0)&0x200u));
 C(!actor->tail.springs_ready&&!actor->tail.spring_records.pointer&&raw[0x615]==1&&!memcmp(raw+0x17b8,(uint8_t[]){0,2,0,0,2,2},6));
 C(entry->initialize.effect_bank.bytes&&entry->initialize.second_effect_bank.bytes);unsigned banks=0;for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==0xa8||effects->resources[i].kind==0xb8){C(effects->resources[i].references==1);banks++;}C(banks==2);
 static const unsigned parts[]={1,2,19,23};static const uint32_t radii[]={0x3f19999a,0x3f19999a,0x3e99999a,0x3e99999a};
 for(unsigned i=0;i<4;i++){const uint8_t *node,*matrix;gh_collision_pair_shape shape;const gh_actor_part *part;C(!gh_hitarea_node_at(&actor->hitareas.units[0],i,&node,&shape)&&!gh_actor_model_part_at(model,parts[i],&part)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==part->bytes+0x80&&late_word(shape.record+0x1f0)==radii[i]&&late_word(shape.record+0x138)==(i<2?0x3e4ccccd:0));}
 const gh_game_mt done=init->random;const size_t negative_heap=gh_heap_used(heap);const uint8_t negative_serial=serial;
 for(unsigned bad=0;bad<7;bad++){
  gh_enemy_request wrong=request;if(!bad)wrong.flags=0;if(bad==1)wrong.dependency_kind=0x250;if(bad==2)wrong.entry_number=1;if(bad==3)wrong.appearance=1;if(bad==4)wrong.dependency_flags=1;if(bad==5)wrong.object_kind=0x264;if(bad==6)work.room=0x505;
  gh_enemy_entry denied={0};int present=0;C(gh_enemy_entry_002905d0(&denied,&b,&wrong,0,0,&present)==GH_ACTOR_MODEL_UNSUPPORTED&&!present&&!denied.published&&!denied.object.allocation.pointer&&gh_heap_used(heap)==negative_heap&&serial==negative_serial&&!memcmp(&done,&init->random,sizeof(done)));work.room=0x504;
 }
 for(unsigned frame=0;frame<10;frame++)C(!gh_enemy_spring_frame_002714e8(&actor->tail,NULL,NULL,NULL,&pc)&&!pc&&!memcmp(&done,&init->random,sizeof(done)));
 const uint64_t generation=entry->resource.source.generation;const uint32_t scale=late_word(raw+0x118);const uint32_t dependency=late_word(raw+0x564);
 for(unsigned bad=0;bad<3;bad++){
  if(!bad)late_put(entry->object.view.bytes+0x118,0x3f99999a);if(bad==1)late_put(entry->object.view.bytes+0x564,0x250);if(bad==2)entry->resource.source.generation++;
  gh_enemy_hitareas denied={0};C(gh_enemy_hitareas_initialize_00207018(&denied,&actor->behavior,&bindings.shapes)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x2073a4&&!denied.stage&&gh_heap_used(heap)==negative_heap&&!memcmp(&done,&init->random,sizeof(done)));
  entry->resource.source.generation=generation;late_put(entry->object.view.bytes+0x118,scale);late_put(entry->object.view.bytes+0x564,dependency);
 }
const size_t used=gh_heap_used(heap);gh_game_title_player *same=NULL;C(!gh_enemy_ems_set_002952d0(owner,&spawn0,0,&same,&pc)&&same==original&&used==gh_heap_used(heap)&&!memcmp(&done,&init->random,sizeof(done)));
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!gh_collision_pair_shapes_have_live(&pairs)&&gh_collision_solid_units_empty(&solids));gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(audio);
 C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&actors)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs)&&!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);free(aux);free(aux23);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 puts("PASS R504 actual EM50 retirement→SetEm stamp0 flags40080000/EM60 MD0 dualA8+B8/HP/body0.6+0.3/actual boss registration/7Entry+3body negatives/10noSPR frames/fullEntry idempotence/native cleanup heap0");
}
int main(int argc,char **argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check(d,elf,n);free(elf);gh_disc_close(d);return 0;}
