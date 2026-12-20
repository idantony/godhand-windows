/* Original35E316000/1B0290/1B0340; 35F316070/1B0B70/1B0BD0.
 * Native owned collision objects, no guest-pointer adoption or empty Init. */
#include "game_om35ef.h"
#include "game_om_base.h"
#include "game_om_frame.h"
#include <string.h>
#include <fenv.h>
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

/* Original cOm4f -> cOm5f relationship; no host pointer is written into790. */
static gh_scene_placement_status control_fail(uint32_t*pc,uint32_t at,gh_scene_placement_status e){if(pc)*pc=at;return e;}
const gh_om_object *gh_om34f_registered_owner(const gh_actor_model*m,const gh_om_factory**out){
 if(out)*out=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om_registered_model_owner(m,&f);
 if(!o||!f||o->runtime_created||o->source.type!=0x34f||o->view.size!=0x7a0||!o->initialization||o->initialization->stage!=6||
  o->view.original_vtable214!=0x427230||w(o->view.bytes+0x214)!=0x427230||
  (w(o->view.bytes+0x2fc)>>16)!=0x34f||!o->resource_manager||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return NULL;
 if(out)*out=f;return o;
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
