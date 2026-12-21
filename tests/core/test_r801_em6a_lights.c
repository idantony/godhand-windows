#include "game_enemy_actor.h"
#include "game_enemy_request.h"
#include "game_enemy_row2.h"
#include "game_effect_em6a.h"
#include "game_camera_envelope.h"
#include "game_world_light_step.h"
#include "game_actor_model_light.h"
#include "game_room_death_dispatch.h"
#include "se_voice.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"EM6A line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t late_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static void late_put(void *p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static gh_light_status light_actor(void *opaque,uint32_t handle,gh_title_player_view *out,uint32_t *pc)
{
 gh_enemy_entry *e=opaque;void *registered=NULL;
 if(handle!=e->handle||gh_room_object_lookup(e->b.pools,handle,GH_ROOM_OBJECT_ENEMY,e,&registered)||registered!=&e->object){*pc=0x2d74b8;return GH_LIGHT_UNSUPPORTED;}
 *out=e->object.view;return GH_LIGHT_OK;
}
static void check(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,unsigned capacity)
{
 const unsigned room_id=0x801,row=0,kind=0x26a,missing=0;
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
 C(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,kind,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,kind,em,en));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *id_runtime=NULL;gh_game_cockpit *cockpit=NULL;
 C(ids&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 uint32_t fog=0;gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes};
 size_t cn;uint8_t *core=load(disc,"etc/core.dat",&cn);gh_game_effects *effects=calloc(1,sizeof(*effects));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));b.effects=effects;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_effect_create_bindings fx={.storage={effects,esp,NULL,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.random=&init->random};
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};
 C(!gh_scene_actors_0012e670(&actors,&bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_collision_scroll_mutation scroll={0};
 gh_game_world_light *light=calloc(1,sizeof(*light));C(light&&!gh_game_world_light_construct_002d6d80(light));
 gh_enemy_actor_bindings bindings={.world_light=light,.entry=b,.cockpit=cockpit,.ik=&ik,.canonical_rate=&work.canonical_rate574,.spawn_effect=&fx,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.weapon_scroll=&scroll};
 gh_enemy_actor actor={0};gh_game_title_player *original=NULL;
 gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original);
 fprintf(stderr,"EM6A first status%u pc%X stage%u motion%u effect%u row%u complete%u\n",status,actor.frontier,actor.stage,actor.motion.stage,actor.spawn_effect.stage,actor.spawn_effect.row,actor.spawn_effect.complete);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&actor.frontier==0x306528&&actor.stage==3&&actor.motion.stage==2&&!original);
 gh_enemy_entry *entry=&actor.entry;gh_actor_model *model=&entry->initialize.model.model;
 C(entry->initialize.effect_bank.bytes==em+late_word(em+0x3d30)&&actor.spawn_effect.active&&!actor.spawn_effect.stage&&!actor.spawn_effect.complete&&gh_enemy26a_entry_effect_request(model,&actor.spawn_effect));
 unsigned refs=0;for(unsigned i=0;i<64;i++)if(effects->resources[i].kind==0xc2){refs=effects->resources[i].references;C(refs==1&&effects->resources[i].tbl1.bytes&&effects->emd_tables[0xc2].bytes);}C(refs==1);
 const gh_game_mt before=init->random;const size_t allocated=gh_heap_used(heap);
 C(gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original)==status&&actor.frontier==0x306528&&gh_heap_used(heap)==allocated&&!memcmp(&before,&init->random,sizeof(before)));
 gh_effect_create_call copied=actor.spawn_effect;copied.identity=&copied;C(!gh_enemy26a_entry_effect_request(model,&copied));
 for(unsigned bad=0;bad<8;bad++){
  uint32_t action=late_word(entry->object.view.bytes+0x2f4);uint64_t generation=entry->resource.source.generation;gh_effect_create_call *q=&actor.spawn_effect;
  if(bad==0)q->request.mode=0;if(bad==1)q->request.selector=0;if(bad==2)q->request.index=0xb;if(bad==3)entry->resource.source.generation++;if(bad==4)late_put(entry->object.view.bytes+0x2f4,0x100);if(bad==5)q->configuration_nested_scale=0x3f800000;if(bad==6)actor.stage=4;if(bad==7)q->configuration_part4_stun=1;
  C(!gh_enemy26a_entry_effect_request(model,q)&&!memcmp(&before,&init->random,sizeof(before)));
  q->request.mode=1;q->request.selector=-1;q->request.index=0xc;entry->resource.source.generation=generation;late_put(entry->object.view.bytes+0x2f4,action);q->configuration_nested_scale=0;q->configuration_part4_stun=0;actor.stage=3;
 }
 gh_effect_view est={0};C(!gh_effect_est_at_00306030(effects,0xc2,0xc,&est)&&est.bytes&&est.size==16+0x2f0);const uint32_t est_magic=late_word(est.bytes);
 if(missing==1)C(!gh_game_effects_release_26a_00305778(effects,entry->initialize.effect_bank));
 if(missing==2)late_put((void*)est.bytes,0);
 fx.storage.emitters=emit;
 if(!missing){
  gh_effect_create_bindings exact=fx;exact.model=model;
  uint8_t *row=(uint8_t*)est.bytes+16;const uint8_t byte=row[0x12e];row[0x12e]^=1;
  C(gh_game_effect_create_00306528(&actor.spawn_effect,&exact)==GH_EFFECT_UNSUPPORTED&&actor.spawn_effect.frontier==0x3066d0&&!actor.spawn_effect.stage&&!memcmp(&before,&init->random,sizeof(before)));row[0x12e]=byte;
 }
 status=gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original);
 fprintf(stderr,"EM6A resumed status%u pc%X stage%u motion%u effectstage%u row%u count%u complete%u ret%d\n",status,actor.frontier,actor.stage,actor.motion.stage,actor.spawn_effect.stage,actor.spawn_effect.row,actor.spawn_effect.count,actor.spawn_effect.complete,actor.spawn_effect.original_return);
 C(actor.spawn_effect.complete&&actor.stage==12&&actor.frontier==0x2d98c0);
 if(missing){
  C(!actor.spawn_effect.original_return&&!actor.spawn_effect.count&&!actor.spawn_effect.row&&!memcmp(&before,&init->random,sizeof(before)));
  if(missing==1)C(!gh_game_effects_register_26a_00305758(effects,entry->initialize.effect_bank));
  if(missing==2)late_put((void*)est.bytes,est_magic);
 }else{
 C(actor.spawn_effect.original_return==1&&actor.spawn_effect.count==1&&actor.spawn_effect.row==1);
 gh_game_mt expected=before;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_effect_emitter_view view;C(!gh_effect_create_emitter_at(effects,actor.spawn_effect.slot,&view)&&view.initialized&&view.record.bytes==actor.spawn_effect.est.bytes+16&&view.actor==&entry->object.view&&late_word(view.payload+0x18c)==0x000c00c2&&late_word(view.payload+0x110)==1&&late_word(view.payload+0x220)==draw);
 C(gh_enemy204_release_effect_bank_00305778(&entry->initialize)==GH_ACTOR_MODEL_BUSY&&entry->initialize.frontier==0x305778&&entry->initialize.effect_bank.bytes);
 }
 gh_game_mt all_expected=before;uint32_t raw;
 for(unsigned i=0;i<6;i++){C(!gh_game_mt_next_0030f348(&all_expected,&raw));if(i>=3)C(actor.timers.words[i-3]==raw);}
 C(!memcmp(&all_expected,&init->random,sizeof(all_expected)));
 C(late_word(entry->object.view.bytes+0x2f4)==0x6b00);
 C(actor.hitareas.stage==4&&actor.hitareas.body_cursor==4&&actor.hitareas.aux_cursor==5&&actor.final.stage==3&&!actor.final.complete&&(late_word(actor.hitareas.units[0].bytes)&1));
 static const unsigned bodyparts[]={16,16,9,14};static const uint32_t sizes[]={0x40333333,0x40333333,0x40400000,0x40400000};
 static const uint32_t positions[][3]={{0,0x3e4ccccd,0xbc23d70a},{0,0x3e4ccccd,0xbdf5c28f},{0,0x3dcccccd,0},{0,0x3dcccccd,0}};
 for(unsigned i=0;i<4;i++){
  const uint8_t *node;gh_collision_pair_shape shape;const gh_actor_part *part;const uint8_t *source;
  C(!gh_hitarea_node_at(&actor.hitareas.units[0],i,&node,&shape)&&!gh_actor_model_part_at(model,bodyparts[i],&part)&&!gh_collision_pair_shape_source_matrix(&shape,&source)&&source==part->bytes+0x80);
  C(late_word(shape.record+0x1f0)==sizes[i]&&!memcmp(shape.record+0x130,positions[i],12));

 }
 C(!(late_word(entry->object.view.bytes+0x2d0)&0x40000000u));
 const size_t settled=gh_heap_used(heap);const gh_game_mt pending=init->random;
 for(unsigned bad=0;bad<5;bad++){
  const uint32_t scale=late_word(entry->object.view.bytes+0x118),dependency=late_word(entry->object.view.bytes+0x564),flags=entry->request.flags;const uint64_t generation=entry->resource.source.generation;gh_actor_model *identity=model->native_identity;
  if(!bad)late_put(entry->object.view.bytes+0x118,0x41a00001);if(bad==1)late_put(entry->object.view.bytes+0x564,0x251);if(bad==2)entry->request.flags^=4;if(bad==3)entry->resource.source.generation++;if(bad==4)model->native_identity=NULL;
  gh_enemy_hitareas denied={0};C(gh_enemy_hitareas_initialize_00207018(&denied,&actor.behavior,&bindings.shapes)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x207914&&!denied.stage&&gh_heap_used(heap)==settled&&!memcmp(&pending,&init->random,sizeof(pending)));
  late_put(entry->object.view.bytes+0x118,scale);late_put(entry->object.view.bytes+0x564,dependency);entry->request.flags=flags;entry->resource.source.generation=generation;model->native_identity=identity;
 }

 C(gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original)==GH_ACTOR_MOTION_UNSUPPORTED&&actor.frontier==0x2d98c0&&gh_heap_used(heap)==settled&&!memcmp(&pending,&init->random,sizeof(pending)));

 /* The actual global exists before Entry but can pause for its real LI33 initialization. */
 C(!light->ready&&!late_word(light->scalar+0x78));
 C(!gh_game_world_light_initialize_with_heap_002d6f40(light,&bundle,heap)&&light->ready);
 C(late_word(light->scalar+0x15d70)==23&&late_word(light->scalar+0x15df0)==25);
 int foreign_owner=0;uint8_t foreign[0x70]={0};uint16_t one=1;memcpy(foreign,&one,2);memcpy(foreign+2,&one,2);
 for(unsigned v=0;v<3;v++)late_put(foreign+0x1c+v*0x10,0x3f800000);late_put(foreign+0x58,0x04040000);late_put(foreign+0x50,1);
 for(unsigned i=0;i<(capacity?capacity:1u);i++)C(!gh_game_world_light_insert_owned_002d90b0(light,foreign,&foreign_owner));
 const unsigned foreign_count=capacity?capacity:1u;const gh_game_mt before_light=init->random;
 C(!gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original)&&original==&entry->object&&actor.stage==13&&actor.final.complete);
 gh_game_mt after=before_light;uint32_t final_draw;C(!gh_game_mt_next_0030f348(&after,&final_draw)&&actor.final.final_random==final_draw&&!memcmp(&after,&init->random,sizeof(after)));
 const unsigned inserted=capacity>=256?0:capacity==255?1:3;C(late_word(light->scalar+0x78)==foreign_count+inserted);
 static const uint32_t flags[]={0x05040000,0x04140000,0x04040000};
 static const uint32_t positions_light[][3]={{0xc018f53c,0x3fd99a6b,0x3dccc250},{0xbf8004fb,0xc144cc23,0xc14e65a9},{0xc1a9990d,0xc0b9eb2b,0xc0dccb47}};
 static const uint32_t colors[][3]={{0x3da3d70a,0x3d8f5c29,0x3da3d70a},{0x3f19999a,0x3ca3d70a,0x3ca3d70a},{0,0x3f07ae14,0}};
 for(unsigned i=0;i<inserted;i++){
  const uint8_t *r=light->scalar+0x80+(foreign_count+i)*0x70;C(light->native_light_owners[foreign_count+i]==entry->object.view.bytes&&late_word(r)==(i?0x20001u:0x10001u)&&!late_word(r+4)&&!late_word(r+0x54)&&late_word(r+0x58)==flags[i]&&!memcmp(r+0x10,positions_light[i],12)&&!memcmp(r+0x30,colors[i],12)&&late_word(r+0x44)==(i?0x3dcccccdu:0x3f4ccccdu));
  if(i)C(late_word(r+0x5c)==0x001e5100&&late_word(r+0x60)==0x36673201);
 }
 const gh_game_mt complete_mt=init->random;const size_t complete_heap=gh_heap_used(heap);
 C(!gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original)&&!memcmp(&complete_mt,&init->random,sizeof(complete_mt))&&complete_heap==gh_heap_used(heap)&&late_word(light->scalar+0x78)==foreign_count+inserted);
 gh_game_world_light *other=calloc(1,sizeof(*other));C(other);bindings.world_light=other;
 C(gh_enemy_actor_enter_002905d0(&actor,&bindings,&request,0,0,&original)==GH_ACTOR_MOTION_BUSY&&complete_heap==gh_heap_used(heap));bindings.world_light=light;free(other);
 if(!capacity){
  gh_scene_at_manager at={0};gh_light_move_bindings lb={.scene_at=&at,.actor_view=light_actor,.context=entry,.world_random=&init->random};
  for(unsigned frame=0;frame<3;frame++)C(!gh_game_world_light_move_native_002d7560(light,&work,&pools,&lb,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  C(!memcmp(&complete_mt,&init->random,sizeof(complete_mt)));
  gh_game_pl_camera camera_model={0};gh_player_shared_vector pivot={0};C(!gh_game_camera_construct_pl_00139bc8(&camera_model,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_player_shared_vector_from_elf(&pivot,elf,elf_bytes));
  gh_actor_light_bindings lighting={.pivot_owner=&pivot,.camera=&camera_model};
  gh_actor_model_status lit=gh_actor_model_light_0014d828(model,light,&lighting,GH_STATIC_BINARY32_REFERENCE,&pc);if(lit)fprintf(stderr,"EM6A light render%u pc%X\n",lit,pc);C(!lit&&!pc);
  /* Dense record positions can change while the same model remains alive. */
  C(!gh_game_world_light_insert_owned_002d90b0(light,foreign,&foreign_owner)&&!gh_game_world_light_remove_owned_002d9158(light,1,&foreign_owner)&&late_word(light->scalar+0x78)==4&&light->native_light_owners[0]==entry->object.view.bytes);
 }
 light->ready=0;C(gh_enemy_actor_release_lights_native(&actor)==GH_ACTOR_MOTION_UNSUPPORTED&&actor.frontier==0x2d9158&&late_word(light->scalar+0x78)==foreign_count+inserted);light->ready=1;
 C(!gh_enemy_actor_release_lights_native(&actor)&&late_word(light->scalar+0x78)==foreign_count);
 for(unsigned i=0;i<foreign_count;i++)C(light->native_light_owners[i]==&foreign_owner&&!memcmp(light->scalar+0x80+i*0x70,foreign,0x64));
 C(!gh_enemy_actor_release_lights_native(&actor)&&late_word(light->scalar+0x78)==foreign_count);
 gh_effect_create_forget_on_owner_destroy(effects);C(!gh_enemy_actor_shutdown_native(&actor)&&!gh_collision_pair_shapes_have_live(&pairs)&&gh_collision_solid_units_empty(&solids)&&!gh_scene_actors_reset_0012e800(&actors)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs)&&!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(id_runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_world_light_release_presets(light));free(light);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 fprintf(stderr,"PASS R801 EM6A lights capacity%u full originalEntry returned, actual3records or originalfull false, one finalMT, wave/attachedlighting, foreign-preserving nativecleanup/retry heap0\n",capacity);
}
static gh_actor_motion_status release_effect(void *context,const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{unsigned slot;return gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot)?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}
static void check_native_mode3(gh_disc *disc,const uint8_t *elf,size_t elf_bytes)
{
 const unsigned room_id=0x801,row=0,kind=0x26a;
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
 C(!gh_enemy_request_from_room_00294ca0(&room,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&hp,&pc)&&spawn&&request.object_kind==kind&&gh_enemy_is_cem00_placement(&request,(uint16_t)room_id));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 C(!gh_game_objects_add_pinned_001fece0(objects,kind,em,en,&added)&&added&&!gh_game_objects_set_file_extent(objects,kind,em,en));
 gh_id_state *ids=calloc(1,sizeof(*ids));gh_id_runtime *id_runtime=NULL;gh_game_cockpit *cockpit=NULL;
 C(ids&&!gh_bundle_open(language,ln,&lang)&&!gh_id_find_language_data(&lang,&idd)&&!gh_id_system_init_002acc70(ids,&idd)&&!gh_id_runtime_create(ids,1,&id_runtime)&&!gh_id_runtime_set_path_policy(id_runtime,GH_ID_PATH_REFERENCE_NEAREST)&&!gh_game_cockpit_create(id_runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 uint32_t fog=0;gh_enemy_entry_bindings b={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes};
 size_t cn;uint8_t *core=load(disc,"etc/core.dat",&cn);gh_game_effects *effects=calloc(1,sizeof(*effects));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));b.effects=effects;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 gh_effect_create_bindings fx={.storage={effects,esp,NULL,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.random=&init->random};
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};
 C(!gh_scene_actors_0012e670(&actors,&bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_collision_scroll_mutation scroll={0};
 gh_game_world_light *light=calloc(1,sizeof(*light));C(light&&!gh_game_world_light_construct_002d6d80(light));
 gh_enemy_actor_bindings bindings={.world_light=light,.entry=b,.cockpit=cockpit,.ik=&ik,.canonical_rate=&work.canonical_rate574,.spawn_effect=&fx,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.weapon_scroll=&scroll};

 /* Isolate the newly added model lifetime hook with the separately verified
  * original invalid-EST return0 arm. Normal C2 birth/lighting stays tested
  * above; its future particles are not silently discarded here. */
 C(!gh_game_world_light_initialize_with_heap_002d6f40(light,&bundle,heap));fx.storage.emitters=emit;
 uint8_t *bank=em+late_word(em+0x3d30),*table=bank+late_word(bank+8),*est=table+late_word(table+0xc*4);
 const uint32_t magic=late_word(est);late_put(est,0);
 size_t aux_n;uint8_t *aux=load(disc,"em/em20.dat",&aux_n);C(!gh_game_objects_add_pinned_001fece0(objects,0x220,aux,aux_n,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x220,aux,aux_n));
 gh_enemy_ems_bindings eb={.actor=bindings};gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};
 gh_em_resource_prefix prefix={0};gh_enemy_ems *owner=NULL;int detail=0;gh_scene_placement_status pre=gh_em_resources_00294ca0(&prefix,&rb);fprintf(stderr,"EM6A preload%u pc%X stage%u prefix%u detail%d\n",pre,prefix.frontier,prefix.stage,prefix.prefix_complete,prefix.detail);C(pre==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete);
 const gh_game_mt before=init->random;gh_scene_placement_status spawnstatus=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 if(spawnstatus)fprintf(stderr,"EM6A EMS status%d pc%X detail%d\n",spawnstatus,pc,detail);
 C(!spawnstatus&&owner&&prefix.stage==9);late_put(est,magic);
 gh_game_title_player *spawned=NULL;C(!gh_enemy_manager_get_00290868(init,0,&spawned)&&spawned);uint32_t handle;C(!gh_enemy_ems_handle_for_actor(owner,spawned,&handle)&&handle);
 gh_enemy_ems_live live;C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.enemy202->stage==13&&live.enemy202->final.complete&&!live.enemy202->spawn_effect.original_return&&late_word(light->scalar+0x78)==3);
 gh_game_mt expected=before;uint32_t raw;for(unsigned i=0;i<6;i++)C(!gh_game_mt_next_0030f348(&expected,&raw));C(!memcmp(&expected,&init->random,sizeof(expected)));
 const void *old_owner=spawned->view.bytes;
 gh_audio_registry *registry;gh_audio_output *output;gh_se_voice_engine *voices;gh_se_mix mix;int32_t native;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,output,&mix,&voices));
 gh_enemy_manager_remove removal={0};int removed=0;C(!gh_enemy_ems_remove_00290770(owner,&removal,handle,voices,&removed,&pc)&&removed&&!init->enemy_top);
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));gh_scene_meshes empty_meshes={.pools=&pools,.heap=heap};
 gh_effect_release_bindings storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects};
 gh_room_death_bindings retirement={.scroll_meshes=&empty_meshes,.hitarea=init,.pairs=&pairs,.dynamic=&dynamic,.effects=effects,.voices=voices,.enemies=owner,.enemy={.effects=effects,.dynamic=&dynamic,.release_effect=release_effect,.effect_context=&storage,.voices=voices}};
 gh_room_death_dispatch death={0};const gh_room_vector *primary;unsigned visits=0;int paused=0;light->ready=0;
 for(;visits<8;visits++){
  gh_room_pool_status status=gh_room_death_dispatch_0030f8b0(&death,&retirement);
  if(status){fprintf(stderr,"EM6A retirement status%u pc%X handle%u\n",status,death.frontier,death.blocked_handle);C(death.frontier==0x2d9158&&late_word(light->scalar+0x78)==3);paused=1;break;}
  C(!gh_room_registry_view(&pools,0x754c30,&primary));C(primary->count);
 }
 C(paused);const size_t suspended=gh_heap_used(heap);const gh_game_mt no_repeat=init->random;
 C(gh_room_death_dispatch_0030f8b0(&death,&retirement)!=GH_POOL_OK&&death.frontier==0x2d9158&&gh_heap_used(heap)==suspended&&!memcmp(&no_repeat,&init->random,sizeof(no_repeat)));
 light->ready=1;
 for(visits=0;visits<8;visits++){C(!gh_room_death_dispatch_0030f8b0(&death,&retirement)&&!gh_room_registry_view(&pools,0x754c30,&primary));if(!primary->count)break;}
 C(visits<8&&!late_word(light->scalar+0x78));for(unsigned i=0;i<256;i++)C(light->native_light_owners[i]!=old_owner);
 C(!gh_collision_pairs_sweep_002ba250(&pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(&pairs,&pc)&&!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!gh_collision_pair_shapes_have_live(&pairs)&&gh_collision_solid_units_empty(&solids));
 gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&actors)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 C(!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(id_runtime));free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);free(init);
 C(!gh_game_world_light_release_presets(light));free(light);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(language);free(em);free(rd);free(core);free(esp);free(emit);free(effects);
 free(aux);puts("PASS actual R801 EMS actor/native manager mark/aging/mode3, light hook pauses before model free then resumes exactowner cleanup, sixMT/heap0; original invalidEST arm isolates separate unrecovered particles");
}
int main(int argc,char **argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));for(unsigned i=0;i<3;i++)check(d,elf,n,(unsigned[]){0,255,256}[i]);check_native_mode3(d,elf,n);free(elf);gh_disc_close(d);return 0;}
