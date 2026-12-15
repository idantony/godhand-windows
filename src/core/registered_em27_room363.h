#ifndef GH_REGISTERED_EM27_ROOM363_H
#define GH_REGISTERED_EM27_ROOM363_H
#include "registered_exchanged_pickup.h"
#include "game_om_frame.h"
#include "game_actor_external_parent.h"
#include "game_enemy_weapon.h"
/* 26AB20 equipment and exchanged room objects are different owners.
 * Both 213398 and 221E10 consume the typed +6EC of this registered EM02. */
static inline int gh_registered_em02_held363(const gh_enemy_entry *entry,const gh_enemy_weapon_init *held)
{
 if(!entry||!held||!held->weapon||held->weapon->kind!=0x363||held->attach_stage!=5||
    !entry->object.view.bytes||entry->object.view.size<0x6f0)return 0;
 const gh_actor_model *model=&entry->initialize.model.model;
 return gh_pickup_word(entry->object.view.bytes+0x564)==0x202&&entry->request.dependency_kind==0x202&&
    entry->request.object_kind==0x202&&!gh_pickup_word(entry->object.view.bytes+0x6ec)&&
    held->parent==&entry->object.view&&held->parent_model==model&&held->model.ready&&
    held->model.root.bytes==held->weapon->object.view.bytes&&held->model.external_owner==held&&
    held->model.external_parent==model&&held->weapon->bindings.pools==entry->b.pools&&
    held->weapon->bindings.work==entry->b.work;
}
/* 26B228 only ends the +6EC attachment. The same published EMS factory
 * still supplies the independent 1C9860 receiver after the drop. */
static inline int gh_registered_em02_loose363(const gh_enemy_entry *entry,const gh_enemy_weapon_init *loose)
{
 return entry&&loose&&loose->weapon&&loose->weapon->kind==0x363&&loose->attach_stage==5&&
    !loose->parent&&!loose->parent_model&&!loose->model.external_parent&&!loose->model.external_owner&&
    loose->model.ready&&loose->model.root.bytes==loose->weapon->object.view.bytes&&
    loose->weapon->bindings.pools==entry->b.pools&&loose->weapon->bindings.work==entry->b.work&&
    entry->request.object_kind==0x202&&entry->request.dependency_kind==0x202&&
    entry->object.view.bytes&&entry->object.view.size>=0x6f0&&
    gh_pickup_word(entry->object.view.bytes+0x564)==0x202&&!gh_pickup_word(entry->object.view.bytes+0x6ec);
}
/* The already registered runtime OM remains its own factory/model owner.
 * Resolve the real child through the common room registry, never entry casts. */
static inline const gh_om_object *gh_registered_em27_room363_mode(const gh_actor_model *parent,
 const gh_title_player_view *requested,unsigned mode)
{
 if(!parent||!parent->work||parent->work->room!=0x102||
    !gh_registered_exchanged_owner_mode(parent->enemy_entry,parent->motion_owner,mode)||
    !parent->pools||!parent->pools->initialized||!parent->pools->objects||
    parent->pools->object_slots>parent->pools->object_capacity)return NULL;
 const gh_room_pools *pools=parent->pools;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object||!binding->owner)continue;
  const gh_om_factory *factory=binding->owner;const gh_om_object *o=binding->object;
  if(!factory->bound||factory->bindings.pools!=pools||factory->bindings.work!=parent->work||
     !o->registered||o->handle!=binding->handle||!o->runtime_created||o->runtime_kind!=0x363||o->source.bytes||
     !o->initialization||(requested&&requested!=&o->view)||!o->view.bytes||o->view.size<0x665)continue;
  gh_actor_model *model=NULL;const uint8_t *hand=NULL;
  if(gh_om_factory_model_at(factory,o->handle,&model)||model!=&o->initialization->model||
     model->external_parent!=parent||model->external_owner!=o||
     model->external_parent_index!=(parent->root.bytes[0x17c3]?10u:16u)||
     gh_actor_model_external_parent_at(model,0,&hand)||!hand||
     gh_pickup_word(o->view.bytes+0x214)!=0x42aa98||
     (gh_pickup_word(o->view.bytes+0x2fc)>>16)!=0x363||
     !o->resource_manager||o->resource.source.owner!=o->resource_manager||
     !o->resource.file_extent_known||!o->resource.bytes||o->resource.file_extent>o->resource.size||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  return o;
 }
 return NULL;
}
static inline const gh_om_object *gh_registered_em27_room363(const gh_actor_model *parent,
 const gh_title_player_view *requested)
{
 return gh_registered_em27_room363_mode(parent,requested,8);
}
/* 26E588 sets the return-home destination and mode6. The previously
 * acquired room object stays attached while the actor turns or walks. */
static inline const gh_om_object *gh_registered_em27_home363(const gh_actor_model *parent,
 const gh_title_player_view *requested)
{
 if(!parent||!parent->root.bytes||parent->root.size<0x17c4||
    gh_pickup_word(parent->root.bytes+0x6ec))return NULL;
 return gh_registered_em27_room363_mode(parent,requested,6);
}
static inline int gh_om363_combo_motion_matches(const gh_actor_model *model)
{
 if(!model||!model->motion_owner||!model->root.bytes||model->root.size<=0x17c3||
    !model->motion_owner->b.resource)return 0;
 const gh_actor_motion *m=model->motion_owner;const gh_actor_motion_invocation *c=&m->original_call;
 if(!m->bound||!m->complete||!m->sequence_valid||m->motion.bytes!=m->b.resource||
    m->motion.size!=m->b.resource_bytes||!c->complete||c->model!=model||c->work!=model->work||
    c->resource!=m->b.resource||c->resource_bytes!=m->b.resource_bytes||c->motion_offset!=m->motion.offset||
    c->candidate_offset!=m->sequence_offset||c->start_frame_bits||m->start_frame_bits||c->release_previous||
    c->blend_frames!=m->blend_frames||c->flags!=m->flags||m->flags!=(model->root.bytes[0x17c3]?2u:0u))return 0;
 const uint8_t *r=m->b.resource;
 return m->b.resource_bytes>=0x4e8&&
  ((m->blend_frames==5&&m->motion.offset==gh_pickup_word(r+0x4c0)&&
    (m->sequence_offset==gh_pickup_word(r+0x4c4)||m->sequence_offset==gh_pickup_word(r+0x4c8)))||
   (m->blend_frames==2&&((m->motion.offset==gh_pickup_word(r+0x4cc)&&m->sequence_offset==gh_pickup_word(r+0x4d0))||
                         (m->motion.offset==gh_pickup_word(r+0x4e0)&&m->sequence_offset==gh_pickup_word(r+0x4e4)))));
}
static inline int gh_registered_em27_room363_attack_motion(const gh_actor_model *model)
{
 return gh_registered_em27_room363(model,NULL)&&gh_om363_combo_motion_matches(model);
}
/* 221E10 publishes two rows. The player consumes the power retained by
 * 260B30, after the original attack and work multipliers have been applied. */
static inline int gh_om363_combo_give_matches(const gh_actor_model *model,unsigned kind)
{
 if((kind!=0x3a&&kind!=0x3b)||!gh_om363_combo_motion_matches(model))return 0;
 const uint8_t *p=model->root.bytes;
 const gh_actor_motion *m=model->motion_owner;
 if(model->root.size<0x1896||gh_pickup_word(p+0x6ec)||p[0x2f7]||
    p[0x2f4]||p[0x2f5]!=0x16||m->blend_frames!=2)return 0;
 const int second=kind==0x3b;
 const uint8_t *row=p+(second?0x1884:0x1870);
 const unsigned offset=second?0x4e0:0x4cc;
 return p[0x2f6]==(second?7:5)&&gh_pickup_word(row)==(second?0x12u:0x13u)&&
  gh_pickup_word(row+4)==(second?40u:20u)&&gh_pickup_word(row+8)==kind&&
  !gh_pickup_word(row+12)&&row[16]==0x1d&&row[17]==1&&
  m->motion.offset==gh_pickup_word(m->b.resource+offset)&&
  m->sequence_offset==gh_pickup_word(m->b.resource+offset+4);
}
static inline int gh_registered_em27_room363_give(const gh_actor_model *model,unsigned kind)
{
 return gh_registered_em27_room363(model,NULL)&&gh_om363_combo_give_matches(model,kind);
}
#endif
