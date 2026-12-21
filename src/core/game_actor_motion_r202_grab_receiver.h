#ifndef GH_GAME_ACTOR_MOTION_R202_GRAB_RECEIVER_H
#define GH_GAME_ACTOR_MOTION_R202_GRAB_RECEIVER_H
#include "game_actor_motion_r202_melee.h"
/* 439DC0/439FE0 map both250/251 to235044/235968. The player reads the
 * retained live resource, not the lender's mutable AI or current C1. */
static inline int gh_actor_motion_r202_paired_lender(const gh_actor_model *model)
{
 return model&&model->motion_owner&&model->motion_owner->b.model==model&&
  gh_actor_motion_r202_entry_owner(&model->motion_owner->b)&&
  model->enemy_entry->resource.file_extent>=0x1a94;
}
/* Actual11BF20/23A300 selector3/4/5 lends1A7C/84/8C. Validate the
 * registry before dereferencing the cached owner; no stale-lender fallback. */
static inline int gh_actor_motion_bound_r202_pair(const gh_actor_motion *motion)
{
 if(!motion||!motion->bound||!motion->complete||!motion->sequence_valid||
    !motion->b.model||!motion->b.work||!motion->b.borrowed_resource_entry||
    !motion->b.borrowed_resource_owner||!motion->b.borrowed_resource_pools||
    !motion->b.borrowed_resource_handle||motion->b.borrowed_resource_snapshot_known||
    motion->b.borrowed_sequence_resource)return 0;
 const gh_enemy_entry *entry=motion->b.borrowed_resource_entry;void *registered=NULL;
 if(gh_room_object_lookup(motion->b.borrowed_resource_pools,motion->b.borrowed_resource_handle,
    GH_ROOM_OBJECT_ENEMY,entry,&registered)||registered!=&entry->object)return 0;
 const gh_actor_model *owner=motion->b.borrowed_resource_owner,*model=motion->b.model;
 const gh_object_view *resource=&entry->resource;const uint8_t *p=model->root.bytes;
 if(owner!=&entry->initialize.model.model||owner->work!=motion->b.work||
    entry->b.work!=motion->b.work||owner->pools!=motion->b.borrowed_resource_pools||
    entry->handle!=motion->b.borrowed_resource_handle||!gh_actor_motion_r202_paired_lender(owner)||
    !p||model->native_identity!=model||!model->bound||!model->parts_ready||model->enemy_entry||
    model->motion_owner!=motion||model->work!=motion->b.work||model->root.size<GH_TITLE_PLAYER_BYTES||
    model->root.original_vtable214!=0x41d220||gh_r202_entry_word(p+0x214)!=0x41d220||
    (gh_r202_entry_word(p+0x2fc)>>16)!=0x100||(gh_r202_entry_word(p+0x2f4)&0xff00ffffu)!=0x901u||
    motion->b.resource!=resource->bytes||motion->b.resource_bytes!=resource->size||
    motion->motion.bytes!=resource->bytes||motion->motion.size!=resource->size)return 0;
 const unsigned phase=p[0x2f6];if(phase!=1&&phase!=3&&phase!=5)return 0;
 const size_t row=0x1a7cu+4u*(phase-1u);const unsigned blend=phase==1?0:3;
 const gh_actor_motion_invocation *call=&motion->original_call;
 return motion->motion.offset==gh_r202_entry_word(resource->bytes+row)&&
  motion->sequence_offset==gh_r202_entry_word(resource->bytes+row+4)&&!motion->start_frame_bits&&
  !motion->flags&&motion->blend_frames==blend&&call->complete&&call->release_previous&&
  call->model==model&&call->work==motion->b.work&&call->resource==resource->bytes&&
  call->resource_bytes==resource->size&&call->motion_offset==motion->motion.offset&&
  call->candidate_offset==motion->sequence_offset&&!call->start_frame_bits&&!call->flags&&call->blend_frames==blend;
}
#endif
