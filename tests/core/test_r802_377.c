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

#include "game_om382.h"
typedef struct {gh_effect_create_bindings bindings;unsigned calls;int block;} r802_377_probe;
static gh_object_step_status r802_377_sparkle(void*opaque,const gh_actor_model*model,const uint32_t position[3],uint32_t yaw,uint32_t*pc)
{
 r802_377_probe*p=opaque;const gh_om_object*o=gh_om_registered_model_owner(model,NULL);C(o&&!o->runtime_created&&gh_om_ground_weapon_kind(o->source.type)&&o->source.index==31&&model->work->room==0x802&&!yaw&&!memcmp(position,model->root.alias_f0,12));
 C(gh_om_placed_ground_sparkle(model,position,yaw));
 uint32_t wrong[3];memcpy(wrong,position,12);wrong[0]^=1;C(!gh_om_placed_ground_sparkle(model,wrong,0)&&!gh_om_placed_ground_sparkle(model,position,1));
 uint8_t *actor=o->view.bytes;const uint8_t mode=actor[0x2f6];actor[0x2f6]=3;C(!gh_om_placed_ground_sparkle(model,position,0));actor[0x2f6]=mode;
 uint16_t timer;memcpy(&timer,actor+0x56a,2);const uint16_t not_due=2;memcpy(actor+0x56a,&not_due,2);C(!gh_om_placed_ground_sparkle(model,position,0));memcpy(actor+0x56a,&timer,2);
 if(p->block){*pc=0x306838;return GH_OBJSTEP_UNSUPPORTED;}
 gh_effect_create_call call={0};C(!gh_effect_create_om_sparkle_begin_00306838(&call,position)&&call.request.bank==0&&call.request.index==0x1b&&call.request.mode==-1&&call.request.selector==-1&&!call.request.actor);
 gh_effect_create_bindings bindings=p->bindings;bindings.model=model;gh_effect_status status=gh_game_effect_create_00306528(&call,&bindings);if(status)fprintf(stderr,"363sparkle status%d pc%X\n",status,call.frontier);C(!status&&call.complete&&call.original_return==1&&call.count==3&&call.slot==3*p->calls+2);
 for(unsigned i=0;i<3;i++){gh_effect_emitter_view emitter;C(!gh_effect_create_emitter_at(p->bindings.storage.effects,call.slot-2+i,&emitter)&&emitter.initialized&&!emitter.actor&&!emitter.selector&&emitter.serial&&emitter.record.bytes);}p->calls++;*pc=0;return GH_OBJSTEP_OK;
}
static void check_r802_377(gh_disc*disc,const uint8_t*elf,size_t elf_size,unsigned room_id,unsigned expected,unsigned kind)
{
 char path[32];snprintf(path,sizeof(path),"st%x/r%03x.dat",room_id>>8,room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 size_t file_size;char resource_path[32];snprintf(resource_path,sizeof(resource_path),"om/om%02x.dat",kind&255);uint8_t *file=load(disc,resource_path,&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,kind,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file,file_size));
 gh_boot_work work={0};work.room=(int16_t)room_id;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.door_shared=&shared,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));const gh_game_mt before=hitstate->random;


 C(placement.version==3&&placement.count==34);gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,31,&row)&&row.type==0x377);
 uint8_t component_row[64];if(kind!=0x377){memcpy(component_row,row.bytes,64);component_row[0x24]=(uint8_t)kind;row.bytes=component_row;row.type=(uint16_t)kind;}
 init.shapes=NULL;C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&!original&&!factory.count&&serial==1&&factory.frontier==0x1fe0e8);const size_t paused_heap=gh_heap_used(heap);
 C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&!original&&!factory.count&&serial==1&&factory.frontier==0x1fe0e8&&gh_heap_used(heap)==paused_heap);init.shapes=&shapes;
 C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==1&&serial==1);
 gh_om_object*o=factory.objects;gh_om382_state*s=(gh_om382_state*)o->initialization;gh_actor_model*m=&s->common.model;uint8_t*p=o->view.bytes;
 C(gh_om_placed_ground_weapon(m)&&o->source.bytes==row.bytes&&!o->runtime_created&&o->view.size==0x790&&o->view.original_vtable214==0x42aa98&&s->common.stage==6&&s->hit_owned==3&&w(p+0x668)==(kind==0x379?90u:100u)&&w(p+0x2f4)==0x20000&&!memcmp(&before,&hitstate->random,sizeof(before)));
 for(unsigned h=0;h<2;h++){const uint8_t*node;gh_collision_pair_shape shape;C(!gh_hitarea_node_at(s->hit+h,0,&node,&shape)&&w(shape.record+0x1f0)==(h?0x3ecccccd:0x3e99999a)&&!(w(shape.record)&2));}
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&frontier));
 r802_377_probe probe={.bindings={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects},.work=&work,.random=&hitstate->random,.atan_coeff=envelope.atan_coeff}};
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.break_effect=r802_377_sparkle,.context=&probe};gh_object_move_request q={.handle=o->handle,.original_entry=0x1c9860,.actor=o->view};
 for(unsigned neg=0;neg<6;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
  if(neg==0)o->resource.source.generation++;if(neg==1)p[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)p[0x2fe]^=1;if(neg==4)bad.original_entry=0x186928;if(neg==5)bad.handle++;
  if(neg<4)C(!gh_om_placed_ground_weapon(m));
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
  if(neg==0)o->resource.source.generation--;if(neg==1)p[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)p[0x2fe]^=1;
 }
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};int rounding=fegetround();
 for(unsigned tick=0;tick<80;tick++){C(!fesetround(modes[tick/20]));if(tick)C(!gh_om_frame_next_call(&frame));
  if(!tick){probe.block=1;const gh_game_mt paused=hitstate->random;uint8_t prior[12];memcpy(prior,o->view.alias_f0,12);
   C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x306838&&!frame.complete&&!probe.calls&&!memcmp(&paused,&hitstate->random,sizeof(paused))&&!memcmp(prior,o->view.alias_f0,12));probe.block=0;
  }
  gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(moved)fprintf(stderr,"R802377 tick%u err%d pc%X special%u\n",tick,moved,frontier,frame.special_phase);C(!moved&&frame.complete&&fegetround()==modes[tick/20]&&w(p+0x2f4)==0x20000&&p[0x664]==1&&!memcmp(o->view.alias_f0,row.bytes,4)&&!memcmp(o->view.alias_f0+8,row.bytes+8,4)&&!memcmp(&before,&hitstate->random,sizeof(before)));
 }C(!fesetround(rounding)&&probe.calls==2);
 /* Newly admitted airborne landing tables remain an explicit frontier. */
 p[0x2f6]=0;gh_om_frame_state airborne={0};C(!gh_om_frame_bind_runtime(&airborne,&runtime)&&!gh_om_frame_bind_environment(&airborne,&env));const gh_game_mt air_mt=hitstate->random;uint8_t air_position[12];memcpy(air_position,o->view.alias_f0,12);
 C(gh_om_frame_move(&airborne,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c9b7c&&!airborne.complete);
 C(gh_om_frame_move(&airborne,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c9b7c&&!memcmp(&air_mt,&hitstate->random,sizeof(air_mt))&&!memcmp(air_position,o->view.alias_f0,12));p[0x2f6]=2;
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects=probe.bindings.storage};uint32_t flags=w(p+0x250)|0xa0000002u;memcpy(p+0x250,&flags,4);gh_om300_full_retirement retired={0};gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(status)fprintf(stderr,"R802377retire%d pc%X prefix%u\n",status,retired.frontier,retired.prefix.stage);C(!status&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll));C(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);printf("PASS %s kind%X: native Init/durability/substate2/dualGive,80R802terrainMoves/4roundmodes/2CORE1B/6emitters/noMT,firstsparkleRetry/6ownerrefusals/fullmode3/heap0\n",kind==0x377?"R802 actual row31":"explicit component copied row31",kind);
}
int main(int argc,char**argv){C(argc==3);FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n&&!fclose(f));gh_disc*disc;C(!gh_disc_open(argv[1],&disc));const unsigned kinds[]={0x377,0x375,0x376,0x378,0x379,0x37a};for(unsigned i=0;i<6;i++)check_r802_377(disc,elf,(size_t)n,0x802,1,kinds[i]);gh_disc_close(disc);free(elf);return 0;}
