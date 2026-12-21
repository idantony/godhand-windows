/*Actual30A18C098/18C180,base1C7D98 (not1C27E8).*/
#include "game_om30a.h"
#include "game_om_base.h"
#include "game_actor_model_nodes.h"
#include <string.h>
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}static void put(uint8_t*p,size_t o,uint32_t n){memcpy(p+o,&n,4);}static void half(uint8_t*p,size_t o,uint16_t n){memcpy(p+o,&n,2);}static void vf0(uint8_t*p,size_t o){memset(p+o,0,12);put(p,o+12,0x3f800000);}
gh_scene_placement_status gh_om30a_construct_0018c098(void*data,size_t n,gh_title_player_view*out){if(!data||!out)return GH_PLACE_ARGUMENT;if(n<0x9c0)return GH_PLACE_BOUNDS;gh_scene_placement_status e=gh_om_pushable_construct_001c7d98(data,n,out);if(e)return e;uint8_t*p=data;put(p,0x214,0x4238d8);for(unsigned i=0;i<9;i++){size_t o=0x660+(size_t)i*0x60;for(unsigned j=0;j<5;j++)vf0(p,o+j*16);p[o+0x54]=0;}out->original_vtable214=0x4238d8;return GH_PLACE_OK;}
static gh_scene_placement_status fail(gh_om30a_state*s,uint32_t f,gh_scene_placement_status e){s->frontier=f;return e;}
gh_scene_placement_status gh_om30a_initialize_0018c180(gh_om30a_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){if(!s||!o||o->source.type!=0x30a||!out)return GH_PLACE_ARGUMENT;*out=0;s->frontier=0;int common_return=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&common_return);if(e)return fail(s,s->common.frontier,e);if(!common_return)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);uint8_t*p=o->view.bytes;
 if(s->stage==0){if(!b->init)return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);uint32_t frontier=0;int original;gh_hitarea_status he=gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&original,&frontier);if(he)return fail(s,frontier?frontier:0x1fe218,GH_PLACE_UNSUPPORTED);s->common.hitarea_created=(uint8_t)original;put(p,0x650,0);s->stage=1;}
 if(s->stage==1){if(s->common.hitarea_created){if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);const uint32_t zero[3]={0},size[3]={0x3f874539,0x3fa11d15,0x3f874539};uint32_t frontier=0;int index;gh_hitarea_status he=gh_hitarea_add_box_001fd9d8(&s->common.hitarea,b->shapes,p+0x80,zero,zero,size,&index,&frontier);if(he)return fail(s,frontier?frontier:0x1fd9d8,GH_PLACE_UNSUPPORTED);}s->stage=2;}
 if(s->stage==2){half(p,0x548,1);half(p,0x54a,1);const gh_actor_node_packets*first,*second;unsigned index=s->common.model.script.mesh_count>1?1:0;if(gh_actor_model_packet_at(&s->common.model,0,&first)||gh_actor_model_packet_at(&s->common.model,index,&second))return fail(s,0x14b6f8,GH_PLACE_BOUNDS);put(first->node,0x380,w(first->node+0x380)|1u);put(second->node,0x380,w(second->node+0x380)&~1u);for(unsigned i=1;i<9&&i<s->common.model.part_count;i++){const gh_actor_part*part;if(gh_actor_model_part_at(&s->common.model,i,&part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);put(part->bytes,0x154,w(part->bytes+0x154)|0x18u);}s->segments=p+0x660;s->stage=5;}
 *out=1;return GH_PLACE_OK;}
/* 316F50 ->1747A8: actual OL11, thirteen0x60 records, not an OM0A alias. */
gh_scene_placement_status gh_ol11_construct_001747a8(void *data,size_t n,gh_title_player_view *out)
{
 if(!data||!out)return GH_PLACE_ARGUMENT;
 if(n<0xb40)return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_pushable_construct_001c7d98(data,n,out);
 if(status)return status;
 uint8_t *p=data;put(p,0x214,0x4210d0);
 for(unsigned i=0;i<13;i++){
  const size_t record=0x660+(size_t)i*0x60;
  for(unsigned v=0;v<5;v++)vf0(p,record+v*16);
  p[record+0x54]=0;
 }
 out->original_vtable214=0x4210d0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol11_initialize_00174890(gh_om30a_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||o->source.type!=0x411||!out)return GH_PLACE_ARGUMENT;
 *out=0;s->frontier=0;int original=0;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);
 if(status)return fail(s,s->common.frontier,status);
 if(!original)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t *p=o->view.bytes;
 if(!s->stage){
  if(!b->init)return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);
  uint32_t pc=0;int present=0;
  gh_hitarea_status hit=gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&present,&pc);
  if(hit)return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->common.hitarea_created=(uint8_t)present;put(p,0x650,0);s->stage=1;
 }
 if(s->stage==1){
  if(s->common.hitarea_created){
   if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);
   const uint32_t zero[3]={0},size[3]={0x3f874539,0x3f87837b,0x3f874539};
   uint32_t pc=0;int index;
   gh_hitarea_status hit=gh_hitarea_add_box_001fd9d8(&s->common.hitarea,b->shapes,p+0x80,zero,zero,size,&index,&pc);
   if(hit)return fail(s,pc?pc:0x1fd9d8,GH_PLACE_UNSUPPORTED);
  }
  s->stage=2;
 }
 if(s->stage==2){
  half(p,0x548,1);half(p,0x54a,1);
  const gh_actor_node_packets *first,*second;
  if(gh_actor_model_packet_at(&s->common.model,0,&first)||gh_actor_model_packet_at(&s->common.model,1,&second))return fail(s,0x14b6f8,GH_PLACE_BOUNDS);
  put(first->node,0x380,w(first->node+0x380)|1u);
  put(second->node,0x380,w(second->node+0x380)&~1u);
  for(unsigned i=1;i<13&&i<s->common.model.part_count;i++){
   const gh_actor_part *part;
   if(gh_actor_model_part_at(&s->common.model,i,&part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
   put(part->bytes,0x154,w(part->bytes+0x154)|0x18u);
  }
  s->segments=p+0x660;s->stage=5;
 }
 *out=1;return GH_PLACE_OK;
}
/* 317AB0 ->181838 OL2E uses the same six segments and layer masks as
 * OL1F. Its 181920 initializer sets height 1.3 and radius 1/2.
 * 317500 ->17C620 adds OL1F, the same six-record1C7D98 constructor.
 * 316EE0/3172D0/317340 ->1739F0/178FC8/179D58 share1C7D98.
 * OL1A adds nine records and its height1/radius.6 cylinder. */
gh_scene_placement_status gh_ol10_19_construct(unsigned kind,void *data,size_t n,gh_title_player_view *out)
{
 if((kind!=0x410&&kind!=0x419&&kind!=0x41a&&kind!=0x41f&&kind!=0x42e)||!data||!out)return GH_PLACE_ARGUMENT;
 if(n<(kind==0x41a?0x9c0u:0x8a0u))return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_pushable_construct_001c7d98(data,n,out);
 if(status)return status;
 uint8_t *p=data;out->original_vtable214=kind==0x410?0x420fe0:kind==0x41a?0x421938:kind==0x42e?0x422858:kind==0x41f?0x421d68:0x421848;put(p,0x214,out->original_vtable214);
 for(unsigned i=0;i<(kind==0x41a?9u:6u);i++){const size_t r=0x660+(size_t)i*0x60;for(unsigned v=0;v<5;v++)vf0(p,r+v*16);p[r+0x54]=0;}
 return GH_PLACE_OK;
}
/* The two Init methods use different actual receiving shapes, followed by
 * the same layer0/40 and parts1..5 initialization. */
gh_scene_placement_status gh_ol10_19_initialize(gh_om30a_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||(o->source.type!=0x410&&o->source.type!=0x419&&o->source.type!=0x41a&&o->source.type!=0x41f&&o->source.type!=0x42e)||!out)return GH_PLACE_ARGUMENT;
 *out=0;s->frontier=0;int original=0;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);
 if(status)return fail(s,s->common.frontier,status);
 if(!original)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t *p=o->view.bytes;
 if(!s->stage){
  if(!b->init)return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);
  uint32_t pc=0;int present=0;
  if(gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&present,&pc))return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->common.hitarea_created=(uint8_t)present;put(p,0x650,0);s->stage=1;
 }
 if(s->stage==1){
  if(s->common.hitarea_created){
   const uint32_t entry=o->source.type!=0x419?0x1fdc00:0x1fdaf0;
   if(!b->shapes)return fail(s,entry,GH_PLACE_UNSUPPORTED);
   const uint32_t zero[3]={0},center[3]={0,0x3f000000,0};uint32_t pc=0;int index;
   const uint32_t height=o->source.type==0x42e?0x3fa66666:o->source.type==0x41a?0x3f800000:0x3fa4dd2f;
   const uint32_t radius=o->source.type==0x42e?0x3f000000:o->source.type==0x41a?0x3f19999a:0x3f028f5c;
   gh_hitarea_status hit=o->source.type!=0x419?
    gh_hitarea_add_cylinder_001fdc00(&s->common.hitarea,b->shapes,p+0x80,zero,zero,height,radius,&index,&pc):
    gh_hitarea_add_sphere_001fdaf0(&s->common.hitarea,b->shapes,p+0x80,center,0x3f000000,&index,&pc);
   if(hit)return fail(s,pc?pc:entry,GH_PLACE_UNSUPPORTED);
  }
  s->stage=2;
 }
 if(s->stage==2){
  half(p,0x548,1);half(p,0x54a,1);
  for(unsigned i=0;i<s->common.model.script.mesh_count;i++){
   const gh_actor_node_packets *packet;if(gh_actor_model_packet_at(&s->common.model,i,&packet))return fail(s,0x14b6f8,GH_PLACE_BOUNDS);
   uint8_t *node=packet->node;if(node[0x40c]==0)put(node,0x380,w(node+0x380)&~1u);else if(node[0x40c]==0x40)put(node,0x380,w(node+0x380)|1u);
  }
  for(unsigned i=1;i<(o->source.type==0x41a?9u:6u)&&i<s->common.model.part_count;i++){
   const gh_actor_part *part;if(gh_actor_model_part_at(&s->common.model,i,&part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
   put(part->bytes,0x154,w(part->bytes+0x154)|0x18u);
  }
  s->segments=p+0x660;s->stage=5;
 }
 *out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om30a_abort(gh_om30a_state*s){return gh_om303_abort(s);}
