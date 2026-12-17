/* Registered own-resource 4B; all runtime frames deliberately have enemy==NULL.
 * CORE82 and paired-grab callbacks check contracts only, never claim PCM/PL00 animation. */
typedef struct {const gh_enemy_entry *entry;unsigned calls,completed,grab_calls,blocked;
 const gh_motion_sound_request *pending;} transform_grab_probe;
static gh_actor_motion_status transform_grab_voice(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 transform_grab_probe *p=opaque;
 TM_CHECK(r->model==&p->entry->initialize.model.model&&r->actor&&r->actor->bytes==p->entry->object.view.bytes&&
  r->sequence_owner&&!r->bank&&r->program==0x82&&!r->part&&!r->other_actor);
 ++p->calls;*handle=0;
 if(!p->pending){p->pending=r;*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 TM_CHECK(p->pending==r);p->pending=NULL;++p->completed;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status transform_grab_player(void *opaque,const gh_enemy_entry *entry,unsigned kind,uint32_t *pc)
{
 transform_grab_probe *p=opaque;TM_CHECK(entry==p->entry&&kind==5&&word(entry->object.view.bytes+0x2f4)==0x5000);
 ++p->grab_calls;*pc=p->blocked?0x129718:0;return p->blocked?GH_ACTOR_MOTION_CALLEE:GH_ACTOR_MOTION_OK;
}
static void transform_grab_component(gh_enemy_entry *e,gh_actor_motion *motion,gh_enemy_devil_finish *finish,
 const gh_enemy_actor_bindings *b,const gh_effect_create_bindings *effects)
{
 const gh_actor_motion saved_motion=*motion;const gh_game_mt random=e->b.init->random;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_boot_work work=*e->b.work;const gh_core_save_view saved_save=e->b.save;
 uint8_t save[0x20]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};
 const gh_object_view resource=e->resource;const gh_enemy_request request=e->request;
 const gh_enemy_devil_entry *owner=e->transform_owner;gh_actor_model *model=motion->b.model;
 const gh_actor_motion *model_owner=model->motion_owner;
 _Alignas(16) uint8_t player_bytes[GH_TITLE_PLAYER_BYTES];gh_game_title_player player={0};
 TM_CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
 tf_put(player_bytes+0x548,0x00640064);tf_put(player_bytes+0x15f4,0);tf_put(player_bytes+0x6a0,0);
 gh_game_pl_camera camera={0};gh_game_camera *old_camera=e->b.init->active_camera;
 TM_CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&e->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 e->b.init->active_camera=camera.identity;
 float eye[4];memcpy(eye,e->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={e->b.init,&camera,&player.view,1};
 original_motion_release_fixture release={effects,&e->object.view,0,0,0};
 transform_grab_probe probe={.entry=e};motion->b.effect=original_motion_release;motion->b.context=&release;
 motion->b.sound=transform_grab_voice;motion->b.sound_context=&probe;
 const gh_enemy_move_actor runtime={e,b,&finish->nodes,&finish->hitareas,motion,&finish->timers};
 const uint8_t grab_count=e->b.init->enemies[0x53c];e->b.init->enemies[0x53c]=1;
 gh_collision_solid_unit *unit=b->solids->native_units;
 while(unit&&unit->object->bytes!=a)unit=unit->next;
 TM_CHECK(unit&&unit->spheres&&unit->spheres->constructed);
 const uint32_t solid_flags=word((uint8_t*)unit->spheres->allocation.pointer+8);
 unsigned frames=0,voices=0,successes=0;
 const int street=request.dependency_kind==0x221;
 const int16_t rooms[]={0x100,0x102,0x104};
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned room=0;room<(street?1u:3u);++room)for(unsigned high=0;high<2;++high)
 for(unsigned trial=0;trial<(street?3u:2u);++trial){
  const int reach=trial==1;
  memcpy(a,saved,sizeof(saved));*e->b.work=work;e->b.work->room=street?0x101:rooms[room];
  tf_put((uint8_t*)e->b.work+0x5e4,word((uint8_t*)e->b.work+0x5e4)&~0x20000000u);
  const uint16_t score=high?5000:0;memcpy(save+0x1c,&score,2);
  uint32_t pc=0;TM_CHECK(!gh_collision_solid_set_enabled_001351d8(b->solids,&e->object.view,1,&pc));
  tf_put(a+0x104,0);tf_put(player_bytes+0x104,0);
  tf_put(a+0x2f4,0x4b00);a[0x17c3]=(uint8_t)mirror;tf_put(a+0x618,trial?0x3f800000u:0x40800000u);
  tf_put(a+0x5a8,0x3f800000);tf_put(a+0x16c0,0);tf_put(a+0x1734,0);tf_put(a+0x738,0);
  tf_put(a+0x16ec,0);tf_put(a+0x760,0);tf_put(a+0x768,0);tf_put(a+0x173c,0);
  memcpy(player.view.alias_f0,e->object.view.alias_f0,16);
  tf_put(player_bytes+0x54c,trial?0:0x41200000u);probe=(transform_grab_probe){.entry=e,.blocked=1};
  e->b.init->random=random;
  if(!mirror&&!room&&!high&&!reach){
   uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));const gh_actor_motion bound=*motion;
   for(unsigned bad=0;bad<8;++bad){
    e->resource=resource;e->request=request;e->transform_owner=owner;*motion=bound;memcpy(a,before,sizeof(before));
    if(bad==0)e->resource.source.generation++;
    if(bad==1)e->transform_owner=NULL;
    if(bad==2)motion->b.borrowed_resource_handle=1;
    if(bad==3)model->motion_owner=NULL;
    if(bad==4)a[0x2f7]=1;
    if(bad==5)a[0x2f6]=2;
    if(bad==6)tf_put(a+0x6ec,1);
    if(bad==7)e->resource.file_extent=0;
    uint8_t refused[GH_EM202_BYTES];memcpy(refused,a,sizeof(refused));const gh_actor_motion untouched=*motion;
    gh_enemy202_move move={.stage=10,.pending_ai_pc=0x234d30,.impact_bindings=*effects,
     .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
    TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
    const gh_actor_motion_status denied=gh_enemy_devil_move_00208be0(&move,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);
    if(!denied||memcmp(refused,a,sizeof(refused))||memcmp(&untouched,motion,sizeof(untouched)))
     fprintf(stderr,"GRAB_REJECT dep%X flags%X bad%u status%u pc%X actor%d motion%d\n",request.dependency_kind,
      request.flags,bad,denied,move.frontier,memcmp(refused,a,sizeof(refused)),memcmp(&untouched,motion,sizeof(untouched)));
    TM_CHECK(denied&&!move.enemy&&!memcmp(refused,a,sizeof(refused))&&!memcmp(&untouched,motion,sizeof(untouched))&&
     !memcmp(&random,&e->b.init->random,sizeof(random)));
    model->motion_owner=model_owner;
   }
   e->resource=resource;e->request=request;e->transform_owner=owner;*motion=bound;memcpy(a,before,sizeof(before));
  }
  unsigned count=0,checked_height=0;
  do{
   /* 221 starts from the elevated 1CF0 pose. With no floor pass in
    * this fixture place the target at the sampled height or 0.75 above.
    * Horizontal reach, ray, tracking and the authored interval stay live. */
   if(street&&trial){
    float y;memcpy(&y,e->object.view.alias_f0+4,4);
    if(trial==2)y+=0.75f;
    memcpy(player.view.alias_f0+4,&y,4);
   }
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x234d30,.impact_bindings=*effects,
    .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector,
    .devil_player_grab=reach?NULL:transform_grab_player,.devil_grab_context=&probe};
   TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
   gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&move,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);
   if(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x129718){
    TM_CHECK(reach&&!probe.grab_calls&&word(a+0x2f4)==0x5000&&word(a+0x54c)==0x41f00000&&
     !(word((uint8_t*)unit->spheres->allocation.pointer+8)&1u));
    const uint32_t sample=word(a+0x430);const gh_game_mt paused=e->b.init->random;
    move.devil_player_grab=transform_grab_player;
    status=gh_enemy_devil_move_00208be0(&move,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);
    TM_CHECK(word(a+0x430)==sample&&!memcmp(&paused,&e->b.init->random,sizeof(paused)));
   }
   if(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48){
    const uint32_t tracking=word(a+0x5f0);const gh_object_source_witness witness=e->resource.source;
    e->resource.source.generation++;
    TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes)&&probe.calls==1);
    e->resource.source=witness;
    status=gh_enemy_devil_move_00208be0(&move,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);
    TM_CHECK(word(a+0x5f0)==tracking);++voices;
   }
   if(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x129718){
    TM_CHECK(reach&&probe.grab_calls==1&&word(a+0x2f4)==0x5000&&word(a+0x54c)==0x41f00000&&
     !(word((uint8_t*)unit->spheres->allocation.pointer+8)&1u));
    const uint32_t sample=word(a+0x430);const gh_game_mt paused=e->b.init->random;
    TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes)==GH_ACTOR_MOTION_CALLEE&&
     move.frontier==0x129718&&probe.grab_calls==2&&word(a+0x430)==sample&&!memcmp(&paused,&e->b.init->random,sizeof(paused)));
    probe.blocked=0;
    status=gh_enemy_devil_move_00208be0(&move,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);++successes;
   }
   if(street&&trial&&(death_half(a+0x3ac)&3u)){
    float y,other;memcpy(&y,e->object.view.alias_f0+4,4);memcpy(&other,player.view.alias_f0+4,4);
    TM_CHECK((fabsf(y-other)<=0.5f)==reach);++checked_height;
   }
   if(status)fprintf(stderr,"GRAB%X room%X mirror%u high%u reach%u frame%u status%u pc%08X stage%u state%08X sample%08X\n",request.dependency_kind,e->b.work->room,mirror,high,reach,count,status,move.frontier,move.substate67_stage,word(a+0x2f4),word(a+0x430));
   TM_CHECK(!status&&move.original_returned&&!move.enemy&&move.wait_resource.generation==resource.source.generation);
   TM_CHECK(motion->motion.offset==word(resource.bytes+0x1d90)&&motion->sequence_offset==word(resource.bytes+0x1d94)&&
    motion->original_call.complete&&motion->original_call.release_previous&&motion->original_call.blend_frames==10&&
    motion->original_call.flags==mirror*2&&!death_half(a+0x3ae));
   if(!count){
    TM_CHECK(word(a+0x5f0)==(high?24u:17u)&&!word(a+0x5f4));
    const gh_actor_motion bound=*motion;const uint16_t empty=death_half(a+0x3ae);
    for(unsigned bad=0;bad<4;++bad){
     *motion=bound;
     if(bad==0)motion->original_call.release_previous=0;
     if(bad==1)++motion->original_call.candidate_offset;
     if(bad==2)--motion->b.resource_bytes;
     if(bad==3)memcpy(a+0x3ae,&(uint16_t){1},2);
     uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
     TM_CHECK(gh_enemy_sequence_effects_0014fb48(&move)==GH_ACTOR_MOTION_UNSUPPORTED&&
      !memcmp(before,a,sizeof(before))&&!memcmp(&random,&e->b.init->random,sizeof(random)));
     memcpy(a+0x3ae,&empty,2);
    }
    *motion=bound;
   }
   TM_CHECK(!memcmp(&random,&e->b.init->random,sizeof(random)));++count;++frames;
  }while(death_half(a+0x2f4)==0x4b00&&count<200);
  TM_CHECK(count>1&&count<200&&probe.completed==1&&probe.calls==2);
  if(street&&trial)TM_CHECK(checked_height);
  if(reach)TM_CHECK(word(a+0x2f4)==0x5000&&probe.grab_calls==3);
  else TM_CHECK(word(a+0x2f4)==(high?0x01001200u:0u)&&!probe.grab_calls);
  if(reach&&(street||!e->request.flags||e->request.flags==0x02000000u)){
   TM_CHECK(gh_enemy_entry_devil_hold_source(e));
   tf_put(a+0x564,request.dependency_kind^1u);
   TM_CHECK(!gh_enemy_entry_devil_hold_source(e));tf_put(a+0x564,request.dependency_kind);
   e->resource.source.generation++;
   TM_CHECK(!gh_enemy_entry_devil_hold_source(e));e->resource=resource;
   tf_put(a+0x1644,request.flags^0x02000000u);
   TM_CHECK(!gh_enemy_entry_devil_hold_source(e));tf_put(a+0x1644,request.flags);
   e->transform_owner=NULL;
   TM_CHECK(!gh_enemy_entry_devil_hold_source(e));e->transform_owner=owner;
   e->request.flags=0x03000000u;tf_put(a+0x1644,e->request.flags);
   TM_CHECK(!gh_enemy_entry_devil_hold_source(e));e->request=request;tf_put(a+0x1644,request.flags);
   TM_CHECK(gh_enemy_entry_devil_hold_source(e));
   for(unsigned frame=0;frame<2;++frame){
    gh_enemy202_move hold={.stage=10,.pending_ai_pc=0x236c60,.impact_bindings=*effects,
     .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
    TM_CHECK(!gh_enemy202_move_bind_opacity(&hold,&opacity));
    gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&hold,&runtime,&player.view,e->b.boot_elf,e->b.boot_elf_bytes);
    if(status)fprintf(stderr,"EM20 hold frame%u status%u at%08X state%08X stage%u seq%08X\n",
        frame,status,hold.frontier,word(a+0x2f4),hold.substate67_stage,word(a+0x3ac));
    TM_CHECK(!status&&hold.original_returned&&word(a+0x2f4)==0x15000&&death_half(a+0x56e)==14-frame);
    TM_CHECK(motion->motion.offset==word(resource.bytes+0x1d98)&&motion->sequence_offset==word(resource.bytes+0x1d9c)&&
        motion->original_call.complete&&motion->original_call.release_previous&&!motion->original_call.flags&&
        !motion->original_call.blend_frames&&!memcmp(&random,&e->b.init->random,sizeof(random)));
    ++motion->original_call.candidate_offset;
    TM_CHECK(gh_enemy_sequence_effects_0014fb48(&hold)==GH_ACTOR_MOTION_UNSUPPORTED);
    --motion->original_call.candidate_offset;
   }
  }
  gh_actor_motion_call close={0};TM_CHECK(!gh_actor_motion_call_open_release_002a84a8(&close,motion,original_motion_release,&release)&&
   !gh_actor_motion_call_release_step_002a84a8(&close));
 }
 uint32_t pc=0;TM_CHECK(!gh_collision_solid_set_enabled_001351d8(b->solids,&e->object.view,(solid_flags&1u)!=0,&pc));
 *motion=saved_motion;memcpy(a,saved,sizeof(saved));e->resource=resource;e->request=request;e->transform_owner=owner;
 *e->b.work=work;e->b.save=saved_save;e->b.init->random=random;e->b.init->active_camera=old_camera;e->b.init->enemies[0x53c]=grab_count;
 printf("PASS registered own%X 4B %s mirrors0/1 levels1/5, %u native frames, %u CORE82 retries, %u typed arg5 boundaries, C1, empty FX, unchanged MT, stale-source refusals, flags%08X\n",
   request.dependency_kind,street?"R101":"rooms100/102/104",frames,voices,successes,request.flags);
}
