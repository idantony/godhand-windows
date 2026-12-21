#include "../../src/platform/game_services.c"
#include "game_camera_envelope.h"
#include "game_scene_dynamic.h"
#include "disc.h"
#define C(x) do{if(!(x)){fprintf(stderr,"REENTRY line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static uint64_t hash(const void*v,size_t n){const uint8_t*p=v;uint64_t h=UINT64_C(14695981039346656037);while(n--)h=(h^*p++)*UINT64_C(1099511628211);return h;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static gh_actor_motion_status reentry_release_effect(void*context,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*pc){unsigned slot;return gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot)?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}
static void check_reentry(gh_disc*disc,const uint8_t*elf,size_t elf_bytes)
{
 gh_game_services*s=calloc(1,sizeof(*s));C(s);
 size_t rn,en,xn,cn,ln;uint8_t *rd=load(disc,"st3/r302.dat",&rn),*em=load(disc,"em/em52.dat",&en),
  *aux=load(disc,"em/em20.dat",&xn),*core=load(disc,"etc/core.dat",&cn),*language_data=load(disc,"etc/core_usa.bin",&ln);
 const uint64_t rh=hash(rd,rn),eh=hash(em,en);gh_bundle room_bundle;gh_bundle_entry ems;
 C(!gh_bundle_open(rd,rn,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&word(ems.bytes+4)==3);
 gh_heap *heap;C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&s->pools,&room_bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 gh_boot_work work={.room=0x302,.phase569=2,.canonical_rate574=1};put((uint8_t*)&work+0x5e4,0x20000000);
 uint8_t saved[GH_CORE_SAVE_BYTES],serial=0,stop=0,state=0;gh_core_save_view save={saved,sizeof(saved)};float rate=1;
 C(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&state,&rate,save));work.canonical_rate574=1;
 gh_game_prepare prepare={0};s->em_placements.stop_flag=&stop;int loaded;
 C(!gh_game_prepare_002a5d40(&prepare,save,0x302,&state)&&!gh_room_state_select_002bebc8(&prepare,0x302,0,&s->room_state)&&
   !gh_em_scene_load_native_00294b98(&s->em_placements,&s->room_state,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,0x252,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x252,em,en)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x220,aux,xn,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x220,aux,xn));
 gh_object_sound_load sounds={0};C(!gh_game_object_sounds_001feaa0(&sounds,objects,0x252,0x252,0,&work,NULL,NULL,&pc)&&
   sounds.count==1&&sounds.requests[0]==0x252);
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room_bundle));
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_motion_ik_globals ik={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};
 C(!gh_scene_actors_0012e670(&actors,&room_bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&
   !gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes)&&
   !gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_bundle language;gh_bundle_entry idd;gh_id_state *id=calloc(1,sizeof(*id));gh_id_runtime *runtime;gh_game_cockpit *cockpit;
 C(id&&!gh_bundle_open(language_data,ln,&language)&&!gh_id_find_language_data(&language,&idd)&&!gh_id_system_init_002acc70(id,&idd)&&
   !gh_id_runtime_create(id,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST)&&
   !gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 uint32_t fog=0;gh_collision_scroll_mutation scroll={0};
 gh_enemy_actor_bindings b={.entry={.init=init,.pools=&s->pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=s->scenario_scalar+0x14,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes},.cockpit=cockpit,.ik=&ik,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,
  .node_names=&names,.weapon_scroll=&scroll,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};

 gh_game_assets assets={.work=&work,.heap=heap};s->b.work=&work;s->b.init=init;s->b.assets=&assets;s->b.save=save;s->b.boot_elf=elf;s->b.boot_elf_bytes=elf_bytes;s->b.factory_serial=&serial;
 s->room_objects=objects;s->objects=global;s->cockpit=cockpit;s->enemy_bindings=(gh_enemy_ems_bindings){.actor=b};
 s->em_resource_bindings=(gh_em_resource_bindings){.em=&s->em_placements,.room=&s->room_state,.room_objects=objects,.work=&work,.scenario14=s->scenario_scalar+0x14};
 gh_scene_placement_status preload=gh_em_resources_00294ca0(&s->em_resources,&s->em_resource_bindings);
 C(preload==GH_PLACE_UNSUPPORTED&&s->em_resources.frontier==0x2905d0&&s->em_resources.stage==5&&s->em_resources.prefix_complete);
 const gh_em_resource_prefix partial=s->em_resources;
 C(!gh_game_services_release_enemies_002908c0(s,&pc)&&!memcmp(&partial,&s->em_resources,sizeof(partial)));
 int detail=0;gh_game_services_status spawned=gh_game_services_enemy_set_all_00294ca0(s,&pc,&detail);
 if(spawned)fprintf(stderr,"spawn%d pc%X detail%d stage%u cursor%u\n",spawned,pc,detail,s->em_resources.stage,s->em_resources.spawn_cursor);
 C(!spawned&&s->enemies&&s->em_resources.stage==9&&s->em_resources.spawn_cursor==3&&init->enemy_top);
 gh_audio_registry*registry=NULL;gh_se_voice_engine*voices=NULL;gh_se_mix mix;gh_audio_output*output=NULL;int32_t native_error;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&!gh_audio_output_create(&output,&native_error)&&!gh_audio_output_set_gain(output,0)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,output,&mix,&voices));s->b.voices=voices;
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));gh_scene_meshes empty_meshes={.pools=&s->pools,.heap=heap};
 const gh_effect_release_bindings storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects};
 gh_room_death_bindings retirement={.scroll_meshes=&empty_meshes,.hitarea=init,.pairs=&pairs,.dynamic=&dynamic,.effects=effects,.voices=voices,.enemies=s->enemies,
  .enemy={.effects=effects,.dynamic=&dynamic,.release_effect=reentry_release_effect,.effect_context=(void*)&storage,.voices=voices}};
 uint8_t deferred[48];memcpy(deferred,s->room_state.active+12+24,sizeof(deferred));
 for(unsigned cycle=0;cycle<3;cycle++){
  gh_game_title_player*actor=NULL;C(!gh_enemy_manager_get_00290868(init,0,&actor)&&actor);
  const unsigned hp=(unsigned)(word(actor->view.bytes+0x548)>>16);C(hp>1);
  uint32_t old_handle;C(!gh_enemy_ems_handle_for_actor(s->enemies,actor,&old_handle)&&old_handle);
  const gh_game_mt random=init->random;const size_t used=gh_heap_used(heap);const uint8_t serial_before=serial;
  C(!gh_game_services_enemy_set_all_00294ca0(s,&pc,&detail)&&serial==serial_before&&used==gh_heap_used(heap)&&!memcmp(&random,&init->random,sizeof(random)));
  C(!gh_game_services_release_enemies_002908c0(s,&pc)&&!pc&&!init->enemy_top&&!init->enemy_last&&!s->em_resources.stage&&!s->room_state.active[12+0x14]&&(s->room_state.active[12+0x16]+256u*s->room_state.active[12+0x17])==hp);
  const gh_em_resource_prefix cleared=s->em_resources;C(!gh_game_services_release_enemies_002908c0(s,&pc)&&!memcmp(&cleared,&s->em_resources,sizeof(cleared)));
  gh_room_death_dispatch death={0};const gh_room_vector*primary;unsigned visits=0;
  for(;visits<8;visits++){
   gh_room_pool_status retired=gh_room_death_dispatch_0030f8b0(&death,&retirement);
   if(retired)fprintf(stderr,"cycle%u retire%d pc%X handle%u kind%u\n",cycle,retired,death.frontier,death.blocked_handle,death.retiring_kind);
   C(!retired&&!gh_room_registry_view(&s->pools,0x754c30,&primary));if(!primary->count)break;
  }
  C(!gh_collision_pairs_sweep_002ba250(&pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(&pairs,&pc)&&!gh_collision_pair_shapes_have_live(&pairs));
  C(visits<8&&gh_room_object_lookup(&s->pools,old_handle,GH_ROOM_OBJECT_ENEMY,NULL,NULL)!=GH_POOL_OK&&!init->enemy_top);
  /* Saved-dead input is deliberately a page fixture, not a simulated kill.
   * QA12322 separately witnesses the actual 2112HP battle/death path. */
  if(cycle==2)s->room_state.active[12+0x14]=1;
  spawned=gh_game_services_enemy_set_all_00294ca0(s,&pc,&detail);
  if(spawned)fprintf(stderr,"cycle%u rebuild%d pc%X detail%d stage%u cursor%u\n",cycle,spawned,pc,detail,s->em_resources.stage,s->em_resources.spawn_cursor);
  C(!spawned&&!pc&&s->em_resources.stage==9&&s->em_resources.spawn_cursor==3&&!memcmp(deferred,s->room_state.active+12+24,sizeof(deferred)));
  gh_game_title_player*rebuilt=NULL;C(!gh_enemy_manager_get_00290868(init,0,&rebuilt));
  if(cycle<2){
   uint32_t new_handle;C(rebuilt&&!gh_enemy_ems_handle_for_actor(s->enemies,rebuilt,&new_handle)&&new_handle!=old_handle&&(word(rebuilt->view.bytes+0x548)>>16)==hp);
   int dead=1;C(!room_enemy_stamp_dead(s,0,&dead,&pc)&&!dead);
   gh_game_title_player*other=NULL;C(!gh_enemy_manager_get_00290868(init,1,&other)&&!other&&!gh_enemy_manager_get_00290868(init,2,&other)&&!other);
   fprintf(stderr,"PASS R302 original event-clear/removal/native aging+mode3/294CA0 reentry cycle%u HP%u handle%u->%u,dead0/deferredpreserved\n",cycle,hp,old_handle,new_handle);
  }else C(!rebuilt&&!init->enemy_top);
 }
 gh_actor_motion_status released=gh_enemy_ems_release_native(&s->enemies,&pc);C(!released&&!s->enemies&&!gh_collision_pair_shapes_have_live(&pairs)&&gh_collision_solid_units_empty(&solids));
 gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);C(!gh_scene_dynamic_release(&dynamic));gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_actors_reset_0012e800(&actors)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 C(!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(runtime));free(id);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&s->pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap)&&rh==hash(rd,rn)&&eh==hash(em,en));
 free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(aux);free(core);free(language_data);free(s);
 puts("PASS incompletepass retained/completedpass rearmed/cache idempotent/real2EM52 reentries/saveddead+deferred no resurrection/native cleanup heap0");
}
int main(int argc,char**argv){C(argc==2);gh_disc*disc;C(!gh_disc_open(argv[1],&disc));size_t n=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,n));check_reentry(disc,elf,n);free(elf);gh_disc_close(disc);return 0;}
