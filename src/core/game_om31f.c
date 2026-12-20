/* Original314780/193EA8/194080 cOm1F, shared native owners. */
#include "game_om31f.h"
#include "game_om_base.h"
#include "game_actor_model_nodes.h"
#include <string.h>
static uint32_t rd(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static unsigned hh(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static void wr(uint8_t*p,unsigned o,uint32_t n){memcpy(p+o,&n,4);}
static void vf0(uint8_t*p){const uint32_t v[]={0,0,0,0x3f800000};memcpy(p,v,16);}
static gh_scene_placement_status fail(gh_om31f_state*s,uint32_t pc){s->common.frontier=pc;return GH_PLACE_UNSUPPORTED;}
gh_scene_placement_status gh_om31f_construct_00193ea8(void*memory,size_t n,gh_title_player_view*out)
{
 if(!memory||!out)return GH_PLACE_ARGUMENT;if(n<0xb30)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(memory,n,out);if(e)return e;
 uint8_t*p=memory;wr(p,0x214,0x424b68);out->original_vtable214=0x424b68;vf0(p+0x620);
 for(unsigned i=0;i<9;++i){for(unsigned j=0;j<5;++j)vf0(p+0x630+i*0x60+j*16);p[0x630+i*0x60+0x54]=0;}
 for(unsigned o=0x9e0;o<=0xab0;o+=16)vf0(p+o);
 p[0x990]=p[0x991]=p[0x992]=0;const unsigned zeros[]={0x994,0x998,0x9c0,0x9c4,0x9c8,0x9cc,0xac0,0xac4,0xac8,0xacc};
 for(unsigned i=0;i<sizeof(zeros)/sizeof(*zeros);++i)wr(p,zeros[i],0);for(unsigned i=0;i<8;++i)wr(p,0x99c+4*i,0);
 vf0(p+0xb10);wr(p,0x614,0);wr(p,0xb20,0);return GH_PLACE_OK;
}
const gh_om_object *gh_om31f_registered_owner(const gh_actor_model*m,const gh_om_factory**factory)
{
 if(factory)*factory=NULL;if(!m||m->native_identity!=m||!m->ready||!m->parts_ready||!m->bound||!m->pools||!m->work||m->work->room!=0x404)return NULL;
 const gh_room_pools*p=m->pools;if(!p->initialized||!p->objects||p->object_slots>p->object_capacity)return NULL;
 for(size_t i=0;i<p->object_slots;++i){const gh_room_object_binding*b=p->objects+i;if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_factory*f=b->owner;const gh_om_object*o=b->object;
  if(!f->bound||f->bindings.pools!=p||f->bindings.work!=m->work||!o->registered||!o->acquired||o->runtime_created||o->handle!=b->handle||
     (o->stage!=4&&o->stage!=7)||o->source.type!=0x31f||!o->source.bytes||o->source.size<64||o->source.type!=gh_om_record_type(o->source.bytes,o->source.version)||
     !o->initialization||!o->view.bytes||o->view.size!=0xb30||o->view.original_vtable214!=0x424b68||rd(o->view.bytes+0x214)!=0x424b68||hh(o->view.bytes+0x2fe)!=0x31f||
     o->resource.kind!=0x31f||!o->resource.file_extent_known||!o->resource.file_extent||o->resource.file_extent>o->resource.size||!o->resource_manager)continue;
  const gh_om31f_state*s=(const gh_om31f_state*)o->initialization;
  if(s->stage<10||&s->common.model!=m||s->common.object!=o||s->common.bindings!=f->bindings.initializer||m->root.bytes!=o->view.bytes||m->root.size!=o->view.size||
     m->root.alias_f0!=o->view.alias_f0||!s->bank_registered||!s->effects||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  if(factory)*factory=f;return o;
 }return NULL;
}
int gh_om31f_init_effect_request(const gh_actor_model*m,const gh_effect_create_call*c)
{
 const gh_om_object*o=gh_om31f_registered_owner(m,NULL);if(!o||!c||!c->active)return 0;const gh_om31f_state*s=(const gh_om31f_state*)o->initialization;
 return s->stage==10&&c==&s->init_effect&&c->request.actor==&o->view&&c->request.bank==1&&c->request.index==1&&c->request.mode==1&&c->request.selector==-1&&
   !c->configuration_model&&!c->attachment_selector&&rd(o->view.bytes+0x548)==0x00780078&&!rd(o->view.bytes+0x600)&&!rd(o->view.bytes+0x2f4);
}
int gh_om31f_direct_sound_request(const gh_actor_model *m,const gh_motion_sound_request *r)
{
 const gh_om_object *o=gh_om31f_registered_owner(m,NULL);if(!o||!r)return 0;
 const gh_om31f_state *s=(const gh_om31f_state *)o->initialization;const gh_actor_part *part=NULL;
 if(!s->direct_sound_active||r!=&s->direct_sound||s->stage!=12||
    gh_actor_model_part_at(m,1,&part)||r->model!=m||r->actor!=&o->view||r->other_actor||r->part!=part||
    r->bank!=2||r->argument7||r->argument8||r->sequence_owner)return 0;
 const uint8_t *p=o->view.bytes;
 /* First invocation of original1947C8, before its B20 handle write. */
 if(s->direct_sound_site==0x194994&&r->program==0xb5)return rd(p+0x2f4)==1&&!rd(p+0xb20);
 if(s->direct_sound_site==0x194f58&&r->program==0xb6)return rd(p+0x2f4)==0x00020201u&&
  s->cycle_effect.complete&&s->cycle_effect.count==2&&gh_om31f_cycle_effect_request(m,&s->cycle_effect);
 if(s->direct_sound_site==0x194fe4&&r->program==0xb7)return rd(p+0x2f4)==0x00030201u&&hh(p+0xaf0)==0xffff&&
  p[0xaf3]==1&&p[0x990]==0&&p[0x991]==1&&rd(p+0x9c0)==0x41f00000u&&s->cycle_effect.complete;
 return 0;
}
int gh_om31f_cycle_effect_request(const gh_actor_model *m,const gh_effect_create_call *c)
{
 const gh_om_object *o=gh_om31f_registered_owner(m,NULL);if(!o||!c||!c->active)return 0;
 const gh_om31f_state *s=(const gh_om31f_state *)o->initialization;
 return s->stage==12&&c==&s->cycle_effect&&c->request.bank==0x177&&c->request.index==1&&
  c->request.actor==&o->view&&!c->request.mode&&c->request.selector==-1&&!c->configuration_model&&!c->attachment_selector&&
  rd(o->view.bytes+0x2f4)==0x00020201u&&o->view.bytes[0xaf3]==1&&o->view.bytes[0x990]==7&&
  s->press_motion.stage==2&&s->press_motion.model==m&&s->press_motion.record==o->view.bytes+0x990&&
  s->press_motion.part_index==2&&!s->press_output.moving&&s->press_applied==s->press_output.count;
}
static gh_scene_placement_status layer(gh_om31f_state*s,unsigned value,int visible)
{
 for(unsigned i=0;i<s->common.model.script.mesh_count;++i){const gh_actor_node_packets*n;if(gh_actor_model_packet_at(&s->common.model,i,&n))return fail(s,0x14b6f8);
  if(n->node[0x40c]==value&&gh_actor_model_node_mask_flags(&s->common.model,i,0x380,~1u,visible?0:1))return fail(s,0x1b7280);
 }return GH_PLACE_OK;
}
gh_scene_placement_status gh_om31f_initialize_00194080(gh_om31f_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out)
{
 if(!s||!o||!b||!b->work||!out||o->runtime_created||o->source.type!=0x31f)return GH_PLACE_ARGUMENT;*out=0;int original=0;
 gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);if(e||!original)return e?e:fail(s,0x1b6fb8);
 uint8_t*p=o->view.bytes;uint32_t pc=0;const gh_actor_part*p2,*p1;
 if(gh_actor_model_part_at(&s->common.model,2,&p2)||gh_actor_model_part_at(&s->common.model,1,&p1))return fail(s,0x14bfe0);
 const uint32_t center[]={0,0,0},extent[]={0x40066667,0x40200000,0x40066667};int present,index;
 if(!s->stage){if(!b->init)return fail(s,0x1fe0e8);if(gh_hitarea_object_create_001fe0e8(b->init,&o->view,2,&s->attack,&present,&pc))return fail(s,pc?pc:0x1fe0e8);s->attack_created=(uint8_t)(present&&!s->attack.fallback);wr(p,0x608,0);s->stage=1;}
 if(s->stage==1){if(s->attack.bytes){if(!b->shapes)return fail(s,0x1fd9d8);if(gh_hitarea_add_box_001fd9d8(&s->attack,b->shapes,p2->bytes+0x80,center,center,extent,&index,&pc))return fail(s,pc?pc:0x1fd9d8);wr(p,0x610,(uint32_t)index);}s->stage=2;}
 if(s->stage==2){if(s->attack.bytes){uint16_t kind=0x54;memcpy(s->attack.bytes+0x46,&kind,2);wr(s->attack.bytes,0x4c,9999);wr(s->attack.bytes,0,rd(s->attack.bytes)|1);if(gh_hitarea_object_set_active_001fd668(&s->attack,0,&pc))return fail(s,pc?pc:0x1fd668);}s->stage=3;}
 if(s->stage==3){if(gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->common.hitarea,&present,&pc))return fail(s,pc?pc:0x1fe218);s->common.hitarea_created=(uint8_t)present;wr(p,0x604,0);s->stage=4;}
 if(s->stage==4){if(s->common.hitarea_created){if(!b->shapes)return fail(s,0x1fd9d8);if(gh_hitarea_add_box_001fd9d8(&s->common.hitarea,b->shapes,p2->bytes+0x80,center,center,extent,&index,&pc))return fail(s,pc?pc:0x1fd9d8);wr(p,0x60c,(uint32_t)index);}s->stage=5;}
 if(s->stage==5){if(s->common.hitarea_created&&gh_hitarea_object_set_active_001fd668(&s->common.hitarea,1,&pc))return fail(s,pc?pc:0x1fd668);wr(p,0x548,0x00780078);s->stage=6;}
 if(s->stage==6){if(!b->solids)return fail(s,0x1346f8);if(gh_collision_solid_create_unit_001346f8(b->solids,b->packet_heap,&o->view,0,0x3e99999a,&s->solid,&pc))return fail(s,pc?pc:0x1346f8);s->stage=7;}
 if(s->stage==7){const uint32_t c[]={0,0x3f800000,0};gh_collision_native_sphere*sp=NULL;if(gh_collision_solid_create_sphere_00134880(b->solids,&o->view,p2->bytes+0x80,c,0x3fb33333,&sp,&pc))return fail(s,pc?pc:0x134880);s->stage=8;}
 if(s->stage==8){if(layer(s,0x42,0))return GH_PLACE_UNSUPPORTED;for(unsigned i=3;i<9&&i<s->common.model.part_count;++i)wr(s->common.model.parts[i].bytes,0x154,rd(s->common.model.parts[i].bytes+0x154)|0x18u);
  wr(p,0x5b8,(rd(p+0x5b8)&~0x40u)|0x1188);wr(p,0x250,rd(p+0x250)|0x10000u);
  wr(p1->bytes,0x154,rd(p1->bytes+0x154)&~0x18u);if(gh_actor_model_update_hierarchy_00149eb8(&s->common.model,GH_STATIC_BINARY32_REFERENCE))return fail(s,s->common.model.frontier?s->common.model.frontier:0x149eb8);
  if(layer(s,0,1))return GH_PLACE_UNSUPPORTED;wr(p,0x600,0);wr(p1->bytes,0x154,rd(p1->bytes+0x154)|0x18u);s->stage=9;}
 if(s->stage==9){if(!b->effects||!b->effects->storage.effects)return fail(s,0x305758);gh_bundle bundle;gh_bundle_entry bank;if(gh_bundle_open(o->resource.bytes,o->resource.file_extent,&bundle)||gh_bundle_find(&bundle,"EFF",0,&bank))return fail(s,0x305758);
  s->effect_bank=(gh_effect_view){bank.bytes,bank.size};s->effects=b->effects->storage.effects;if(gh_game_effects_register_177_00305758(s->effects,s->effect_bank))return fail(s,s->effects->frontier?s->effects->frontier:0x305758);s->bank_registered=1;s->stage=10;}
 if(s->stage==10){if(!b->effects||b->effects->storage.effects!=s->effects||b->effects->work!=b->work||b->effects->random!=&b->init->random)return fail(s,0x306528);
  if(!s->init_effect.active){const gh_effect_create_request request={1,1,&o->view,1,-1};if(gh_effect_create_begin(&s->init_effect,&request))return fail(s,0x306528);}
  gh_effect_create_bindings fx=*b->effects;fx.model=&s->common.model;if(gh_game_effect_create_00306528(&s->init_effect,&fx))return fail(s,s->init_effect.frontier?s->init_effect.frontier:0x306528);s->stage=11;}
 if(s->stage==11){wr(p,0x2f4,0);s->stage=12;}s->common.frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om31f_abort(gh_om31f_state*s)
{
 if(!s)return GH_PLACE_ARGUMENT;uint32_t pc=0;int live=0;
 if(s->effects&&(gh_effect_create_actor_has_live_refs(s->effects,&s->common.object->view,&live)||live))return GH_PLACE_BUSY;
 if(s->bank_registered){if(gh_game_effects_release_177_00305778(s->effects,s->effect_bank))return fail(s,s->effects->frontier?s->effects->frontier:0x305778);s->bank_registered=0;}
 if(s->solid){if(gh_collision_solid_release_unit_001347e8(s->common.bindings->solids,&s->common.object->view,&pc))return fail(s,pc?pc:0x1347e8);s->solid=NULL;}
 if(s->attack_created){int original;if(gh_hitarea_object_clear_shapes_001fd580(&s->attack,&original,&pc)||gh_hitarea_object_release_empty_001fe278(&s->attack,&pc))return fail(s,pc?pc:0x1fe148);s->attack_created=0;}
 return gh_om_initialize_abort(&s->common);
}
