#ifndef GH_GAME_ACTOR_MOTION_R203_SHIELD_HOLD_H
#define GH_GAME_ACTOR_MOTION_R203_SHIELD_HOLD_H
#include "game_actor_sequence.h"
#include "game_actor_motion_r203_shield_catch.h"
/* Stable live lender proof, separate from the one-sample successful catch. */
static inline int gh_r203_shield_hold_owner(const gh_enemy_actor*a)
{
 if(!a||a->stage!=13||!a->entry.published||!a->entry.handle||
    (!gh_actor_motion_r203_em1c_binding(&a->motion.motion.b)&&!gh_r803_shield_binding(&a->motion.motion.b)))return 0;
 const gh_enemy_entry*e=&a->entry;const uint8_t*p=e->object.view.bytes;
 const gh_enemy_weapon_init*left=gh_enemy_timers_held_weapon(&a->timers);gh_object_view weapon;
 return e->object.view.size>=0x1978&&e->resource.file_extent_known&&e->resource.file_extent>=0x1560&&
    e->resource.file_extent<=e->resource.size&&!gh_r203_shield_catch_word(p+0x6ec)&&
    !gh_r203_shield_catch_word(p+0x6f0)&&!a->timers.loose&&!a->timers.room_weapon_handle&&
    !a->timers.room_weapon_factory&&gh_registered_equipment_owner(e,left,0x366)&&
    gh_registered_equipment_resource(left->weapon,&weapon);
}
/* Completed actual23A300 selector27 call, before SEQ normalization. */
static inline int gh_r203_shield_hold_bound(const gh_actor_motion*s)
{
 if(!s||!s->bound||!s->complete||!s->sequence_valid||!s->b.model||!s->b.work||
    !s->b.borrowed_resource_entry||!s->b.borrowed_resource_owner||!s->b.borrowed_resource_pools||
    !s->b.borrowed_resource_handle||s->b.borrowed_resource_snapshot_known||s->b.borrowed_sequence_resource)return 0;
 const gh_enemy_entry*e=s->b.borrowed_resource_entry;void*registered=NULL;
 if(gh_room_object_lookup(s->b.borrowed_resource_pools,s->b.borrowed_resource_handle,
    GH_ROOM_OBJECT_ENEMY,e,&registered)||registered!=&e->object)return 0;
 const gh_actor_model*m=s->b.model,*owner=s->b.borrowed_resource_owner;
 const gh_object_view*r=&e->resource;const uint8_t*p=m->root.bytes;
 if(!e->published||e->handle!=s->b.borrowed_resource_handle||owner!=&e->initialize.model.model||
    e->b.work!=s->b.work||owner->work!=s->b.work||e->b.pools!=s->b.borrowed_resource_pools||
    !owner->motion_owner||(!gh_actor_motion_r203_em1c_binding(&owner->motion_owner->b)&&
     !gh_r803_shield_binding(&owner->motion_owner->b))||
    !gh_enemy_entry_model_has_registered_resource(owner)||!p||m->root.size<GH_TITLE_PLAYER_BYTES||
    m->native_identity!=m||!m->bound||!m->parts_ready||m->enemy_entry||m->motion_owner!=s||
    m->root.original_vtable214!=0x41d220||gh_r203_shield_catch_word(p+0x214)!=0x41d220||
    (gh_r203_shield_catch_word(p+0x2fc)>>16)!=0x100||
    (gh_r203_shield_catch_word(p+0x2f4)!=0x1401&&gh_r203_shield_catch_word(p+0x2f4)!=0x11401)||
    !r->file_extent_known||r->file_extent<0x1560||r->file_extent>r->size||s->b.resource!=r->bytes||
    s->b.resource_bytes!=r->size||s->motion.bytes!=r->bytes||s->motion.size!=r->size||
    s->motion.offset!=gh_r203_shield_catch_word(r->bytes+0x1558)||
    s->sequence_offset!=gh_r203_shield_catch_word(r->bytes+0x155c)||s->flags||s->start_frame_bits||s->blend_frames)return 0;
 const gh_actor_motion_invocation*c=&s->original_call;gh_motion_view clip;
 return c->complete&&c->release_previous&&c->model==m&&c->work==s->b.work&&
    c->resource==r->bytes&&c->resource_bytes==r->size&&c->motion_offset==s->motion.offset&&
    c->candidate_offset==s->sequence_offset&&!c->start_frame_bits&&!c->blend_frames&&!c->flags&&
    !gh_motion_open_mtb3(r->bytes,r->file_extent,s->motion.offset,&clip)&&clip.frames==s->motion.frames&&
    clip.count==s->motion.count&&clip.flags==s->motion.flags;
}
#endif
