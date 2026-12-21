/* OM314/354 and OL20/2D have one fragment and shared dynamic geometry.
 * OM314 additionally owns the original type2 hit box; OM354 does not. */
#include "game_om354.h"
#include "game_om_base.h"
#include "game_om_frame.h"
#include "game_actor_model_nodes.h"
#include <string.h>
#include <math.h>
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(uint8_t*p,size_t o,uint32_t n){memcpy(p+o,&n,4);}
static void vf0(uint8_t*p,size_t o){memset(p+o,0,12);put(p,o+12,0x3f800000);}

gh_scene_placement_status gh_om_single_door_construct(unsigned kind,void *data,size_t n,gh_title_player_view *out)
{
 if(!data||!out||(kind!=0x314&&kind!=0x354&&kind!=0x420&&kind!=0x42d&&kind!=0x423&&kind!=0x428))return GH_PLACE_ARGUMENT;
 if(n<0x6b0)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_door_construct_001bbeb8(data,n,out);if(e)return e;
 uint8_t *p=data;out->original_vtable214=kind==0x314?0x4241f0:kind==0x420?0x421e38:kind==0x42d?0x422770:kind==0x423?0x4220b0:kind==0x428?0x4223d0:0x427690;
 put(p,0x214,out->original_vtable214);for(unsigned j=0;j<5;j++)vf0(p,0x650+j*16);p[0x6a4]=0;
 return GH_PLACE_OK;
}
gh_scene_placement_status gh_om354_construct_001a8150(void *data,size_t n,gh_title_player_view *out)
{return gh_om_single_door_construct(0x354,data,n,out);}
static gh_scene_placement_status fail(gh_om_init_state*s,uint32_t pc,gh_scene_placement_status e)
{s->frontier=pc;return e;}

gh_scene_placement_status gh_om_single_door_initialize(gh_om_init_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||!b||!out||(o->source.type!=0x314&&o->source.type!=0x354&&o->source.type!=0x420&&o->source.type!=0x42d&&o->source.type!=0x423&&o->source.type!=0x428))return GH_PLACE_ARGUMENT;
 *out=0;int original=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(s,o,b,&original);
 if(e)return e;if(!original)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t *p=o->view.bytes;const int r601=o->source.type==0x423||o->source.type==0x428;
 const int hit_box=o->source.type==0x314||r601;
 /* OL20 17D488 stores the three dimensions before 1BD228. */
 const uint32_t size[3]={
  r601?0x400851ecu:hit_box?0x3fb9999au:o->source.type==0x420?0x3fe00000u:o->source.type==0x42d?0x3fd47ae1u:0x40200000u,
  r601?0x4071eb85u:hit_box?0x40400000u:o->source.type==0x420?0x40466666u:o->source.type==0x42d?0x408f0a3du:0x406ccccdu,
  0x3e4ccccd};
 const unsigned tail=hit_box?5u:3u;
 if(hit_box&&s->stage==3){
  if(!b->init)return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);
  uint32_t pc=0;int nonnull;gh_hitarea_status h=gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->hitarea,&nonnull,&pc);
  if(h)return fail(s,pc?pc:0x1fe218,h==GH_HITAREA_MEMORY?GH_PLACE_MEMORY:GH_PLACE_UNSUPPORTED);
  s->hitarea_created=(uint8_t)nonnull;put(p,0x600,0);s->stage=4;
 }
 if(hit_box&&s->stage==4){
  if(s->hitarea_created){
   if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);
   const uint32_t offset[3]={r601?0xbf8851ec:0xbf39999a,0,0},rotation[3]={0};uint32_t pc=0;int index;
   gh_hitarea_status h=gh_hitarea_add_box_001fd9d8(&s->hitarea,b->shapes,p+0x80,offset,rotation,size,&index,&pc);
   if(h)return fail(s,pc?pc:0x1fd9d8,h==GH_HITAREA_MEMORY?GH_PLACE_MEMORY:GH_PLACE_UNSUPPORTED);
  }s->stage=5;
 }
 if(s->stage==tail){put(p,0x548,0x10001);memcpy(p+0x610,size,12);s->stage=tail+1;}
 if(s->stage==tail+1){
  if(!b->dynamic||!b->door_shared)return fail(s,0x1bd228,GH_PLACE_UNSUPPORTED);
  e=gh_om_door_geometry_001bd228(&s->geometry_state,o,b->dynamic,b->door_shared,GH_STATIC_BINARY32_REFERENCE);
  if(e)return fail(s,s->geometry_state.frontier,e);s->stage=tail+2;
 }
 if(s->stage==tail+2){
  p[0x624]=1;put(p,0x628,0);s->door_segments=p+0x650;
  for(unsigned i=0;i<s->model.script.mesh_count;i++){
   const gh_actor_node_packets *packet;if(gh_actor_model_packet_at(&s->model,i,&packet))return fail(s,0x14b6f8,GH_PLACE_BOUNDS);
   uint8_t *n=packet->node;if(n[0x40c]==0)put(n,0x380,w(n+0x380)&~1u);else if(n[0x40c]==0x40)put(n,0x380,w(n+0x380)|1u);
  }put(p,0x5b8,w(p+0x5b8)|2u);s->stage=tail+3;
 }
 s->frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om354_initialize_001a8200(gh_om354_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b,int *out)
{if(!o||o->source.type!=0x354)return GH_PLACE_ARGUMENT;return gh_om_single_door_initialize(s,o,b,out);}
/* 3178F0 alloc770 ->17F4E0. This is not Door2: its embedded
 * motion controller begins at600 and no dynamic box is constructed. */
gh_scene_placement_status gh_ol29_construct_0017f4e0(void *data,size_t n,gh_title_player_view *out)
{
 if(!data||!out)return GH_PLACE_ARGUMENT;if(n<0x770)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,n,out);if(e)return e;
 uint8_t*p=data;put(p,0x214,0x422498);out->original_vtable214=0x422498;
 for(unsigned off=0x650;off<=0x720;off+=16)vf0(p,off);
 p[0x600]=p[0x601]=p[0x602]=0;put(p,0x604,0);put(p,0x608,0);
 memset(p+0x60c,0,32);for(unsigned off=0x630;off<=0x63c;off+=4)put(p,off,0);
 for(unsigned off=0x730;off<=0x73c;off+=4)put(p,off,0);return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol29_initialize_0017f5d0(gh_om_init_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out)
{
 if(!s||!o||o->runtime_created||o->source.type!=0x429)return GH_PLACE_ARGUMENT;
 return gh_om_common_initialize_001b6fb8(s,o,b,out);
}
static const gh_om_object *base_gate_owner(const gh_actor_model*m,const gh_om_factory**out,unsigned kind,size_t size,uint32_t vt)
{
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||o->source.type!=kind||o->stage!=7||o->view.size!=size||
    o->view.original_vtable214!=vt||w(o->view.bytes+0x214)!=vt||
    !o->initialization||o->initialization->stage!=3||&o->initialization->model!=m||
    !o->source.bytes||o->source.size!=64||gh_om_record_type(o->source.bytes,o->source.version)!=kind||
    (w(o->view.bytes+0x2fc)>>16)!=kind||!o->resource_manager||
    gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=f;return o;
}
const gh_om_object *gh_ol29_registered_owner(const gh_actor_model*m,const gh_om_factory**out)
{return base_gate_owner(m,out,0x429,0x770,0x422498);}
const gh_om_object *gh_ol26_registered_owner(const gh_actor_model*m,const gh_om_factory**out)
{return base_gate_owner(m,out,0x426,0x610,0x422308);}

/* R603 317810/17EE40 delegates construction to the base. The room
 * allocation supplies the zeroed latch, not the class constructor. */
gh_scene_placement_status gh_ol26_construct_0017ee40(void*data,size_t n,gh_title_player_view*out)
{
 if(!data||!out)return GH_PLACE_ARGUMENT;
 if(n<0x610)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,n,out);
 if(e)return e;
 put(data,0x214,0x422308);out->original_vtable214=0x422308;
 return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol26_initialize_0017eea0(gh_om_init_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out)
{
 if(!s||!o||o->runtime_created||o->source.type!=0x426)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(s,o,b,out);
 if(e)return e;
 put(o->view.bytes,0x250,w(o->view.bytes+0x250)|0x10000u);
 *out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol26_open_0017f1f0(gh_om_object*o,uint32_t*pc)
{
 if(!pc)return GH_PLACE_ARGUMENT;
 *pc=0x17f1f0;
 if(!o||!o->initialization||gh_ol26_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 uint8_t*p=o->view.bytes;
 if(!p[0x600]){memset(p+0x2f4,0,4);p[0x2f4]=1;}
 *pc=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol26_is_open_0017f218(const gh_om_object*o,int*out,uint32_t*pc)
{
 if(!pc||!out)return GH_PLACE_ARGUMENT;
 *pc=0x17f218;
 if(!o||!o->initialization||gh_ol26_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 *out=o->view.bytes[0x600];*pc=0;return GH_PLACE_OK;
}
int gh_ol29_direct_sound_request(const gh_actor_model*m,const gh_motion_sound_request*r)
{
 const gh_om_object*o=gh_ol29_registered_owner(m,NULL);if(!o||!r)return 0;
 const gh_ol29_state*s=(const gh_ol29_state*)o->initialization;const uint8_t*p=o->view.bytes;
 return s->sound_active&&r==&s->sound&&r->model==m&&r->actor==&o->view&&!r->other_actor&&!r->part&&
  r->bank==2&&r->program==0x6b&&!r->argument7&&!r->argument8&&!r->sequence_owner&&
  (p[0x2f4]==1||p[0x2f4]==2)&&!p[0x2f5]&&s->travel.stage==2&&s->travel.model==m&&
  s->travel.root_identity==p&&s->travel.record==p+0x600&&s->travel.record_bytes==GH_OM_SUB_BYTES&&
  s->travel.part_index==-1&&s->travel.count==10&&p[0x603]==1;
}

gh_scene_placement_status gh_ol29_control(gh_om_object*o,unsigned command,uint32_t*pc)
{
 static const uint32_t entry[]={0x17f9b0,0x17f9d8,0x17fa00,0x17fa78};
 if(!pc)return GH_PLACE_ARGUMENT;*pc=command<4?entry[command]:0x17f9b0;
 if(command>3||!o||!o->initialization||gh_ol29_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 uint8_t*p=o->view.bytes;const int opening=!(command&1);
 if(p[0x764]!=(opening?0:1)){*pc=0;return GH_PLACE_OK;}
 if(command>=2){
  /* VT+80 ->2A9458 returns F0; VT+70 ->1B7E50 copies XYZ
   * to490/F0 and sets dirty10. The original preserves both W lanes. */
  float xyz[3];if(!o->view.alias_f0)return GH_PLACE_BOUNDS;memcpy(xyz,o->view.alias_f0,12);
  for(unsigned i=0;i<3;i++)if(!isfinite(xyz[i]))return GH_PLACE_BOUNDS;
  memcpy(p+0x490,xyz,12);memcpy(o->view.alias_f0,xyz,12);put(p,0x5b8,w(p+0x5b8)|0x10u);
  p[0x764]=(uint8_t)opening;memset(p+0x2f4,0,4);
 }else {memset(p+0x2f4,0,4);p[0x2f4]=(uint8_t)(opening?1:2);}
 *pc=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol29_is_open_0017faf0(const gh_om_object*o,int*out,uint32_t*pc)
{
 if(!pc||!out)return GH_PLACE_ARGUMENT;*pc=0x17faf0;
 if(!o||!o->initialization||gh_ol29_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 *out=o->view.bytes[0x764];*pc=0;return GH_PLACE_OK;
}
static const gh_om_object *single_door_owner(const gh_actor_model*m,const gh_om_factory**out,uint32_t kind,uint32_t vt)
{
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||o->source.type!=kind||o->stage!=7||o->view.size!=0x6b0||
    o->view.original_vtable214!=vt||w(o->view.bytes+0x214)!=vt||
    !o->initialization||o->initialization->stage!=6||&o->initialization->model!=m||
    !o->source.bytes||o->source.size!=64||gh_om_record_type(o->source.bytes,o->source.version)!=kind||
    (w(o->view.bytes+0x2fc)>>16)!=kind||!o->resource_manager||
    gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=f;return o;
}
const gh_om_object *gh_ol2d_registered_owner(const gh_actor_model*m,const gh_om_factory**out)
{return single_door_owner(m,out,0x42d,0x422770);}
const gh_om_object *gh_ol20_registered_owner(const gh_actor_model*m,const gh_om_factory**out)
{return single_door_owner(m,out,0x420,0x421e38);}
const gh_om_object *gh_ol23_28_registered_owner(const gh_actor_model*m,const gh_om_factory**out)
{
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||(o->source.type!=0x423&&o->source.type!=0x428)||o->stage!=7||o->view.size!=0x6b0||!o->initialization||o->initialization->stage!=8||&o->initialization->model!=m)return NULL;
 const uint32_t vt=o->source.type==0x423?0x4220b0:0x4223d0;
 if(o->view.original_vtable214!=vt||w(o->view.bytes+0x214)!=vt||!o->source.bytes||o->source.size!=64||gh_om_record_type(o->source.bytes,o->source.version)!=o->source.type||(w(o->view.bytes+0x2fc)>>16)!=o->source.type||!o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=f;return o;
}

gh_scene_placement_status gh_om354_abort(gh_om354_state *s){return gh_om_initialize_abort(s);}
