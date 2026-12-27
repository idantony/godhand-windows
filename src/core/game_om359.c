/* Original315E40 ->1A9858/1A9A30, cOm59, A00 bytes, VT427CF0. */
#include "game_om359.h"
#include "game_om31f.h"
#include "game_om_base.h"
#include "game_om_frame.h"
#include "game_actor_model_nodes.h"
#include "id_layout_rotation.h"
#include <string.h>
#include <math.h>
static uint32_t rd(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static unsigned hh(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static void wr(uint8_t*p,unsigned o,uint32_t n){memcpy(p+o,&n,4);}
static void wh(uint8_t*p,unsigned o,uint16_t n){memcpy(p+o,&n,2);}
static float rf(const uint8_t*p){float n;memcpy(&n,p,4);return n;}
static float add(float a,float b){volatile float n=a+b;return n;}
static gh_scene_placement_status fail(gh_om359_state*s,uint32_t pc,gh_scene_placement_status e){s->common.frontier=pc;return e;}
static const uint8_t *attributes(const gh_om_initializer_bindings*b)
{
 const uint8_t*e=b->elf;size_t n=b->elf_bytes;if(!e||n<52||memcmp(e,"\177ELF\1\1\1",7))return NULL;
 size_t ph=rd(e+28);unsigned stride=hh(e+42),count=hh(e+44);if(stride<32||ph>n||count>(n-ph)/stride)return NULL;
 const uint8_t*out=NULL;for(unsigned i=0;i<count;i++){const uint8_t*p=e+ph+(size_t)i*stride;
  uint32_t v=rd(p+8),z=rd(p+16),o=rd(p+4);if(rd(p)!=1||v>0x427bf0||(uint64_t)0x427bf0+96>(uint64_t)v+z)continue;
  if(o>n||z>n-o||out)return NULL;out=e+o+0x427bf0-v;}return out;
}
const gh_om_object *gh_om359_registered_owner(const gh_actor_model*m,const gh_om_factory**factory)
{
 if(factory)*factory=NULL;if(!m||m->native_identity!=m||!m->ready||!m->bound||!m->parts_ready||!m->pools||!m->work||m->work->room!=0x201)return NULL;
 const gh_room_pools*pools=m->pools;if(!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return NULL;
 for(size_t i=0;i<pools->object_slots;i++){const gh_room_object_binding*b=pools->objects+i;if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_factory*f=b->owner;const gh_om_object*o=b->object;
  if(!f->bound||f->bindings.pools!=pools||f->bindings.work!=m->work||!o->registered||!o->acquired||o->handle!=b->handle||o->stage!=4||!o->runtime_created||o->runtime_kind!=0x359||o->runtime_resource_id!=0xffff||o->source.bytes||!o->initialization||!o->view.bytes||o->view.size!=0xa00||o->view.alias_f0!=o->view.bytes+0xb0||o->view.original_vtable214!=0x427cf0||rd(o->view.bytes+0x214)!=0x427cf0||hh(o->view.bytes+0x2fe)!=0x359||rd(o->view.bytes+0x604)||rd(o->view.bytes+0x608)||rd(o->view.bytes+0x60c)||rd(o->view.bytes+0x610)||rd(o->view.bytes+0x614)||o->resource.kind!=0x359||!o->resource_manager||!o->resource.file_extent_known||!o->resource.file_extent||o->resource.file_extent>o->resource.size)continue;
  const gh_om359_state*s=(const gh_om359_state*)o->initialization;if(&s->common.model!=m||s->common.object!=o||s->common.bindings!=f->bindings.initializer||s->stage<14||m->root.bytes!=o->view.bytes||m->root.alias_f0!=o->view.alias_f0||m->root.original_vtable214!=0x427cf0||m->root.size!=0xa00||s->resource_identity!=o->resource.bytes||s->resource_extent!=o->resource.file_extent||gh_game_objects_validate_source(o->resource_manager,&s->resource_source,s->resource_identity,s->resource_extent)||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  if(factory)*factory=f;return o;
 }return NULL;
}
int gh_om359_initial_motion(const gh_actor_motion *motion)
{
  const gh_om_object *o = motion ? gh_om359_registered_owner(motion->b.model, NULL) : NULL;
  if (!o)
    return 0;
  const gh_om359_state *arm = (const gh_om359_state *)o->initialization;
  const gh_actor_model *m = &arm->common.model;
  if (motion != &arm->motion || m->motion_owner != motion || !motion->bound || !motion->complete ||
      !motion->sequence_valid || motion->b.work != m->work || motion->b.resource != o->resource.bytes ||
      motion->b.resource_bytes != o->resource.file_extent || o->resource.file_extent < 0x6c ||
      motion->motion.bytes != o->resource.bytes || motion->motion.size != o->resource.file_extent ||
      motion->motion.offset != rd(o->resource.bytes + 0x40) ||
      motion->sequence_offset != rd(o->resource.bytes + 0x68) || motion->motion.frames != 87 ||
      motion->motion.count != 40 || motion->motion.flags || motion->flags || motion->start_frame_bits ||
      motion->blend_frames)
    return 0;
  gh_motion_view clip;
  return !gh_motion_open_mtb3(o->resource.bytes, o->resource.file_extent, motion->motion.offset, &clip) &&
         clip.frames == 87 && clip.count == 40 && !clip.flags;
}
static int arm359_pair(const gh_om_object *o, const gh_actor_motion *m, unsigned mo, unsigned seq,
                       unsigned blend)
{
  return m->motion.offset == rd(o->resource.bytes + mo) &&
         m->sequence_offset == (seq ? rd(o->resource.bytes + seq) : SIZE_MAX) && m->blend_frames == blend;
}
unsigned gh_om359_motion_row(const gh_actor_motion *m)
{
  const gh_om_object *o = m ? gh_om359_registered_owner(m->b.model, NULL) : NULL;
  if (!o || m != &((const gh_om359_state *)o->initialization)->motion || !m->bound || !m->complete ||
      m->b.model->motion_owner != m || m->b.work != m->b.model->work ||
      m->b.resource != o->resource.bytes || m->b.resource_bytes != o->resource.file_extent ||
      m->motion.bytes != o->resource.bytes || m->motion.size != o->resource.file_extent || m->flags ||
      m->start_frame_bits)
    return 0;
  if (arm359_pair(o, m, 0x40, 0x68, 0) && gh_om359_initial_motion(m))
    return 0x40;
  if (arm359_pair(o, m, 0xc, 0x6c, 10) || arm359_pair(o, m, 0xc, 0, 0))
    return 0xc;
  for (unsigned i = 0; i < 3; i++) {
    if (arm359_pair(o, m, 0x10 + 12 * i, 0x44 + 4 * i, 10))
      return 0x10 + 12 * i;
    if (arm359_pair(o, m, 0x14 + 12 * i, 0x5c + 4 * i, 10))
      return 0x14 + 12 * i;
    if (arm359_pair(o, m, 0x18 + 12 * i, 0x50 + 4 * i, 10) || arm359_pair(o, m, 0x18 + 12 * i, 0, 10))
      return 0x18 + 12 * i;
  }
  for (unsigned row = 0x34; row <= 0x38; row += 4)
    if (arm359_pair(o, m, row, 0, 10))
      return row;
  return 0;
}
int gh_om359_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t seq, uint32_t start,
                        uint32_t blend, uint16_t flags)
{
  const gh_om_object *o = b ? gh_om359_registered_owner(b->model, NULL) : NULL;
  if (!o || b->work != b->model->work || b->resource != o->resource.bytes ||
      b->resource_bytes != o->resource.file_extent || start || flags)
    return 0;
  const uint8_t *p = o->view.bytes;
  const unsigned mode = p[0x2f5], phase = p[0x2f6], variant = p[0x2f7];
  if (p[0x2f4])
    return 0;
  unsigned row = 0, srow = 0;
  if (mode == 4 && !phase) {
    row = 0x40;
    srow = 0x68;
    if (blend)
      return 0;
  } else if (!mode && !phase) {
    row = 0xc;
    srow = 0x6c;
    if (blend != 10)
      return 0;
  } else if (!mode && phase == 2 && (int32_t)rd(p + 0x9d0) < 0) {
    row = 0xc;
    if (blend)
      return 0;
  } else if (mode == 1 && variant < 3 && blend == 10) {
    if (phase <= 1 && mo == rd(b->resource + 0x10 + 12 * variant)) {
      row = 0x10 + 12 * variant;
      srow = 0x44 + 4 * variant;
    } else if (phase == 2) {
      row = 0x14 + 12 * variant;
      srow = 0x5c + 4 * variant;
    } else if (phase == 1 || phase == 3) {
      row = 0x18 + 12 * variant;
      srow = 0x50 + 4 * variant;
    }
  } else if (mode == 2 && !phase && variant < 3 && blend == 10)
    row = 0x18 + 12 * variant;
  else if (mode == 3 && blend == 10) {
    if (!phase)
      row = 0x34;
    else if (phase == 1)
      row = 0x38;
  }
  return row && mo == rd(b->resource + row) && seq == (srow ? rd(b->resource + srow) : SIZE_MAX);
}
const uint8_t *gh_om359_effect_record(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_om_object *o = gh_om359_registered_owner(model, NULL);
  if (!o || actor != &o->view)
    return NULL;
  const gh_om359_state *arm = (const gh_om359_state *)o->initialization;
  const gh_om_frame_state *f = arm->pending_frame;
  const gh_actor_motion *m = &arm->motion;
  const unsigned row = gh_om359_motion_row(m);
  unsigned effect = 0;
  for (unsigned i = 0; i < 3; i++) {
    if (row == 0x10 + 12 * i)
      effect = 4 + i;
    else if (row == 0x14 + 12 * i)
      effect = 12 + i;
    else if (row == 0x18 + 12 * i && m->sequence_valid)
      effect = 7 + i;
  }
  if (!effect || !f || f->object != o || f->handle != o->handle || f->entry != 0x1aa188 || f->phase != 1 ||
      f->special_phase != 8 || f->r201_arm.fx_index || hh(o->view.bytes + 0x3ae) != 1 ||
      !m->sequence_valid || m->sequence_offset > o->resource.file_extent ||
      32 > o->resource.file_extent - m->sequence_offset)
    return NULL;
  const uint8_t *seq = o->resource.bytes + m->sequence_offset;
  const size_t offset = m->sequence_offset + hh(seq + 0x14);
  if (seq[0x1c] != 1 || hh(seq + 0x16) != 1 || offset > o->resource.file_extent ||
      12 > o->resource.file_extent - offset)
    return NULL;
  const uint8_t *record = o->resource.bytes + offset, *queued = o->view.bytes + 0x3b0;
  /* OM59 SEQ rows 44/50/5C each have three different emitters.
   * The hold and retract cues both fire at time zero. */
  const unsigned flags = effect <= 6 ? 1 : effect <= 9 ? 3 : 5;
  const float first = (float)hh(record + 4);
  if (hh(record + 4) != (effect <= 6) || record[7] != 1 || record[8] != effect || record[9] != 0xff ||
      record[10] != flags || record[11] || rd(record) != (effect <= 6 ? UINT32_MAX : 1u) ||
      queued[0] != 1 || queued[1] != effect || rd(queued + 4) != rd(record) || queued[8] != 0xff ||
      queued[9] != flags)
    return NULL;
  if (!(first <= m->sequence_time && m->sequence_time < first + m->sequence_window))
    return NULL;
  return record;
}
int gh_om359_sequence_effect_request(const gh_actor_model *model, const gh_effect_create_call *call)
{
  const gh_om_object *o = gh_om359_registered_owner(model, NULL);
  if (!o)
    return 0;
  const gh_om359_state *arm = (const gh_om359_state *)o->initialization;
  const uint8_t *r = gh_om359_effect_record(model, &o->view);
  const gh_om_frame_state *f = arm->pending_frame;
  return r && f && call == &f->activation_effect && call->active && !call->complete &&
         call->request.bank == 1 && call->request.index == r[8] && call->request.actor == &o->view &&
         (uint32_t)call->request.mode == rd(r) && call->request.selector == -1 &&
         call->configuration_model == model &&
         call->configuration_nested_scale == rd(o->view.bytes + 0x114) && !call->configuration_nested_flags;
}
int gh_om359_init_effect_request(const gh_actor_model*m,const gh_effect_create_call*c)
{
 const gh_om_object*o=gh_om359_registered_owner(m,NULL);if(!o||!c||!c->active)return 0;
 const gh_om359_state*s=(const gh_om359_state*)o->initialization;unsigned n;
 if(c==s->init_effects&&s->stage==14)n=0;else if(c==s->init_effects+1&&s->stage==15)n=1;else return 0;
 const unsigned index=n?0xb:3;return c->request.bank==1&&c->request.index==index&&c->request.actor==&o->view&&c->request.mode==(int)index&&
  c->request.selector==(n?INT32_MIN:-1)&&c->configuration_model==(n?m:NULL)&&c->attachment_selector==(n?&o->view:NULL)&&
  rd(o->view.bytes+(n?0x9f4:0x9ec))==1&&rd(o->view.bytes+(n?0x9f8:0x9f0))==index;
}
gh_scene_placement_status gh_om359_construct_001a9858(void*memory,size_t bytes,gh_title_player_view*out)
{
 if(!memory||!out)return GH_PLACE_ARGUMENT;if(bytes<0xa00)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(memory,bytes,out);if(e)return e;uint8_t*p=memory;
 wr(p,0x214,0x427cf0);out->original_vtable214=0x427cf0;const uint32_t vf0[]={0,0,0,0x3f800000};memcpy(p+0x630,vf0,16);
 for(unsigned i=0;i<9;i++){for(unsigned j=0;j<5;j++)memcpy(p+0x640+i*0x60+j*16,vf0,16);p[0x640+i*0x60+0x54]=0;}
 memcpy(p+0x9b0,vf0,16);memcpy(p+0x9c0,vf0,16);wr(p,0x9f4,0x4e2);wr(p,0x9f8,0x101);wr(p,0x9ec,0x4e2);wr(p,0x9f0,0x101);
 wr(p,0x9d0,0);wr(p,0x9d4,0);for(unsigned o=0x604;o<=0x614;o+=4)wr(p,o,0);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om359_initialize_001a9a30(gh_om359_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,const gh_effect_create_bindings*fx,int*out)
{
 if(!s||!o||!b||!out||!b->work||b->work->room!=0x201||!o->runtime_created||o->runtime_kind!=0x359||o->source.bytes||o->view.size!=0xa00)return GH_PLACE_ARGUMENT;*out=0;
 int original=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);if(e||!original)return e?e:fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t*p=o->view.bytes;uint32_t pc=0;const gh_actor_part*p4,*p10;
 if(!b->init||!b->shapes||!b->dynamic||!b->solids||!attributes(b))return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);
 if(gh_actor_model_part_at(&s->common.model,4,&p4)||gh_actor_model_part_at(&s->common.model,10,&p10))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
 const uint32_t center[]={0,0xc0200000,0x40200000},zero[]={0,0,0},extent[]={0x40800000,0x40a00000,0x40a00000};int index,present;
 if(!s->stage){s->resource_source=o->resource.source;s->resource_identity=o->resource.bytes;s->resource_extent=o->resource.file_extent;wr(p,0x2c4,0);wr(p,0x9a0,0);wr(p,0x9a4,0);wr(p,0x2c0,1);wh(p,0x2ac,13);
  if(gh_hitarea_object_create_001fe218(b->init,&o->view,1,&s->common.hitarea,&present,&pc))return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->common.hitarea_created=(uint8_t)present;wr(p,0x604,0);s->stage=1;}
 if(s->stage==1){if(s->common.hitarea_created){if(gh_hitarea_add_box_001fd9d8(&s->common.hitarea,b->shapes,p4->bytes+0x80,center,zero,extent,&index,&pc))return fail(s,pc?pc:0x1fd9d8,GH_PLACE_UNSUPPORTED);wr(p,0x618,(uint32_t)index);}s->stage=2;}
 if(s->stage==2){if(s->common.hitarea_created){wr(s->common.hitarea.bytes,0,rd(s->common.hitarea.bytes)|1);if(gh_hitarea_object_set_active_001fd668(&s->common.hitarea,0,&pc))return fail(s,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);}s->stage=3;}
 if(s->stage==3){if(gh_hitarea_object_create_001fe0e8(b->init,&o->view,2,&s->attack,&present,&pc))return fail(s,pc?pc:0x1fe0e8,GH_PLACE_UNSUPPORTED);s->attack_created=(uint8_t)(present&&!s->attack.fallback);wr(p,0x608,0);s->stage=4;}
 if(s->stage==4){if(s->attack.bytes){const uint32_t c[]={0,0,0x3fc00000};if(gh_hitarea_add_sphere_001fdaf0(&s->attack,b->shapes,p10->bytes+0x80,c,0x40000000,&index,&pc))return fail(s,pc?pc:0x1fdaf0,GH_PLACE_UNSUPPORTED);wr(p,0x61c,(uint32_t)index);}s->stage=5;}
 if(s->stage==5){if(s->attack.bytes){if(gh_hitarea_add_box_001fd9d8(&s->attack,b->shapes,p4->bytes+0x80,center,zero,extent,&index,&pc))return fail(s,pc?pc:0x1fd9d8,GH_PLACE_UNSUPPORTED);wr(p,0x620,(uint32_t)index);}s->stage=6;}
 if(s->stage==6){if(s->attack.bytes){wh(s->attack.bytes,0x46,0x52);wr(s->attack.bytes,0x4c,20);wr(s->attack.bytes,0,rd(s->attack.bytes)|1);if(gh_hitarea_object_set_active_001fd668(&s->attack,0,&pc))return fail(s,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);}s->stage=7;}
 if(s->stage==7){if(gh_collision_solid_create_unit_001346f8(b->solids,b->packet_heap,&o->view,0,0x3f800000,&s->solid,&pc))return fail(s,pc?pc:0x1346f8,GH_PLACE_UNSUPPORTED);s->stage=8;}
 if(s->stage==8){const uint32_t c[]={0,0x3f000000,0};gh_collision_native_sphere*sp=NULL;if(gh_collision_solid_create_sphere_00134880(b->solids,&o->view,p10->bytes+0x80,c,0x40000000,&sp,&pc))return fail(s,pc?pc:0x134880,GH_PLACE_UNSUPPORTED);s->stage=9;}
 if(s->stage==9){if(gh_collision_solid_set_enabled_001351d8(b->solids,&o->view,1,&pc))return fail(s,pc?pc:0x1351d8,GH_PLACE_UNSUPPORTED);s->stage=10;}
 while(s->stage>=10&&s->stage<=12){const unsigned i=s->stage-10;const float offset[]={0,0,10.0f+5.0f*i},rotation[]={0,0,0},size[]={3,5.5f,3};
  if(gh_scene_dynamic_box_create_0012ead8(b->dynamic,&o->view,p+0x80,offset,rotation,size,attributes(b),s->boxes+i,&present))return fail(s,b->dynamic->frontier?b->dynamic->frontier:0x12ead8,GH_PLACE_UNSUPPORTED);
  if(s->boxes[i]&&gh_scene_dynamic_box_bind_slot(b->dynamic,s->boxes[i],s->boxes+i))return fail(s,0x12ead8,GH_PLACE_UNSUPPORTED);wr(p,0x60c+4*i,0);s->stage++;}
 if(s->stage==13){for(unsigned i=0;i<3;i++){gh_scene_dynamic_box_view v;if(!s->boxes[i]||gh_scene_dynamic_box_view_at(b->dynamic,s->boxes[i],&v))return fail(s,0x1a9f5c,GH_PLACE_UNSUPPORTED);wr(v.bytes,8,rd(v.bytes+8)&~1u);}
  wh(p,0x548,200);wh(p,0x54a,200);wr(p,0x5b8,(rd(p+0x5b8)&~0x40u)|0x1588);wr(p,0x250,rd(p+0x250)|0x10000);s->stage=14;}
 while(s->stage==14||s->stage==15){unsigned i=s->stage-14,index=i?0xb:3;uint32_t bank=rd(p+(i?0x9f4:0x9ec)),entry=rd(p+(i?0x9f8:0x9f0));
  if(bank!=0x4e2&&entry!=0x101){if(bank!=1||entry!=index||!fx||fx->model!=&s->common.model||fx->work!=b->work)return fail(s,i?0x1aa000:0x1a9fd4,GH_PLACE_UNSUPPORTED);
   if(!s->init_effects[i].active&&gh_effect_create_r201_om359_begin(s->init_effects+i,&s->common.model,index))return fail(s,0x306528,GH_PLACE_UNSUPPORTED);
   s->effects=fx->storage.effects;if(gh_game_effect_create_00306528(s->init_effects+i,fx))return fail(s,s->init_effects[i].frontier?s->init_effects[i].frontier:0x306528,GH_PLACE_UNSUPPORTED);}
  s->stage++;}
 if(s->stage==16){wr(p,0x2f4,0x400);s->stage=17;}s->common.frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om359_set_parent_001aad88(gh_om_object*arm,gh_om_object*parent,int32_t part,const float position[4],const float rotation[4])
{
 if(!arm||!arm->initialization||!parent||!parent->initialization||!position||!rotation)return GH_PLACE_ARGUMENT;
 gh_om359_state*s=(gh_om359_state*)arm->initialization;const gh_om_factory*pf=NULL;
 if(gh_om359_registered_owner(&s->common.model,NULL)!=arm||s->stage!=17||gh_om35c_registered_owner(&parent->initialization->model,&pf)!=parent||pf->bindings.pools!=s->common.model.pools)return GH_PLACE_ARGUMENT;
 if(part>=0){const gh_actor_part*p;if(gh_actor_model_part_at(&parent->initialization->model,(unsigned)part,&p))return GH_PLACE_BOUNDS;}
 for(unsigned i=0;i<3;i++)if(!isfinite(position[i])||!isfinite(rotation[i]))return GH_PLACE_ARGUMENT;
 s->parent=parent;s->parent_factory=pf;s->parent_handle=parent->handle;s->parent_source=parent->resource.source;
 uint8_t*p=arm->view.bytes;wr(p,0x9a0,parent->handle);wr(p,0x9a4,(uint32_t)part);memcpy(p+0x9b0,position,12);memcpy(p+0x9c0,rotation,12);return GH_PLACE_OK;
}
/* 195850 and 1AA058 perform the same signed node lookup, shape-center
 * query and Y clamp. Their node selectors and result slots differ. */
static gh_scene_placement_status shape_target(gh_om_init_state*s,const gh_title_player_view*player,
 float position[3],uint32_t pc,unsigned index_offset,unsigned result_offset)
{
 if(!s||!s->object||!position||!s->object->view.alias_f0)return GH_PLACE_ARGUMENT;
 uint8_t*p=s->object->view.bytes;const uint8_t*selected=NULL;
 if(s->hitarea_created&&!s->hitarea.fallback){for(unsigned i=0;i<512;i++){
  const uint8_t*node;gh_collision_pair_shape shape;gh_hitarea_status e=gh_hitarea_node_at(&s->hitarea,i,&node,&shape);
  if(e==GH_HITAREA_BOUNDS)break;if(e){s->frontier=0x1fd8d8;return GH_PLACE_UNSUPPORTED;}
  if((int16_t)hh(node+0x2c)!=(int32_t)rd(p+index_offset))continue;
  if((rd(shape.record)&0x203u)==3u){if(gh_collision_pair_shape_position(&shape,&selected)){s->frontier=pc+0x60;return GH_PLACE_UNSUPPORTED;}}break;
 }}
 if(!selected){memcpy(position,s->object->view.alias_f0,12);return GH_PLACE_OK;}
 if(!player||!player->bytes||!player->alias_f0||player->size<0x108){s->frontier=0x2db6b0;return GH_PLACE_UNSUPPORTED;}
 float at[3];memcpy(at,selected,12);at[1]=add(at[1],-2.0f);float floor=add(rf(player->alias_f0+4),.5f);if(at[1]<floor)at[1]=floor;
 for(unsigned i=0;i<3;i++)if(!isfinite(at[i])){s->frontier=pc;return GH_PLACE_UNSUPPORTED;}
 memcpy(p+result_offset,at,12);memcpy(position,at,12);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om359_target_position_001aa058(gh_om359_state*s,const gh_title_player_view*player,float position[3])
{
 if(!s||gh_om359_registered_owner(&s->common.model,NULL)!=s->common.object)return GH_PLACE_ARGUMENT;
 return shape_target(&s->common,player,position,0x1aa058,0x618,0x630);
}
gh_scene_placement_status gh_om31f_target_position_00195850(gh_om_init_state*s,const gh_title_player_view*player,float position[3])
{
 if(!s||gh_om31f_registered_owner(&s->model,NULL)!=s->object)return GH_PLACE_ARGUMENT;
 return shape_target(s,player,position,0x195850,0x60c,0x620);
}
gh_scene_placement_status gh_om359_follow_001aade0(gh_om359_state*s)
{
 if(!s||!s->common.object)return GH_PLACE_ARGUMENT;uint8_t*p=s->common.object->view.bytes;
 if(!rd(p+0x9a0))return s->parent?fail(s,0x1aade0,GH_PLACE_ARGUMENT):GH_PLACE_OK;
 const gh_om_object*parent=s->parent;const gh_om_factory*pf=NULL;void*same=NULL;
 if(!parent||!s->parent_factory||gh_room_object_lookup(s->common.model.pools,s->parent_handle,GH_ROOM_OBJECT_OM,s->parent_factory,&same)||same!=parent)return fail(s,0x1aade0,GH_PLACE_ARGUMENT);
 if(!parent->initialization||rd(p+0x9a0)!=s->parent_handle||parent->handle!=s->parent_handle||gh_om35c_registered_owner(&parent->initialization->model,&pf)!=parent||pf!=s->parent_factory||gh_game_objects_validate_source(parent->resource_manager,&s->parent_source,parent->resource.bytes,parent->resource.file_extent))return fail(s,0x1aade0,GH_PLACE_ARGUMENT);
 const uint8_t*position=parent->view.alias_f0,*rotation=parent->view.bytes+0x100;int32_t part=(int32_t)rd(p+0x9a4);
 if(part>=0){const gh_actor_part*node;if(gh_actor_model_part_at(&parent->initialization->model,(unsigned)part,&node))return fail(s,0x1aae04,GH_PLACE_BOUNDS);position=node->bytes+0xb0;rotation=node->bytes+0x100;}
 float pos[3];for(unsigned i=0;i<3;i++){pos[i]=add(rf(position+4*i),rf(p+0x9b0+4*i));if(!isfinite(pos[i]))return fail(s,0x1aae84,GH_PLACE_UNSUPPORTED);}
 float yaw=add(rf(rotation+4),rf(p+0x9c4));if(!isfinite(yaw))return fail(s,0x1f7d48,GH_PLACE_UNSUPPORTED);
 if(gh_id_angle_reference_001f7d48(yaw,&yaw))return fail(s,0x1f7d48,GH_PLACE_UNSUPPORTED);
 memcpy(s->common.object->view.alias_f0,pos,12);memcpy(p+0x100,rotation,12);memcpy(p+0x104,&yaw,4);
 uint32_t flags=rd(p+0x250),pfla=rd(parent->view.bytes+0x250);if(pfla&2)flags|=2;else {flags=(flags&~0x12u)|(pfla&0x10u);wr(p,0x24c,rd(parent->view.bytes+0x24c));}wr(p,0x250,flags);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om359_abort(gh_om359_state*s)
{
 if(!s)return GH_PLACE_ARGUMENT;uint32_t pc=0;const gh_om_initializer_bindings*b=s->common.bindings;
 if(s->effects&&s->common.object){int live=0;if(gh_effect_create_actor_has_live_refs(s->effects,&s->common.object->view,&live)||live)return fail(s,0x306528,GH_PLACE_BUSY);}
 for(unsigned i=0;i<3;i++)if(s->boxes[i]){if(!b||gh_scene_dynamic_box_abort(b->dynamic,s->boxes[i]))return fail(s,0x12ec58,GH_PLACE_BUSY);}
 if(s->solid){if(!b||gh_collision_solid_release_unit_001347e8(b->solids,&s->common.object->view,&pc))return fail(s,pc?pc:0x1347e8,GH_PLACE_BUSY);s->solid=NULL;}
 if(s->attack_created){if(gh_hitarea_shapes_abort_object(&s->attack,&pc)||gh_hitarea_object_release_empty_001fe278(&s->attack,&pc))return fail(s,pc?pc:0x1fe148,GH_PLACE_BUSY);s->attack_created=0;}
 gh_scene_placement_status e=gh_om_initialize_abort(&s->common);if(!e)memset(s,0,sizeof(*s));return e;
}
