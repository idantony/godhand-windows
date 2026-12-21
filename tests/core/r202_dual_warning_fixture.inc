static gh_enemy_actor *r202_dual_peer;static uint64_t r202_dual_queries;
/* Feed the actual365 Move's292F70 warning into the other real EMS actor.
 * Controlled positions exercise the original five-unit boundary and no-MT
 * escape, rather than suppressing the warning or fabricating a result. */
static void verify_r202_dual_warning(gh_om_object *knife,const gh_enemy_actor_bindings *b,
 gh_game_title_player *player,const gh_object_opacity_environment *opacity,const gh_room_state *room,const void *elf,size_t elf_size)
{
 gh_enemy_actor *peer=r202_dual_peer;C(peer&&peer->entry.request.entry_number==2&&peer->entry.initialize.model.occurrence==2);
 gh_actor_motion *m=&peer->motion.motion;uint8_t *p=peer->entry.object.view.bytes;gh_game_init_state *init=b->entry.init;uint32_t pc=0;
 const uint64_t ray_before=b->actors->ray.native_queries;
 C((int32_t)word(init->enemies+0x530)==2&&!memcmp(init->enemies+0x520,knife->view.alias_f0,12));
 uint8_t original[0x1980];C(peer->entry.object.view.size<=sizeof(original));memcpy(original,p,peer->entry.object.view.size);const gh_actor_motion old=*m;const gh_enemy_timers timers=peer->timers;
 uint8_t manager[0x60];memcpy(manager,init->enemies+0x500,sizeof(manager));const gh_game_mt held=init->random;const uint8_t inhibit=init->enemies[0x5b5];
 gh_actor_attached_sound source_audio={0};C(!gh_actor_attached_sound_bind(&source_audio,&r202_next_adapter.b)&&!gh_actor_attached_sound_bind_scene_tables(&source_audio,b->actors));
 m->b.sound=gh_actor_attached_sound_motion;m->b.sound_context=&source_audio;put(p+0x2f4,0x900);gh_actor_motion_call side={0};C(!gh_actor_motion_call_open_parameters_002a8578(&side,m,&m->b,word(m->b.resource+0x1584),word(m->b.resource+0x1588),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&side));p[0x2f6]=1;
 for(unsigned age=0;age<16;age++){int ended=0;gh_actor_motion_status status=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(!status)status=gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc);if(status)fprintf(stderr,"DUAL bind sample%u e%u pc%X\n",age,status,pc);C(!status&&!ended);}
 /* This probe does not claim footstep PCM; cancel its own unsubmitted
  * real COREAA reservation before restoring the component source. */
 C(!gh_actor_attached_sound_abort(&source_audio));
 uint8_t sampled[0x1980];memcpy(sampled,p,peer->entry.object.view.size);const gh_actor_motion issued=*m;const gh_game_mt decision=init->random;
 const float reach[]={6,5,4,0,5.00001f,3,4};unsigned escaped=0,declined=0;
 for(unsigned k=0;k<7;k++){
  memcpy(p,sampled,peer->entry.object.view.size);*m=issued;init->random=decision;memcpy(init->enemies+0x500,manager,sizeof(manager));init->enemies[0x5b5]=1;
  float warning[3];memcpy(warning,init->enemies+0x520,12);float pose[4]={warning[0]+reach[k],warning[1]+9,warning[2]+(k==5?4.0f:0),1};memcpy(peer->entry.object.view.alias_f0,pose,16);memcpy(p+0x630,pose,12);
  if(k==6)put(init->enemies+0x530,0);put(p+0x16c0,0);put(p+0x1734,0);put(p+0x770,0);put(p+0x17cc,0);put(p+0x16dc,0);put(p+0x16d8,0);
  float target[3]={-100,-100,-100};memcpy(p+0x16b0,target,12);
  gh_enemy202_move move={.pending_ai_pc=0x2147d0,.substate67_stage=109};C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL));move.stage=10;
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,peer,&player->view,elf,elf_size);
  if(status)fprintf(stderr,"DUAL warning case%u e%u pc%X state%X stage%u sub%u\n",k,status,move.frontier,word(p+0x2f4),move.stage,move.substate67_stage);
  C(!status&&move.original_returned&&!memcmp(&decision,&init->random,sizeof(decision))&&word(init->enemies+0x530)==(k==6?0u:2u));
  if(k==0||k==4||k==6){C(word(p+0x2f4)==0x10900&&!word(p+0x16c0)&&!memcmp(p+0x16b0,target,12));declined++;}
  else{float got[3];memcpy(got,p+0x16b0,12);C(word(p+0x2f4)==0x01001300&&word(p+0x16c0)==0x42700000&&word(p+0x16c4)==7&&got[1]==pose[1]);
   fenv_t rounding;C(!fegetenv(&rounding)&&!fesetround(FE_TOWARDZERO));volatile float expect_x=pose[0]+(k==3?0:k==5?6.0f:10.0f),expect_z=pose[2]+(k==3?10.0f:k==5?8.0f:0);C(!fesetenv(&rounding));if(k==5)C(fabsf(got[0]-expect_x)<.00001f&&fabsf(got[2]-expect_z)<.00001f);else C(got[0]==expect_x&&got[2]==expect_z);escaped++;}
  if(k==1){
   const gh_actor_motion source=*m;const uint64_t epoch=peer->entry.resource.source.generation;const uint32_t timer=word(p+0x16c0),sample=word(p+0x430);const uint8_t variant=p[0x2f7];const gh_game_mt before=init->random;
   for(unsigned bad=0;bad<7;bad++){
    if(!bad)m->original_call.candidate_offset+=4;if(bad==1)m->original_call.release_previous=0;if(bad==2)peer->entry.resource.source.generation++;
    if(bad==3)p[0x2f7]=2;if(bad==4)put(p+0x16c0,0x7fc00000);if(bad==5)put(p+0x16c0,0x42740000);if(bad==6)m->sequence_stage=1;
    gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x218c48};C(!gh_enemy202_move_bind_room_state(&denied,room)&&!gh_enemy202_move_bind_opacity(&denied,opacity));
    C(gh_enemy202_move_00208be0(&denied,peer,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x218c48&&!denied.substate67_motion.active&&word(p+0x430)==sample&&!memcmp(&before,&init->random,sizeof(before)));
    *m=source;peer->entry.resource.source.generation=epoch;p[0x2f7]=variant;put(p+0x16c0,timer);
   }
   gh_actor_attached_sound goal_audio={0};C(!gh_actor_attached_sound_bind(&goal_audio,&r202_next_adapter.b)&&!gh_actor_attached_sound_bind_scene_tables(&goal_audio,b->actors));m->b.sound=gh_actor_attached_sound_motion;m->b.sound_context=&goal_audio;gh_enemy202_move follow={0};C(!gh_enemy202_move_bind_room_state(&follow,room)&&!gh_enemy202_move_bind_opacity(&follow,opacity)&&!gh_enemy202_move_bind_player_aux_698(&follow,NULL));
   gh_actor_motion_status e=gh_enemy202_move_00208be0(&follow,peer,&player->view,elf,elf_size);
   fprintf(stderr,"DUAL escape first e%u pc%X state%X ai%X sub%u pair%zX/%zX\n",e,follow.frontier,word(p+0x2f4),follow.pending_ai_pc,follow.substate67_stage,m->motion.offset,m->sequence_offset);
   C(!e&&follow.original_returned&&m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==10&&m->motion.offset==word(m->b.resource+0x1578)&&m->sequence_offset==word(m->b.resource+0x157c));
   gh_enemy202_move retry={.stage=10,.pending_ai_pc=0x218c48};C(!gh_enemy202_move_bind_room_state(&retry,room)&&!gh_enemy202_move_bind_opacity(&retry,opacity));
   const uint32_t held_sample=word(p+0x430);const gh_game_mt held_mt=init->random;m->original_call.release_previous=0;
   C(gh_enemy202_move_00208be0(&retry,peer,&player->view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&retry.frontier==0x218c48&&word(p+0x430)==held_sample&&!memcmp(&held_mt,&init->random,sizeof(held_mt)));
   m->original_call.release_previous=1;C(!gh_enemy202_move_00208be0(&retry,peer,&player->view,elf,elf_size)&&retry.original_returned);
   unsigned returned=0,advanced=2;for(unsigned next=0;next<80;next++){gh_enemy202_move continuation={0};C(!gh_enemy202_move_bind_room_state(&continuation,room)&&!gh_enemy202_move_bind_opacity(&continuation,opacity)&&!gh_enemy202_move_bind_player_aux_698(&continuation,NULL));
    e=gh_enemy202_move_00208be0(&continuation,peer,&player->view,elf,elf_size);if(e)fprintf(stderr,"DUAL escape next%u e%u pc%X state%X ai%X\n",next,e,continuation.frontier,word(p+0x2f4),continuation.pending_ai_pc);C(!e&&continuation.original_returned);advanced++;if(field(p+0x16c0)<=0&&(word(p+0x2f4)&65535u)!=0x1300u){returned=1;break;}}C(returned);
   C(!gh_actor_attached_sound_abort(&goal_audio));fprintf(stderr,"PASS R202205 goal7 original1578 release1/7deny+samecursorRetry/full%uMoves/to2705D8-return\n",advanced);
  }
 }
 for(unsigned bad=0;bad<6;bad++){
  memcpy(p,sampled,peer->entry.object.view.size);*m=issued;memcpy(init->enemies+0x500,manager,sizeof(manager));
  const uint64_t generation=peer->entry.resource.source.generation;const float warning=field(init->enemies+0x520);
  if(!bad)m->original_call.candidate_offset+=4;if(bad==1)m->original_call.release_previous=0;if(bad==2)peer->entry.resource.source.generation++;if(bad==3)p[0x17c3]=1;if(bad==4)put(init->enemies+0x520,0x7fc00000);if(bad==5){memcpy(peer->entry.object.view.alias_f0,init->enemies+0x520,12);put(p+0x738,1);}
  gh_enemy202_move rejected={.stage=10,.pending_ai_pc=0x2147d0,.substate67_stage=109};C(!gh_enemy202_move_bind_room_state(&rejected,room)&&!gh_enemy202_move_bind_opacity(&rejected,opacity));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&rejected,peer,&player->view,elf,elf_size);
  C(status&&!rejected.original_returned&&!memcmp(&decision,&init->random,sizeof(decision))&&!word(p+0x16c0));
  if(bad==5){C(rejected.frontier==0x1d0408&&gh_enemy202_move_00208be0(&rejected,peer,&player->view,elf,elf_size)==status&&!word(p+0x16c0)&&!memcmp(&decision,&init->random,sizeof(decision)));}
  peer->entry.resource.source.generation=generation;memcpy(init->enemies+0x520,&warning,4);
 }
 memcpy(p,original,peer->entry.object.view.size);*m=old;peer->timers=timers;memcpy(init->enemies+0x500,manager,sizeof(manager));init->random=held;init->enemies[0x5b5]=inhibit;r202_dual_queries=b->actors->ray.native_queries-ray_before;
 fprintf(stderr,"PASS actual365 warning530=2 -> registered205 2147D0: 4real escapes/2outside+expired/noMT/axis+3:4 normalization/zero-vector fallback/height ignored/6strict refusals\n");C(escaped==4&&declined==3);
}
