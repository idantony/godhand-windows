/* Original3161C0/1B1B38 cOm71. Shared methods are independent of room. */
#include "game_om371.h"
#include "game_om_base.h"
#include "game_om_frame.h"
#include "game_actor_model_material.h"
#include <string.h>
static uint32_t word(const uint8_t *p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(uint8_t *p,size_t o,uint32_t n){memcpy(p+o,&n,4);}
static gh_scene_placement_status stop(gh_om371_state*s,uint32_t pc){s->common.frontier=pc;return GH_PLACE_UNSUPPORTED;}
gh_scene_placement_status gh_om371_construct_001b1b38(void*p,size_t n,gh_title_player_view*v){
 if(!p||!v||n!=0x610)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(p,n,v);if(e)return e;
 put(p,0x214,0x4283d8);put(p,0x600,0);memset((uint8_t*)p+0x604,0,2);v->original_vtable214=0x4283d8;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om371_initialize_001b1bd0(gh_om371_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){
 if(!s||!o||!b||!out||!o->runtime_created||o->runtime_kind!=0x371||o->source.bytes||
    o->view.size!=0x610||o->view.original_vtable214!=0x4283d8||word(o->view.bytes+0x214)!=0x4283d8||o->resource.kind!=0x371)return GH_PLACE_ARGUMENT;
 *out=0;int common=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&common);if(e)return e;if(!common)return stop(s,0x1b6fb8);
 uint8_t*p=o->view.bytes;uint32_t pc=0;
 if(s->common.stage==3){put(p,0x5b8,word(p+0x5b8)|8u);if(!b->solids)return stop(s,0x1346f8);
  if(gh_collision_solid_create_unit_001346f8(b->solids,b->packet_heap,&o->view,6,0x3dcccccd,&s->solid,&pc))return stop(s,pc?pc:0x1346f8);
  s->solid_created=1;s->common.stage=4;}
 if(s->common.stage==4){const uint32_t center[3]={0,0x3f000000,0};
  if(gh_collision_solid_create_sphere_00134880(b->solids,&o->view,p+0x80,center,0x3ecccccd,&s->sphere,&pc))return stop(s,pc?pc:0x134880);
  p[0x2f4]=0;s->common.stage=5;}
 s->common.frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om371_abort(gh_om371_state*s){
 if(!s)return GH_PLACE_ARGUMENT;
 if(s->solid_created){uint32_t pc=0;if(!s->common.bindings||!s->common.object||gh_collision_solid_release_unit_001347e8(s->common.bindings->solids,&s->common.object->view,&pc))return stop(s,pc?pc:0x1347e8);s->solid_created=0;s->solid=NULL;s->sphere=NULL;}
 return gh_om_initialize_abort(&s->common);
}
const gh_om_object *gh_om371_registered_owner(const gh_actor_model*m,const gh_om_factory**out){
 if(out)*out=NULL;
 if(!m||m->native_identity!=m||!m->ready||!m->parts_ready||!m->pools||!m->work||!m->root.bytes||m->root.size!=0x610||m->root.original_vtable214!=0x4283d8||word(m->root.bytes+0x214)!=0x4283d8||(word(m->root.bytes+0x2fc)>>16)!=0x371)return NULL;
 const gh_room_pools*p=m->pools;if(!p->initialized||!p->objects||p->object_slots>p->object_capacity)return NULL;
 for(size_t i=0;i<p->object_slots;i++){const gh_room_object_binding*b=p->objects+i;if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_factory*f=b->owner;const gh_om_object*o=b->object;
  if(!f->bound||f->bindings.pools!=p||f->bindings.work!=m->work||!o->runtime_created||o->runtime_kind!=0x371||o->runtime_resource_id!=0xffff||o->source.bytes||o->stage!=4||!o->registered||o->handle!=b->handle||!o->acquired||!o->initialization||&o->initialization->model!=m||o->initialization->stage!=5||o->initialization->bindings!=f->bindings.initializer||o->view.bytes!=m->root.bytes||o->view.alias_f0!=m->root.alias_f0||o->view.original_vtable214!=0x4283d8||o->view.size!=0x610||o->resource.kind!=0x371||!o->resource_manager||!o->resource.file_extent_known||!o->resource.file_extent||o->resource.file_extent>o->resource.size||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  void*same=NULL;gh_actor_model*model=NULL;if(gh_room_object_lookup(p,o->handle,GH_ROOM_OBJECT_OM,f,&same)||same!=o||gh_om_factory_model_at(f,o->handle,&model)||model!=m)continue;
  if(out)*out=f;return o;
 }return NULL;
}
/* 1B1C78 -> 14FB48. Run and stumble each publish at most one attached
 * request in a frame. Match the copied queue to the live sequence window. */
static int race_sequence_record(const gh_om_object *o, const gh_actor_motion *m)
{
  const uint8_t *p = o->view.bytes, *data = o->resource.bytes;
  const size_t size = o->resource.file_extent;
  if (!m->sequence_valid || !m->b.work || m->b.work->room || m->b.resource != data ||
      m->b.resource_bytes != size || size < 0x54 || m->sequence_offset > size ||
      size - m->sequence_offset < 0x20 || p[0x3ae] != 1 || p[0x3af])
    return 0;
  const uint8_t *seq = data + m->sequence_offset, *q = p + 0x3b0;
  const int run = m->sequence_offset == word(data + 0x18);
  if ((!run && m->sequence_offset != word(data + 0x50)) || m->motion.bytes != data ||
      m->motion.size != size || m->motion.offset != word(data + (run ? 0x14 : 0x4c)) ||
      q[0] != (run ? 0 : 1) || q[1] != (run ? 0x54 : 1) || word(q + 4) != (run ? 1u : UINT32_MAX) ||
      q[8] != 0xff || q[9] != 1)
    return 0;
  const unsigned count = run ? 2 : 1;
  if (word(seq + 0x14) != ((count << 16) | 0x20) || size - m->sequence_offset < 0x20 + count * 12)
    return 0;
  for (unsigned i = 0; i < count; ++i) {
    const uint8_t *row = seq + 0x20 + i * 12;
    const float first = (float)(row[4] | row[5] << 8);
    if (first <= m->sequence_time && m->sequence_time < first + m->sequence_window &&
        word(row) == word(q + 4) && row[7] == q[0] && row[8] == q[1] && row[9] == q[8] && row[10] == q[9] &&
        !row[6] && !row[11])
      return 1;
  }
  return 0;
}

/* The two original OM71 SEQ effects use distinct authored banks.
 * Check the complete EST row and its ordinal before retaining an emitter. */
int gh_om371_sequence_row(uint32_t bank, uint32_t index, unsigned ordinal, const uint8_t *row,
                          size_t row_bytes)
{
  static const uint64_t stumble[] = {UINT64_C(0x8bd9bedae2bbec4e), UINT64_C(0x998a1c7e2a211f3a),
                                     UINT64_C(0xa2458d09862aa932), UINT64_C(0xb3a9bf25d32cb659),
                                     UINT64_C(0xfc52bdda3253c5e3), UINT64_C(0xf14908670cf13233),
                                     UINT64_C(0x226df6f03c529d88)};
  if (!row || row_bytes != 0x2f0)
    return 0;
  uint64_t expected;
  if (!bank && index == 0x54 && !ordinal)
    expected = UINT64_C(0x21a837db64728e06);
  else if (bank == 1 && index == 1 && ordinal < sizeof stumble / sizeof *stumble)
    expected = stumble[ordinal];
  else
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (size_t i = 0; i < row_bytes; ++i)
    hash = (hash ^ row[i]) * UINT64_C(0x100000001b3);
  return hash == expected;
}
int gh_om371_sequence_effect_request(const gh_actor_model *model, const gh_effect_create_call *call)
{
  if (!model || !call || !call->active || call->complete || !call->request.actor ||
      call->request.actor->size != 0x610 || model != call->configuration_model)
    return 0;
  const gh_om_object *o = gh_om371_registered_owner(model, NULL);
  if (!o || &o->view != call->request.actor)
    return 0;
  const gh_om371_state *dog = (const gh_om371_state *)o->initialization;
  const gh_om_frame_state *f = dog->pending_frame;
  const uint8_t *p = o->view.bytes;
  return f && f->object == o && f->handle == o->handle && f->phase == 1 && f->special_phase == 8 &&
         f->entry == 0x1b1c78 && &f->activation_effect == call && dog->motion.b.model == model &&
         race_sequence_record(o, &dog->motion) && call->request.bank == p[0x3b0] &&
         call->request.index == p[0x3b1] && (uint32_t)call->request.mode == word(p + 0x3b4) &&
         call->request.selector == -1 && call->configuration_nested_scale == word(p + 0x114) &&
         !call->configuration_nested_flags;
}
int gh_om371_wait_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags){
 const gh_om_object*o=b?gh_om371_registered_owner(b->model,NULL):NULL;
 return o&&b->work==b->model->work&&b->resource==o->resource.bytes&&b->resource_bytes==o->resource.file_extent&&b->resource_bytes>=0x14&&!start&&blend==5&&!flags&&candidate==SIZE_MAX&&motion==word(b->resource+0x10);
}
/* SetMotionWait/Run/Turn/010 read their own authored directory slots.
 * Only Run has the original room305 NULL-SEQ special case. */
static int motion_request(const gh_actor_motion_bindings*b,uint32_t entry,size_t*motion,size_t*sequence,uint32_t*blend){
 const gh_om_object*o=b?gh_om371_registered_owner(b->model,NULL):NULL;
 if(!o||b->work!=b->model->work||b->resource!=o->resource.bytes||b->resource_bytes!=o->resource.file_extent||b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||b->borrowed_sequence_resource)return 0;
 size_t row=0,seq=SIZE_MAX;uint32_t frames=5;
 switch (entry) {
 case 0x1b1f00:
   row = 0x10;
   break;
 case 0x1b1f58:
   row = 0x14;
   if (b->work->room != 0x305)
     seq = 0x18;
   break;
 case 0x1b1fe0:
   row = 0x20;
   break;
 case 0x1b2018:
   row = 0x38;
   frames = 10;
   break;
 case 0x1b2050:
   row = 0x4c;
   seq = 0x50;
   break;
 case 0x1b20a8:
   row = 0x48;
   break;
 case 0x1b20e0:
   row = 0x54;
   break;
 default:
   return 0;
 }
 if(b->resource_bytes<row+4||(seq!=SIZE_MAX&&b->resource_bytes<seq+4))return 0;
 *motion=word(b->resource+row);*sequence=seq==SIZE_MAX?SIZE_MAX:word(b->resource+seq);*blend=frames;return 1;
}
int gh_om371_motion_parameters(const gh_actor_motion_bindings*b,size_t motion,size_t candidate,uint32_t start,uint32_t blend,uint16_t flags){
  if (start || flags)
    return 0;
  const uint32_t methods[] = {0x1b1f00, 0x1b1f58, 0x1b1fe0, 0x1b2018, 0x1b2050, 0x1b20a8, 0x1b20e0};
  for (unsigned i = 0; i < 7; i++) {
    size_t mot, seq;
    uint32_t frames;
    if (motion_request(b, methods[i], &mot, &seq, &frames) && motion == mot && candidate == seq &&
        blend == frames)
      return 1;
  }
  return 0;
}
gh_actor_motion_status gh_om371_set_motion(gh_om_object*o,gh_actor_motion_call*call,const gh_actor_motion_bindings*b,uint32_t entry,uint32_t*pc){
 if(pc)*pc=entry;if(!o||!call||!b||!pc||gh_om371_registered_owner(b->model,NULL)!=o)return GH_ACTOR_MOTION_ARGUMENT;
 size_t motion,sequence;uint32_t blend;if(!motion_request(b,entry,&motion,&sequence,&blend))return GH_ACTOR_MOTION_UNSUPPORTED;
 gh_om371_state*s=(gh_om371_state*)o->initialization;
 if(call->active&&(call->current!=&s->motion||call->next.model!=b->model||call->next.work!=b->work||call->next.resource!=b->resource||call->next.resource_bytes!=b->resource_bytes||call->next.ik_globals!=b->ik_globals||call->next.effect!=b->effect||call->next.context!=b->context||call->motion_offset!=motion||call->candidate_offset!=sequence||call->start_frame_bits||call->blend_frames!=blend||call->flags||!call->release_previous))return GH_ACTOR_MOTION_BUSY;
 if(!call->active){
  if(!s->motion.bound){
   /* No old clip exists in the constructor. Fresh157568 still performs
    * original570 release; subsequent setters use full2A84A8 below. */
   s->motion.b=*b;*call=(gh_actor_motion_call){.current=&s->motion,.next=*b,.motion_offset=motion,.candidate_offset=sequence,.stage=3,.blend_frames=blend,.active=1,.release_previous=1};
  }else{gh_actor_motion_status e=gh_actor_motion_call_open_parameters_002a8578(call,&s->motion,b,motion,sequence,0,blend,0,1);if(e){*pc=call->frontier?call->frontier:0x2a8578;return e;}}
 }
 if(call->complete){*pc=0;return GH_ACTOR_MOTION_OK;}
 gh_actor_motion_status e=gh_actor_motion_call_step_002a8578(call);if(e){*pc=call->frontier?call->frontier:0x2a8578;return e;}
 if (entry == 0x1b1f00)
   put(o->view.bytes, 0x444, 0x3f800000);
 if (entry == 0x1b2050)
   put(o->view.bytes, 0x600, word(o->view.bytes + 0x600) | 8u);
 *pc = 0;
 return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_om371_wait_001b1f00(gh_om_object*o,gh_actor_motion_call*call,const gh_actor_motion_bindings*b,uint32_t*pc){
 return gh_om371_set_motion(o,call,b,0x1b1f00,pc);
}
gh_scene_placement_status gh_om371_texture_001b2118(gh_om_object*o,uint16_t color,uint32_t*pc){
 if(pc)*pc=0;if(!o||!pc||!o->initialization||gh_om371_registered_owner(&o->initialization->model,NULL)!=o)return GH_PLACE_ARGUMENT;
 if(color>=5)return GH_PLACE_OK;
 uint16_t half=(uint16_t)color;memcpy(o->view.bytes+0x604,&half,2);if(!color)return GH_PLACE_OK;
 gh_bundle bundle;gh_bundle_entry txe={0};if(gh_bundle_open(o->resource.bytes,o->resource.file_extent,&bundle)){*pc=0x31ccf0;return GH_PLACE_BOUNDS;}
 gh_bundle_error found=gh_bundle_find(&bundle,"TXE",0,&txe);if(found&&found!=GH_BUNDLE_NOT_FOUND){*pc=0x31ccf0;return GH_PLACE_BOUNDS;}
 uint8_t mapped[16];int applied=0;gh_actor_model_status e=gh_actor_texture_exchange_00149ad8(&o->initialization->texture,&txe,color-1,mapped,&applied);
 if(e){*pc=0x149ad8;return GH_PLACE_BOUNDS;}if(applied)memcpy(o->view.bytes+0x2d4,mapped,16);put(o->view.bytes,0x254,word(o->view.bytes+0x254)|0x10000000u);return GH_PLACE_OK;
}
