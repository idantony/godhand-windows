#include "game_om_initialize.h"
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
 C(gh_om_factory_create_0030fa98(&factory,&create,kind,kind==0x3e0?0:0xffff,&object)==GH_PLACE_UNSUPPORTED&&!object&&factory.frontier==0x30fe68&&!factory.count);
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
 C(gh_om_runtime_pickup_supported(room,kind)&&gh_om_runtime_pickup_supported(0x200,kind)==(kind==0x3e0)&&gh_om_runtime_pickup_supported(0x200,0x3d9));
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

int main(int argc,char**argv){half_checks();C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));size_t rn,fn;uint8_t*raw=load(d,"st1/r100.dat",&rn),*file=load(d,"om/om00.dat",&fn);gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements placement={0};int original;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);gh_om_placement_record first;C(!gh_om_scene_record_at(&placement,0,&first)&&first.type==0x300&&first.bytes[0x2d]==0);gh_game_prepare prepare={0};uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x100,&state));gh_room_state room_state;C(!gh_room_state_select_002bebc8(&prepare,0x100,0,&room_state));gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));size_t baseline=gh_heap_used(heap);gh_stage_slots gs={0},rs={0};gh_game_objects*global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;C(!gh_game_objects_add_pinned_001fece0(global,0x300,file,fn,&added)&&!gh_game_objects_set_file_extent(global,0x300,file,fn));gh_boot_work work={0};uint8_t serial=0;uint32_t fog=0x123456;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.elf=elf,.elf_bytes=en};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init};const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,(size_t)en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));baseline=gh_heap_used(heap);gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};uint8_t foreign_raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view foreign_actor;C(!gh_title_player_construct_00107e40(foreign_raw,sizeof(foreign_raw),&foreign_actor));gh_hitarea_object foreign_unit;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&foreign_actor,0,&foreign_unit,&nonnull,&frontier)&&nonnull);uint32_t zero[3]={0};int index;C(!gh_hitarea_add_sphere_001fdaf0(&foreign_unit,&shapes,foreign_raw+0x80,zero,0x3e800000,&index,&frontier)&&index==0);const uint8_t*foreign_node;gh_collision_pair_shape foreign_shape;C(!gh_hitarea_node_at(&foreign_unit,0,&foreign_node,&foreign_shape));gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,(size_t)en));
 for(unsigned mode=0;mode<4;mode++){init.init=NULL;init.shapes=NULL;init.dynamic=NULL;init.door_shared=NULL;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,69));/* Use originalrecord, sharedglobalresource load is present-state acquire, notfakeDVD. */gh_object_resource_bindings resources={0};factory.bindings.resources=&resources;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(gh_om_factory_create_record(&factory,&first,&original)==GH_PLACE_UNSUPPORTED&&!original&&factory.frontier==0x1fe218&&!factory.count);gh_om_object*o=factory.objects;C(o->initialization&&o->initialization->model.ready&&o->initialization->stage==3&&o->initialization->model.part_count==7&&o->initialization->model.script.mesh_count==2&&pools.blocks[0].used_count==7&&pools.blocks[1].used_count==2&&pools.vectors[0].count==1&&pools.vectors[3].count==1);uint8_t*p=o->view.bytes;C(w(p+0x5b8)==0x50&&(w(p+0x254)&0x88000000)==0x88000000&&w(p+0x4a8)==0x10000000&&(w(p+0x570)&0xffff)==0xffff&&w(p+0x574)==2&&w(p+0x3a8)==0x3f800000&&!p[0x140]&&!w(p+0x5e0)&&w(p+0x560)==0xffff);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);size_t used=gh_heap_used(heap);uint8_t serial_before=serial;C(gh_om_factory_create_record(&factory,&first,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fe218&&serial==serial_before&&gh_heap_used(heap)==used&&pools.blocks[0].used_count==7);init.init=hitstate;C(gh_om_factory_create_record(&factory,&first,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fd9d8&&o->initialization->hitarea_created&&o->initialization->stage==4&&o->initialization->hitarea.bytes[0x4a]);init.shapes=&shapes;init.dynamic=&dynamic;init.door_shared=&shared;C(!gh_om_factory_create_record(&factory,&first,&original)&&original&&factory.count==1&&o->initialization->stage==7&&tables.pending_actor_count==1);for(unsigned ri=1;ri<3;ri++){gh_om_placement_record record;C(!gh_om_scene_record_at(&placement,ri,&record)&&record.type==0x300&&!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==ri+1);}for(unsigned ri=0;ri<3;ri++){gh_om_object*door=factory.objects+ri;uint8_t*dp=door->view.bytes;C(!memcmp(door->view.alias_f0,door->source.bytes,12)&&!memcmp(dp+0x490,door->source.bytes,12)&&!memcmp(dp+0x100,door->source.bytes+0x10,12)&&!memcmp(dp+0x538,door->source.bytes+0x30,16)&&dp[0x2fd]==door->source.bytes[0x2f]&&w(dp+0x5b8)==0x54&&dp[0x624]==7&&!w(dp+0x628)&&(w(dp+0x548)&0xffff)==1&&(w(dp+0x54a)&0xffff)==1);for(unsigned part=1;part<7;part++)C((w(door->initialization->model.parts[part].bytes+0x154)&0x18)==0x18);C(door->initialization->geometry_state.box&&door->initialization->door_segments==dp+0x650);}C(tables.pending_actor_count==3&&pools.blocks[0].used_count==21&&pools.blocks[1].used_count==6);frame_checks(&factory,&work,&dynamic);gh_om_placement_record next;C(!gh_om_scene_record_at(&placement,3,&next)&&gh_om_factory_create_record(&factory,&next,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fe8a0&&factory.count==3);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);C(!gh_om_factory_release(&factory)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&!pools.vectors[0].count&&!pools.arenas[2].live_allocations&&gh_heap_used(heap)==baseline&&!tables.pending_actor_head&&!tables.pending_actor_count&&foreign_unit.bytes[0x4a]&&w(foreign_shape.record)==3);}
 uint8_t *omd8_resource=runtime_pickup_checks(d,&b,&init,&tables,&dynamic,&shapes,hitstate,0x3d8,0x100);
 uint8_t *omdf_resource=runtime_pickup_checks(d,&b,&init,&tables,&dynamic,&shapes,hitstate,0x3df,0x100);
 uint8_t *ome0_resource=runtime_pickup_checks(d,&b,&init,&tables,&dynamic,&shapes,hitstate,0x3e0,0x103);
 uint8_t *ome3_resource=runtime_pickup_checks(d,&b,&init,&tables,&dynamic,&shapes,hitstate,0x3e3,0x101);
 C(!gh_hitarea_shapes_abort_object(&foreign_unit,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign_unit,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier));free(hitstate);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));C(!fesetround(FE_TONEAREST));gh_game_objects_destroy(local);gh_game_objects_destroy(global);free(omd8_resource);free(omdf_resource);free(ome0_resource);free(ome3_resource);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(elf);free(file);free(raw);gh_disc_close(d);puts("PASS actualR100 threefirstdoorMove original186928/1BC0A0/contactconsume+clear/UVwrap/hierarchy/4FEnv/resume; actualR100 firstdoor300 real1B7118/1B6FB8 sharedOM00 fullmodel+flags,7sameparts/2nodes,4FEnv/stableprefix/references/abort; threecompleteactualdoors viarealHitAreaBox/dynamiclist/partgates/sourceplacement, foreignplayerShape preserved; nextclass303 realmissingresource1FE8A0");return 0;}
