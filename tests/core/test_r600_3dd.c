#include "game_om309.h"
#include "game_scene_at_geometry.h"
#include "game_om30a.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include "game_om041c.h"
#include "r003_flags.h"
#include "id_layout_rotation.h"
#include "game_om35d.h"
#include "game_om35a.h"
#include "game_om35ef.h"
#include "game_om359.h"
#include "game_player_targets.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_om324.h"
#include "game_om310.h"
#include "game_actor_model_nodes.h"
#include <math.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
#include "game_dynamic_corners.h"
#include "game_scene_dynamic_geometry.h"
/* Actual R302 four placed cOmItem rows; no synthetic runtime drop owner. */
typedef struct {gh_effect_create_bindings bindings;unsigned calls;int block;} r600_pan_probe;
static gh_object_step_status r600_pan_sparkle(void *opaque,const gh_actor_model *model,
 const uint32_t position[3],uint32_t yaw,uint32_t *pc)
{
 r600_pan_probe *p=opaque;const gh_om_object *o=gh_om_registered_model_owner(model,NULL);
 C(o&&gh_om_placed_item_class(o,0x600)&&!o->runtime_created&&!yaw&&!memcmp(position,model->root.alias_f0,12));
 if(p->block){*pc=0x306838;return GH_OBJSTEP_UNSUPPORTED;}
 gh_effect_create_call call={0};C(!gh_effect_create_om_sparkle_begin_00306838(&call,position)&&
   call.request.bank==0&&call.request.index==0x1b&&call.request.mode==-1&&call.request.selector==-1&&!call.request.actor);
 gh_effect_create_bindings bindings=p->bindings;bindings.model=model;
 gh_effect_status status=gh_game_effect_create_00306528(&call,&bindings);
 if(status)fprintf(stderr,"R302 sparkle status%d pc%X stage%u\n",status,call.frontier,call.stage);
 C(!status&&call.complete&&call.original_return==1&&call.count==3&&call.slot==3*p->calls+2);
 for(unsigned i=0;i<3;i++){gh_effect_emitter_view emitter;C(!gh_effect_create_emitter_at(p->bindings.storage.effects,call.slot-2+i,&emitter)&&
   emitter.initialized&&!emitter.actor&&!emitter.selector&&emitter.serial&&emitter.record.bytes);}
 p->calls++;*pc=0;return GH_OBJSTEP_OK;
}
static void check_r600_pans(gh_disc*disc,const uint8_t*elf,size_t elf_size)
{
 size_t rn;uint8_t*raw=load(disc,"st6/r600.dat",&rn);uint8_t *files[3];size_t sizes[3];
 const unsigned indices[]={3,3,3},kinds[]={0x3dd,0x3db,0x3dc};
 const char *paths[]={"om/omdd.dat","om/omdb.dat","om/omdc.dat"};
 gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==16&&placement.version==3);
 gh_om_placement_record rows[3];uint8_t component_rows[2][64];
 for(unsigned i=0;i<3;i++){
  C(!gh_om_scene_record_at(&placement,indices[i],rows+i)&&rows[i].type==0x3dd&&!w(rows[i].bytes+0x20));
  if(i){memcpy(component_rows[i-1],rows[i].bytes,64);component_rows[i-1][0x24]=(uint8_t)kinds[i];rows[i].bytes=component_rows[i-1];rows[i].type=(uint16_t)kinds[i];}
 }
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x600,&state)&&!gh_room_state_select_002bebc8(&prepare,0x600,0,&room_state));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added;for(unsigned i=0;i<3;i++){files[i]=load(disc,paths[i],sizes+i);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],sizes[i],&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],sizes[i]));}
 gh_boot_work work={0};work.room=0x600;memcpy((uint8_t*)&work+0x610,&(uint16_t){0xffff},2);gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&pc)&&!gh_game_object_pool_reset_001fdea8(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int present;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&present,&pc)&&present);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment environment={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},saved[GH_CORE_SAVE_BYTES]={0};
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));
 r600_pan_probe probe={.bindings={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects},.work=&work,.random=&hitstate->random,.atan_coeff=envelope.atan_coeff}};
 gh_om_initializer_bindings init={.save={save,sizeof(save)},.room_state=&room_state,.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,3));const gh_game_mt initial_mt=hitstate->random;
 for(unsigned i=0;i<3;i++){C(!gh_om_factory_create_record(&factory,rows+i,&original)&&original&&factory.count==i+1&&serial==i+1);}
 C(!memcmp(&initial_mt,&hitstate->random,sizeof(initial_mt)));
 const uint32_t healthy=100u*0x10001u;memcpy(player.bytes+0x548,&healthy,4);const float far_position[3]={200,0,200};memcpy(player.alias_f0,far_position,12);
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.break_effect=r600_pan_sparkle,.context=&probe};
 for(unsigned i=0;i<3;i++){
  gh_om_object *o=factory.objects+i;gh_actor_model *m=&o->initialization->model;uint8_t *bytes=o->view.bytes;
  C(o->stage==7&&o->registered&&o->acquired&&!o->runtime_created&&o->view.size==0x690&&o->initialization->stage==4&&
    o->view.original_vtable214==0x429b88&&w(bytes+0x4ac)==0x4298b0&&m->native_identity==m&&m->ready&&m->parts_ready&&
    !o->initialization->hitarea_created&&w(bytes+0x560)==0xffff&&!w(bytes+0x670)&&
    w(bytes+0x110)==0x3fc00000u&&w(bytes+0x114)==0x3fc00000u&&w(bytes+0x118)==0x3fc00000u&&(w(bytes+0x5b8)&8u)&&(w(bytes+0x5b0)&0x20u)&&(bytes[0x676]&3)==3&&
    !memcmp(o->view.alias_f0,rows[i].bytes,12)&&!memcmp(bytes+0x538,rows[i].bytes+0x30,8)&&!memcmp(save,saved,sizeof(save))&&
    gh_om_placed_item_class(o,0x600)&&!gh_om_currency_item(o,0x600)&&!gh_om_placed_currency_value(0x600,kinds[i])&&gh_om_retire_entry(kinds[i])==0x1c00c8);
  gh_object_move_request q={.handle=o->handle,.original_entry=0x1c0378,.actor=o->view};
  for(unsigned bad=0;bad<9;bad++){
   gh_om_frame_state denied={0};gh_object_move_request wrong=q;gh_om_placement_record record=o->source;const uint16_t old_room=work.room;
   if(!bad)wrong.handle+=100;if(bad==1)wrong.original_entry=0x1c0678;if(bad==2)bytes[0x214]^=1;
   if(bad==3)o->resource.source.generation++;if(bad==4)m->native_identity=NULL;if(bad==5)bytes[0x2fe]^=1;
   if(bad==6)bytes[0x560]^=1;if(bad==7)bytes[0x5b0]^=0x20;if(bad==8)o->source.type=0x3e3;
   uint8_t copy[0x690];memcpy(copy,bytes,sizeof(copy));const size_t used=gh_heap_used(heap);const gh_game_mt mt=hitstate->random;
   C(gh_om_frame_move(&denied,&factory,&wrong,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&!denied.bound&&
     used==gh_heap_used(heap)&&!memcmp(&mt,&hitstate->random,sizeof(mt))&&!memcmp(copy,bytes,sizeof(copy)));
   if(bad==2)bytes[0x214]^=1;if(bad==3)o->resource.source.generation--;if(bad==4)m->native_identity=m;
   if(bad==5)bytes[0x2fe]^=1;if(bad==6)bytes[0x560]^=1;if(bad==7)bytes[0x5b0]^=0x20;o->source=record;work.room=old_room;
  }
  if(i==0){
   /* R600 pan001 assignment runs after OMS Init, before the first ordinary Move. */
   const uint32_t treasure_id=0xa50;memcpy(bytes+0x560,&treasure_id,4);
   for(unsigned bad=0;bad<3;bad++){
    const uint32_t old=w(bytes+0x560);const uint16_t old_room=work.room;const gh_game_mt mt=hitstate->random;
    if(!bad)bytes[0x560]^=1;if(bad==1)work.room=0x206;if(bad==2)o->source.type=0x3e1;
    uint8_t copy[0x690];memcpy(copy,bytes,sizeof(copy));const size_t used=gh_heap_used(heap);gh_om_frame_state denied={0};
    C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&!denied.bound&&
      !memcmp(&mt,&hitstate->random,sizeof(mt))&&used==gh_heap_used(heap)&&!memcmp(copy,bytes,sizeof(copy)));
    memcpy(bytes+0x560,&old,4);work.room=old_room;o->source.type=0x3dd;
   }
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,&environment)&&!gh_om_frame_bind_runtime(&frame,&runtime));
  const unsigned before_calls=probe.calls;const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const int rounding=fegetround();
  for(unsigned tick=0;tick<80;tick++){
   C(!fesetround(modes[tick/20]));if(tick)C(!gh_om_frame_next_call(&frame));
   if(tick==2){probe.block=1;const gh_game_mt paused=hitstate->random;
    C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x306838&&!frame.complete&&
      !memcmp(&paused,&hitstate->random,sizeof(paused))&&probe.calls==before_calls);probe.block=0;}
   gh_object_step_status result=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(result)fprintf(stderr,"R600 item%u tick%u status%d pc%X phase%u\n",i,tick,result,pc,frame.phase);
   C(!result&&frame.complete&&fegetround()==modes[tick/20]&&!memcmp(save,saved,sizeof(save))&&!memcmp(o->view.alias_f0,rows[i].bytes,12));
  }C(!fesetround(rounding)&&probe.calls==before_calls+2&&bytes[0x2f6]==3);
  /* New placed class grants neither a currency payout nor the old close pickup. */
  C(gh_om_r101_item_collect_001c24e8(o->initialization)==GH_PLACE_UNSUPPORTED);
 }
 /* The class extension never grants R600 currency. Keep the actual R101
  * currency rows and constructor qualified only for their existing payouts. */
 size_t money_size;uint8_t *money_raw=load(disc,"st1/r101.dat",&money_size);gh_bundle money_room;gh_bundle_entry money_oms;
 C(!gh_bundle_open(money_raw,money_size,&money_room)&&!gh_bundle_find(&money_room,"OMS",0,&money_oms));
 gh_om_scene_placements money={0};C(gh_om_scene_bind_001c3cb8(&money,&money_oms,&original)==GH_PLACE_UNSUPPORTED);unsigned currencies=0;
 for(unsigned i=0;i<money.count;i++){gh_om_placement_record r;C(!gh_om_scene_record_at(&money,i,&r));if(r.type<0x3d3||r.type>0x3d5)continue;
  uint8_t raw_item[0x690]={0};gh_om_object item={.source=r};C(!gh_om_r101_item_construct_001c0068(raw_item,sizeof(raw_item),&item.view));
  const uint16_t actual=(uint16_t)r.type;memcpy(raw_item+0x2fe,&actual,2);
  C(gh_om_currency_item(&item,0x101)&&gh_om_placed_item_class(&item,0x101)&&!gh_om_currency_item(&item,0x600)&&
    !gh_om_placed_item_class(&item,0x600)&&gh_om_placed_currency_value(0x101,r.type)==(r.type==0x3d5?1000u:200u));currencies++;
 }C(currencies);free(money_raw);
 const gh_game_mt expected=initial_mt;
 C(probe.calls==6&&!memcmp(&expected,&hitstate->random,sizeof(expected)));
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects=probe.bindings.storage};
 for(unsigned i=0;i<3;i++){gh_om_object *o=factory.objects+i;gh_actor_model *m=&o->initialization->model;uint32_t flags=w(o->view.bytes+0x250)|0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);
  gh_om300_full_retirement retired={0};C(!gh_actor_model_sound_borrow(m));
  C(gh_om_retire_0030f8b0(&retired,&rb,o->handle)!=GH_POOL_OK&&retired.frontier==0x1496c0&&m->ready&&o->registered);C(!gh_actor_model_sound_return(m));
  const uint32_t foreign_pointer=1;memcpy(o->view.bytes+0x680,&foreign_pointer,4);
  C(gh_om_retire_0030f8b0(&retired,&rb,o->handle)==GH_POOL_UNSUPPORTED&&retired.frontier==0x1fe148&&m->ready&&o->registered);
  const size_t paused_used=gh_heap_used(heap);C(gh_om_retire_0030f8b0(&retired,&rb,o->handle)==GH_POOL_UNSUPPORTED&&retired.frontier==0x1fe148&&gh_heap_used(heap)==paused_used);
  memset(o->view.bytes+0x680,0,4);
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(status)fprintf(stderr,"R302 retire%u status%d pc%X\n",i,status,retired.frontier);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired&&foreign.bytes[0x49]&&!tables.pending_actor_count&&gh_collision_solid_units_empty(&solids));
 }
 C(!memcmp(&expected,&hitstate->random,sizeof(expected))&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll));
 C(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);
 C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&pc)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&pc)&&!gh_game_object_pool_release_001fdfa8(hitstate,&pc)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 for(unsigned i=0;i<3;i++)free(files[i]);free(raw);
 puts("PASS R600 genuineOMS3 pan001/3DD + explicitDB/DC copied-row components: original fixed1.5/action0/noHitArea,240coldMoves/4roundmodes/6CORE1B/18emitters/zeroMT,fullmode3/foreignowner/heap0; pickup/currency unchanged");
}
int main(int argc,char**argv){C(argc==3);gh_disc*d;C(!gh_disc_open(argv[1],&d));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n&&!fclose(f));check_r600_pans(d,elf,(size_t)n);gh_disc_close(d);free(elf);return 0;}
