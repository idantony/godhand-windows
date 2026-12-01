#include "enemy_se_banks.h"
#include "game_enemy_ems.h"
#include "game_enemy_retire.h"
#include "game_enemy_other_move.h"
#include "game_effect_release.h"
#include "game_room_death_dispatch.h"
#include "game_enemy_route_graph.h"
#include "game_enemy_request.h"
#include "game_enemy_move.h"
#include <math.h>
#include "game_camera_envelope.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint64_t hash(const uint8_t*p,size_t n){uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++)h=(h^p[i])*UINT64_C(1099511628211);return h;}
static uint32_t word(const uint8_t *p)
{
 uint32_t result;memcpy(&result,p,4);return result;
}
static void put(uint8_t *p,uint32_t n){memcpy(p,&n,4);}

static gh_actor_motion_status release_weapon_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 unsigned slot;return gh_game_effect_release_00306200(context,actor,kind,mode,frontier,&slot)?
    GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
int main(int argc,char**argv){C(argc==2);gh_disc*disc;C(!gh_disc_open(argv[1],&disc));size_t roomBytes,emBytes,coreBytes;uint8_t*roomData=load(disc,"st2/r200.dat",&roomBytes),*emData=load(disc,"em/em01.dat",&emBytes),*coreData=load(disc,"etc/core_usa.bin",&coreBytes);size_t elfBytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elfBytes);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elfBytes));uint64_t roomHash=hash(roomData,roomBytes),emHash=hash(emData,emBytes),coreHash=hash(coreData,coreBytes);gh_bundle roomBundle,coreBundle;C(!gh_bundle_open(roomData,roomBytes,&roomBundle)&&!gh_bundle_open(coreData,coreBytes,&coreBundle));gh_bundle_entry idd,ems;C(!gh_id_find_language_data(&coreBundle,&idd)&&!gh_bundle_find(&roomBundle,"EMS",0,&ems));
 gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&roomBundle,heap));gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(init,&frontier));gh_boot_work work={0};work.room=0x200;work.phase569=2;uint32_t seDisabled=0x20000000;memcpy((uint8_t*)&work+0x5e4,&seDisabled,4);uint8_t saveBytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={saveBytes,sizeof(saveBytes)};C(!gh_core_save_system_init(save));uint8_t state=0;float rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));rate=1;
 gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));gh_game_cockpit*cockpit;C(!gh_game_cockpit_create(runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elfBytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elfBytes));gh_camera_envelope camera={0};C(!gh_game_camera_envelope_from_elf(&camera,elf,elfBytes,&frontier));gh_enemy_node_names names={0};C(!gh_enemy_node_names_from_elf(&names,elf,elfBytes));
 gh_game_world_light light={0};C(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&roomBundle,heap));
 gh_collision_scroll_mutation scroll={0};
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&roomBundle));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots globalSlots={0},roomSlots={0};gh_game_objects *global,*objects;C(!gh_game_objects_create(&globalSlots,0,&global)&&!gh_game_objects_create(&roomSlots,1,&objects)&&!gh_stage_slots_reset(&globalSlots,heap)&&!gh_stage_slots_reset(&roomSlots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x201,emData,emBytes,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x201,emData,emBytes));
 gh_game_prepare prepare={0};uint8_t gameState=0;C(!gh_game_prepare_002a5d40(&prepare,save,0x200,&gameState));gh_room_state room;C(!gh_room_state_select_002bebc8(&prepare,0x200,0,&room));gh_em_scene_placements em={0};int loaded;C(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 uint8_t scenario=0,serial=255;gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE},.cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&rate,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll};
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elfBytes;
 size_t weapon_bytes;uint8_t *weapon_data=load(disc,"om/om68.dat",&weapon_bytes);
 C(!gh_game_objects_add_pinned_001fece0(objects,0x368,weapon_data,weapon_bytes,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,0x368,weapon_data,weapon_bytes));
 /* A completed original preload prefix before its all-deferred scan is the
  * isolated provider input. Two unchanged deferred records isolate row11 and0B. */
 uint8_t weapon_page[12+2*24];memcpy(weapon_page,room.active,12);
 memcpy(weapon_page+12,room.active+12+17*24,24);
 memcpy(weapon_page+12+24,room.active+12+11*24,24);weapon_page[8]=2;
 gh_room_state weapon_room=room;weapon_room.active=weapon_page;weapon_room.size=sizeof(weapon_page);
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.page=weapon_room.active};
 gh_enemy_ems_bindings ems_bindings={.actor=b};gh_enemy_ems *owner=NULL;int detail;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&weapon_room,&ems_bindings,&frontier,&detail)&&owner&&prefix.stage==9);
 gh_enemy_ems_set_call call={0};gh_game_title_player *parent=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&call,0x11,&parent,&frontier)&&parent);
 uint32_t parent_handle;C(!gh_enemy_ems_handle_for_actor(owner,parent,&parent_handle));
 gh_enemy_ems_live parent_live;C(!gh_enemy_ems_live_at(owner,parent_handle,&parent_live)&&parent_live.enemy202);
 gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime(&parent_live.enemy202->timers);
 C(held&&held->weapon->kind==0x368&&held->attach_stage==5&&held->model.ready&&
    held->model.script.mesh_count==2&&held->hit_owned==3&&word(held->weapon->object.view.bytes+0x668)==150);
 uint8_t *weapon=held->weapon->object.view.bytes;
 C(word(weapon+0x604)==16&&word(weapon+0x2f4)==0x100&&
    !memcmp(weapon+0x610,(const uint32_t[]){0x3e4ccccd,0xbcf5c28f,0x3e99999a},12)&&
    !memcmp(weapon+0x620,(const uint32_t[]){0,0x3eb2b8c2,0},12)&&
    parent_live.model->external_borrowers==1&&held->model.external_parent==parent_live.model);
 C(gh_actor_model_release(parent_live.model)==GH_ACTOR_MODEL_BUSY);
 gh_title_player_view copied_parent=parent->view;
 C(gh_enemy_weapon_attach_0026ab20(held,&copied_parent,parent_live.model,&actors,&scroll)==GH_ACTOR_MODEL_BUSY);
 gh_actor_model *foreign_model=malloc(sizeof(*foreign_model));C(foreign_model);
 *foreign_model=*parent_live.model;foreign_model->native_identity=foreign_model;
 C(gh_enemy_weapon_attach_0026ab20(held,&parent->view,foreign_model,&actors,&scroll)==GH_ACTOR_MODEL_BUSY);
 free(foreign_model);
 C(parent_live.model->external_borrowers==1);
 gh_game_mt after_ctor=init->random;gh_game_title_player *same=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&call,0x11,&same,&frontier)&&same==parent&&
    !memcmp(&after_ctor,&init->random,sizeof(after_ctor))&&parent_live.model->external_borrowers==1);
 size_t effects_bytes;uint8_t *effects_data=load(disc,"etc/core.dat",&effects_bytes);
 uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emitters&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,effects_data,effects_bytes,&roomBundle));
 gh_effect_release_bindings effect_bindings={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060};
 work.canonical_rate574=1;
 gh_enemy_other_move move={0};C(!gh_enemy363_move_001c9860(&move,held,release_weapon_effect,&effect_bindings)&&
    move.original_returned&&weapon[0x2f6]==1);
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;int unused_transport;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
    !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
    !gh_se_voice_create(registry,(gh_audio_output *)&unused_transport,&mix,&voices));
 uint32_t weapon_handle=held->weapon->handle;
 C(!gh_enemy_ems_mark_held_weapon_00312708(owner,parent_handle,voices,&frontier)&&
    !gh_enemy_ems_held_weapon(owner,parent_handle,0)&&!held->model.external_owner&&
    !parent_live.model->external_borrowers&&(word(weapon+0x250)&0x80000002u)==0x80000002u);
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));
 gh_scene_meshes meshes={.pools=&pools};gh_room_death_dispatch death={0};
 gh_room_death_bindings death_bindings={.scroll_meshes=&meshes,.hitarea=init,.pairs=&pairs,.dynamic=&dynamic,
    .effects=effects,.voices=voices,.enemies=owner,.enemy={.effects=effects,.dynamic=&dynamic,.voices=voices,
        .release_effect=release_weapon_effect,.effect_context=&effect_bindings}};
 const gh_room_vector *all;C(!gh_room_registry_view(&pools,0x754c30,&all)&&all->count==2);
 /* Bounded physical suffix: keep the living parent before this cursor. Three
  * real30F8B0 visits age then destroy the weapon; no invented completion flags. */
 for(unsigned visit=0;visit<3;visit++){
    death.scan.cursor=1;C(!gh_room_death_dispatch_0030f8b0(&death,&death_bindings));
    if(visit<2)C((word(weapon+0x250)&0xe0000000u)==(visit?0xe0000000u:0xc0000000u));
 }
 gh_enemy_ems_live gone;C(!gh_enemy_ems_live_at(owner,weapon_handle,&gone)&&!gone.actor&&all->count==1);
 death.scan.cursor=1;C(!gh_room_death_dispatch_0030f8b0(&death,&death_bindings));
 /* Exercise real290770 unlink before physical mode3 for both corrected
  * aliases. The ordinary creation auth is expected to fail after unlink;
  * only the retained EMS/model/resource owner may admit destruction. */
 for(unsigned alias=0;alias<2;alias++){
    gh_game_title_player *retiring_parent=parent;
    if(alias){
        gh_enemy_ems_set_call opening={0};retiring_parent=NULL;
        C(!gh_enemy_ems_set_002952d0(owner,&opening,0x0b,&retiring_parent,&frontier)&&retiring_parent);
    }
    uint32_t retiring_handle;C(!gh_enemy_ems_handle_for_actor(owner,retiring_parent,&retiring_handle));
    gh_enemy_ems_live live;C(!gh_enemy_ems_live_at(owner,retiring_handle,&live)&&live.enemy202);
    uint32_t alias_dependency=word(retiring_parent->view.bytes+0x564);
    C(alias_dependency==(alias?0x228u:0x229u));
    gh_enemy_manager_remove remove={.r200_intermediate=1};int removed;
    C(!gh_enemy_ems_remove_00290770(owner,&remove,retiring_handle,voices,&removed,&frontier)&&removed&&
        !live.enemy202->entry.published&&!init->enemy_top&&
        !gh_enemy_entry_model_is_r200(live.model));
    C(!gh_enemy_ems_remove_00290770(owner,&remove,retiring_handle,voices,&removed,&frontier)&&removed);
    for(unsigned visit=0;visit<3;visit++){
        death.scan.cursor=0;
        if(visit==2){
            /* A wrong retained resource companion must fail before common
             * teardown, then resume the same original invocation after repair. */
            const uint8_t *correct=live.enemy202->entry.initialize.model.resource;
            live.enemy202->entry.initialize.model.resource=weapon_data;
            gh_room_pool_status rejected=gh_room_death_dispatch_0030f8b0(&death,&death_bindings);
            fprintf(stderr,"alias%04X visit%u wrong-resource status%d frontier%08X outer%u destructor%u retiring%X flags%08X cursor%u\n",
                alias_dependency,visit,rejected,death.frontier,death.enemy.stage,death.enemy.destructor.stage,
                death.retiring_kind,word(retiring_parent->view.bytes+0x250),death.scan.cursor);
            C(rejected==GH_POOL_UNSUPPORTED&&death.frontier==0x202098&&death.enemy.destructor.stage==2);
            live.enemy202->entry.initialize.model.resource=correct;
        }
        C(!gh_room_death_dispatch_0030f8b0(&death,&death_bindings));
    }
    C(!gh_enemy_ems_live_at(owner,retiring_handle,&gone)&&!gone.actor&&all->count==0);
    printf("PASS original R200 runtime%04X real mark/manager-unlink/three-visit mode3 and wrong-resource retry\n",alias_dependency);
 }
 gh_actor_motion_status cleanup_status=gh_enemy_ems_release_native(&owner,&frontier);
 fprintf(stderr,"368 cleanup status%d frontier%08X owner%d manager%d solids%u pairlive%d\n",
    cleanup_status,frontier,owner!=NULL,init->enemy_top!=NULL,(unsigned)solids.unit_count,
    gh_collision_pair_shapes_have_live(&pairs));
 C(!cleanup_status&&!owner&&!init->enemy_top&&gh_collision_solid_units_empty(&solids));
 /* Original destruction keeps phase5 pair rows until2BA250 visits them;
  * retired native owners must not erase the original deferred queue. */
 unsigned pending_pairs=0;
 for(unsigned i=0;i<pairs.count;i++){
    uint32_t pending=word((uint8_t *)pairs.records.pointer+(size_t)i*GH_COLLISION_RECORD_BYTES);
    if(pending&0x603u){C(pending&0x200u);pending_pairs++;}
 }
 C(pending_pairs>2&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&
    !gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pair_shapes_have_live(&pairs));
 C(!gh_scene_dynamic_release(&dynamic));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 free(effects);free(emitters);free(esp);free(effects_data);
 puts("PASS actual R200 SetEm11 OM0368 real Init/attach/Move, parent borrow, original mark and3visit weapon destruction without fabricated age flags");

 const unsigned indices[]={11,17,21};
 for(unsigned branch=0;branch<3;branch++){
  uint8_t *row=room.active+12+indices[branch]*24;
  put(row+8,word(row+8)&0x7fffffffu); /* Original SetEm activation bit only. */
  gh_enemy_request request;int spawn;int16_t savedHP;
  C(!gh_enemy_request_from_room_00294ca0(&room,indices[branch],GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&savedHP,&frontier)&&spawn&&!savedHP);
  C(request.object_kind==0x201&&(request.dependency_flags&1)&&request.appearance==0);
  gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));C(enemy);gh_game_title_player *object=NULL;
  C(!fesetround(FE_TOWARDZERO));
  gh_actor_motion_status result=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&object);
  printf("R200 alias stamp%02X authored%04X runtime%04X status%d frontier%08X stage%u HP%u\n",
      request.entry_number,request.dependency_kind,word(enemy->entry.object.view.bytes+0x564),result,enemy->frontier,enemy->stage,enemy->hp.hp);
  uint8_t *p=enemy->entry.object.view.bytes;
  C(word(p+0x564)==request.dependency_kind+0x27&&word(p+0x110)==0x3f99999a);
  C(enemy->hp.hp>96&&p[0x17c1]==1);
  C(enemy->motion.motion_offset==word(emData+(request.dependency_kind==0x202?0x648:0x98)));
  {
   C(!result&&object==&enemy->entry.object&&enemy->stage==13&&enemy->final.complete);
   C(word(p+0x560)==0x3c3||word(p+0x560)==0x9c1);
   gh_game_mt after=init->random;
   C(!gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&object)&&!memcmp(&after,&init->random,sizeof(after)));
  }
  C(!gh_enemy_actor_shutdown_native(enemy)&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));free(enemy);
 }
 C(!fesetround(FE_TONEAREST));
 C(!gh_collision_scroll_mutation_release(&scroll));free(weapon_data);
 gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));C(roomHash==hash(roomData,roomBytes)&&emHash==hash(emData,emBytes)&&coreHash==hash(coreData,coreBytes));free(init);free(elf);free(coreData);free(emData);free(roomData);gh_disc_close(disc);puts("PASS actual R200 EMS/EM01 alias ctor consumers: 227/228/229 complete/idempotent with original0368 weapon; scale/motion/HP/source-immutable/scopedcleanup");return 0;}
