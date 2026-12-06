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
