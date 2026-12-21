/* Original35E316000/1B0290/1B0340; 35F316070/1B0B70/1B0BD0.
 * Native owned collision objects, no guest-pointer adoption or empty Init. */
#include "game_om35ef.h"
#include "game_om_base.h"
#include "game_om346.h"
#include "game_om_frame.h"
#include "game_actor_model_nodes.h"
#include <string.h>
#include <fenv.h>
#include <math.h>
static uint32_t w(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
static gh_scene_placement_status fail(gh_om35ef_state*s,uint32_t f,gh_scene_placement_status e){s->frontier=f;return e;}
static const uint8_t *elf_at(const void*data,size_t n,uint32_t va,size_t count){
 const uint8_t*b=data;if(!b||n<52||memcmp(b,"\177ELF\1\1\1",7))return NULL;
 const size_t ph=w(b+28);uint16_t stride,entries;memcpy(&stride,b+42,2);memcpy(&entries,b+44,2);
 if(stride<32||entries>128||ph>n||(size_t)entries*stride>n-ph)return NULL;
 const uint8_t*out=NULL;for(unsigned i=0;i<entries;++i){const uint8_t*p=b+ph+(size_t)i*stride;
  uint32_t off=w(p+4),base=w(p+8),bytes=w(p+16);
  if(w(p)!=1||base>va||(uint64_t)va+count>(uint64_t)base+bytes)continue;
  if(out||off>n||bytes>n-off)return NULL;out=b+off+va-base;
 }return out;
}
gh_scene_placement_status gh_om35e_construct_001b0290(void*data,size_t n,gh_title_player_view*out){
 if(n<0x630)return GH_PLACE_BOUNDS;gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,n,out);if(e)return e;
 put(data,0x214,0x428160);memset((uint8_t*)data+0x610,0,12);put(data,0x61c,0x3f800000);out->original_vtable214=0x428160;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35f_construct_001b0b70(void*data,size_t n,gh_title_player_view*out){
 if(n<0x780)return GH_PLACE_BOUNDS;gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,n,out);if(e)return e;
 uint8_t*p=data;put(p,0x214,0x428228);memset(p+0x600,0,12);put(p,0x60c,0x3f800000);
 /* Original SQC2 VF0: XYZ zero, W one (not a CPU zero quadword). */
 for(size_t off=0x660;off<=0x730;off+=16){memset(p+off,0,12);put(p,off+12,0x3f800000);}
 p[0x610]=p[0x611]=p[0x612]=0;put(p,0x614,0);put(p,0x618,0);
 memset(p+0x61c,0,32);put(p,0x640,0);put(p,0x644,0);put(p,0x648,0);put(p,0x64c,0);
 put(p,0x740,0);put(p,0x744,0);put(p,0x748,0);put(p,0x74c,0);
 out->original_vtable214=0x428228;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35ef_initialize(gh_om35ef_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){
 if(!s||!o||!b||!out||o->runtime_created||(o->source.type!=0x35e&&o->source.type!=0x35f))return GH_PLACE_ARGUMENT;
 *out=0;s->frontier=0;int inherited=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&inherited);
 if(e)return fail(s,s->common.frontier,e);if(!inherited)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);uint8_t*p=o->view.bytes;
 if(o->source.type==0x35e){
  const gh_actor_part*root;if(gh_actor_model_part_at(&s->common.model,0,&root))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
  if(!s->stage){uint32_t pc=0;int present=0;if(!b->init||gh_hitarea_object_create_001fe218(b->init,&o->view,1,&s->common.hitarea,&present,&pc))return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
   s->common.hitarea_created=(uint8_t)present;put(p,0x600,0);s->stage=1;}
  if(s->stage==1){if(s->common.hitarea_created){uint32_t pc=0;int index;const uint32_t zero[3]={0};
    if(!b->shapes||gh_hitarea_add_sphere_001fdaf0(&s->common.hitarea,b->shapes,root->bytes+0x80,zero,0x3fc00000,&index,&pc))return fail(s,pc?pc:0x1fdaf0,GH_PLACE_UNSUPPORTED);
    put(s->common.hitarea.bytes,0,w(s->common.hitarea.bytes)|1u);
   }uint16_t hp=1000;memcpy(p+0x548,&hp,2);memcpy(p+0x54a,&hp,2);s->stage=2;}
  if(s->stage==2){uint32_t pc=0;if(!b->solids||gh_collision_solid_create_unit_001346f8(b->solids,b->packet_heap,&o->view,1,0x3e99999a,&s->solid,&pc))return fail(s,pc?pc:0x1346f8,GH_PLACE_UNSUPPORTED);s->solid_created=1;s->stage=3;}
  if(s->stage==3){uint32_t pc=0;const uint32_t offset[3]={0,0x3fc00000,0};
   if(gh_collision_solid_create_sphere_00134880(b->solids,&o->view,root->bytes+0x80,offset,0x3fc00000,&s->sphere,&pc))return fail(s,pc?pc:0x134880,GH_PLACE_UNSUPPORTED);
   s->stage=4;}
  if(s->stage==4){memset(p+0x622,0,2);p[0x624]=0;put(p,0x5b8,w(p+0x5b8)|8u);s->stage=5;}
 }else{
  if(!s->stage){put(p,0x600,0x3fc00000);put(p,0x604,0x4019999a);put(p,0x608,0x3dcccccd);s->stage=1;}
  if(s->stage==1){const uint8_t*attributes=elf_at(b->elf,b->elf_bytes,0x4293c0,96);
   if(!attributes||!b->dynamic)return fail(s,0x1bda00,GH_PLACE_UNSUPPORTED);
   /* 1BDA00: size + .1, centered X/Z and half the original height. */
   const float offset[3]={0,1.2f,0},rotation[3]={0},dimensions[3]={1.6f,2.5f,.2f};int present=0;
   gh_scene_dynamic_status de=gh_scene_dynamic_box_create_0012ead8(b->dynamic,&o->view,p+0x80,offset,rotation,dimensions,attributes,&s->box,&present);
   if(de)return fail(s,b->dynamic->frontier?b->dynamic->frontier:0x12ead8,GH_PLACE_UNSUPPORTED);
   if(s->box&&gh_scene_dynamic_box_bind_slot(b->dynamic,s->box,&s->box))return fail(s,0x12ead8,GH_PLACE_UNSUPPORTED);
   put(p,0x77c,0);s->stage=2;
  }
  if(s->stage==2){put(p,0x5b8,w(p+0x5b8)|8u);put(p,0x770,0x40200000);put(p,0x5a0,w(p+0x5a0)|0x10u);s->stage=5;}
 }
 *out=1;return GH_PLACE_OK;
}
const gh_om_object *gh_om35ef_registered_owner(const gh_actor_model*m,const gh_om_factory**out){
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||(o->source.type!=0x35e&&o->source.type!=0x35f))return NULL;
 const gh_om35ef_state*s=(const gh_om35ef_state*)o->initialization;uint32_t vt=o->source.type==0x35e?0x428160:0x428228;
 if(s->stage!=5||&s->common.model!=m||o->view.size!=(o->source.type==0x35e?0x630u:0x780u)||o->view.original_vtable214!=vt||w(o->view.bytes+0x214)!=vt||
  !o->source.bytes||o->source.size<64||w(o->view.bytes+0x2fc)>>16!=o->source.type||!o->resource_manager||
  gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=f;return o;
}
gh_scene_placement_status gh_om35e_set_stop_001b0b08(gh_om_object*o){
 if(!o||o->source.type!=0x35e||!o->initialization||gh_om35ef_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 o->view.bytes[0x2f4]=1;o->view.bytes[0x2f5]=o->view.bytes[0x2f6]=o->view.bytes[0x2f7]=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35ef_release_derived(gh_om35ef_state*s){
 if(!s||!s->common.object||!s->common.bindings)return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings*b=s->common.bindings;gh_om_object*o=s->common.object;uint32_t pc=0;
 if(o->source.type==0x35e){
  if(w(o->view.bytes+0x600)||w(o->view.bytes+0x604))return fail(s,0x1fe278,GH_PLACE_UNSUPPORTED);
  if(s->common.hitarea_created){if(gh_hitarea_shapes_abort_object(&s->common.hitarea,&pc)||gh_hitarea_object_release_empty_001fe278(&s->common.hitarea,&pc))return fail(s,pc?pc:0x1fe278,GH_PLACE_UNSUPPORTED);s->common.hitarea_created=0;}
 }else if(o->source.type==0x35f){
  if(w(o->view.bytes+0x77c))return fail(s,0x12ec58,GH_PLACE_UNSUPPORTED);
  if(s->box){gh_scene_dynamic_box_view box;if(gh_scene_dynamic_box_view_at(b->dynamic,s->box,&box)||box.actor!=&o->view||box.matrix!=o->view.bytes+0x80||gh_scene_dynamic_box_abort(b->dynamic,s->box))return fail(s,0x12ec58,GH_PLACE_UNSUPPORTED);}
 }else return GH_PLACE_ARGUMENT;
 return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35ef_abort(gh_om35ef_state*s){
 if(!s)return GH_PLACE_ARGUMENT;gh_scene_placement_status e=GH_PLACE_OK;
 if(s->common.object){e=gh_om35ef_release_derived(s);if(e)return e;
  if(s->solid_created){uint32_t pc=0;if(gh_collision_solid_release_unit_001347e8(s->common.bindings->solids,&s->common.object->view,&pc))return fail(s,pc?pc:0x1347e8,GH_PLACE_UNSUPPORTED);s->solid_created=0;s->solid=NULL;s->sphere=NULL;}}
 e=gh_om_initialize_abort(&s->common);if(!e)memset(s,0,sizeof(*s));return e;
}


/* OL0A170F00/170F60 and OL0D171B10/171B70, supplied SLUS_215.03.
 * Their original wrappers call the same Door2 constructor/box/control bodies. */
gh_scene_placement_status gh_ol0e_construct_00171c90(void *data,size_t bytes,gh_title_player_view *out)
{
 if(!data||!out)return GH_PLACE_ARGUMENT;if(bytes<0xdb0)return GH_PLACE_BOUNDS;
 /* Both original constructors call 1B6E90 then the same twenty VF0 records. */
 gh_scene_placement_status e=gh_om346_construct_001a0d68(data,bytes,out);if(e)return e;
 put(data,0x214,0x420ef0);put(data,0xda8,0);out->original_vtable214=0x420ef0;return GH_PLACE_OK;
}
static gh_scene_placement_status ol0e_fail(gh_ol0e_state*s,uint32_t pc,gh_scene_placement_status e){s->frontier=pc;return e;}
gh_scene_placement_status gh_ol0e_initialize_00171de8(gh_ol0e_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out)
{
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x40e||o->view.size!=0xdb0)return GH_PLACE_ARGUMENT;
 *out=0;s->frontier=0;int ready=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&ready);
 if(e||!ready)return ol0e_fail(s,s->common.frontier?s->common.frontier:0x1b6fb8,e?e:GH_PLACE_UNSUPPORTED);
 uint8_t*p=o->view.bytes;
 if(!s->stage){uint32_t pc=0;int present=0;
  if(!b->init||gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&present,&pc))return ol0e_fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->common.hitarea_created=(uint8_t)present;put(p,0x600,0);put(p,0x604,0);s->stage=1;
 }
 if(s->stage==1){if(s->common.hitarea_created){const uint32_t zero[3]={0},size[3]={0x40066666,0x40200000,0x40066666};uint32_t pc=0;int index;
   if(!b->shapes||gh_hitarea_add_box_001fd9d8(&s->common.hitarea,b->shapes,p+0x80,zero,zero,size,&index,&pc))return ol0e_fail(s,pc?pc:0x1fd9d8,GH_PLACE_UNSUPPORTED);
   put(s->common.hitarea.bytes,0,w(s->common.hitarea.bytes)|1u);
  }const uint16_t hp=200;memcpy(p+0xd98,&hp,2);s->stage=2;
 }
 if(s->stage==2){const uint8_t*attributes=elf_at(b->elf,b->elf_bytes,0x420e30,96);
  if(!attributes||!b->dynamic)return ol0e_fail(s,0x12ead8,GH_PLACE_UNSUPPORTED);
  const float offset[3]={0,5,0},rotation[3]={0};
  /* Original MULx(.1) rounds each lane of (2.1,10,2.1) once. */
  const uint32_t dimension_bits[3]={0x3e570a3d,0x3f800000,0x3e570a3d};float dimensions[3];memcpy(dimensions,dimension_bits,12);int present=0;
  gh_scene_dynamic_status de=gh_scene_dynamic_box_create_0012ead8(b->dynamic,&o->view,p+0x80,offset,rotation,dimensions,attributes,&s->box,&present);
  if(de)return ol0e_fail(s,b->dynamic->frontier?b->dynamic->frontier:0x12ead8,GH_PLACE_UNSUPPORTED);
  if(s->box&&gh_scene_dynamic_box_bind_slot(b->dynamic,s->box,&s->box))return ol0e_fail(s,0x12ead8,GH_PLACE_UNSUPPORTED);
  put(p,0xda8,0);s->stage=3;
 }
 if(s->stage==3){
  for(unsigned i=0;i<s->common.model.script.mesh_count;i++){const gh_actor_node_packets*node;if(gh_actor_model_packet_at(&s->common.model,i,&node))return ol0e_fail(s,0x14b6f8,GH_PLACE_BOUNDS);
   if(node->node[0x40c]<=1)put(node->node,0x380,w(node->node+0x380)&~1u);else if(node->node[0x40c]>=0x40&&node->node[0x40c]<=0x41)put(node->node,0x380,w(node->node+0x380)|1u);
  }
  if(gh_actor_model_update_hierarchy_00149eb8(&s->common.model,GH_STATIC_BINARY32_REFERENCE))return ol0e_fail(s,s->common.model.frontier?s->common.model.frontier:0x149eb8,GH_PLACE_UNSUPPORTED);
  s->stage=4;
 }
 if(s->stage==4){const uint8_t*ranges=elf_at(b->elf,b->elf_bytes,0x420fa8,8);if(!ranges)return ol0e_fail(s,0x172094,GH_PLACE_BOUNDS);
  for(unsigned g=2;g<4;g++)for(unsigned i=ranges[g*2];i<(unsigned)ranges[g*2]+ranges[g*2+1]&&i<s->common.model.part_count;i++){const gh_actor_part*part;if(gh_actor_model_part_at(&s->common.model,i,&part))return ol0e_fail(s,0x14bfe0,GH_PLACE_BOUNDS);put(part->bytes,0x154,w(part->bytes+0x154)|0x18u);}
  p[0xd9b]=0;put(p,0x5b8,w(p+0x5b8)|0x580u);s->stage=5;
 }
 *out=1;return GH_PLACE_OK;
}
const gh_om_object *gh_ol0e_registered_owner(const gh_actor_model*m,const gh_om_factory**out)
{
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||o->source.type!=0x40e||o->stage!=7||o->view.size!=0xdb0||
    o->view.original_vtable214!=0x420ef0||w(o->view.bytes+0x214)!=0x420ef0||w(o->view.bytes+0x2fc)>>16!=0x40e||
    !o->source.bytes||o->source.size!=64||!o->resource_manager||o->resource.kind!=0x40e||!o->resource.file_extent_known||
    gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 const gh_ol0e_state*s=(const gh_ol0e_state*)o->initialization;
 if(s->stage!=5||s->common.stage!=3||&s->common.model!=m||m->native_identity!=m||!m->ready||!m->parts_ready)return NULL;
 if(out)*out=f;return o;
}
/* Original173820, canonical OL0E and its own HitArea/dynamic box. */
gh_scene_placement_status gh_ol0e_set_fake_00173820(gh_om_object *o,int fake,uint32_t *pc)
{
 if(!pc)return GH_PLACE_ARGUMENT;*pc=0x173820;
 if(!o||!o->initialization||gh_ol0e_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 uint8_t *p=o->view.bytes;if(w(p+0x5b0)&2u){*pc=0;return GH_PLACE_OK;}
 if(fake!=0&&fake!=1)return GH_PLACE_ARGUMENT;
 gh_ol0e_state *s=(gh_ol0e_state*)o->initialization;
 const gh_om_initializer_bindings *b=s->common.bindings;gh_scene_dynamic_box_view box={0};
 if(!b||(s->box&&(!b->dynamic||gh_scene_dynamic_box_view_at(b->dynamic,s->box,&box)||
    box.actor!=&o->view||box.matrix!=p+0x80||box.size<12)))return GH_PLACE_UNSUPPORTED;
 p[0xd9b]=(uint8_t)fake;
 if(s->common.hitarea_created&&gh_hitarea_object_set_active_001fd668(&s->common.hitarea,!fake,pc))return GH_PLACE_UNSUPPORTED;
 if(box.bytes)put(box.bytes,8,fake?w(box.bytes+8)&~1u:w(box.bytes+8)|1u);
 p[0x2f4]=(uint8_t)fake;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
 put(p,0x5b8,fake?w(p+0x5b8)&~0x100u:w(p+0x5b8)|0x100u);put(p,0x24c,0x3f800000);
 *pc=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol0e_release_derived(gh_ol0e_state*s)
{
 if(!s||!s->common.object||!s->common.bindings)return GH_PLACE_ARGUMENT;gh_om_object*o=s->common.object;const gh_om_initializer_bindings*b=s->common.bindings;
 if(w(o->view.bytes+0x604)||w(o->view.bytes+0xda8))return ol0e_fail(s,w(o->view.bytes+0x604)?0x1fe148:0x12ec58,GH_PLACE_UNSUPPORTED);
 if(s->box){gh_scene_dynamic_box_view view;if(!b->dynamic||gh_scene_dynamic_box_view_at(b->dynamic,s->box,&view)||view.actor!=&o->view||view.matrix!=o->view.bytes+0x80||gh_scene_dynamic_box_abort(b->dynamic,s->box))return ol0e_fail(s,0x12ec58,GH_PLACE_UNSUPPORTED);}
 return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol0e_abort(gh_ol0e_state*s)
{
 if(!s)return GH_PLACE_ARGUMENT;gh_scene_placement_status e=GH_PLACE_OK;if(s->common.object)e=gh_ol0e_release_derived(s);return e?e:gh_om_initialize_abort(&s->common);
}

gh_scene_placement_status gh_om3b0_construct_001b24e8(void *data,size_t bytes,gh_title_player_view *out)
{
 if(!data||!out)return GH_PLACE_ARGUMENT;if(bytes<0x640)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,bytes,out);if(e)return e;
 put(data,0x214,0x428588);memset((uint8_t*)data+0x610,0,12);put(data,0x61c,0x3f800000);
 out->original_vtable214=0x428588;return GH_PLACE_OK;
}

gh_scene_placement_status gh_om3b0_initialize_001b2548(gh_om3b0_state *s,gh_om_object *o,const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x3b0||o->view.size!=0x640||!b->init)return GH_PLACE_ARGUMENT;
 gh_om_init_state *c=&s->common;*out=0;c->frontier=0;int inherited=0;
 gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(c,o,b,&inherited);
 if(e||!inherited)return e?e:GH_PLACE_UNSUPPORTED;uint8_t *p=o->view.bytes;uint32_t pc=0;
 if(!s->stage){int present=0;
  if(gh_hitarea_object_create_001fe218(b->init,&o->view,1,&c->hitarea,&present,&pc)){
   c->frontier=pc?pc:0x1fe218;return GH_PLACE_UNSUPPORTED;}
  c->hitarea_created=(uint8_t)present;put(p,0x600,0);s->stage=1;
 }
 if(s->stage==1){
  if(c->hitarea_created){const gh_actor_part *root;int index;const uint32_t offset[3]={0};
   if(gh_actor_model_part_at(&c->model,0,&root)){c->frontier=0x14bfe0;return GH_PLACE_BOUNDS;}
   if(!b->shapes||gh_hitarea_add_sphere_001fdaf0(&c->hitarea,b->shapes,root->bytes+0x80,offset,0x40100000,&index,&pc)){
    c->frontier=pc?pc:0x1fdaf0;return GH_PLACE_UNSUPPORTED;}
   put(c->hitarea.bytes,0,w(c->hitarea.bytes)|1u);
  }
  s->stage=2;
 }
 if(s->stage==2){
  const uint16_t hp=1000;memcpy(p+0x548,&hp,2);memcpy(p+0x54a,&hp,2);
  put(p,0x5b8,w(p+0x5b8)|8u);put(p,0x624,0);p[0x62c]=0;p[0x2f5]=0;
  put(p,0x620,0x3fe66666);put(p,0x628,0x3d1374bc);
  /* Original14A398(0,true), then14A398(40,false). */
  for(unsigned i=0;i<c->model.script.mesh_count;i++){const gh_actor_node_packets *node;
   if(gh_actor_model_packet_at(&c->model,i,&node)){c->frontier=0x14b6f8;return GH_PLACE_BOUNDS;}
   if(node->node[0x40c]==0)put(node->node,0x380,w(node->node+0x380)&~1u);
   else if(node->node[0x40c]==0x40)put(node->node,0x380,w(node->node+0x380)|1u);
  }
  p[0x62d]=0;s->stage=3;
 }
 c->frontier=0;*out=1;return GH_PLACE_OK;
}
const gh_om_object *gh_om3b0_registered_owner(const gh_actor_model *m,const gh_om_factory **out)
{
 if(out)*out=NULL;const gh_om_factory *f=NULL;const gh_om_object *o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||o->source.type!=0x3b0||o->stage!=7||o->view.size!=0x640||
    o->view.original_vtable214!=0x428588||w(o->view.bytes+0x214)!=0x428588||
    w(o->view.bytes+0x2fc)>>16!=0x3b0||!o->source.bytes||o->source.size!=64||
    !o->resource_manager||o->resource.kind!=0x3b0||gh_game_objects_validate_source(o->resource_manager,
     &o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 const gh_om3b0_state *s=(const gh_om3b0_state*)o->initialization;
 if(s->stage!=3||s->common.stage!=3||&s->common.model!=m||!m->ready||!m->parts_ready||m->native_identity!=m)return NULL;
 if(out)*out=f;return o;
}
gh_scene_placement_status gh_om3b0_abort(gh_om3b0_state *s)
{
 if(!s)return GH_PLACE_ARGUMENT;gh_scene_placement_status e=gh_om_initialize_abort(&s->common);
 if(!e)memset(s,0,sizeof(*s));return e;
}

/* Actual OL21/OL22 constructors and controls, using the existing canonical
 * model/quad/Sub owners. Original guest pointer slots remain typed. */
static float ol2_float(const void *p){float v;memcpy(&v,p,4);return v;}
static void ol2_vf0(uint8_t *p){memset(p,0,12);put(p,12,0x3f800000);}
static gh_scene_placement_status ol2_stop(gh_om_init_state *s,uint32_t pc,gh_scene_placement_status status)
{s->frontier=pc;return status;}
gh_scene_placement_status gh_ol21_construct_0017d5d0(void *memory,size_t bytes,gh_title_player_view *out)
{
 if(!memory||!out||bytes<0x680)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,bytes,out);if(status)return status;
 uint8_t *p=memory;put(p,0x214,0x421f20);out->original_vtable214=0x421f20;
 for(unsigned i=0;i<4;i++)ol2_vf0(p+0x610+16*i);
 memset(p+0x654,0,9*4);return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol22_construct_0017e0f8(void *memory,size_t bytes,gh_title_player_view *out)
{
 if(!memory||!out||bytes<0x780)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,bytes,out);if(status)return status;
 uint8_t *p=memory;put(p,0x214,0x421fe8);out->original_vtable214=0x421fe8;
 for(unsigned off=0x660;off<=0x730;off+=16)ol2_vf0(p+off);
 memset(p+0x610,0,3);memset(p+0x614,0,8);memset(p+0x61c,0,8*4);
 memset(p+0x640,0,16);memset(p+0x740,0,16);ol2_vf0(p+0x770);return GH_PLACE_OK;
}
static const gh_om_object *ol2_owner(const gh_actor_model *model,unsigned kind,const gh_om_factory **out)
{
 if(out)*out=NULL;const gh_om_factory *factory=NULL;const gh_om_object *o=gh_om_registered_model_owner(model,&factory);
 if(!o||!factory||o->runtime_created||o->source.type!=kind||o->view.size!=(kind==0x421?0x680u:0x780u)||
    o->view.original_vtable214!=(kind==0x421?0x421f20u:0x421fe8u)||w(o->view.bytes+0x214)!=o->view.original_vtable214||
    o->initialization->stage!=4||!o->source.bytes||o->source.size<64||w(o->view.bytes+0x2fc)>>16!=kind||
    !o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=factory;return o;
}
const gh_om_object *gh_ol21_registered_owner(const gh_actor_model *model,const gh_om_factory **out){return ol2_owner(model,0x421,out);}
const gh_om_object *gh_ol22_registered_owner(const gh_actor_model *model,const gh_om_factory **out){return ol2_owner(model,0x422,out);}
gh_scene_placement_status gh_ol21_initialize_0017d680(gh_ol21_state *s,gh_om_object *o,const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x421||o->view.size!=0x680)return GH_PLACE_ARGUMENT;
 *out=0;int returned=0;gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,&returned);
 if(status||!returned)return status?status:ol2_stop(&s->common,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 if(s->common.stage==4){*out=1;return GH_PLACE_OK;}
 const uint8_t *attributes=elf_at(b->elf,b->elf_bytes,0x421f00,32);
 if(!attributes||!b->dynamic)return ol2_stop(&s->common,0x17dcb8,GH_PLACE_UNSUPPORTED);
 while(s->quad_stage<9){unsigned i=s->quad_stage;float width,height=2,offset[3]={0,1,0},rotation[3]={0};
  const uint32_t bits[]={0x40866666,0x3fc90fdb,0x40490fdb,0xbfeccccc,0xc02ccccc};float values[5];memcpy(values,bits,sizeof(values));
  fenv_t saved;if(feholdexcept(&saved))return ol2_stop(&s->common,0x17dcb8,GH_PLACE_UNSUPPORTED);
  if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);return ol2_stop(&s->common,0x17dcb8,GH_PLACE_UNSUPPORTED);}
  if(i<8){volatile float angle=values[1]*(float)(i%4);angle=angle-values[2];rotation[1]=angle;
   volatile float size=i<4?values[0]-.25f:values[0]+1.2f;width=size;offset[2]=i<4?values[3]:values[4];
  }else{rotation[0]=-values[1];offset[1]=0;volatile float size=values[0]-.5f;width=height=size;}
  if(fesetenv(&saved))return ol2_stop(&s->common,0x17dcb8,GH_PLACE_UNSUPPORTED);
  int present=0;gh_scene_dynamic_status result=gh_scene_dynamic_quad_create_0012e990(b->dynamic,&o->view,o->view.bytes+0x80,
    offset,rotation,width,height,attributes+(i==8?16:0),s->quads+i,&present);
  if(result)return ol2_stop(&s->common,b->dynamic->frontier?b->dynamic->frontier:0x12e990,GH_PLACE_UNSUPPORTED);
  if(s->quads[i]&&gh_scene_dynamic_box_bind_slot(b->dynamic,s->quads[i],s->quads+i))return ol2_stop(&s->common,0x12e990,GH_PLACE_UNSUPPORTED);
  put(o->view.bytes,0x654+i*4,0);s->quad_stage++;
 }
 s->common.stage=4;s->common.frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol22_initialize_0017e1e8(gh_ol22_state *s,gh_om_object *o,const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x422||o->view.size!=0x780)return GH_PLACE_ARGUMENT;
 *out=0;int returned=0;gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,&returned);
 if(status||!returned)return status?status:ol2_stop(&s->common,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 if(s->common.stage==3){uint8_t *p=o->view.bytes;put(p,0x250,w(p+0x250)|0x10000u);put(p,0x5b8,w(p+0x5b8)|8u);p[0x600]=0;s->common.stage=4;}
 s->common.frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol21_release_derived_0017df88(gh_ol21_state *s)
{
 if(!s||!s->common.object||!s->common.bindings)return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings *b=s->common.bindings;gh_om_object *o=s->common.object;
 for(unsigned i=0;i<9;i++){
  if(w(o->view.bytes+0x654+i*4))return ol2_stop(&s->common,0x12ec58,GH_PLACE_UNSUPPORTED);
  if(s->quads[i]){gh_scene_dynamic_box_view v;if(!b->dynamic||gh_scene_dynamic_box_view_at(b->dynamic,s->quads[i],&v)||
    v.actor!=&o->view||v.matrix!=o->view.bytes+0x80||gh_scene_dynamic_box_abort(b->dynamic,s->quads[i]))return ol2_stop(&s->common,0x12ec58,GH_PLACE_UNSUPPORTED);}
 }
 return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol21_abort(gh_ol21_state *s)
{
 if(!s)return GH_PLACE_ARGUMENT;if(s->common.object){gh_scene_placement_status e=gh_ol21_release_derived_0017df88(s);if(e)return e;}
 return gh_om_initialize_abort(&s->common);
}
gh_scene_placement_status gh_ol21_init_move_0017db60(gh_om_object *o,const float start[3],const float end[3],float duration,gh_frame_random *aux,uint32_t *pc)
{
 if(!pc)return GH_PLACE_ARGUMENT;*pc=0x17db60;
 if(!o||!o->initialization||gh_ol21_registered_owner(&o->initialization->model,NULL)!=o||!start||!end||!aux||
    aux->policy!=GH_FRAME_CHOP_REFERENCE||!o->initialization->bindings->init||!(duration>0)||!isfinite(duration))return GH_PLACE_ARGUMENT;
 for(unsigned i=0;i<3;i++)if(!isfinite(start[i])||!isfinite(end[i]))return GH_PLACE_ARGUMENT;
 gh_game_mt random=o->initialization->bindings->init->random;gh_frame_random next=*aux;uint32_t draw;uint8_t byte;
 if(gh_game_mt_next_0030f348(&random,&draw)){*pc=0x31d000;return GH_PLACE_UNSUPPORTED;}
 if(gh_frame_random_byte_0031cef8(&next,&byte)){*pc=0x31cef8;return GH_PLACE_UNSUPPORTED;}
 float unit;const uint32_t unit_bits=gh_frame_unit_bits_0030f518_word(draw);memcpy(&unit,&unit_bits,4);
 float velocity[3]={0},position[3];memcpy(position,o->view.alias_f0,12);
 fenv_t saved;if(feholdexcept(&saved))return GH_PLACE_UNSUPPORTED;
 if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);return GH_PLACE_UNSUPPORTED;}
 volatile float scale=duration*unit;
 for(unsigned i=0;i<3;i+=2){volatile float difference=end[i]-start[i];volatile float speed=difference/duration;velocity[i]=speed;
  volatile float offset=speed*scale;volatile float value=start[i]+offset;position[i]=value;}
 if(!(byte&1)){velocity[0]=-velocity[0];velocity[2]=-velocity[2];}
 if(fesetenv(&saved))return GH_PLACE_UNSUPPORTED;
 for(unsigned i=0;i<3;i++)if(!isfinite(velocity[i])||!isfinite(position[i]))return GH_PLACE_UNSUPPORTED;
 uint8_t *p=o->view.bytes;memcpy(p+0x610,o->view.alias_f0,12);memcpy(p+0x620,start,12);memcpy(p+0x630,end,12);memcpy(p+0x640,velocity,12);memcpy(o->view.alias_f0,position,12);
 o->initialization->bindings->init->random=random;*aux=next;*pc=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol22_set_fix(gh_om_object *o,int opening,uint32_t *pc)
{
 if(!pc)return GH_PLACE_ARGUMENT;*pc=opening?0x17e6a0:0x17e738;
 if((opening!=0&&opening!=1)||!o||!o->initialization||gh_ol22_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 uint8_t *p=o->view.bytes;if(p[0x601]!=(opening?0:1)){*pc=0;return GH_PLACE_OK;}
 gh_actor_model *m=&o->initialization->model;unsigned index=opening?0:1;
 if(m->part_count>index){const gh_actor_part *part;if(gh_actor_model_part_at(m,index,&part))return GH_PLACE_BOUNDS;
  put(part->bytes,0x100,opening?0xbfc90fdb:0x3fc90fdb);put(part->bytes,0x104,0);put(part->bytes,0x108,0);}
 p[0x601]=(uint8_t)opening;p[0x600]=0;memset(p+0x2f4,0,4);((gh_ol22_state*)o->initialization)->pending_sound=0;*pc=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol22_set_open_0017e678(gh_om_object *o,uint32_t *pc)
{
 if(!pc)return GH_PLACE_ARGUMENT;*pc=0x17e678;
 if(!o||!o->initialization||gh_ol22_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 uint8_t *p=o->view.bytes;if(!p[0x601]){p[0x600]=1;memset(p+0x2f4,0,4);p[0x2f4]=1;}*pc=0;return GH_PLACE_OK;
}
/* Moving bridge enters real Sub and reaches its exact global sound frontier.
 * Source-model updates remain in the enclosing original1B76D8 frame tail. */
gh_scene_placement_status gh_ol22_move_0017e230(gh_om_object *o,const struct gh_om_frame_runtime *r,uint32_t *pc)
{
 if(!pc)return GH_PLACE_ARGUMENT;*pc=0x17e230;
 if(!o||!o->initialization||gh_ol22_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 uint8_t *p=o->view.bytes;gh_ol22_state *s=(gh_ol22_state*)o->initialization;const unsigned state=p[0x2f4];
 if(!state){*pc=0;return GH_PLACE_OK;}if(state!=1&&state!=2)return GH_PLACE_UNSUPPORTED;
 if(!r||!r->init||!r->canonical_rate)return GH_PLACE_UNSUPPORTED;
 if(s->pending_sound)goto sound;
 if(!p[0x2f5]){
  if((state==1&&p[0x601]==1)||(state==2&&!p[0x601])){memset(p+0x2f4,0,4);*pc=0;return GH_PLACE_OK;}
  const float offset[]={state==1?-0x1.921fb6p+0f:0x1.921fb6p+0f,0,0};
  memset(&s->motion,0,sizeof(s->motion));memset(&s->rotation,0,sizeof(s->rotation));
  if(gh_om_sub_init_rotation_001c6988(&s->motion,p+0x610,GH_OM_SUB_BYTES,&s->common.model,0,90,offset,.2f,0,pc)||
     gh_om_sub_vibration_001c7d50(p+0x610,GH_OM_SUB_BYTES,5,5,2,.5f,2,pc))return GH_PLACE_UNSUPPORTED;
  p[0x2f5]=1;p[0x2f6]=p[0x2f7]=0;uint16_t timer=7;memcpy(p+0x602,&timer,2);
 }
 if(p[0x2f5]==1){int16_t timer;memcpy(&timer,p+0x602,2);
  if(timer<0){p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;if(state==1){s->pending_sound=1;goto sound;}}
  timer--;memcpy(p+0x602,&timer,2);*pc=0;return GH_PLACE_OK;
 }
 if(p[0x2f5]==2){int moving;float rate=ol2_float(r->init->enemies+0x548);
  if(gh_om_sub_rotation_move_001c3f38(&s->motion,&s->rotation,rate,*r->canonical_rate,&r->init->random,&moving,pc))return GH_PLACE_UNSUPPORTED;
  memset(&s->rotation,0,sizeof(s->rotation));
  if(!moving){if(state==1){s->pending_sound=2;goto sound;}
   p[0x601]=p[0x600]=0;p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;uint16_t timer=15;memcpy(p+0x602,&timer,2);}
  *pc=0;return GH_PLACE_OK;
 }
 if(p[0x2f5]==3){int16_t timer;memcpy(&timer,p+0x602,2);if(timer<0)memset(p+0x2f4,0,4);timer--;memcpy(p+0x602,&timer,2);*pc=0;return GH_PLACE_OK;}
 return GH_PLACE_UNSUPPORTED;
 sound:
 *pc=0x2cb8a0;if(!r->origin_sound)return GH_PLACE_UNSUPPORTED;
 {uint32_t at=0;const unsigned pending=s->pending_sound;
  gh_object_step_status e=r->origin_sound(r->context,2,pending==1?0x1f:0x20,&at);
  if(e){if(at)*pc=at;return GH_PLACE_UNSUPPORTED;}
  s->pending_sound=0;
  if(pending==1){int16_t timer;memcpy(&timer,p+0x602,2);timer--;memcpy(p+0x602,&timer,2);}
  else{p[0x601]=1;p[0x600]=0;p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;uint16_t timer=15;memcpy(p+0x602,&timer,2);}
 }
 *pc=0;return GH_PLACE_OK;
}

/* OL2B's initializer180698 produces these writable-static source angles once
 * at boot. The three Fix methods only read XYZ; native part W is preserved. */
static const uint32_t ol2b_angles[3][3][3]={
 {{0xbe12565c,0x3f6ce0b5,0x3f83bfca},{0,0x3faf5c09,0},{0xbe2ce0a5,0x3eaa5b87,0xbc607978}},
 {{0xbe6e8ec8,0x3f538d8a,0x3f182678},{0,0x3f5bd3e5,0},{0xbeb5d4db,0x3ee1c52c,0xbeaa3011}},
 {{0xbd5b9cfe,0x3f89a233,0x3f43f7e7},{0,0x4008b8dc,0},{0xbc99b360,0x3df92358,0xbc16fbee}}
};
gh_scene_placement_status gh_ol2b_construct_0017fb48(void*data,size_t bytes,gh_title_player_view*out){
 if(!data||!out)return GH_PLACE_ARGUMENT;if(bytes<0xa30)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,bytes,out);if(e)return e;
 uint8_t*p=data;put(p,0x214,0x422560);out->original_vtable214=0x422560;
 for(unsigned n=0;n<3;n++){uint8_t*r=p+0x600+n*0x160;
  for(unsigned k=0x50;k<=0x120;k+=16){memset(r+k,0,12);put(r,k+12,0x3f800000);}
  r[0]=r[1]=r[2]=0;put(r,4,0);put(r,8,0);memset(r+0xc,0,32);memset(r+0x30,0,16);memset(r+0x130,0,16);
 }return GH_PLACE_OK;
}
static gh_scene_placement_status ol2b_fix(gh_om_object*o,unsigned state){
 uint8_t*p=o->view.bytes;if(w(p+0xa24)==state)return GH_PLACE_OK;
 gh_actor_model*m=&o->initialization->model;
 for(unsigned i=0;i<3&&i<m->part_count;i++){const gh_actor_part*part;gh_actor_model_status e=gh_actor_model_part_at(m,(int)i,&part);if(e)return GH_PLACE_BOUNDS;memcpy(part->bytes+0x100,ol2b_angles[state][i],12);}
 put(p,0xa24,state);memset(p+0x2f4,0,4);return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol2b_initialize_0017fc58(gh_om_init_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x42b)return GH_PLACE_ARGUMENT;
 *out=0;int inherited=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(s,o,b,&inherited);if(e)return e;if(!inherited){s->frontier=0x1b6fb8;return GH_PLACE_UNSUPPORTED;}
 if(s->stage==3){uint8_t*p=o->view.bytes;put(p,0x5b8,w(p+0x5b8)|8u);put(p,0x250,w(p+0x250)|0x10000u);p[0xa29]=p[0xa28]=0;put(p,0xa24,2);
  e=ol2b_fix(o,1);if(e){s->frontier=0x180388;return e;}s->stage=4;
 }s->frontier=0;*out=1;return GH_PLACE_OK;
}
const gh_om_object *gh_ol2b_registered_owner(const gh_actor_model*m,const gh_om_factory**out){
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||o->source.type!=0x42b||o->stage!=7||o->view.size!=0xa30||o->view.original_vtable214!=0x422560||w(o->view.bytes+0x214)!=0x422560||!o->initialization||o->initialization->stage!=4||&o->initialization->model!=m||!o->source.bytes||o->source.size!=64||gh_om_record_type(o->source.bytes,o->source.version)!=0x42b||(w(o->view.bytes+0x2fc)>>16)!=0x42b||!o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=f;return o;
}
gh_scene_placement_status gh_ol2b_control(gh_om_object*o,uint32_t entry,uint32_t*pc){
 if(!pc)return GH_PLACE_ARGUMENT;*pc=entry;
 if(!o||!o->initialization||gh_ol2b_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 unsigned state=0,fix=0;switch(entry){case 0x180310:state=1;break;case 0x180338:state=2;break;case 0x180360:state=0;break;case 0x180388:state=1;fix=1;break;case 0x180440:state=2;fix=1;break;case 0x1804f8:state=0;fix=1;break;
  case 0x1805a8:if(!o->view.bytes[0xa29]){*pc=0x306528;return GH_PLACE_UNSUPPORTED;}*pc=0;return GH_PLACE_OK;
  case 0x180648:if(o->view.bytes[0xa29]){*pc=0x306168;return GH_PLACE_UNSUPPORTED;}*pc=0;return GH_PLACE_OK;
  default:return GH_PLACE_ARGUMENT;
 }
 gh_scene_placement_status e=GH_PLACE_OK;if(fix)e=ol2b_fix(o,state);else if(w(o->view.bytes+0xa24)!=state){memset(o->view.bytes+0x2f4,0,4);o->view.bytes[0x2f4]=(uint8_t)(state==0?3:state);}
 if(!e)*pc=0;return e;
}
gh_scene_placement_status gh_ol2b_get_state_00180688(const gh_om_object*o,int*out,uint32_t*pc){
 if(!pc||!out)return GH_PLACE_ARGUMENT;*pc=0x180688;if(!o||!o->initialization||gh_ol2b_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;*out=(int32_t)w(o->view.bytes+0xa24);*pc=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol2b_is_active_00180690(const gh_om_object*o,int*out,uint32_t*pc){
 if(!pc||!out)return GH_PLACE_ARGUMENT;*pc=0x180690;if(!o||!o->initialization||gh_ol2b_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;*out=o->view.bytes[0xa28];*pc=0;return GH_PLACE_OK;
}

gh_scene_placement_status gh_ol2c_construct_001808e8(void*data,size_t bytes,gh_title_player_view*out){
 if(!data||!out)return GH_PLACE_ARGUMENT;if(bytes<0x780)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,bytes,out);if(e)return e;uint8_t*p=data;put(p,0x214,0x4226a8);out->original_vtable214=0x4226a8;uint8_t*r=p+0x610;
 for(unsigned k=0x50;k<=0x120;k+=16){memset(r+k,0,12);put(r,k+12,0x3f800000);}r[0]=r[1]=r[2]=0;put(r,4,0);put(r,8,0);memset(r+0xc,0,32);memset(r+0x30,0,16);memset(r+0x130,0,16);return GH_PLACE_OK;
}
static gh_scene_placement_status ol2c_fail(gh_om_init_state*s,uint32_t pc,gh_scene_placement_status e){s->frontier=pc;return e;}
gh_scene_placement_status gh_ol2c_initialize_00180a10(gh_om_init_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x42c)return GH_PLACE_ARGUMENT;*out=0;int original=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(s,o,b,&original);if(e)return e;if(!original)return ol2c_fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);uint8_t*p=o->view.bytes;
 if(s->stage==3){if(!b->init)return ol2c_fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);uint32_t pc=0;int present=0;gh_hitarea_status he=gh_hitarea_object_create_001fe218(b->init,&o->view,1,&s->hitarea,&present,&pc);if(he)return ol2c_fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);s->hitarea_created=(uint8_t)present;put(p,0x60c,0);s->stage=4;}
 if(s->stage==4){if(s->hitarea_created){if(!b->shapes)return ol2c_fail(s,0x1fdaf0,GH_PLACE_UNSUPPORTED);const gh_actor_part*part;if(gh_actor_model_part_at(&s->model,0,&part))return ol2c_fail(s,0x14bfe0,GH_PLACE_BOUNDS);const uint32_t center[3]={0,0x3fc00000,0x3f000000};uint32_t pc=0;int index;gh_hitarea_status he=gh_hitarea_add_sphere_001fdaf0(&s->hitarea,b->shapes,part->bytes+0x80,center,0x3f333333,&index,&pc);if(he)return ol2c_fail(s,pc?pc:0x1fdaf0,GH_PLACE_UNSUPPORTED);put(s->hitarea.bytes,0,w(s->hitarea.bytes)|1u);if(gh_hitarea_object_set_active_001fd668(&s->hitarea,1,&pc))return ol2c_fail(s,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);}const uint16_t hp=0x129;memcpy(p+0x548,&hp,2);memcpy(p+0x54a,&hp,2);s->stage=5;}
 if(s->stage==5){const uint8_t*attr=elf_at(b->elf,b->elf_bytes,0x422630,96);if(!attr||!b->dynamic)return ol2c_fail(s,0x12ead8,GH_PLACE_UNSUPPORTED);
  const float center[3]={0,1.75f,0},rotation[3]={0};const uint32_t dims[3]={0x40066666,0x40666666,0x3fd9999a};float dimensions[3];memcpy(dimensions,dims,12);int present=0;gh_om_door_geometry*g=&s->geometry_state;gh_scene_dynamic_status de=gh_scene_dynamic_box_create_0012ead8(b->dynamic,&o->view,p+0x80,center,rotation,dimensions,attr,&g->box,&present);if(de)return ol2c_fail(s,b->dynamic->frontier?b->dynamic->frontier:0x12ead8,GH_PLACE_UNSUPPORTED);
  g->object=o;g->owner=b->dynamic;g->complete=1;if(g->box&&gh_scene_dynamic_box_bind_slot(g->owner,g->box,&g->box))return ol2c_fail(s,0x12ead8,GH_PLACE_UNSUPPORTED);
  put(p,0x5b8,w(p+0x5b8)|0x188u);put(p,0x5a0,w(p+0x5a0)|0x10u);const uint16_t zero=0;memcpy(p+0x600,&zero,2);p[0x770]=p[0x771]=0;s->stage=6;
 }s->frontier=0;*out=1;return GH_PLACE_OK;
}
const gh_om_object *gh_ol2c_registered_owner(const gh_actor_model*m,const gh_om_factory**out){
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||o->source.type!=0x42c||o->stage!=7||o->view.size!=0x780||o->view.original_vtable214!=0x4226a8||w(o->view.bytes+0x214)!=0x4226a8||!o->initialization||o->initialization->stage!=6||&o->initialization->model!=m||!o->source.bytes||o->source.size!=64||gh_om_record_type(o->source.bytes,o->source.version)!=0x42c||(w(o->view.bytes+0x2fc)>>16)!=0x42c||!o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;if(out)*out=f;return o;
}
gh_scene_placement_status gh_ol2c_fire_flag(const gh_om_object*o,int start,int*out,uint32_t*pc){
 if(!pc||!out)return GH_PLACE_ARGUMENT;*pc=start?0x1815d0:0x1815d8;if((start!=0&&start!=1)||!o||!o->initialization||gh_ol2c_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;*out=o->view.bytes[start?0x770:0x771];*pc=0;return GH_PLACE_OK;
}

static uint32_t door2_vtable(unsigned kind){return kind==0x40a?0x420920:kind==0x40d?0x420d68:kind==0x41d?0x421c80:kind==0x424?0x422178:0;}
gh_scene_placement_status gh_om_door2_construct(uint16_t kind,void*data,size_t n,gh_title_player_view*out){
 const uint32_t vt=door2_vtable(kind);if(!vt)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status e=gh_om35f_construct_001b0b70(data,n,out);if(e)return e;
 put(data,0x214,vt);out->original_vtable214=vt;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_door2_initialize(gh_om_door2_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){
 if(!s||!o||!b||!out||o->runtime_created||!door2_vtable(o->source.type))return GH_PLACE_ARGUMENT;
 *out=0;s->frontier=0;int inherited=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&inherited);
 if(e)return fail(s,s->common.frontier,e);if(!inherited)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);uint8_t*p=o->view.bytes;
 const uint32_t width=o->source.type==0x424?0x40b8f5c3:o->source.type==0x40a?0x40800000:o->source.type==0x41d?0x40870a3d:0x404ccccd;
 const uint32_t height=o->source.type==0x424?0x40b00000:o->source.type==0x40a?0x40833333:o->source.type==0x41d?0x4073f7cf:0x40466666;
 if(!s->stage){put(p,0x600,width);put(p,0x604,height);put(p,0x608,0x3e4ccccd);s->stage=1;}
 if(s->stage==1){const uint8_t*attributes=elf_at(b->elf,b->elf_bytes,0x4293c0,96);
  if(!attributes||!b->dynamic)return fail(s,0x1bda00,GH_PLACE_UNSUPPORTED);
  float size[3];memcpy(size,p+0x600,12);fenv_t saved;
  if(feholdexcept(&saved))return fail(s,0x1bda00,GH_PLACE_UNSUPPORTED);
  if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);return fail(s,0x1bda00,GH_PLACE_UNSUPPORTED);}
  const float offset[3]={0,size[1]*.5f,0},rotation[3]={0};
  volatile float dx=size[0]+.1f,dy=size[1]+.1f,dz=size[2]+.1f;const float dimensions[3]={dx,dy,dz};int present=0;
  if(fesetenv(&saved))return fail(s,0x1bda00,GH_PLACE_UNSUPPORTED);
  gh_scene_dynamic_status de=gh_scene_dynamic_box_create_0012ead8(b->dynamic,&o->view,p+0x80,offset,rotation,dimensions,attributes,&s->box,&present);
  if(de)return fail(s,b->dynamic->frontier?b->dynamic->frontier:0x12ead8,GH_PLACE_UNSUPPORTED);
  if(s->box&&gh_scene_dynamic_box_bind_slot(b->dynamic,s->box,&s->box))return fail(s,0x12ead8,GH_PLACE_UNSUPPORTED);
  put(p,0x77c,0);s->stage=2;
 }
 if(s->stage==2){put(p,0x5b8,w(p+0x5b8)|8u);put(p,0x770,o->source.type==0x424?0x40b33333:o->source.type==0x40a?0x40866666:o->source.type==0x41d?0x40800000:0x404ccccd);
  if(o->source.type!=0x40a&&o->source.type!=0x424)put(p,0x5a0,w(p+0x5a0)|0x10u);s->stage=5;}
 *out=1;return GH_PLACE_OK;
}
const gh_om_object *gh_om_door2_registered_owner(const gh_actor_model*m,const gh_om_factory**out){
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created)return NULL;
 if(o->source.type==0x35f)return gh_om35ef_registered_owner(m,out);
 const uint32_t vt=door2_vtable(o->source.type);if(!vt)return NULL;
 const gh_om_door2_state*s=(const gh_om_door2_state*)o->initialization;
 if(s->stage!=5||&s->common.model!=m||o->view.size!=0x780||o->view.original_vtable214!=vt||w(o->view.bytes+0x214)!=vt||
  !o->source.bytes||o->source.size<64||w(o->view.bytes+0x2fc)>>16!=o->source.type||!o->resource_manager||
  gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=f;return o;
}
gh_scene_placement_status gh_om_door2_release_derived(gh_om_door2_state*s){
 if(!s||!s->common.object||!s->common.bindings||!door2_vtable(s->common.object->source.type))return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings*b=s->common.bindings;gh_om_object*o=s->common.object;
 if(w(o->view.bytes+0x77c))return fail(s,0x12ec58,GH_PLACE_UNSUPPORTED);
 if(s->box){gh_scene_dynamic_box_view box;if(!b->dynamic||gh_scene_dynamic_box_view_at(b->dynamic,s->box,&box)||
  box.actor!=&o->view||box.matrix!=o->view.bytes+0x80||gh_scene_dynamic_box_abort(b->dynamic,s->box))return fail(s,0x12ec58,GH_PLACE_UNSUPPORTED);}
 return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_door2_abort(gh_om_door2_state*s){
 if(!s)return GH_PLACE_ARGUMENT;gh_scene_placement_status e;
 if(s->common.object){e=gh_om_door2_release_derived(s);if(e)return e;}
 e=gh_om_initialize_abort(&s->common);if(!e)memset(s,0,sizeof(*s));return e;
}
static gh_scene_placement_status door2_control(gh_om_object*o,unsigned command,uint32_t*pc){
 const uint32_t at=command==1?0x1bdbf8:0x1bdc20;if(pc)*pc=0;
 if(!o||!o->initialization||gh_om_door2_registered_owner(&o->initialization->model,NULL)!=o){if(pc)*pc=at;return GH_PLACE_ARGUMENT;}
 uint8_t*p=o->view.bytes;if((command==1&&!p[0x774])||(command==2&&p[0x774]==1)){p[0x2f4]=(uint8_t)command;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;}return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_door2_set_open_001bdbf8(gh_om_object*o,uint32_t*pc){return door2_control(o,1,pc);}
gh_scene_placement_status gh_om_door2_set_close_001bdc20(gh_om_object*o,uint32_t*pc){return door2_control(o,2,pc);}
static gh_scene_placement_status door2_fix(gh_om_object*o,int opening,uint32_t*pc){
 const uint32_t at=opening?0x1bdc48:0x1bdce8;if(pc)*pc=0;
 if(!o||!o->initialization||gh_om_door2_registered_owner(&o->initialization->model,NULL)!=o){if(pc)*pc=at;return GH_PLACE_ARGUMENT;}
 uint8_t*p=o->view.bytes;if(p[0x774]!=(opening?0:1))return GH_PLACE_OK;
 /* Virtual2A9458 returns F0; virtual1B7E50 copies XYZ to490/F0 and marks10. */
 uintptr_t base=(uintptr_t)p,alias=(uintptr_t)o->view.alias_f0;
 if(!alias||alias<base||alias-base>o->view.size||12>o->view.size-(alias-base)){if(pc)*pc=0x1b7e50;return GH_PLACE_BOUNDS;}
 float pos[3],height;memcpy(pos,o->view.alias_f0,12);memcpy(&height,p+0x770,4);
 volatile float y=((opening!=0)==(w(p+0x778)==0))?pos[1]+height:pos[1]-height;pos[1]=y;
 memmove(p+0x490,pos,12);memmove(o->view.alias_f0,p+0x490,12);put(p,0x5b8,w(p+0x5b8)|0x10u);
 p[0x774]=(uint8_t)(opening!=0);memset(p+0x2f4,0,4);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_door2_set_open_fix_001bdc48(gh_om_object*o,uint32_t*pc){return door2_fix(o,1,pc);}
gh_scene_placement_status gh_om_door2_set_close_fix_001bdce8(gh_om_object*o,uint32_t*pc){return door2_fix(o,0,pc);}
gh_scene_placement_status gh_om_door2_set_open_type_001bdda0(gh_om_object*o,int type,uint32_t*pc){
 if(pc)*pc=0;if(!o||!o->initialization||gh_om_door2_registered_owner(&o->initialization->model,NULL)!=o){if(pc)*pc=0x1bdda0;return GH_PLACE_ARGUMENT;}
 uint8_t*p=o->view.bytes;if(w(p+0x778)==(uint32_t)type)return GH_PLACE_OK;
 const int open=p[0x774]==1;gh_scene_placement_status e;if(open){e=door2_fix(o,0,pc);if(e)return e;}
 put(p,0x778,(uint32_t)type);if(open)return door2_fix(o,1,pc);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_door2_is_open_001bdd90(const gh_om_object*o,int*out,uint32_t*pc){
 if(pc)*pc=0;if(!out||!o||!o->initialization||gh_om_door2_registered_owner(&o->initialization->model,NULL)!=o){if(pc)*pc=0x1bdd90;return GH_PLACE_ARGUMENT;}
 *out=o->view.bytes[0x774];return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_door2_is_moving_001bdd98(const gh_om_object*o,int*out,uint32_t*pc){
 if(pc)*pc=0;if(!out||!o||!o->initialization||gh_om_door2_registered_owner(&o->initialization->model,NULL)!=o){if(pc)*pc=0x1bdd98;return GH_PLACE_ARGUMENT;}
 *out=o->view.bytes[0x775];return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_door2_set_height_001bdd88(gh_om_object*o,float height,uint32_t*pc){
 if(pc)*pc=0;if(!o||!o->initialization||gh_om_door2_registered_owner(&o->initialization->model,NULL)!=o){if(pc)*pc=0x1bdd88;return GH_PLACE_ARGUMENT;}
 memcpy(o->view.bytes+0x770,&height,4);return GH_PLACE_OK;
}

/* Original cOm4f -> cOm5f relationship; no host pointer is written into790. */
static gh_scene_placement_status control_fail(uint32_t*pc,uint32_t at,gh_scene_placement_status e){if(pc)*pc=at;return e;}
const gh_om_object *gh_om34f_registered_owner(const gh_actor_model*m,const gh_om_factory**out){
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||o->source.type!=0x34f||o->view.size!=0x7a0||!o->initialization||o->initialization->stage!=6||
  o->view.original_vtable214!=0x427230||w(o->view.bytes+0x214)!=0x427230||
  (w(o->view.bytes+0x2fc)>>16)!=0x34f||!o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=f;return o;
}
gh_scene_placement_status gh_om34f_set_angles_001a4fe0(gh_om_object*o,float open,float close,uint32_t*pc)
{
 if(pc)*pc=0;
 if(!o||!o->initialization||gh_om34f_registered_owner(&o->initialization->model,NULL)!=o)
  return control_fail(pc,0x1a4fe0,GH_PLACE_ARGUMENT);
 const gh_actor_part*part=NULL;
 if(o->initialization->model.part_count&&gh_actor_model_part_at(&o->initialization->model,0,&part))
  return control_fail(pc,0x1a4fe0,GH_PLACE_UNSUPPORTED);
 uint8_t*p=o->view.bytes;memcpy(p+0x794,&open,4);memcpy(p+0x798,&close,4);
 if(part){put(part->bytes,0x100,w(p+(p[0x761]==1?0x794:0x798)));put(part->bytes,0x104,0);put(part->bytes,0x108,0);}
 return GH_PLACE_OK;
}
gh_scene_placement_status gh_om34f_set_event_mode_001a4f20(gh_om_object*o,uint8_t mode,uint32_t*pc)
{
 if(pc)*pc=0;
 if(!o||!o->initialization||gh_om34f_registered_owner(&o->initialization->model,NULL)!=o)
  return control_fail(pc,0x1a4f20,GH_PLACE_ARGUMENT);
 o->view.bytes[0x763]=mode;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om34f_open_fix_001a4e00(gh_om_object*o,uint32_t*pc)
{
 if(pc)*pc=0;
 if(!o||!o->initialization||gh_om34f_registered_owner(&o->initialization->model,NULL)!=o)
  return control_fail(pc,0x1a4e00,GH_PLACE_ARGUMENT);
 uint8_t*p=o->view.bytes;if(p[0x761])return GH_PLACE_OK;
 if(o->initialization->model.part_count){const gh_actor_part*part;
  if(gh_actor_model_part_at(&o->initialization->model,0,&part))return control_fail(pc,0x1a4e00,GH_PLACE_UNSUPPORTED);
  put(part->bytes,0x100,w(p+0x794));put(part->bytes,0x104,0);put(part->bytes,0x108,0);
 }
 p[0x761]=1;p[0x2f7]=p[0x760]=p[0x2f4]=p[0x2f5]=p[0x2f6]=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om34f_close_fix_001a4e88(gh_om_object*o,uint32_t*pc){
 if(pc)*pc=0;if(!o||!o->initialization||gh_om34f_registered_owner(&o->initialization->model,NULL)!=o)return control_fail(pc,0x1a4e88,GH_PLACE_ARGUMENT);
 uint8_t*p=o->view.bytes;if(p[0x761]!=1)return GH_PLACE_OK;
 if(o->initialization->model.part_count){const gh_actor_part*part;if(gh_actor_model_part_at(&o->initialization->model,0,&part))return control_fail(pc,0x14bfe0,GH_PLACE_UNSUPPORTED);
  put(part->bytes,0x100,w(p+0x798));put(part->bytes,0x104,0);put(part->bytes,0x108,0);}
 p[0x2f7]=p[0x761]=p[0x760]=p[0x2f4]=p[0x2f5]=p[0x2f6]=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om34f_set_lock_001a4f28(gh_om_object*o,int on,uint32_t*pc){
 if(pc)*pc=0;if((on!=0&&on!=1)||!o||!o->initialization||gh_om34f_registered_owner(&o->initialization->model,NULL)!=o)return control_fail(pc,0x1a4f28,GH_PLACE_ARGUMENT);
 o->view.bytes[0x762]=(uint8_t)on;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om34f_is_open_001a4f10(const gh_om_object*o,int*open,uint32_t*pc){
 if(pc)*pc=0;if(!open||!o||!o->initialization||gh_om34f_registered_owner(&o->initialization->model,NULL)!=o)return control_fail(pc,0x1a4f10,GH_PLACE_ARGUMENT);
 *open=o->view.bytes[0x761];return GH_PLACE_OK;
}
gh_scene_placement_status gh_om34f_connect_door_001a4f30(gh_om_object*o,gh_om_object*door,uint32_t*pc){
 if(pc)*pc=0;const gh_om_factory*lf=NULL,*df=NULL;
 if(!o||!o->initialization||gh_om34f_registered_owner(&o->initialization->model,&lf)!=o||!door||!door->initialization||door->source.type!=0x35f||gh_om35ef_registered_owner(&door->initialization->model,&df)!=door||lf->bindings.pools!=df->bindings.pools||lf->bindings.work!=df->bindings.work)return control_fail(pc,0x1a4f30,GH_PLACE_ARGUMENT);
 gh_om34f_state*s=(gh_om34f_state*)o->initialization;s->door_factory=df;s->door_pools=df->bindings.pools;s->door_handle=door->handle;s->door_cached=door;
 put(o->view.bytes,0x790,door->handle);return GH_PLACE_OK;
}
static gh_scene_placement_status door_command(gh_om_object*door,unsigned command,uint32_t*pc){
 if(pc)*pc=0;if(!door||!door->initialization||door->source.type!=0x35f||gh_om35ef_registered_owner(&door->initialization->model,NULL)!=door)return control_fail(pc,command==1?0x1bdbf8:0x1bdc20,GH_PLACE_ARGUMENT);
 uint8_t*p=door->view.bytes;if((command==1&&!p[0x774])||(command==2&&p[0x774]==1)){p[0x2f4]=(uint8_t)command;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;}return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35f_set_open_001bdbf8(gh_om_object*d,uint32_t*pc){return door_command(d,1,pc);}
gh_scene_placement_status gh_om35f_set_close_001bdc20(gh_om_object*d,uint32_t*pc){return door_command(d,2,pc);}
gh_scene_placement_status gh_om34f_sync_door_001a4f38(gh_om_object*o,uint32_t*pc){
 if(pc)*pc=0;const gh_om_factory*lf=NULL;
 if(!o||!o->initialization||gh_om34f_registered_owner(&o->initialization->model,&lf)!=o)return control_fail(pc,0x1a4f38,GH_PLACE_ARGUMENT);
 const gh_om34f_state*s=(const gh_om34f_state*)o->initialization;const uint8_t*p=o->view.bytes;
 if(!w(p+0x790)&&!s->door_handle)return GH_PLACE_OK;
 void*registered=NULL;
 /* Registry lookup precedes every cached-object or cached-factory dereference. */
 if(!s->door_factory||s->door_pools!=lf->bindings.pools||w(p+0x790)!=s->door_handle||
  gh_room_object_lookup(lf->bindings.pools,s->door_handle,GH_ROOM_OBJECT_OM,s->door_factory,&registered)||registered!=s->door_cached)return control_fail(pc,0x1a4f38,GH_PLACE_ARGUMENT);
 gh_om_object*door=registered;const gh_om_factory*df=NULL;
 if(!door->initialization||door->source.type!=0x35f||gh_om35ef_registered_owner(&door->initialization->model,&df)!=door||df!=s->door_factory)return control_fail(pc,0x1a4f38,GH_PLACE_ARGUMENT);
 const uint8_t*d=door->view.bytes;
 if(p[0x761]==1&&!d[0x774]&&!d[0x775])return gh_om35f_set_open_001bdbf8(door,pc);
 if(!p[0x761]&&d[0x774]==1&&!d[0x775])return gh_om35f_set_close_001bdc20(door,pc);
 return GH_PLACE_OK;
}
