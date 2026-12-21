/* Original315A50 / cOm50: runtime8D0, seven original60-byte fragments. */
#include "game_om350.h"
#include "game_om_base.h"
#include "game_om_frame.h"
#include "game_actor_model_nodes.h"
#include <string.h>
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static void half(void*p,uint16_t n){memcpy(p,&n,2);}
static gh_scene_placement_status stop(gh_om350_state*s,uint32_t pc){s->common.frontier=pc;return GH_PLACE_UNSUPPORTED;}
gh_scene_placement_status gh_om350_construct_001a5100(void*data,size_t n,gh_title_player_view*out)
{
 if(!data||!out||n!=0x8d0)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,n,out);if(e)return e;
 uint8_t*p=data;put(p+0x214,0x4272f8);out->original_vtable214=0x4272f8;
 for(unsigned off=0x600;off<=0x610;off+=16){memset(p+off,0,12);put(p+off+12,0x3f800000);}
 for(unsigned i=0;i<7;i++){uint8_t*r=p+0x630+i*0x60;for(unsigned j=0;j<5;j++){memset(r+j*16,0,12);put(r+j*16+12,0x3f800000);}r[0x54]=0;}
 return GH_PLACE_OK;
}
static int part0(gh_om350_state*s,const gh_actor_part**part){return gh_actor_model_part_at(&s->common.model,0,part);}
gh_scene_placement_status gh_om350_initialize_001a5208(gh_om350_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out)
{
 if(!s||!o||!b||!out||!o->runtime_created||o->runtime_kind!=0x350||o->runtime_resource_id!=0xffff||o->source.bytes||!o->view.bytes||o->view.size!=0x8d0||o->view.original_vtable214!=0x4272f8||word(o->view.bytes+0x214)!=0x4272f8||o->resource.kind!=0x350)return GH_PLACE_ARGUMENT;
 *out=0;int made=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&made);if(e)return e;if(!made)return stop(s,0x1b6fb8);
 uint8_t*p=o->view.bytes;uint32_t pc=0;int created=0,index;const gh_actor_part*root=NULL;const uint32_t zero[3]={0,0,0};
 if(s->common.stage==3){if(!b->init)return stop(s,0x1fe0e8);if(gh_hitarea_object_create_001fe0e8(b->init,&o->view,2,&s->attack,&created,&pc))return stop(s,pc?pc:0x1fe0e8);s->attack_created=(uint8_t)created;s->common.stage=4;}
 if(s->common.stage==4){if(s->attack_created){if(!b->shapes||part0(s,&root))return stop(s,0x1fdaf0);if(gh_hitarea_add_sphere_001fdaf0(&s->attack,b->shapes,root->bytes+0x80,zero,0x40000000,&index,&pc))return stop(s,pc?pc:0x1fdaf0);}s->common.stage=5;}
 if(s->common.stage==5){if(s->attack_created){half(s->attack.bytes+0x46,0x55);put(s->attack.bytes+0x4c,100);if(gh_hitarea_object_set_active_001fd668(&s->attack,0,&pc))return stop(s,pc?pc:0x1fd668);}s->common.stage=6;}
 if(s->common.stage==6){if(!b->init)return stop(s,0x1fe218);if(gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&created,&pc))return stop(s,pc?pc:0x1fe218);s->common.hitarea_created=(uint8_t)created;s->common.stage=7;}
 if(s->common.stage==7){if(s->common.hitarea_created){if(!b->shapes||part0(s,&root))return stop(s,0x1fdaf0);if(gh_hitarea_add_sphere_001fdaf0(&s->common.hitarea,b->shapes,root->bytes+0x80,zero,0x40200000,&index,&pc))return stop(s,pc?pc:0x1fdaf0);}s->common.stage=8;}
 if(s->common.stage==8){if(s->common.hitarea_created){put(s->common.hitarea.bytes,word(s->common.hitarea.bytes)|1);if(gh_hitarea_object_set_active_001fd668(&s->common.hitarea,1,&pc))return stop(s,pc?pc:0x1fd668);}half(p+0x548,20);half(p+0x54a,20);s->common.stage=9;}
 if(s->common.stage==9){if(!b->solids)return stop(s,0x1346f8);if(gh_collision_solid_create_unit_001346f8(b->solids,b->packet_heap,&o->view,0,0x3e99999a,&s->solid,&pc))return stop(s,pc?pc:0x1346f8);s->solid_created=1;s->common.stage=10;}
 if(s->common.stage==10){if(part0(s,&root))return stop(s,0x134880);if(gh_collision_solid_create_sphere_00134880(b->solids,&o->view,root->bytes+0x80,zero,0x3ff33333,&s->sphere,&pc))return stop(s,pc?pc:0x134880);s->common.stage=11;}
 if(s->common.stage==11){
  for(unsigned i=0;i<s->common.model.script.mesh_count;i++){const gh_actor_node_packets*packet;if(gh_actor_model_packet_at(&s->common.model,i,&packet))return stop(s,0x14b6f8);uint8_t*n=packet->node;if(n[0x40c]==0||n[0x40c]==0x40){uint32_t flags=word(n+0x380)|0x2000u;put(n+0x380,n[0x40c]==0?flags&~1u:flags|1u);}}
  put(p+0x250,word(p+0x250)|0x10000u);put(p+0x5b8,word(p+0x5b8)|8u);s->common.stage=12;
 }
 if(s->common.stage==12){uintptr_t base=(uintptr_t)p,alias=(uintptr_t)o->view.alias_f0;if(alias<base||alias-base>o->view.size||12>o->view.size-(alias-base))return stop(s,0x1b7e50);memset(p+0x490,0,12);memset(o->view.alias_f0,0,12);memset(p+0x100,0,12);put(p+0x5b8,word(p+0x5b8)|0x10u);s->common.stage=13;}
 s->common.frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om350_abort(gh_om350_state*s)
{
 if(!s)return GH_PLACE_ARGUMENT;uint32_t pc=0;
 if(s->common.hitarea_created){if(gh_hitarea_shapes_abort_object(&s->common.hitarea,&pc)||gh_hitarea_object_release_empty_001fe278(&s->common.hitarea,&pc))return stop(s,pc?pc:0x1fe278);s->common.hitarea_created=0;}
 if(s->attack_created){if(gh_hitarea_shapes_abort_object(&s->attack,&pc)||gh_hitarea_object_release_empty_001fe278(&s->attack,&pc))return stop(s,pc?pc:0x1fe148);s->attack_created=0;}
 if(s->solid_created){if(!s->common.bindings||!s->common.object||gh_collision_solid_release_unit_001347e8(s->common.bindings->solids,&s->common.object->view,&pc))return stop(s,pc?pc:0x1347e8);s->solid_created=0;s->solid=NULL;s->sphere=NULL;}
 return gh_om_initialize_abort(&s->common);
}
const gh_om_object*gh_om350_registered_owner(const gh_actor_model*m,const gh_om_factory**out)
{
 if(out)*out=NULL;if(!m||m->native_identity!=m||!m->ready||!m->parts_ready||!m->pools||!m->work||!m->root.bytes||m->root.size!=0x8d0||m->root.original_vtable214!=0x4272f8||word(m->root.bytes+0x214)!=0x4272f8||(word(m->root.bytes+0x2fc)>>16)!=0x350)return NULL;
 const gh_room_pools*p=m->pools;if(!p->initialized||!p->objects||p->object_slots>p->object_capacity)return NULL;
 for(size_t i=0;i<p->object_slots;i++){const gh_room_object_binding*r=p->objects+i;if(r->kind!=GH_ROOM_OBJECT_OM||!r->owner||!r->object)continue;const gh_om_factory*f=r->owner;const gh_om_object*o=r->object;
  if(!f->bound||f->bindings.pools!=p||f->bindings.work!=m->work||!o->runtime_created||o->runtime_kind!=0x350||o->runtime_resource_id!=0xffff||o->source.bytes||o->stage!=4||!o->registered||o->handle!=r->handle||!o->acquired||!o->initialization||&o->initialization->model!=m||o->initialization->stage!=13||o->initialization->bindings!=f->bindings.initializer||o->view.bytes!=m->root.bytes||o->view.alias_f0!=m->root.alias_f0||o->resource.kind!=0x350||!o->resource_manager||!o->resource.file_extent_known||!o->resource.file_extent||o->resource.file_extent>o->resource.size||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  void*same=NULL;if(gh_room_object_lookup(p,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o)continue;
  if(out)*out=f;return o;
 }return NULL;
}


/* One resource/C1 certificate shared by SEQ provenance and its native voice. */
const gh_om_object*gh_om350_sequence_owner(const gh_actor_motion*m)
{
 const gh_om_object*o=m?gh_om350_registered_owner(m->b.model,NULL):NULL;if(!o)return NULL;
 const gh_om350_state*s=(const gh_om350_state*)o->initialization;const gh_actor_motion_invocation*c=&m->original_call;
 if(m!=&s->motion||!s->transition.complete||m->b.model->motion_owner!=m||!m->bound||!m->complete||!m->sequence_valid||
    m->b.work!=m->b.model->work||m->b.resource!=o->resource.bytes||m->b.resource_bytes!=o->resource.file_extent||
    m->motion.bytes!=o->resource.bytes||m->motion.size!=o->resource.file_extent||o->resource.file_extent<0x14||
    m->motion.offset!=word(o->resource.bytes+0xc)||m->sequence_offset!=word(o->resource.bytes+0x10)||
    m->flags||m->start_frame_bits||m->blend_frames||m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||
    m->b.borrowed_resource_pools||m->b.borrowed_resource_handle||m->b.borrowed_resource_snapshot_known||m->b.borrowed_sequence_resource||
    !c->complete||!c->release_previous||c->model!=m->b.model||c->work!=m->b.work||c->resource!=m->b.resource||
    c->resource_bytes!=m->b.resource_bytes||c->motion_offset!=m->motion.offset||c->candidate_offset!=m->sequence_offset||
    c->start_frame_bits||c->blend_frames||c->flags)return NULL;
 return o;
}

int gh_om350_motion_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags)
{
 const gh_om_object*o=b?gh_om350_registered_owner(b->model,NULL):NULL;
 return o&&b->work==b->model->work&&b->resource==o->resource.bytes&&b->resource_bytes==o->resource.file_extent&&b->resource_bytes>=0x14&&!start&&!blend&&!flags&&!o->view.bytes[0x2f4]&&!o->view.bytes[0x2f5]&&motion==word(b->resource+0xc)&&candidate==word(b->resource+0x10);
}
int gh_om350_effect_request(const gh_actor_model*m,const gh_effect_create_call*c)
{
 const gh_om_object*o=gh_om350_registered_owner(m,NULL);if(!o||!c)return 0;const gh_om350_state*s=(const gh_om350_state*)o->initialization;
 return c==&s->effect&&c->request.actor==&o->view&&c->request.bank==1&&c->request.index==2&&c->request.mode==-1&&c->request.selector==-1&&!o->view.bytes[0x2f4]&&!o->view.bytes[0x2f5]&&s->transition.complete&&s->motion.complete&&s->motion.bound&&s->motion.b.model==m&&s->motion.b.resource==o->resource.bytes&&s->motion.motion.offset==word(o->resource.bytes+0xc)&&s->motion.sequence_offset==word(o->resource.bytes+0x10)&&!s->motion.flags&&!s->motion.start_frame_bits&&!s->motion.blend_frames;
}
