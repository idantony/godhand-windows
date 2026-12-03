static gh_actor_motion_status deferred_enemy_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 return release_actor_motion_effect(context,actor,kind,mode,frontier);
}

static gh_services_deferred_enemy *deferred_enemy_at(gh_game_services *s,uint32_t handle)
{
 for(gh_services_deferred_enemy *n=s->deferred_enemies;n;n=n->next)if(n->handle==handle)return n;
 return NULL;
}

static gh_actor_motion_status defer_enemy_backing(gh_game_services *s,uint32_t handle,
 const gh_title_player_view *detached,int acknowledge,uint32_t *frontier)
{
 gh_services_deferred_enemy *n=deferred_enemy_at(s,handle);
 if(!n){
  gh_enemy_ems_live live={0};
  if(gh_enemy_ems_live_at(s->enemies,handle,&live)||!live.actor||!live.enemy2ad||
     live.physical_row>=64)return GH_ACTOR_MOTION_ARGUMENT;
  const void *registry_owner=NULL;
  for(size_t i=0;i<s->pools.object_slots;++i){
   const gh_room_object_binding *b=s->pools.objects+i;
   if(b->handle==handle&&b->kind==GH_ROOM_OBJECT_ENEMY&&b->object==live.actor)registry_owner=b->owner;
  }
  if(!registry_owner||(detached&&detached!=&live.actor->view))return GH_ACTOR_MOTION_ARGUMENT;
  n=calloc(1,sizeof(*n));if(!n){*frontier=0x30f550;return GH_ACTOR_MOTION_UNSUPPORTED;}
  n->actor=live.actor->view.bytes;n->handle=handle;n->row=live.physical_row;n->registry_owner=registry_owner;n->detached=detached;
  n->sound=(gh_object_sound_binding){s->b.sound_control,s->b.voices};
  n->bindings=(gh_enemy_retire_bindings){.effects=&s->effects,.dynamic=&s->dynamic_objects,
   .release_effect=deferred_enemy_effect,.effect_context=s,.voices=s->b.voices,
   .release_sound_slot=gh_sound_object_slot_release_002cb340,.sound_context=&n->sound};
  n->next=s->deferred_enemies;s->deferred_enemies=n;
 }
 if(n->detached!=detached)return GH_ACTOR_MOTION_ARGUMENT;
 if(n->token.stage<2){
  gh_enemy_ems_live live={0};
  if(gh_enemy_ems_live_at(s->enemies,handle,&live)||!live.actor||live.actor->view.bytes!=n->actor)
   return GH_ACTOR_MOTION_ARGUMENT;
  int removed=0;
  gh_actor_motion_status status=gh_enemy_ems_remove_00290770(s->enemies,&n->removal,handle,s->b.voices,&removed,frontier);
  if(status){n->status=status;n->frontier=*frontier;return status;}
  /* already-unlinked is the expected State5/Trans lane; the typed handoff
   * independently rejects a still-published actor. */
  status=gh_enemy_ems_defer_2ad_mode3(s->enemies,&n->token,handle,
   detached?&live.actor->view:NULL,&n->bindings,frontier);
  if(status){n->status=status;n->frontier=*frontier;return status;}
  n->status=GH_ACTOR_MOTION_OK;n->frontier=0;
  if(s->enemy_renders)s->enemy_renders[2*n->row]=(gh_actor_render_call){0};
 }
 if(acknowledge)n->acknowledged=1;
 return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status scene_defer_enemy_backing(void *context,uint32_t handle,uint32_t *frontier)
{
 gh_game_services *s=context;gh_enemy_ems_live live={0};
 if(!s||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 *frontier=0;
 if(gh_enemy_ems_live_at(s->enemies,handle,&live)||!live.actor||!live.enemy2ad)
  return GH_ACTOR_MOTION_ARGUMENT;
 int borrowed=0;
 /* Unlike ordinary Trans, State5 has already stopped Effects (305B90) and
  * will not run their next update. Reuse its validated paused-owner detach
  * before handing off the wrapper; active/unknown consumers still block. */
 if(gh_effect_create_prepare_actor_retirement(&s->effects,&live.actor->view)||
    gh_effect_create_actor_has_live_refs(&s->effects,&live.actor->view,&borrowed)||
    (borrowed&&gh_effect_create_quiesce_actor_room_exit(&s->effects,&live.actor->view))){
  *frontier=0x305b90;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 return defer_enemy_backing(s,handle,NULL,1,frontier);
}

gh_game_services_status gh_game_services_collect_deferred_enemies(gh_game_services *s,uint32_t *frontier)
{
 if(!s||!frontier)return GH_SERVICES_ARGUMENT;
 *frontier=0;
 gh_services_deferred_enemy **link=&s->deferred_enemies;
 while(*link){
  gh_services_deferred_enemy *n=*link;
  if(n->token.stage<2){*frontier=n->frontier;return enemy_retire_status(n->status?n->status:GH_ACTOR_MOTION_UNSUPPORTED,0x28e068,frontier);}
  int collected=0;
  gh_actor_motion_status status=gh_enemy_ems_collect_deferred_2ad(s->enemies,&n->token,&collected,frontier);
  if(status)return enemy_retire_status(status,0x305778,frontier);
  if(!collected||!n->acknowledged){link=&n->next;continue;}
  *link=n->next;free(n);
 }
 return GH_SERVICES_OK;
}
