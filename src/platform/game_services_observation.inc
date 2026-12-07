#ifdef GH_NATIVE_STARTUP_QA
#include "startup_qa_enemy_context.h"
#include "startup_qa_resource_observation.h"
#endif
#ifdef GH_NATIVE_STARTUP_QA
uint64_t gh_game_services_qa_r102_room_epoch(const gh_game_services *s)
{
 if(!s||!s->b.work||s->b.work->room!=0x102||!s->observation_room_epoch||
    !s->room_state.record||s->room_state.record->room!=0x102||
    !s->room_state.active||s->room_state.size<0x1614||
    !s->room_pack.loaded||s->room_pack.room!=0x102||
    !s->module.bound||s->module.room!=0x102||!s->pools.initialized||
    s->pools.object_slots>s->pools.object_capacity||
    (s->pools.object_slots&&!s->pools.objects))return 0;
 return s->observation_room_epoch;
}
#endif

gh_game_services_status gh_game_services_observe_enemies(gh_game_services*s,
 gh_native_enemy_observer emit,void*context,uint64_t*epoch,size_t*count)
{
 if(!s||!emit||!epoch||!count)return GH_SERVICES_ARGUMENT;
 *epoch=s->observation_room_epoch;*count=0;
 if(!s->pools.initialized)return GH_SERVICES_OK;
 for(size_t i=0;i<s->pools.object_slots;i++){
  const gh_room_object_binding*b=&s->pools.objects[i];
  if(!b->object||b->kind!=GH_ROOM_OBJECT_ENEMY||!b->handle)continue;
  /* Resolve through the live EMS registry before touching actor storage. */
  gh_enemy_ems_live live={0};
  if(gh_enemy_ems_live_at(s->enemies,b->handle,&live)||!live.actor||
     live.actor!=b->object)continue;
  const gh_title_player_view*v=&live.actor->view;
  if(!v->bytes||v->size<0x642||!v->alias_f0)continue;
  gh_native_enemy_observation row={.room_epoch=*epoch,.handle=b->handle};
  row.kind=(uint32_t)v->bytes[0x2fe]|(uint32_t)v->bytes[0x2ff]<<8;
  memcpy(&row.dependency,v->bytes+0x564,4);
  memcpy(&row.hp,v->bytes+0x54a,2);memcpy(&row.stamp,v->bytes+0x640,2);
  memcpy(row.state,v->bytes+0x2f4,3);memcpy(row.position_bits,v->alias_f0,12);
  memcpy(&row.yaw_bits,v->bytes+0x104,4);memcpy(&row.actor_flags,v->bytes+0x250,4);
  memcpy(&row.cooldown_bits,v->bytes+0x54c,4);
  emit(context,&row);++*count;
 }
 return GH_SERVICES_OK;
}

#ifdef GH_NATIVE_STARTUP_QA
gh_game_services_status gh_game_services_observe_resources(gh_game_services *s,
 gh_native_resource_observation *out)
{
 if(!s||!out)return GH_SERVICES_ARGUMENT;
 const int ready=s->observation_room_epoch&&s->b.work&&s->room_state.active&&
    s->room_state.record&&s->room_state.record->room==s->b.work->room&&
    s->room_pack.loaded&&s->room_pack.room==s->b.work->room&&
    s->module.bound&&s->module.room==s->b.work->room&&s->pools.initialized;
 gh_startup_qa_read_resources(out,ready,s->b.init,s->b.save,s->b.work,
                             &s->title_player.view,s->title_player.ready);
 return GH_SERVICES_OK;
}

gh_game_services_status gh_game_services_observe_enemy_context(gh_game_services*s,
 gh_native_enemy_context_observer emit,void*context,uint64_t*epoch)
{
 if(!s||!emit||!epoch)return GH_SERVICES_ARGUMENT;
 *epoch=0;
 if(!s->observation_room_epoch||!s->b.work||!s->room_state.active||
    !s->room_state.record||s->room_state.record->room!=s->b.work->room||
    !s->room_pack.loaded||s->room_pack.room!=s->b.work->room||
    !s->module.bound||s->module.room!=s->b.work->room||!s->pools.initialized||
    s->pools.object_slots>s->pools.object_capacity||
    (s->pools.object_slots&&!s->pools.objects))return GH_SERVICES_OK;
 *epoch=s->observation_room_epoch;
 for(size_t i=0;i<s->pools.object_slots;++i){
  const gh_room_object_binding*b=&s->pools.objects[i];
  if(!b->object||b->kind!=GH_ROOM_OBJECT_ENEMY||!b->handle)continue;
  gh_enemy_ems_live live={0};
  if(gh_enemy_ems_live_at(s->enemies,b->handle,&live)||!live.actor||live.actor!=b->object)continue;
  const gh_title_player_view*v=&live.actor->view;
  gh_native_enemy_context r={.room_epoch=*epoch,.handle=b->handle};
  if(!gh_startup_qa_read_enemy_context(&r,v->bytes,v->size)){emit(context,&r);continue;}
  if(live.model&&gh_enemy_entry_model_is_registered(live.model)){
   const gh_enemy_entry*e=live.model->enemy_entry;r.typed=1;
   r.md_occurrence=e->initialize.model.occurrence;r.request_flags=e->request.flags;
   r.request_dependency=e->request.dependency_kind;r.request_appearance=e->request.appearance;
   r.resource_size=e->resource.size;r.resource_extent=e->resource.file_extent;
   r.extent_known=e->resource.file_extent_known;
  }
  emit(context,&r);
 }
 return GH_SERVICES_OK;
}
#endif
