#include "menu_state.h"
#include "game_scene_message_create.h"
#include "game_message_step.h"
#include "game_scene_message_draw.h"
#include <math.h>
#include "game_actor_motion_ik.h"
#include "game_actor_matrix.h"
#include "game_camera_envelope.h"
#include "game_enemy_2ad.h"
#include "game_actor_model_trans.h"
#include "game_scene_placements.h"
#include "game_enemy_ems.h"
#include "game_enemy_retire.h"
#include "game_effects_frame.h"
#include "game_effect_node.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line %d: %s\n",__LINE__,#x);return 1;}}while(0)
static uint8_t *load(gh_disc *disc,const char *name,size_t *n){
 size_t index;gh_disc_entry e;
 if(gh_disc_find(disc,name,&index)||gh_disc_entry_at(disc,index,&e))return NULL;
 *n=(size_t)e.size;uint8_t *p=malloc(*n);
 if(p&&gh_disc_read(disc,index,0,p,*n)){free(p);p=NULL;}
 return p;
}
static uint32_t word(const uint8_t *p){uint32_t x;memcpy(&x,p,4);return x;}
static gh_actor_motion_status deferred_release_effect(void *context,
 const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *frontier)
{
 unsigned slot=0;
 return gh_game_effect_release_00306200(context,actor,kind,mode,frontier,&slot)?
   GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
static gh_object_status deferred_empty_sound(void *context,int32_t slot,uint32_t *frontier)
{
 (void)context;
 if(slot!=-1)return GH_OBJECT_UNSUPPORTED;
 *frontier=0;return GH_OBJECT_OK;
}
static uint32_t effect_clock(void *context){return ++*(uint32_t *)context;}
static gh_voice_status emad_probe(void *ctx,const float *position,int seh,
 gh_se_attached_environment *out,uint32_t *frontier){
 (void)ctx;(void)position;(void)seh;(void)frontier;
 *out=(gh_se_attached_environment){.output_mode=1,.se_level_q8=0x5a00};
 return GH_VOICE_OK;
}
static uint64_t pcm_hash(const int16_t *samples,size_t frames){
 uint64_t hash=UINT64_C(14695981039346656037);
 for(size_t i=0;i<frames;i++){
  uint16_t value=(uint16_t)samples[i];
  hash=(hash^(value&255u))*UINT64_C(1099511628211);
  hash=(hash^(value>>8))*UINT64_C(1099511628211);
 }
 return hash;
}
typedef struct { unsigned abort_calls,task_calls; } scenery_action_probe;
static gh_soft_event_status scenery_abort_probe(void *context,uint32_t *frontier){
 scenery_action_probe *probe=context;
 probe->abort_calls++;
 *frontier=0;
 return GH_SOFT_EVENT_OK;
}
static void scenery_task_probe(void *context,int32_t argument){
 scenery_action_probe *probe=context;
 if(!argument)probe->task_calls++;
}
typedef struct {
 unsigned calls;
 size_t count;
 gh_id_text_glyph normal[32],shadow[32];
} scenery_glyph_capture;
static gh_scene_ui_status capture_scenery_glyphs(void *context,const gh_scene_message_glyph_pair *draw,
 uint32_t *frontier){
 scenery_glyph_capture *capture=context;
 if(!draw->count||draw->count>32||draw->bank!=6||draw->depth!=2||draw->font_mode!=0x21)
   return GH_SCENE_UI_ARGUMENT;
 capture->calls++;
 capture->count=draw->count;
 memcpy(capture->normal,draw->normal_run,draw->count*sizeof(*capture->normal));
 memcpy(capture->shadow,draw->shadow_run,draw->count*sizeof(*capture->shadow));
 *frontier=0;
 return GH_SCENE_UI_OK;
}
/* Genuine R300 complete initial EMS, including its authored EMAD stamp19.
 * The existing native Cockpit is borrowed; no audio transport is used. */
static uint64_t r300_source_hash(const uint8_t *p,size_t n)
{uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++)h=(h^p[i])*UINT64_C(1099511628211);return h;}
static int check_stage3_ems(gh_disc *disc,const uint8_t *elf,size_t elf_bytes,
 gh_game_cockpit *cockpit,uint16_t target,int completed)
{
 char room_path[24];snprintf(room_path,sizeof(room_path),"st3/r%03x.dat",target);
 size_t rn,en,hn,an,xn,cn;uint8_t *rd=load(disc,room_path,&rn),*em=load(disc,"em/em0b.dat",&en),
  *heavy=load(disc,"em/ema2.dat",&hn),*scenery=load(disc,"em/emad.dat",&an),*aux=load(disc,"em/em20.dat",&xn),*core=load(disc,"etc/core.dat",&cn);
 C(rd&&em&&heavy&&scenery&&aux&&core);const uint64_t rh=r300_source_hash(rd,rn),eh=r300_source_hash(em,en),ah=r300_source_hash(scenery,an);gh_bundle room_bundle;gh_bundle_entry ems;
 C(!gh_bundle_open(rd,rn,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems)&&ems.bytes[4]==(target==0x300?23:24));
 gh_heap *heap=NULL;gh_room_pools pools={0};C(!gh_heap_create(64*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(init,&pc));
 gh_boot_work work={.room=target,.phase569=2,.canonical_rate574=1};memcpy((uint8_t *)&work+0x5e4,&(uint32_t){0x20000000},4);
 uint8_t saved[GH_CORE_SAVE_BYTES],scenario=0,serial=0,stop=0;gh_core_save_view save={saved,sizeof(saved)};C(!gh_core_save_system_init(save));
 uint8_t state=0;float rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));work.canonical_rate574=1;
 /* The previous R204 completion bit must not hide this room's actor. */
 memcpy(saved+0x14,&(uint32_t){word(saved+0x14)|0x1000u|(completed?0x800u:0)},4);
 gh_game_prepare prepare={0};gh_room_state room={0};gh_em_scene_placements placements={.stop_flag=&stop};int loaded=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,target,&state)&&!gh_room_state_select_002bebc8(&prepare,target,0,&room)&&
   !gh_em_scene_load_native_00294b98(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 gh_stage_slots gs={0},rs={0};gh_game_objects *global=NULL,*objects=NULL;int added=0;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&!gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap));
 const unsigned kinds[]={0x20b,0x2a2,0x2ad,0x220};const uint8_t *bytes[]={em,heavy,scenery,aux};const size_t sizes[]={en,hn,an,xn};
 for(unsigned i=0;i<4;i++)C(!gh_game_objects_add_pinned_001fece0(objects,kinds[i],bytes[i],sizes[i],&added)&&added&&
   !gh_game_objects_set_file_extent(objects,kinds[i],bytes[i],sizes[i]));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room_bundle));
 gh_game_scene_tables actors={0};gh_game_math_globals math={0};gh_motion_ik_globals ik={0};gh_camera_envelope camera={0};gh_enemy_node_names names={0};gh_enemy2a2_node_names heavy_names={0};
 C(!gh_scene_actors_0012e670(&actors,&room_bundle)&&!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&
   !gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff)&&!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes)&&
   !gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc)&&!gh_enemy_node_names_from_elf(&names,elf,elf_bytes)&&
   !gh_enemy2a2_node_names_from_elf(&heavy_names,elf,elf_bytes));
 gh_collision_pairs pairs={0};gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 uint32_t fog=0;gh_collision_scroll_mutation scroll={0};
 gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,
  .room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,.factory_serial=&serial,
  .effects=effects,.policy=GH_STATIC_BINARY32_REFERENCE,.boot_elf=elf,.boot_elf_bytes=elf_bytes},.cockpit=cockpit,.ik=&ik,
  .actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,
  .node_names=&names,.weapon_scroll=&scroll,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};
 gh_enemy_ems_bindings eb={.actor=b,.names_2a2=&heavy_names,.effects_2ad={.storage=storage,.work=&work,
   .random=&init->random,.atan_coeff=camera.atan_coeff}};
 gh_em_resource_bindings rb={.em=&placements,.room=&room,.room_objects=objects,.work=&work,.scenario14=&scenario};gh_em_resource_prefix prefix={0};gh_enemy_ems *owner=NULL;int detail=0;
 gh_enemy_request request;int spawn;int16_t saved_hp;
 C(!gh_enemy_request_from_room_00294ca0(&room,target==0x300?18:9,b.numeric_policy,&request,&spawn,&saved_hp,&pc)&&spawn&&
   (target==0x300?(request.entry_number==19&&request.object_kind==0x2ad&&gh_enemy2ad_is_room_supported_profile(&request,target)):
      (request.entry_number==9&&request.object_kind==0x2a2&&request.appearance==10&&gh_enemy2a2_is_stage3_entry(&request,target))));
 const gh_game_mt initial_mt=init->random;
 for(unsigned bad=0;bad<6;bad++){
  gh_enemy_request changed=request;uint16_t wrong_room=target;
  if(!bad)changed.entry_number=63;if(bad==1)changed.appearance=1;if(bad==2)changed.flags=1;
  if(bad==3)changed.dependency_flags=1;if(bad==4)changed.dependency_kind=request.object_kind==0x2a2?0x2a3:0x2a2;if(bad==5)wrong_room=0x302;
  C(!(target==0x300?gh_enemy2ad_is_room_supported_profile(&changed,wrong_room):gh_enemy2a2_is_stage3_entry(&changed,wrong_room)));
  work.room=wrong_room;gh_enemy_entry refused={0};int ready=1;
  C((target==0x300?gh_enemy_entry_prepare_2ad_002905d0(&refused,&b.entry,&changed,&ready):
     gh_enemy_entry_prepare_2a2_002905d0(&refused,&b.entry,&changed,0,0,&ready))==GH_ACTOR_MODEL_UNSUPPORTED&&
    !ready&&!refused.published&&!refused.object.allocation.pointer&&!serial&&!memcmp(&initial_mt,&init->random,sizeof(initial_mt)));
  work.room=target;
 }
 C(gh_em_resources_00294ca0(&prefix,&rb)==GH_PLACE_UNSUPPORTED&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
 gh_scene_placement_status result=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail);
 if(result)fprintf(stderr,"R300 fullEMS completed%d status%d pc%X cursor%u serial%u\n",completed,result,pc,prefix.spawn_cursor,serial);
 C(!result&&owner&&prefix.stage==9&&prefix.spawn_cursor==(target==0x300?23u:24u)&&serial==(target==0x300?11u:10u));
 gh_enemy_ems_live scenery_live={0},static_heavy={0};unsigned count=0;uint32_t handle=0;
 for(unsigned i=0;i<64;i++)if(init->enemy_actors[i]){
  gh_game_title_player *actor=init->enemy_actors[i];uint32_t current=0;gh_enemy_ems_live live={0};
  C(!gh_enemy_ems_handle_for_actor(owner,actor,&current)&&current&&!gh_enemy_ems_live_at(owner,current,&live));count++;
  if(live.enemy2ad){scenery_live=live;handle=current;}
  if(target==0x304&&live.enemy2a2&&live.enemy2a2->prefix.request.entry_number==9)static_heavy=live;
 }
 C(count==((target==0x304||completed)?10u:11u)&&((handle!=0)==(target==0x300&&!completed)));
 const gh_game_mt after=init->random;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&pc,&detail)&&serial==(target==0x300?11u:10u)&&!memcmp(&after,&init->random,sizeof(after)));
 if(target==0x300&&!completed){
  C(scenery_live.enemy2ad->stage==7&&scenery_live.enemy2ad->effect.complete&&scenery_live.model->ready&&
    scenery_live.actor->view.bytes[0x1541]==19&&word(scenery_live.actor->view.bytes+0x110)==0x3f000000&&
    scenery_live.enemy2ad->effect.count==3&&scenery_live.enemy2ad->effect.row==3&&word(emit+0x26000)==0xe0000000u);
  gh_effects_frame_globals globals={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));globals.factor_741dc0=0x3f800000;
  gh_game_scene_aux profile={0};uint32_t ticks=0;
  gh_effects_frame_bindings frame={.storage=storage,.work=&work,.init=init,.current_player=&scenery_live.actor->view,
    .globals=&globals,.profile=&profile,.clock=effect_clock,.clock_context=&ticks,.atan_coeff=camera.atan_coeff,
    .policy=GH_STATIC_BINARY32_REFERENCE,.actors=&actors};gh_game_effects_frame cursor={0};
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&cursor,&frame);
  if(status)fprintf(stderr,"R300 EMAD firstFX status%d pc%X stage%u\n",status,cursor.frontier,cursor.stage);
  C(!status&&!cursor.stage);
  for(unsigned i=0;i<3;i++){gh_effect_emitter_view emitter;C(!gh_effect_create_emitter_at(effects,i,&emitter)&&
    gh_effect_emad_emitter_is_bound(effects,&emitter)&&emitter.model==scenery_live.model&&emitter.part==scenery_live.model->parts);}
  C(!gh_enemy_ems_2ad_dtor_bank_00305778(owner,handle,&pc)&&!effects->emd_tables[0xd7].bytes);
  C(!gh_enemy_ems_2ad_dtor_bank_00305778(owner,handle,&pc));
  int borrowed=0;C(!gh_effect_create_actor_has_live_refs(effects,&scenery_live.actor->view,&borrowed)&&borrowed);
  const gh_actor_part *stable_parts=scenery_live.model->parts;
  C(gh_enemy_ems_release_native(&owner,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x28e068&&owner&&
    scenery_live.model->ready&&scenery_live.model->parts==stable_parts);
  for(unsigned i=0;i<12&&borrowed;i++){
   status=gh_game_effects_frame_update_0030f228(&cursor,&frame);
   if(status)fprintf(stderr,"R300 EMAD drain%u status%d pc%X\n",i,status,cursor.frontier);
   C(!status&&!gh_effect_create_actor_has_live_refs(effects,&scenery_live.actor->view,&borrowed));
  }
  C(!borrowed&&scenery_live.model->ready&&scenery_live.model->parts==stable_parts);
 }else C(!effects->emd_tables[0xd7].bytes);
 if(target==0x304){
  C(static_heavy.actor&&static_heavy.enemy2a2&&static_heavy.enemy2a2->final.complete&&
    gh_enemy_entry_model_is_registered_heavy(static_heavy.model));
  gh_actor_motion *motion=&static_heavy.enemy2a2->prefix.motion;uint8_t *p=static_heavy.actor->view.bytes;
  C(motion->motion.offset==word(heavy+0x148)&&motion->sequence_offset==word(heavy+0x14c)&&motion->initial_zero_rate&&
    word(p+0x2f4)==0x04000300u&&!word(p+0x444)&&!word(p+0x430)&&word(p+0x548)==700u*0x10001u);
  const gh_actor_motion_bindings bindings=motion->b;const gh_game_mt random=init->random;
  uint8_t *copy=malloc(static_heavy.actor->view.size);C(copy);memcpy(copy,p,static_heavy.actor->view.size);
  C(gh_actor_motion_begin_initial_00157568(motion,&bindings,motion->motion.offset,motion->sequence_offset)==GH_ACTOR_MOTION_BUSY&&
    !memcmp(copy,p,static_heavy.actor->view.size)&&!memcmp(&random,&init->random,sizeof(random)));
  C(gh_actor_motion_begin_initial_zero_rate_00157568(motion,&bindings,word(heavy+0x28),motion->sequence_offset)==GH_ACTOR_MOTION_BUSY&&
    !memcmp(copy,p,static_heavy.actor->view.size)&&!memcmp(&random,&init->random,sizeof(random)));
  C(!gh_actor_motion_begin_initial_zero_rate_00157568(motion,&bindings,motion->motion.offset,motion->sequence_offset)&&
    !memcmp(copy,p,static_heavy.actor->view.size)&&!memcmp(&random,&init->random,sizeof(random)));
  for(unsigned frame=0;frame<2;frame++){int ended=1;
   C(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
     !word(p+0x444)&&!word(p+0x430)&&word(p+0x2f4)==0x04000300u&&!memcmp(&random,&init->random,sizeof(random)));
  }
  free(copy);
 }
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner&&!init->enemy_top&&!init->enemy_last&&
   gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
 for(unsigned i=0;i<8;i++)C(!word(emit+0x26000+i*4));
 for(unsigned i=0;i<32;i++)C(!word(esp+0x100000+i*4));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_actors_reset_0012e800(&actors)&&
   !gh_game_object_pool_release_001fdfa8(init,&pc)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(rh==r300_source_hash(rd,rn)&&eh==r300_source_hash(em,en)&&ah==r300_source_hash(scenery,an));
 free(init);free(effects);free(esp);free(emit);free(rd);free(em);free(heavy);free(scenery);free(aux);free(core);
 printf("PASS R%03X full%urow EMS, Save800=%d, realD7/static-heavy lifecycle and nativeowner exit\n",target,target==0x300?23:24,completed);return 0;
}

int main(int argc,char **argv){
 C(argc==2);gh_disc *disc=NULL;C(!gh_disc_open(argv[1],&disc));
 size_t room_size,resource_size;
 uint8_t *room_data=load(disc,"st1/r105.dat",&room_size);
 uint8_t *resource_data=load(disc,"em/emad.dat",&resource_size);
 C(room_data&&resource_data);
 gh_bundle bundle;gh_bundle_entry ems;
 C(!gh_bundle_open(room_data,room_size,&bundle)&&!gh_bundle_find(&bundle,"EMS",0,&ems));
 gh_game_prepare prepare={0};uint8_t stage=0,stop=1;
 gh_room_state room;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x105,&stage));
 C(!gh_room_state_select_002bebc8(&prepare,0x105,0,&room));
 gh_boot_work work={.room=0x105};
 gh_em_scene_placements placements={.stop_flag=&stop};
 int original;
 C(!gh_em_scene_bind_native_00294c68(&placements,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&original)&&original);
 gh_enemy_request request;int spawn;int16_t saved;uint32_t pc;
 C(!gh_enemy_request_from_room_00294ca0(&room,8,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&saved,&pc));
 C(spawn&&request.entry_number==63&&request.object_kind==0x2ad&&request.dependency_kind==0x2ad);
 gh_heap *heap=NULL;gh_game_title_player actor={0};C(!gh_heap_create(32*1024*1024,&heap));
 memcpy((uint8_t *)&work+0x594,&(uint32_t){0x100000},4);
 C(!gh_enemy2ad_allocate_00313970(&actor,heap,&work,&original)&&!original&&!actor.ready&&!gh_heap_used(heap));
 memcpy((uint8_t *)&work+0x594,&(uint32_t){0},4);
 C(!gh_enemy2ad_allocate_00313970(&actor,heap,&work,&original)&&original&&actor.ready);
 C(actor.view.size==GH_EM2AD_BYTES&&actor.view.original_vtable214==0x44a528&&
    actor.view.original_kind4ac==0x44a510&&(uintptr_t)actor.view.bytes%16==0);
 C(word(actor.view.bytes+0x1520)==0&&word(actor.view.bytes+0x152c)==0x3f800000&&actor.view.bytes[0x1541]==255);
 C(gh_enemy2ad_allocate_00313970(&actor,heap,&work,&original)==GH_PLAYER_BUSY&&!original);
 gh_object_view resource={.bytes=resource_data,.size=resource_size,.kind=0x2ad,
    .file_extent_known=1,.file_extent=resource_size};
 gh_effect_view effect={0};
 C(!gh_enemy2ad_effect_data(&resource,&effect));
 printf("EMAD extent %zu D7 relative %08x magic %.4s\n",resource_size,word(resource_data+0x10),(const char *)effect.bytes);
 C(resource_size==93952&&word(resource_data+0x10)==0x15540&&effect.bytes==resource_data+0x15540);
 gh_bundle effect_bundle;gh_bundle_entry emd;
 C(!gh_bundle_open(effect.bytes,effect.size,&effect_bundle)&&!gh_bundle_find(&effect_bundle,"EMD",0,&emd));
 printf("D7 EMD: count %u [%08x]\n",word(emd.bytes+4),word(emd.bytes+16));
 gh_room_pools pools={0};gh_enemy_model model={0};uint32_t fog=0;
 C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));
 const gh_actor_model_status model_status=gh_enemy2ad_model_0028ea38(&model,&actor.view,&resource,&work,
    &pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original);
 printf("EMAD model status%d original%d frontier%x nodes%u parts%u\n",model_status,original,model.frontier,
    model.model.script.mesh_count,model.model.part_count);
 C(!model_status&&original&&model.model.ready);
 C(model.model.part_count==31&&model.model.script.mesh_count==4&&model.geometry.bytes&&model.texture.bytes);
 const size_t model_heap_live=gh_heap_used(heap);
 C(!gh_enemy2ad_model_0028ea38(&model,&actor.view,&resource,&work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original)&&
    original&&gh_heap_used(heap)==model_heap_live);
 C(!gh_enemy_model_release_prefix(&model));
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(core&&esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&bundle));
 gh_effect_view prior_entries[64];memcpy(prior_entries,effects->emitter_entries,sizeof(prior_entries));
 uint8_t save_bytes[GH_CORE_SAVE_BYTES]={0};gh_core_save_view save={save_bytes,sizeof(save_bytes)};
 gh_enemy2ad_init skipped={0},live_init={0};
 memcpy(save_bytes+0x14,&(uint32_t){0x4000},4);
 C(!gh_enemy2ad_init_prefix_0028e0e0(&skipped,&actor.view,&request,&resource,&work,
    save,effects,&pools,heap,&fog,NULL,NULL,GH_STATIC_BINARY32_REFERENCE,&original));
 C(!original&&skipped.stage==5&&!skipped.model.stage&&effects->emd_tables[0xd7].bytes==emd.bytes);
 unsigned bank=0;while(bank<64&&effects->resources[bank].kind!=0xd7)bank++;
 C(bank<64&&effects->resources[bank].references==1);
 C(!gh_enemy2ad_init_prefix_0028e0e0(&skipped,&actor.view,&request,&resource,&work,
    save,effects,&pools,heap,&fog,NULL,NULL,GH_STATIC_BINARY32_REFERENCE,&original)&&!original&&effects->resources[bank].references==1);
 memset(save_bytes+0x14,0,4);
 C(gh_enemy2ad_init_prefix_0028e0e0(&live_init,&actor.view,&request,&resource,&work,
    save,effects,&pools,heap,&fog,NULL,NULL,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED);
 C(!original&&live_init.frontier==0x2abbe8&&live_init.model.model.ready&&
    live_init.model.model.part_count==31&&effects->resources[bank].references==2);
 C(actor.view.bytes[0x1541]==63&&word(actor.view.bytes+0x564)==0x2ad&&
    !memcmp(prior_entries,effects->emitter_entries,sizeof(prior_entries)));
 C(gh_enemy2ad_init_prefix_0028e0e0(&live_init,&actor.view,&request,&resource,&work,
    save,effects,&pools,heap,&fog,NULL,NULL,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED);
 C(!original&&effects->resources[bank].references==2);
 C(!gh_enemy_model_release_prefix(&live_init.model));
 gh_stage_slots root_slots={0},room_slots={0};
 gh_game_objects *root_objects,*room_objects;
 C(!gh_game_objects_create(&root_slots,0,&root_objects)&&!gh_game_objects_create(&room_slots,1,&room_objects));
 C(!gh_stage_slots_reset(&root_slots,NULL)&&!gh_stage_slots_reset(&room_slots,NULL));
 C(!gh_game_objects_add_pinned_001fece0(room_objects,0x2ad,resource_data,resource_size,&original)&&original);
 C(!gh_game_objects_set_file_extent(room_objects,0x2ad,resource_data,resource_size));
 /* Source epochs reject the same address being registered again. */
 C(!gh_game_objects_add_pinned_001fece0(root_objects,0x2ad,resource_data,resource_size,&original));
 gh_object_source_witness witness={0},bad_witness={0};
 C(!gh_game_objects_capture_source(root_objects,0x2ad,effect.bytes,effect.size,&witness));
 C(!gh_game_objects_validate_source(root_objects,&witness,effect.bytes,effect.size));
 C(gh_game_objects_validate_source(room_objects,&witness,effect.bytes,effect.size)==GH_OBJECT_ARGUMENT);
 C(gh_game_objects_validate_source(root_objects,&bad_witness,effect.bytes,effect.size)==GH_OBJECT_ARGUMENT);
 C(gh_game_objects_capture_source(root_objects,0x2ad,resource_data+resource_size,1,&bad_witness)==GH_OBJECT_BOUNDS);
 C(!gh_game_objects_add_pinned_001fece0(root_objects,0x2ad,resource_data,resource_size,&original));
 C(gh_game_objects_validate_source(root_objects,&witness,effect.bytes,effect.size)==GH_OBJECT_MISSING);
 gh_game_objects_destroy(root_objects);
 C(!gh_game_objects_create(&root_slots,0,&root_objects)&&!gh_stage_slots_reset(&root_slots,NULL));
 C(!gh_game_objects_add_pinned_001fece0(root_objects,0x2ad,resource_data,resource_size,&original));
 gh_object_source_witness new_owner;
 C(!gh_game_objects_capture_source(root_objects,0x2ad,effect.bytes,effect.size,&new_owner));
 C(new_owner.owner_identity!=witness.owner_identity);
 witness.owner=root_objects; /* Even same address/epoch cannot alias a new manager. */
 C(gh_game_objects_validate_source(root_objects,&witness,effect.bytes,effect.size)==GH_OBJECT_ARGUMENT);


 gh_game_init_state *init=malloc(sizeof(*init));C(init);
 gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 uint8_t scenario=0,serial=7;
 memcpy((uint8_t *)&work+0x5e4,&(uint32_t){0x20000000},4); /* Focused fixture has no SE loader. */
 gh_enemy_entry_bindings bindings={.init=init,.pools=&pools,.room_objects=room_objects,.global_objects=root_objects,
    .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save=save,.scenario14=&scenario,
    .factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_enemy_entry entry={0};
 C(!gh_enemy_entry_prepare_2ad_002905d0(&entry,&bindings,&request,&original)&&original&&entry.published&&entry.handle);
 C(entry.object.view.bytes[0x2fc]==7&&entry.object.view.bytes[0x640]==63&&serial==8&&
    entry.resource.bytes==resource_data&&init->enemy_actors[entry.slot]==&entry.object);
 const gh_room_vector *move_list,*actor_list;
 C(!gh_room_registry_view(&pools,0x754c30,&move_list)&&move_list->count==1);
 C(!gh_room_registry_view(&pools,0x754c58,&actor_list)&&actor_list->count==1);
 C(!gh_enemy_entry_prepare_2ad_002905d0(&entry,&bindings,&request,&original)&&original&&serial==8&&move_list->count==1);
 size_t language_size;
 uint8_t *language_data=load(disc,"etc/core_usa.bin",&language_size);C(language_data);
 gh_bundle language;gh_bundle_entry idd;
 C(!gh_bundle_open(language_data,language_size,&language)&&!gh_id_find_language_data(&language,&idd));
 gh_id_state *id=calloc(1,sizeof(*id));C(id);
 gh_id_runtime *runtime;gh_game_cockpit *cockpit;
 C(!gh_core_save_system_init(save));
 C(!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime));
 C(!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 C(!gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_enemy2ad_init live={0};
 C(gh_enemy2ad_init_prefix_0028e0e0(&live,&entry.object.view,&request,&entry.resource,&work,
    save,effects,&pools,heap,&fog,cockpit,&init->random,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED);
 C(live.stage==4&&live.frontier==0x2a8578);
 size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
 uint8_t *elf=malloc(elf_size);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
 gh_motion_ik_globals ik={0};gh_camera_envelope camera={0};gh_game_scene_tables tables={0};
 C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_size,&pc));
 C(!gh_scene_actors_0012e670(&tables,&bundle));
 const float rate=1;
 gh_enemy2ad_tail_bindings tail_bindings={.rate=&rate,.solve={.model=&live.model.model,.work=&work,.actors=&tables,
     .ik_globals=&ik,.atan_coeff=camera.atan_coeff},.motion={.model=&live.model.model,.resource=resource_data,
     .resource_bytes=resource_size,.work=&work,.ik_globals=&ik,.save=save,.save_binding_known=1},
     .effect={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
     .source=live.source,
     .work=&work,.random=&init->random,.model=&live.model.model,.atan_coeff=camera.atan_coeff}};
 gh_enemy2ad_init_tail tail={0};
 const gh_actor_model_status status=gh_enemy2ad_init_tail_0028e320(&tail,&live,&entry.object.view,
     &entry.resource,&tail_bindings,GH_STATIC_BINARY32_REFERENCE,&original);
 printf("R105 02AD Init tail status%d pc%08x stage%u effect step%u\n",status,tail.frontier,tail.stage,tail.effect.stage);
 C(!status&&original&&tail.stage==7&&tail.effect.complete&&tail.shadow.initialized);
 printf("D7:1 rows %u traversed %u original %d emitter-mask %08x\n",tail.effect.count,tail.effect.row,tail.effect.original_return,word(emit+0x26000));
 C(tail.effect.count==3&&tail.effect.row==3&&tail.effect.original_return&&word(emit+0x26000)==0xe0000000u);
 gh_stage_slots unknown_slots={0};gh_game_objects *unknown_owner=NULL;
 C(!gh_game_objects_create(&unknown_slots,1,&unknown_owner)&&!gh_stage_slots_reset(&unknown_slots,NULL));
 gh_effect_create_bindings unknown_bindings=tail_bindings.effect;unknown_bindings.source=(gh_object_source_witness){.owner=unknown_owner,.kind=0x2ad};
 gh_effect_create_call unknown_call={0};
 const gh_effect_create_request unknown_request={.bank=0xd7,.index=1,.actor=&entry.object.view,.mode=-1,.selector=-1};
 C(!gh_effect_create_begin(&unknown_call,&unknown_request));
 C(gh_game_effect_create_00306528(&unknown_call,&unknown_bindings)==GH_EFFECT_ARGUMENT);
 C(!unknown_call.serial&&word(emit+0x26000)==0xe0000000u);
 gh_game_objects_destroy(unknown_owner);

 C(word(entry.object.view.bytes+0x110)==0x3f000000&&word(entry.object.view.bytes+0x114)==0x3f000000&&
   word(entry.object.view.bytes+0x118)==0x3f000000&&entry.object.view.bytes[0x140]==4&&
   !entry.object.view.bytes[0x531]&&!word(entry.object.view.bytes+0x1550));
 for(unsigned index=0;index<3;index++){
    gh_effect_emitter_view emitter;
    C(!gh_effect_create_emitter_at(effects,index,&emitter)&&emitter.actor==&entry.object.view&&
       emitter.selector==&entry.object.view&&emitter.model==&live.model.model&&
       gh_effect_emad_emitter_is_bound(effects,&emitter));
    printf("D7:1 emitter %u part %u class %u\n",index,emitter.record.bytes[0xbe],emitter.record.bytes[0x133]);
 }
 C(!gh_enemy2ad_init_tail_0028e320(&tail,&live,&entry.object.view,&entry.resource,
    &tail_bindings,GH_STATIC_BINARY32_REFERENCE,&original)&&original&&word(emit+0x26000)==0xe0000000u);
 gh_effects_frame_globals effect_globals={0};
 C(!gh_effects_frame_globals_from_elf(&effect_globals,elf,elf_size));
 effect_globals.factor_741dc0=0x3f800000u;
 gh_boot_work fx_work=work;
 fx_work.canonical_rate574=1;
 gh_game_scene_aux effect_profile={0};
 uint32_t effect_time=0;
 gh_effects_frame_bindings effect_frame={.storage=tail_bindings.effect.storage,.work=&fx_work,
     .init=init,.current_player=&actor.view,.globals=&effect_globals,.profile=&effect_profile,
     .clock=effect_clock,.clock_context=&effect_time,.atan_coeff=camera.atan_coeff,
     .policy=GH_STATIC_BINARY32_REFERENCE,.actors=&tables};
 gh_game_effects_frame effect_move={0};
 gh_effect_status frame_status=gh_game_effects_frame_update_0030f228(&effect_move,&effect_frame);
 printf("R105 D7 first update status%d pc%08x emitter%u ESP%u\n",
        frame_status,effect_move.frontier,effect_move.emitter_index,effect_move.esp_index);
 C(!frame_status&&!effect_move.stage);
 C(word(emit+0x114)&0x800000u);
 C(word(esp+0x100000)==0xf8000000u);
 for(unsigned index=0;index<5;index++){
    gh_effect_esp_view sprite;
    C(!gh_effect_create_esp_at(effects,index,&sprite)&&sprite.initialized&&sprite.type==0&&
       sprite.record.bytes[0x12e]==(index<2?14:index<4?43:54)&&
       gh_effect_emad_esp_is_bound(effects,&sprite));
 }
 uint8_t *flags250=entry.object.view.bytes+0x250;
 uint32_t retiring=word(flags250)|0xe0000002u;
 memcpy(flags250,&retiring,4);
 gh_effect_emitter_view retained;
 C(gh_effect_create_quiesce_actor_room_exit(effects,&entry.object.view)==GH_EFFECT_UNSUPPORTED);
 C(!gh_effect_create_emitter_at(effects,0,&retained));
 /* Ordinary decrements must not kill or change the source mapping. */
 while(effects->resources[bank].references>1){
    C(!gh_game_effects_release_2ad_00305778(effects,effect));
    C(!(word(emit+0x114)&0x40000000u)&&!word(esp+0x100080));
 }
 /* A real partial failure pauses slot0, stops before slot1, and must not
  * repeat the decrement, discard TBL proof, or request any emitter stop. */
 uint32_t unknown_child=1;memcpy(esp+0x400+4,&unknown_child,4);
 C(gh_game_effects_release_2ad_00305778(effects,effect)==GH_EFFECT_UNSUPPORTED);
 C(effects->frontier==0x2b5cf0&&effects->resources[bank].references==0&&
   effects->resources[bank].releasing&&effects->resources[bank].release_esp==1&&
   !effects->emd_tables[0xd7].bytes&&effects->resources[bank].tbl0.bytes&&
   word(esp+0x100080)==0x80000000u&&!(word(emit+0x114)&0x40000000u));
 C(gh_game_effects_register_2ad_00305758(effects,effect)==GH_EFFECT_UNSUPPORTED);
 uint8_t *foreign=malloc(effect.size);C(foreign);memcpy(foreign,effect.bytes,effect.size);
 C(gh_game_effects_release_2ad_00305778(effects,(gh_effect_view){foreign,effect.size})==GH_EFFECT_ARGUMENT);
 C(effects->resources[bank].release_esp==1&&!effects->resources[bank].references);
 unknown_child=0;memcpy(esp+0x400+4,&unknown_child,4);
 C(!gh_game_effect_sweep_003062a8(&tail_bindings.effect.storage,
   &effects->resources[bank].release_esp,0,0xd7,0,&pc));
 C(effects->resources[bank].releasing&&word(esp+0x100080)==0xf8000000u);
 for(unsigned i=0;i<3;i++)C(word(emit+i*0x260+0x114)&0x40000000u);
 C(word(emit+0x26000)==0xe0000000u&&word(esp+0x100000)==0xf8000000u);
 C(gh_game_effects_register_2ad_00305758(effects,(gh_effect_view){foreign,effect.size})==GH_EFFECT_UNSUPPORTED);
 free(foreign);
 C(!gh_game_effects_release_2ad_00305778(effects,effect)&&effects->resources[bank].kind==5);
 gh_effect_view missing_est;
 C(!gh_effect_est_at_00306030(effects,0xd7,1,&missing_est)&&!missing_est.bytes);
 gh_effect_emitter_view leased;
 C(!gh_effect_create_emitter_at(effects,0,&leased)&&gh_effect_emad_emitter_is_bound(effects,&leased));
 gh_effect_emitter_view forged=leased;forged.serial++;
 C(!gh_effect_emad_emitter_is_bound(effects,&forged));
 forged=leased;forged.part++;
 C(!gh_effect_emad_emitter_is_bound(effects,&forged));
 uint32_t original_type=entry.object.view.original_vtable214;
 entry.object.view.original_vtable214=0x41d220;
 C(!gh_effect_emad_emitter_is_bound(effects,&leased));
 entry.object.view.original_vtable214=original_type;
 forged=leased;forged.payload+=0x260;
 C(!gh_effect_emad_emitter_is_bound(effects,&forged));
 gh_effect_esp_view leased_esp;
 C(!gh_effect_create_esp_at(effects,0,&leased_esp)&&gh_effect_emad_esp_is_bound(effects,&leased_esp));
 gh_effect_esp_view forged_esp=leased_esp;forged_esp.serial++;
 C(!gh_effect_emad_esp_is_bound(effects,&forged_esp));
 forged_esp=leased_esp;forged_esp.emitter_serial++;
 C(!gh_effect_emad_esp_is_bound(effects,&forged_esp));
 /* A new creation cannot use old slots' retained bank authority. */
 gh_effect_create_call fresh={0};
 const gh_effect_create_request fresh_request={.bank=0xd7,.index=1,.actor=&entry.object.view,.mode=-1,.selector=-1};
 C(!gh_effect_create_begin(&fresh,&fresh_request));
 C(!gh_game_effect_create_00306528(&fresh,&tail_bindings.effect)&&fresh.complete&&!fresh.original_return);
 /* Run the existing native consumer with the still-live factory model,
  * original matrices/record and post-kill masks; no invented game action. */
 float expected_position[3][3];
 for(unsigned i=0;i<3;i++){
    gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v));
    float world[16],offset[16],rotation[3],translation[3];const float unit[3]={1,1,1};
    memcpy(world,v.part->bytes+0x80,sizeof(world));
    if(word(v.record.bytes+4)&0x400000u){
        memcpy(world,v.actor->bytes+0x80,sizeof(world));memcpy(world+12,v.part->bytes+0xb0,12);world[15]=1;
    }
    memcpy(rotation,v.payload+0x1b0,12);memcpy(translation,v.payload+0x1c0,12);
    C(!gh_actor_matrix_compose_00147a48(translation,rotation,unit,0,offset,GH_STATIC_BINARY32_REFERENCE,&pc));
    C(!gh_actor_matrix_product_00147548(world,offset,world,GH_STATIC_BINARY32_REFERENCE,&pc));
    memcpy(expected_position[i],world+12,12);
 }
 gh_game_effects_frame drain={0};
 C(!gh_game_effects_frame_update_0030f228(&drain,&effect_frame));
 C(word(emit+0x26020)==0xe0000000u&&word(esp+0x100100)==0xf8000000u);
 C(live.model.model.ready&&live.model.model.parts[0].bytes);
 for(unsigned i=0;i<3;i++){
    gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v));
    C(v.model==&live.model.model&&v.part==live.model.model.parts&&
      gh_effect_emad_emitter_is_bound(effects,&v)&&(word(v.payload+0x114)&0x800000u)&&
      !memcmp(v.payload+0x40,expected_position[i],12));
 }
 /* The room-exit handoff keeps the three D7 records until cleanup,
  * without retaining the model, actor or original bank storage. */
 gh_effect_emitter_view previous_d7[3];
 for(unsigned i=0;i<3;i++)
    C(!gh_effect_create_emitter_at(effects,i,&previous_d7[i])&&
      !previous_d7[i].cleanup_only&&previous_d7[i].record.size==0x2f0);
 C(!gh_effect_create_quiesce_actor_room_exit(effects,&entry.object.view));
 C(!gh_effect_create_quiesce_actor_room_exit(effects,&entry.object.view));
 int borrowed=1;
 C(!gh_effect_create_actor_has_live_refs(effects,&entry.object.view,&borrowed)&&!borrowed);
 C(!gh_effect_create_source_has_live_refs(effects,effect.bytes,effect.size,&borrowed)&&!borrowed);
 for(unsigned i=0;i<3;i++){
    const gh_effect_emitter_view *old=&previous_d7[i];
    C(!gh_effect_create_emitter_at(effects,i,&retained)&&retained.cleanup_only&&retained.initialized);
    C(retained.serial==old->serial&&retained.payload==old->payload&&retained.payload_size==0x260);
    C(!retained.actor&&!retained.model&&!retained.part&&retained.first_esp_child==-1);
    C(retained.record.bytes&&retained.record.bytes!=old->record.bytes&&
      retained.record.size==old->record.size&&!memcmp(retained.record.bytes,old->record.bytes,old->record.size));
    C(!gh_effect_emad_emitter_is_bound(effects,&retained));
    uint8_t *flags=emit+i*0x260+0x117;
    C(*flags&0x40);
    *flags^=0x40;
    C(gh_effect_create_emitter_at(effects,i,&retained)==GH_EFFECT_UNSUPPORTED);
    *flags^=0x40;
    C(!gh_effect_create_emitter_at(effects,i,&retained)&&retained.cleanup_only&&retained.serial==old->serial);
 }
 C(word(emit+0x26000)==0xe0000000u&&word(esp+0x100000)==0xf8000000u);

 C(gh_game_effects_register_2ad_00305758(effects,effect)==GH_EFFECT_UNSUPPORTED);
 uint8_t *new_generation=malloc(effect.size);C(new_generation);memcpy(new_generation,effect.bytes,effect.size);
 C(gh_game_effects_register_2ad_00305758(effects,(gh_effect_view){new_generation,effect.size})==GH_EFFECT_UNSUPPORTED);
 free(new_generation);
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!effects->emd_tables[0xd7].bytes);
 C(!memcmp(prior_entries,effects->emitter_entries,sizeof(prior_entries)));
 C(!gh_enemy_model_release_prefix(&live.model));
 C(!gh_enemy_entry_abort_prefix(&entry)&&!move_list->count&&!actor_list->count&&!init->enemy_top);
 /* Start a new isolated effect owner after retiring the earlier fixture. */
 memset(esp,0,0x100180);
 memset(emit,0,0x26060);
 C(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&bundle));
 gh_game_action_buttons buttons={0};
 gh_game_action_buttons_reset_001f72c0(&buttons);
 gh_enemy_ems_bindings ems_bindings={
    .actor={.entry=bindings,.cockpit=cockpit,.ik=&ik,.actors=&tables,.atan_coeff=camera.atan_coeff,
        .canonical_rate=&rate,.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE},
    .effects_2ad=tail_bindings.effect,.action_buttons=&buttons
 };
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.spawn_cursor=8,.page=room.active};
 gh_enemy_ems *owner=NULL;
 int detail=0;
 const gh_scene_placement_status admitted=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,
    &ems_bindings,&pc,&detail);
 printf("R105 EMS row8 status%d pc%08x detail%d cursor%u count%u\n",
    admitted,pc,detail,prefix.spawn_cursor,move_list->count);
 C(!admitted&&!pc&&!detail&&prefix.stage==9&&prefix.spawn_cursor==room.active[8]);
 C(move_list->count==1&&actor_list->count==1&&serial==9&&word(emit+0x26000)==0xe0000000u);
 const uint32_t handle=word(move_list->allocation.pointer);
 gh_enemy_ems_live actor_live;
 C(!gh_enemy_ems_live_at(owner,handle,&actor_live)&&actor_live.actor&&actor_live.model->ready&&
     actor_live.physical_row==8&&actor_live.actor->view.bytes[0x640]==63&&actor_live.shadow->initialized);
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&ems_bindings,&pc,&detail)&&serial==9);
 uint8_t *const trans_root=actor_live.actor->view.bytes;
 const uint32_t original_flags=word(trans_root+0x250);
 const uint32_t original_hidden=word(trans_root+0x5a0);
 const uint32_t trans_global=word((const uint8_t *)&work+0x5e0);
 const uint32_t trans_debug=word((const uint8_t *)&work+0x58c);
 /* Explicit in-view profile: test each original predicate before the
  * actual next unresolved draw consumer of the neutral fixture. */
 memcpy(trans_root+0x250,&(uint32_t){original_flags|0x10000u},4);
 gh_actor_trans_bindings trans={.work=&work,.elf=elf,.elf_bytes=elf_size,.shadow=actor_live.shadow,
    .numeric_policy=GH_STATIC_BINARY32_REFERENCE};
 gh_game_pl_camera trans_camera={.constructed=1};
 for(unsigned i=0;i<4;i++)memcpy(trans_camera.fields+i*20,&(float){1},4);
 uint8_t depth_shift=0;
 trans.camera=&trans_camera;
 trans.depth_shift=&depth_shift;
 gh_actor_trans_call draw={0};
 memcpy((uint8_t *)&work+0x5e0,&(uint32_t){trans_global|0x40000000u},4);
 C(!gh_actor_model_trans_0014a3e8(&draw,actor_live.model,&trans,&pc)&&!pc&&draw.complete&&draw.phase==1);
 memcpy((uint8_t *)&work+0x5e0,&trans_global,4);
 memcpy(trans_root+0x5a0,&(uint32_t){original_hidden|2u},4);
 draw=(gh_actor_trans_call){0};
 C(!gh_actor_model_trans_0014a3e8(&draw,actor_live.model,&trans,&pc)&&!pc&&draw.complete&&draw.phase==1);
 memcpy(trans_root+0x5a0,&original_hidden,4);
 memcpy((uint8_t *)&work+0x58c,&(uint32_t){trans_debug|0x400000u},4);
 draw=(gh_actor_trans_call){0};
 C(!gh_actor_model_trans_0014a3e8(&draw,actor_live.model,&trans,&pc)&&!pc&&draw.complete&&draw.phase==1);
 memcpy((uint8_t *)&work+0x58c,&trans_debug,4);
 draw=(gh_actor_trans_call){0};
 C(gh_actor_model_trans_0014a3e8(&draw,actor_live.model,&trans,&pc)==GH_ACTOR_MODEL_UNSUPPORTED&&
    pc==0x14d828&&draw.phase==2&&!draw.complete);
 memcpy(trans_root+0x250,&original_flags,4);
 const gh_object_opacity_environment opacity={.init=init,.current_player=&actor.view,.player_binding_known=1};
 uint8_t *const live_bytes=actor_live.actor->view.bytes;
 memcpy((uint8_t *)&work+0x5d8,&(uint32_t){0x40000000},4);
 C(!gh_enemy_ems_move_2ad_0028e420(owner,handle,&opacity,elf,elf_size,NULL,NULL,NULL,&pc)&&!pc&&!live_bytes[0x2f6]);
 memset((uint8_t *)&work+0x5d8,0,4);
 memcpy((uint8_t *)&work+0x55c,&(float){1.0f},4);
 /* Both endpoints are outside actual R105 geometry, at distance1 and
  * facing +Z, so the original positive sight path publishes a prompt. */
 const float player_position[4]={1000,1000,1000,1},scenery_position[4]={1000,1000,1001,1};
 memcpy(actor.view.alias_f0,player_position,16);
 memcpy(actor.view.bytes+0x104,&(float){0},4);
 memcpy(actor_live.actor->view.alias_f0,scenery_position,16);
 gh_actor_motion_status moved=gh_enemy_ems_move_2ad_0028e420(owner,handle,&opacity,elf,elf_size,NULL,NULL,NULL,&pc);
 printf("R105 02AD Move status%d pc%08x phase%u\n",moved,pc,live_bytes[0x2f6]);
 C(moved==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48&&live_bytes[0x2f6]==1);
 gh_action_link link=buttons.heads[4];
 const gh_action_prompt *prompt;
 C(!gh_action_button_prompt(&buttons,link,&prompt)&&prompt->life==14&&prompt->priority==4&&
   prompt->unknown20==0&&prompt->kind==0&&prompt->callback_id10==0x28e7c8&&
   prompt->callback_argument==actor_live.actor);
 C(gh_action_button_reset_entry_001f7228(&buttons,link.index,&pc)==GH_ACTION_SET_OK);
 C(gh_enemy_ems_move_2ad_0028e420(owner,handle,&opacity,elf,elf_size,NULL,NULL,NULL,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
    pc==0x2cba48&&live_bytes[0x2f6]==1&&buttons.entries[link.index].callback_argument==NULL);
 size_t ses_size;
 uint8_t *ses=load(disc,"se/emad.ses",&ses_size);
 C(ses&&ses_size==14496);
 gh_audio_registry *audio;
 gh_audio_token ses_token;
 C(!gh_audio_registry_create(&audio)&&
   !gh_audio_commit_se_with_external_index(audio,11,ses,ses_size,disc,&ses_token));
 gh_sound_span sample,adpcm;
 C(!gh_audio_sample_at(audio,11,0,&sample,&adpcm)&&adpcm.size==12736);
 gh_adpcm_pcm decoded={0};
 C(gh_audio_decode_ps_adpcm(adpcm.data,adpcm.size,&decoded)==GH_VOICE_UNSUPPORTED&&!decoded.samples);
 C(!gh_audio_decode_ps_adpcm_loop(adpcm.data,adpcm.size,&decoded)&&decoded.loop_first==22288&&
   decoded.loop_frames==22260&&decoded.frames==44548&&decoded.source_bytes==12736);
 C(pcm_hash(decoded.samples,decoded.frames)==UINT64_C(0x2dca0358eae6c5e7));
 gh_se_voice_engine *se;
 gh_se_mix mix;
 C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
 /* Pending admission and explicit pre-transport frontier never call this opaque endpoint. */
 C(!gh_se_voice_create(audio,(gh_audio_output *)&mix,&mix,&se));
 uint32_t voice=0;
 gh_voice_status admission=gh_se_voice_request_attached(se,owner,&prefix,actor_live.model,-1,11,0x12,
   0,0,emad_probe,NULL,NULL,NULL,&voice);
 printf("R105 EMAD 12 admission status%d pc%08x handle%u\n",admission,gh_se_voice_frontier(se),voice);
 C(!admission&&voice);
 const int16_t *pending;
 size_t frames;
 C(!gh_se_voice_pcm_view(se,voice,&pending,&frames)&&frames==decoded.frames&&
    memcmp(pending,decoded.samples,frames*sizeof(*pending)));
 C(gh_se_voice_update(se)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(se)==0x308da8);
 gh_se_voice_info pending_voice;
 C(!gh_se_voice_query(se,voice,&pending_voice)&&pending_voice.pending&&!pending_voice.native_voice);
 gh_se_voice_destroy(se);
 C(!gh_se_voice_create(audio,(gh_audio_output *)&mix,&mix,&se));
 C(!gh_se_voice_request_attached(se,owner,&prefix,actor_live.model,-1,11,0,
    0,0,emad_probe,NULL,NULL,NULL,&voice)&&voice);
 C(!gh_se_voice_query(se,voice,&pending_voice)&&pending_voice.pending&&
    pending_voice.bank==11&&pending_voice.program==0&&pending_voice.position_mode==2&&
    pending_voice.frames==decoded.frames);
 gh_audio_pcm_release(&decoded);
 free(ses);
 uint8_t scenario_bytes[0x114]={0};
 memset(scenario_bytes+0x5c,0x7b,8);
 gh_task_record32 records[16]={0};
 gh_task_manager manager={.records=records,.capacity=16,.count=16,.current_index=-1};
 gh_task_threads *threads;
 C(!gh_task_threads_create(&manager,&threads));
 scenery_action_probe action_probe={0};
 gh_soft_event_bindings soft={.scenario={scenario_bytes,sizeof(scenario_bytes),&manager},
    .work=&work,.player_abort_00126770=scenery_abort_probe,.context=&action_probe};
 gh_enemy2ad_action action={0};
 const uint32_t initial_flags=0x00010000;
 memcpy((uint8_t *)&work+0x5e4,&initial_flags,4);
 C(!gh_enemy2ad_action_0028e7c8(&action,actor_live.actor,&soft,threads,
    scenery_task_probe,&action_probe,&pc)&&!pc&&action.slot==1);
 C(action_probe.abort_calls==1&&!action_probe.task_calls&&scenario_bytes[0xe8]==1&&
   word(scenario_bytes+0xe0)==2&&(manager.flags&1)&&
   word((uint8_t *)&work+0x5d8)==0xfed40000u&&word((uint8_t *)&work+0x5e4)==0x40000040u);
 C(records[1].running==2&&records[1].attributes==1&&((uint8_t *)&records[1])[0x1e]==1&&
    !word(scenario_bytes+0x5c)&&!word(scenario_bytes+0x60));
 C(!gh_enemy2ad_action_0028e7c8(&action,actor_live.actor,&soft,threads,
    scenery_task_probe,&action_probe,&pc)&&action_probe.abort_calls==1&&scenario_bytes[0xe8]==1);
 const gh_task_run_result selection=gh_tasks_run_matching_002d52a0(&manager);
 C(selection.status==GH_TASK_OK&&action_probe.task_calls==1&&!records[1].running);
 C(!gh_task_threads_destroy(threads));
 work.language=1;
 gh_menu_state menu={0};
 gh_game_scene_ui ui={0};
 C(!gh_menu_load_tables_002ae990(&menu,&language));
 C(!gh_scene_message_initialize_002aea18(&ui,&menu,&bundle,work.language));
 scenario_bytes[0x112]=scenario_bytes[0x113]=0xff;
 gh_scene_scenario_view scenario_view={scenario_bytes,sizeof(scenario_bytes),&manager};
 int visible=0;
 C(!gh_scenario_message_open_002c42e0(scenario_view,&ui,&work,0x3004,&pc)&&!pc);
 C(!gh_scenario_message_active_002c4350(scenario_view,&ui,&visible,&pc)&&visible);
 C(scenario_bytes[0x112]==4&&scenario_bytes[0x113]==0x30&&ui.active_head==0);
 const uint8_t *text=ui.sources[0].primary.bytes;
 C(text&&text>=menu.texture_data.bytes&&ui.sources[0].primary.size>=32);
 printf("MSD 3004 offset %td leading codes:",text-menu.texture_data.bytes);
 for(unsigned k=0;k<16;k++)printf(" %04x",text[k*2]|(unsigned)text[k*2+1]<<8);
 puts("");
 gh_scene_ui_status step=gh_scene_message_update_002aefa8(&ui,&work,&pc);
 printf("MSD 3004 first update status%d pc%08x\n",step,pc);
 C(!step&&!pc&&ui.sources[0].cursor_7c==4&&ui.sources[0].cursor_8c==4);
 uint8_t *window=ui.blocks[0].payload;
 C(window[0xa4-0xc]==4&&window[0x70-0xc]==2&&!word(window+0x94-0xc));
 C(!gh_scene_message_prepare_draw_002af028(&ui,&work,&pc)&&!pc&&
   word(window+0xae - 0xc)==0x01700100&&word(window+0xaa-0xc)==0x007801e0);
 C(!gh_scene_message_update_002aefa8(&ui,&work,&pc)&&!pc);
 gh_font_state font={0};
 gh_display_state display={0};
 gh_id_view palette;
 C(!gh_font_initialize(&font,&language,work.language)&&
   !gh_scene_font_bind_002a4c38(&font,&bundle,work.language));
 C(!gh_display_state_from_elf(&display,elf,elf_size)&&
   !gh_display_static_initialize_002a48a8(&display,1,0xffff)&&
   !gh_id_text_palette_from_elf(elf,elf_size,&palette));
 scenery_glyph_capture capture={0};
 C(!gh_scene_message_render_002af028(&ui,&work,&font,&display,palette,
    capture_scenery_glyphs,&capture,&pc)&&capture.calls==1&&capture.count==1);
 menu.timer=30;
 for(unsigned i=0;i<19;i++)C(!gh_scene_message_update_002aefa8(&ui,&work,&pc));
 C(ui.sources[0].cursor_8c==44);
 C(!gh_scene_message_render_002af028(&ui,&work,&font,&display,palette,
    capture_scenery_glyphs,&capture,&pc)&&capture.calls==2&&capture.count==20);
 double line_width=19*1.8,limits[20];
 for(unsigned i=0;i<20;i++){
   const uint16_t code=(uint16_t)(text[4+i*2]|(uint16_t)text[5+i*2]<<8);
   gh_font_glyph glyph;
   C(!gh_font_glyph_at(&font,code,&glyph));
   limits[i]=glyph.width*.81;
   line_width+=limits[i];
   C(capture.normal[i].code==code&&capture.shadow[i].code==code&&
     capture.normal[i].quad.z==65535&&capture.shadow[i].quad.z==65535&&
     fabs((double)(capture.shadow[i].x-capture.normal[i].x)-2)<.001&&
     fabs((double)(capture.shadow[i].y-capture.normal[i].y)-2)<.001);
 }
 double x=256-line_width*.5;
 const double y=368-((font.slots[0].cell_height+12)*1.1)*.5+12*1.1;
 for(unsigned i=0;i<20;i++){
   C(fabs(capture.normal[i].x-x)<.002&&fabs(capture.normal[i].y-y)<.002);
   x+=limits[i]+1.8;
 }
 printf("MSD 3004 first page: %zu glyphs, start %.4f %.4f\n",
   capture.count,(double)capture.normal[0].x,(double)capture.normal[0].y);
 step=gh_scene_message_update_002aefa8(&ui,&work,&pc);
 printf("page transition status %d pc %x pos %zu/%zu budget %u/%u/%u counter %u choice %x voice %u/%u\n",step,pc,ui.sources[0].cursor_7c,ui.sources[0].cursor_8c,word(window+0x84-0xc),word(window+0x68-0xc),word(window+0x90-0xc),window[0x30-0xc],word(window+0x94-0xc),word(window+0xb4-0xc),word(window+0x40-0xc));
 C(!step&&!pc&&
   ui.sources[0].cursor_7c==46&&ui.sources[0].cursor_8c==56&&
   word(window+0x84-0xc)==600&&word(window+0x68-0xc)==600&&
   word(window+0x90-0xc)==630&&window[0x30-0xc]==1&&word(window+0x94-0xc)==0x10000);
 C(!gh_scene_message_render_002af028(&ui,&work,&font,&display,palette,
    capture_scenery_glyphs,&capture,&pc)&&capture.calls==3&&capture.count==1&&
    capture.normal[0].code==0x4e);
 for(unsigned i=0;i<26;i++)C(!gh_scene_message_update_002aefa8(&ui,&work,&pc)&&!pc);
 C(window[0]==2&&word(window+0x94-0xc)==0x20000&&word(window+0x90-0xc)==1410);
 C(!gh_scene_message_update_002aefa8(&ui,&work,&pc)&&!pc&&window[0]==4);
 C(!gh_scene_message_render_002af028(&ui,&work,&font,&display,palette,
    capture_scenery_glyphs,&capture,&pc)&&capture.calls==4&&capture.count==27&&
    capture.normal[11].code==0x10&&capture.normal[12].code==0x4b);
 gh_font_glyph before_option;
 C(!gh_font_glyph_at(&font,0x10,&before_option)&&
   fabs((double)capture.normal[12].x-capture.normal[11].x-
       (before_option.width*.81+1.8+40*.81+1.8))<.002);
 C(!gh_scene_message_update_002aefa8(&ui,&work,&pc)&&!pc&&
   window[0]==4&&(word(window+0x14-0xc)&0x20));
 C(gh_scene_message_render_002af028(&ui,&work,&font,&display,palette,
    capture_scenery_glyphs,&capture,&pc)==GH_SCENE_UI_UNSUPPORTED&&pc==0x2b00a0&&capture.calls==4);
 memcpy((uint8_t *)&work+0x1a0,&(uint64_t){UINT64_C(0x4000000)},8);
 C(gh_scene_message_update_002aefa8(&ui,&work,&pc)==GH_SCENE_UI_UNSUPPORTED&&pc==0x2b46f0);
 memcpy((uint8_t *)&work+0x1a0,&(uint64_t){UINT64_C(0x10000000)},8);
 C(gh_scene_message_update_002aefa8(&ui,&work,&pc)==GH_SCENE_UI_UNSUPPORTED&&pc==0x2b3fc8);
 memset((uint8_t *)&work+0x1a0,0,8);
 printf("MSD 3004 page two: %zu glyphs, A804 rows 0/1, choice state %u\n",capture.count,window[0]);
 C(!gh_scenario_message_close_002c4390(scenario_view,&ui,&pc)&&ui.active_head==-1);
 C(!gh_scenario_message_active_002c4350(scenario_view,&ui,&visible,&pc)&&!visible&&
    scenario_bytes[0x112]==0xff&&scenario_bytes[0x113]==0xff);
 /* Manager-only removal must neither free the registered owner nor its
  * model/effect references; the existing separate destructor still guards. */
 gh_game_init_state *manager_before=malloc(sizeof(*manager_before));C(manager_before);
 memcpy(manager_before,init,sizeof(*init));
 const size_t used_before_remove=gh_heap_used(heap);
 gh_enemy_manager_remove removal={0};int removed=0;
 unsigned manager_slot=0;
 while(manager_slot<64&&init->enemy_actors[manager_slot]!=actor_live.actor)++manager_slot;
 C(manager_slot<64);
 init->enemy_prev[manager_slot]=(uint8_t)manager_slot;
 C(gh_enemy_ems_remove_00290770(owner,&removal,handle,se,&removed,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
   pc==0x290988&&!removed&&!removal.stage&&init->enemy_actors[manager_slot]==actor_live.actor);
 init->enemy_prev[manager_slot]=manager_before->enemy_prev[manager_slot];
 C(!memcmp(manager_before,init,sizeof(*init))&&gh_heap_used(heap)==used_before_remove);
 C(!gh_enemy_ems_remove_00290770(owner,&removal,handle,se,&removed,&pc)&&removed&&!pc&&
   !init->enemy_top&&!init->enemy_actors[manager_slot]&&
   gh_heap_used(heap)==used_before_remove&&move_list->count&&actor_list->count);
 gh_enemy_ems_live retained_owner;
 C(!gh_enemy_ems_live_at(owner,handle,&retained_owner)&&retained_owner.actor==actor_live.actor&&
   retained_owner.model==actor_live.model&&retained_owner.model->ready);
 C(!gh_enemy_ems_remove_00290770(owner,&removal,handle,se,&removed,&pc)&&removed&&!pc&&
   !init->enemy_top&&gh_heap_used(heap)==used_before_remove);
 gh_enemy_manager_remove fresh_removal={0};
 C(!gh_enemy_ems_remove_00290770(owner,&fresh_removal,handle,se,&removed,&pc)&&!removed&&!pc);
 C(gh_enemy_ems_remove_00290770(owner,&removal,handle+1,se,&removed,&pc)==GH_ACTOR_MOTION_ARGUMENT);
 free(manager_before);
 C(gh_enemy_ems_2ad_dtor_motion_0028e068(owner,handle,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x305778);
 C(gh_enemy_ems_2ad_dtor_motion_0028e068(owner,handle,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x305778);
 /* The actual registered destructor performs logical bank kill, but its
  * still-live typed companions must continue to pin source/model storage. */
 C(!gh_enemy_ems_2ad_dtor_bank_00305778(owner,handle,&pc));
 C(!effects->emd_tables[0xd7].bytes);
 int actual_borrow=0;C(!gh_effect_create_source_has_live_refs(effects,effect.bytes,effect.size,&actual_borrow)&&actual_borrow);
 for(unsigned i=0;i<3;i++)C(word(emit+i*0x260+0x114)&0x40000000u);
 const size_t before_guard=gh_heap_used(heap);
 C(!gh_enemy_ems_2ad_dtor_bank_00305778(owner,handle,&pc));
 C(!gh_enemy_ems_live_at(owner,handle,&retained_owner)&&retained_owner.model->ready);
 C(gh_enemy_ems_release_native(&owner,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x28e068&&owner);
 C(gh_heap_used(heap)==before_guard);
 /* Re-registering identical bytes at the same address must invalidate the
  * actual old native slot, not merely a copied witness value. */
 gh_effect_emitter_view old_slot;
 C(!gh_effect_create_emitter_at(effects,0,&old_slot)&&gh_effect_emad_emitter_is_bound(effects,&old_slot));
 gh_object_view old_holder;
 gh_game_objects *source_owner=(gh_game_objects *)actor_live.enemy2ad->prefix->source.owner;
 C(source_owner);
 C(!gh_game_objects_find(source_owner,0x2ad,&old_holder));
 C(old_holder.use_count==-100); /* Existing pinned-source contract. */
 C(!gh_game_objects_add_pinned_001fece0(source_owner,0x2ad,old_holder.bytes,old_holder.size,&original));
 C(!gh_game_objects_set_file_extent(source_owner,0x2ad,old_holder.bytes,old_holder.file_extent));
 C(!gh_effect_emad_emitter_is_bound(effects,&old_slot));
 C(gh_enemy_ems_release_native(&owner,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x28e068&&owner);
 C(gh_heap_used(heap)==before_guard);
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!pc&&!owner);
 C(!move_list->count&&!actor_list->count&&!init->enemy_top&&!effects->emd_tables[0xd7].bytes);
 /* Isolated native ownership test: a real second bank registration keeps
  * original D7 authentication available while old-wrapper collection runs.
  * This does not claim final-bank generation authentication is implemented. */
 memset(esp,0,0x100180);memset(emit,0,0x26060);
 C(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&bundle));
 gh_scene_dynamic_owner deferred_dynamic={0};
 gh_game_collision_solids deferred_solids={0};
 gh_collision_pairs deferred_pairs={0};
 gh_game_collision_solids_reset_00134690(&deferred_solids);
 C(!gh_collision_pairs_construct_002b8ae0(&deferred_pairs,heap));
 C(!gh_scene_dynamic_bind(&deferred_dynamic,&tables,heap));
 ems_bindings.actor.solids=&deferred_solids;
 ems_bindings.actor.shapes.pairs=&deferred_pairs;
 /* Leave the previous menu test's global effect-suppression branch. */
 memcpy((uint8_t *)&work+0x5d8,&(uint32_t){word((const uint8_t *)&work+0x5d8)&~0x10000000u},4);
 /* Same no-SE-loader fixture option used by the first constructor above. */
 memcpy((uint8_t *)&work+0x5e4,&(uint32_t){word((const uint8_t *)&work+0x5e4)|0x20000000u},4);
 gh_em_resource_prefix deferred_prefix={.stage=5,.prefix_complete=1,.spawn_cursor=8,.page=room.active};
 gh_scene_placement_status deferred_spawn=gh_enemy_ems_spawn_00294ca0(&owner,&deferred_prefix,&room,&ems_bindings,&pc,&detail);
 printf("deferred2AD spawn status%d pc%08x detail%d\n",deferred_spawn,pc,detail);
 C(!deferred_spawn);
 uint32_t old_handle=word(move_list->allocation.pointer);
 gh_enemy_ems_live old_live;
 C(!gh_enemy_ems_live_at(owner,old_handle,&old_live)&&old_live.enemy2ad);
 const gh_title_player_view *stable_view=&old_live.actor->view;
 const uint8_t *stable_bytes=stable_view->bytes,*stable_part=old_live.model->parts[0].bytes;
 const gh_actor_model *stable_model=old_live.model;
 gh_enemy_retire_bindings retire_bindings={.effects=effects,.dynamic=&deferred_dynamic,
   .release_effect=deferred_release_effect,.effect_context=&tail_bindings.effect.storage,
   .release_sound_slot=deferred_empty_sound,.voices=se};
 printf("deferred2AD before emittermask%08x esp%08x rootflags%08x\n",word(emit+0x26000),word(esp+0x100000),word(stable_bytes+0x250));
 gh_enemy_deferred_2ad deferred={0};
 C(gh_enemy_ems_defer_2ad_mode3(owner,&deferred,old_handle,NULL,&retire_bindings,&pc)==GH_ACTOR_MOTION_ARGUMENT);
 C(!deferred.stage&&!deferred.identity);
 C(!gh_game_effects_register_2ad_00305758(effects,effect));
 gh_enemy_manager_remove deferred_remove={0};
 C(!gh_enemy_ems_remove_00290770(owner,&deferred_remove,old_handle,se,&removed,&pc)&&removed);
 /* The mode3 adapter receives the original aged deletion-flag precondition. */
 memcpy(old_live.actor->view.bytes+0x250,&(uint32_t){word(stable_bytes+0x250)|0xa0000000u},4);
 C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_hitarea_object deferred_area;int area_created;
 C(!gh_hitarea_object_create_001fe218(init,&old_live.actor->view,0,&deferred_area,&area_created,&pc)&&area_created);
 gh_actor_motion_status deferred_status=gh_enemy_ems_defer_2ad_mode3(owner,&deferred,
   old_handle,NULL,&retire_bindings,&pc);
 printf("deferred2AD after emittermask%08x esp%08x\n",word(emit+0x26000),word(esp+0x100000));
 printf("deferred2AD handoff status%d pc%08x stage%u original%u\n",deferred_status,pc,deferred.stage,deferred.retirement.stage);
 C(!deferred_status&&!pc&&deferred.stage==2);
 void *old_registered=NULL;
 C(gh_room_object_lookup(&pools,old_handle,GH_ROOM_OBJECT_ENEMY,&deferred,&old_registered)==GH_POOL_BOUNDS);
 C(!move_list->count&&!actor_list->count&&!gh_enemy_ems_lookup(owner,old_handle));
 gh_enemy_retained_backing retained_backing;
 C(!gh_enemy_ems_deferred_2ad_view(owner,&deferred,&retained_backing)&&
   retained_backing.actor==stable_view&&retained_backing.actor->bytes==stable_bytes&&
   retained_backing.model==stable_model&&stable_model->ready&&stable_model->parts[0].bytes==stable_part);
 for(unsigned emitter_index=0;emitter_index<3;++emitter_index){
   gh_effect_emitter_view retained_emitter;float retained_matrix[16];
   C(!gh_effect_create_emitter_at(effects,emitter_index,&retained_emitter)&&
     retained_emitter.actor==stable_view&&retained_emitter.model==stable_model&&
     retained_emitter.part==stable_model->parts&&gh_effect_emad_emitter_is_bound(effects,&retained_emitter));
   C(!gh_effect_node_world_matrix_native(effects,1,emitter_index,retained_emitter.serial,
     retained_matrix,GH_STATIC_BINARY32_REFERENCE,&pc));
 }
 size_t held_bytes=gh_heap_used(heap);int collected=1;
 C(!gh_enemy_ems_collect_deferred_2ad(owner,&deferred,&collected,&pc)&&!collected&&!pc&&gh_heap_used(heap)==held_bytes);
 C(!gh_enemy_ems_defer_2ad_mode3(owner,&deferred,old_handle,NULL,&retire_bindings,&pc)&&gh_heap_used(heap)==held_bytes);
 gh_enemy_retire_bindings wrong_bindings=retire_bindings;wrong_bindings.release_sound_slot=NULL;
 C(gh_enemy_ems_defer_2ad_mode3(owner,&deferred,old_handle,NULL,&wrong_bindings,&pc)==GH_ACTOR_MOTION_ARGUMENT);
 C(gh_enemy_ems_defer_2ad_mode3(owner,&deferred,old_handle+1,NULL,&retire_bindings,&pc)==GH_ACTOR_MOTION_ARGUMENT);
 gh_enemy_deferred_2ad fake_complete={.owner=owner,.handle=old_handle,.stage=3};
 fake_complete.identity=&fake_complete;
 C(gh_enemy_ems_collect_deferred_2ad(owner,&fake_complete,&collected,&pc)==GH_ACTOR_MOTION_ARGUMENT);
 C(gh_heap_used(heap)==held_bytes&&stable_model->ready&&stable_model->parts[0].bytes==stable_part);

 gh_enemy_deferred_2ad alias=deferred;
 C(gh_enemy_ems_deferred_2ad_view(owner,&alias,&retained_backing)==GH_ACTOR_MOTION_ARGUMENT);
 C(gh_enemy_ems_collect_deferred_2ad(owner,&alias,&collected,&pc)==GH_ACTOR_MOTION_ARGUMENT);
 C(gh_enemy_ems_release_native(&owner,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x30f5a0&&owner);
 gh_enemy_ems_set_call next_generation={0};gh_game_title_player *next_actor=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&next_generation,63,&next_actor,&pc)&&next_actor);
 uint32_t next_handle;
 C(!gh_enemy_ems_handle_for_actor(owner,next_actor,&next_handle)&&next_handle!=old_handle);
 gh_enemy_ems_live next_live;
 C(!gh_enemy_ems_live_at(owner,next_handle,&next_live)&&next_live.physical_row==8&&
   next_live.actor!=old_live.actor&&next_live.model!=stable_model);
 C(!gh_enemy_ems_deferred_2ad_view(owner,&deferred,&retained_backing)&&
   retained_backing.actor==stable_view&&retained_backing.model==stable_model);
 unsigned next_esp=0;
 C(!gh_game_effect_sweep_003062a8(&tail_bindings.effect.storage,&next_esp,0,0xd7,0,&pc));
 effect_move=(gh_game_effects_frame){0};
 for(unsigned frame=0;frame<12&&!collected;++frame){
   C(!gh_game_effects_frame_update_0030f228(&effect_move,&effect_frame));
   gh_actor_motion_status collection=gh_enemy_ems_collect_deferred_2ad(owner,&deferred,&collected,&pc);
   printf("deferred2AD collect frame%u status%d pc%08x collected%d\n",frame,collection,pc,collected);
   C(!collection&&!pc);
 }
 C(collected&&deferred.stage==3&&next_live.model->ready&&next_actor->view.bytes&&
   !gh_enemy_ems_live_at(owner,next_handle,&next_live));
 held_bytes=gh_heap_used(heap);
 C(!gh_enemy_ems_collect_deferred_2ad(owner,&deferred,&collected,&pc)&&collected&&!pc&&gh_heap_used(heap)==held_bytes);
 C(gh_enemy_ems_deferred_2ad_view(owner,&deferred,&retained_backing)==GH_ACTOR_MOTION_ARGUMENT);
 /* The newer generation also uses its actual original prefix, with no FX
  * borrowers now: this exercises the immediate-completion lane separately. */
 gh_enemy_manager_remove next_remove={0};
 C(!gh_enemy_ems_remove_00290770(owner,&next_remove,next_handle,se,&removed,&pc)&&removed);
 memcpy(next_actor->view.bytes+0x250,&(uint32_t){word(next_actor->view.bytes+0x250)|0xa0000000u},4);
 gh_enemy_deferred_2ad next_deferred={0};
 C(!gh_enemy_ems_defer_2ad_mode3(owner,&next_deferred,next_handle,NULL,&retire_bindings,&pc)&&
   next_deferred.stage==3);
 C(!gh_enemy_ems_collect_deferred_2ad(owner,&next_deferred,&collected,&pc)&&collected&&!pc);
 C(!gh_enemy_ems_release_native(&owner,&pc)&&!owner);
 C(!gh_game_effects_release_2ad_00305778(effects,effect));
 gh_effect_create_forget_on_owner_destroy(effects);
 C(!gh_scene_dynamic_release(&deferred_dynamic)&&!gh_collision_pairs_release(&deferred_pairs));
 gh_hitarea_detach_after_pool_reset(init);
 puts("PASS owned2AD stable view/model/part retirement, real registry+EMS row reuse, live-FX no-free, normal effect drain and idempotent collect");
 C(!check_stage3_ems(disc,elf,elf_size,cockpit,0x300,0)&&!check_stage3_ems(disc,elf,elf_size,cockpit,0x300,1)&&
   !check_stage3_ems(disc,elf,elf_size,cockpit,0x304,0));
 gh_se_voice_destroy(se);gh_audio_registry_destroy(audio);
 C(!gh_game_cockpit_destroy(cockpit)&&!gh_id_runtime_destroy(runtime));
 C(!gh_scene_actors_reset_0012e800(&tables));
 free(elf);free(id);free(language_data);
 C(!gh_enemy_entry_abort_prefix(&entry)&&!move_list->count&&!actor_list->count&&!init->enemy_top);
 gh_game_objects_destroy(room_objects);gh_game_objects_destroy(root_objects);free(init);
 C(!gh_game_room_pools_release(&pools));
 free(effects);free(emit);free(esp);free(core);
 resource.file_extent=0x10;
 C(gh_enemy2ad_effect_data(&resource,&effect)==GH_EFFECT_BOUNDS);
 C(!gh_game_title_player_release(&actor)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(resource_data);free(room_data);gh_disc_close(disc);
 puts("PASS actual R105 row8 stamp63 and 02AD constructor/effect resource");
 return 0;
}
