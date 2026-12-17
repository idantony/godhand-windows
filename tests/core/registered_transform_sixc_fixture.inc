static void transform_recovery_component(gh_enemy_entry *e,gh_actor_motion *motion,
 gh_enemy_devil_finish *finish,const gh_enemy_actor_bindings *b,const gh_effect_create_bindings *effects)
{
 gh_effect_create_bindings active_effects=*effects;
 active_effects.storage.actor_match=gh_effect_create_actor_match;
 active_effects.storage.context=active_effects.storage.effects;effects=&active_effects;
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_game_mt random=e->b.init->random;const gh_core_save_view saved_save=e->b.save;
 const int16_t room=e->b.work->room;
 const uint8_t grab_count=e->b.init->enemies[0x53c];e->b.init->enemies[0x53c]=1;
 uint8_t save[0x20]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};
 _Alignas(16) uint8_t player_bytes[0x700]={0};tf_put(player_bytes+0x548,0x00640064);
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 memcpy(player.alias_f0,e->object.view.alias_f0,16);
 const gh_enemy_move_actor runtime={e,b,&finish->nodes,&finish->hitareas,motion,&finish->timers};
 const gh_actor_motion_bindings previous=motion->b;
 const gh_actor_motion saved_motion=*motion;
 original_motion_release_fixture release={effects,&e->object.view,0,0,0};
 transform_attack_sound_probe sound={.entry=e};
 motion->b.effect=original_motion_release;motion->b.context=&release;
 motion->b.sound=transform_attack_sound;motion->b.sound_context=&sound;
 gh_game_pl_camera camera={0};gh_game_camera *saved_camera=e->b.init->active_camera;
 TM_CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&e->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 e->b.init->active_camera=camera.identity;
 float eye[4];memcpy(eye,e->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={e->b.init,&camera,&player,1};
 const uint32_t root_flags=word((uint8_t*)e->b.work+0x5e4);
 tf_put((uint8_t*)e->b.work+0x5e4,root_flags&~0x20000000u);
 const int street=e->request.dependency_kind==0x221;
 unsigned frames=0;
 for(unsigned state=0x6b;state<=0x6c;state++)
 for(unsigned side=0;side<2;++side)for(unsigned parity=0;parity<2;++parity)for(unsigned direction=0;direction<2;++direction){
  const uint32_t handler=state==0x6b?0x23b968:0x23c620;
  memcpy(a,saved,sizeof(saved));e->b.work->room=street?0x101:direction?0x104:0x102;memset(save,0,sizeof(save));
  tf_put(a+0x2f4,state<<8);a[0x17c3]=(uint8_t)side;
  tf_put(a+0x618,0x42c80000);tf_put(a+0x760,0);tf_put(a+0x768,0);tf_put(a+0x5a8,0x3f800000);
  tf_put(a+0x16c0,0);tf_put(a+0x1734,0);tf_put(a+0x738,0);tf_put(a+0x16ec,0);
  tf_put(a+0x6ec,0);tf_put(a+0x5f0,0);a[0x1864]=1;
  tf_put(player_bytes+0x548,0x000d0064);
  memcpy(player.alias_f0,e->object.view.alias_f0,16);float xyz[3];memcpy(xyz,player.alias_f0,12);xyz[0]+=direction?-10:10;xyz[2]+=10;memcpy(player.alias_f0,xyz,12);
  gh_game_mt input=random,expected;uint32_t draw;
  for(unsigned n=0;;++n){TM_CHECK(n<64);expected=input;TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if((draw&1u)==parity)break;input=expected;}
  e->b.init->random=input;unsigned count=0,cue_seen=0;
  do{
   gh_enemy202_move move={.stage=3,.pending_ai_pc=handler,.impact_bindings=*effects,
    .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
   gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48){
    const gh_game_mt pause=e->b.init->random;
    status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    TM_CHECK(!memcmp(&pause,&e->b.init->random,sizeof(pause)));
   }
   if(status)fprintf(stderr,"RECOVERY %X dep%X side%u parity%u direction%u frame%u pc%X stage%u state%X\n",state,e->request.dependency_kind,side,parity,direction,count,move.frontier,move.substate67_stage,word(a+0x2f4));
   TM_CHECK(!status&&move.original_returned&&!move.enemy);
   TM_CHECK(motion->motion.offset==word(e->resource.bytes+(parity?0x1d68:0x1d70))&&
    gh_actor_motion_bound_transform_recovery(motion)&&motion->flags==side*2);
   if(!count){
    uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
    const gh_actor_motion bound=*motion;const gh_object_view resource=e->resource;
    const gh_game_mt mt=e->b.init->random;
    for(unsigned bad=0;bad<(street?9u:8u);++bad){
     *motion=bound;e->resource=resource;motion->b.model->motion_owner=motion;
     if(bad==0)motion->original_call.complete=0;
     if(bad==1)motion->original_call.release_previous=0;
     if(bad==2)motion->original_call.start_frame_bits=0x3f800000;
     if(bad==3)motion->original_call.blend_frames=2;
     if(bad==4)motion->motion.offset+=4;
     if(bad==5)motion->b.model->motion_owner=NULL;
     if(bad==6)e->resource.source.generation++;
     if(bad==7)motion->original_call.work=NULL;
     if(bad==8)tf_put(a+0x1644,0);
     gh_enemy202_move reject={.stage=10,.pending_ai_pc=handler,.player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
     const gh_actor_motion_status refused=gh_enemy_devil_move_00208be0(&reject,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);

     if(bad==8)tf_put(a+0x1644,0x01000000);
     /* The 221 entry validates the live resource before Move dispatch. */
     if(street&&bad==6)TM_CHECK(refused==GH_ACTOR_MOTION_ARGUMENT&&!reject.frontier);
     else TM_CHECK(refused&&reject.frontier==handler);
     TM_CHECK(!memcmp(before,a,sizeof(before))&&!memcmp(&mt,&e->b.init->random,sizeof(mt)));
    }
    *motion=bound;e->resource=resource;motion->b.model->motion_owner=motion;
   }
   if(!cue_seen&&!word(a+0x5f0)){cue_seen=1;TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));}
   TM_CHECK(!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   ++count;++frames;
  }while(a[0x2f5]==state&&count<160);
  TM_CHECK(count>2&&count<160&&!word(a+0x2f4)&&!sound.pending);
  gh_actor_motion_call end={0};TM_CHECK(!gh_actor_motion_call_open_release_002a84a8(&end,motion,original_motion_release,&release)&&!gh_actor_motion_call_release_step_002a84a8(&end));
 }
 printf("PASS own%X 6B/6C %u full native frames, both MT low bits/mirrors/directions, exact MT/C1 through original chooser exit\n",e->request.dependency_kind,frames);
 *motion=saved_motion;motion->b=previous;e->b.init->active_camera=saved_camera;tf_put((uint8_t*)e->b.work+0x5e4,root_flags);
 memcpy(a,saved,sizeof(saved));e->b.work->room=room;e->b.save=saved_save;e->b.init->random=random;
 e->b.init->enemies[0x53c]=grab_count;
}
