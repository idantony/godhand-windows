/*Actual3461A0D68/1A0E98: bone-boundAbox,twoBboxes,localgroupoffsets.*/
#include "game_om346.h"
#include "game_om_base.h"
#include "game_actor_model_nodes.h"
#include <string.h>
#include <fenv.h>
#include <math.h>
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}static void put(uint8_t*p,size_t o,uint32_t n){memcpy(p+o,&n,4);}static void half(uint8_t*p,size_t o,uint16_t n){memcpy(p+o,&n,2);}static void vf0(uint8_t*p,size_t o){memset(p+o,0,12);put(p,o+12,0x3f800000);}static float sub(float a,float b){volatile float n=a-b;return n;}
gh_scene_placement_status gh_om346_construct_001a0d68(void*data,size_t n,gh_title_player_view*out){if(!data||!out)return GH_PLACE_ARGUMENT;if(n<0xda0)return GH_PLACE_BOUNDS;gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,n,out);if(e)return e;uint8_t*p=data;put(p,0x214,0x426e78);for(unsigned i=0;i<20;i++){size_t o=0x610+(size_t)i*0x60;for(unsigned j=0;j<5;j++)vf0(p,o+j*16);p[o+0x54]=0;}put(p,0xd90,0);out->original_vtable214=0x426e78;return GH_PLACE_OK;}
static gh_scene_placement_status fail(gh_om346_state*s,uint32_t f,gh_scene_placement_status e){s->frontier=f;return e;}
gh_scene_placement_status gh_om346_initialize_001a0e98(gh_om346_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){if(!s||!o||o->source.type!=0x346||!out)return GH_PLACE_ARGUMENT;*out=0;s->frontier=0;int common_return=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&common_return);if(e)return fail(s,s->common.frontier,e);if(!common_return)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);if(s->stage==8){*out=1;return GH_PLACE_OK;}uint8_t*p=o->view.bytes;if(!b->door_shared||!b->door_shared->ranges346_initialized)return fail(s,0x1a0e98,GH_PLACE_UNSUPPORTED);const uint8_t*ranges=b->door_shared->ranges346;unsigned anchor=ranges[4];if(anchor>=s->common.model.part_count)return fail(s,0x14bfe0,GH_PLACE_BOUNDS);const gh_actor_part*anchor_part;if(gh_actor_model_part_at(&s->common.model,anchor,&anchor_part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
 if(s->stage==0){if(!b->init)return fail(s,0x1fe0e8,GH_PLACE_UNSUPPORTED);uint32_t frontier=0;int original;gh_hitarea_status he=gh_hitarea_object_create_001fe0e8(b->init,&o->view,2,&s->box_a,&original,&frontier);if(he)return fail(s,frontier?frontier:0x1fe0e8,GH_PLACE_UNSUPPORTED);s->a_created=(uint8_t)original;put(p,0x608,0);s->stage=1;}
 if(s->stage==1){if(s->a_created){if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);uint32_t frontier=0;int index;const uint32_t zero[3]={0},size[3]={0x41266666,0x3f000000,0x40133333};gh_hitarea_status he=gh_hitarea_add_box_001fd9d8(&s->box_a,b->shapes,anchor_part->bytes+0x80,zero,zero,size,&index,&frontier);if(he)return fail(s,frontier?frontier:0x1fd9d8,GH_PLACE_UNSUPPORTED);half(s->box_a.bytes,0x46,0x53);put(s->box_a.bytes,0x4c,10);if(gh_hitarea_object_set_active_001fd668(&s->box_a,0,&frontier))return fail(s,frontier?frontier:0x1fd668,GH_PLACE_UNSUPPORTED);put(s->box_a.bytes,0,w(s->box_a.bytes)|1u);}s->stage=2;}
 if(s->stage==2){uint32_t frontier=0;int original;gh_hitarea_status he=gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&original,&frontier);if(he)return fail(s,frontier?frontier:0x1fe218,GH_PLACE_UNSUPPORTED);s->common.hitarea_created=(uint8_t)original;put(p,0x600,0);s->stage=3;}
 if(s->stage==3){uint32_t frontier=0;int original;gh_hitarea_status he=gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->box_b2,&original,&frontier);if(he)return fail(s,frontier?frontier:0x1fe218,GH_PLACE_UNSUPPORTED);s->b2_created=(uint8_t)original;put(p,0x604,0);s->stage=4;}
 if(s->stage==4){if(s->common.hitarea_created){if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);uint32_t frontier=0;int index;const uint32_t zero[3]={0},size[3]={0x40a66666,0x3fc00000,0x3e99999a},offset[3]={0xc02ccccd,0,0x3fca3d71};gh_hitarea_status he=gh_hitarea_add_box_001fd9d8(&s->common.hitarea,b->shapes,p+0x80,offset,zero,size,&index,&frontier);if(he)return fail(s,frontier?frontier:0x1fd9d8,GH_PLACE_UNSUPPORTED);put(s->common.hitarea.bytes,0,w(s->common.hitarea.bytes)|1u);}s->stage=5;}
 if(s->stage==5){if(s->b2_created){if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);uint32_t frontier=0;int index;const uint32_t zero[3]={0},size[3]={0x40333333,0x3fc00000,0x3e99999a},offset[3]={0x406a3d71,0,0x3fca3d71};gh_hitarea_status he=gh_hitarea_add_box_001fd9d8(&s->box_b2,b->shapes,p+0x80,offset,zero,size,&index,&frontier);if(he)return fail(s,frontier?frontier:0x1fd9d8,GH_PLACE_UNSUPPORTED);put(s->box_b2.bytes,0,w(s->box_b2.bytes)|1u);}s->stage=6;}
 if(s->stage==6){half(p,0xd9a,1);half(p,0xd98,1);for(unsigned i=0;i<s->common.model.script.mesh_count;i++){const gh_actor_node_packets*packet;if(gh_actor_model_packet_at(&s->common.model,i,&packet))return fail(s,0x14b6f8,GH_PLACE_BOUNDS);uint8_t*n=packet->node;if(n[0x40c]<=2)put(n,0x380,w(n+0x380)&~1u);else if(n[0x40c]>=0x40&&n[0x40c]<=0x42)put(n,0x380,w(n+0x380)|1u);}for(unsigned group=3;group<6;group++)for(unsigned part=ranges[group*2];part<(unsigned)ranges[group*2]+ranges[group*2+1]&&part<s->common.model.part_count;part++){const gh_actor_part*record;if(gh_actor_model_part_at(&s->common.model,part,&record))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);put(record->bytes,0x154,w(record->bytes+0x154)|0x18u);}s->stage=7;}
 if(s->stage==7){unsigned first=ranges[10],count=ranges[11];if(first>s->common.model.part_count||count>s->common.model.part_count-first)return fail(s,0x14bfe0,GH_PLACE_BOUNDS);float base[3],values[255][3];memcpy(base,anchor_part->bytes+0x30,12);fenv_t saved;if(fegetenv(&saved)||fesetround(FE_TONEAREST))return fail(s,0x147c60,GH_PLACE_UNSUPPORTED);for(unsigned i=0;i<count;i++){const gh_actor_part*record;if(gh_actor_model_part_at(&s->common.model,first+i,&record)){fesetenv(&saved);return fail(s,0x14bfe0,GH_PLACE_BOUNDS);}float v[3];memcpy(v,record->bytes+0x30,12);for(unsigned k=0;k<3;k++)values[i][k]=sub(v[k],base[k]);}if(fesetenv(&saved))return fail(s,0x147c40,GH_PLACE_UNSUPPORTED);for(unsigned i=0;i<count;i++){const gh_actor_part*record;if(gh_actor_model_part_at(&s->common.model,first+i,&record))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);memcpy(record->bytes+0x30,values[i],12);}s->stage=8;}
 *out=1;return GH_PLACE_OK;}

/* 316FC0/317030 ->1755A8/176C30. Same body except the class VT. */
gh_scene_placement_status gh_ol12_pair_construct(unsigned kind,void *data,size_t n,gh_title_player_view *out)
{
 if((kind!=0x412&&kind!=0x413)||!data||!out)return GH_PLACE_ARGUMENT;
 if(n<0xd40)return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(data,n,out);
 if(status)return status;
 uint8_t *p=data;out->original_vtable214=kind==0x412?0x4211d8:0x4212e8;put(p,0x214,out->original_vtable214);
 for(unsigned i=0;i<19;i++){const size_t r=0x610+(size_t)i*0x60;for(unsigned v=0;v<5;v++)vf0(p,r+v*16);p[r+0x54]=0;}
 put(p,0xd30,0);return GH_PLACE_OK;
}
/* 1756D8 and176D60 have identical dimensions, bone table and order.
 * Tables421290/4213A0: anchor0/1/2,fragment groups3..7/8..12/13..18. */
gh_scene_placement_status gh_ol12_pair_initialize(gh_om346_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||(o->source.type!=0x412&&o->source.type!=0x413)||!out)return GH_PLACE_ARGUMENT;
 *out=0;s->frontier=0;int original=0;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);
 if(status)return fail(s,s->common.frontier,status);
 if(!original)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 if(s->stage==8){*out=1;return GH_PLACE_OK;}
 const gh_actor_part *anchor[3];
 for(unsigned i=0;i<3;i++)if(gh_actor_model_part_at(&s->common.model,i,anchor+i))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
 uint8_t *p=o->view.bytes;
 if(!s->stage){
  if(!b->init)return fail(s,0x1fe0e8,GH_PLACE_UNSUPPORTED);
  uint32_t pc=0;int present=0;
  if(gh_hitarea_object_create_001fe0e8(b->init,&o->view,2,&s->box_a,&present,&pc))return fail(s,pc?pc:0x1fe0e8,GH_PLACE_UNSUPPORTED);
  s->a_created=(uint8_t)present;put(p,0x608,0);s->stage=1;
 }
 if(s->stage==1){
  if(s->a_created){
   if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);
   const uint32_t zero[3]={0},offset[3]={0,0xbe4ccccd,0},size[3]={0x40f00000,0x3ecccccd,0x40000000};uint32_t pc=0;int index;
   if(gh_hitarea_add_box_001fd9d8(&s->box_a,b->shapes,anchor[2]->bytes+0x80,offset,zero,size,&index,&pc))return fail(s,pc?pc:0x1fd9d8,GH_PLACE_UNSUPPORTED);
   half(s->box_a.bytes,0x46,0x53);put(s->box_a.bytes,0x4c,10);
   if(gh_hitarea_object_set_active_001fd668(&s->box_a,0,&pc))return fail(s,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);
  }
  s->stage=2;
 }
 if(s->stage==2){
  uint32_t pc=0;int present=0;if(gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&present,&pc))return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->common.hitarea_created=(uint8_t)present;put(p,0x600,0);s->stage=3;
 }
 if(s->stage==3){
  uint32_t pc=0;int present=0;if(gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->box_b2,&present,&pc))return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->b2_created=(uint8_t)present;put(p,0x604,0);s->stage=4;
 }
 while(s->stage==4||s->stage==5){
  const unsigned which=s->stage-4;gh_hitarea_object *hit=which?&s->box_b2:&s->common.hitarea;
  if(which?s->b2_created:s->common.hitarea_created){
   if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);
   const uint32_t zero[3]={0},size[3]={0x3e99999a,0x40400000,0x3e99999a};uint32_t pc=0;int index;
   if(gh_hitarea_add_box_001fd9d8(hit,b->shapes,anchor[which]->bytes+0x80,zero,zero,size,&index,&pc))return fail(s,pc?pc:0x1fd9d8,GH_PLACE_UNSUPPORTED);
   put(hit->bytes,0,w(hit->bytes)|1u);
  }
  s->stage++;
 }
 if(s->stage==6){
  half(p,0xd38,1);half(p,0xd3a,1);
  for(unsigned i=0;i<s->common.model.script.mesh_count;i++){
   const gh_actor_node_packets *packet;if(gh_actor_model_packet_at(&s->common.model,i,&packet))return fail(s,0x14b6f8,GH_PLACE_BOUNDS);
   uint8_t *node=packet->node;if(node[0x40c]<=2)put(node,0x380,w(node+0x380)&~1u);else if(node[0x40c]>=0x40&&node[0x40c]<=0x42)put(node,0x380,w(node+0x380)|1u);
  }
  if(gh_actor_model_update_hierarchy_00149eb8(&s->common.model,GH_STATIC_BINARY32_REFERENCE))return fail(s,s->common.model.frontier?s->common.model.frontier:0x149eb8,GH_PLACE_UNSUPPORTED);
  s->stage=7;
 }
 if(s->stage==7){
  for(unsigned i=3;i<19&&i<s->common.model.part_count;i++){
   const gh_actor_part *part;if(gh_actor_model_part_at(&s->common.model,i,&part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
   put(part->bytes,0x154,w(part->bytes+0x154)|0x18u);
  }
  s->stage=8;
 }
 *out=1;return GH_PLACE_OK;
}

static gh_scene_placement_status abort_unit(gh_hitarea_object*unit,uint8_t*created){if(!*created)return GH_PLACE_OK;uint32_t frontier=0;if(gh_hitarea_shapes_abort_object(unit,&frontier)||gh_hitarea_object_release_empty_001fe278(unit,&frontier))return GH_PLACE_UNSUPPORTED;*created=0;return GH_PLACE_OK;}
gh_scene_placement_status gh_om346_abort(gh_om346_state*s){if(!s)return GH_PLACE_ARGUMENT;gh_scene_placement_status e=abort_unit(&s->box_a,&s->a_created);if(e)return e;e=abort_unit(&s->box_b2,&s->b2_created);if(e)return e;return gh_om_initialize_abort(&s->common);}
