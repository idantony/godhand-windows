#include "game_room_death_dispatch.h"
#include "game_enemy_row2.h"
#include "game_enemy_em11_child.h"
#include "game_om3bb.h"
#include "game_om359.h"
#include "game_om_r202_dagger.h"
#include <string.h>
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#endif

static uint32_t word(const void *bytes)
{
 uint32_t result;
 memcpy(&result,bytes,4);
 return result;
}

static gh_room_pool_status fail(gh_room_death_dispatch *state,uint32_t handle,uint32_t entry)
{
 state->blocked_handle=handle;
 state->frontier=entry;
 return GH_POOL_UNSUPPORTED;
}

static int enemy_kind(uint32_t kind)
{
 return kind==0x202||kind==0x220||kind==0x2a2||kind==0x2ad||kind==0x230||kind==0x231;
}

#ifdef GH_NATIVE_STARTUP_QA
static void trace_retirement_refs(const gh_room_death_dispatch *state,
 const gh_room_death_bindings *b,const gh_title_player_view *actor,
 uint32_t handle,const char *where,int closing)
{
 const gh_om_factory *factory=b->door.factory;
 const gh_boot_work *work=factory?factory->bindings.work:NULL;
 if(!work||!actor||!actor->bytes||actor->size<0x300)return;
 /* Stop-only QA. Keep the original R100 record intact for earlier traces. */
 if(work->room!=0x100){
  const uint8_t *p=actor->bytes;
  fprintf(stderr,"QA_RETIRE_BLOCK {\"where\":\"%s\",\"room\":%u,\"work_clock\":%u,\"handle\":%u,"
   "\"kind\":%u,\"closing\":%d,\"flags250\":%u,\"state\":%u,\"dependency\":%u,\"stamp\":%u}\n",
   where,work->room,word((const uint8_t *)work+0x210),handle,word(p+0x2fc)>>16,
   closing,word(p+0x250),word(p+0x2f4),actor->size>=0x568?word(p+0x564):0,
   actor->size>=0x642?(unsigned)(p[0x640]|(p[0x641]<<8)):0);
  gh_effect_create_trace_actor_refs_qa(b->effects,actor,where,handle);
  return;
 }
 const gh_om_object *om=NULL;
 for(size_t i=0;factory&&i<factory->count;i++)
  if(factory->objects[i].handle==handle&&factory->objects[i].view.bytes==actor->bytes){
   om=factory->objects+i;break;
  }
 uint16_t owner570=0xffff;
 if(actor->size>=0x572)memcpy(&owner570,actor->bytes+0x570,2);
 fprintf(stderr,"QA_R100_OM_RETIRE {\"where\":\"%s\",\"tick\":%u,\"handle\":%u,\"kind\":%u,\"closing\":%d,\"cursor\":%u,\"runtime_created\":%u,\"runtime_kind\":%u,\"source_type\":%u,\"factory_stage\":%u,\"view214\":%u,\"original_vtable\":%u,\"flags250\":%u,\"state\":%u,\"owner570\":%u,\"retire_stage\":%u,\"prefix_stage\":%u}\n",
  where,word((const uint8_t *)work+0x210),handle,word(actor->bytes+0x2fc)>>16,
  closing,state->scan.cursor,om?om->runtime_created:0,om?om->runtime_kind:0,
  om?om->source.type:0,om?om->stage:0,word(actor->bytes+0x214),actor->original_vtable214,
  word(actor->bytes+0x250),word(actor->bytes+0x2f4),owner570,state->door.stage,state->door.prefix.stage);
 gh_effect_create_trace_actor_refs_qa(b->effects,actor,where,handle);
}
#endif

static gh_room_pool_status retire(gh_room_death_dispatch *state,const gh_room_death_bindings *b)
{
 uint32_t handle=state->retiring_handle,entry=0;
 gh_room_pool_status status;
 gh_title_player_view om;
 const int factory_weapon=state->retiring_kind==0x363&&b->door.factory&&
    !gh_om_factory_object_view(b->door.factory,handle,&om);
 if(enemy_kind(state->retiring_kind)||(state->retiring_kind==0x363&&!factory_weapon)){
  gh_actor_motion_status enemy=state->retiring_kind==0x2ad&&b->defer_2ad?
   b->defer_2ad(b->deferred_context,handle,&entry):state->retiring_kind==0x363?
   gh_enemy_ems_retire_weapon_0030f8b0(b->enemies,&state->enemy,handle,&b->enemy,&entry):
   gh_enemy_ems_retire_0030f8b0(b->enemies,&state->enemy,handle,&b->enemy,&entry);
  if(enemy)return fail(state,handle,entry?entry:0x290770);
  state->enemy=(gh_enemy_full_retirement){0};
  state->retiring_kind=state->retiring_handle=0;
  return GH_POOL_OK;
 }
 switch(state->retiring_kind){
 case 0x100:
  status=gh_room_death_retire_player_0030f8b0(&state->player,&b->player,b->hitarea,b->pairs);
  entry=state->player.frontier?state->player.frontier:0x107ec8;
  break;
 case 0x101:
  status=gh_room_death_retire_child_0030f8b0(&state->child,b->child,b->child_tail,b->hitarea,b->pairs);
  entry=state->child.frontier?state->child.frontier:0x100508;
  break;
 default:
  if(!gh_om_retire_entry(state->retiring_kind))return fail(state,handle,0x30fa00);
  status=gh_om_retire_0030f8b0(&state->door,&b->door,handle);
  entry=state->door.frontier?state->door.frontier:gh_om_retire_entry(state->retiring_kind);
  if(!status)state->door=(gh_om300_full_retirement){0};
  break;
 }
 if(status)return fail(state,handle,entry);
 state->retiring_kind=state->retiring_handle=0;
 return GH_POOL_OK;
}

static gh_room_pool_status dispatch(gh_room_death_dispatch *state,
 const gh_room_death_bindings *b,int closing)
{
 if(!state||!b||!b->scroll_meshes||!b->scroll_meshes->pools||
    !b->hitarea||!b->pairs||!b->dynamic||!b->effects||
    (state->bound&&state->bound!=b))return GH_POOL_ARGUMENT;
 gh_room_pools *pools=b->scroll_meshes->pools;
 state->bound=b;
 state->scan.effects=b->effects;
 state->frontier=state->blocked_handle=0;
 if(state->retiring_kind){
  gh_room_pool_status status=retire(state,b);
  if(status)return status;
 }
 for(;;){
  gh_room_pool_status status=gh_room_death_scroll_with_voices(&state->scan,b->scroll_meshes,b->voices,closing);
  if(!status)return GH_POOL_OK;
  if(status!=GH_POOL_UNSUPPORTED||state->scan.frontier!=0x312708)
   return fail(state,state->scan.blocked_handle,state->scan.frontier?state->scan.frontier:0x30f8b0);
  const uint32_t handle=state->scan.blocked_handle;
  uint32_t kind=0,frontier=0;
  const gh_title_player_view *actor=NULL;
  const gh_boot_work *enemy_work=NULL;
  gh_title_player_view om_view;
  if(b->player.factory&&handle==b->player.factory->handle){
   if(gh_game_player_factory_scalar_view(b->player.factory,handle,&actor))
    return fail(state,handle,0x312708);
   kind=0x100;
  }else if(b->child&&handle==b->child->handle){
   void *object;
   if(gh_room_object_lookup(pools,handle,GH_ROOM_OBJECT_PLAYER_CHILD,&b->child->object,&object)||
      object!=&b->child->object)return fail(state,handle,0x312708);
   actor=&b->child->object.view;
   kind=0x101;
  }else if(b->door.factory&&!gh_om_factory_object_view(b->door.factory,handle,&om_view)){
   actor=&om_view;
   if(!actor->bytes||actor->size<0x300)return fail(state,handle,0x312708);
   kind=(uint32_t)actor->bytes[0x2fe]|(uint32_t)actor->bytes[0x2ff]<<8;
  }
  if(!actor&&b->enemies){
   gh_enemy_ems_live live;
   if(gh_enemy_ems_live_at(b->enemies,handle,&live))return fail(state,handle,0x312708);
   if(live.actor){
    actor=&live.actor->view;
    if(live.enemy202&&live.model&&live.model->root.bytes==actor->bytes&&live.model->pools==pools)
     enemy_work=live.model->work;
    kind=live.held_weapon?0x363:live.devil?0x220:live.enemy202?0x202:live.enemy2a2?0x2a2:live.enemy2ad?0x2ad:live.enemy3031?(word(actor->bytes+0x2fc)>>16):0;
   }
  }
  if(!actor&&b->retire_effect_model){
   int handled=0,retired=0;
   status=b->retire_effect_model(b->effect_context,handle,closing,&handled,&retired,&frontier);
   if(status)return fail(state,handle,frontier?frontier:0x312708);
   if(handled){
    if(!retired)++state->scan.cursor;
    continue;
   }
  }
  if(!actor||!actor->bytes||actor->size<0x254)return fail(state,handle,0x312708);
  uint32_t flags=word(actor->bytes+0x250);
  if(kind!=0x100&&kind!=0x101&&kind!=0x363&&!enemy_kind(kind)&&!gh_om_retire_entry(kind))
   return fail(state,handle,0x312708);
  if(closing&&(flags&0xe0000000u)!=0xe0000000u)return fail(state,handle,0x30f5f0);
  if(!(flags&0x80000000u)){
   if(kind==0x363&&actor!=&om_view){
    if(gh_enemy_ems_mark_loose_weapon_00312708(b->enemies,handle,b->voices,&frontier))
     return fail(state,handle,frontier?frontier:0x312708);
   }else if(enemy_kind(kind)){
    /* State5 visits the remaining registered actors even when the player
     * continued without writing a card. The mark validates the retained
     * placement and room independently of the prior 2908C0 pass. */
    const unsigned room=enemy_work?enemy_work->room:0;
    state->enemy_mark.r200_release_all=(uint8_t)(kind==0x202&&
        (gh_enemy_room_releases_placements(room)||(room>>8)==2));
    gh_actor_motion_status enemy=gh_enemy_death_mark_00312708(&state->enemy_mark,
     b->enemies,handle,b->voices,&frontier);
    if(enemy)return fail(state,handle,frontier?frontier:0x312708);
    state->enemy_mark=(gh_enemy_death_mark){0};
   }else{
   switch(kind){
   case 0x100:status=gh_room_death_mark_player_00312708(b->player.factory,b->player.model,b->voices,&frontier);break;
   case 0x101:status=gh_room_death_mark_child_00312708(b->child,b->voices,&frontier);break;
   default:status=gh_om_retire_mark_00312708(b->door.factory,handle,b->voices,&frontier);break;
   }
   if(status)return fail(state,handle,frontier?frontier:0x312708);
   }
   flags=word(actor->bytes+0x250);
  }
  if(!(flags&0x20000000u)){
   flags|=flags&0x40000000u?0x20000000u:0x40000000u;
   memcpy(actor->bytes+0x250,&flags,4);
   ++state->scan.cursor;
   continue;
  }
  /* A parent can transfer its registered EM11 bank before this child is
   * visited. Execute the child's original Kill8 while its model is intact,
   * then let the existing strict room-exit detach admit physical retirement. */
  if (kind == 0x3b8 && actor == &om_view && b->door.factory) {
    void *registered = NULL;
    if (gh_room_object_lookup(pools, handle, GH_ROOM_OBJECT_OM, b->door.factory, &registered))
      return fail(state, handle, 0x312708);
    gh_om_object *child = registered;
    if (child && child->em11_deferred_effects &&
        gh_om3b8_prepare_deferred_retirement(child, b->effects, &frontier))
      return fail(state, handle, frontier ? frontier : 0x305b90);
  }
  int borrowed;
  if(gh_effect_create_prepare_actor_retirement(b->effects,actor)||
     gh_effect_create_actor_has_live_refs(b->effects,actor,&borrowed)){
#ifdef GH_NATIVE_STARTUP_QA
   trace_retirement_refs(state,b,actor,handle,"death_dispatch_ref_error",closing);
#endif
   return fail(state,handle,0x305b90);
  }
  /* R605's EM11 owns bank 69. Its 3B8 child can still borrow the DAT
   * when State5 retires the parent before reaching the child in the list.
   * Resolve the actual slot again, as the mark dropped its typed parent. */
  if (kind == 0x202 && enemy_work && enemy_work->room == 0x605 && actor->size >= 0x1978 &&
      (word(actor->bytes + 0x2fc) >> 16) == 0x211) {
    gh_enemy_ems_live live = {0};
    if (!b->enemies || gh_enemy_ems_live_at(b->enemies, handle, &live) || !live.enemy202 || !live.actor ||
        actor != &live.actor->view || live.enemy202->entry.handle != handle ||
        !gh_enemy_mixed_matches_runtime(&live.enemy202->entry.request, 0x605, word(actor->bytes + 0x564)))
      return fail(state, handle, 0x305778);
    const gh_om_object *child = live.enemy202->em11_child.object;
    if (child) {
      if (!pools->objects || pools->object_slots > pools->object_capacity)
        return fail(state, handle, 0x305b90);
      for (size_t slot = 0; slot < pools->object_slots; slot++) {
        const gh_room_object_binding *row = pools->objects + slot;
        if (row->kind != GH_ROOM_OBJECT_OM || row->object != child)
          continue;
        int child_borrowed = 0;
        if (!b->door.factory || row->owner != b->door.factory || child->em11_factory != row->owner ||
            !child->registered || child->runtime_kind != 0x3b8 || child->handle != row->handle ||
            child->em11_parent_handle != handle || child->em11_parent || !child->em11_bank_owner ||
            child->em11_bank_resource.bytes != live.enemy202->entry.resource.bytes ||
            child->em11_bank_resource.source.generation !=
                live.enemy202->entry.resource.source.generation ||
            gh_effect_create_prepare_actor_retirement(b->effects, &child->view) ||
            gh_effect_create_actor_has_live_refs(b->effects, &child->view, &child_borrowed) ||
            (child_borrowed && gh_effect_create_quiesce_actor_room_exit(b->effects, &child->view)))
          return fail(state, handle, 0x305b90);
        break;
      }
    }
  }
  /* State5 phase1 stops these effects before the 30F8B0 retirement
   * passes. Either phase2 or the final phase5 owner release can reach
   * the last destruction bit, depending on the disk request's timing. */
  const gh_boot_work *work=b->player.model?b->player.model->work:NULL;
  /* Both Retry and an event-driven Door can retain stopped heat effects (CORE 25 or 73).
   * Validate the registered PL00 and its pools here. The effect owner
   * checks every emitter and paused particle before ending any borrow. */
  const int exiting_player=kind==0x100&&work&&
      b->player.factory&&b->player.factory->handle==handle&&
      b->player.factory->b.work==work&&b->player.factory->b.pools==pools&&
      b->player.model->native_identity==b->player.model&&b->player.model->ready&&
      b->player.model->pools==pools&&b->player.model->root.bytes==actor->bytes&&
      actor->original_vtable214==0x41d220&&word(actor->bytes+0x214)==0x41d220&&
      (flags&0xe0000000u)==0xe0000000u;
  gh_actor_model *object_model=NULL;
  const int exiting_object = borrowed &&
                             (kind == 0x350 || kind == 0x31f || kind == 0x35d || kind == 0x3be ||
                              kind == 0x3bb || kind == 0x3bd || kind == 0x425 || kind == 0x3ae ||
                              kind == 0x365 || kind == 0x359) &&
                             actor == &om_view && b->door.factory &&
                             !gh_om_factory_model_at(b->door.factory, handle, &object_model) &&
                             object_model && object_model->pools == pools &&
                             object_model->native_identity == object_model && object_model->ready &&
                             object_model->root.bytes == actor->bytes;
  /* OM lookup returned a descriptor copy. Validate the canonical view
   * against the same factory and handle before inspecting its FX slots. */
  const gh_title_player_view *retiring_view = actor;
  /* State5 can retire the player first. Use the registered arm factory for Work. */
  if (exiting_object && kind == 0x359) {
    const gh_om_factory *owner = NULL;
    const gh_om_object *arm = gh_om359_registered_owner(object_model, &owner);
    if (!arm || owner != b->door.factory || arm->handle != handle || arm->view.bytes != actor->bytes ||
        object_model->work != owner->bindings.work)
      return fail(state, handle, 0x305b90);
    retiring_view = &arm->view;
  }
  if (exiting_object && kind == 0x365) {
    const gh_om_factory *owner = NULL;
    const gh_om_object *dagger = gh_om_r202_dagger_owner(object_model, &owner);
    if (!dagger || owner != b->door.factory || dagger->handle != handle || dagger->runtime_kind != kind ||
        dagger->view.bytes != actor->bytes)
      return fail(state, handle, 0x305b90);
    retiring_view = &dagger->view;
  }
  if (exiting_object && kind == 0x3bb) {
    const gh_om_factory *owner = NULL;
    const gh_om_object *fire = gh_om3bb_registered_owner(object_model, &owner);
    if (!fire || owner != b->door.factory || fire->handle != handle || fire->view.bytes != actor->bytes)
      return fail(state, handle, 0x305b90);
    retiring_view = &fire->view;
  }
  /* Landing dust may be paused before the next enemy enters.
   * Resolve the same live EMS slot before handing its references to Effects. */
  int exiting_jumper=0;
  if(borrowed&&work&&((kind==0x206&&work->room==0x203)||(kind==0x225&&work->room==0x604)||
      (kind==0x20c&&work->room==0x206)||(kind==0x210&&work->room==0x400)||
      (kind==0x21e&&work->room==0x702))){
   gh_enemy_ems_live live={0};
   exiting_jumper=b->enemies&&!gh_enemy_ems_live_at(b->enemies,handle,&live)&&live.actor&&
       actor==&live.actor->view&&live.model&&live.model->work==work&&
       live.model->root.bytes==actor->bytes&&gh_enemy_entry_model_has_registered_resource(live.model);
   if (exiting_jumper && kind == 0x21e) {
     const gh_enemy_entry *e = live.model->enemy_entry;
     /* The exit camera can leave suspended landing dust in the final EMS pass. */
     const uint32_t dep = actor->size >= 0x1978 ? word(actor->bytes + 0x564) : 0;
     exiting_jumper = e && live.enemy202 && e == &live.enemy202->entry && e->handle == handle &&
                      live.model == &e->initialize.model.model && actor == &e->object.view &&
                      live.model->pools == pools && e->request.object_kind == kind &&
                      gh_enemy_stage7_is_cem00_entry(&e->request, 0x702) &&
                      (dep == 0x228 || dep == 0x224 || dep == 0x225 || dep == 0x201);
   }
   if (exiting_jumper && (kind == 0x20c || kind == 0x210)) {
     const gh_enemy_entry *e = live.model->enemy_entry;
     /* A jump or a fatal hit can leave 58:2 dust on the last EMS frame. */
     exiting_jumper =
         e && actor == &e->object.view && actor->size >= 0x1898 && e->request.object_kind == kind &&
         (kind == 0x20c ? gh_enemy_stage2_is_cem00_entry(&e->request, 0x206)
                        : gh_enemy_r400_em10_model(&e->request, word(actor->bytes + 0x564), NULL));
   }
  }
  /* 285678 has already marked the cup. On a room change, the
   * stopped EST1:2 emitters cannot wait for another normal FX frame.
   * Match the original EMS owner before releasing any model borrow.
   * Effects verifies each paused emitter and each unlinked particle. */
  /* The player's model may have already been destroyed on this pass.
   * Use the retained drinker's own work and resource identity. */
  int exiting_em30 = 0;
  if (borrowed && kind == 0x230 && actor->size == 0x1570 && actor->original_vtable214 == 0x447ba0 &&
      (flags & 0xe0000002u) == 0xe0000002u) {
    gh_enemy_ems_live live = {0};
    exiting_em30 =
        b->enemies && !gh_enemy_ems_live_at(b->enemies, handle, &live) && live.enemy3031 && live.actor &&
        actor == &live.actor->view && live.model && live.model->work && live.model->work->room == 0x608 &&
        live.model->pools == pools && live.model->root.bytes == actor->bytes && live.model->enemy_entry &&
        live.model->enemy_entry->handle == handle && live.model->enemy_entry->request.object_kind == 0x230;
  }
  int exiting_r204_attack = 0;
  if (borrowed && kind == 0x205 && work && work->room == 0x204) {
    gh_enemy_ems_live live = {0};
    exiting_r204_attack = b->enemies && !gh_enemy_ems_live_at(b->enemies, handle, &live) && live.enemy202 &&
                          live.actor && actor == &live.actor->view && live.model &&
                          live.model == &live.enemy202->entry.initialize.model.model &&
                          live.model->work == work && live.model->pools == pools &&
                          live.enemy202->entry.handle == handle &&
                          gh_effect_r204_exchange_attack_room_exit_owner(live.model, actor);
  }
  int exiting_drinker=0;
  if(borrowed&&kind==0x2a2&&actor->size==0x1610&&
     actor->original_vtable214==0x448ca0&&word(actor->bytes+0x214)==0x448ca0&&
     !word(actor->bytes+0x15ec)&&(flags&0xe0000002u)==0xe0000002u){
   gh_enemy_ems_live live={0};
   exiting_drinker=b->enemies&&!gh_enemy_ems_live_at(b->enemies,handle,&live)&&live.actor&&
       actor==&live.actor->view&&live.enemy2a2&&live.model==&live.enemy2a2->prefix.model.model&&
       live.model->root.bytes==actor->bytes&&live.model->pools==pools&&live.model->work&&
       live.enemy2a2->prefix.bindings.work==live.model->work&&
       gh_enemy2a2_is_r500_entry(&live.enemy2a2->prefix.request,live.model->work->room);
  }
  /* Registered enemy weapons share the 363 dispatch class. A 366
   * shield can still own 58:93 particles during a door transition. */
  const int exiting_shield = borrowed && kind == 0x363 && actor != &om_view && actor->size >= 0x790 &&
                             word(actor->bytes + 0x2fc) >> 16 == 0x366 &&
                             actor->original_vtable214 == 0x42aa98 &&
                             word(actor->bytes + 0x214) == 0x42aa98;
  if (borrowed && !(kind == 0x2ad && b->defer_2ad) &&
      ((kind != 0x2ad && kind != 0x202 && kind != 0x220 && !exiting_drinker && !exiting_jumper &&
        !exiting_player && !exiting_object && !exiting_shield && !exiting_em30 && !exiting_r204_attack) ||
       b->enemy.effects != b->effects ||
       gh_effect_create_quiesce_actor_room_exit(b->enemy.effects, retiring_view))) {
#ifdef GH_NATIVE_STARTUP_QA
   trace_retirement_refs(state,b,actor,handle,"death_dispatch_borrowed",closing);
#endif
   return fail(state,handle,0x305b90);
  }
  if(kind==0x100&&b->player.model&&b->player.attachment&&
     b->player.model->external_borrowers==(unsigned)b->player.attachment->attached+1u){
   status=gh_om_retire_player_paper_borrow(b->door.factory,b->player.model,&frontier);
   if(status)return fail(state,handle,frontier?frontier:0x100ed8);
  }
  if(!enemy_kind(kind)&&!gh_om_retire_entry(kind))gh_scene_dynamic_forget_sphere_actor(b->dynamic,actor);
  state->retiring_kind=kind;
  state->retiring_handle=handle;
  status=retire(state,b);
  if(status)return status;
  /* Original 30FA08 compacts the primary vector. Re-read the same index. */
 }
}

gh_room_pool_status gh_room_death_dispatch_0030f8b0(gh_room_death_dispatch *state,
 const gh_room_death_bindings *b)
{
 return dispatch(state,b,0);
}

gh_room_pool_status gh_room_death_release_owners(gh_room_death_dispatch *state,
 const gh_room_death_bindings *b)
{
 return dispatch(state,b,1);
}
