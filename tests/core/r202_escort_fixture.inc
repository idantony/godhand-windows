static gh_actor_motion_status r202_escort_sound(void*context,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 unsigned*count=context;C(q&&q->model&&q->actor&&q->model->enemy_entry&&q->actor->bytes==q->model->enemy_entry->object.view.bytes&&
  gh_enemy203_is_r202_entry(&q->model->enemy_entry->request,0x202)&&q->model->enemy_entry->request.entry_number&&
  ((q->bank==1&&!q->sequence_owner&&(q->program==(int)(word(q->actor->bytes+0x424)+10)||q->program==(int)(word(q->actor->bytes+0x424)+11)))||
   (q->bank==0&&q->program==0x82&&q->sequence_owner==q->model->motion_owner)));
 ++*count;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
#include "r202_escort_choice_fixture.inc"
/* Two real EMS attendants, retained MD2 resource; no synthetic AI state. */
static void verify_r202_escort(gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,gh_room_state*room,const void*elf,size_t elf_size)
{
 gh_game_init_state*init=b->entry.init;gh_boot_work*work=b->entry.work;uint32_t pc=0;
 gh_game_title_player player={0};int present=0;C(!gh_game_player_construct_00312f00(&player,b->entry.pools,work,&present)&&present);
 put(player.view.bytes+0x548,0x00640064);const float to[4]={0,0,10,1};memcpy(player.view.alias_f0,to,16);memcpy(player.view.bytes+0x630,to,12);
 gh_game_pl_camera camera={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 memcpy(camera.fields+0x200,to,12);const float eye[3]={0,2,-12};memcpy(camera.fields+0x210,eye,12);gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 const uint32_t workflags=word((const uint8_t*)work+0x5e4);put((uint8_t*)work+0x5e4,workflags&~0x20000000u);
 for(unsigned stamp=1;stamp<=2;stamp++){
  gh_game_title_player*actor=NULL;uint32_t handle=0;gh_enemy_ems_live live={0};C(!gh_enemy_manager_get_00290868(init,(uint8_t)stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
  gh_enemy_actor*a=live.enemy202;uint8_t*p=actor->view.bytes;gh_actor_motion*m=&a->motion.motion;
  C(word(p+0x2f4)==0x100&&word(p+0x564)==0x205&&a->entry.initialize.model.occurrence==2);
  /* Admission failures precede any C1 bind, sample or draw. These resume
   * the real witnessed01:0 dispatch, rather than fabricating an accepted action. */
  const gh_game_mt held=init->random;const uint32_t sample=word(p+0x430);
  for(unsigned bad=0;bad<12;bad++){
   const gh_enemy_request req=a->entry.request;const gh_object_view resource=a->entry.resource;
   const unsigned occurrence=a->entry.initialize.model.occurrence;const uint8_t mirror=p[0x17c3];
   const uint32_t runtime=word(p+0x564),spawn=word(p+0x1644),vt=word(p+0x214);
   if(!bad)a->entry.request.flags^=1;if(bad==1)a->entry.request.entry_number=3;
   if(bad==2)a->entry.resource.source.generation++;if(bad==3)a->entry.initialize.model.occurrence=1;
   if(bad==4)put(p+0x6ec,1);if(bad==5)put(p+0x6f0,1);if(bad==6)p[0x17c3]=1;
   if(bad==7)put(p+0x564,0x202);if(bad==8)put(p+0x1644,spawn^1u);
   if(bad==9)put(p+0x214,vt^1u);if(bad==10)m->b.borrowed_resource_snapshot_known=1;
   if(bad==11)a->entry.resource.file_extent--;
   for(unsigned retry=0;retry<2;retry++){gh_enemy202_move rejected={.stage=10,.pending_ai_pc=0x20fbb8};
    C(gh_enemy202_move_00208be0(&rejected,a,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
      rejected.frontier==0x20fbb8&&!rejected.substate67_motion.active&&word(p+0x430)==sample&&!memcmp(&held,&init->random,sizeof(held)));}
   a->entry.request=req;a->entry.resource=resource;a->entry.initialize.model.occurrence=occurrence;
   p[0x17c3]=mirror;put(p+0x564,runtime);put(p+0x1644,spawn);put(p+0x214,vt);put(p+0x6ec,0);put(p+0x6f0,0);m->b.borrowed_resource_snapshot_known=0;
  }
  gh_game_mt expected=init->random;uint32_t entry_draw,cue_draw;C(!gh_game_mt_next_0030f348(&expected,&entry_draw)&&
   !gh_game_mt_next_0030f348(&expected,&cue_draw)&&(entry_draw&1u));
  unsigned frames=0,sounds=0;gh_motion_sound_consumer old_sound=m->b.sound;void*old_context=m->b.sound_context;
  for(;frames<360;frames++){
   if(frames==180){float near[4];memcpy(near,actor->view.alias_f0,16);near[2]+=2;memcpy(player.view.alias_f0,near,16);memcpy(player.view.bytes+0x630,near,12);}
   if(frames==200){
    const gh_actor_motion_invocation invocation=m->original_call;const uint64_t generation=a->entry.resource.source.generation;
    const uint32_t sample_now=word(p+0x430);const gh_game_mt random_now=init->random;
    for(unsigned bad=0;bad<5;bad++){
     if(!bad)m->original_call.candidate_offset++;if(bad==1)m->original_call.release_previous=0;
     if(bad==2)m->original_call.blend_frames=3;if(bad==3)a->entry.resource.source.generation++;if(bad==4)p[0x2f7]=1;
     for(unsigned retry=0;retry<2;retry++){gh_enemy202_move rejected={.stage=10,.pending_ai_pc=0x23b968};
      C(gh_enemy202_move_00208be0(&rejected,a,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&rejected.frontier==0x23b968&&
        word(p+0x430)==sample_now&&!memcmp(&random_now,&init->random,sizeof(random_now)));}
     m->original_call=invocation;a->entry.resource.source.generation=generation;p[0x2f7]=0;
    }
   }
   put((uint8_t*)work+0x210,frames);gh_enemy202_move move={0};C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_size);
   if(status)fprintf(stderr,"ESCORT stamp%u frame%u status%d pc%X ai%X stage%u sub%u state%X distance%g flags%X spawn%X pair%zX/%zX\n",stamp,frames,status,move.frontier,move.pending_ai_pc,move.stage,move.substate67_stage,word(p+0x2f4),field(p+0x618),word(p+0x16d0),word(p+0x1644),m->motion.offset,m->sequence_offset);
   if(status&&move.frontier==0x2cba48){
    C(move.pending_ai_pc==0x23b968&&move.substate67_stage==109);
    gh_game_mt first_draw=held;uint32_t draw;C(!gh_game_mt_next_0030f348(&first_draw,&draw)&&draw==entry_draw&&!memcmp(&first_draw,&init->random,sizeof(first_draw)));
    uint8_t*before=malloc(actor->view.size);C(before);memcpy(before,p,actor->view.size);
    for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_size)==status&&move.frontier==0x2cba48&&
      !memcmp(before,p,actor->view.size)&&!memcmp(&first_draw,&init->random,sizeof(first_draw)));free(before);
    m->b.sound=r202_escort_sound;m->b.sound_context=&sounds;
    status=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_size);
    fprintf(stderr,"ESCORT sound resume status%d pc%X sounds%u\n",status,move.frontier,sounds);
   }
   C(!status&&move.original_returned);
   if(!word(p+0x2f4)){
    C(m->motion.offset==word(m->b.resource+0x17f8)&&m->sequence_offset==word(m->b.resource+0x17fc)&&
      m->original_call.release_previous&&m->original_call.blend_frames==10&&sounds==4);
    /* Isolate the first real idle bind from the subsequent attack draw. */
    const uint8_t inhibit=init->enemies[0x5b5];init->enemies[0x5b5]=1;
    gh_enemy202_move idle={0};++frames;put((uint8_t*)work+0x210,frames);
    C(!gh_enemy202_move_bind_room_state(&idle,room)&&!gh_enemy202_move_bind_opacity(&idle,&opacity));
    status=gh_enemy202_move_00208be0(&idle,a,&player.view,elf,elf_size);
    init->enemies[0x5b5]=inhibit;
    C(!status&&idle.original_returned&&m->original_call.complete&&m->original_call.release_previous&&
      m->original_call.blend_frames==10&&m->motion.offset==word(m->b.resource+0x1560)&&
      m->sequence_offset==word(m->b.resource+0x1564));
    break;
   }
   if(frames<180)C(word(p+0x2f4)==0x10100&&!memcmp(&held,&init->random,sizeof(held)));
  }
  C(frames==(stamp==1?227u:228u)&&!memcmp(&expected,&init->random,sizeof(expected)));
  fprintf(stderr,"ESCORT END stamp%u frames%u state%X sounds%u twoMT%u/%u\n",stamp,frames,word(p+0x2f4),sounds,entry_draw,cue_draw);check_r202_escort_choice(a,&player,room,&opacity,elf,elf_size);m->b.sound=old_sound;m->b.sound_context=old_context;
 }
 put((uint8_t*)work+0x5e4,workflags);init->active_camera=prior;C(!gh_game_title_player_release(&player));
 (void)pc;
 printf("PASS R202 two real MD2 attendants:180 complete waitingMoves each/player-near original6B/fixed17F8 no selectionMT/complete root step/2draw fullMT/24 admission+10 activeC1 negatives/211C08 idle C1 with attack inhibit; cue-only audio isolation\n");
}
