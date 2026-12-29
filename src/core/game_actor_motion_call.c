#include "game_actor_motion_call.h"
#include "game_actor_motion_ik.h"
#include "game_enemy_entry.h"
#include <string.h>
static uint32_t rd(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static unsigned half(const uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
static void wr(uint8_t*p,uint32_t n){memcpy(p,&n,4);}
static int span(size_t n,size_t o,size_t z){return o<=n&&z<=n-o;}
static gh_actor_motion_status fail(gh_actor_motion_call*s,uint32_t pc,gh_actor_motion_status e){s->frontier=pc;return e;}
int gh_actor_motion_matches_pending_enemy_call(const gh_enemy_entry *entry,
 const gh_actor_motion_call *call,const gh_actor_motion *current,size_t motion_row,size_t sequence_row,
 uint32_t start,uint32_t blend,uint16_t flags,int release_previous)
{
 if(!entry||!call||!current||(release_previous!=0&&release_previous!=1))return 0;
 const gh_actor_model *model=&entry->initialize.model.model;
 const gh_object_view *r=&entry->resource;
 if(!gh_enemy_entry_model_has_registered_resource(model)||model->motion_owner!=current||
    current->b.model!=model||current->b.work!=entry->b.work||
    current->b.resource!=r->bytes||current->b.resource_bytes!=r->file_extent||
    current->b.borrowed_resource_owner||current->b.borrowed_resource_entry||current->b.borrowed_resource_pools||
    current->b.borrowed_resource_handle||current->b.borrowed_resource_snapshot_known||
    !r->file_extent_known||r->file_extent>r->size||
    !span(r->file_extent,motion_row,4)||!span(r->file_extent,sequence_row,4)||
    !call->active||call->complete||call->stage>3||current->original_call.complete||
    call->current!=current||call->next.model!=model||call->next.work!=entry->b.work||
    call->next.resource!=r->bytes||call->next.resource_bytes!=r->file_extent||
    call->next.borrowed_resource_owner||call->next.borrowed_resource_entry||call->next.borrowed_resource_pools||
    call->next.borrowed_resource_handle||call->next.borrowed_resource_snapshot_known||
    call->motion_offset!=rd(r->bytes+motion_row)||call->candidate_offset!=rd(r->bytes+sequence_row)||
    call->start_frame_bits!=start||call->blend_frames!=blend||call->flags!=flags||
    call->release_previous!=release_previous)return 0;
 return !blend||(call->next.ik_globals&&call->next.ik_globals->initialized&&
    call->next.ik_globals==current->b.ik_globals&&
    (!model->blend_globals||model->blend_globals==call->next.ik_globals));
}
gh_actor_motion_status gh_actor_motion_call_open_parameters_002a8578(gh_actor_motion_call*s,gh_actor_motion*current,const gh_actor_motion_bindings*b,size_t motion,size_t candidate,uint32_t start_frame_bits,uint32_t blend_frames,uint16_t flags,int release_previous){
 if(!s||!current||!b||!b->model||!b->work||!b->resource)return GH_ACTOR_MOTION_ARGUMENT;
 if((s->active&&!s->complete)||!current->bound||!current->complete||current->step_stage||current->sequence_stage)return GH_ACTOR_MOTION_BUSY;
 if(current->b.model!=b->model||current->b.work!=b->work)return GH_ACTOR_MOTION_ARGUMENT;
 if(release_previous!=0&&release_previous!=1)return GH_ACTOR_MOTION_ARGUMENT;
 if(!gh_actor_motion_parameters_supported(b,motion,candidate,start_frame_bits,blend_frames,flags))return fail(s,0x157568,GH_ACTOR_MOTION_UNSUPPORTED);
 if(blend_frames&&b->model->native_identity!=b->model)return GH_ACTOR_MOTION_ARGUMENT;
 if(blend_frames&&(!b->ik_globals||!b->ik_globals->initialized||b->ik_globals!=current->b.ik_globals||(b->model->blend_globals&&b->model->blend_globals!=b->ik_globals)))return fail(s,0x156d70,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_motion_view view;if(gh_motion_open_mtb3(b->resource,b->resource_bytes,motion,&view)|| (candidate!=SIZE_MAX&&!span(b->resource_bytes,candidate,4)))return GH_ACTOR_MOTION_BOUNDS;
 float start;memcpy(&start,&start_frame_bits,4);
 if(start_frame_bits&&start>(float)(view.frames-1))return fail(s,0x157568,GH_ACTOR_MOTION_UNSUPPORTED);
 *s=(gh_actor_motion_call){.current=current,.next=*b,.motion_offset=motion,.candidate_offset=candidate,.flags=flags,.active=1,.start_frame_bits=start_frame_bits,.blend_frames=blend_frames,.release_previous=(uint8_t)release_previous};
 current->original_call=(gh_actor_motion_invocation){0};return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status invoke(gh_actor_motion_call*s,int32_t kind,uint32_t mode){
 gh_actor_motion*m=s->current;if(!s->pending){s->pending_kind=kind;s->pending_mode=mode;s->pending=1;}
 if(!s->next.effect)return fail(s,0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_actor_motion_status e=s->next.effect(s->next.context,&m->b.model->root,s->pending_kind,s->pending_mode,&s->frontier);if(e){if(!s->frontier)s->frontier=0x306200;return e;}s->pending=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status release_effects(gh_actor_motion_call *s,gh_actor_motion *m,
 uint8_t *p)
{
 if(!s->stage){
  if(m->sequence_valid){size_t base=m->sequence_offset;if(!span(m->b.resource_bytes,base,0x18))return fail(s,0x2a84a8,GH_ACTOR_MOTION_BOUNDS);const uint8_t*seq=m->b.resource+base;
   if(memcmp(seq,"SEQ\0",4))return fail(s,0x2a84a8,GH_ACTOR_MOTION_BOUNDS);unsigned count=half(seq+0x16),offset=half(seq+0x14);size_t table=base+offset;
   if(count&&(table<base||!span(m->b.resource_bytes,table,(size_t)count*12)))return fail(s,0x2a84a8,GH_ACTOR_MOTION_BOUNDS);
   while(s->index<count){const uint8_t*r=m->b.resource+table+s->index*12;uint32_t bits=rd(r);int32_t kind=bits<=INT32_MAX?(int32_t)bits:(int32_t)((int64_t)bits-INT64_C(4294967296));
    if(kind!=-1||s->pending){gh_actor_motion_status e=invoke(s,kind,(r[10]&2)?2:0);if(e)return e;}s->index++;
   }
  }s->stage=1;
 }
 if(s->stage==1){unsigned raw=half(p+0x570);int32_t kind=raw<32768?(int32_t)raw:(int32_t)raw-65536;
  if(kind!=-1||s->pending){gh_actor_motion_status e=invoke(s,kind,rd(p+0x574));if(e)return e;}p[0x570]=p[0x571]=255;wr(p+0x574,2);s->stage=2;
 }
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_actor_motion_call_open_release_002a84a8(gh_actor_motion_call *s,
 gh_actor_motion *m,gh_motion_effect_consumer effect,void *context)
{
 if(!s||!m||!m->b.model||!m->b.model->root.bytes||m->b.model->root.size<0x578)
  return GH_ACTOR_MOTION_ARGUMENT;
 if((s->active&&!s->complete)||!m->bound||!m->complete||m->step_stage||m->sequence_stage)
  return GH_ACTOR_MOTION_BUSY;
 *s=(gh_actor_motion_call){.current=m,.next={.effect=effect,.context=context},
     .motion_offset=SIZE_MAX,.active=1,.release_previous=1};
 m->original_call=(gh_actor_motion_invocation){0};
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_actor_motion_call_release_step_002a84a8(gh_actor_motion_call *s)
{
 if(!s||!s->active||s->motion_offset!=SIZE_MAX||!s->current)
  return GH_ACTOR_MOTION_ARGUMENT;
 if(s->complete)return GH_ACTOR_MOTION_OK;
 s->frontier=0;
 gh_actor_motion *m=s->current;
 if(!m->b.model||!m->b.model->root.bytes||m->b.model->root.size<0x578)
  return GH_ACTOR_MOTION_ARGUMENT;
 gh_actor_motion_status status=release_effects(s,m,m->b.model->root.bytes);
 if(!status)s->complete=1;
 return status;
}

gh_actor_motion_status gh_actor_motion_call_step_002a8578(gh_actor_motion_call*s){
 if(!s||!s->active||!s->current)return GH_ACTOR_MOTION_ARGUMENT;if(s->complete)return GH_ACTOR_MOTION_OK;s->frontier=0;gh_actor_motion*m=s->current;
 if(!m->b.model||!m->b.model->root.bytes||m->b.model->root.size<0x578)return GH_ACTOR_MOTION_ARGUMENT;uint8_t*p=m->b.model->root.bytes;
 if(!s->stage&&!s->release_previous)s->stage=2;
 if(s->motion_offset==SIZE_MAX)return GH_ACTOR_MOTION_ARGUMENT;
 gh_actor_motion_status release_status=release_effects(s,m,p);
 if(release_status)return release_status;
 if(s->stage==2){
  /* ONLY after genuine2A84A8 completed, prepare the SAME owner for157568.
   * stage1 skips the alreadycompleted570 release in constructor-onlybegin;
   * oldSEQ was not forgotten/reset before itsrequired306200 calls. */
  m->bound=0;m->complete=0;m->stage=1;m->frontier=0;m->detail=0;m->release_index=0;m->sequence_valid=0;m->step_stage=0;m->sequence_stage=0;m->sequence_pending=0;memset(m->caches,0,sizeof(m->caches));s->stage=3;
 }
 gh_actor_motion_status e=gh_actor_motion_begin_parameters_002a8578(m,&s->next,s->motion_offset,s->candidate_offset,s->start_frame_bits,s->blend_frames,s->flags);if(e){s->frontier=m->frontier;return e;}
 if(m->bound&&m->complete)m->original_call=(gh_actor_motion_invocation){
  .model=s->next.model,.work=s->next.work,.resource=s->next.resource,
  .resource_bytes=s->next.resource_bytes,.motion_offset=s->motion_offset,
  .candidate_offset=s->candidate_offset,.start_frame_bits=s->start_frame_bits,
  .blend_frames=s->blend_frames,.flags=s->flags,.complete=1,
  .release_previous=s->release_previous, .melee=s->melee};
 s->complete=1;s->frontier=0;return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_actor_motion_call_open_002a8578(gh_actor_motion_call*s,gh_actor_motion*m,const gh_actor_motion_bindings*b,size_t motion,size_t candidate,uint16_t flags){return gh_actor_motion_call_open_parameters_002a8578(s,m,b,motion,candidate,0,0,flags,1);}
