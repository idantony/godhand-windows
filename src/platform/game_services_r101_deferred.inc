/* Actual REL1784 LW,178C SLTIU and1790 MOVZ clamp the unsigned
 * RoomSave free[0] word to four. Capture once, like the original s1.
 * A native suspension retains the same2952D0 cursor;17C0..17D4 reads
 * and increments the work counter only after that invocation returns. */
static gh_scene_placement_status room_r101_deferred_set(
 gh_services_r101_deferred *call,gh_enemy_ems *owner,const uint8_t *page,
 uint32_t defeated,uint8_t *counter,uint32_t *frontier)
{
 static const uint8_t stamps[]={18,20,19,21};
 if(!call||!owner||!page||!counter||!frontier)return GH_PLACE_ARGUMENT;
 *frontier=0;
 if(call->started&&(call->owner!=owner||call->page!=page||call->counter!=counter)){
  *frontier=0x17b8;return GH_PLACE_BUSY;
 }
 if(!call->started){
  call->owner=owner;call->page=page;call->counter=counter;
  call->count=defeated<4?defeated:4;call->started=1;
 }
 if(call->complete)return GH_PLACE_OK;
 while(call->index<call->count){
  gh_game_title_player *actor=NULL;
  gh_scene_placement_status status=gh_enemy_ems_set_002952d0(owner,&call->pending,
      stamps[call->index],&actor,frontier);
  if(status){if(!*frontier)*frontier=0x17b8;return status;}
  /* The original caller ignores a normal null return as well. */
  w32(counter,u32(counter)+1u);
  ++call->index;call->pending=(gh_enemy_ems_set_call){0};
 }
 call->complete=1;
 return GH_PLACE_OK;
}

static void room_r101_wait_area(void *context,int32_t argument)
{
 gh_game_services *s=context;
 (void)argument;
 do {
  if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
  gh_at_native_unit unit;
  if(gh_scene_at_find_id_002c3118(&s->scene_at,2,&unit)){
   s->r101_task_frontier=0x2c3118;return;
  }
  if(unit.bytes&&(u32(unit.bytes+0x50)&0x80000000u)){
   uint8_t *flags=s->room_state.active+4;
   w32(flags,u32(flags)|0x80000000u);
   if(!s->r101_work.pointer){s->r101_task_frontier=0x17c0;return;}
   for(;;){
    uint32_t pc=0;
    if(!room_r101_deferred_set(&s->r101_deferred,s->enemies,s->room_state.active,
        u32(s->room_state.active+0x1610),s->r101_work.pointer,&pc))return;
    s->r101_task_frontier=pc?pc:0x17b8;
    /* Host recovery only: retain this unfinished caller while exposing its
     * exact frontier. Sleep1 resumes on the next selected manager visit,
     * including a same-tick retry; it does not advance work_clock. The
     * original successful path never visits this yield. Sleep0 wraps. */
    if(gh_task_threads_sleep(s->scenario_threads,1)!=GH_THREAD_OK)return;
    s->r101_task_frontier=0;
   }
  }
 } while(1);
}

