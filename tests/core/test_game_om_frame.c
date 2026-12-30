#include "game_om_initialize.h"
#include "game_om359.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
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
static void put(uint8_t*p,uint32_t n){memcpy(p,&n,4);}static void sethalf(uint8_t*p,uint16_t n){memcpy(p,&n,2);}static unsigned h(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static void half_checks(void){const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<4;mode++){C(!fesetround(modes[mode]));for(unsigned n=0;n<65536;n++){unsigned e=(n>>10)&31,m=n&1023;long double exact=e?ldexpl(1+(long double)m/1024,(int)e-15):ldexpl((long double)m,-24);float v=(float)exact;if(n&0x8000)v=-v;uint32_t expected;memcpy(&expected,&v,4);C(gh_om_half_bits_00156488((uint16_t)n)==expected);}}C(!fesetround(FE_TONEAREST));}
static gh_actor_motion_status record_door_open(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier)
{
 unsigned *calls=context;
 C(request->model&&request->actor&&request->model->root.bytes==request->actor->bytes&&
   request->bank==2&&request->program==3&&!request->part);
 ++*calls;*handle=1;*frontier=0;
 return GH_ACTOR_MOTION_OK;
}
static void frame_checks(gh_om_factory*f,gh_boot_work*work,gh_scene_dynamic_owner*dynamic){
 for(unsigned oi=0;oi<3;oi++){
  gh_om_object*o=f->objects+oi;uint8_t*p=o->view.bytes;gh_om_frame_state state={0};gh_object_move_request q={.handle=o->handle,.original_entry=0x186928,.actor=o->view};uint32_t frontier,oldflags=w((uint8_t*)work+0x5d8);uint8_t before[0x8f0];memcpy(before,p,sizeof(before));put((uint8_t*)work+0x5d8,oldflags|0x20000000u);int rounding=fegetround(),exceptions=fetestexcept(FE_ALL_EXCEPT);
  C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete&&!memcmp(before,p,sizeof(before)));C(fegetround()==rounding&&fetestexcept(FE_ALL_EXCEPT)==exceptions);C(!gh_om_frame_next_call(&state));put((uint8_t*)work+0x5d8,oldflags);
  for(unsigned ni=0;ni<o->initialization->model.script.mesh_count;ni++){const gh_actor_node_packets*n;C(!gh_actor_model_packet_at(&o->initialization->model,ni,&n));put(n->node+0x38c,0x3fc00000);put(n->node+0x390,0xbfe00000);}
  gh_object_step_status e=gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(e)fprintf(stderr,"door%u status%d frontier%08X phase%u hitflags%X\n",oi,e,frontier,state.phase,w(o->initialization->hitarea.bytes+0x60));C(!e&&state.complete&&!frontier&&state.phase==8&&!(w(p+0x5b8)&0x10));C(fegetround()==rounding&&fetestexcept(FE_ALL_EXCEPT)==exceptions);C(!memcmp(p+0x490,o->view.alias_f0,12)&&!memcmp(p+0x5d0,p+0x100,12));
  for(unsigned ni=0;ni<o->initialization->model.script.mesh_count;ni++){const gh_actor_node_packets*n;C(!gh_actor_model_packet_at(&o->initialization->model,ni,&n));C(w(n->node+0x38c)==0x3f000000&&w(n->node+0x390)==0xbf400000);}
  memcpy(before,p,sizeof(before));C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!memcmp(before,p,sizeof(before)));
  uint8_t rawActors[3][GH_TITLE_PLAYER_BYTES]={{0}};gh_title_player_view actors[3];unsigned kinds[3]={0x300,0x1ff,0x200};for(unsigned i=0;i<3;i++){C(!gh_title_player_construct_00107e40(rawActors[i],sizeof(rawActors[i]),&actors[i]));sethalf(rawActors[i]+0x2fe,(uint16_t)kinds[i]);int inserted;C(!gh_scene_dynamic_sphere_contact_001311a0(dynamic,o->initialization->geometry_state.box,&actors[i],&inserted)&&inserted);}
  sethalf(p+0x630,0xffff);C(!gh_om_frame_contacts_001bd430(&state,&frontier)&&h(p+0x630)==0&&state.contact634==&actors[2]&&!w(p+0x634));gh_scene_dynamic_box_view v;C(!gh_scene_dynamic_box_view_at(dynamic,o->initialization->geometry_state.box,&v));for(unsigned k=0x34;k<0x58;k++)C(!v.bytes[k]);
  sethalf(p+0x630,7);int inserted;C(!gh_scene_dynamic_sphere_contact_001311a0(dynamic,o->initialization->geometry_state.box,&actors[0],&inserted)&&inserted);C(!gh_om_frame_contacts_001bd430(&state,&frontier)&&h(p+0x630)==7&&state.contact634==&actors[2]);C(!gh_om_frame_contacts_001bd430(&state,&frontier)&&!h(p+0x630)&&!state.contact634);
  sethalf(rawActors[0]+0x2fe,0x100);C(!gh_scene_dynamic_sphere_contact_001311a0(dynamic,o->initialization->geometry_state.box,&actors[0],&inserted)&&inserted);gh_scene_dynamic_forget_sphere_actor(dynamic,&actors[0]);memcpy(before,p,sizeof(before));C(gh_om_frame_contacts_001bd430(&state,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1bd468&&!memcmp(before,p,sizeof(before))&&w(v.bytes+0x54)==1);C(!gh_scene_dynamic_contacts_clear_001bd430(dynamic,o->initialization->geometry_state.box));
  /* Five consecutive contacts select the original opening side. The
   * actual Wait callback still honors the native door lock bit. */
  const uint32_t saved_flags=w(p+0x620);
  const uint32_t saved_target=w(p+0x640);
  const uint32_t saved_original=w(p+0x638);
  memcpy(actors[2].alias_f0,o->view.alias_f0,12);
  const float x=0.25f;
  memcpy(actors[2].alias_f0,&x,4);
  put(p+0x620,saved_flags&~3u);
  C(!gh_om_frame_next_call(&state));
  sethalf(p+0x630,4);
  C(!gh_scene_dynamic_sphere_contact_001311a0(dynamic,o->initialization->geometry_state.box,&actors[2],&inserted)&&inserted);
  C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete&&
     h(p+0x630)==5&&!w(v.bytes+0x54)&&(w(p+0x620)&1)&&p[0x2f5]==1&&w(p+0x638)==w(p+0x104));
  C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&h(p+0x630)==5);
  C(!gh_om_frame_next_call(&state));
  unsigned sound_calls=0; float rate=1.0f; gh_game_collision_solids solids={0};
  gh_om_frame_runtime runtime={.context=&sound_calls,.break_sound=record_door_open,
      .init=o->initialization->bindings->init,.canonical_rate=&rate,.solids=&solids};
  C(!gh_om_frame_bind_runtime(&state,&runtime));
  for(unsigned turn=0;p[0x2f5]==1&&turn<20;turn++){
   C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier));
   C(!gh_om_frame_next_call(&state));
  }
  C(sound_calls==1&&!p[0x2f5]&&w(p+0x104)==w(p+0x640));
  gh_object_opacity_environment environment={.init=runtime.init,.current_player=&actors[2],.player_binding_known=1};
  C(!gh_om_frame_bind_environment(&state,&environment));
  fenv_t saved_fixture_env;C(!feholdexcept(&saved_fixture_env)&&!fesetround(FE_TONEAREST));
  float hinge[3],closed_angle;memcpy(hinge,o->view.alias_f0,12);memcpy(&closed_angle,p+0x638,4);
  const float facing=closed_angle-1.5707964f;
  volatile float inside_x=hinge[0]+0.2f*sinf(facing);
  volatile float inside_z=hinge[2]+0.2f*cosf(facing);
  C(!fesetenv(&saved_fixture_env));
  const float inside[3]={inside_x,hinge[1],inside_z};
  memcpy(actors[2].alias_f0,inside,12);
  C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!p[0x2f5]&&(w(p+0x620)&1));
  C(!gh_om_frame_next_call(&state));
  const float outside[3]={hinge[0],20.0f,hinge[2]};
  memcpy(actors[2].alias_f0,outside,12);
  C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&p[0x2f5]==2&&!(w(p+0x620)&1));
  C(!gh_om_frame_next_call(&state));
  for(unsigned turn=0;p[0x2f5]==2&&turn<20;turn++){
   C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier));
   C(!gh_om_frame_next_call(&state));
  }
  C(sound_calls==2&&!p[0x2f5]&&w(p+0x104)==w(p+0x638));
  put(p+0x104,w(p+0x638));
  put(p+0x620,saved_flags);put(p+0x638,saved_original);put(p+0x640,saved_target);p[0x2f5]=0;
  C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!state.contact634&&!h(p+0x630));
  C(!gh_om_frame_next_call(&state));uint32_t hitFlags=w(o->initialization->hitarea.bytes+0x60);put(o->initialization->hitarea.bytes+0x60,hitFlags|1);C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete&&state.hit_index>=1&&w(p+0x54c)==0x40400000);put(o->initialization->hitarea.bytes+0x60,hitFlags);C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete);
 }
}

typedef struct {unsigned awards,calls,removed;int retry;uint16_t kind;} item_probe;
static gh_object_step_status item_award(void *opaque,gh_om_item_pickup *pickup,const gh_title_player_view *actor,uint32_t *frontier)
{
 item_probe *probe=opaque;C(h(actor->bytes+0x2fe)==probe->kind);++probe->calls;
 if(!pickup->stage){++probe->awards;pickup->stage=1;}
 if(probe->retry){*frontier=0x2cba48;return GH_OBJSTEP_UNSUPPORTED;}
 pickup->stage=2;return GH_OBJSTEP_OK;
}
static gh_object_step_status item_remove_sound(void *opaque,gh_actor_model *model,uint32_t *frontier)
{item_probe *probe=opaque;C(model&&model->ready);++probe->removed;*frontier=0;return GH_OBJSTEP_OK;}

typedef struct {gh_om300_full_retirement state;gh_om300_retire_bindings bindings;unsigned calls;} item_retire_probe;
static gh_object_step_status item_trans_resolve(void *opaque,uint32_t handle,gh_title_player_view *out,uint32_t *frontier)
{item_retire_probe *p=opaque;*frontier=0;return gh_om_factory_object_view(p->bindings.factory,handle,out)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;}
static gh_object_step_status item_trans_destroy(void *opaque,const gh_object_trans_request *request,const gh_boot_work *work,uint32_t *frontier)
{
 (void)work;item_retire_probe *p=opaque;
 C(request->kind==GH_OBJECT_TRANS_DESTROY&&request->original_entry==0x1c00c8&&request->original_vtable==0x429b88&&
     !request->this_delta&&request->argument==3);++p->calls;
 const gh_room_pool_status status=gh_om_destroy_detached_mode3(&p->state,&p->bindings,request->handle,&request->actor,request->original_entry);
 *frontier=p->state.frontier;return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

static void runtime_pickup_room(gh_om_factory_bindings *binding,gh_om_initializer_bindings *initializer,
 gh_game_scene_tables *tables,gh_scene_dynamic_owner *dynamic,const gh_hitarea_shape_bindings *shapes,gh_game_init_state *init,uint16_t kind,uint16_t room)
{
 uint8_t *save=calloc(1,GH_CORE_SAVE_BYTES);C(save);
 for(unsigned i=0;i<128;i++)sethalf(save+0x28a+16*i,0xffff);
 gh_game_collision_solids solids={0};gh_collision_scroll_mutation scroll={0};
 initializer->save=(gh_core_save_view){save,GH_CORE_SAVE_BYTES};initializer->init=init;
 initializer->shapes=shapes;initializer->dynamic=dynamic;initializer->work->room=room;
 gh_om_factory factory={0};gh_object_resource_bindings resources={0};
 gh_om_factory_bindings b=*binding;b.resources=&resources;
 const size_t baseline=gh_heap_used(initializer->packet_heap);
 C(!gh_om_factory_bind(&factory,&b,4));gh_om_runtime_create create={0};gh_om_object *object=NULL;
 initializer->work->room=0x200;
 /* Shared classes accept this room, but a drop still requires selector FFFF. */
 const int shared = kind == 0x3e0 || kind == 0x3d8;
 C(gh_om_factory_create_0030fa98(&factory, &create, kind, shared ? 0 : 0xffff, &object) ==
       GH_PLACE_UNSUPPORTED &&
   !object && !create.bound && factory.frontier == 0x30fe68 && !factory.count &&
   gh_heap_used(initializer->packet_heap) == baseline);
 initializer->work->room=room;
 if(kind==0x3df&&room==0x103){
  /* 292990 passes the selected 3DF and selector FFFF to the
   * normal 312238 item path. Selector zero cannot create a drop. */
  C(gh_om_factory_create_0030fa98(&factory,&create,kind,0,&object)==GH_PLACE_UNSUPPORTED&&
    !object&&!create.bound&&!factory.count&&factory.frontier==0x30fe68&&gh_heap_used(initializer->packet_heap)==baseline);
  C(!gh_om_runtime_pickup_supported(0x104,kind));
 }
 C(!gh_om_factory_create_0030fa98(&factory,&create,kind,0xffff,&object)&&object&&object->registered&&object->view.size==0x690);
 const uint32_t handle=object->handle;const uint8_t serial=*b.factory_serial;
 C(!gh_om_factory_create_0030fa98(&factory,&create,kind,0xffff,&object)&&object->handle==handle&&*b.factory_serial==serial);
 int original;C(!gh_om_factory_initialize_runtime_item_001c0128(&factory,object,&original)&&original&&object->initialization->model.ready&&
     object->initialization->geometry.bytes&&object->initialization->texture.bytes&&h(save+0x28a)==room&&h(save+0x28c)==kind);
 C(gh_om_runtime_pickup_supported(room,kind)&&gh_om_runtime_pickup_supported(0x200,kind)==shared&&gh_om_runtime_pickup_supported(0x200,0x3d9));
 if((kind==0x3d8||kind==0x3df)&&room==0x103){
  C(object->runtime_kind==kind&&object->runtime_resource_id==UINT16_MAX&&object->item_kind==kind&&
    object->item_factory==&factory&&object->item_creator==0x316540&&object->item_constructor==0x1c0068&&
    object->view.original_vtable214==0x429b88&&object->view.original_kind4ac==0x4298b0);
  const gh_om_object *owner=NULL;
  C(gh_om_factory_runtime_item_owner(&factory,&object->view,kind,&owner)&&owner==object);
  gh_title_player_view other=object->view;
  other.alias_f0=NULL;
  C(!gh_om_factory_runtime_item_owner(&factory,&other,kind,&owner)&&!owner);
 }
 uint8_t *raw=object->view.bytes;
 if(kind==0x3e3)C(raw[0x531]==1&&h(raw+0x2fe)==kind&&!w(save+0x68));
 /* Component entry at original settled step3; real fall/proximity remains
  * an integration obligation. Collect removes the serial, not inventory. */
 raw[0x2f6]=3;
 C(!gh_om_r101_item_collect_001c24e8(object->initialization)&&raw[0x2f6]==4&&h(save+0x28a)==0xffff);
 C(gh_om_r101_item_collect_001c24e8(object->initialization)==GH_PLACE_UNSUPPORTED);
 if(kind==0x3e3)C(!w(save+0x68));
 float rate=1;item_probe probe={.retry=1,.kind=kind};
 gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.solids=&solids,.context=&probe,
     .scene_tables=tables,.award_item=item_award,.remove_sound=item_remove_sound};
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime));
 const gh_object_move_request move={.handle=handle,.original_entry=0x1c0378,.actor=object->view};uint32_t frontier;
 C(gh_om_frame_move(&frame,&factory,&move,initializer->work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&
     frontier==0x2cba48&&probe.awards==1&&probe.calls==1&&raw[0x2f6]==4);
 probe.retry=0;
 C(!gh_om_frame_move(&frame,&factory,&move,initializer->work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete&&
     probe.awards==1&&probe.calls==2&&raw[0x2f6]==5);
 C(!gh_om_frame_move(&frame,&factory,&move,initializer->work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&probe.calls==2);
 for(unsigned i=0;i<60&&!(w(raw+0x250)&0x80000000u);++i){
  C(!gh_om_frame_next_call(&frame));
  C(!gh_om_frame_move(&frame,&factory,&move,initializer->work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete);
 }
 C((w(raw+0x250)&0x80000000u)&&probe.removed==1&&probe.awards==1);
 item_retire_probe retire={.bindings={.factory=&factory,.tables=tables,.scroll=&scroll,.solids=&solids}};
 gh_game_object_step step={0};C(!gh_game_object_step_construct_002c53a8(&step,init));
 step.live_objects=(gh_object_move_bindings){.resolve=item_trans_resolve,.context=&retire,.elf=initializer->elf,.elf_bytes=initializer->elf_bytes};step.live_bound=1;
 const gh_object_trans_bindings trans={.invoke=item_trans_destroy,.context=&retire};C(!gh_game_object_step_bind_trans(&step,&trans));
 int erased=0;
 for(unsigned i=0;i<3;++i){
  const gh_object_step_status status=gh_object_live_trans_one_0030f650(&step,binding->pools,initializer->work,handle,&erased,&frontier);
  if(status)fprintf(stderr,"OMD8 Trans status%d frontier%08X phase%u prefix%u\n",status,frontier,step.trans_live_phase,retire.state.prefix.stage);
  C(!status&&erased==(int)(i==2)&&retire.calls==(unsigned)(i==2));
 }
 C(retire.state.stage==5&&!factory.objects[0].stage);
 void *gone=NULL;C(gh_room_object_lookup(binding->pools,handle,GH_ROOM_OBJECT_OM,&factory,&gone)==GH_POOL_BOUNDS);
 C(!gh_om_factory_release(&factory)&&gh_heap_used(initializer->packet_heap)==baseline);
 free(save);initializer->save=(gh_core_save_view){0};
 printf("PASS OM%X R%X creation, one award across sound retry and cleanup\n",kind,room);
}

static uint8_t *runtime_pickup_checks(gh_disc *disc,gh_om_factory_bindings *binding,gh_om_initializer_bindings *initializer,
 gh_game_scene_tables *tables,gh_scene_dynamic_owner *dynamic,const gh_hitarea_shape_bindings *shapes,gh_game_init_state *init,uint16_t kind,uint16_t room)
{
 C(kind==0x3d8||kind==0x3df||kind==0x3e0||kind==0x3e3);
 size_t bytes;uint8_t *resource=load(disc,kind==0x3d8?"om/omd8.dat":kind==0x3df?"om/omdf.dat":kind==0x3e3?"om/ome3.dat":"om/ome0.dat",&bytes);C(bytes&&(kind==0x3e0||bytes==(kind==0x3d8?10208u:kind==0x3e3?15456u:5472u)));
 gh_game_objects *global=binding->objects;int added;
 C(!gh_game_objects_add_pinned_001fece0(global,kind,resource,bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(global,kind,resource,bytes));
 runtime_pickup_room(binding,initializer,tables,dynamic,shapes,init,kind,room);
 if(kind==0x3d8){
  runtime_pickup_room(binding,initializer,tables,dynamic,shapes,init,kind,0x102);
  runtime_pickup_room(binding,initializer,tables,dynamic,shapes,init,kind,0x103);
 }
 if(kind==0x3df)runtime_pickup_room(binding,initializer,tables,dynamic,shapes,init,kind,0x103);
 if(kind==0x3df||kind==0x3d8)runtime_pickup_room(binding,initializer,tables,dynamic,shapes,init,kind,0x105);
 return resource;
}

static uint32_t parent35c_effect_clock(void *context){return ++*(uint32_t *)context;}
static gh_object_step_status parent35c_remove_probe(void *context,gh_actor_model *model,uint32_t *frontier)
{
 unsigned *calls=context;C(gh_om35c_registered_owner(model,NULL));++*calls;
 if(*calls==1){*frontier=0x2cbe18;return GH_OBJSTEP_UNSUPPORTED;}*frontier=0;return GH_OBJSTEP_OK;
}
static gh_object_step_status parent35c_trans_destroy(void *opaque,const gh_object_trans_request *request,const gh_boot_work *work,uint32_t *frontier)
{
 (void)work;item_retire_probe *probe=opaque;
 C(request->kind==GH_OBJECT_TRANS_DESTROY&&request->original_entry==0x1adbc0&&request->original_vtable==0x427f48&&!request->this_delta&&request->argument==3);++probe->calls;
 gh_room_pool_status status=gh_om_destroy_detached_mode3(&probe->state,&probe->bindings,request->handle,&request->actor,request->original_entry);
 *frontier=probe->state.frontier;return status?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}
static void check_r201_35c(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 fenv_t incoming;C(!fegetenv(&incoming));
 size_t rn,fn;uint8_t *raw=load(disc,"st2/r201.dat",&rn),*file=load(disc,"om/om5c.dat",&fn);gh_bundle room;
 C(!gh_bundle_open(raw,rn,&room));gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x201,&state)&&!gh_room_state_select_002bebc8(&prepare,0x201,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added=0;C(!gh_game_objects_add_pinned_001fece0(global,0x35c,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x35c,file,fn));
 gh_object_view pinned_parent;C(!gh_game_objects_find(global,0x35c,&pinned_parent));const int32_t parent_refs=pinned_parent.use_count;
 gh_boot_work work={0};gh_boot_work_system_start_0030b728(&work);work.room=0x201;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_collision_scroll_mutation scroll={0};
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));uint32_t pool_pc=0;C(!gh_hitarea_objects_construct_001fde00(init,&pool_pc)&&!gh_game_object_pool_reset_001fdea8(init));
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));sethalf(player.bytes+0x54a,100);
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings ib={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.player=&player,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};
 gh_om_factory_bindings fb={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.resources=&resources,.initializer=&ib};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&fb,4));gh_om_runtime_create create={0};gh_om_object *parent=NULL;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x35c,0xffff,&parent)&&create.complete&&parent&&serial==1&&factory.count==1);
 C(parent->allocation.bytes==0x630&&parent->view.original_vtable214==0x427f48&&!w(parent->view.bytes+0x620)&&!parent->initialization);
 C(!gh_om_factory_initialize_runtime_35c(&factory,parent));gh_om35c_state *s=(gh_om35c_state *)parent->initialization;gh_actor_model *model=&s->common.model;
 C(s->common.stage==4&&gh_om35c_registered_owner(model,NULL)==parent&&(w(parent->view.bytes+0x250)&0x10000)&&!(w(parent->view.bytes+0x5b8)&0x40)&&!w(parent->view.bytes+0x600));
 const size_t used=gh_heap_used(heap);put(parent->view.bytes+0x600,0x12345678);
 C(!gh_om_factory_initialize_runtime_35c(&factory,parent)&&w(parent->view.bytes+0x600)==0x12345678&&gh_heap_used(heap)==used&&serial==1);put(parent->view.bytes+0x600,0);
 C(!gh_om35c_set_arm_001ae5b0(parent,0,NULL,NULL,NULL)&&!gh_om35c_set_arm_001ae5b0(parent,2,parent,NULL,NULL));
 const uint32_t position[]={0x3d13dd98,0x40097f63,0x420302de,0x3f800000};memcpy(parent->view.alias_f0,position,16);put(parent->view.bytes+0x104,0x3fc90fdb);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 gh_object_opacity_environment env={.init=init,.camera=&camera,.current_player=&player,.player_binding_known=1};const float rate=0.5f;unsigned stops=0;
 gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.remove_sound=parent35c_remove_probe,.context=&stops,.solids=&solids};
 gh_object_move_request q={.handle=parent->handle,.actor=parent->view,.original_entry=0x1adc38};gh_om_frame_state frame={0};uint32_t frontier=0;
 C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
 const gh_game_mt before=init->random;
 const int modes[]={FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned call=0;call<3;call++){
  C(!fesetround(modes[call])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  gh_object_step_status status=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
  if(status)fprintf(stderr,"35C default call%u status%d pc%X phase%u\n",call,status,frontier,frame.phase);
  C(!status&&frame.complete&&frame.phase==8&&!parent->view.bytes[0x2f4]&&!parent->view.bytes[0x2f5]&&
    !parent->view.bytes[0x2f6]&&w(parent->view.bytes+0x5a8)==0x3e800000&&!memcmp(&before,&init->random,sizeof(before)));
  C(fegetround()==modes[call]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
  C(!gh_om_frame_next_call(&frame));
 }
 C(!fesetround(FE_TONEAREST)&&!feclearexcept(FE_ALL_EXCEPT));
 for(unsigned neg=0;neg<5;neg++){
  gh_om_frame_state denied={0};gh_object_move_request bad=q;
  if(!neg)parent->resource.source.generation++;if(neg==1)parent->view.bytes[0x214]^=1;if(neg==2)model->native_identity=NULL;if(neg==3)bad.handle++;if(neg==4)parent->registered=0;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.phase);
  if(!neg)parent->resource.source.generation--;if(neg==1)parent->view.bytes[0x214]^=1;if(neg==2)model->native_identity=model;if(neg==4)parent->registered=1;
 }
 /* Authored R201 mechanical pair: both real359 Init calls produce3/B FX;
  * no fabricated ready actors or substituted resource models. */
 size_t arm_bytes,core_bytes;uint8_t *arm_file=load(disc,"om/om59.dat",&arm_bytes),*core=load(disc,"etc/core.dat",&core_bytes);
 C(!gh_game_objects_add_pinned_001fece0(global,0x359,arm_file,arm_bytes,&added)&&added&&!gh_game_objects_set_file_extent(global,0x359,arm_file,arm_bytes));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_bytes,&room));
 gh_camera_envelope envelope={0};gh_effects_frame_globals globals={0};
 C(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&frontier)&&!gh_effects_frame_globals_from_elf(&globals,elf,elf_size));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&init->random,.atan_coeff=envelope.atan_coeff};
 gh_om_object *arms[2]={0};gh_om_runtime_create arm_create[2]={{0}};
 const uint32_t settings[]={1,3,1,0xb};
 for(unsigned i=0;i<2;i++){
  C(!gh_om_factory_create_0030fa98(&factory,arm_create+i,0x359,0xffff,arms+i)&&arms[i]);
  memcpy(arms[i]->view.bytes+0x9ec,settings,sizeof(settings));
  gh_scene_placement_status status=gh_om_factory_initialize_runtime_359(&factory,arms[i],&fx);
  if(status)fprintf(stderr,"35C arm%u Init%d pc%X\n",i,status,factory.frontier);
  C(!status&&((gh_om359_state *)arms[i]->initialization)->stage==17);
 }
 const float zero[4]={0,0,0,1},opposite[4]={0,0x1.921fb6p+1f,0,1};
 C(!gh_om35c_set_arm_001ae5b0(parent,0,arms[0],zero,zero)&&!gh_om35c_set_arm_001ae5b0(parent,1,arms[1],zero,opposite));
 C(w(parent->view.bytes+0x604)==arms[0]->handle&&w(parent->view.bytes+0x608)==arms[1]->handle);
 for(unsigned i=0;i<2;i++)C(w(arms[i]->view.bytes+0x9a0)==parent->handle&&w(arms[i]->view.bytes+0x9a4)==UINT32_MAX&&
   !memcmp(arms[i]->view.alias_f0,zero,12)&&!memcmp(arms[i]->view.bytes+0x100,zero,12));

 gh_game_action_buttons actions={0};gh_game_action_buttons_reset_001f72c0(&actions);const float full_rate=1;
 gh_om_frame_runtime attached_runtime={.init=init,.canonical_rate=&full_rate,.solids=&solids,.scene_tables=&tables,.action_buttons=&actions};
 gh_om_frame_state parent_frame={0},arm_frames[2]={{0}};gh_object_move_request arm_requests[2];
 C(!gh_om_frame_bind_runtime(&parent_frame,&attached_runtime)&&!gh_om_frame_bind_environment(&parent_frame,&env));
 for(unsigned i=0;i<2;i++){arm_requests[i]=(gh_object_move_request){.handle=arms[i]->handle,.actor=arms[i]->view,.original_entry=0x1aa188};C(!gh_om_frame_bind_runtime(arm_frames+i,&attached_runtime)&&!gh_om_frame_bind_environment(arm_frames+i,&env));}
 const gh_game_mt attached_rng=init->random;
 for(unsigned tick=0;tick<3;tick++){
  gh_object_step_status status=gh_om_frame_move(&parent_frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
  if(status)fprintf(stderr,"35C attached%u parent%d pc%X\n",tick,status,frontier);C(!status&&parent_frame.complete&&!parent->view.bytes[0x2f6]);
  C(!gh_om_frame_next_call(&parent_frame));
  for(unsigned i=0;i<2;i++){
   status=gh_om_frame_move(arm_frames+i,&factory,arm_requests+i,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(status)fprintf(stderr,"35C attached%u arm%u status%d pc%X\n",tick,i,status,frontier);C(!status&&arm_frames[i].complete);
   C(!memcmp(arms[i]->view.alias_f0,parent->view.alias_f0,12)&&!gh_om_frame_next_call(arm_frames+i));
  }
  C(!memcmp(&attached_rng,&init->random,sizeof(attached_rng)));
 }
 for(unsigned neg=0;neg<4;neg++){
  gh_om_frame_state denied={0};C(!gh_om_frame_bind_runtime(&denied,&attached_runtime)&&!gh_om_frame_bind_environment(&denied,&env));
  gh_om359_state *arm=(gh_om359_state *)arms[0]->initialization;
  if(neg==0)put(parent->view.bytes+0x604,arms[0]->handle+1);if(neg==1)arm->stage=16;
  if(neg==2)arm->common.model.native_identity=NULL;if(neg==3)arms[0]->resource.source.generation++;
  C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_ARGUMENT&&frontier==0x1ae630&&!denied.complete&&!memcmp(&attached_rng,&init->random,sizeof(attached_rng)));
  if(neg==0)put(parent->view.bytes+0x604,arms[0]->handle);if(neg==1)arm->stage=17;
  if(neg==2)arm->common.model.native_identity=&arm->common.model;if(neg==3)arms[0]->resource.source.generation--;
 }
 /* A real near tick advances only the original substate; aiming remains
  * a strict later boundary at1AE128. Then a far tick resets it as authored. */
 uint8_t saved_player[12];memcpy(saved_player,player.alias_f0,12);memcpy(player.alias_f0,parent->view.alias_f0,12);
 C(!gh_om_frame_move(&parent_frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&parent->view.bytes[0x2f6]==1&&!w(parent->view.bytes+0x610));
 C(!gh_om_frame_next_call(&parent_frame));memcpy(player.alias_f0,saved_player,12);
 C(!gh_om_frame_move(&parent_frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!parent->view.bytes[0x2f6]&&!memcmp(&attached_rng,&init->random,sizeof(attached_rng)));
 put(parent->view.bytes+0x600,0x20000000u); /* Real control flags, not a derived HitArea handle. */
 C(!gh_om_frame_bind_environment(&frame,&env));
 parent->view.bytes[0x2f4]=1;
 C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x2cbe18&&stops==1&&!(w(parent->view.bytes+0x250)&0x80000000u));
 C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete&&stops==2&&(w(parent->view.bytes+0x250)&0x80000002u)==0x80000002u&&!memcmp(&attached_rng,&init->random,sizeof(attached_rng)));
 C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&stops==2);
 const uint32_t handle=parent->handle;
 item_retire_probe retire={.bindings={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids}};
 gh_game_object_step step={0};C(!gh_game_object_step_construct_002c53a8(&step,init));
 step.live_objects=(gh_object_move_bindings){.resolve=item_trans_resolve,.context=&retire,.elf=elf,.elf_bytes=elf_size};step.live_bound=1;
 const gh_object_trans_bindings trans={.invoke=parent35c_trans_destroy,.context=&retire};C(!gh_game_object_step_bind_trans(&step,&trans));
 int erased=0;for(unsigned tick=0;tick<3;tick++){
  gh_object_step_status status=gh_object_live_trans_one_0030f650(&step,&pools,&work,handle,&erased,&frontier);
  if(status)fprintf(stderr,"35C Trans tick%u status%d pc%X prefix%u\n",tick,status,frontier,retire.state.prefix.stage);
  C(!status&&erased==(int)(tick==2));
 }
 C(retire.calls==1&&retire.state.stage==5&&!factory.objects[0].stage);
 /* Original parent destructor leaves both registered children alive. */
 C(arms[0]->registered&&arms[1]->registered&&arms[0]->initialization->model.ready&&arms[1]->initialization->model.ready);
 for(unsigned i=0;i<2;i++){
  C(gh_om359_follow_001aade0((gh_om359_state *)arms[i]->initialization)==GH_PLACE_ARGUMENT);
  const unsigned modes[]={3,0xb,0xa};for(unsigned j=0;j<3;j++){unsigned slot=0;gh_effect_status released=gh_game_effect_release_00306200(&storage,&arms[i]->view,modes[j],2,&frontier,&slot);if(released)fprintf(stderr,"35C arm%u release%X status%d pc%X slot%u owner%d stage%u\n",i,modes[j],released,frontier,slot,gh_om359_registered_owner(&arms[i]->initialization->model,NULL)==arms[i],((gh_om359_state *)arms[i]->initialization)->stage);C(!released);}
 }
 gh_game_scene_aux aux={0};uint32_t clock=0;gh_game_effects_frame effects_frame={0};
 const gh_effects_frame_bindings effects_bind={.storage=storage,.work=&work,.init=init,.current_player=&player,.globals=&globals,.profile=&aux,.clock=parent35c_effect_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=&tables};
 for(unsigned tick=0;tick<6;tick++){
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&effects_frame,&effects_bind);
  if(status)fprintf(stderr,"35C child FX stop%u status%d pc%X\n",tick,status,effects_frame.frontier);C(!status);
 }
 for(unsigned i=0;i<2;i++){
  int refs=1;C(!gh_effect_create_actor_has_live_refs(effects,&arms[i]->view,&refs)&&!refs);
  put(arms[i]->view.bytes+0x250,0xa0000002u);gh_om300_full_retirement child_retire={0};gh_om300_retire_bindings rb=retire.bindings;rb.effects=storage;
  gh_room_pool_status status=gh_om_retire_0030f8b0(&child_retire,&rb,arms[i]->handle);
  if(status)fprintf(stderr,"35C child%u retire%d pc%X prefix%u\n",i,status,child_retire.frontier,child_retire.prefix.stage);C(!status&&child_retire.stage==5);
 }
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emitters);free(core);free(arm_file);
 C(!gh_om_factory_release(&factory));gh_object_view resource;C(!gh_game_objects_find(global,0x35c,&resource)&&resource.use_count==parent_refs);
 C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(init);free(raw);free(file);
 C(!fesetenv(&incoming));
 puts("PASS actual R201 runtime35C model/Init retry, three cold and three real paired idle frames, near/far handoff, five owner denials, sound retry, parent then both arms native mode3, pinned references preserved");
}

#include "game_item_lottery.h"
static void check_drop_selection(void)
{
  /* One stream, different arguments to the original 2923E8. The first
   * units for seeds 13, 8 and 4 are .7777, .8734 and .9670 respectively. */
  static const struct {
    unsigned seed, source, continues, difficulty;
    uint16_t original, previous, expected;
    unsigned consumed;
  } cases[] = {
      {13, GH_DROP_ENEMY, 3, 1, 0xffff, 0, 0x3c4, 1},   {13, GH_DROP_ENEMY, 3, 1, 0x9c1, 0, 0x3c3, 1},
      {13, GH_DROP_SCENERY, 3, 1, 0xffff, 0, 0x3e2, 1}, {13, GH_DROP_ENEMY, 4, 1, 0xffff, 0, 0x3e2, 1},
      {8, GH_DROP_ENEMY, 4, 2, 0xffff, 0, 0x3c4, 1},    {8, GH_DROP_SCENERY, 4, 2, 0xffff, 0, 0x3d7, 1},
      {4, GH_DROP_SCENERY, 3, 1, 0xffff, 0, 0x3d8, 1},  {4, GH_DROP_SCENERY, 4, 1, 0xffff, 0, 0x3d1, 2},
      {4, GH_DROP_ENEMY, 4, 1, 0x9c1, 0, 0x3d1, 2},     {4, GH_DROP_ENEMY, 4, 1, 0xffff, 0x3d1, 0x3c1, 3},
      {8, GH_DROP_ENEMY, 4, 0, 0xffff, 0, 0x3c1, 2},    {8, GH_DROP_SCENERY, 4, 0, 0xffff, 0x3c1, 0x3c1, 3},
      {8, GH_DROP_ENEMY, 3, 1, 0xffff, 0x3c4, 0x3c8, 2}};
  for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
    gh_game_mt actual;
    gh_game_mt_seed_0030f2b0(&actual, cases[i].seed);
    gh_game_mt expected = actual;
    uint32_t draw;
    for (unsigned j = 0; j < cases[i].consumed; ++j)
      C(!gh_game_mt_next_0030f348(&expected, &draw));
    uint16_t kind = 0x3e2;
    C(!gh_drop_finish_00292804(&actual, (gh_drop_source)cases[i].source, cases[i].original,
                               (uint16_t)cases[i].continues, cases[i].difficulty, cases[i].previous,
                               &kind));
    C(kind == cases[i].expected && !memcmp(&expected, &actual, sizeof actual));
  }
  C(gh_drop_recovery_kind(.55f) == 0x3c8 && gh_drop_recovery_kind(.85f) == 0x3d1 &&
    gh_drop_recovery_kind(.95f) == 0x3d0);
}

int main(int argc,char**argv){half_checks();C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));check_r201_35c(d,elf,en);size_t rn,fn;uint8_t*raw=load(d,"st1/r100.dat",&rn),*file=load(d,"om/om00.dat",&fn);gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements placement={0};int original;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);gh_om_placement_record first;C(!gh_om_scene_record_at(&placement,0,&first)&&first.type==0x300&&first.bytes[0x2d]==0);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x100,&state));gh_room_state room_state;C(!gh_room_state_select_002bebc8(&prepare,0x100,0,&room_state));gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));size_t baseline=gh_heap_used(heap);gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;C(!gh_game_objects_add_pinned_001fece0(global,0x300,file,fn,&added)&&!gh_game_objects_set_file_extent(global,0x300,file,fn));gh_boot_work work={0};uint8_t serial=0;uint32_t fog=0x123456;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.elf=elf,.elf_bytes=en};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init};const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,(size_t)en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));baseline=gh_heap_used(heap);gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint8_t foreign_raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view foreign_actor;C(!gh_title_player_construct_00107e40(foreign_raw,sizeof(foreign_raw),&foreign_actor));gh_hitarea_object foreign_unit;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&foreign_actor,0,&foreign_unit,&nonnull,&frontier)&&nonnull);uint32_t zero[3]={0};int index;C(!gh_hitarea_add_sphere_001fdaf0(&foreign_unit,&shapes,foreign_raw+0x80,zero,0x3e800000,&index,&frontier)&&index==0);const uint8_t*foreign_node;gh_collision_pair_shape foreign_shape;C(!gh_hitarea_node_at(&foreign_unit,0,&foreign_node,&foreign_shape));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,(size_t)en));
 check_drop_selection();
 for(unsigned mode=0;mode<4;mode++){init.init=NULL;init.shapes=NULL;init.dynamic=NULL;init.door_shared=NULL;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,69));/* Use originalrecord, sharedglobalresource load is present-state acquire, notfakeDVD. */gh_object_resource_bindings resources={0};factory.bindings.resources=&resources;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(gh_om_factory_create_record(&factory,&first,&original)==GH_PLACE_UNSUPPORTED&&!original&&factory.frontier==0x1fe218&&!factory.count);gh_om_object*o=factory.objects;C(o->initialization&&o->initialization->model.ready&&o->initialization->stage==3&&o->initialization->model.part_count==7&&o->initialization->model.script.mesh_count==2&&pools.blocks[0].used_count==7&&pools.blocks[1].used_count==2&&pools.vectors[0].count==1&&pools.vectors[3].count==1);uint8_t*p=o->view.bytes;C(w(p+0x5b8)==0x50&&(w(p+0x254)&0x88000000)==0x88000000&&w(p+0x4a8)==0x10000000&&(w(p+0x570)&0xffff)==0xffff&&w(p+0x574)==2&&w(p+0x3a8)==0x3f800000&&!p[0x140]&&!w(p+0x5e0)&&w(p+0x560)==0xffff);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);size_t used=gh_heap_used(heap);uint8_t serial_before=serial;C(gh_om_factory_create_record(&factory,&first,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fe218&&serial==serial_before&&gh_heap_used(heap)==used&&pools.blocks[0].used_count==7);init.init=hitstate;C(gh_om_factory_create_record(&factory,&first,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fd9d8&&o->initialization->hitarea_created&&o->initialization->stage==4&&o->initialization->hitarea.bytes[0x4a]);init.shapes=&shapes;init.dynamic=&dynamic;init.door_shared=&shared;C(!gh_om_factory_create_record(&factory,&first,&original)&&original&&factory.count==1&&o->initialization->stage==7&&tables.pending_actor_count==1);for(unsigned ri=1;ri<3;ri++){gh_om_placement_record record;C(!gh_om_scene_record_at(&placement,ri,&record)&&record.type==0x300&&!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==ri+1);}for(unsigned ri=0;ri<3;ri++){gh_om_object*door=factory.objects+ri;uint8_t*dp=door->view.bytes;C(!memcmp(door->view.alias_f0,door->source.bytes,12)&&!memcmp(dp+0x490,door->source.bytes,12)&&!memcmp(dp+0x100,door->source.bytes+0x10,12)&&!memcmp(dp+0x538,door->source.bytes+0x30,16)&&dp[0x2fd]==door->source.bytes[0x2f]&&w(dp+0x5b8)==0x54&&dp[0x624]==7&&!w(dp+0x628)&&(w(dp+0x548)&0xffff)==1&&(w(dp+0x54a)&0xffff)==1);for(unsigned part=1;part<7;part++)C((w(door->initialization->model.parts[part].bytes+0x154)&0x18)==0x18);C(door->initialization->geometry_state.box&&door->initialization->door_segments==dp+0x650);}C(tables.pending_actor_count==3&&pools.blocks[0].used_count==21&&pools.blocks[1].used_count==6);frame_checks(&factory,&work,&dynamic);gh_om_placement_record next;C(!gh_om_scene_record_at(&placement,3,&next)&&gh_om_factory_create_record(&factory,&next,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fe8a0&&factory.count==3);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);C(!gh_om_factory_release(&factory)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&!pools.vectors[0].count&&!pools.arenas[2].live_allocations&&gh_heap_used(heap)==baseline&&!tables.pending_actor_head&&!tables.pending_actor_count&&foreign_unit.bytes[0x4a]&&w(foreign_shape.record)==3);}
 uint8_t *omd8_resource=runtime_pickup_checks(d,&b,&init,&tables,&dynamic,&shapes,hitstate,0x3d8,0x100);
 uint8_t *omdf_resource=runtime_pickup_checks(d,&b,&init,&tables,&dynamic,&shapes,hitstate,0x3df,0x100);
 uint8_t *ome0_resource=runtime_pickup_checks(d,&b,&init,&tables,&dynamic,&shapes,hitstate,0x3e0,0x103);
 uint8_t *ome3_resource=runtime_pickup_checks(d,&b,&init,&tables,&dynamic,&shapes,hitstate,0x3e3,0x101);
 C(!gh_hitarea_shapes_abort_object(&foreign_unit,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign_unit,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier));free(hitstate);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));C(!fesetround(FE_TONEAREST));gh_game_objects_destroy(local);gh_game_objects_destroy(global);free(omd8_resource);free(omdf_resource);free(ome0_resource);free(ome3_resource);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(elf);free(file);free(raw);gh_disc_close(d);puts("PASS actualR100 threefirstdoorMove original186928/1BC0A0/contactconsume+clear/UVwrap/hierarchy/4FEnv/resume; actualR100 firstdoor300 real1B7118/1B6FB8 sharedOM00 fullmodel+flags,7sameparts/2nodes,4FEnv/stableprefix/references/abort; threecompleteactualdoors viarealHitAreaBox/dynamiclist/partgates/sourceplacement, foreignplayerShape preserved; nextclass303 realmissingresource1FE8A0");return 0;}
